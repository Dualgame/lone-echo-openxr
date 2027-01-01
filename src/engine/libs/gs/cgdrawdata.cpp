#ifdef LEQ_ANDROID
#include "leq_draws.h"
#endif
#include "engine/libs/gs/cgdrawdata.h"
#include "gs/cgdrawdata.h"
#include "numerics/cmath.h"
#include "gs/gstypes_win7.h"
#include "engine/libs/gs/cgrawinterface.h"
#include "essentials/cglobal.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/gs/cgbonecache.h"
#include "engine/libs/gs/cgrendertargetmanager.h"
#include "engine/libs/gs/cgshadersetresource.h"
#include "engine/libs/gs/data/sgmaterialdata.h"
#include "gs/cgmaterial.h"
#include "engine/libs/essentials/safecast.h"

namespace NRadEngine {
static unsigned __int64 FindOverrideSlot(CSymbol64 inputname, const CTable<SShaderInputData> &inputs)
{
    const unsigned __int64 numinputs = inputs.Used();
    for (unsigned __int64 i = 0; i < numinputs; i++) {
        if (inputs[i].inputname == inputname)
            return inputs[i].slot;
    }
    for (unsigned __int64 i = 0; i < numinputs; i++) {
        if (inputs[i].textureassetid == inputname)
            return inputs[i].slot;
    }
    return (unsigned __int64)-1;
}
}

namespace NRadEngine {
static void PrivExtractInputs(const CGShaderSetInstance &shaderset, EShaderType shadertype, CSimpleTable<const SGShaderInput *> &shaderinputs, CAllocator *cpuallocator)
{
    unsigned __int64 numslots = 0;
    const CTableXT<CGShaderInput> &inputs = shaderset.ShaderInputs(shadertype);
    const unsigned __int64 numinputs = inputs.Used();
    if (numinputs == 0)
        return;
    for (unsigned __int64 i = 0; i < numinputs; i++)
        numslots = CMath::Max<unsigned __int64>(numslots, inputs[i].Data().slot + 1);
    shaderinputs.Init(numslots, 0, cpuallocator);
    shaderinputs.GrowAll();
    for (unsigned __int64 i = 0; i < numslots; i++)
        shaderinputs[i] = nullptr;
    const CGlobal<CGRenderTargetManager> rtmanager(nullptr);
    for (unsigned __int64 i = 0; i < numinputs; i++) {
        const CGShaderInput &input = inputs[i];
        const SShaderInputData &inputdata = input.Data();
        if (inputdata.IsTextureResourceType()) {
            if (inputdata.engineresource == 0)
                shaderinputs[inputdata.slot] = input.Texture().Texture();
            else
                shaderinputs[inputdata.slot] = rtmanager->FindTexture(inputdata.inputname);
        } else {
            RAD_ASSERT(inputdata.engineresource);
            shaderinputs[inputdata.slot] = rtmanager->FindBuffer(inputdata.inputname);
        }
    }
}
}

namespace NRadEngine {
template <class CGDrawStateT>
void SetSamplerStates(::NRadEngine::SGThreadContext &context, const ::NRadEngine::CSimpleTable<::NRadEngine::SGSamplerState> &samplerstates, ::NRadEngine::SGSamplerState *cachedsamplerstates, unsigned __int64 numsamplers)
{
    int minslot = 16;
    int maxslot = -1;
    for (int i = 0; i < (int)numsamplers; i++) {
        if (cachedsamplerstates[i].data != samplerstates[i].data) {
            cachedsamplerstates[i] = samplerstates[i];
            minslot = ::NRadEngine::CMath::Min(minslot, i);
            maxslot = ::NRadEngine::CMath::Max(maxslot, i);
        }
    }
    if (maxslot > -1) {
        unsigned int startslot = (unsigned int)minslot;
        unsigned int count = (unsigned int)(maxslot - minslot + 1);
        const ::NRadEngine::SGSamplerState *samplers = &samplerstates[minslot];
        CGDrawStateT::SetSamplers(context, startslot, count, samplers);
    }
}

}

namespace NRadEngine {
template <class CGDrawStateT>
void SetShaderInputs(SGThreadContext &context, const CSimpleTable<const SGShaderInput *> &inputs_, SGShaderInput *cachedinputs, unsigned __int64 maxinputslot)
{
    SGShaderInput inputs[57];
    for (unsigned __int64 i = 0; i < maxinputslot; i++) {
        if (inputs_[i])
            inputs[i] = *inputs_[i];
    }
    int minslot = 57;
    int maxslot = -1;
    const int numinputs = (int)maxinputslot;
    for (int i = 0; i < numinputs; i++) {
        if (cachedinputs[i] != inputs[i]) {
            minslot = CMath::Min(minslot, i);
            maxslot = CMath::Max(maxslot, i);
            cachedinputs[i] = inputs[i];
        }
    }
    if (maxslot > -1) {
        const unsigned int startslot = (unsigned int)minslot;
        const unsigned int count = (unsigned int)(maxslot - minslot + 1);
        const SGShaderInput *inputstoset = &inputs[minslot];
        CGDrawStateT::SetShaderInputs(context, startslot, count, inputstoset);
    }
}

}

namespace NRadEngine {
unsigned __int64 CGDrawDataBase::AddConstantBuffer(EUpdateFrequency slot, unsigned __int64 sz, unsigned int dynamic, void *initdata, unsigned int bindflags_, CAllocator &allocator) {
    SGConstantBufferInit init;
    init.dynamic = dynamic;
    init.lifetime = ePersistent;
    init.attach = 0;
    init.data = initdata;
    init.size = sz;
    init.slot = slot;
    constantbuffers[numcbuffers].Initialize(init, allocator);
    bindflags[numcbuffers] = uint8_(bindflags_);
    numcbuffers++;
    return numcbuffers - 1;
}
}

namespace NRadEngine {
unsigned int CGDrawDataBase::CalcInstanceCount(unsigned int viewportidx, unsigned int instvisidx) const
{
    unsigned int count;
    if (insttype == eInstancedVis) {
        count = instvis.instcounts[instvisidx];
        if (flags.True(8) && instvis.dithercounts) {
            if (flags.True(0x10))
                count = instvis.dithercounts[viewportidx];
            else
                count -= instvis.dithercounts[viewportidx];
        }
    } else {
        count = numinstances;
    }
    if (viewportidx == 0 && flags.True(4))
        return count * 2;
    return count;
}
}

namespace NRadEngine {
void CGDrawDataBase::AddGlobalConstantBuffer(const CGBuffer *buffer, unsigned int bindflags_)
{
    globalconstantbuffers[numgcbuffers] = buffer;
    bindglobalflags[numgcbuffers] = uint8_(bindflags_);
    ++numgcbuffers;
}
}

namespace NRadEngine {
void CGDrawDataBase::OverrideGlobalConstantBuffer(unsigned int index, const CGBuffer *buffer)
{
    globalconstantbuffers[index] = buffer;
}
}

namespace NRadEngine {
CGDrawDataBase::CGDrawDataBase()
    : shaderset(nullptr),
      insttype(eDefault),
      flags(0),
      numgcbuffers(0),
      numcbuffers(0),
      padding{},
      permutation(0)
{
    numinstances = 1;
}
}

namespace NRadEngine {
void GetVertexAttributeName(unsigned int attribute, unsigned int index, CFixedStringT<128> &name) {
    if (attribute == 0) {
        name = "positions";
    } else if (attribute == 2) {
        name = "normals";
    } else if (attribute == 3) {
        name = "tangents";
    } else if (attribute == 1) {
        if (index == 0)
            name = "vertex colors";
        else if (index == 1)
            name = "vertex layer blend";
    } else if (attribute == 6) {
        name = "skinning weights";
    } else if (attribute == 5) {
        name = "skinning bone indices";
    } else if (attribute == 4) {
        if (index <= 3)
            name.SPrintF("texture coordinate set %u", index);
        else if (index == 4)
            name = "lightmap UVs";
        else if (index == 5)
            name = "flipbook blend info";
    } else if (attribute == 10) {
        name = "instancing data";
    } else {
        name = "UNKNOWN";
    }
}

int CGDrawDataBase::Initialize(const SGDrawDataInit& init) {
    flags.SetTo(2,init.indexed);
    flags.SetTo(8,init.prepassdraw);
    flags.SetTo(16,init.prepassdraw && (init.permutation & 0x2000000));
    flags.SetTo(4,init.stereoinstancing);
    flags.SetTo(32,init.initvbdesc);
    shaderset=init.shaderset;
    numcbuffers=0;
    permutation=init.permutation;
    flags.Set(1);
    return 0;
}
}

namespace NRadEngine {
int CGDrawDataBase::Shutdown()
{
    for (unsigned __int64 i = 0; i < numcbuffers; i++)
        constantbuffers[i].Shutdown();
    numgcbuffers = 0;
    numcbuffers = 0;
    flags = 0;
    return 0;
}
}

namespace NRadEngine {
void CGDrawDataBase::Render(::NRadEngine::SGThreadContext &context) const
{
    for (unsigned __int64 i = 0; i < numcbuffers; ++i)
        constantbuffers[i].ConstantBufferBind(context, bindflags[i]);

    for (unsigned __int64 i = 0; i < numgcbuffers; ++i)
        globalconstantbuffers[i]->ConstantBufferBind(context, bindglobalflags[i]);
}
}

namespace NRadEngine {

void CGDrawDataBase::ResetCachedState()
{
    cachedvs = SGVertexShader();
    cachedps.data = nullptr;

    CGVertexState::ResetCachedState();
    CGHullState::ResetCachedState();
    CGDomainState::ResetCachedState();
    CGGeometryState::ResetCachedState();
    CGPixelState::ResetCachedState();
}
}

namespace NRadEngine {
void CGPixelState::InitEmptyPixelShaderState() { pshader = SGPixelShader(); }

CGDrawState::CGDrawState() {
}
}

namespace NRadEngine {
CGDrawState::~CGDrawState() {}
}

namespace NRadEngine {
void CGDrawState::OverrideBuffer(const SGBufferInput *buffer, unsigned __int64 slot)
{
    RAD_ASSERT(slot < 57);
    RAD_ASSERT(buffer);
    shaderinputs[slot] = buffer;
}
}

namespace NRadEngine {
int CGDrawState::ExtractInputs(const CGShaderSetInstance &shaderset, EShaderType shadertype, CAllocator *cpuallocator)
{
    PrivExtractInputs(shaderset, shadertype, shaderinputs, cpuallocator);
    const CGlobal<CGRenderTargetManager> rtmanager(nullptr);
    const CTable<SSamplerData> &samplers = shaderset.ShaderSet().Samplers(shadertype);
    const unsigned __int64 numsamplers = samplers.Used();
    if (numsamplers) {
        samplerstates.Init(numsamplers, 0, cpuallocator);
        samplerstates.GrowAll();
        for (unsigned __int64 i = 0; i < numsamplers; i++) {
            const SSamplerData &data = samplers[i];
            if (data.enginesampler) {
                const SGSamplerState *state = rtmanager->FindSampler(data.name);
                if (!state)
                    return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgdrawdata.cpp", 663, RAD_SYM("RAD:CODE ERROR"), "Couldn't find sampler %s on shader %s", data.name.String(), shaderset.PermutationID().String());
                samplerstates[data.slot] = *state;
            } else {
                samplerstates[data.slot] = CGRawInterface::GetSampler(data);
            }
        }
    }
    if (shaderinputs.Used() > 57)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgdrawdata.cpp", 675, RAD_SYM("RAD:CODE ERROR"), "Too many shader inputs in material %s", shaderset.PermutationID().String());
    if (samplers.Used() > 16)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgdrawdata.cpp", 681, RAD_SYM("RAD:CODE ERROR"), "Too many samplers in material %s", shaderset.PermutationID().String());
    return 0;
}
}

namespace NRadEngine {

int CGVertexState::Initialize(const CGShaderSetInstance &shaderset, const CGBoneCache *bonecache, CAllocator *cpuallocator)
{
    RAD_CHECK_RETURN(ExtractInputs(shaderset, eVertexShader, cpuallocator));
    const CGShaderProgram &program = shaderset.ShaderSet().Shader(eVertexShader);
    vshader = program.VS();
    if ((program.Permutation() & 0x40) && bonecache) {
        skinningenabled = 1;
        const CTable<SShaderInputData> &inputs = shaderset.ShaderSet().ShaderInputs(eVertexShader);
        const SGBufferInput *currview = bonecache->BoneBuffer();
        const SGBufferInput *prevview = bonecache->BoneBufferPrev();
        const SGBufferInput *vectview = bonecache->BoneBufferVect();
        const unsigned __int64 currviewslot = FindOverrideSlot(RAD_SYM("k_bone_cache_curr"), inputs);
        const unsigned __int64 prevviewslot = FindOverrideSlot(RAD_SYM("k_bone_cache_prev"), inputs);
        const unsigned __int64 vectviewslot = FindOverrideSlot(RAD_SYM("k_bone_cache_vect"), inputs);
        if (currviewslot != (unsigned __int64)-1)
            OverrideBuffer(currview, currviewslot);
        if (prevviewslot != (unsigned __int64)-1)
            OverrideBuffer(prevview, prevviewslot);
        if (vectviewslot != (unsigned __int64)-1)
            OverrideBuffer(vectview, vectviewslot);
    }
    return 0;
}
}

namespace NRadEngine {
void CGVertexState::Apply(SGThreadContext &context) const
{
    const unsigned __int64 maxinputslot = shaderinputs.Used();
    if (maxinputslot > 0)
        ::NRadEngine::SetShaderInputs<CGVertexState>(context, shaderinputs, cachedinputs, maxinputslot);
    const unsigned __int64 numsamplers = samplerstates.Used();
    if (numsamplers > 0)
        SetSamplerStates<CGVertexState>(context, samplerstates, cachedsamplerstates, numsamplers);
}
}

namespace NRadEngine {
void CGVertexState::ResetCachedState()
{
    for (int i = 0; i < 57; i++)
        cachedinputs[i].data = nullptr;
    for (int i = 0; i < 16; i++)
        cachedsamplerstates[i].data = nullptr;
}
}

namespace NRadEngine {
void CGVertexState::Shutdown()
{
    CGDrawState::Shutdown();
    skinningenabled = 0;
}
}

namespace NRadEngine {
int CGHullState::Initialize(const CGShaderSetInstance &shaderset, CAllocator *)
{
    const CGShaderProgram &program = shaderset.ShaderSet().Shader(eHullShader);
    if (program.Initialized())
        hshader = program.HS();
    return 0;
}
}

namespace NRadEngine {
void CGHullState::Apply(SGThreadContext &context) const
{
    const unsigned __int64 maxinputslot = shaderinputs.Used();
    if (maxinputslot > 0)
        ::NRadEngine::SetShaderInputs<CGHullState>(context, shaderinputs, cachedinputs, maxinputslot);
    const unsigned __int64 numsamplers = samplerstates.Used();
    if (numsamplers > 0)
        SetSamplerStates<CGHullState>(context, samplerstates, cachedsamplerstates, numsamplers);
}
}

namespace NRadEngine {
void CGHullState::ResetCachedState()
{
    for (int i = 0; i < 57; i++)
        cachedinputs[i].data = nullptr;
    for (int i = 0; i < 16; i++)
        cachedsamplerstates[i].data = nullptr;
}
}

namespace NRadEngine {
int CGDomainState::Initialize(const CGShaderSetInstance &shaderset, CAllocator *cpuallocator)
{
    const CGShaderProgram &program = shaderset.ShaderSet().Shader(eDomainShader);
    if (program.Initialized()) {
        dshader = program.DS();
        RAD_CHECK_RETURN(ExtractInputs(shaderset, eDomainShader, cpuallocator));
    }
    return 0;
}
}

namespace NRadEngine {
void CGDomainState::Apply(SGThreadContext &context) const
{
    const unsigned __int64 maxinputslot = shaderinputs.Used();
    if (maxinputslot > 0)
        ::NRadEngine::SetShaderInputs<CGDomainState>(context, shaderinputs, cachedinputs, maxinputslot);
    const unsigned __int64 numsamplers = samplerstates.Used();
    if (numsamplers > 0)
        SetSamplerStates<CGDomainState>(context, samplerstates, cachedsamplerstates, numsamplers);
}
}

namespace NRadEngine {
void CGDomainState::ResetCachedState()
{
    for (int i = 0; i < 57; i++)
        cachedinputs[i].data = nullptr;
    for (int i = 0; i < 16; i++)
        cachedsamplerstates[i].data = nullptr;
}
}

namespace NRadEngine {
int CGGeometryState::Initialize(const CGShaderSetInstance &shaderset, unsigned int enablestreamout, const SGVertexShader &vshader, const CGVertexBuffer &streamoutvb, CAllocator *cpuallocator)
{
    const CGShaderProgram &program = shaderset.ShaderSet().Shader(eGeometryShader);
    if (program.Initialized()) {
        gshader = program.GS();
        RAD_CHECK_RETURN(ExtractInputs(shaderset, eGeometryShader, cpuallocator));
    } else if (enablestreamout) {
        streamout = 1;
        InitStreamOutData(vshader, streamoutvb);
    }
    return 0;
}
}

namespace NRadEngine {
void CGGeometryState::Shutdown()
{
    CGDrawState::Shutdown();
    if (streamout)
        ShutdownStreamOutData();
}
}

namespace NRadEngine {
void CGGeometryState::Apply(SGThreadContext &context) const
{
    const unsigned __int64 maxinputslot = shaderinputs.Used();
    if (maxinputslot > 0)
        ::NRadEngine::SetShaderInputs<CGGeometryState>(context, shaderinputs, cachedinputs, maxinputslot);
    const unsigned __int64 numsamplers = samplerstates.Used();
    if (numsamplers > 0)
        SetSamplerStates<CGGeometryState>(context, samplerstates, cachedsamplerstates, numsamplers);
    if (streamout)
        ApplyStreamOutData();
}
}

namespace NRadEngine {
void CGGeometryState::ResetCachedState()
{
    for (int i = 0; i < 57; i++)
        cachedinputs[i].data = nullptr;
    for (int i = 0; i < 16; i++)
        cachedsamplerstates[i].data = nullptr;
}
}

namespace NRadEngine {
void CGPixelState::SetPixelShaderInputs(SGThreadContext &context) const
{
    const unsigned __int64 maxinputslot = shaderinputs.Used();
    if (maxinputslot > 0)
        ::NRadEngine::SetShaderInputs<CGPixelState>(context, shaderinputs, cachedinputs, maxinputslot);
    const unsigned __int64 numsamplers = samplerstates.Used();
    if (numsamplers > 0)
        SetSamplerStates<CGPixelState>(context, samplerstates, cachedsamplerstates, numsamplers);
}
}

namespace NRadEngine {
CGPixelState::~CGPixelState() {}
}

namespace NRadEngine {
int CGPixelState::Initialize(const CGShaderSetInstance &shaderset, const CGMaterial &material, unsigned int applyblendstate, CAllocator *cpuallocator)
{
    blendmode = applyblendstate ? material.BlendMode() : 0xffffffff;
    const CGShaderProgram &program = shaderset.ShaderSet().Shader(ePixelShader);
    if (!program.Initialized())
        return 0;
    RAD_CHECK_RETURN(ExtractInputs(shaderset, ePixelShader, cpuallocator));
    pshader = program.PS();
    return 0;
}
}

namespace NRadEngine {
void CGPixelState::Apply(SGThreadContext &context) const
{
    if (blendmode != 0xffffffff)
        CGRawInterface::SetBlendMode(context, (EBlendMode)blendmode);
    if (pshader.IsNull())
        return;
    SetPixelShaderInputs(context);
}
}

namespace NRadEngine {
void CGPixelState::ResetCachedState()
{
    for (int i = 0; i < 57; i++)
        cachedinputs[i].data = nullptr;
    for (int i = 0; i < 16; i++)
        cachedsamplerstates[i].data = nullptr;
}
}

namespace NRadEngine {
void CGDrawData::GetMaterialProperties(const CGMaterial &material) {
    matpropdata = material.GetMaterialProperties(permutation, matpropsize);
    if (matpropsize) {
        SGConstantBufferInit init;
        init.slot = 8;
        init.size = matpropsize;
        init.dynamic = 1;
        init.lifetime = eTemporary;
        matpropbuffer.Initialize(init, CMemoryContext::Gpu());
    }
}
}

namespace NRadEngine {
CGDrawData::CGDrawData() : hstate(nullptr), dstate(nullptr), gstate(nullptr), matpropsize(0) {}
}

namespace NRadEngine {

int CGDrawData::Initialize(const SGDrawDataInit &init)
{
    RAD_CHECK_RETURN(CGDrawDataBase::Initialize(init));
    CAllocator *cpuallocator = init.cpuallocator;
    RAD_CHECK_RETURN(vstate.Initialize(*shaderset, init.bonecache, cpuallocator));
    const CGShaderSet &sset = shaderset->ShaderSet();
    if (sset.Shader(eHullShader).Initialized()) {
        hstate = RAD_NEW(CGHullState)();
        RAD_CHECK_RETURN(hstate->Initialize(*shaderset, cpuallocator));
    }
    if (sset.Shader(eDomainShader).Initialized()) {
        dstate = RAD_NEW(CGDomainState)();
        RAD_CHECK_RETURN(dstate->Initialize(*shaderset, cpuallocator));
    }
    if (sset.Shader(eGeometryShader).Initialized()) {
        gstate = RAD_NEW(CGGeometryState)();
        RAD_CHECK_RETURN(gstate->Initialize(*shaderset, init.streamout, vstate.VertexShader(), init.streamoutvb, cpuallocator));
    }
    RAD_CHECK_RETURN(pstate.Initialize(*shaderset, *init.material, init.applyblendstate, cpuallocator));
    RAD_CHECK_RETURN(ExtractPrimData(init.vb, init.ib, init.primtype, init.renderstate, init.initvbdesc, 0, init.gpuallocator));
    GetMaterialProperties(*init.material);
    return 0;
}
}

namespace NRadEngine {

void CGHullState::Shutdown() { CGDrawState::Shutdown(); }

void CGDomainState::Shutdown() { CGDrawState::Shutdown(); }

void CGPixelState::Shutdown() { CGDrawState::Shutdown(); }

int CGDrawData::Shutdown(CAllocator &allocator)
{
#ifdef LEQ_ANDROID
    ::NLeq::DrawForget(this);
#endif
    ShutdownPS(allocator);
    RAD_CHECK_RETURN(CGDrawDataBase::Shutdown());
    matpropbuffer.Shutdown();
    vstate.Shutdown();
    if (hstate) {
        hstate->Shutdown();
        RAD_DELETE(hstate);
    }
    hstate = nullptr;
    if (dstate) {
        dstate->Shutdown();
        RAD_DELETE(dstate);
    }
    dstate = nullptr;
    if (gstate) {
        gstate->Shutdown();
        RAD_DELETE(gstate);
    }
    gstate = nullptr;
    pstate.Shutdown();
    return 0;
}
}

namespace NRadEngine {
void CGDrawData::OverrideTexture(const SGTexture *overridetexture, unsigned __int64 slot, EShaderType shadertype)
{
    if (shadertype == ePixelShader)
        pstate.shaderinputs[slot] = overridetexture;
    else if (shadertype == eVertexShader)
        vstate.shaderinputs[slot] = overridetexture;
    else if (shadertype == eHullShader) {
        if (hstate)
            hstate->shaderinputs[slot] = overridetexture;
    } else if (shadertype == eDomainShader) {
        if (dstate)
            dstate->shaderinputs[slot] = overridetexture;
    } else if (shadertype == eGeometryShader) {
        if (gstate)
            gstate->shaderinputs[slot] = overridetexture;
    }
}
}
namespace NRadEngine {
void CGDrawData::OverrideBuffer(const SGBufferInput *overridebuffer, unsigned __int64 slot, EShaderType shadertype)
{
    if (shadertype == ePixelShader)
        pstate.shaderinputs[slot] = overridebuffer;
    else if (shadertype == eVertexShader)
        vstate.shaderinputs[slot] = overridebuffer;
    else if (shadertype == eHullShader) {
        if (hstate)
            hstate->shaderinputs[slot] = overridebuffer;
    } else if (shadertype == eDomainShader) {
        if (dstate)
            dstate->shaderinputs[slot] = overridebuffer;
    } else if (shadertype == eGeometryShader) {
        if (gstate)
            gstate->shaderinputs[slot] = overridebuffer;
    }
}
}

namespace NRadEngine {
unsigned __int64 CGDrawData::FindOverrideSlot(CSymbol64 inputname, EShaderType shadertype)
{
    const CTable<SShaderInputData> &inputs = shaderset->ShaderSet().ShaderInputs(shadertype);
    return NRadEngine::FindOverrideSlot(inputname, inputs);
}
}

namespace NRadEngine {
unsigned int CGDrawData::OverrideTexture(const SGTexture *overridetexture, CSymbol64 inputname, EShaderType shadertype)
{
    const unsigned __int64 slot = FindOverrideSlot(inputname, shadertype);
    if (slot != (unsigned __int64)-1) {
        OverrideTexture(overridetexture, slot, shadertype);
        return 1;
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int CGDrawData::OverrideBuffer(const SGBufferInput *buffer, CSymbol64 name, EShaderType shadertype) {
    const unsigned __int64 slot = FindOverrideSlot(name, shadertype);
    if (slot != (unsigned __int64)-1) {
        OverrideBuffer(buffer, slot, shadertype);
        return 1;
    }
    return 0;
}
}

namespace NRadEngine {

void CGDrawData::Render(SGThreadContext &context, unsigned int viewportidx, unsigned int instvisidx) const
{
    CGDrawDataBase::Render(context);
    const unsigned int hastess = hstate && dstate;
    const unsigned int hasgs = gstate != nullptr;
    if (hastess || hasgs)
        CGRawInterface::SetActiveShaderStages(context, hastess, hasgs);
    if (hastess) {
        CGRawInterface::SetTessellationShaders(context, vstate.VertexShader(), hstate->HullShader(), dstate->DomainShader(), 0);
        vstate.Apply(context);
        hstate->Apply(context);
        dstate->Apply(context);
        cachedvs = SGVertexShader();
    } else {
        if (cachedvs != vstate.VertexShader()) {
            cachedvs = vstate.VertexShader();
            CGRawInterface::SetVertexShader(context, cachedvs);
        }
        vstate.Apply(context);
    }
    if (hasgs) {
        CGRawInterface::SetGeometryShader(context, gstate->GeometryShader());
        gstate->Apply(context);
    }
    if (cachedps != pstate.PixelShader()) {
        cachedps = pstate.PixelShader();
        CGRawInterface::SetPixelShader(context, cachedps);
    }
    pstate.Apply(context);
    if (matpropsize) {
        const_cast<CGBuffer &>(matpropbuffer).MapAndSetData(matpropdata, matpropsize);
        matpropbuffer.ConstantBufferBind(context, 0x11);
    }
    RenderPS(context, viewportidx, instvisidx);
    if (hastess)
        CGRawInterface::UnbindTessellationShaders(context);
    if (hasgs)
        CGRawInterface::UnbindGeometryShader(context);
    if (hastess || hasgs)
        CGRawInterface::SetActiveShaderStages(context, 0, 0);
}
}

namespace NRadEngine {
unsigned int CGDrawData::BlendMode() const
{
    return pstate.blendmode;
}
}

namespace NRadEngine {
int CGDynamicDrawData::Initialize(const SGDrawDataInit &init)
{
    RAD_CHECK_RETURN(CGDrawDataBase::Initialize(init));
    flags.Clear(0x20);
    RAD_CHECK_RETURN(vstate.Initialize(*shaderset, init.bonecache, init.cpuallocator));
    RAD_CHECK_RETURN(pstate.Initialize(*shaderset, *init.material, init.applyblendstate, init.cpuallocator));
    GetMaterialProperties(*init.material);
    renderstate = init.renderstate;
    return 0;
}
}

namespace NRadEngine {
void CGDynamicDrawData::UpdateDrawParams(const CGVertexBuffer &vb, const CGIndexBuffer &ib, EPrimType ptype)
{
    OutputError(ExtractPrimData(vb, ib, ptype, renderstate, 1, 1, 0), NWriteLog::eError);
}
}

namespace NRadEngine {
::NRadEngine::SGShaderInput CGHullState::cachedinputs[57];
::NRadEngine::SGShaderInput CGGeometryState::cachedinputs[57];
::NRadEngine::SGPixelShader CGDrawDataBase::cachedps;
::NRadEngine::SGShaderInput CGDomainState::cachedinputs[57];
::NRadEngine::SGVertexShader CGDrawDataBase::cachedvs;
::NRadEngine::SGSamplerState CGHullState::cachedsamplerstates[16];
::NRadEngine::SGSamplerState CGVertexState::cachedsamplerstates[16];
::NRadEngine::SGSamplerState CGGeometryState::cachedsamplerstates[16];
::NRadEngine::SGSamplerState CGPixelState::cachedsamplerstates[16];
::NRadEngine::SGSamplerState CGDomainState::cachedsamplerstates[16];
::NRadEngine::SGShaderInput CGPixelState::cachedinputs[57];
::NRadEngine::SGShaderInput CGVertexState::cachedinputs[57];
}
