#ifdef LEQ_ANDROID
#include "leq_test.h"
#include <sys/system_properties.h>
#endif
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/numerics/c2vector.h"
#include <stddef.h>
#include "gs/cgrenderpasses.h"
#include "gs/cgrawinterface.h"
#include "gs/cgrenderconfig.h"
#include "gs/cgdrawdata.h"
#include "gs/cgrenderpool.h"
#include "gs/cgrenderer.h"
#include "gs/gstypes_win7.h"
#include "gs/cglightinstance.h"
#include "gs/cgs.h"
#include "gs/cgshadowmappool.h"
#include "essentials/cglobal.h"
#include "gs/cgrenderpass.h"
#include "gs/cgdepthstencilstate.h"
#include "gs/gstypes.h"
#include "numerics/c4vector.h"
#include "presence/cpresence.h"
#include "essentials/csymbol64.h"
#include "numerics/c44matrix.h"
#include "gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "numerics/cmath.h"
#include "gs/cgrendertargetstate.h"
#include "gs/cgfullscreeneffect.h"
#include "gs/cgrendertargetmanager.h"
#include "engine/libs/gs/compute/cgresolve.h"
#include "gs/cgstandaloneshader.h"
#include "gs/cgengineuniforms.h"
#include "essentials/cmemorycontext.h"
#include "essentials/safecast.h"
#include "engine/libs/archive/carchive.h"
#include "error/errormacros.h"
#include "gs/cgengineresources.h"
#include "engine/libs/vr/cvr.h"
#include "gs/cgengineresources.h"
#include "engine/libs/vr/cvr.h"
#include "gs/cgrendertarget.h"
#include "gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/gs/compute/cggaussianblurcs.h"
#include "engine/libs/gui/gui.h"
namespace NRadEngine {
static void MakeRenderPoolState(CGRenderPool::ERenderPool pool, const CGRenderTargetState & rtstate, ERasterizerState rsstate, unsigned int dsstate, EBlendMode blendmode);
}

namespace NRadEngine {
struct SGFinalDisplayConstants {
public:
    float displaygamma;
    float vrdisplaywarp;
    ::NRadEngine::C2Vector vrdisplayscaleinv;
    float aspectratio;
    float viewportfade;
    ::NRadEngine::C2Vector vpfraction;
    ::NRadEngine::C2Vector uvclamp;
};
}
static_assert(sizeof(::NRadEngine::SGFinalDisplayConstants) == 40, "sizeof NRadEngine::SGFinalDisplayConstants");
static_assert(offsetof(::NRadEngine::SGFinalDisplayConstants, displaygamma) == 0, "offsetof NRadEngine::SGFinalDisplayConstants::displaygamma");
static_assert(offsetof(::NRadEngine::SGFinalDisplayConstants, vrdisplaywarp) == 4, "offsetof NRadEngine::SGFinalDisplayConstants::vrdisplaywarp");
static_assert(offsetof(::NRadEngine::SGFinalDisplayConstants, vrdisplayscaleinv) == 8, "offsetof NRadEngine::SGFinalDisplayConstants::vrdisplayscaleinv");
static_assert(offsetof(::NRadEngine::SGFinalDisplayConstants, aspectratio) == 16, "offsetof NRadEngine::SGFinalDisplayConstants::aspectratio");
static_assert(offsetof(::NRadEngine::SGFinalDisplayConstants, viewportfade) == 20, "offsetof NRadEngine::SGFinalDisplayConstants::viewportfade");
static_assert(offsetof(::NRadEngine::SGFinalDisplayConstants, vpfraction) == 24, "offsetof NRadEngine::SGFinalDisplayConstants::vpfraction");
static_assert(offsetof(::NRadEngine::SGFinalDisplayConstants, uvclamp) == 32, "offsetof NRadEngine::SGFinalDisplayConstants::uvclamp");
#include "engine/libs/scene/ccanvas.h"
#include "gs/guitypes.h"
#include "gs/cguirenderer.h"
#include "gs/compute/cgcomputeanimation.h"
#include "gs/compute/cgcomputelighting.h"
#include "gs/compute/cgdof.h"
#include "gs/compute/cglensflares.h"

#include "engine/libs/gs/cgdyninstancemanager.h"
#include "engine/libs/gs/compute/cggpupsystemrenderer.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/gs/cgrendertexture.h"
#include "engine/libs/gs/cgdrawdata.h"
#include "engine/libs/gs/cggpulabel.h"
#include "engine/libs/numerics/c2ivector.h"
#include "engine/libs/numerics/c4ivector.h"
#include "engine/libs/gs/cgbuffer.h"
namespace NRadEngine {
static unsigned int EnableMotionBlur(unsigned __int64 viewportidx);
}

namespace NRadEngine {
static unsigned int EnableMotionBlur(unsigned __int64 viewportidx)
{
    return CGlobal<CGEngineUniforms<SGPerFrameUniforms> >::Instance()->Uniforms().k_motion_blur_amount.x > 0.0f && CGRenderConfig::EnableMotionBlur();
}
}
namespace NRadEngine {
static unsigned int EnableDOF(unsigned __int64 viewportidx);
}

namespace NRadEngine {
static unsigned int EnableDOF(unsigned __int64 viewportidx)
{
    const CGFullScreenEffectSettings &settings = *CGlobal<CGFullScreenEffectSettings>::Instance();
    return (settings.dof.bluramount > 0.0f
        || (settings.altdof.bluramount > 0.0f && settings.altdof.flags.True(1))
        || (settings.fog.bluramount > 0.0f && settings.fog.color.a > 0.0f)
        || (settings.altfog.bluramount > 0.0f && settings.altfog.color.a > 0.0f && settings.altfog.flags.True(1)))
        && CGRenderConfig::EnableDepthOfField();
}
}

namespace NRadEngine {
static unsigned int EnableLensFlares(unsigned __int64 viewportidx)
{
    if (!CGRenderConfig::EnableLensFlares())
        return 0;
    const CGFullScreenEffectSettings &fssettings = *CGlobal<CGFullScreenEffectSettings>::Instance();
    return fssettings.lensflare.magnitude != 0.0f || (fssettings.altlensflare.magnitude != 0.0f && fssettings.altlensflare.flags.True(1));
}
}
namespace NRadEngine {
static unsigned int EnableFXAA();
}

namespace NRadEngine {
static unsigned int EnableFXAA()
{
    return (CGlobal<CGFullScreenEffectSettings>::Instance()->fxaa.mode && CGRenderConfig::EnableFXAA()) || CGRenderConfig::SharpeningAmount() > 0.0f;
}
}

namespace NRadEngine {
static unsigned int AltFXEnabled()
{
    if (CGlobal<CGEngineUniforms<SGPerFrameUniforms> >::Instance()->Uniforms().k_enable_alt_fx && CGRenderConfig::EnableAltFX())
        return 1;
    return 0;
}
}

namespace NRadEngine {
static void MakeRenderPoolState(CGRenderPool::ERenderPool pool, const CGRenderTargetState & rtstate, ERasterizerState rsstate, unsigned int dsstate, EBlendMode blendmode)
{
    SGRenderStateDesc desc;
    desc.rsstate = rsstate;
    desc.dsstate = dsstate;
    desc.blendmode = blendmode;
    rtstate.FillOutRenderState(desc);
    CGRenderer::SetRenderPoolState(pool, desc);
}
}

namespace NRadEngine {
unsigned int GetInstanceVisIndexMain(unsigned __int64);
unsigned int GetInstanceVisIndexShadow(unsigned __int64);
unsigned int GetInstanceVisIndexCascade(unsigned __int64, unsigned __int64, unsigned __int64);

void CalcVisibilitySlots(CSimpleTable<unsigned int> &visindices, CSimpleTable<C44Matrix> &viewproj, const CGRenderer &renderer)
{
    const CGlobal<CGShadowMapPool> shadowpool(0);
    const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();

    const CFixedTable<CGLightInstance *, 16> &shadowlights = shadowpool->ShadowLights();
    for (const CGLightInstance *light : shadowlights) {
        if (light->NeedsShadowDraw()) {
            visindices.Grow(GetInstanceVisIndexShadow(light->ShadowMapIndex()));
            viewproj.Grow(light->ShadowViewProj());
        }
    }

    const CFixedTable<CGLightInstance *, 16> &cascadelights = shadowpool->CascadeLights();
    for (const CGLightInstance *light : cascadelights) {
        if (light->NeedsShadowDraw()) {
            const unsigned int smidx = light->ShadowMapIndex();
            for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx) {
                for (unsigned int cascadeidx = 0; cascadeidx < 4; ++cascadeidx) {
                    visindices.Grow(GetInstanceVisIndexCascade(vpidx, smidx, cascadeidx));
                    viewproj.Grow(shadowpool->CascadeViewProj(vpidx, smidx, cascadeidx));
                }
            }
        }
    }

    for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx) {
        visindices.Grow(GetInstanceVisIndexMain(vpidx));
        viewproj.Grow(renderer.GetViewProj(vpidx, (ERenderView)2));
    }
}
}

namespace NRadEngine {
void CalcVisibilitySlots(CSimpleTable<unsigned int> &visindices, CSimpleTable<C44Matrix> &viewproj, const CGRenderer &renderer);
unsigned int GetNumInstanceVisBuffers();

void ComputeDynamicInstanceVisibility(unsigned __int64 viewportidx, const CGRenderer &renderer, SGThreadContext &context)
{
    CGVertexState::ClearVertexInputs(context);

    const unsigned int numvisbuffers = GetNumInstanceVisBuffers();
    CSimpleTable<unsigned int> visindices;
    CSimpleTable<C44Matrix> viewproj;
    visindices.AllocTemp(CThreadData<CStackAllocator, 0>::Instance_(), numvisbuffers);
    viewproj.AllocTemp(CThreadData<CStackAllocator, 0>::Instance_(), numvisbuffers);
    CalcVisibilitySlots(visindices, viewproj, renderer);

    const unsigned int numslots = (unsigned int)visindices.Used();
    if (CGlobal<CGDynInstanceManager>::Valid())
        CGlobal<CGDynInstanceManager>::Instance()->ComputeInstanceVisibility(context, numslots, visindices.Get(), viewproj.Get());

    const C3Vector &eyepos = renderer.GetViewInv(viewportidx, eRenderViewMono).Row3AsVec3();
    CGlobal<CGGPUPSystemRenderer>::Instance()->RenderPrepareInstanceBuffers(context, numslots, visindices.Get(), viewproj.Get(), eyepos);

    visindices.FreeTemp();
    viewproj.FreeTemp();
}
}

namespace NRadEngine {
const unsigned int kTMPermutations[8] = { 0x8, 0x18, 0x18, 0x18, 0x28, 0x408, 0x808, 0x808 };
const unsigned int kFXAAPermutations[kNumFXAAModes] = { 0x8, 0x18, 0x28, 0x408, 0x808, 0x1008, 0x2008 };

static void AddToneMappingPermutations(CGFullScreenEffect &effect)
{
    for (unsigned __int64 i = 0; i <= 1; ++i) {
        for (unsigned __int64 j = 0; j <= 1; ++j) {
            for (unsigned __int64 k = 0; k <= 1; ++k) {
                unsigned int permutation = 0;
                permutation |= j ? 0x200000 : 0;
                permutation |= i ? 0x2000 : 0;
                if (k && CGRenderConfig::EnableAltFX())
                    permutation |= 0x800000;
                else if (k && CGRenderConfig::VREnabled())
                    permutation |= 0x2000000;
                for (unsigned __int64 idx = 0; idx < 8; ++idx)
                    effect.AddPermutation(kTMPermutations[idx] | permutation);
                effect.AddPermutation(permutation | 0x1008);
            }
        }
    }
}
}
namespace NRadEngine {
extern const CSymbol64 kDefaultDepth;
}
namespace NRadEngine {
extern const CSymbol64 kDefaultDepth;
}
namespace NRadEngine {
extern const CSymbol64 kDefaultDepth;
}
namespace NRadEngine {
extern const CSymbol64 kMainPassMap;
}
namespace NRadEngine {
extern const CSymbol64 kMainPassMap;
}
namespace NRadEngine {
extern const CSymbol64 kDefaultDepth;
}
namespace NRadEngine {
extern const CSymbol64 kMainPassMap;
}

namespace NRadEngine {
CGRenderComputeBlendShape::CGRenderComputeBlendShape(const CPresenceInit &init) : CGRenderPass(init) {
    name = "ComputeBlendShape";
    SetRenderPriority(ePreViewport);
    SetRenderTarget(0, kMainPassMap);
    SetDepthTarget(kDefaultDepth);
    SetApplyRTState(0);
}
}

namespace NRadEngine {
CGRenderComputeBlendShape::~CGRenderComputeBlendShape() {}
}

namespace NRadEngine {
int CGRenderComputeBlendShape::Initialize()
{
    RAD_RETURN_ON_ERROR(CGRenderPass::Initialize());
    return 0;
}
}

namespace NRadEngine {
int CGRenderComputeBlendShape::Shutdown() { return CGRenderPass::Shutdown(); }
}

namespace NRadEngine {
void CGRenderComputeBlendShape::Begin(const CGRenderer &renderer, SGThreadContext &context, unsigned __int64 viewportidx) { CGRenderPass::Begin(renderer, context, viewportidx); }
}
namespace NRadEngine { namespace NRadGui {
 void Render(SGThreadContext &context, const SGRenderTarget &rendertarget, SGUIRenderData &data);}}

namespace NRadEngine {
void CGRenderComputeBlendShape::Render(const CGRenderer &a0, SGThreadContext &a1, CGSComputeContext *a2, unsigned __int64 a3) {
    CGlobal<CGComputeBlendShape, 0>::Instance()->RunCompute(a1);
}
}

namespace NRadEngine {
void CGRenderPassPrepass::RenderMultiResMask(SGThreadContext &context)
{
    if (!CGRenderConfig::EnableMultiResVR())
        return;

    const unsigned int ds = CGRenderConfig::EnableBackgroundMultiRes() ? multiresmaskds : nobgmultiresmaskds;
    CGRawInterface::SetDepthStencilState(context, ds);
    CGRawInterface::SetRasterizerState(context, eRSNoCull, 0);
    CGRawInterface::SetBlendMode(context, eBlendOpaque);
    CGRawInterface::UnbindIAResources(context);
    CGRawInterface::SetPrimitiveType(context, eTriangles);
    CGRawInterface::SetVertexShader(context, multiresmaskvs.Shader());
    CGRawInterface::SetPixelShader(context, multiresmaskps.Shader());

    SGMultiResMaskConstants constants;
    constants.hirescutoff = CGRenderConfig::VRHiResolutionCutoff();
    constants.medrescutoff = CGRenderConfig::VRMedResolutionCutoff();
    constants.framenum = 0;
    if (CGRenderConfig::EnableTemporalAA())
        constants.framenum = (unsigned int)CGS::CurrentFrame();
    multiresmaskcb.MapAndSetData(constants);
    multiresmaskcb.ConstantBufferBind(context, 0x11);

    const CGBuffer &ib = CGlobal<CGEngineResources>::Instance()->MultiResMaskIB();
#ifdef LEQ_ANDROID
    // Leave the edges shaded. Clamping a reconstruction tap to a skipped texel reads the clear colour.
    const C2iVector size = ::NLeq::gRim && !CGRenderConfig::MSAAEnabled()
        ? CGRenderConfig::ViewportSize(0, CGlobal<CGRenderTargetManager>(nullptr)->DisplaySize()) : C2iVector(0);
    const unsigned rim = ::NLeq::RimWidth(size.x, size.y);
    if (rim) {
        for (unsigned eye = 0; eye < 2; ++eye) {
            const unsigned x = eye * (size.x / 2);
            CGRawInterface::SetScissor(context, x + rim, rim, size.x / 2 - 2 * rim, size.y - 2 * rim);
            CGRawInterface::DrawIndexed(context, (unsigned int)ib.NumElements(), ib.IndexBuffer(), ib.Stride(), 0);
        }
        CGRawInterface::SetScissor(context, 0, 0, size.x, size.y);
    } else
#endif
    CGRawInterface::DrawIndexed(context, (unsigned int)ib.NumElements(), ib.IndexBuffer(), ib.Stride(), 0);

    CGRawInterface::UnbindIAResources(context);
    CGRawInterface::UnbindVertexShader(context, 0);
    CGRawInterface::UnbindPixelShader(context);
    context.InvalidateCachedState();
}
}

namespace NRadEngine {
extern const CSymbol64 kVtxNormalsMap;

CGRenderPassPrepass::CGRenderPassPrepass(const CPresenceInit &init)
    : CGRenderPass(init), multiresmaskds(0xffffffff), nobgmultiresmaskds(0xffffffff)
{
    name = "Prepass";
    for (unsigned int i = 0; i < 4; ++i)
        outlineds[i] = 0xffffffff;
    rtstate.clearstencil = 0;
    rtstate.flags.SetTo(1, 0);
    rtstate.flags.SetTo(2, 0);
    rtstate.flags.Set(0x100);
    rtstate.syncflags.Set(0x10000);
    rtstate.syncflags.Set(0x20000);
    rtstate.depthtarget = kDefaultDepth;
    if (CGRenderConfig::EnableMinimalPrepass()) {
        rtstate.clearflags = 6;
        rtstate.rendertargets[0] = kDefaultDepth;
    } else {
        rtstate.clearflags = 7;
        rtstate.rendertargets[0] = kVtxNormalsMap;
    }
    rtstate.clearcolor[0] = C4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    SetUsesAliasedTargets(1);
    nonmsaadepth = nullptr;
    solidtransparentdepth = nullptr;
}
}

namespace NRadEngine {
CGRenderPassPrepass::~CGRenderPassPrepass()
{
}
}

namespace NRadEngine {
extern const CSymbol64 kNonMSAADepth;
extern const CSymbol64 kSolidTransparentDepth;
extern const CSymbol64 kBackBuffer;

int CGRenderPassPrepass::Initialize()
{
    int erval = CGRenderPass::Initialize();
    if (erval)
        return erval;
    EnableAsyncCompute(1, CGS::eGfxComputePipe2);

    MakeRenderPoolState(CGRenderPool::ePrepass, rendertargets, eRSBackFaceCull, eDSDepthWrite, eBlendOpaque);
    MakeRenderPoolState(CGRenderPool::eAlphaTestPrepass, rendertargets, eRSBackFaceCull, eDSDepthWrite, eBlendOpaque);
    MakeRenderPoolState(CGRenderPool::eDynamicPrepass, rendertargets, eRSNoCull, eDSDepthWrite, eBlendOpaque);
    MakeRenderPoolState(CGRenderPool::eSkydomePrepass, rendertargets, eRSBackFaceCullNoZClip, eDSDepthWrite, eBlendOpaque);

    unsigned int stencilwritemask = 0;
    for (unsigned int i = 1; i < 5; ++i)
        stencilwritemask |= 1 << i;
    for (unsigned int i = 0; i < 4; ++i) {
        const CGRenderPool::ERenderPool poolidx = (CGRenderPool::ERenderPool)(CGRenderPool::eOutlinesDepthFailPrepass0 + i);
        SGDepthStencilStateDesc desc = CGRawInterface::GetDepthStencilStateDesc(eDSDepthWrite);
        desc.stencilmode = SGDepthStencilStateDesc::eStencilOneSided;
        desc.frontstencilstate.func = SGStencilStateDesc::eAlways;
        desc.frontstencilstate.passop = SGStencilStateDesc::eReplace;
        desc.readmask = 0;
        desc.writemask = (unsigned char)stencilwritemask;
        desc.stencilref = (unsigned char)(1 << (i + 1));
        outlineds[i] = CGRawInterface::AddDepthStencilState(desc);
        MakeRenderPoolState(poolidx, rendertargets, eRSBackFaceCull, outlineds[i], eBlendOpaque);
    }

    CAllocator &allocator = CMemoryContext::System();
    CArchive *archive = CGlobal<CArchive>::Instance();
    erval = multiresmaskvs.Initialize(RAD_SYM("multiresmask_vs"), archive, allocator, nullptr);
    if (erval)
        return erval;
    erval = multiresmaskps.Initialize(RAD_SYM("multiresmask_ps"), archive, allocator, multiresmaskvs.Semantics());
    if (erval)
        return erval;

    SGDepthStencilStateDesc desc = CGRawInterface::GetDepthStencilStateDesc(eDSNoDepthTest);
    desc.readmask = 1;
    desc.writemask = 1;
    desc.stencilref = 1;
    desc.stencilmode = SGDepthStencilStateDesc::eStencilOneSided;
    desc.frontstencilstate.func = SGStencilStateDesc::eAlways;
    desc.frontstencilstate.passop = SGStencilStateDesc::eReplace;
    multiresmaskds = CGRawInterface::AddDepthStencilState(desc);
    desc.depthtest = 1;
    desc.depthtestfunc = SGDepthStencilStateDesc::eGreater;
    nobgmultiresmaskds = CGRawInterface::AddDepthStencilState(desc);

    SGConstantBufferInit cbinit;
    cbinit.size = 12;
    cbinit.dynamic = 1;
    cbinit.lifetime = eTemporary;
    cbinit.slot = 4;
    cbinit.name = "Multi-Res Mask CB";
    multiresmaskcb.Initialize(cbinit, CMemoryContext::GpuStack());

    if (CGRenderConfig::EnableRefraction()) {
        CGRenderTargetState::SGRTState rtdesc;
        rtdesc.rendertargets[0] = kNonMSAADepth;
        rtdesc.depthtarget = kNonMSAADepth;
        rtdesc.flags.Clear(3);
        rtdesc.flags.Set(0x100);
        rtdesc.clearflags = 6;
        rtdesc.syncflags.Set(eBeginDepthSync | eEndDepthSync);
        erval = fillnonmsaadepthrtstate.Initialize(rtdesc);
        if (erval)
            return erval;

        SGFSEffectInit fsinit;
        fsinit.name = "Fill Non-MSAA Depth";
        fsinit.renderstate.rsstate = eRSNoCull;
        fsinit.renderstate.dsstate = eDSDepthFill;
        fsinit.renderstate.blendmode = eBlendOpaque;
        fsinit.creatertstate = 0;
        fsinit.assetid = RAD_SYM("fs_filltransparentdepth");
        fillnonmsaadepthrtstate.FillOutRenderState(fsinit.renderstate);
        fillnonmsaadepth.AddPermutation(8);
        fillnonmsaadepth.AddPermutation(0x200008);
        fillnonmsaadepth.SetGenericTexture(0, kDefaultDepth);
        erval = fillnonmsaadepth.Initialize(fsinit);
        if (erval)
            return erval;
    }

    if (CGRenderConfig::EnableSolidTransparents()) {
        CGRenderTargetState::SGRTState rtdesc;
        rtdesc.rendertargets[0] = kSolidTransparentDepth;
        rtdesc.depthtarget = kSolidTransparentDepth;
        rtdesc.flags.Clear(3);
        rtdesc.flags.Set(0x100);
        rtdesc.clearflags = 0;
        rtdesc.syncflags.Set(eBeginDepthSync | eEndDepthSync);
        erval = solidtransparentzrtstate.Initialize(rtdesc);
        if (erval)
            return erval;
        nonmsaadepth = CGlobal<CGRenderTargetManager>::Instance()->FindDepthBuffer(kNonMSAADepth);
        solidtransparentdepth = CGlobal<CGRenderTargetManager>::Instance()->FindDepthBuffer(kSolidTransparentDepth);
        MakeRenderPoolState(CGRenderPool::eSolidTransparentPrepass, solidtransparentzrtstate, eRSBackFaceCull, eDSDepthWrite, eBlendOpaque);
    }

    CGRenderTargetState::SGRTState uitexdesc;
    uitexdesc.syncflags.Clear(eBeginRT0Sync | eEndRT0Sync);
    uitexdesc.rendertargets[0] = kBackBuffer;
    uitexdesc.depthtarget = kEmptySymbol;
    uitexdesc.clearflags = 0;
    return uitexrtstate.Initialize(uitexdesc);
}
}

namespace NRadEngine {
int CGRenderPassPrepass::Shutdown()
{
    multiresmaskvs.Shutdown();
    multiresmaskps.Shutdown();
    multiresmaskcb.Shutdown();
    CGRawInterface::RemoveDepthStencilState(multiresmaskds);
    CGRawInterface::RemoveDepthStencilState(nobgmultiresmaskds);
    for (unsigned int i = 0; i < 4; ++i)
        CGRawInterface::RemoveDepthStencilState(outlineds[i]);

    int erval = 0;
    if (CGRenderConfig::EnableRefraction()) {
        erval = fillnonmsaadepth.Shutdown();
        if (erval)
            return erval;
        erval = fillnonmsaadepthrtstate.Shutdown();
        if (erval)
            return erval;
    }
    if (CGRenderConfig::EnableFullPrepass()) {
        erval = solidtransparentzrtstate.Shutdown();
        if (erval)
            return erval;
        nonmsaadepth = nullptr;
        solidtransparentdepth = nullptr;
    }
    erval = uitexrtstate.Shutdown();
    if (erval)
        return erval;
    return CGRenderPass::Shutdown();
}
}

namespace NRadEngine {
void CGRenderPassPrepass::Begin(const CGRenderer &renderer, SGThreadContext &context, unsigned __int64 viewportidx)
{
    CGRawInterface::SetDepthStencilState(context, eDSNoDepthTest);
    uitexrtstate.Begin(context, viewportidx);
    const CGEngineUniforms<SGPerPassUniforms> &uniforms = uitexrtstate.Uniforms();
    renderer.UI().Render(context, uniforms, eRenderToTexture, 0);
    renderer.UI().RenderMipmaps(context);
    uitexrtstate.End(context);

    CGlobal<CGComputeAnimation>::Instance()->FlattenWeightedMasks(context);
    CGlobal<CGComputeLighting>::Instance()->GenerateLightClusters(context, viewportidx);

    for (unsigned __int64 i = 0; i < 2; ++i) {
        const C44Matrix &viewproj = renderer.GetViewProj(viewportidx, (ERenderView)i);
        rendertargets.Uniforms().Uniforms().k_pass_view_proj[i] = viewproj;
        if (CGRenderConfig::EnableFullPrepass())
            solidtransparentzrtstate.Uniforms().Uniforms().k_pass_view_proj[i] = viewproj;
    }
    CGRenderPass::Begin(renderer, context, viewportidx);
}
}

namespace NRadEngine {
void CGRenderPassPrepass::Render(const CGRenderer &renderer, SGThreadContext &context, CGSComputeContext *asyncctxt, unsigned __int64 viewportidx)
{
    CGRawInterface::SetDepthStencilState(context, eDSDepthWrite);
    CGRawInterface::SetRasterizerState(context, eRSBackFaceCull, 0);
    CGRawInterface::SetBlendMode(context, eBlendOpaque);
    context.InvalidateCachedState();
#ifdef LEQ_ANDROID
    if (!::NLeq::gNoPrepass)
#endif
    renderer.RenderDrawData<CGDrawData>(context, CGRenderPool::ePrepass, viewportidx);
    renderer.RenderDrawData<CGDrawData>(context, CGRenderPool::eAlphaTestPrepass, viewportidx);
    CGRawInterface::SetRasterizerState(context, eRSNoCull, 0);
    renderer.RenderDrawData<CGDynamicDrawData>(context, CGRenderPool::eDynamicPrepass, viewportidx);
    CGRawInterface::SetRasterizerState(context, eRSBackFaceCull, 0);
    for (unsigned int i = 0; i < 4; ++i) {
        const CGRenderPool::ERenderPool pool = static_cast<CGRenderPool::ERenderPool>(CGRenderPool::eOutlinesDepthFailPrepass0 + i);
        if (renderer.CountDrawData(pool, viewportidx) == 0)
            continue;
        CGRawInterface::SetDepthStencilState(context, outlineds[i]);
        renderer.RenderDrawData<CGDrawData>(context, pool, viewportidx);
    }

    if (CGRenderConfig::EnableFullPrepass()) {
        CGRawInterface::SetRasterizerState(context, eRSBackFaceCullNoZClip, 0);
        CGRawInterface::SetDepthStencilState(context, eDSDepthTest);
        CGRawInterface::SetBlendMode(context, eBlendOpaque);
        const CGlobal<CGRenderTargetManager> rtmanager(nullptr);
        const C2iVector vpsize = CGRenderConfig::ViewportSize(viewportidx, rtmanager->DisplaySize());
        CGRawInterface::SetViewport(context, 0, 0, vpsize.x, vpsize.y, 1.0f, 1.0f);
        context.InvalidateCachedState();
        renderer.RenderDrawData<CGDrawData>(context, CGRenderPool::eSkydomePrepass, viewportidx);
        CGRawInterface::SetViewport(context, 0, 0, vpsize.x, vpsize.y, 0.0f, 1.0f);
    }
    if (viewportidx == 0)
        RenderMultiResMask(context);
    rendertargets.End(context);

    const unsigned int msaaperm = CGRenderConfig::MSAAEnabled() ? 0x200000 : 0;
    fillnonmsaadepthrtstate.Begin(context, viewportidx);
    CGRawInterface::SetRasterizerState(context, eRSNoCull, 0);
    CGRawInterface::SetDepthStencilState(context, eDSDepthFill);
    CGRawInterface::SetBlendMode(context, eBlendNoColorWrites);
    fillnonmsaadepth.Render(viewportidx, context, msaaperm | 8);
    fillnonmsaadepthrtstate.End(context);
    if (CGRenderConfig::EnableMinimalPrepass())
        return;

    const CGRenderTarget *nmlrt = rendertargets.RenderTarget(0);
    if (nmlrt->MSAAMode() != 0)
        CGRawInterface::ResolveRenderTarget(context, nmlrt->RenderTarget(), nmlrt->ResolveTarget(), nmlrt->Format(), 1, 1);
    CGlobal<CGComputeLighting>::Instance()->AsyncComputeAOVolumes(context, *asyncctxt, viewportidx);
    CGRawInterface::SetBlendMode(context, eBlendNoColorWrites);
    CGRawInterface::SetRasterizerState(context, eRSNoCull, 0);
    CGRawInterface::SetDepthStencilState(context, eDSNoDepthTest);
    CGRawInterface::UnbindRenderTargets(context, 8);
    CGlobal<CGShadowMapPool>::Instance()->ReduceDepthBuffer(*asyncctxt, viewportidx);

    if (CGRenderConfig::EnableSolidTransparents()) {
        CGRawInterface::CopyDepthTarget(context, solidtransparentdepth->DepthTarget(), rendertargets.DepthTarget()->DepthTarget(), 1);
        solidtransparentzrtstate.Begin(context, viewportidx);
        CGRawInterface::SetDepthStencilState(context, eDSDepthWrite);
        CGRawInterface::SetRasterizerState(context, eRSBackFaceCull, 0);
        CGRawInterface::SetBlendMode(context, eBlendOpaque);
        context.InvalidateCachedState();
        renderer.RenderDrawData<CGDrawData>(context, CGRenderPool::eSolidTransparentPrepass, viewportidx);
        solidtransparentzrtstate.End(context);
    }
}
}

namespace NRadEngine {
int CGRenderPassPrepass::OnResize()
{
    fillnonmsaadepth.OnResize();
    fillnonmsaadepthrtstate.OnResize();
    uitexrtstate.OnResize();
    solidtransparentzrtstate.OnResize();
    return CGRenderPass::OnResize();
}
}

namespace NRadEngine {
extern const CSymbol64 kAltFXMap;
extern const CSymbol64 kNonMSAADepth;

CGRenderPassAltFX::CGRenderPassAltFX(const CPresenceInit &init)
    : CGRenderPass(init), padding(0)
{
    name = "Alt FX";
    rtstate.clearflags = 1;
    rtstate.flags.Set(0x103);
    SetRenderTarget(0, kAltFXMap);
    SetDepthTarget(kNonMSAADepth);
    isaltfxcleared = 0;
}
}

namespace NRadEngine {
CGRenderPassAltFX::~CGRenderPassAltFX() {}
}

namespace NRadEngine {
int CGRenderPassAltFX::Initialize() {
    int erval = CGRenderPass::Initialize();
    if (erval)
        return erval;

    SGDepthStencilStateDesc dsdesc;
    dsdesc.depthtest = 1;
    dsdesc.depthwrite = 0;
    dsdesc.depthtest = 3;
    dsdesc.stencilmode = SGDepthStencilStateDesc::eStencilOff;
    dsstate.Initialize(dsdesc);

    SGRenderStateDesc desc;
    desc.rsstate = eRSBackFaceCull;
    desc.dsstate = 1;
    desc.blendmode = eBlendOpaque;
    rendertargets.FillOutRenderState(desc);
    CGRenderer::SetRenderPoolState(CGRenderPool::eAlternateFXGeo, desc);

    return 0;
}
}

namespace NRadEngine {
int CGRenderPassAltFX::Shutdown()
{
    dsstate.Shutdown();
    return CGRenderPass::Shutdown();
}
}

namespace NRadEngine {
void CGRenderPassAltFX::Begin(const CGRenderer &renderer, SGThreadContext &context, unsigned __int64 viewportidx)
{
    const unsigned int hasaltfxgeo = renderer.CountDrawData(CGRenderPool::eAlternateFXGeo, viewportidx) > 0;
    const unsigned int clear = !isaltfxcleared;
    isaltfxcleared = !hasaltfxgeo;
    rendertargets.SetClearFlags(clear ? 1 : 0);
    for (unsigned __int64 i = 0; i < 2; ++i) {
        const C44Matrix &viewproj = renderer.GetViewProj(viewportidx, (ERenderView)i);
        rendertargets.Uniforms().Uniforms().k_pass_view_proj[i] = viewproj;
    }
    CGRenderPass::Begin(renderer, context, viewportidx);
}
}

namespace NRadEngine {
void CGRenderPassAltFX::Render(const CGRenderer & renderer, SGThreadContext & context, CGSComputeContext * asyncctxt, unsigned __int64 viewportidx) {
    dsstate.Apply(context);
    CGRawInterface::SetRasterizerState(context, eRSBackFaceCull, 0);
    CGRawInterface::SetBlendMode(context, eBlendOpaque);
    context.InvalidateCachedState();
    renderer.RenderDrawData<CGDynamicDrawData>(context, CGRenderPool::eAlternateFXGeo, viewportidx);
    rendertargets.End(context);
}
}

namespace NRadEngine {
extern const CSymbol64 kDamageMap;
extern const CSymbol64 kNonMSAADepth;

CGRenderPassDecals::CGRenderPassDecals(const CPresenceInit& init)
    : CGRenderPass(init)
{
    name = "Decals";
    rtstate.clearflags = 1;
    rtstate.clearcolor[0] = C4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    rtstate.flags.Set(0x103);
    SetRenderTarget(0, kDamageMap);
    SetDepthTarget(kNonMSAADepth);
}
}

namespace NRadEngine {
CGRenderPassDecals::~CGRenderPassDecals() {}
}
namespace NRadEngine {
int CGRenderPassDecals::Initialize() {
    RAD_RETURN_ON_ERROR(CGRenderPass::Initialize());
    return 0;
}
}
namespace NRadEngine {
int CGRenderPassDecals::Shutdown() { return CGRenderPass::Shutdown(); }
}

namespace NRadEngine {
void CGRenderPassDecals::Begin(const CGRenderer & renderer, SGThreadContext & context, unsigned __int64 viewportidx)
{
    for (unsigned __int64 i = 0; i < 2; ++i) {
        const C44Matrix & viewproj = renderer.GetViewProj(viewportidx, (ERenderView)i);
        rendertargets.Uniforms().uniforms.k_pass_view_proj[i] = viewproj;
    }
    CGRenderPass::Begin(renderer, context, viewportidx);
}
}

namespace NRadEngine {
void CGRenderPassDecals::Render(const CGRenderer &a0, SGThreadContext &a1, CGSComputeContext *a2, unsigned __int64 a3) {
    CGlobal<CGDecalRenderer, 0>::Instance()->Render(a1, a3);
}
}

namespace NRadEngine {
void CGRenderPassShadows::RenderShadowLights(const CGRenderer& renderer, SGThreadContext& context)
{
    CGS::PushMarker(context, "Shadow Casting Lights");
    CGS::PushMarker(*cctxt, "Shadow Casting Lights");

    for (unsigned int i = 0; i < 1; ++i)
    {
        depthsyncindices[i] = 0;
        depthrendered[i].Init(context, 0);
    }

    CGlobal<CGShadowMapPool> shadowmappool(0);
    const CFixedTable<CGLightInstance *, 16>& shadowlights = shadowmappool->shadowlights;
    const unsigned __int64 numshadowlights = shadowlights.Used();
    unsigned int shadowindex = 0;
    for (unsigned int i = 0; i < numshadowlights; ++i)
    {
        const CGLightInstance& light = *shadowlights[i];
        if (light.flags.True(2) && light.shadowstrength > 0.0f)
        {
            RenderShadows(renderer, context, shadowindex, light);
            ++shadowindex;
        }
    }

    CGS::PopMarker(*cctxt);
    CGS::PopMarker(context);
}
}

namespace NRadEngine {
void CGRenderPassShadows::RenderShadows(const CGRenderer &renderer, SGThreadContext &context, unsigned int shadowidx, const CGLightInstance &light)
{
    const unsigned int smidx = light.ShadowMapIndex();
    const unsigned int rtidx = shadowidx % 1;
    if (smidx == 0xffffffff)
        return;

    if (shadowidx > 1)
        depthrendered[rtidx].WaitGPU(context, depthsyncindices[rtidx], CGGPULabel::eEqual);

    CGS::PushMarker(context, "ShadowMap Rendering");
    shadowrtstate[rtidx].Begin(context, 0);
    const float shadowres = light.ShadowResolution();
    const unsigned int vpwidth = (unsigned int)CMath::Round(shadowres * shadowrtstate[rtidx].RTWidth());
    const unsigned int vpheight = (unsigned int)CMath::Round(shadowres * shadowrtstate[rtidx].RTHeight());
    CGRawInterface::SetViewport(context, 0, 0, vpwidth, vpheight, 0.0f, 1.0f);

    const C44Matrix &viewproj = light.ShadowViewProj();
    CGEngineUniforms<SGPerPassUniforms> &perpassuniforms = shadowpassuniforms;
    perpassuniforms.Uniforms() = shadowrtstate[rtidx].Uniforms().Uniforms();
    perpassuniforms.Uniforms().k_pass_view_proj[0] = viewproj;
    perpassuniforms.Uniforms().k_shadow_map_rendering = 1;
    perpassuniforms.Uniforms().k_instance_vis_idx = GetInstanceVisIndexShadow(smidx);
    perpassuniforms.SetData();
    perpassuniforms.Bind(context, 0x17);

    CGRawInterface::SetRasterizerState(context, eRSBackFaceCull, 0);
    shadowdsstate.Apply(context);
    CGRawInterface::SetBlendMode(context, eBlendNoColorWrites);
    context.InvalidateCachedState();
    renderer.RenderShadowDrawData<CGDrawData>(context, CGRenderPool::eShadowMapGeo, smidx);
    renderer.RenderShadowDrawData<CGDynamicDrawData>(context, CGRenderPool::eShadowMapDynamicGeo, smidx);
    renderer.RenderShadowDrawData<CGDrawData>(context, CGRenderPool::eShadowMapInstanced, smidx);
    shadowrtstate[rtidx].End(context);
    CGS::PopMarker(context);

    CGGPULabel templbl;
    templbl.Init(context, 0);
    templbl.WriteGPU(context, CGGPULabel::eImmediate, 1);
    templbl.WaitGPU(*cctxt, 1, CGGPULabel::eEqual);

    const float filtersize = light.Light().ShadowFilterSize();
    CGlobal<CGShadowMapPool>::Instance()->ConvertShadowMapToEVSM(context, *cctxt, shadowidx, light.ShadowMapIndex(), filtersize, shadowres, light.ShadowNearClip(), light.ShadowFarClip());

    ++depthsyncindices[rtidx];
    depthrendered[rtidx].WriteGPU(*cctxt, CGGPULabel::eImmediate, depthsyncindices[rtidx]);
}
}

namespace NRadEngine {
CGRenderPassShadows::CGRenderPassShadows(const CPresenceInit &init)
    : CGRenderPass(init), padding(0)
{
    name = "Shadow Pass";
    rtstate.rendertargets[0] = kShadowMap;
    SetRenderPriority(ePreViewport);
    SetApplyRTState(0);
    SetUsesAliasedTargets(1);
    for (unsigned __int64 i = 0; i < 1; ++i)
        depthsyncindices[i] = 0;
}
}

namespace NRadEngine {
CGRenderPassShadows::~CGRenderPassShadows() {
}
}

namespace NRadEngine {
int CGRenderPassShadows::Initialize()
{
    CAllocator &allocator = CMemoryContext::GpuStack();
    int erval = CGRenderPass::Initialize();
    if (erval)
        return erval;
    EnableAsyncCompute(1, CGS::eGfxComputePipe);

    CGRenderTargetState::SGRTState shadowrtdesc;
    shadowrtdesc.clearflags = 6;
    for (unsigned __int64 i = 0; i < 8; ++i)
        shadowrtdesc.clearcolor[i] = C4Vector(1.0f);
    shadowrtdesc.cleardepth = 1.0f;
    shadowrtdesc.flags.SetTo(1, 0);
    shadowrtdesc.flags.SetTo(2, 0);
    shadowrtdesc.flags.Set(0x10);
    shadowrtdesc.flags.SetTo(0x80, 0);
    shadowrtdesc.syncflags.Set(eBeginDepthSync);
    shadowrtdesc.syncflags.Set(eEndDepthSync);
    shadowrtdesc.rendertargets[0] = kShadowDepthMap0;
    shadowrtdesc.depthtarget = kShadowDepthMap0;
    shadowrtdesc.flags.Set(8);
    erval = shadowrtstate[0].Initialize(shadowrtdesc);
    if (erval)
        return erval;

    shadowpassuniforms.Initialize(allocator, eTemporary);

    SGDepthStencilStateDesc dsdesc;
    dsdesc.depthtest = 1;
    dsdesc.depthwrite = 1;
    dsdesc.depthtestfunc = SGDepthStencilStateDesc::eLess;
    dsdesc.stencilmode = SGDepthStencilStateDesc::eStencilOff;
    shadowdsstate.Initialize(dsdesc);

    MakeRenderPoolState(CGRenderPool::eShadowMapGeo, shadowrtstate[0], eRSBackFaceCull, eDSDepthWrite, eBlendOpaque);
    MakeRenderPoolState(CGRenderPool::eShadowMapInstanced, shadowrtstate[0], eRSBackFaceCull, eDSDepthWrite, eBlendOpaque);
    MakeRenderPoolState(CGRenderPool::eShadowMapDynamicGeo, shadowrtstate[0], eRSBackFaceCull, eDSDepthWrite, eBlendOpaque);
    return 0;
}
}

namespace NRadEngine {
int CGRenderPassShadows::Shutdown()
{
    shadowdsstate.Shutdown();
    for (unsigned __int64 i = 0; i < 1; ++i) {
        depthrendered[i].Reset();
        RAD_RETURN_ON_ERROR(shadowrtstate[i].Shutdown());
    }
    shadowpassuniforms.Shutdown();
    return CGRenderPass::Shutdown();
}
}

namespace NRadEngine {
void CGRenderPassShadows::Render(const CGRenderer &renderer, SGThreadContext &context, CGSComputeContext *asyncctxt, unsigned __int64 viewportidx) {
    cctxt = asyncctxt;
    CGlobal<CGGPUPSystemRenderer>::Instance()->BeginRender(context);
    ComputeDynamicInstanceVisibility(viewportidx, renderer, context);
    RenderShadowLights(renderer, context);
    for (unsigned __int64 i = 0; i < 2; ++i) {
        if (depthsyncindices[i] > 0)
            depthrendered[i].WaitGPU(context, depthsyncindices[i], CGGPULabel::eEqual);
    }
}
}

namespace NRadEngine {
int CGRenderPassShadows::OnResize()
{
    for (unsigned __int64 i = 0; i < 1; ++i)
        shadowrtstate[i].OnResize();
    return CGRenderPass::OnResize();
}
}

namespace NRadEngine {
void CGRenderPassCascadeShadows::RenderCascadeLights(const CGRenderer& renderer, SGThreadContext& context, unsigned __int64 viewportidx)
{
    CGlobal<CGShadowMapPool> shadowmappool(0);
    const CFixedTable<CGLightInstance *, 16>& cascadelights = shadowmappool->cascadelights;
    const unsigned __int64 numcascadelights = cascadelights.Used();

    for (unsigned int i = 0; i < numcascadelights; ++i)
    {
        shadowmappool->SetupDirectionalShadow(viewportidx, *cascadelights[i]);
    }

    shadowmappool->UpdateUniforms(viewportidx);

    CGS::PushMarker(context, "Shadow Cascade Lights");

    const unsigned __int64 cascadecount = CGShadowMapPool::CascadeCountForViewport(viewportidx);
    const unsigned int numcascades = cascadecount == static_cast<unsigned __int64>(-1) ? 0xffffffffu : static_cast<unsigned int>(cascadecount);

    for (unsigned int i = 0; i < numcascadelights; ++i)
    {
        RenderCascadeShadows(renderer, context, *cascadelights[i], viewportidx, numcascades);
    }

    CGS::PopMarker(context);
}
}

namespace NRadEngine {
unsigned int GetInstanceVisIndexCascade(unsigned __int64 viewportidx, unsigned __int64 shadowmapidx, unsigned __int64 cascadeidx);

void CGRenderPassCascadeShadows::RenderCascadeShadows(const CGRenderer &renderer, SGThreadContext &context, const CGLightInstance &light, unsigned __int64 viewportidx, unsigned __int64 numcascades)
{
    const unsigned int smidx = light.ShadowMapIndex();
    if (smidx == 0xffffffff)
        return;

    CGGPULabel cascadelabels[4];
    CGS::PushMarker(context, "Shadow Map Rendering");
    CGlobal<CGShadowMapPool> shadowmappool(nullptr);
    unsigned __int64 rtstateidx = 0;
    unsigned __int64 cascadesrendered = 0;
    for (unsigned int cascadeidx = 0; cascadeidx < numcascades; ++cascadeidx) {
        if (!CGShadowMapPool::ShouldUpdateCascade(cascadeidx))
            continue;

        CFixedStringT<64> marker;
        marker.SPrintF("Shadow Cascade %u", cascadeidx);
        CGS::PushMarker(context, marker.Ascii());
        CullCascadeBoxes(renderer, viewportidx, smidx, cascadeidx);
        if (cascadesrendered >= 1)
            cascadelabels[cascadesrendered - 1].WaitGPU(context, 1, CGGPULabel::eEqual);

        cascadertstate[rtstateidx].Begin(context, viewportidx);
        CGRawInterface::SetRasterizerState(context, eRSBackFaceCullNoZClip, 0);
        cascadedsstate.Apply(context);
        CGRawInterface::SetBlendMode(context, eBlendNoColorWrites);

        const unsigned int instancevisidx = GetInstanceVisIndexCascade(viewportidx, smidx, cascadeidx);
        const C44Matrix &viewproj = shadowmappool->CascadeViewProj(viewportidx, smidx, cascadeidx);
        CGEngineUniforms<SGPerPassUniforms> &perpassuniforms = shadowpassuniforms;
        perpassuniforms.Uniforms() = cascadertstate[rtstateidx].Uniforms().Uniforms();
        perpassuniforms.Uniforms().k_pass_view_proj[0] = viewproj;
        perpassuniforms.Uniforms().k_shadow_map_rendering = 1;
        perpassuniforms.Uniforms().k_instance_vis_idx = instancevisidx;
        perpassuniforms.SetData();
        perpassuniforms.Bind(context, 0x17);
        context.InvalidateCachedState();

        CGRenderPool::ERenderPool geopool = CGRenderPool::eCascadeGeo;
        CGRenderPool::ERenderPool instancepool = CGRenderPool::eCascadeInstanced;
        if (smidx > 0) {
            geopool = CGRenderPool::eCascadeGeo2;
            instancepool = CGRenderPool::kViewportPoolsEnd;
        }
        renderer.RenderCascadeDrawData<CGDrawData>(context, geopool, viewportidx, cullingstrings[viewportidx]);
        renderer.RenderCascadeDrawData<CGDynamicDrawData>(context, CGRenderPool::eCascadeDynamicGeo, viewportidx, cullingstrings[viewportidx]);
        renderer.RenderCascadeInstances<CGDrawData>(context, instancepool, viewportidx, smidx, cascadeidx);
        cascadertstate[rtstateidx].End(context);

        CGGPULabel templbl;
        templbl.Init(context, 0);
        templbl.WriteGPU(context, CGGPULabel::eImmediate, 1);
        templbl.WaitGPU(*cctxt, 1, CGGPULabel::eEqual);

        const float filtersize = light.Light().ShadowFilterSize();
        shadowmappool->ConvertCascadeToEVSM(context, *cctxt, viewportidx, cascadeidx, smidx, filtersize, rtstateidx);

        cascadelabels[cascadesrendered].Init(*cctxt, 0);
        cascadelabels[cascadesrendered].WriteGPU(*cctxt, CGGPULabel::eImmediate, 1);
        rtstateidx = (rtstateidx + 1) % 1;
        ++cascadesrendered;
        CGS::PopMarker(context);
    }

    for (unsigned __int64 i = 0; i < cascadesrendered; ++i)
        cascadelabels[i].WaitGPU(context, 1, CGGPULabel::eEqual);
    CGS::PopMarker(context);
}
}

namespace NRadEngine {
void CGRenderPassCascadeShadows::CullCascadeBoxes(const CGRenderer &renderer, unsigned __int64 viewportidx, unsigned __int64 shadowmapidx, unsigned __int64 cascadeidx)
{
    const CTable<CBox> &boxes = renderer.CascadeBoxes();
    const unsigned __int64 numboxes = boxes.Used();
    const unsigned __int64 strsize = (numboxes + 63) / 64;
    CTable<CFlagsT<unsigned __int64, 1> > &cullingstr = cullingstrings[viewportidx];
    if (cullingstr.Used() < strsize) {
        const CFlagsT<unsigned __int64, 1> emptyflags(0);
        cullingstr.Grow(&emptyflags, strsize - cullingstr.Used());
    }
    CGRenderPool::ERenderPool pool = CGRenderPool::eCascadeGeo;
    if (shadowmapidx > 0)
        pool = CGRenderPool::eCascadeGeo2;
    renderer.CullCascadeBoxes(viewportidx, shadowmapidx, cascadeidx, cullingstrings[viewportidx], pool);
}
}

namespace NRadEngine {
CGRenderPassCascadeShadows::CGRenderPassCascadeShadows(const CPresenceInit &init)
    : CGRenderPass(init)
{
    name = "Cascade Shadow Pass";
    rtstate.rendertargets[0] = kShadowMapCascade;
    SetApplyRTState(0);
    SetUsesAliasedTargets(1);
}
}

namespace NRadEngine {
CGRenderPassCascadeShadows::~CGRenderPassCascadeShadows() {
}
}

namespace NRadEngine {
int CGRenderPassCascadeShadows::Initialize()
{
    CAllocator &allocator = CMemoryContext::GpuStack();
    const unsigned __int64 maxvps = CGRenderConfig::MaxViewports();
    cullingstrings.InitConstruct(maxvps, 0, CMemoryContext::CurrentPtr());
    int erval = CGRenderPass::Initialize();
    if (erval)
        return erval;
    EnableAsyncCompute(1, CGS::eGfxComputePipe);

    CGRenderTargetState::SGRTState shadowrtdesc;
    shadowrtdesc.clearflags = 6;
    for (unsigned __int64 i = 0; i < 8; ++i)
        shadowrtdesc.clearcolor[i] = C4Vector(1.0f);
    shadowrtdesc.cleardepth = 1.0f;
    shadowrtdesc.flags.SetTo(1, 0);
    shadowrtdesc.flags.SetTo(2, 0);
    shadowrtdesc.flags.Set(0x10);
    shadowrtdesc.flags.SetTo(0x80, 0);
    shadowrtdesc.syncflags.Set(eBeginDepthSync);
    shadowrtdesc.syncflags.Set(eEndDepthSync);
    shadowrtdesc.rendertargets[0] = kCascadeDepthMap0;
    shadowrtdesc.depthtarget = kCascadeDepthMap0;
    shadowrtdesc.flags.Set(8);
    erval = cascadertstate[0].Initialize(shadowrtdesc);
    if (erval)
        return erval;

    shadowpassuniforms.Initialize(allocator, eTemporary);

    SGDepthStencilStateDesc dsdesc;
    dsdesc.depthtest = 1;
    dsdesc.depthwrite = 1;
    dsdesc.depthtestfunc = SGDepthStencilStateDesc::eLess;
    dsdesc.stencilmode = SGDepthStencilStateDesc::eStencilOff;
    cascadedsstate.Initialize(dsdesc);

    MakeRenderPoolState(CGRenderPool::eCascadeGeo, cascadertstate[0], eRSBackFaceCullNoZClip, eDSDepthWrite, eBlendOpaque);
    MakeRenderPoolState(CGRenderPool::eCascadeInstanced, cascadertstate[0], eRSBackFaceCullNoZClip, eDSDepthWrite, eBlendOpaque);
    MakeRenderPoolState(CGRenderPool::eCascadeDynamicGeo, cascadertstate[0], eRSBackFaceCullNoZClip, eDSDepthWrite, eBlendOpaque);
    MakeRenderPoolState(CGRenderPool::eCascadeGeo2, cascadertstate[0], eRSBackFaceCullNoZClip, eDSDepthWrite, eBlendOpaque);
    MakeRenderPoolState(CGRenderPool::eCascadeInstanced2, cascadertstate[0], eRSBackFaceCullNoZClip, eDSDepthWrite, eBlendOpaque);
    return 0;
}
}

namespace NRadEngine {
int CGRenderPassCascadeShadows::Shutdown()
{
    cascadedsstate.Shutdown();
    for (unsigned __int64 i = 0; i < 1; ++i)
        RAD_RETURN_ON_ERROR(cascadertstate[i].Shutdown());
    shadowpassuniforms.Shutdown();
    for (unsigned __int64 i = 0; i < cullingstrings.Used(); ++i)
        CMemory::Destruct(&cullingstrings[i]);
    cullingstrings.Reset(0);
    return CGRenderPass::Shutdown();
}
}

namespace NRadEngine {
void CGRenderPassCascadeShadows::Render(const CGRenderer &renderer, SGThreadContext &ctx, CGSComputeContext *asyncctxt, unsigned __int64 viewport) {
    cctxt = asyncctxt;
    if (viewport > 0) {
        CGlobal<CGGPUPSystemRenderer>(NULL)->RenderUpdateInstanceBuffers(ctx, renderer.GetViewInv(viewport, eRenderViewMono).Row3AsVec3());
    }
    RenderCascadeLights(renderer, ctx, viewport);
}
}

namespace NRadEngine {
int CGRenderPassCascadeShadows::OnResize()
{
    for (unsigned __int64 i = 0; i < 1; ++i)
        cascadertstate[i].OnResize();
    return CGRenderPass::OnResize();
}
}

namespace NRadEngine {
static const unsigned int kMSAAPermutations[] = {0, 0x200000, 0x400000};
void CGRenderPassLowresTransparents::DownscaleDepth(SGThreadContext& context, unsigned __int64 index, unsigned __int64 pass)
{
    CGRawInterface::SetDepthStencilState(context, 6);
    CGRawInterface::SetRasterizerState(context, static_cast<ERasterizerState>(2), 0);
    CGRawInterface::SetBlendMode(context, static_cast<EBlendMode>(16));
    depthdownscale[index].Render(pass, context, kMSAAPermutations[CGRenderConfig::MSAAMode()] | 8);
}
}

namespace NRadEngine {
extern const CSymbol64 kLowResTransparents;
extern const CSymbol64 kLowResDepth;

CGRenderPassLowresTransparents::CGRenderPassLowresTransparents(const CPresenceInit &init)
    : CGRenderPass(init), psysrenderer(nullptr)
{
    name = "LowresTransparents";
    rtstate.rendertargets[0] = kLowResTransparents;
    rtstate.depthtarget = kLowResDepth;
    rtstate.clearflags = 1;
    rtstate.flags.Set(0x103);
    SetApplyRTState(0);
}
}

namespace NRadEngine {
CGRenderPassLowresTransparents::~CGRenderPassLowresTransparents()
{
}
}

namespace NRadEngine {
extern const CSymbol64 kLowResDepth0;
extern const CSymbol64 kLowResDepth1;

int CGRenderPassLowresTransparents::Initialize()
{
    int erval = CGRenderPass::Initialize();
    if (erval)
        return erval;

    MakeRenderPoolState(CGRenderPool::eLowResTransparents, rendertargets, eRSBackFaceCull, eDSDepthTest, eBlendTransparent);

    SGFSEffectInit fsinit;
    fsinit.renderstate.rsstate = eRSNoCull;
    fsinit.name = "Depth Downscale";
    fsinit.renderstate.dsstate = eDSDepthFill;
    fsinit.renderstate.blendmode = eBlendOpaque;
    fsinit.assetid = RAD_SYM("fs_depthdownscale");

    fsinit.rtstate.rendertargets[0] = kLowResDepth0;
    fsinit.rtstate.depthtarget = kLowResDepth0;
    fsinit.rtstate.flags.Clear(1);
    fsinit.rtstate.flags.Set(0x100);
    fsinit.rtstate.syncflags.Set(eBeginDepthSync | eEndDepthSync);

    for (unsigned __int64 i = 0; i < kNumMSAAModes; ++i)
        depthdownscale[0].AddPermutation(kMSAAPermutations[i] | 8);

    erval = depthdownscale[0].Initialize(fsinit);
    if (erval)
        return erval;

    fsinit.rtstate.rendertargets[0] = kLowResDepth1;
    fsinit.rtstate.depthtarget = kLowResDepth1;

    for (unsigned __int64 i = 0; i < kNumMSAAModes; ++i)
        depthdownscale[1].AddPermutation(kMSAAPermutations[i] | 8);

    erval = depthdownscale[1].Initialize(fsinit);
    if (erval)
        return erval;

    MakeRenderPoolState(CGRenderPool::eLightShaftFrontFace, rendertargets, eRSBackFaceCull, eDSDepthTest, eBlendPremultipledAlpha);
    MakeRenderPoolState(CGRenderPool::eAirlightFrontFace, rendertargets, eRSBackFaceCull, eDSDepthTest, eBlendPremultipledAlpha);
    MakeRenderPoolState(CGRenderPool::eLightShaftBackFace, rendertargets, eRSFrontFaceCull, eDSNoDepthTest, eBlendPremultipledAlpha);
    MakeRenderPoolState(CGRenderPool::eAirlightBackFace, rendertargets, eRSFrontFaceCull, eDSNoDepthTest, eBlendPremultipledAlpha);
    MakeRenderPoolState(CGRenderPool::eDirAirLight, rendertargets, eRSNoCull, eDSNoDepthTest, eBlendPremultipledAlpha);

    return 0;
}
}

namespace NRadEngine {
int CGRenderPassLowresTransparents::Shutdown()
{
    int erval = depthdownscale[0].Shutdown();
    if (erval)
        return erval;
    erval = depthdownscale[1].Shutdown();
    if (erval)
        return erval;
    return CGRenderPass::Shutdown();
}
}

namespace NRadEngine {
extern const CSymbol64 kLowResDepth;

void CGRenderPassLowresTransparents::Render(const CGRenderer &renderer, SGThreadContext &context, CGSComputeContext *asyncctxt, unsigned __int64 viewportidx)
{
    CGlobal<CGShadowMapPool>::Instance()->ShadowUniforms(viewportidx).Bind(context, 0x3f);

    const CGlobal<CGRenderTargetManager> rtmanager(nullptr);
    DownscaleDepth(context, rtmanager->CurrentLowResDepthIndex(), viewportidx);

    CGRawInterface::SetRasterizerState(context, eRSNoCull, 0);
    rendertargets.SetClearFlags(1);
    rendertargets.SetDepthTarget(rtmanager->FindDepthBuffer(kLowResDepth));
    rendertargets.Begin(context, viewportidx);
    CGRawInterface::SetDepthStencilState(context, eDSDepthTest);
    CGRawInterface::SetRasterizerState(context, eRSBackFaceCull, 0);
    context.InvalidateCachedState();
    renderer.RenderDrawData<CGDrawData>(context, CGRenderPool::eLowResTransparents, viewportidx);
    CGRawInterface::SetRasterizerState(context, eRSNoCull, 0);
    renderer.RenderDrawData<CGDynamicDrawData>(context, CGRenderPool::eLowResParticles, viewportidx);

    CGRawInterface::SetBlendMode(context, eBlendPremultipledAlpha);
    CGRawInterface::SetRasterizerState(context, eRSBackFaceCull, 0);
    if (renderer.CountDrawData(CGRenderPool::eLightShaftFrontFace, viewportidx) > 0)
        renderer.RenderDrawData<CGDrawData>(context, CGRenderPool::eLightShaftFrontFace, viewportidx);
    if (renderer.CountDrawData(CGRenderPool::eAirlightFrontFace, viewportidx) > 0)
        renderer.RenderDrawData<CGDrawData>(context, CGRenderPool::eAirlightFrontFace, viewportidx);
    CGRawInterface::SetDepthStencilState(context, eDSNoDepthTest);
    if (renderer.CountDrawData(CGRenderPool::eDirAirLight, viewportidx) > 0)
        renderer.RenderDrawData<CGDrawData>(context, CGRenderPool::eDirAirLight, viewportidx);
    CGRawInterface::SetRasterizerState(context, eRSFrontFaceCull, 0);
    if (renderer.CountDrawData(CGRenderPool::eLightShaftBackFace, viewportidx) > 0)
        renderer.RenderDrawData<CGDrawData>(context, CGRenderPool::eLightShaftBackFace, viewportidx);
    if (renderer.CountDrawData(CGRenderPool::eAirlightBackFace, viewportidx) > 0)
        renderer.RenderDrawData<CGDrawData>(context, CGRenderPool::eAirlightBackFace, viewportidx);

    CGRawInterface::SetDepthStencilState(context, eDSDepthTest);
    const C2Vector rtsize = rendertargets.Uniforms().Uniforms().k_inverse_rt_size;
    CGRawInterface::SetRasterizerState(context, eRSNoCull, 0);
    psysrenderer->RenderPointSprites(context, rtsize, viewportidx);
    CGRawInterface::SetDepthStencilState(context, eDSDepthTest);
    CGRawInterface::SetBlendMode(context, eBlendPremultipledAlpha);
    CGRawInterface::SetRasterizerState(context, eRSBackFaceCull, 0);
    psysrenderer->RenderRibbons(viewportidx, context, 1);
    CGRawInterface::SetRasterizerState(context, eRSNoCull, 0);
    psysrenderer->RenderBillboardSprites(viewportidx, context, 1);
    rendertargets.End(context);
}
}

namespace NRadEngine {
int CGRenderPassLowresTransparents::OnResize()
{
    depthdownscale[0].OnResize();
    depthdownscale[1].OnResize();
    return CGRenderPass::OnResize();
}
}

namespace NRadEngine {
extern const CSymbol64 kNormalsMap;
extern const CSymbol64 kVelocityMap;

CGRenderPassMain::CGRenderPassMain(const CPresenceInit &init)
    : CGRenderPass(init), depthtestds(0xffffffff), depthequalds(0xffffffff)
{
    name = "Main Pass";
    const unsigned int enableprepass = CGRenderConfig::EnablePrepass();
    rtstate.rendertargets[0] = kMainPassMap;
    rtstate.rendertargets[1] = kVelocityMap;
    rtstate.rendertargets[2] = kNormalsMap;
    rtstate.depthtarget = kDefaultDepth;
    rtstate.flags.SetTo(1, enableprepass);
    rtstate.flags.SetTo(2, enableprepass);
#ifdef LEQ_ANDROID
    char writable[PROP_VALUE_MAX];
    if (__system_property_get("debug.leq.depthwrite", writable) > 0 && writable[0] == '1')  // for "set noprepass 1": the depth buffer is bound read-only otherwise
        rtstate.flags.Clear(3);
#endif
    rtstate.flags.Set(0x100);
    rtstate.syncflags.Clear(0x100);
    rtstate.syncflags.Clear(0x200);
    rtstate.syncflags.SetTo(0x10000, !enableprepass);
    rtstate.syncflags.SetTo(0x20000, !enableprepass);
    rtstate.resolveflags.Set(4);
    rtstate.clearcolor[0] = C4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    rtstate.clearcolor[1] = C4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    rtstate.clearcolor[2] = C4Vector(0.0f, 0.0f, 0.0f, 0.0f);
    rtstate.clearflags = enableprepass ? 1 : 7;
    SetUsesAliasedTargets(1);
    EnableAsyncCompute(!CGRenderConfig::EnableFullPrepass(), CGS::eGfxComputePipe);
}
}

namespace NRadEngine {
CGRenderPassMain::~CGRenderPassMain()
{
}
}

namespace NRadEngine {
extern const CSymbol64 kVelocityMap;

int CGRenderPassMain::Initialize()
{
    int erval = CGRenderPass::Initialize();
    if (erval)
        return erval;

    CGRenderTargetState::SGRTState rtstate;
    rtstate.rendertargets[0] = kMainPassMap;
    rtstate.rendertargets[1] = kVelocityMap;
    rtstate.depthtarget = kDefaultDepth;
    rtstate.flags.Set(0x103);
    rtstate.clearflags = 0;
    rtstate.syncflags.Clear(eBeginRT0Sync | eBeginRT1Sync | eEndRT0Sync | eEndRT1Sync);
    erval = skydomertstate.Initialize(rtstate);
    if (erval)
        return erval;

    rtstate = CGRenderTargetState::SGRTState();
    rtstate.rendertargets[0] = kVelocityMap;
    rtstate.depthtarget = kDefaultDepth;
    rtstate.flags.Set(0x103);
    rtstate.clearflags = 0;
    rtstate.syncflags.Clear(eBeginRT0Sync);
    rtstate.resolveflags.Set(1);
    erval = velocityrtstate.Initialize(rtstate);
    if (erval)
        return erval;

    const unsigned int equalstate = CGRenderConfig::EnableRefraction() ? eDSDepthEqual : eDSDepthWrite;
    if (CGRenderConfig::VREnabled())
    {
        SGDepthStencilStateDesc desc = CGRawInterface::GetDepthStencilStateDesc(eDSDepthTest);
        desc.readmask = 1;
        desc.writemask = 0;
        desc.stencilref = 0;
        desc.stencilmode = SGDepthStencilStateDesc::eStencilOneSided;
        desc.frontstencilstate.func = SGStencilStateDesc::eEqual;
        desc.frontstencilstate.passop = SGStencilStateDesc::eKeep;
        depthtestds = CGRawInterface::AddDepthStencilState(desc);

        desc = CGRawInterface::GetDepthStencilStateDesc(equalstate);
        desc.readmask = 1;
        desc.writemask = 0;
        desc.stencilref = 0;
        desc.stencilmode = SGDepthStencilStateDesc::eStencilOneSided;
        desc.frontstencilstate.func = SGStencilStateDesc::eEqual;
        desc.frontstencilstate.passop = SGStencilStateDesc::eKeep;
        depthequalds = CGRawInterface::AddDepthStencilState(desc);
    }
    else
    {
        depthtestds = eDSDepthTest;
        depthequalds = equalstate;
    }

    MakeRenderPoolState(CGRenderPool::eForwardOpaques, rendertargets, eRSBackFaceCull, depthequalds, eBlendOpaque);
    MakeRenderPoolState(CGRenderPool::eOpaqueAlphaTested, rendertargets, eRSBackFaceCull, depthequalds, eBlendOpaque);
    MakeRenderPoolState(CGRenderPool::eSkirts, rendertargets, eRSBackFaceCull, depthtestds, eBlendSkirt);
    MakeRenderPoolState(CGRenderPool::eDynamicForwardOpaques, rendertargets, eRSNoCull, depthtestds, eBlendOpaque);
    MakeRenderPoolState(CGRenderPool::eSkydome, skydomertstate, eRSBackFaceCullNoZClip, depthtestds, eBlendOpaque);
    MakeRenderPoolState(CGRenderPool::eVelocity, velocityrtstate, eRSBackFaceCull, depthtestds, eBlendOpaque);
    return 0;
}
}

namespace NRadEngine {
int CGRenderPassMain::Shutdown()
{
    CGRawInterface::RemoveDepthStencilState(depthtestds);
    CGRawInterface::RemoveDepthStencilState(depthequalds);

    int erval = skydomertstate.Shutdown();
    if (erval)
        return erval;

    erval = velocityrtstate.Shutdown();
    if (erval)
        return erval;

    return CGRenderPass::Shutdown();
}
}

namespace NRadEngine {
void CGRenderPassMain::Begin(const CGRenderer& renderer, SGThreadContext& context, unsigned __int64 viewportidx)
{
    C4Vector clearclr = renderer.ClearColor();
    ConvertRealsRGBToLinear(clearclr.x);
    ConvertRealsRGBToLinear(clearclr.y);
    ConvertRealsRGBToLinear(clearclr.z);

    const float exposure = CGlobal<CGFullScreenEffectSettings>::Instance()->exposure.exposure;
    clearclr /= CMath::Exp2(exposure);

    rendertargets.SetClearColor(clearclr, 0);

    for (unsigned __int64 i = 0; i < 2; ++i)
    {
        const C44Matrix& viewproj = renderer.GetViewProj(viewportidx, (ERenderView)i);
        rendertargets.Uniforms().uniforms.k_pass_view_proj[i] = viewproj;
        skydomertstate.Uniforms().uniforms.k_pass_view_proj[i] = viewproj;
        velocityrtstate.Uniforms().uniforms.k_pass_view_proj[i] = viewproj;
    }

    CGRenderPass::Begin(renderer, context, viewportidx);
}
}

namespace NRadEngine {
void CGRenderPassMain::Render(const CGRenderer &renderer, SGThreadContext &context, CGSComputeContext *asyncctxt, unsigned __int64 viewportidx)
{
    CGlobal<CGComputeLighting>::Instance()->WaitForAOVolumes(context, viewportidx);
    const unsigned int enableprepass = CGRenderConfig::EnablePrepass();
    CGlobal<CGShadowMapPool>::Instance()->ShadowUniforms(viewportidx).Bind(context, 0x3f);
    const CGFullScreenEffectSettings &fsfx = *CGlobal<CGFullScreenEffectSettings>::Instance();

    CGRawInterface::SetRasterizerState(context, eRSBackFaceCull, 0);
    CGRawInterface::SetDepthStencilState(context, enableprepass ? depthequalds : eDSDepthWrite);
    CGRawInterface::SetBlendMode(context, eBlendOpaque);
    context.InvalidateCachedState();
#ifdef LEQ_ANDROID
    if (enableprepass && ::NLeq::gNoPrepass) {  // measurement only: the depth copy, light shafts and soft particles miss these meshes
        static const unsigned int writeds = [] {
            SGDepthStencilStateDesc desc = CGRawInterface::GetDepthStencilStateDesc(eDSDepthWrite);
            desc.readmask = 1;
            desc.writemask = 0;
            desc.stencilref = 0;
            desc.stencilmode = SGDepthStencilStateDesc::eStencilOneSided;
            desc.frontstencilstate.func = SGStencilStateDesc::eEqual;
            desc.frontstencilstate.passop = SGStencilStateDesc::eKeep;
            return CGRawInterface::AddDepthStencilState(desc);
        }();
        CGRawInterface::SetDepthStencilState(context, writeds);
    } else if (enableprepass && ::NLeq::gLessEqual)  // the Adreno does no coarse depth test (LRZ) for "equal"; alpha-tested meshes need it, their prepass has holes
        CGRawInterface::SetDepthStencilState(context, ::NLeq::gLessEqual == 2 ? (unsigned int)eDSDepthTest : depthtestds);
    renderer.RenderDrawData<CGDrawData>(context, CGRenderPool::eForwardOpaques, viewportidx);
    CGRawInterface::SetDepthStencilState(context, enableprepass ? depthequalds : eDSDepthWrite);
#else
    renderer.RenderDrawData<CGDrawData>(context, CGRenderPool::eForwardOpaques, viewportidx);
#endif
    renderer.RenderDrawData<CGDrawData>(context, CGRenderPool::eOpaqueAlphaTested, viewportidx);
    CGRawInterface::SetRasterizerState(context, eRSNoCull, 0);
    renderer.RenderDrawData<CGDynamicDrawData>(context, CGRenderPool::eDynamicForwardOpaques, viewportidx);

    if (!CGRenderConfig::EnableFullPrepass() && CGShadowMapPool::SDSMEnabled(fsfx)) {
        CGRawInterface::UnbindRenderTargets(context, 8);
        CGlobal<CGShadowMapPool>::Instance()->ReduceDepthBuffer(*asyncctxt, viewportidx);
    }
    rendertargets.End(context);

    skydomertstate.Begin(context, viewportidx);
    CGRawInterface::SetRasterizerState(context, eRSBackFaceCullNoZClip, 0);
    CGRawInterface::SetDepthStencilState(context, depthtestds);
    const CGlobal<CGRenderTargetManager> rtmanager(nullptr);
    const C2iVector vpsize = CGRenderConfig::ViewportSize(viewportidx, rtmanager->DisplaySize());
    CGRawInterface::SetViewport(context, 0, 0, vpsize.x, vpsize.y, 1.0f, 1.0f);
    context.InvalidateCachedState();
    if (renderer.CountDrawData(CGRenderPool::eSkydome, viewportidx) > 0)
        renderer.RenderDrawData<CGDrawData>(context, CGRenderPool::eSkydome, viewportidx);
    CGRawInterface::SetViewport(context, 0, 0, vpsize.x, vpsize.y, 0.0f, 1.0f);

    CGRawInterface::SetRasterizerState(context, eRSBackFaceCull, 0);
    CGRawInterface::SetDepthStencilState(context, depthtestds);
    CGRawInterface::SetBlendMode(context, eBlendSkirt);
    context.InvalidateCachedState();
    renderer.RenderDrawData<CGDrawData>(context, CGRenderPool::eSkirts, viewportidx);
    skydomertstate.End(context);

    velocityrtstate.Begin(context, viewportidx);
    CGRawInterface::SetRasterizerState(context, eRSBackFaceCull, 0);
    CGRawInterface::SetDepthStencilState(context, depthtestds);
    CGRawInterface::SetBlendMode(context, eBlendOpaque);
    context.InvalidateCachedState();
    renderer.RenderDrawData<CGDrawData>(context, CGRenderPool::eVelocity, viewportidx);
    velocityrtstate.End(context);
}
}

namespace NRadEngine {
int CGRenderPassMain::OnResize()
{
    skydomertstate.OnResize();
    velocityrtstate.OnResize();
    return CGRenderPass::OnResize();
}
}

namespace NRadEngine {
CGRenderPassTransparents::CGRenderPassTransparents(const CPresenceInit &init)
    : CGRenderPass(init), resolvemap(nullptr), refractionmap(nullptr), depthtestds(0xffffffff), nodepthtestds(0xffffffff)
{
    name = "Transparent Pass";
    rtstate.rendertargets[0] = kMainPassMap;
    rtstate.depthtarget = kDefaultDepth;
    rtstate.flags.Set(0x103);
    rtstate.clearflags = 0;
    rtstate.syncflags.Clear(eBeginRT0Sync);
    SetApplyRTState(0);
}
}

namespace NRadEngine {
extern const CSymbol64 kResolveMap;
extern const CSymbol64 kRefractionMap;
extern const CSymbol64 kNonMSAADepth;

int CGRenderPassTransparents::Initialize()
{
    RAD_RETURN_ON_ERROR(CGRenderPass::Initialize());
    CGlobal<CGRenderTargetManager> manager(nullptr);
    resolvemap = manager->FindRenderTexture(kResolveMap);
    refractionmap = manager->FindRenderTexture(kRefractionMap);

    if (CGRenderConfig::EnableRefraction()) {
        CGRenderTargetState::SGRTState refractionrtdesc;
        refractionrtdesc.rendertargets[0] = kResolveMap;
        refractionrtdesc.depthtarget = kNonMSAADepth;
        refractionrtdesc.flags.Set(0x103);
        refractionrtdesc.clearflags = 0;
        RAD_RETURN_ON_ERROR(refractionrtstate.Initialize(refractionrtdesc));
        MakeRenderPoolState(CGRenderPool::eRefractions, refractionrtstate, eRSBackFaceCull, eDSDepthTest, eBlendOpaque);
    }

    CGRenderTargetState::SGRTState uirtdesc;
    uirtdesc.rendertargets[0] = kResolveMap;
    uirtdesc.depthtarget = kNonMSAADepth;
    uirtdesc.flags.Set(0x107);
    uirtdesc.clearflags = 0;
    RAD_RETURN_ON_ERROR(uirtstate.Initialize(uirtdesc));

    SGFSEffectInit fsinit;
    fsinit.name = "Low-Res Composite";
    fsinit.assetid = RAD_SYM("fs_lowrescomposite");
    fsinit.rtstate.rendertargets[0] = kMainPassMap;
    fsinit.rtstate.flags.Set(0x100);
    fsinit.renderstate.blendmode = eBlendPremultipledAlpha;
    fsinit.creatertstate = 0;
    rendertargets.FillOutRenderState(fsinit.renderstate);
    for (unsigned __int64 i = 0; i < kNumMSAAModes; ++i)
        composite.AddPermutation(kMSAAPermutations[i] | 8);
    RAD_RETURN_ON_ERROR(composite.Initialize(fsinit));
    RAD_RETURN_ON_ERROR(resolve.Initialize());

    if (CGRenderConfig::VREnabled()) {
        SGDepthStencilStateDesc dsdesc = CGRawInterface::GetDepthStencilStateDesc(eDSDepthTest);
        dsdesc.readmask = 1;
        dsdesc.writemask = 0;
        dsdesc.stencilref = 0;
        dsdesc.stencilmode = SGDepthStencilStateDesc::eStencilOneSided;
        dsdesc.frontstencilstate.func = SGStencilStateDesc::eEqual;
        dsdesc.frontstencilstate.passop = SGStencilStateDesc::eKeep;
        depthtestds = CGRawInterface::AddDepthStencilState(dsdesc);

        dsdesc = CGRawInterface::GetDepthStencilStateDesc(eDSNoDepthTest);
        dsdesc.readmask = 1;
        dsdesc.writemask = 0;
        dsdesc.stencilref = 0;
        dsdesc.stencilmode = SGDepthStencilStateDesc::eStencilOneSided;
        dsdesc.frontstencilstate.func = SGStencilStateDesc::eEqual;
        dsdesc.frontstencilstate.passop = SGStencilStateDesc::eKeep;
        nodepthtestds = CGRawInterface::AddDepthStencilState(dsdesc);
    } else {
        depthtestds = eDSDepthTest;
        nodepthtestds = eDSNoDepthTest;
    }

    MakeRenderPoolState(CGRenderPool::eTransparents, rendertargets, eRSBackFaceCull, depthtestds, eBlendTransparent);
    MakeRenderPoolState(CGRenderPool::eDynamicTransparents, rendertargets, eRSNoCull, depthtestds, eBlendTransparent);
    MakeRenderPoolState(CGRenderPool::eDynamicTransNoZTest, rendertargets, eRSNoCull, nodepthtestds, eBlendTransparent);
    MakeRenderPoolState(CGRenderPool::eParticles, rendertargets, eRSNoCull, depthtestds, eBlendTransparent);
    MakeRenderPoolState(CGRenderPool::eTransparentsPostAA, uirtstate, eRSBackFaceCull, eDSDepthTest, eBlendOpaque);
    return 0;
}
}

namespace NRadEngine {
int CGRenderPassTransparents::Shutdown()
{
    int erval = refractionrtstate.Shutdown();
    if (erval)
        return erval;

    erval = composite.Shutdown();
    if (erval)
        return erval;

    erval = uirtstate.Shutdown();
    if (erval)
        return erval;

    resolve.Shutdown();

    CGRawInterface::RemoveDepthStencilState(depthtestds);
    CGRawInterface::RemoveDepthStencilState(nodepthtestds);

    return CGRenderPass::Shutdown();
}
}

namespace NRadEngine {
void CGRenderPassTransparents::Begin(const CGRenderer &renderer, SGThreadContext &ctx, unsigned __int64 viewport) {
    for (unsigned __int64 i = 0; i < 2; ++i) {
        const C44Matrix &viewproj = renderer.GetViewProj(viewport, (ERenderView)i);
        rendertargets.Uniforms().Uniforms().k_pass_view_proj[i] = viewproj;
        uirtstate.Uniforms().Uniforms().k_pass_view_proj[i] = viewproj;
    }
    CGRenderPass::Begin(renderer, ctx, viewport);
}
}

namespace NRadEngine {

void CGRenderPassTransparents::Render(const CGRenderer &renderer, SGThreadContext &context, CGSComputeContext *asyncctxt, unsigned __int64 viewportidx)
{
    CGlobal<CGShadowMapPool>::Instance()->ShadowUniforms(viewportidx).Bind(context, 0x3f);
    context.InvalidateCachedState();
    rendertargets.Begin(context, viewportidx);
    if (CGlobal<CGDecalRenderer>::Instance() != nullptr)
        CGlobal<CGDecalRenderer>::Instance()->RenderTransparents(context, viewportidx);

    CGRawInterface::SetRasterizerState(context, eRSBackFaceCull, 0);
    CGRawInterface::SetDepthStencilState(context, depthtestds);
    renderer.RenderDrawData<CGDrawData>(context, CGRenderPool::eTransparents, viewportidx);
    CGRawInterface::SetRasterizerState(context, eRSNoCull, 0);
    CGRawInterface::SetDepthStencilState(context, depthtestds);
    renderer.RenderDrawData<CGDynamicDrawData>(context, CGRenderPool::eDynamicTransparents, viewportidx);
    CGRawInterface::SetRasterizerState(context, eRSNoCull, 0);
    if (renderer.CountDrawData(CGRenderPool::eParticles, viewportidx) > 0) {
        CGRawInterface::SetDepthStencilState(context, depthtestds);
        renderer.RenderDrawData<CGDynamicDrawData>(context, CGRenderPool::eParticles, viewportidx);
    }
    CGRawInterface::SetBlendMode(context, eBlendPremultipledAlpha);
    CGRawInterface::SetDepthStencilState(context, depthtestds);
    CGRawInterface::SetRasterizerState(context, eRSBackFaceCull, 0);
    CGlobal<CGGPUPSystemRenderer>::Instance()->RenderRibbons(viewportidx, context, 0);
    CGRawInterface::SetRasterizerState(context, eRSNoCull, 0);
    CGlobal<CGGPUPSystemRenderer>::Instance()->RenderBillboardSprites(viewportidx, context, 0);
    if (viewportidx == CGRenderConfig::NumActiveViewports() - 1)
        CGlobal<CGGPUPSystemRenderer>::Instance()->EndRender(context);

    CGRawInterface::SetRasterizerState(context, eRSNoCull, 0);
    CGRawInterface::SetDepthStencilState(context, nodepthtestds);
    renderer.RenderDrawData<CGDynamicDrawData>(context, CGRenderPool::eDynamicTransNoZTest, viewportidx);
    CGRawInterface::SetRasterizerState(context, eRSNoCull, 0);
    CGRawInterface::SetDepthStencilState(context, nodepthtestds);
    CGRawInterface::SetBlendMode(context, eBlendPremultipledAlpha);
    const unsigned int compositeperm = kMSAAPermutations[CGRenderConfig::MSAAMode()] | 8;
#ifdef LEQ_ANDROID
    // The half-size layer is clear unless one of these drew into it; blending it over both eyes cost 0.6 ms at full size
    static const CGRenderPool::ERenderPool kLowRes[] = {CGRenderPool::eLowResTransparents, CGRenderPool::eLowResParticles, CGRenderPool::eLightShaftFrontFace, CGRenderPool::eAirlightFrontFace,
                                                        CGRenderPool::eDirAirLight, CGRenderPool::eLightShaftBackFace, CGRenderPool::eAirlightBackFace};
    unsigned int drawn = ::NLeq::gWholeTargets || CGlobal<CGGPUPSystemRenderer>::Instance()->DrawsLowRes();
    for (const CGRenderPool::ERenderPool pool : kLowRes)
        drawn |= renderer.CountDrawData(pool, viewportidx) > 0;
    if (drawn)
#endif
    composite.Render(viewportidx, context, compositeperm);
    rendertargets.End(context);
    resolve.Render(renderer, context, asyncctxt, viewportidx);

    const unsigned __int64 numrefractions = renderer.CountDrawData(CGRenderPool::eRefractions, viewportidx);
    if (CGRenderConfig::EnableRefraction() && numrefractions > 0) {
#ifdef LEQ_ANDROID
        const C2iVector drawn = CGRenderConfig::ViewportSize(viewportidx, CGlobal<CGRenderTargetManager>(nullptr)->DisplaySize());
        ::NLeq::CopyDrawn(context.data, refractionmap->TextureData().texture.data, resolvemap->TextureData().texture.data, drawn.x, drawn.y);
#else
        CGRawInterface::CopyTexture(context, refractionmap->TextureData(), resolvemap->TextureData(), 1);
#endif
        refractionrtstate.Begin(context, viewportidx);
        CGRawInterface::SetRasterizerState(context, eRSBackFaceCull, 0);
        CGRawInterface::SetDepthStencilState(context, eDSDepthTest);
        CGRawInterface::SetBlendMode(context, eBlendOpaque);
        context.InvalidateCachedState();
        renderer.RenderDrawData<CGDrawData>(context, CGRenderPool::eRefractions, viewportidx);
        refractionrtstate.End(context);
    }
    CGRawInterface::SetPrimitiveType(context, eTriangles);
    CGRawInterface::UnbindVertexShader(context, 0);
    CGRawInterface::UnbindPixelShader(context);
    CGDrawDataBase::ResetCachedState();
    context.InvalidateCachedState();
    context.InvalidateCachedState();

    uirtstate.Begin(context, viewportidx);
    CGS::PushMarker(context, "UI Geometry");
    CGRawInterface::SetBlendMode(context, eBlendTransparent);
    CGRawInterface::SetDepthStencilState(context, eDSDepthTest);
    renderer.UI().Render(context, uirtstate.Uniforms(), eGeometryDepth, viewportidx);
    CGRawInterface::SetDepthStencilState(context, eDSDepthFail);
    renderer.UI().Render(context, uirtstate.Uniforms(), eGeometryDepthFail, viewportidx);
    CGRawInterface::SetDepthStencilState(context, eDSNoDepthTest);
    renderer.UI().Render(context, uirtstate.Uniforms(), eGeometry, viewportidx);
    CGDrawDataBase::ResetCachedState();
    CGRawInterface::UnbindIAResources(context);
    CGRawInterface::UnbindVertexShader(context, 0);
    CGRawInterface::UnbindPixelShader(context);
    context.InvalidateCachedState();
    CGS::PopMarker(context);

    CGS::PushMarker(context, "Post-AA Transparents");
    CGRawInterface::SetRasterizerState(context, eRSBackFaceCull, 0);
    CGRawInterface::SetDepthStencilState(context, eDSDepthTest);
    CGRawInterface::SetBlendMode(context, eBlendOpaque);
    context.InvalidateCachedState();
    renderer.RenderDrawData<CGDrawData>(context, CGRenderPool::eTransparentsPostAA, viewportidx);
    CGS::PopMarker(context);
    uirtstate.End(context);
}
}

namespace NRadEngine {
int CGRenderPassTransparents::OnResize()
{
    refractionrtstate.OnResize();
    composite.OnResize();
    uirtstate.OnResize();
    return CGRenderPass::OnResize();
}
}

namespace NRadEngine {
extern const CSymbol64 kBackBuffer;

CGRenderPassViewport::CGRenderPassViewport(const CPresenceInit &init)
    : CGRenderPass(init)
{
    name = "Viewport Composite Pass";
    rtstate.rendertargets[0] = kBackBuffer;
    rtstate.depthtarget = kEmptySymbol;
    rtstate.syncflags.Clear(eBeginRT0Sync);
    rtstate.syncflags.Clear(eEndRT0Sync);
    displaytarget = nullptr;
    vptarget = nullptr;
}
}

namespace NRadEngine {
CGRenderPassViewport::~CGRenderPassViewport()
{
}
}

namespace NRadEngine {
extern const CSymbol64 kViewportTarget;
extern const CSymbol64 kBackBuffer;

int CGRenderPassViewport::Initialize()
{
    RAD_RETURN_ON_ERROR(CGRenderPass::Initialize());
    const CGlobal<CGRenderTargetManager> manager(nullptr);
    vptarget = manager->FindRenderTexture(kViewportTarget);
    displaytarget = manager->FindRenderTarget(kBackBuffer);

    CAllocator &allocator = CMemoryContext::System();
    CArchive *archive = CGlobal<CArchive>::Instance();
    RAD_RETURN_ON_ERROR(vpcompositevs.Initialize(RAD_SYM("dof_vs"), archive, allocator, nullptr));
    RAD_RETURN_ON_ERROR(vpcompositeps[0][0].Initialize(RAD_SYM("finaldisplay_ps"), archive, allocator, vpcompositevs.Semantics()));
    RAD_RETURN_ON_ERROR(vpcompositeps[0][1].Initialize(RAD_SYM("finaldisplay_cubic_ps"), archive, allocator, vpcompositevs.Semantics()));
    RAD_RETURN_ON_ERROR(vpcompositeps[1][0].Initialize(RAD_SYM("finaldisplay_vr_ps"), archive, allocator, vpcompositevs.Semantics()));
    RAD_RETURN_ON_ERROR(vpcompositeps[1][1].Initialize(RAD_SYM("finaldisplay_vr_cubic_ps"), archive, allocator, vpcompositevs.Semantics()));
    RAD_RETURN_ON_ERROR(clearvrps.Initialize(RAD_SYM("clearvrtarget_ps"), archive, allocator, vpcompositevs.Semantics()));

    SGConstantBufferInit cbinit;
    cbinit.size = sizeof(SGFinalDisplayConstants);
    cbinit.dynamic = 1;
    cbinit.lifetime = eTemporary;
    cbinit.slot = 3;
    cbinit.name = "Final Display Constant Buffer";
    displaycb.Initialize(cbinit, CMemoryContext::GpuStack());
    return 0;
}
}

namespace NRadEngine {
int CGRenderPassViewport::Shutdown() {
    vpcompositevs.Shutdown();
    vpcompositeps[0][0].Shutdown();
    vpcompositeps[0][1].Shutdown();
    vpcompositeps[1][0].Shutdown();
    vpcompositeps[1][1].Shutdown();
    clearvrps.Shutdown();
    displaytarget = 0;
    vptarget = 0;
    displaycb.Shutdown();
    return CGRenderPass::Shutdown();
}
}

namespace NRadEngine {
void CGRenderPassViewport::Render(const CGRenderer &renderer, SGThreadContext &context, CGSComputeContext *asyncctxt, unsigned __int64 viewportidx) {
    if (viewportidx == 0) {
        if (CGRenderConfig::VREnabled() && CGRenderConfig::MaxViewports() > 1)
            CGRawInterface::CopyRenderTarget(context, CVR::RenderTarget(), vptarget->RenderTarget(), 1);
        CGRawInterface::BeginRenderTarget(context, displaytarget->RenderTarget());
    }
    const C2iVector displaysize((int)displaytarget->Width(), (int)displaytarget->Height());
    C4iVector vpoffsetsize = CGRenderConfig::ViewportDisplayOffsetSize(viewportidx, displaysize);
    const C2Vector vpfraction = CGRenderConfig::ViewportFraction(viewportidx, displaysize);
    C2Vector uvclamp(1.0f);
    const C2iVector vpsize = CGRenderConfig::ViewportSize(viewportidx, displaysize);
    if (vpsize.x < (int)vptarget->Width() || vpsize.y < (int)vptarget->Height())
        uvclamp = (C2Vector(vpsize) - 0.5f) / C2Vector(vptarget->Size());
    unsigned int usecubic = 0;
    const unsigned int vrviewport = CGRenderConfig::VREnabled() && viewportidx == 0;
    SGTexture vptexture;
    if (vrviewport) {
        CGRawInterface::SetViewport(context, 0, 0, displaysize.x, displaysize.y, 0.0f, 1.0f);
        vptexture = CVR::RenderTargetTexture();
        usecubic = CGRenderConfig::EnableHiQualityVPScaling();
    } else {
        if (viewportidx == 0)
            CGRawInterface::ClearRenderTarget(context, displaytarget->RenderTarget(), renderer.ClearColor());
        if (vpsize.x != vpoffsetsize.z || vpsize.y != vpoffsetsize.w)
            usecubic = CGRenderConfig::EnableHiQualityVPScaling();
        vpoffsetsize.y = displaysize.y - vpoffsetsize.y;
        vpoffsetsize.y = CMath::Max(0, vpoffsetsize.y - vpoffsetsize.w);
        CGRawInterface::SetViewport(context, vpoffsetsize.x, vpoffsetsize.y, vpoffsetsize.z, vpoffsetsize.w, 0.0f, 1.0f);
        if (vpoffsetsize.x < 0 || vpoffsetsize.y < 0 || vpoffsetsize.x + vpoffsetsize.z > displaysize.x || vpoffsetsize.y + vpoffsetsize.w > displaysize.y) {
            unsigned int x = CMath::Min(vpoffsetsize.x, displaysize.x);
            unsigned int y = CMath::Min(vpoffsetsize.y, displaysize.y);
            const unsigned int w = CMath::Clamp<int>(vpoffsetsize.z, 0, displaysize.x - x);
            const unsigned int h = CMath::Clamp<int>(vpoffsetsize.w, 0, displaysize.y - y);
            CGRawInterface::SetScissor(context, x, y, w, h);
        }
        vptexture = vptarget->Texture();
    }
    CGRawInterface::SetBlendMode(context, eBlendOpaque);
    CGRawInterface::SetDepthStencilState(context, 0);
    CGRawInterface::SetRasterizerState(context, eRSNoCull, 0);
    CGRawInterface::UnbindIAResources(context);
    CGRawInterface::SetPrimitiveType(context, static_cast<EPrimType>(4));
    const SGVertexShader &vs = vpcompositevs.Shader();
    const SGPixelShader &ps = vpcompositeps[vrviewport][usecubic].Shader();
    CGRawInterface::SetVertexShader(context, vs);
    CGRawInterface::SetPixelShader(context, ps);
    const float displayaspect = (float)displaysize.y / (float)displaysize.x;
    SGFinalDisplayConstants constants;
    constants.displaygamma = 1.0f - CGRenderConfig::DisplayGamma() * 0.5f;
    constants.aspectratio = displayaspect;
    constants.vrdisplaywarp = 0.0f;
    constants.vrdisplayscaleinv = C2Vector(1.0f);
    constants.viewportfade = CGRenderConfig::ViewportFade(viewportidx);
    constants.vpfraction = vpfraction;
    constants.uvclamp = uvclamp;
    if (vrviewport) {
        C2Vector vrdisplayscale(CGRenderConfig::VRDisplayScale());
        const float vraspect = (float)vptarget->Height() / (float)(vptarget->Width() / 2);
        if (vraspect > displayaspect)
            vrdisplayscale.y *= vraspect / displayaspect;
        else
            vrdisplayscale.x *= displayaspect / vraspect;
        constants.vrdisplaywarp = CGRenderConfig::VRDisplayWarp();
        constants.vrdisplayscaleinv = C2Vector(1.0f) / vrdisplayscale;
    }
    CGRawInterface::SetPSInputTextures(context, vptexture, 0);
    CGRawInterface::SetPSSamplers(context, CGRawInterface::LinearClampSampler(), 0);
    displaycb.MapAndSetData(constants);
    displaycb.ConstantBufferBind(context, 0x10);
#ifdef LEQ_ANDROID
    if (!vrviewport)
#endif
    CGRawInterface::Draw(context, 3);
    CGRawInterface::UnbindPSInputs(context, 1);
    rendertargets.End(context);
    if (vrviewport && CGRenderConfig::ForceVRMonoRender()) {
        CGRawInterface::BeginRenderTarget(context, vptarget->RenderTarget());
        CGRawInterface::SetRenderTarget(context, vptarget->RenderTarget());
        const unsigned int w = (unsigned int)vptarget->Width();
        const unsigned int h = (unsigned int)vptarget->Height();
        CGRawInterface::SetPixelShader(context, clearvrps.Shader());
        CGRawInterface::SetViewport(context, w / 2, 0, w / 2, h, 0.0f, 1.0f);
        CGRawInterface::Draw(context, 3);
        CGRawInterface::EndRenderTarget(context, vptarget->RenderTarget());
    }
    CGDrawDataBase::ResetCachedState();
    CGRawInterface::UnbindIAResources(context);
    CGRawInterface::UnbindVertexShader(context, 0);
    CGRawInterface::UnbindPixelShader(context);
    context.InvalidateCachedState();
}
}

namespace NRadEngine {
extern const CSymbol64 kBackBuffer;

CGRenderPass2D::CGRenderPass2D(const CPresenceInit &init)
    : CGRenderPass(init), displaysize(0)
{
    name = "2D Elements Pass";
    rtstate.rendertargets[0] = kBackBuffer;
    rtstate.depthtarget = kEmptySymbol;
    rtstate.flags.Set(CGRenderTargetState::eUseSRGBTargets);
    rtstate.syncflags.Clear(eBeginRT0Sync);
    rtstate.syncflags.Clear(eEndRT0Sync);
    SetRenderPriority(ePostViewport);
    SetApplyRTState(0);
    displaytarget = nullptr;
}
}

namespace NRadEngine {
CGRenderPass2D::~CGRenderPass2D() {}
}

namespace NRadEngine {
int CGRenderPass2D::Initialize()
{
    int erval = CGRenderPass::Initialize();
    if (erval)
        return erval;

    MakeRenderPoolState(CGRenderPool::eTransparents2d, rendertargets, eRSNoCull, eDSNoDepthTest, eBlendTransparent);

    const CGlobal<CGRenderTargetManager> manager(nullptr);
    displaytarget = manager->FindRenderTarget(kBackBuffer);
    return 0;
}
}

namespace NRadEngine {
int CGRenderPass2D::Shutdown() { return CGRenderPass::Shutdown(); }
}

namespace NRadEngine {
void CGRenderPass2D::Begin(const CGRenderer &renderer, SGThreadContext &context, unsigned __int64 viewportidx)
{
    displaysize = CCanvas::Current_().DisplaySize();
    C44Matrix &viewproj = rendertargets.Uniforms().Uniforms().k_pass_view_proj[0];
    C2iVector size = displaysize;
    const C2iVector forcedres = CGRenderConfig::ForcedUIResolution();
    if (forcedres.x > 0 && forcedres.y > 0)
        size = forcedres;
    viewproj.Ortho((float)size.x, 0.0f, (float)size.y, 0.0f, -1.0f, 1.0f);
    CGRenderPass::Begin(renderer, context, viewportidx);
}
}

namespace NRadEngine {
void CGRenderPass2D::Render(const CGRenderer &renderer, SGThreadContext &ctx, CGSComputeContext *, unsigned __int64 viewport) {
    rendertargets.Begin(ctx, viewport);
    ctx.InvalidateCachedState();
    CGRawInterface::SetViewport(ctx, 0, 0, displaysize.x, displaysize.y, 0.0f, 1.0f);
    CGRawInterface::SetDepthStencilState(ctx, 0);
    CGRawInterface::SetRasterizerState(ctx, eRSNoCull, 0);
    CGRawInterface::SetBlendMode(ctx, eBlendTransparent);
    renderer.UI().Render(ctx, rendertargets.Uniforms(), eOrthographic2D, viewport);
    rendertargets.End(ctx);
}
}

namespace NRadEngine {
int CGRenderPass2D::OnResize() { return CGRenderPass::OnResize(); }
}

namespace NRadEngine {
int CGRenderPassDebug2D::InitializeDataUI(SGUIRenderData &data, unsigned __int64 maxverts, unsigned __int64 maxindices)
{
    CAllocator &gpuallocator = CMemoryContext::GpuStack();
    CAllocator &cpuallocator = CMemoryContext::System();
    data.maxverts = maxverts;
    data.maxindices = maxindices;

    SGConstantBufferInit cbinit;
    cbinit.size = sizeof(SGIMGUIConstants);
    cbinit.dynamic = 1;
    cbinit.lifetime = eTemporary;
    cbinit.slot = 3;
    cbinit.name = "UI Constant Buffer";
    data.cbuffer.Initialize(cbinit, gpuallocator);

    SGStructuredBufferInit sbinit;
    sbinit.name = "UI Vertex Buffer";
    sbinit.stride = 20;
    sbinit.numelements = maxverts;
    sbinit.dynamic = 1;
    sbinit.data = nullptr;
    sbinit.lifetime = ePersistent;
    data.vbuffer.Initialize(sbinit, gpuallocator);

    SGIndexBufferInit ibinit;
    ibinit.name = "UI Index Buffer";
    ibinit.numelements = maxindices;
    ibinit.ibtype = eIB_U32;
    ibinit.dynamic = 1;
    ibinit.data = nullptr;
    ibinit.lifetime = ePersistent;
    data.ibuffer.Initialize(ibinit, gpuallocator);

    CArchive *archive = CGlobal<CArchive>::Instance();
    if (int erval = data.vshader.Initialize(RAD_SYM("imgui_vs"), archive, cpuallocator, nullptr))
        return erval;
    if (int erval = data.pshader.Initialize(RAD_SYM("imgui_ps"), archive, cpuallocator, data.vshader.Semantics()))
        return erval;
    return 0;
}
}

namespace NRadEngine {
int CGRenderPassDebug2D::ShutdownDataUI(SGUIRenderData &data)
{
    data.cbuffer.Shutdown();
    data.vbuffer.Shutdown();
    data.ibuffer.Shutdown();
    data.vshader.Shutdown();
    data.pshader.Shutdown();
    return 0;
}
}

namespace NRadEngine {
CGRenderPassDebug2D::CGRenderPassDebug2D(const CPresenceInit &init)
    : CGRenderPass(init), displaysize(0)
{
    name = "Debug 2D Pass";
    rtstate.rendertargets[0] = kBackBuffer;
    rtstate.depthtarget = kEmptySymbol;
    rtstate.syncflags.Clear(eBeginRT0Sync);
    SetRenderPriority(ePostViewport);
    SetApplyRTState(0);
    displaytarget = nullptr;
}
}

namespace NRadEngine {
CGRenderPassDebug2D::~CGRenderPassDebug2D()
{
}
}

namespace NRadEngine {
extern const CSymbol64 kBackBuffer;
extern const unsigned __int64 kGuiMaxVertices;
extern const unsigned __int64 kGuiMaxIndices;

int CGRenderPassDebug2D::Initialize()
{
    int erval = CGRenderPass::Initialize();
    if (erval)
        return erval;

    MakeRenderPoolState(CGRenderPool::eDebugs2d, rendertargets, eRSNoCull, eDSNoDepthTest, eBlendTransparent);
    MakeRenderPoolState(CGRenderPool::eText, rendertargets, eRSNoCull, eDSNoDepthTest, eBlendTransparent);
    MakeRenderPoolState(CGRenderPool::eOpaques2d, rendertargets, eRSNoCull, eDSNoDepthTest, eBlendOpaque);
    MakeRenderPoolState(CGRenderPool::eUI2, rendertargets, eRSNoCull, eDSNoDepthTest, eBlendTransparent);
    MakeRenderPoolState(CGRenderPool::eTransparents2d, rendertargets, eRSNoCull, eDSNoDepthTest, eBlendTransparent);

    const CGlobal<CGRenderTargetManager> manager(nullptr);
    displaytarget = manager->FindRenderTarget(kBackBuffer);

    const unsigned int hudenabled = CVR::HUDEnabled();
    const unsigned __int64 numuis = CGRenderConfig::VREnabled() && hudenabled ? 2 : 1;
    for (unsigned __int64 i = 0; i < numuis; ++i)
        RAD_RETURN_ON_ERROR(InitializeDataUI(uidata[i], kGuiMaxVertices, kGuiMaxIndices));
    return 0;
}
}

namespace NRadEngine {

int CGRenderPassDebug2D::Shutdown()
{
    for (unsigned __int64 i = 0; i < 2; ++i)
        RAD_RETURN_ON_ERROR(ShutdownDataUI(uidata[i]));
    return CGRenderPass::Shutdown();
}
}

namespace NRadEngine {
void CGRenderPassDebug2D::Begin(const CGRenderer &renderer, SGThreadContext &context, unsigned __int64 viewportidx)
{
    displaysize = CCanvas::Current_().DisplaySize();
    rendertargets.Uniforms().Uniforms().k_pass_view_proj[0].Ortho2D((float)displaysize.x, (float)displaysize.y, -1.0f, 1.0f);

    const unsigned int hudenabled = CVR::HUDEnabled();
    const unsigned __int64 numuis = CGRenderConfig::VREnabled() && hudenabled ? 2 : 1;
    for (unsigned __int64 i = 0; i < numuis; ++i) {
        for (unsigned __int64 view = 0; view < 2; ++view)
            uidata[i].constants.viewproj[view] = rendertargets.Uniforms().Uniforms().k_pass_view_proj[view];
    }
    CGRenderPass::Begin(renderer, context, viewportidx);
}
}

namespace NRadEngine {

void CGRenderPassDebug2D::Render(const CGRenderer &renderer, SGThreadContext &context, CGSComputeContext *asyncctxt, unsigned __int64 viewportidx)
{
    rendertargets.Begin(context, viewportidx);

    const unsigned int hudenabled = CVR::HUDEnabled();
    const unsigned __int64 numuis = CGRenderConfig::VREnabled() && hudenabled ? 2 : 1;
    for (unsigned __int64 i = 0; i < numuis; ++i) {
        SGRenderTarget rendertarget;
        if (hudenabled && CVR::HUDVisible() && renderer.EnableVR() && i == 0) {
            rendertarget = CVR::HUDRenderTarget();
            CGRawInterface::SetRenderTarget(context, rendertarget);
            CGRawInterface::ClearRenderTarget(context, rendertarget, C4Vector(0.0f));
        } else if (renderer.EnableVR() && (unsigned int)i == 1) {
            rendertarget = displaytarget->RenderTarget();
            CGRawInterface::SetRenderTarget(context, rendertarget);
        } else {
            rendertarget = displaytarget->RenderTarget();
        }
        context.InvalidateCachedState();

        CGRawInterface::SetViewport(context, 0, 0, displaysize.x, displaysize.y, 0.0f, 1.0f);
        CGRawInterface::SetDepthStencilState(context, eDSNoDepthTest);
        CGRawInterface::SetRasterizerState(context, eRSNoCull, 0);
        CGRawInterface::SetBlendMode(context, eBlendTransparent);
        NRadGui::Render(context, rendertarget, uidata[i]);
        CGRawInterface::SetRasterizerState(context, eRSNoCull, 0);
        renderer.RenderDrawData<CGDynamicDrawData>(context, CGRenderPool::eText, viewportidx);
        CGRawInterface::SetBlendMode(context, eBlendOpaque);
        renderer.RenderDrawData<CGDynamicDrawData>(context, CGRenderPool::eOpaques2d, viewportidx);
        CGRawInterface::SetBlendMode(context, eBlendTransparent);
        renderer.RenderDrawData<CGDynamicDrawData>(context, CGRenderPool::eTransparents2d, viewportidx);
    }
}
}

namespace NRadEngine {
extern const CSymbol64 kOutlineTarget;

CGRenderPassOutlines::CGRenderPassOutlines(const CPresenceInit &init)
    : CGRenderPass(init)
{
    name = "Outline Pass";
    for (unsigned int i = 0; i < 4; ++i)
        depthfailds[i] = 0xffffffff;
    rtstate.rendertargets[0] = kOutlineTarget;
    rtstate.depthtarget = kDefaultDepth;
    rtstate.flags.Set(0x103);
    rtstate.clearflags = 1;
    rtstate.resolveflags.Set(eResolveRT0);
    SetRenderPriority(eViewport);
    SetUsesAliasedTargets(1);
}
}

namespace NRadEngine {
CGRenderPassOutlines::~CGRenderPassOutlines()
{
}
}

namespace NRadEngine {
extern const CSymbol64 kOutlineTarget;
extern const CSymbol64 kOutlineEdgeTarget;

int CGRenderPassOutlines::Initialize()
{
    int erval = CGRenderPass::Initialize();
    if (erval)
        return erval;

    SGFSEffectInit fsinit;
    fsinit.name = "Outline Edge Detection";
    fsinit.assetid = RAD_SYM("fs_edgedetect");
    fsinit.rtstate.rendertargets[0] = kOutlineEdgeTarget;
    fsinit.rtstate.flags.Set(0x100);
    fsinit.renderstate.rsstate = eRSNoCull;
    fsinit.renderstate.dsstate = eDSNoDepthTest;
    fsinit.renderstate.blendmode = eBlendOpaque;
    edgedetect.SetGenericTexture(0, kOutlineTarget);
    for (unsigned int ch0 = 0; ch0 < 2; ++ch0)
        for (unsigned int ch1 = 0; ch1 < 2; ++ch1)
            for (unsigned int ch2 = 0; ch2 < 2; ++ch2)
                for (unsigned int ch3 = 0; ch3 < 2; ++ch3)
                    edgedetect.AddPermutation(8 | (ch0 ? 0x400 : 0) | (ch1 ? 0x800 : 0) | (ch2 ? 0x1000 : 0) | (ch3 ? 0x2000 : 0));
    erval = edgedetect.Initialize(fsinit);
    if (erval)
        return erval;

    MakeRenderPoolState(CGRenderPool::eOutlines, rendertargets, eRSBackFaceCull, eDSDepthTest, eBlendAdditive);
    for (unsigned int i = 0; i < 4; ++i) {
        SGDepthStencilStateDesc dsdesc = CGRawInterface::GetDepthStencilStateDesc(eDSDepthFail);
        dsdesc.stencilmode = SGDepthStencilStateDesc::eStencilOneSided;
        dsdesc.frontstencilstate.func = SGStencilStateDesc::eEqual;
        dsdesc.frontstencilstate.passop = SGStencilStateDesc::eKeep;
        dsdesc.readmask = uint8_(1u << (i + 1));
        dsdesc.writemask = 0;
        dsdesc.stencilref = 0;
        depthfailds[i] = CGRawInterface::AddDepthStencilState(dsdesc);
        MakeRenderPoolState((CGRenderPool::ERenderPool)(CGRenderPool::eOutlinesDepthFail0 + i), rendertargets, eRSBackFaceCull, depthfailds[i], eBlendAdditive);
    }
    CGRenderer::SetRenderPoolState(CGRenderPool::eOutlineLegacy, SGRenderStateDesc::DummyState());
    return 0;
}
}

namespace NRadEngine {
int CGRenderPassOutlines::Shutdown()
{
    int erval = edgedetect.Shutdown();
    if (erval)
        return erval;
    for (unsigned int i = 0; i < 4; ++i)
        CGRawInterface::RemoveDepthStencilState(depthfailds[i]);
    return CGRenderPass::Shutdown();
}
}

namespace NRadEngine {
#ifdef LEQ_ANDROID
// Begin, Render and End are consecutive calls on the same context. An empty
// mask gives transparent black. Keep that result even after a nonempty frame.
static thread_local bool skipEmptyOutline;
static bool EmptyOutline(const CGRenderer &renderer, unsigned __int64 viewportidx) {
    if (renderer.CountDrawData(CGRenderPool::eOutlines, viewportidx))
        return false;
    for (unsigned i = 0; i < 4; ++i)
        if (renderer.CountDrawData((CGRenderPool::ERenderPool)(CGRenderPool::eOutlinesDepthFail0 + i), viewportidx))
            return false;
    return true;
}
#endif
void CGRenderPassOutlines::Begin(const CGRenderer &renderer, SGThreadContext &context, unsigned __int64 viewportidx)
{
#ifdef LEQ_ANDROID
    skipEmptyOutline = false;
#endif
    if (!CGlobal<CGFullScreenEffectSettings>::Instance()->outline.OutlineEnabled())
        return;
#ifdef LEQ_ANDROID
    if (::NLeq::gEmptyOutline && EmptyOutline(renderer, viewportidx)) {
        CGlobal<CGRenderTargetManager> mgr(nullptr);
        if (const auto *edge = mgr->FindRenderTexture(kOutlineEdgeTarget)) {
            CGRawInterface::AliasBarrier(context);
            CGRawInterface::ClearRenderTarget(context, edge->RenderTarget(), C4Vector(0.0f));
            skipEmptyOutline = true;
            return;
        }
    }
#endif
    CGRenderPass::Begin(renderer, context, viewportidx);
}
}

namespace NRadEngine {
void CGRenderPassOutlines::End(const CGRenderer &renderer, SGThreadContext &context, unsigned __int64 viewportidx)
{
#ifdef LEQ_ANDROID
    if (skipEmptyOutline)
        return;
#endif
    if (!CGlobal<CGFullScreenEffectSettings>::Instance()->outline.OutlineEnabled())
        return;
    CGRenderPass::End(renderer, context, viewportidx);
}
}

namespace NRadEngine {
void NRadEngine::CGRenderPassOutlines::Render(const NRadEngine::CGRenderer& renderer, NRadEngine::SGThreadContext& context, NRadEngine::CGSComputeContext* asyncctxt, unsigned __int64 vpidx) {
#ifdef LEQ_ANDROID
    if (skipEmptyOutline)
        return;
#endif
    NRadEngine::CGlobal<NRadEngine::CGFullScreenEffectSettings> settings(0);
    if (!NRadEngine::CMath::FuzzyCmpGT(settings->outline.intensity, 0.0f, 4.76837158203125e-07f)) {
        return;
    }
    NRadEngine::CGRawInterface::SetBlendMode(context, NRadEngine::eBlendMax);
    NRadEngine::CGRawInterface::SetRasterizerState(context, NRadEngine::eRSBackFaceCull, 0);
    context.InvalidateCachedState();
    NRadEngine::CGRawInterface::SetDepthStencilState(context, NRadEngine::eDSDepthTest);
    renderer.RenderDrawData<NRadEngine::CGDynamicDrawData>(context, NRadEngine::CGRenderPool::eOutlines, vpidx);
    for (unsigned int i = 0; i < 4; ++i) {
        NRadEngine::CGRawInterface::SetDepthStencilState(context, depthfailds[i]);
        renderer.RenderDrawData<NRadEngine::CGDynamicDrawData>(context, static_cast<NRadEngine::CGRenderPool::ERenderPool>(NRadEngine::CGRenderPool::eOutlinesDepthFail0 + i), vpidx);
    }
    rendertargets.End(context);
    NRadEngine::CGRawInterface::SetBlendMode(context, NRadEngine::eBlendOpaque);
    NRadEngine::CGRawInterface::SetRasterizerState(context, NRadEngine::eRSNoCull, 0);
    NRadEngine::CGRawInterface::SetDepthStencilState(context, NRadEngine::eDSNoDepthTest);
    unsigned int mode = 8;
    mode |= (0.0f < settings->outline.channel0.a) ? 0x400 : 0;
    mode |= (0.0f < settings->outline.channel1.a) ? 0x800 : 0;
    mode |= (0.0f < settings->outline.channel2.a) ? 0x1000 : 0;
    mode |= (0.0f < settings->outline.channel3.a) ? 0x2000 : 0;
    edgedetect.Render(vpidx, context, mode);
}
}

namespace NRadEngine {
int CGRenderPassOutlines::OnResize()
{
    edgedetect.OnResize();
    return CGRenderPass::OnResize();
}
}

namespace NRadEngine {
void CGRenderPassOutlines::AddDummyRenderPoolStates() {
    SGRenderStateDesc desc = SGRenderStateDesc::DummyState();
    CGRenderer::SetRenderPoolState(CGRenderPool::eOutlines, desc);
    for (unsigned int i = 0; i < 4; ++i)
        CGRenderer::SetRenderPoolState((CGRenderPool::ERenderPool)(CGRenderPool::eOutlinesDepthFail0 + i), desc);
    CGRenderer::SetRenderPoolState(CGRenderPool::eOutlineLegacy, desc);
}
}

namespace NRadEngine {

void CGRenderPassFullscreenEffects::RenderBloom(SGThreadContext &context, CGSComputeContext *asyncctxt, unsigned __int64 viewportidx)
{
    const CGFullScreenEffectSettings &fssettings = *CGlobal<CGFullScreenEffectSettings>::Instance();
    if ((fssettings.bloom.magnitude > 1.1920929e-07f || fssettings.altbloom.magnitude > 1.1920929e-07f) && CGRenderConfig::EnableBloom()) {
        unsigned int permutation = 8;
        permutation |= AltFXEnabled() ? 0x800000 : 0;
        bloom.Render(viewportidx, context, permutation);
        if (fssettings.bloom.HiQuality()) {
            if (CGRenderConfig::UseMediumQualityBloom())
                bloomdownscale0.Render(viewportidx, context, 8);
            bloomblurcs.Render(*asyncctxt, context, fssettings.bloom.bluriterations, viewportidx);
            if (CGRenderConfig::UseMediumQualityBloom())
                bloomupscale1.Render(viewportidx, context, 8);
        } else {
            RenderLowQualityBloom(context, viewportidx);
        }
    }
}
}

namespace NRadEngine {
void CGRenderPassFullscreenEffects::RenderLowQualityBloom(SGThreadContext& context, unsigned __int64 viewportidx)
{
    bloomdownscale0.Render(viewportidx, context, 8);
    bloomdownscale1.Render(viewportidx, context, 8);

    const CGFullScreenEffectSettings& fssettings = *CGlobal<CGFullScreenEffectSettings>::Instance();
    for (unsigned __int64 i = 0; i < fssettings.bloom.bluriterations; ++i)
    {
        bloomblurh.Render(viewportidx, context, 8);
        bloomblurv.Render(viewportidx, context, 16);
    }

    bloomupscale0.Render(viewportidx, context, 8);
    bloomupscale1.Render(viewportidx, context, 8);
}
}

namespace NRadEngine {
void CGRenderPassFullscreenEffects::RenderDOF(const CGRenderer &renderer, SGThreadContext &context, unsigned __int64 viewportidx) {
    if (EnableDOF(viewportidx)) dof.Render(context, renderer.GetViewUniforms(viewportidx), viewportidx);
    else dofdisabled.Render(viewportidx, context, 8);
}
}

namespace NRadEngine {

void CGRenderPassFullscreenEffects::RenderMotionBlur(const CGRenderer &renderer, SGThreadContext &context, unsigned __int64 viewportidx)
{
    if (CGRenderConfig::CanEnableMotionBlur()) {
        const unsigned int cutmask = 0xfffffffd;
        if (EnableMotionBlur(viewportidx) && !renderer.AnyCameraCut(cutmask)) {
            velocitytiles_2.Render(viewportidx, context, 0x10);
            velocitytiles_4.Render(viewportidx, context, 8);
            velocitytiles_8.Render(viewportidx, context, 8);
            velocitytiles_16.Render(viewportidx, context, 8);
            velocitytiles_32.Render(viewportidx, context, 8);
            velocityneighbormax.Render(viewportidx, context, 8);
            motionblur.Render(viewportidx, context, 8);
        } else {
            motionblur.Render(viewportidx, context, 0x100000);
        }
    } else {
        motionblurdisabled.Render(viewportidx, context, 8);
    }
}
}

namespace NRadEngine {
extern const unsigned int kTMPermutations[];

void CGRenderPassFullscreenEffects::RenderToneMapping(SGThreadContext &context, unsigned __int64 viewportidx)
{
    bloomblurcs.Sync(context);
#ifdef LEQ_ANDROID
    if (::NLeq::gBloomBorder && viewportidx == 0 && CGRenderConfig::VREnabled() && CGRenderConfig::EnableBloom()) {
        extern const CSymbol64 kBloom;
        CGlobal<CGRenderTargetManager> mgr(nullptr);
        const C2iVector drawn = CGRenderConfig::ViewportSize(0, mgr->DisplaySize());
        const auto *b = mgr->FindRenderTexture(kBloom);
        const auto *s = mgr->FindRenderTexture(kRefractionMap);
        if (b && s)
            ::NLeq::PadBloom(context.data, b->TextureData().texture.data, s->TextureData().texture.data, drawn.x / 2, drawn.y / 2);
    }
#endif

    const CGFullScreenEffectSettings &settings = *CGlobal<CGFullScreenEffectSettings>::Instance();
    unsigned int tmpermutation = kTMPermutations[settings.tonemapping.type];
    tmpermutation |= CGRenderConfig::MSAAEnabled() ? 0x200000 : 0;
    tmpermutation |= AltFXEnabled() ? 0x800000 : 0;
    tmpermutation |= CGRenderConfig::VREnabled() ? 0x2000000 : 0;

    unsigned int simplified = 1;
    if (EnableDOF(viewportidx) || EnableLensFlares(viewportidx) || AltFXEnabled())
        simplified = 0;
    if (CMath::FuzzyCmpNE(settings.distortion.amount, 0.0f, 4.76837158e-07f))
        simplified = 0;
    if (settings.outline.OutlineEnabled())
        simplified = 0;
    tmpermutation |= simplified ? 0x2000 : 0;

    CGFullScreenEffect &fx = EnableFXAA() ? tonemapping_fxaa : tonemapping;
    fx.Render(viewportidx, context, tmpermutation);
}
}

namespace NRadEngine {
void CGRenderPassFullscreenEffects::RenderLensFlares(SGThreadContext &context, unsigned __int64 viewportidx)
{
    if (!EnableLensFlares(viewportidx))
        return;
    unsigned int permutation = 8;
    permutation |= CGRenderConfig::MSAAEnabled() ? 0x200000 : 0;
    permutation |= AltFXEnabled() ? 0x800000 : 0;
    flarethreshold.Render(viewportidx, context, permutation);
    flaredownscale.Render(viewportidx, context, 0x8008);
    lensflares.Render(context, viewportidx);
    if (flarert)
        flarert->GenerateMipMaps(context);
}
}

namespace NRadEngine {
extern const CSymbol64 kResolveMap;

CGRenderPassFullscreenEffects::CGRenderPassFullscreenEffects(const CPresenceInit &init)
    : CGRenderPass(init), flarert(nullptr), mainpasstexture(nullptr), dofoutput(nullptr)
{
    name = "Full Screen Effects Pass";
    SetRenderTarget(0, kResolveMap);
    SetApplyRTState(0);
    SetUsesAliasedTargets(1);
}
}

namespace NRadEngine {
CGRenderPassFullscreenEffects::~CGRenderPassFullscreenEffects()
{
}
}

namespace NRadEngine {
extern const CSymbol64 kBloom;
extern const CSymbol64 kBloomBlurH;
extern const CSymbol64 kBloomBlurV;
extern const CSymbol64 kBloomDownscale0;
extern const CSymbol64 kBloomDownscale1;
extern const CSymbol64 kBloomSrc;
extern const CSymbol64 kBloomUpscale0;
extern const CSymbol64 kDOF;
extern const CSymbol64 kDOFSrc;
extern const CSymbol64 kFlareInputMap;
extern const CSymbol64 kFlareMap;
extern const CSymbol64 kFlareSplatMap;
extern const CSymbol64 kFlareThresholdMap;
extern const CSymbol64 kFlareTmpMap;
extern const CSymbol64 kHiResBloomBlur;
extern const CSymbol64 kMotionBlur;
extern const CSymbol64 kOutlineEdgeTarget;
extern const CSymbol64 kResolveMap;
extern const CSymbol64 kToneMapped;
extern const CSymbol64 kVelocityMap;
extern const CSymbol64 kVelocityTileMap_16;
extern const CSymbol64 kVelocityTileMap_2;
extern const CSymbol64 kVelocityTileMap_32;
extern const CSymbol64 kVelocityTileMap_4;
extern const CSymbol64 kVelocityTileMap_8;
extern const CSymbol64 kVelocityTiles;
extern const CSymbol64 kViewportTarget;

int CGRenderPassFullscreenEffects::Initialize()
{
    RAD_RETURN_ON_ERROR(CGRenderPass::Initialize());
    EnableAsyncCompute(1, CGS::eGfxComputePipe);

    SGFSEffectInit fsinit;
    if (CGRenderConfig::CanEnableMotionBlur()) {
        fsinit = SGFSEffectInit();
        fsinit.name = "Velocity Tile Generation";
        fsinit.assetid = RAD_SYM("fs_velocitytiles");
        fsinit.rtstate.rendertargets[0] = kVelocityTileMap_2;
        fsinit.rtstate.flags.Set(0x100);
        velocitytiles_2.AddPermutation(0x10);
        velocitytiles_2.SetGenericTexture(0, kVelocityMap);
        RAD_RETURN_ON_ERROR(velocitytiles_2.Initialize(fsinit));

        fsinit = SGFSEffectInit();
        fsinit.name = "Velocity Tile Generation";
        fsinit.assetid = RAD_SYM("fs_velocitytiles");
        fsinit.rtstate.rendertargets[0] = kVelocityTileMap_4;
        fsinit.rtstate.flags.Set(0x100);
        velocitytiles_4.AddPermutation(8);
        velocitytiles_4.SetGenericTexture(0, kVelocityTileMap_2);
        RAD_RETURN_ON_ERROR(velocitytiles_4.Initialize(fsinit));

        fsinit = SGFSEffectInit();
        fsinit.name = "Velocity Tile Generation";
        fsinit.assetid = RAD_SYM("fs_velocitytiles");
        fsinit.rtstate.rendertargets[0] = kVelocityTileMap_8;
        fsinit.rtstate.flags.Set(0x100);
        velocitytiles_8.AddPermutation(8);
        velocitytiles_8.SetGenericTexture(0, kVelocityTileMap_4);
        RAD_RETURN_ON_ERROR(velocitytiles_8.Initialize(fsinit));

        fsinit = SGFSEffectInit();
        fsinit.name = "Velocity Tile Generation";
        fsinit.assetid = RAD_SYM("fs_velocitytiles");
        fsinit.rtstate.rendertargets[0] = kVelocityTileMap_16;
        fsinit.rtstate.flags.Set(0x100);
        velocitytiles_16.AddPermutation(8);
        velocitytiles_16.SetGenericTexture(0, kVelocityTileMap_8);
        RAD_RETURN_ON_ERROR(velocitytiles_16.Initialize(fsinit));

        fsinit = SGFSEffectInit();
        fsinit.name = "Velocity Tile Generation";
        fsinit.assetid = RAD_SYM("fs_velocitytiles");
        fsinit.rtstate.rendertargets[0] = kVelocityTileMap_32;
        fsinit.rtstate.flags.Set(0x100);
        velocitytiles_32.AddPermutation(8);
        velocitytiles_32.SetGenericTexture(0, kVelocityTileMap_16);
        RAD_RETURN_ON_ERROR(velocitytiles_32.Initialize(fsinit));

        fsinit = SGFSEffectInit();
        fsinit.name = "Velocity Neighbor Checking";
        fsinit.assetid = RAD_SYM("fs_velocityneighbormax");
        fsinit.rtstate.rendertargets[0] = kVelocityTiles;
        fsinit.rtstate.flags.Set(0x100);
        velocityneighbormax.AddPermutation(8);
        velocityneighbormax.SetGenericTexture(0, kVelocityTileMap_32);
        RAD_RETURN_ON_ERROR(velocityneighbormax.Initialize(fsinit));

        fsinit = SGFSEffectInit();
        fsinit.name = "Motion Blur";
        fsinit.assetid = RAD_SYM("fs_motionblur");
        fsinit.rtstate.rendertargets[0] = kMotionBlur;
        fsinit.rtstate.flags.Set(0x100);
        motionblur.AddPermutation(8);
        motionblur.AddPermutation(0x100000);
        RAD_RETURN_ON_ERROR(motionblur.Initialize(fsinit));
    } else if (CGRenderConfig::CanEnableDepthOfField()) {
        fsinit = SGFSEffectInit();
        fsinit.name = "Motion Blur Disabled";
        fsinit.assetid = RAD_SYM("fs_downsample");
        fsinit.rtstate.rendertargets[0] = kMotionBlur;
        fsinit.rtstate.flags.Set(0x100);
        motionblurdisabled.AddPermutation(8);
        motionblurdisabled.SetGenericTexture(0, kResolveMap);
        RAD_RETURN_ON_ERROR(motionblurdisabled.Initialize(fsinit));
    }

    if (CGRenderConfig::CanEnableMotionBlur()) {
        fsinit = SGFSEffectInit();
        fsinit.name = "Depth of Field Disabled";
        fsinit.assetid = RAD_SYM("fs_downsample");
        fsinit.rtstate.rendertargets[0] = kDOF;
        fsinit.rtstate.flags.Set(0x100);
        dofdisabled.AddPermutation(8);
        dofdisabled.SetGenericTexture(0, kDOFSrc);
        RAD_RETURN_ON_ERROR(dofdisabled.Initialize(fsinit));
    }

    if (CGRenderConfig::CanEnableDepthOfField()) {
        RAD_RETURN_ON_ERROR(dof.Initialize());
    }

    bloom.AddPermutation(8);

    fsinit = SGFSEffectInit();
    fsinit.name = "Bloom Threshold";
    fsinit.assetid = RAD_SYM("fs_bloom");
    fsinit.rtstate.rendertargets[0] = kBloomSrc;
    fsinit.rtstate.flags.Set(0x100);
    bloom.AddPermutation(0x800008);
    RAD_RETURN_ON_ERROR(bloom.Initialize(fsinit));

    fsinit = SGFSEffectInit();
    fsinit.name = "Bloom Downsample";
    fsinit.assetid = RAD_SYM("fs_downsample");
    fsinit.rtstate.rendertargets[0] = kBloomDownscale0;
    fsinit.rtstate.flags.Set(0x100);
    bloomdownscale0.AddPermutation(8);
    bloomdownscale0.SetGenericTexture(0, kBloomSrc);
    RAD_RETURN_ON_ERROR(bloomdownscale0.Initialize(fsinit));

    fsinit = SGFSEffectInit();
    fsinit.name = "Bloom Downsample";
    fsinit.assetid = RAD_SYM("fs_downsample");
    fsinit.rtstate.rendertargets[0] = kBloomDownscale1;
    fsinit.rtstate.flags.Set(0x100);
    bloomdownscale1.AddPermutation(8);
    bloomdownscale1.SetGenericTexture(0, kBloomDownscale0);
    RAD_RETURN_ON_ERROR(bloomdownscale1.Initialize(fsinit));

    fsinit = SGFSEffectInit();
    fsinit.name = "Bloom Blur H";
    fsinit.assetid = RAD_SYM("fs_bloomblur");
    fsinit.rtstate.rendertargets[0] = kBloomBlurH;
    fsinit.rtstate.flags.Set(0x100);
    bloomblurh.AddPermutation(8);
    bloomblurh.SetGenericTexture(0, kBloomDownscale1);
    RAD_RETURN_ON_ERROR(bloomblurh.Initialize(fsinit));

    fsinit = SGFSEffectInit();
    fsinit.name = "Bloom Blur V";
    fsinit.assetid = RAD_SYM("fs_bloomblur");
    fsinit.rtstate.rendertargets[0] = kBloomBlurV;
    fsinit.rtstate.flags.Set(0x100);
    bloomblurv.AddPermutation(0x10);
    bloomblurv.SetGenericTexture(0, kBloomBlurH);
    RAD_RETURN_ON_ERROR(bloomblurv.Initialize(fsinit));

    fsinit = SGFSEffectInit();
    fsinit.name = "Bloom Upscale";
    fsinit.assetid = RAD_SYM("fs_downsample");
    fsinit.rtstate.rendertargets[0] = kBloomUpscale0;
    fsinit.rtstate.flags.Set(0x100);
    bloomupscale0.AddPermutation(8);
    bloomupscale0.SetGenericTexture(0, kBloomBlurV);
    RAD_RETURN_ON_ERROR(bloomupscale0.Initialize(fsinit));

    fsinit = SGFSEffectInit();
    fsinit.name = "Bloom Upscale";
    fsinit.assetid = RAD_SYM("fs_downsample");
    fsinit.rtstate.rendertargets[0] = kBloom;
    fsinit.rtstate.flags.Set(0x100);
    bloomupscale1.AddPermutation(8);
    bloomupscale1.SetGenericTexture(0, kBloomUpscale0);
    RAD_RETURN_ON_ERROR(bloomupscale1.Initialize(fsinit));

    const CSymbol64 bloominput = CGRenderConfig::UseMediumQualityBloom() ? kBloomDownscale0 : kBloomSrc;
    const CSymbol64 bloomoutput = CGRenderConfig::UseMediumQualityBloom() ? kBloomDownscale0 : kBloom;
    RAD_RETURN_ON_ERROR(bloomblurcs.Initialize(bloominput, kHiResBloomBlur, bloomoutput, "Bloom CS Blur"));

    CGlobal<CGRenderTargetManager> manager(nullptr);
    if (CGRenderConfig::CanEnableLensFlares()) {
        fsinit = SGFSEffectInit();
        fsinit.name = "Flare Threshold";
        fsinit.assetid = RAD_SYM("fs_flaredownscale");
        fsinit.rtstate.flags.Set(0x100);
        fsinit.rtstate.rendertargets[0] = kFlareThresholdMap;
        flarethreshold.AddPermutation(8);
        flarethreshold.AddPermutation(0x200008);
        flarethreshold.AddPermutation(0x800008);
        flarethreshold.AddPermutation(0xa00008);
        flarethreshold.SetGenericTexture(0, kDOF);
        RAD_RETURN_ON_ERROR(flarethreshold.Initialize(fsinit));

        fsinit = SGFSEffectInit();
        fsinit.name = "Flare Downscale";
        fsinit.assetid = RAD_SYM("fs_downsample");
        fsinit.rtstate.rendertargets[0] = kFlareInputMap;
        flaredownscale.AddPermutation(0x8008);
        flaredownscale.SetGenericTexture(0, kFlareThresholdMap);
        RAD_RETURN_ON_ERROR(flaredownscale.Initialize(fsinit));

        RAD_RETURN_ON_ERROR(lensflares.Initialize(kFlareInputMap, kFlareTmpMap, kFlareSplatMap, kFlareMap));
        flarert = manager->FindRenderTexture(kFlareMap);
    }

    fsinit = SGFSEffectInit();
    fsinit.name = "Tone Mapping";
    fsinit.assetid = RAD_SYM("fs_tonemapping");
    fsinit.rtstate.flags.Set(0x100);
    fsinit.rtstate.rendertargets[0] = kViewportTarget;
    const CSymbol64 flaremap = CGRenderConfig::CanEnableLensFlares() ? kFlareMap : kBloom;
    tonemapping.SetGenericTexture(0, kBloom);
    tonemapping.SetGenericTexture(1, flaremap);
    tonemapping.SetGenericTexture(3, kOutlineEdgeTarget);
    AddToneMappingPermutations(tonemapping);
    RAD_RETURN_ON_ERROR(tonemapping.Initialize(fsinit));

    fsinit = SGFSEffectInit();
    fsinit.name = "Tone Mapping";
    fsinit.assetid = RAD_SYM("fs_tonemapping");
    fsinit.rtstate.flags.Set(0x100);
    fsinit.rtstate.rendertargets[0] = kToneMapped;
    tonemapping_fxaa.SetGenericTexture(0, kBloom);
    tonemapping_fxaa.SetGenericTexture(1, flaremap);
    tonemapping_fxaa.SetGenericTexture(3, kOutlineEdgeTarget);
    AddToneMappingPermutations(tonemapping_fxaa);
    RAD_RETURN_ON_ERROR(tonemapping_fxaa.Initialize(fsinit));

    fsinit = SGFSEffectInit();
    fsinit.name = "FXAA";
    fsinit.assetid = RAD_SYM("fs_fxaa");
    fsinit.rtstate.flags.Set(0x100);
    fsinit.rtstate.rendertargets[0] = kViewportTarget;
    for (unsigned __int64 i = 0; i < kNumFXAAModes; ++i) {
        fxaa.AddPermutation(kFXAAPermutations[i]);
        fxaa.AddPermutation(kFXAAPermutations[i] | 0x4000);
    }
    fxaa.SetGenericTexture(0, kToneMapped);
    RAD_RETURN_ON_ERROR(fxaa.Initialize(fsinit));

    mainpasstexture = manager->FindRenderTexture(kResolveMap);
    if (CGRenderConfig::CanEnableDepthOfField() || CGRenderConfig::CanEnableMotionBlur())
        dofoutput = manager->FindRenderTexture(kDOF);
    return 0;
}
}

namespace NRadEngine {
int CGRenderPassFullscreenEffects::Shutdown()
{
    int erval = tonemapping_fxaa.Shutdown();
    if (erval)
        return erval;
    erval = fxaa.Shutdown();
    if (erval)
        return erval;
    erval = tonemapping.Shutdown();
    if (erval)
        return erval;
    if (CGRenderConfig::CanEnableLensFlares()) {
        erval = lensflares.Shutdown();
        if (erval)
            return erval;
        erval = flaredownscale.Shutdown();
        if (erval)
            return erval;
        erval = flarethreshold.Shutdown();
        if (erval)
            return erval;
    }
    erval = bloomblurcs.Shutdown();
    if (erval)
        return erval;
    erval = bloomupscale1.Shutdown();
    if (erval)
        return erval;
    erval = bloomupscale0.Shutdown();
    if (erval)
        return erval;
    erval = bloomblurv.Shutdown();
    if (erval)
        return erval;
    erval = bloomblurh.Shutdown();
    if (erval)
        return erval;
    erval = bloomdownscale1.Shutdown();
    if (erval)
        return erval;
    erval = bloomdownscale0.Shutdown();
    if (erval)
        return erval;
    erval = bloom.Shutdown();
    if (erval)
        return erval;
    if (CGRenderConfig::CanEnableDepthOfField()) {
        erval = dof.Shutdown();
        if (erval)
            return erval;
    }
    erval = dofdisabled.Shutdown();
    if (erval)
        return erval;
    if (CGRenderConfig::CanEnableDepthOfField()) {
        erval = motionblur.Shutdown();
        if (erval)
            return erval;
        erval = velocityneighbormax.Shutdown();
        if (erval)
            return erval;
        erval = velocitytiles_32.Shutdown();
        if (erval)
            return erval;
        erval = velocitytiles_16.Shutdown();
        if (erval)
            return erval;
        erval = velocitytiles_8.Shutdown();
        if (erval)
            return erval;
        erval = velocitytiles_4.Shutdown();
        if (erval)
            return erval;
        erval = velocitytiles_2.Shutdown();
        if (erval)
            return erval;
    } else {
        erval = motionblurdisabled.Shutdown();
        if (erval)
            return erval;
    }
    return CGRenderPass::Shutdown();
}
}

namespace NRadEngine {

extern const unsigned int kFXAAPermutations[];

void CGRenderPassFullscreenEffects::Render(const CGRenderer &renderer, SGThreadContext &context, CGSComputeContext *asyncctxt, unsigned __int64 viewportidx)
{
    CGRawInterface::SetDepthStencilState(context, eDSNoDepthTest);
    CGRawInterface::SetRasterizerState(context, eRSNoCull, 0);
    CGRawInterface::SetBlendMode(context, eBlendOpaque);

    const unsigned int skipblur = !EnableMotionBlur(viewportidx) && !EnableDOF(viewportidx);
    const CGRenderTexture *tminput = dofoutput;
    if (skipblur) {
        tminput = mainpasstexture;
    } else {
        RenderMotionBlur(renderer, context, viewportidx);
        RenderDOF(renderer, context, viewportidx);
    }

    bloom.OverrideTexture(RAD_SYM("k_fsfx_texture_0"), &tminput->Texture());
    tonemapping.OverrideTexture(RAD_SYM("k_fsfx_texture_2"), &tminput->Texture());
    tonemapping_fxaa.OverrideTexture(RAD_SYM("k_fsfx_texture_2"), &tminput->Texture());
    if (CGRenderConfig::EnableLensFlares())
        flarethreshold.OverrideTexture(RAD_SYM("k_fsfx_texture_0"), &tminput->Texture());

    CGlobal<CGAutoExposureCS>::Instance()->Render(viewportidx, context);
    RenderBloom(context, asyncctxt, viewportidx);
    RenderLensFlares(context, viewportidx);
    RenderToneMapping(context, viewportidx);

    if (EnableFXAA()) {
        const CGFullScreenEffectSettings &settings = *CGlobal<CGFullScreenEffectSettings>::Instance();
        unsigned int permutation = kFXAAPermutations[CGRenderConfig::EnableFXAA() ? settings.fxaa.mode : 0];
        const float sharpening = CGRenderConfig::SharpeningAmount();
        if (sharpening > 0.0f)
            permutation |= 0x4000;
        fxaa.RTState().SetClearColor(C4Vector(sharpening), 0);
        fxaa.Render(viewportidx, context, permutation);
    }
}
}

namespace NRadEngine {
int CGRenderPassFullscreenEffects::OnResize() {
    tonemapping_fxaa.OnResize();
    fxaa.OnResize();
    tonemapping.OnResize();
    flaredownscale.OnResize();
    flarethreshold.OnResize();
    bloomupscale1.OnResize();
    bloomupscale0.OnResize();
    bloomblurv.OnResize();
    bloomblurh.OnResize();
    bloomdownscale1.OnResize();
    bloomdownscale0.OnResize();
    bloom.OnResize();
    dofdisabled.OnResize();
    motionblur.OnResize();
    velocityneighbormax.OnResize();
    velocitytiles_32.OnResize();
    velocitytiles_16.OnResize();
    velocitytiles_8.OnResize();
    velocitytiles_4.OnResize();
    velocitytiles_2.OnResize();
    motionblurdisabled.OnResize();
    return CGRenderPass::OnResize();
}
}

namespace NRadEngine {
void CGRenderPass2D::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
void CGRenderPassAltFX::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
void CGRenderPassCascadeShadows::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
void CGRenderPassDebug2D::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
void CGRenderPassDecals::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
void CGRenderPassFullscreenEffects::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
void CGRenderPassLowresTransparents::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
void CGRenderPassMain::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
void CGRenderPassOutlines::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
void CGRenderPassPrepass::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
void CGRenderPassShadows::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
void CGRenderPassTransparents::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
void CGRenderPassViewport::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}
