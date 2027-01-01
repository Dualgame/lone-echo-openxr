// cgstatecache_vk.cpp - states, samplers, shaders and vertex layouts of the native Vulkan renderer; takes the place of cgstatecache_win7.cpp,
// cgrasterizerstate_win7.cpp and cgdepthstencilstate_win7.cpp with LEQ_VK. States are never freed: the engine keeps some hundred in its cache.
#ifdef LEQ_ANDROID
#include "leq_win.h"
#endif
#include "gs/leq_backend.h"
#include "../../../../port/vk/leq_vk_states.h"
#include "essentials/cglobal.h"
#include "essentials/cmemorycontext.h"
#include "engine/libs/containers/cmap.h"
#include "gs/cgdepthstencilstate.h"
#include "gs/cgrasterizerstate.h"
#include "gs/cgrawinterface.h"
#include "gs/cgshaderset.h"
#include "gs/cgstatecache_win7.h"
#include "gs/cgtables_vk.h"
#include <d3d11.h>
#include "gs/data/cgvertexformat.h"
#include "threading/cspinlocker.h"

namespace NRadEngine {
unsigned __int64 MakeRasterizerHash(const SGRasterizerStateDesc &);  // statecache.cpp
unsigned __int64 MakeDepthStencilHash(const SGDepthStencilStateDesc &);
unsigned __int64 MakeSamplerHash(const SSamplerData &);

#ifndef LEQ_BOTH  // else the same one is in cgstatecache_win7.cpp
CGStateCache::CGStateCache()
    : inputlayouts(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , rasterizerstates(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , depthstencilstates(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , samplerstates(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , vertexshaders(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , hullshaders(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , domainshaders(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , geometryshaders(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , pixelshaders(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , shadowstate(0) {}
CGStateCache::~CGStateCache() {}
#endif

static VkSamplerCreateInfo SamplerInfo()
{
    VkSamplerCreateInfo i = {VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
    i.maxLod = VK_LOD_CLAMP_NONE;
    i.borderColor = VK_BORDER_COLOR_FLOAT_TRANSPARENT_BLACK;
    return i;
}
static ID3D11SamplerState *Sampler(const VkSamplerCreateInfo &info)
{
    auto *s = new NLeqVk::SSampler;
    s->sampler = NLeqVk::CreateSampler(info);
    return Handle<ID3D11SamplerState>(s);
}

void CGStateCache::LEQ_FORK(Initialize)()
{
    VkSamplerCreateInfo i = SamplerInfo();  // of the shadow maps
    i.addressModeU = i.addressModeV = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER;
    i.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    i.compareEnable = VK_TRUE;
    i.compareOp = VK_COMPARE_OP_LESS_OR_EQUAL;
    i.borderColor = VK_BORDER_COLOR_FLOAT_OPAQUE_WHITE;
    shadowstate = Sampler(i);
}
void CGStateCache::LEQ_FORK(Shutdown)() {}

// One object for each hash
template <class M, class F> static auto Cached(M &map, unsigned __int64 hash, unsigned __int64 *rethash, F make)
{
    if (rethash)
        *rethash = hash;
    unsigned __int64 index = (unsigned __int64)-1;
    if (map.FindKey(hash, index))
        return map.GetValue(index);
    auto made = make();
    map.AddKeyAtIndex(hash, made, index);
    return made;
}

ID3D11SamplerState *CGStateCache::LEQ_FORK(GetSamplerState)(const SSamplerData &s, unsigned __int64 *rethash)
{
    return Cached(samplerstates, MakeSamplerHash(s), rethash, [&] {
        static const VkSamplerAddressMode kAddress[] = {VK_SAMPLER_ADDRESS_MODE_REPEAT, VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_BORDER, VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE,
                                                        VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE, VK_SAMPLER_ADDRESS_MODE_MIRRORED_REPEAT, VK_SAMPLER_ADDRESS_MODE_MIRROR_CLAMP_TO_EDGE,
                                                        VK_SAMPLER_ADDRESS_MODE_MIRROR_CLAMP_TO_EDGE, VK_SAMPLER_ADDRESS_MODE_MIRROR_CLAMP_TO_EDGE};  // as kSamplerAddress
        VkSamplerCreateInfo i = SamplerInfo();
        const bool aniso = s.maxaniso > 1;
        i.minFilter = aniso || s.minfilter ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
        i.magFilter = aniso || s.maxfilter ? VK_FILTER_LINEAR : VK_FILTER_NEAREST;
        i.mipmapMode = aniso || s.filtermips ? VK_SAMPLER_MIPMAP_MODE_LINEAR : VK_SAMPLER_MIPMAP_MODE_NEAREST;
        i.addressModeU = kAddress[s.wraps], i.addressModeV = kAddress[s.wrapt], i.addressModeW = kAddress[s.wrapr];
        const float most = NLeqVk::Device().properties.limits.maxSamplerLodBias;  // 15 on NVIDIA, D3D11 takes 16
        i.mipLodBias = s.bias < -most ? -most : s.bias > most ? most : s.bias;
        i.anisotropyEnable = aniso;
        i.maxAnisotropy = aniso ? (float)s.maxaniso : 1.0f;
        i.minLod = (float)s.minlod, i.maxLod = (float)s.maxlod;
        return Sampler(i);
    });
}

ID3D11RasterizerState *CGStateCache::LEQ_FORK(GetRasterizerState)(const SGRasterizerStateDesc &d, unsigned __int64 *rethash)
{
    return Cached(rasterizerstates, MakeRasterizerHash(d), rethash, [&] {
        static const VkCullModeFlags kCull[] = {VK_CULL_MODE_BACK_BIT, VK_CULL_MODE_FRONT_BIT, VK_CULL_MODE_NONE};
        auto *r = new NLeqVk::SRaster;
        r->cull = kCull[d.cullmode], r->wireframe = d.wireframe, r->clamp = !d.enablezclip, r->bias = (float)d.depthbias;
        return Handle<ID3D11RasterizerState>(r);
    });
}
void CGRasterizerState::LEQ_FORK(Initialize)(const SGRasterizerStateDesc &desc)
{
    statedesc = desc;
    rsstate.data = CGlobal<CGStateCache>::Instance()->GetRasterizerState(statedesc, nullptr);
}
void CGRasterizerState::LEQ_FORK(Shutdown)() { rsstate.data = nullptr; }
void CGRasterizerState::LEQ_FORK(Apply)(SGThreadContext &context) const { context.data->RSSetState(rsstate.data); }

static VkStencilOpState Stencil(const SGStencilStateDesc &s, const SGDepthStencilStateDesc &d)
{
    static const VkStencilOp kOp[] = {VK_STENCIL_OP_KEEP, VK_STENCIL_OP_ZERO, VK_STENCIL_OP_REPLACE, VK_STENCIL_OP_INCREMENT_AND_CLAMP, VK_STENCIL_OP_DECREMENT_AND_CLAMP,
                                      VK_STENCIL_OP_INCREMENT_AND_WRAP, VK_STENCIL_OP_DECREMENT_AND_WRAP, VK_STENCIL_OP_INVERT};
    return {kOp[s.failop], kOp[s.passop], kOp[s.depthfailop], (VkCompareOp)s.func, d.readmask, d.writemask, d.stencilref};
}
// The order of the tests is the same as in Vulkan
static_assert(SGStencilStateDesc::eLessEqual == VK_COMPARE_OP_LESS_OR_EQUAL && SGDepthStencilStateDesc::eGreater == VK_COMPARE_OP_GREATER && SGDepthStencilStateDesc::eNotEqual == VK_COMPARE_OP_NOT_EQUAL,
              "compare functions");
static ID3D11DepthStencilState *DepthState(const SGDepthStencilStateDesc &d)
{
    auto *s = new NLeqVk::SDepth;
    s->test = d.depthtest || d.depthwrite;  // without the test Vulkan would not write either
    s->write = d.depthwrite != 0;
    s->compare = d.depthtest ? (VkCompareOp)d.depthtestfunc : VK_COMPARE_OP_ALWAYS;
    s->stencil = d.stencilmode != SGDepthStencilStateDesc::eStencilOff;
    s->front = Stencil(d.frontstencilstate, d);
    s->back = Stencil(d.backstencilstate, d);
    return Handle<ID3D11DepthStencilState>(s);
}
ID3D11DepthStencilState *CGStateCache::LEQ_FORK(GetDepthStencilState)(const SGDepthStencilStateDesc &d, unsigned __int64 *rethash)
{
    return Cached(depthstencilstates, MakeDepthStencilHash(d), rethash, [&] { return DepthState(d); });
}
void CGDepthStencilState::LEQ_FORK(Initialize)(const SGDepthStencilStateDesc &desc)
{
    statedesc = desc;
    if (statedesc.stencilmode == SGDepthStencilStateDesc::eStencilOneSided)
        statedesc.backstencilstate = statedesc.frontstencilstate;
    dsstate.stencilref = statedesc.stencilref;
    dsstate.data = DepthState(statedesc);
}
void CGDepthStencilState::LEQ_FORK(Shutdown)() { delete reinterpret_cast<NLeqVk::SDepth *>(dsstate.data), dsstate.data = nullptr; }
void CGDepthStencilState::LEQ_FORK(Apply)(SGThreadContext &context) const { context.data->OMSetDepthStencilState(dsstate.data, dsstate.stencilref); }

void CGRawInterface::LEQ_FORK(CreateBlendState)(const SGBlendStateDesc &desc, SGBlendState &state)
{
    static const VkBlendOp kOp[] = {VK_BLEND_OP_ADD, VK_BLEND_OP_MIN, VK_BLEND_OP_MAX, VK_BLEND_OP_SUBTRACT, VK_BLEND_OP_REVERSE_SUBTRACT,
                                    VK_BLEND_OP_ADD, VK_BLEND_OP_ADD, VK_BLEND_OP_ADD, VK_BLEND_OP_ADD};
    static const VkBlendFactor kFactor[] = {
        VK_BLEND_FACTOR_ZERO, VK_BLEND_FACTOR_ONE, VK_BLEND_FACTOR_SRC_COLOR, VK_BLEND_FACTOR_ONE_MINUS_SRC_COLOR, VK_BLEND_FACTOR_SRC_ALPHA, VK_BLEND_FACTOR_ONE_MINUS_SRC_ALPHA,
        VK_BLEND_FACTOR_DST_ALPHA, VK_BLEND_FACTOR_ONE_MINUS_DST_ALPHA, VK_BLEND_FACTOR_DST_COLOR, VK_BLEND_FACTOR_ONE_MINUS_DST_COLOR, VK_BLEND_FACTOR_SRC_ALPHA_SATURATE,
        VK_BLEND_FACTOR_CONSTANT_COLOR, VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_COLOR, VK_BLEND_FACTOR_CONSTANT_COLOR, VK_BLEND_FACTOR_ONE_MINUS_CONSTANT_COLOR,
        VK_BLEND_FACTOR_SRC1_COLOR, VK_BLEND_FACTOR_ONE_MINUS_SRC1_COLOR, VK_BLEND_FACTOR_SRC1_ALPHA, VK_BLEND_FACTOR_ONE_MINUS_SRC1_ALPHA};
    auto *b = new NLeqVk::SBlend;
    b->alphaToCoverage = desc.alphatocoverage;
    for (int i = 0; i < 8; ++i) {
        const SGRTBlendStateDesc &t = desc.rtblends[desc.seperateblend ? i : 0];
        b->targets[i] = {t.enable != 0, kFactor[t.colorsrcop], kFactor[t.colordestop], kOp[t.coloreq], kFactor[t.alphasrcop], kFactor[t.alphadestop], kOp[t.alphaeq], t.colorwritemask & 15u};
    }
    state.data = Handle<ID3D11BlendState>(b);
}
void CGRawInterface::LEQ_FORK(DestroyBlendState)(SGBlendState &state) { delete reinterpret_cast<NLeqVk::SBlend *>(state.data), state.data = nullptr; }

SGSamplerState CGRawInterface::LEQ_FORK(GetSampler)(const SSamplerData &data)
{
    SGSamplerState sampler;
    sampler.data = CGlobal<CGStateCache>::Instance()->GetSamplerState(data, nullptr);
    return sampler;
}
const SGBufferInput &CGRawInterface::LEQ_FORK(NullBufferInput)() { static SGBufferInput none; return none; }  // an empty descriptor reads as 0
const SGTexture &CGRawInterface::LEQ_FORK(NullTexture)() { static SGTexture none; return none; }

ID3D11InputLayout *CGStateCache::LEQ_FORK(GetInputLayout)(const CGVertexFormat &fmt, const void *code, unsigned int size, CSymbol64, unsigned int, unsigned int bytecodehash)
{
    SInputLayoutKey key;
    key.vfmthash = fmt.FormatID();
    key.bytecodehash = bytecodehash;
    CSpinLocker l_(lock, 0, 1);
    unsigned __int64 index = (unsigned __int64)-1;
    if (inputlayouts.FindKey(key, index))
        return inputlayouts.GetValue(index);
    auto *layout = new NLeqVk::SLayout;
    for (unsigned int i = 0; i < (unsigned int)fmt.CountUsed(); ++i) {
        CGVertexFormat::SVertexElement e;
        fmt.GetElement(i, e);
        if (e.usage == CGVertexFormat::eNeverUsage)
            continue;
        const int location = NLeqVk::InputRegister(code, size, CGVertexFormat::kUsageSemantics[e.usage], e.slot);
        if (location < 0 || layout->count == 16)
            continue;  // the shader does not read it
        const ETextureFormat format = (ETextureFormat)CGVertexFormat::GetBufferFormat((CGVertexFormat::EType)e.type, e.count);
        layout->attributes[layout->count++] = {(uint32_t)location, e.stream, kVkFormat[format], e.offset};
        if (e.instancerate)
            layout->instanced |= 1u << e.stream;
    }
    ID3D11InputLayout *const handle = Handle<ID3D11InputLayout>(layout);
    inputlayouts.AddKeyAtIndex(key, handle, index);
    return handle;
}

// ---- shaders: one program for each hash, counted

template <class T, class H> static void Get(CSpinLockPtr &lock, CMap<unsigned int, SRefCountedShader<T>> &map, const void *data, unsigned __int64 size, unsigned int hash, H &shader, unsigned int &created)
{
    CSpinLocker l_(lock, 0, 1);
    unsigned __int64 index;
    created = !map.FindKey(hash, index);
    if (created) {
        SRefCountedShader<T> value;
        value.shader = Handle<T>(NLeqVk::CreateProgram(data, size));
        value.refcount = 0;
        map.AddKeyAtIndex(hash, value, index);
    }
    SRefCountedShader<T> &entry = map.GetValue(index);
    ++entry.refcount;
    shader.data = entry.shader;
}
// The program itself stays: a frame that is still recorded may use it, and the next level often asks for it again
template <class T, class H> static void Put(CSpinLockPtr &, CMap<unsigned int, SRefCountedShader<T>> &, unsigned int, H &shader) { shader.data = nullptr; }

int CGStateCache::LEQ_FORK(GetVertexShader)(void *data, unsigned __int64 size, unsigned int hash, SGVertexShader &shader, unsigned int &created)
{
    Get(lock, vertexshaders, data, size, hash, shader, created);
    shader.vsbytecode = data;
    shader.bytecodesize = (unsigned int)size;
    shader.bytecodehash = hash;
    return 0;
}
int CGStateCache::LEQ_FORK(GetHullShader)(void *data, unsigned __int64 size, unsigned int hash, SGHullShader &shader, unsigned int &created) { return Get(lock, hullshaders, data, size, hash, shader, created), 0; }
int CGStateCache::LEQ_FORK(GetDomainShader)(void *data, unsigned __int64 size, unsigned int hash, SGDomainShader &shader, unsigned int &created) { return Get(lock, domainshaders, data, size, hash, shader, created), 0; }
int CGStateCache::LEQ_FORK(GetPixelShader)(void *data, unsigned __int64 size, unsigned int hash, SGPixelShader &shader, unsigned int &created) { return Get(lock, pixelshaders, data, size, hash, shader, created), 0; }
int CGStateCache::LEQ_FORK(GetGeometryShader)(void *, unsigned __int64, unsigned int, SGGeometryShader &, unsigned int &created) { return created = 0; }  // the game has none
void CGStateCache::LEQ_FORK(ReleaseVertexShader)(unsigned int hash, SGVertexShader &shader) { Put(lock, vertexshaders, hash, shader); }
void CGStateCache::LEQ_FORK(ReleaseHullShader)(unsigned int hash, SGHullShader &shader) { Put(lock, hullshaders, hash, shader); }
void CGStateCache::LEQ_FORK(ReleaseDomainShader)(unsigned int hash, SGDomainShader &shader) { Put(lock, domainshaders, hash, shader); }
void CGStateCache::LEQ_FORK(ReleasePixelShader)(unsigned int hash, SGPixelShader &shader) { Put(lock, pixelshaders, hash, shader); }
void CGStateCache::LEQ_FORK(ReleaseGeometryShader)(unsigned int, SGGeometryShader &) {}

template <class T, class H> static int Create(const void *data, unsigned __int64 size, H &shader) { return shader.data = Handle<T>(NLeqVk::CreateProgram(data, size)), 0; }
int CGRawInterface::LEQ_FORK(CreateVertexShader)(void *data, unsigned __int64 size, void *, unsigned __int64, const char *, unsigned int, SGVertexShader &shader)
{
    shader.vsbytecode = data;
    shader.bytecodesize = (unsigned int)size;
    return Create<ID3D11VertexShader>(data, size, shader);
}
int CGRawInterface::LEQ_FORK(CreatePixelShader)(void *data, unsigned __int64 size, void *, unsigned __int64, const char *, unsigned int, const CTable<unsigned int> &, SGPixelShader &shader)
{
    return Create<ID3D11PixelShader>(data, size, shader);
}
int CGRawInterface::LEQ_FORK(CreateComputeShader)(void *data, unsigned __int64 size, void *, unsigned __int64, const char *, unsigned int, SGComputeShader &shader)
{
    return Create<ID3D11ComputeShader>(data, size, shader);
}
int CGRawInterface::LEQ_FORK(CreateHullShader)(void *data, unsigned __int64 size, void *, unsigned __int64, const char *, unsigned int, SGHullShader &shader) { return Create<ID3D11HullShader>(data, size, shader); }
int CGRawInterface::LEQ_FORK(CreateDomainShader)(void *data, unsigned __int64 size, void *, unsigned __int64, const char *, unsigned int, SGDomainShader &shader) { return Create<ID3D11DomainShader>(data, size, shader); }
void CGRawInterface::LEQ_FORK(DestroyVertexShader)(SGVertexShader &shader) { shader.data = nullptr; }
void CGRawInterface::LEQ_FORK(DestroyPixelShader)(SGPixelShader &shader) { shader.data = nullptr; }
void CGRawInterface::LEQ_FORK(DestroyComputeShader)(SGComputeShader &shader) { shader.data = nullptr; }
void CGRawInterface::LEQ_FORK(DestroyHullShader)(SGHullShader &shader) { shader.data = nullptr; }
void CGRawInterface::LEQ_FORK(DestroyDomainShader)(SGDomainShader &shader) { shader.data = nullptr; }
void CGRawInterface::LEQ_FORK(DestroyGeometryShader)(SGGeometryShader &shader) { shader.data = nullptr; }
}
