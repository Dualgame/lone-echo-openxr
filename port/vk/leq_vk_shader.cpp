#include "leq_vk_shader.h"

#include <algorithm>
#include <map>
#include <set>
#include <string.h>

#include "dxbc/dxbc_api.h"
#include "dxbc/dxbc_container.h"
#include "dxbc/dxbc_converter.h"
#include "ir/ir_builder.h"
#include "ir/ir_legalize.h"
#include "ir/passes/ir_pass_lower_io.h"
#include "leq_vk_slices.h"
#include "spirv/spirv_builder.h"
#include "spirv/spirv_mapping.h"
#include "util/util_log.h"

using namespace dxbc_spv;

namespace NLeqVk {
namespace {
class CLog : public util::Logger {
public:
    std::string text;
    LogLevel getMinimumSeverity() override { return LogLevel::eWarn; }
    void message(LogLevel, const char *m) override { text += m, text += "\n"; }
};

ir::ShaderStage Stage(ir::Builder &b) {
    for (auto i = b.getDeclarations().first; i != b.getDeclarations().second; i++)
        if (i->getOpCode() == ir::OpCode::eEntryPoint)
            return ir::ShaderStage(i->getOperand(i->getFirstLiteralOperandIndex()));
    return ir::ShaderStage();
}

class CMapping : public spirv::ResourceMapping {
    uint32_t set;

public:
    explicit CMapping(ir::ShaderStage s) : set(s == ir::ShaderStage::ePixel ? kSetPixel : s == ir::ShaderStage::eHull ? kSetHull : s == ir::ShaderStage::eDomain ? kSetDomain : kSetVertex) {}
    spirv::DescriptorBinding mapDescriptor(ir::ScalarType type, uint32_t, uint32_t reg) override {
        const uint32_t base = type == ir::ScalarType::eCbv ? kBindConstants : type == ir::ScalarType::eSampler ? kBindSampler : type == ir::ScalarType::eSrv ? kBindView : type == ir::ScalarType::eUav ? kBindUav : kBindCounter;
        return {set, base + reg};
    }
    uint32_t mapPushData(ir::ShaderStageMask) override { return 0; }
};

// The driver of the Adreno 740 (0.837.9) rejects float and integer outputs at one location, which D3D signatures have a lot (and Vulkan does not allow).
// Integers move up by 16 on both sides; the highest location in the shaders of the game is 13.
void SeparateIntegers(ir::Builder &b, ir::ShaderStage stage) {
    std::vector<ir::SsaDef> found;
    for (auto i = b.getDeclarations().first; i != b.getDeclarations().second; i++)
        if ((i->getOpCode() == ir::OpCode::eDclInput && stage != ir::ShaderStage::eVertex) || (i->getOpCode() == ir::OpCode::eDclOutput && stage != ir::ShaderStage::ePixel))
            found.push_back(i->getDef());
    for (auto def : found) {
        auto op = b.getOp(def);
        const auto index = op.getFirstLiteralOperandIndex();
        const uint32_t location = uint32_t(op.getOperand(index));
        if (location < 16 && op.getType().getBaseType(0u).isIntType()) {
            op.setOperand(index, location + 16u);
            b.rewriteOp(def, std::move(op));
        }
    }
}

// The game draws with one sample a pixel but reads its targets through the multisample types of its shaders. Vulkan allows no such view on an image with one sample: read them as plain images
void SingleSample(ir::Builder &b) {
    std::set<ir::SsaDef> images;
    for (auto i = b.getDeclarations().first; i != b.getDeclarations().second; i++)
        if (i->getOpCode() == ir::OpCode::eDclSrv) {
            const auto kind = i->getFirstLiteralOperandIndex() + 3u;
            if (ir::resourceIsMultisampled(ir::ResourceKind(i->getOperand(kind))))
                images.insert(i->getDef());
        }
    if (images.empty())
        return;
    std::vector<ir::SsaDef> reads;
    for (auto i = b.getCode().first; i != b.getCode().second; i++)
        if (i->getOpCode() == ir::OpCode::eImageLoad || i->getOpCode() == ir::OpCode::eImageQuerySize || i->getOpCode() == ir::OpCode::eImageQuerySamples)
            if (images.count(ir::SsaDef(b.getOp(ir::SsaDef(i->getOperand(0u))).getOperand(0u))))
                reads.push_back(i->getDef());
    // A resolve for two or four samples names them. It is only used with multisampled targets and stays as it is
    for (const ir::SsaDef &def : reads) {
        const auto &op = b.getOp(def);
        if (op.getOpCode() != ir::OpCode::eImageLoad)
            continue;
        const auto &sample = b.getOp(ir::SsaDef(op.getOperand(4u)));
        if (sample.isConstant() && uint32_t(sample.getOperand(0u)))
            return;
    }
    for (const ir::SsaDef &def : images) {
        auto op = b.getOp(def);
        const auto kind = op.getFirstLiteralOperandIndex() + 3u;
        op.setOperand(kind, ir::ResourceKind(op.getOperand(kind)) == ir::ResourceKind::eImage2DMS ? ir::ResourceKind::eImage2D : ir::ResourceKind::eImage2DArray);
        b.rewriteOp(def, std::move(op));
    }
    for (const ir::SsaDef &def : reads) {
        auto op = b.getOp(def);
        if (op.getOpCode() == ir::OpCode::eImageQuerySamples) {
            b.rewriteDef(def, b.makeConstant(1u));
            continue;
        }
        op.setOperand(1u, b.makeConstant(0u));
        if (op.getOpCode() == ir::OpCode::eImageLoad)
            op.setOperand(4u, ir::SsaDef());
        b.rewriteOp(def, std::move(op));
    }
}

// The builder declares buffer addresses in every module; no shader of the game uses one, and the declaration needs a device feature
void NoAddresses(std::vector<uint32_t> &c) {
    std::vector<uint32_t> out(c.begin(), c.begin() + 5);
    bool used = false;
    for (size_t i = 5; i < c.size() && c[i] >> 16; i += c[i] >> 16)
        used |= (c[i] & 0xffff) == 32 && c[i + 2] == 5349;  // a pointer type of that storage class
    if (used)
        return;
    for (size_t i = 5; i < c.size() && c[i] >> 16; i += c[i] >> 16) {
        const uint32_t op = c[i] & 0xffff;
        if ((op == 17 && c[i + 1] == 5347) || (op == 10 && !strcmp((const char *)&c[i + 1], "SPV_KHR_physical_storage_buffer")))
            continue;
        out.insert(out.end(), c.begin() + i, c.begin() + i + (c[i] >> 16));
        if (op == 14)
            out[out.size() - 2] = 0;
    }
    c.swap(out);
}

// Reads the result back: what the module really declares, after unused things are gone
bool Reflect(SShader &s, std::string &error) {
    struct SType { uint32_t op = 0; std::vector<uint32_t> args; };
    struct SVariable { uint32_t id, type, storage; };
    std::map<uint32_t, SType> types;
    std::map<uint32_t, uint32_t> set, binding, location, constants;
    std::set<uint32_t> readonly;
    std::vector<SVariable> variables;
    const std::vector<uint32_t> &c = s.spirv;
    for (size_t i = 5; i < c.size(); i += c[i] >> 16) {
        const uint32_t *w = &c[i], op = w[0] & 0xffff, n = w[0] >> 16;
        if (!n || i + n > c.size())
            return error = "broken SPIR-V", false;
        if (op == 17) {
            s.capabilities.push_back(w[1]);
        } else if (op == 15) {
            static const VkShaderStageFlagBits kStages[] = {VK_SHADER_STAGE_VERTEX_BIT, VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT, VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT, VK_SHADER_STAGE_GEOMETRY_BIT, VK_SHADER_STAGE_FRAGMENT_BIT, VK_SHADER_STAGE_COMPUTE_BIT};
            if (w[1] > 5)
                return error = "unknown stage", false;
            s.stage = kStages[w[1]];
        } else if (op == 71) {
            if (w[2] == 34) set[w[1]] = w[3];
            if (w[2] == 33) binding[w[1]] = w[3];
            if (w[2] == 30) location[w[1]] = w[3];
            if (w[2] == 24) readonly.insert(w[1]);
            if (w[2] == 11) s.instance |= w[3] == 43, s.clip |= w[3] == 3, s.depth |= w[3] == 22;
        } else if (op == 72 && w[3] == 11) {
            s.clip |= w[4] == 3;
        } else if (op >= 19 && op <= 33) {
            types[w[1]] = {op, std::vector<uint32_t>(w + 2, w + n)};
        } else if (op == 43) {
            constants[w[2]] = w[3];
        } else if (op == 59) {
            variables.push_back({w[2], w[1], w[3]});
        }
    }
    for (const SVariable &v : variables) {
        uint32_t t = types[v.type].args[1];
        if ((v.storage == 1 || v.storage == 3) && location.count(v.id) && location[v.id] < 32) {
            const uint32_t l = location[v.id];
            (v.storage == 1 ? s.inputs : s.outputs) |= 1u << l;
            uint32_t e = t;
            while (types[e].op == 23 || types[e].op == 28)
                e = types[e].args[0];
            if (v.storage == 1)
                s.inputType[l] = types[e].op == 22 ? 0 : types[e].args[1] ? 1 : 2;
        }
        if (!set.count(v.id))
            continue;
        SBinding b = {set[v.id], binding[v.id], 1, VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, false, false};
        if (types[t].op == 28)
            b.count = constants[types[t].args[1]], t = types[t].args[0];
        else if (types[t].op == 29)
            return error = "descriptor array without a size", false;
        if (v.storage == 12)
            b.type = VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, b.written = b.binding >= kBindUav && !readonly.count(v.id);
        else if (v.storage == 2)
            b.type = VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC;
        else if (types[t].op == 26)
            b.type = VK_DESCRIPTOR_TYPE_SAMPLER;
        else if (types[t].op == 25) {
            const bool buffer = types[t].args[1] == 5, storage = types[t].args[5] == 2;
            b.type = buffer ? storage ? VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER : VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER : storage ? VK_DESCRIPTOR_TYPE_STORAGE_IMAGE : VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;
            b.written = storage && !readonly.count(v.id), b.many = types[t].args[4] != 0;
        }
        s.bindings.push_back(b);
    }
    std::sort(s.bindings.begin(), s.bindings.end(), [](const SBinding &a, const SBinding &b) { return a.set != b.set ? a.set < b.set : a.binding < b.binding; });
    for (size_t i = 1; i < s.bindings.size(); ++i)
        if (s.bindings[i].set == s.bindings[i - 1].set && s.bindings[i].binding < s.bindings[i - 1].binding + s.bindings[i - 1].count)
            return error = "two resources at one binding", false;
    return true;
}
}  // namespace

bool Convert(const void *dxbc, size_t size, float metres, SShader &out, std::string &error, bool many) {
    CLog log;  // catches the messages of this thread while it lives
    out = SShader();
    dxbc::Container container(util::ByteReader(static_cast<const uint8_t *>(dxbc), size));
    if (!container)
        return error = "not a DXBC file", false;
    dxbc::Converter::Options co;
    dxbc::Converter converter(std::move(container), co);
    ir::Builder b;
    if (!converter.convertShader(b))
        return error = "conversion failed: " + log.text, false;
    const ir::ShaderStage stage = Stage(b);
    SeparateIntegers(b, stage);
    if (!many)
        SingleSample(b);

    // As DXVK sets them for this driver, apart from buffers: ours start at multiples of 64 bytes, so all of them can be storage buffers
    ir::CompileOptions o;
    o.arithmeticOptions.lowerDot = o.arithmeticOptions.lowerMsad = o.arithmeticOptions.lowerUdiv = true;
    o.arithmeticOptions.lowerGsVertexCountIn = false;
    o.min16Options.enableFloat16 = o.min16Options.enableInt16 = false;
    o.resourceOptions.allowSubDwordScratchAndLds = true;
    o.resourceOptions.flattenLds = o.resourceOptions.flattenScratch = false;
    o.resourceOptions.structuredCbv = o.resourceOptions.structuredSrvUav = true;
    o.bufferOptions.useTypedForRaw = o.bufferOptions.useTypedForStructured = false;
    o.bufferOptions.useRawForTypedAtomic = false;
    o.bufferOptions.minStructureAlignment = 4;
    o.scalarizeOptions.subDwordVectors = true;
    o.derivativeOptions.hoistNontrivialDerivativeOps = o.derivativeOptions.hoistDescriptorLoads = true;
    o.derivativeOptions.hoistNontrivialImplicitLodOps = false;
    o.cseOptions.relocateDescriptorLoad = o.cseOptions.resolveOverlappingLoads = true;
    o.bufferIndexing.allowDynamicIndexing = true;
    ir::legalizeIr(b, o);
    // A groupshared array or temporary that nothing uses never got a type
    for (auto i = b.getDeclarations().first; i != b.getDeclarations().second;) {
        const auto op = i->getOpCode();
        const auto def = i->getDef();
        i++;
        if ((op == ir::OpCode::eDclScratch || op == ir::OpCode::eDclLds || op == ir::OpCode::eDclTmp) && !b.getUseCount(def))
            b.remove(def);
    }
    {
        ir::LowerIoPass io(b);
        io.lowerSampleCountToSpecConstant(0u);
    }

    spirv::SpirvBuilder::Options so;
    so.includeDebugNames = false;
    so.supportsZeroInfNanPreserveF32 = true;
    so.maxCbvSize = 65536;
    CMapping mapping(stage);
    spirv::SpirvBuilder builder(b, mapping, so);
    builder.buildSpirvBinary();
    out.spirv = leqSlices(builder.getSpirvBinary(), metres);
    NoAddresses(out.spirv);
    return Reflect(out, error);
}
}  // namespace NLeqVk
