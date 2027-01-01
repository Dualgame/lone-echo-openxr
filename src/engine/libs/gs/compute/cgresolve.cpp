#ifdef LEQ_ANDROID
#include "leq_test.h"
#include "leq_warp.h"
#endif
#include "engine/libs/numerics/c2vector.h"
#include <stddef.h>
namespace NRadEngine {
struct SGResolveConstants {
public:
    ::NRadEngine::C2Vector viewportsize;
    ::NRadEngine::C2Vector vpreprojectscale;
    float temporalblendweight = 0.0f;
    float medrescutoff = 0.0f;
    float lowresblendweight = 0.0f;
    unsigned int enabletemporalaa = 0;
    unsigned int framenum = 0;
};
}
static_assert(sizeof(::NRadEngine::SGResolveConstants) == 36, "sizeof NRadEngine::SGResolveConstants");
static_assert(offsetof(::NRadEngine::SGResolveConstants, viewportsize) == 0, "offsetof NRadEngine::SGResolveConstants::viewportsize");
static_assert(offsetof(::NRadEngine::SGResolveConstants, vpreprojectscale) == 8, "offsetof NRadEngine::SGResolveConstants::vpreprojectscale");
static_assert(offsetof(::NRadEngine::SGResolveConstants, temporalblendweight) == 16, "offsetof NRadEngine::SGResolveConstants::temporalblendweight");
static_assert(offsetof(::NRadEngine::SGResolveConstants, medrescutoff) == 20, "offsetof NRadEngine::SGResolveConstants::medrescutoff");
static_assert(offsetof(::NRadEngine::SGResolveConstants, lowresblendweight) == 24, "offsetof NRadEngine::SGResolveConstants::lowresblendweight");
static_assert(offsetof(::NRadEngine::SGResolveConstants, enabletemporalaa) == 28, "offsetof NRadEngine::SGResolveConstants::enabletemporalaa");
static_assert(offsetof(::NRadEngine::SGResolveConstants, framenum) == 32, "offsetof NRadEngine::SGResolveConstants::framenum");
#include "gs/compute/cgresolve.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "gs/cgstandaloneshader.h"
#include "error/errormacros.h"
#include "engine/libs/archive/carchive.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/gs/cgstandaloneshader.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/gs/compute/cgresolve.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/gs/cgrendertargetmanager.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/numerics/halfvectors.h"
#include "engine/libs/gs/cgdepthbuffer.h"
#include "engine/libs/gs/cgdrawdata.h"
#include "engine/libs/gs/cgengineresources.h"
#include "engine/libs/gs/cgrawinterface.h"
#include "engine/libs/gs/cgrenderer.h"
#include "engine/libs/gs/cgrendertexture.h"
#include "engine/libs/gs/cgs.h"
#include "engine/libs/numerics/c2ivector.h"
#include "engine/libs/numerics/cmath.h"

namespace NRadEngine {
void CGResolve::Resolve(SGThreadContext &context, const SGTextureData &src, const SGRenderTarget &, const SGTextureOutput &,
                        const SGRenderTarget &dstrt, unsigned int enabletemporal, const SGTexture &prevframe,
                        const CGEngineUniforms<SGPerViewUniforms> &perview, C2iVector vpsize, C2iVector prevvpsize,
                        unsigned __int64 viewportidx)
{
    SGMarker marker(context, "MSAA Resolve + Temporal AA");

    unsigned int w = 0, h = 0;
    EEQAASamples numsamples = eEQAASamples1x;
    CGRawInterface::GetTextureInfo(src, w, h, numsamples);
    w = vpsize.x;
    h = vpsize.y;
    CGRawInterface::UnbindRenderTargets(context, 2);

    const unsigned int multires = CGRenderConfig::EnableMultiResVR() && viewportidx == 0;
    CGStandaloneShader<SGPixelShader> *shader = &customresolve[numsamples];
    const unsigned int enablebgpass = (enabletemporal && !CGRenderConfig::EnableBackgroundTAA()) ||
                                      (multires && !CGRenderConfig::EnableBackgroundMultiRes());

    if (multires)
        CGRawInterface::SetVertexShader(context, multiresinnervs.Shader());
    else
        CGRawInterface::SetVertexShader(context, fullscreentrivs.Shader());
    CGRawInterface::SetPixelShader(context, shader->Shader());
    CGRawInterface::UnbindIAResources(context);
    CGRawInterface::SetPrimitiveType(context, eTriangles);
    CGRawInterface::SetBlendMode(context, eBlendOpaque);
    CGRawInterface::SetRasterizerState(context, eRSNoCull, 0);
    CGRawInterface::SetViewport(context, 0, 0, w, h, 0.0f, 1.0f);
    CGRawInterface::BeginRenderTarget(context, dstrt);
    if (enablebgpass) {
        CGRawInterface::SetRenderTargets(context, &dstrt, 1, depthmap->ReadOnlyDepth(1, 1));
        CGRawInterface::SetDepthStencilState(context, 3);
    } else {
        CGRawInterface::SetRenderTarget(context, dstrt);
        CGRawInterface::SetDepthStencilState(context, 0);
    }

    const SGSamplerState &linearclamp = CGRawInterface::LinearClampSampler();

    SGMultiResMaskConstants mrconstants;
    mrconstants.hirescutoff = CGRenderConfig::VRHiResolutionCutoff();
    mrconstants.hirescutoff = CMath::Max((CMath::Floor(mrconstants.hirescutoff * (float)w) - 2.0f) / (float)w,
                                         (CMath::Floor(mrconstants.hirescutoff * (float)h) - 2.0f) / (float)h);
    mrconstants.medrescutoff = CGRenderConfig::VRMedResolutionCutoff();
    mrconstants.medrescutoff = CMath::Max((CMath::Floor(mrconstants.medrescutoff * (float)w) - 2.0f) / (float)w,
                                          (CMath::Floor(mrconstants.medrescutoff * (float)h) - 2.0f) / (float)h);
    mrconstants.framenum = 0;
    if (CGRenderConfig::EnableTemporalAA())
        mrconstants.framenum = (unsigned int)(CGS::CurrentFrame() & 0xffffffff);

    SGResolveConstants constants;
    constants.viewportsize = C2Vector(vpsize);
    constants.vpreprojectscale = C2Vector(prevvpsize) / C2Vector(vpsize);
    constants.temporalblendweight = CGRenderConfig::TemporalAABlendWeight();
    constants.medrescutoff = mrconstants.medrescutoff;
    constants.lowresblendweight = CGRenderConfig::LowResTemporalAABlendWeight();
    constants.enabletemporalaa = enabletemporal ? 1 : 0;
    constants.framenum = mrconstants.framenum;

    SGTexture inputs[] = { src.Texture(), prevframe, velocitymap->Texture(), depthmap->Texture() };
    resolvecb.MapAndSetData(constants);
    CGRawInterface::SetPSInputTextures(context, inputs, 4, 0);
    CGRawInterface::SetPSInputBuffers(context, *exposurebuffer, multiresoffsets.BufferInput(), 4);
    CGRawInterface::SetPSSamplers(context, linearclamp, 0);
    perview.Bind(context, 0x10);
    resolvecb.ConstantBufferBind(context, 0x10);
    if (multires) {
        multiresmaskcb.MapAndSetData(mrconstants);
        multiresmaskcb.ConstantBufferBind(context, 1);
    }

    CGlobal<CGEngineResources> engineresources(nullptr);
    const CGBuffer &multiresmaskib = engineresources->MultiResMaskIB();
    const CGBuffer &multiresinnermaskib = engineresources->MultiResInnerMaskIB();
    if (multires)
        CGRawInterface::DrawIndexed(context, (unsigned int)multiresinnermaskib.NumElements(), multiresinnermaskib.IndexBuffer(),
                                    (unsigned int)multiresinnermaskib.Stride(), 0);
    else
        CGRawInterface::Draw(context, 3);

    if (multires) {
        CGStandaloneShader<SGPixelShader> *multiresps = &customresolvemultires[numsamples];
        CGRawInterface::SetVertexShader(context, multiresouttervs.Shader());
        CGRawInterface::SetPixelShader(context, multiresps->Shader());
        CGRawInterface::DrawIndexed(context, (unsigned int)multiresmaskib.NumElements(), multiresmaskib.IndexBuffer(), (unsigned int)multiresmaskib.Stride(), 0);
    }

    if (enablebgpass) {
        constants.enabletemporalaa = enabletemporal && CGRenderConfig::EnableBackgroundTAA();
        resolvecb.MapAndSetData(constants);
        resolvecb.ConstantBufferBind(context, 0x10);
        CGRawInterface::SetDepthStencilState(context, 5);
        CGStandaloneShader<SGPixelShader> *bgshader = shader;
        if (multires && CGRenderConfig::EnableBackgroundMultiRes())
            bgshader = &customresolvemultires[numsamples];
        CGRawInterface::SetVertexShader(context, fullscreentrivs.Shader());
        CGRawInterface::SetPixelShader(context, bgshader->Shader());
        CGRawInterface::Draw(context, 3);
    }

#ifdef LEQ_ANDROID
    // Match the unmasked strips in the prepass. The 1x shader without history loads only SV_Position.
    const unsigned rim = viewportidx == 0 && CGRenderConfig::VREnabled() && numsamples == eEQAASamples1x
        ? ::NLeq::RimWidth(w, h) : 0;
    if (rim && (multires || enabletemporal)) {
        constants.enabletemporalaa = 0;
        resolvecb.MapAndSetData(constants);
        resolvecb.ConstantBufferBind(context, 0x10);
        CGRawInterface::SetDepthStencilState(context, 0);
        CGRawInterface::SetVertexShader(context, fullscreentrivs.Shader());
        CGRawInterface::SetPixelShader(context, shader->Shader());
        auto strip = [&](unsigned x, unsigned y, unsigned width, unsigned height) {
            CGRawInterface::SetScissor(context, x, y, width, height);
            CGRawInterface::Draw(context, 3);
        };
        strip(0, 0, w, rim);
        strip(0, h - rim, w, rim);
        strip(0, rim, rim, h - 2 * rim);
        strip(w / 2 - rim, rim, 2 * rim, h - 2 * rim);
        strip(w - rim, rim, rim, h - 2 * rim);
        CGRawInterface::SetScissor(context, 0, 0, w, h);
    }
#endif
    CGRawInterface::EndRenderTarget(context, dstrt);
    CGDrawDataBase::ResetCachedState();
    CGRawInterface::UnbindIAResources(context);
    CGRawInterface::UnbindVertexShader(context, 0);
    CGRawInterface::UnbindPixelShader(context);
    context.InvalidateCachedState();
    CGRawInterface::UnbindPSInputs(context, 6);
    CGRawInterface::UnbindRenderTargets(context, 1);
#ifdef LEQ_ANDROID
    if (viewportidx == 0 && CGRenderConfig::VREnabled())
        ::NLeq::WarpDraw(context.data, velocitymap->Texture().data, depthmap->Texture().data, w, h);
#endif
}
}

namespace NRadEngine {

extern const CSymbol64 kMainPassMap;
extern const CSymbol64 kResolveMap;
extern const CSymbol64 kVelocityMap;
extern const CSymbol64 kNonMSAADepth;
extern const CSymbol64 kPrevFrameMaps[4];

int CGResolve::Initialize()
{
    static const char *kMSAASuffix[] = {"", "_msaa2x", "_msaa4x"};
    CGlobal<CGRenderTargetManager> rtmgr(nullptr);
    mainpassmap = rtmgr->FindRenderTexture(kMainPassMap);
    resolvemap = rtmgr->FindRenderTexture(kResolveMap);
    velocitymap = rtmgr->FindRenderTexture(kVelocityMap);
    depthmap = rtmgr->FindDepthBuffer(kNonMSAADepth);
    exposurebuffer = rtmgr->FindBuffer(kExposureBuffer);

    const unsigned __int64 maxviewports = CGRenderConfig::MaxViewports();
    for (unsigned __int64 i = 0; i < maxviewports; ++i)
        prevframemaps[i] = rtmgr->FindRenderTexture(kPrevFrameMaps[i]);
    for (unsigned __int64 i = 0; i < 4; ++i)
        prevvpframes[i] = 0xffffffffffffffff;

    CArchive *archive = CGlobal<CArchive>::Instance();
    CAllocator &allocator = CMemoryContext::System();

    RAD_RETURN_ON_ERROR(fullscreentrivs.Initialize(RAD_SYM("dof_vs"), archive, allocator, nullptr));
    const CMemBlock *vssemantics = fullscreentrivs.Semantics();
    RAD_RETURN_ON_ERROR(multiresinnervs.Initialize(RAD_SYM("multiresinnermask_vs"), archive, allocator, nullptr));
    RAD_RETURN_ON_ERROR(multiresouttervs.Initialize(RAD_SYM("multiresmask_vs"), archive, allocator, nullptr));

    for (unsigned int i = 0; i < 3; ++i)
    {
        CFixedStringT<64> shadername("customresolve_ps");
        shadername += kMSAASuffix[i];
        RAD_RETURN_ON_ERROR(customresolve[i].Initialize(shadername.ToSymbol(1, 0), archive, allocator, vssemantics));
        shadername += "_multires";
        RAD_RETURN_ON_ERROR(customresolvemultires[i].Initialize(shadername.ToSymbol(1, 0), archive, allocator, vssemantics));
    }

    {
        SGConstantBufferInit cbinit;
        cbinit.size = sizeof(SGResolveConstants);
        cbinit.dynamic = 1;
        cbinit.lifetime = eTemporary;
        cbinit.slot = 3;
        cbinit.name = "Resolve Constant Buffer";
        resolvecb.Initialize(cbinit, CMemoryContext::GpuStack());
    }

    {
        SGConstantBufferInit cbinit;
        cbinit.size = sizeof(C3Vector);
        cbinit.dynamic = 1;
        cbinit.lifetime = eTemporary;
        cbinit.slot = 4;
        cbinit.name = "Multi-Res Mask CB";
        multiresmaskcb.Initialize(cbinit, CMemoryContext::GpuStack());
    }

    {
        SGStructuredBufferInit sbinit;
        sbinit.stride = sizeof(C2HVector) * 4;
        sbinit.numelements = 32;
        sbinit.dynamic = 0;
        sbinit.name = "Multi-Res Sample Offsets";

        C2HVector offsets[128] = {
            C2HVector(-1.0f, -1.0f), C2HVector(1.0f, 0.0f), C2HVector(1.0f, 1.0f), C2HVector(0.0f, 1.0f),
            C2HVector(-1.0f, 0.0f), C2HVector(1.0f, -1.0f), C2HVector(0.0f, 1.0f), C2HVector(-1.0f, 1.0f),
            C2HVector(-1.0f, 0.0f), C2HVector(0.0f, -1.0f), C2HVector(1.0f, -1.0f), C2HVector(-1.0f, 1.0f),
            C2HVector(-1.0f, -1.0f), C2HVector(0.0f, -1.0f), C2HVector(1.0f, 0.0f), C2HVector(1.0f, 1.0f),

            C2HVector(-1.0f, 1.0f), C2HVector(0.0f, -1.0f), C2HVector(1.0f, -1.0f), C2HVector(1.0f, 0.0f),
            C2HVector(-1.0f, 0.0f), C2HVector(-1.0f, -1.0f), C2HVector(0.0f, -1.0f), C2HVector(1.0f, 1.0f),
            C2HVector(-1.0f, 0.0f), C2HVector(-1.0f, -1.0f), C2HVector(1.0f, 1.0f), C2HVector(0.0f, 1.0f),
            C2HVector(-1.0f, 1.0f), C2HVector(1.0f, -1.0f), C2HVector(1.0f, 0.0f), C2HVector(0.0f, 1.0f),

            C2HVector(-1.0f, 0.0f), C2HVector(0.0f, -1.0f), C2HVector(1.0f, -1.0f), C2HVector(-1.0f, 1.0f),
            C2HVector(-1.0f, -1.0f), C2HVector(0.0f, -1.0f), C2HVector(1.0f, 0.0f), C2HVector(1.0f, 1.0f),
            C2HVector(-1.0f, -1.0f), C2HVector(1.0f, 0.0f), C2HVector(1.0f, 1.0f), C2HVector(0.0f, 1.0f),
            C2HVector(-1.0f, 0.0f), C2HVector(1.0f, -1.0f), C2HVector(0.0f, 1.0f), C2HVector(-1.0f, 1.0f),

            C2HVector(-1.0f, 0.0f), C2HVector(-1.0f, -1.0f), C2HVector(1.0f, 1.0f), C2HVector(0.0f, 1.0f),
            C2HVector(-1.0f, 1.0f), C2HVector(1.0f, -1.0f), C2HVector(1.0f, 0.0f), C2HVector(0.0f, 1.0f),
            C2HVector(-1.0f, 1.0f), C2HVector(0.0f, -1.0f), C2HVector(1.0f, -1.0f), C2HVector(1.0f, 0.0f),
            C2HVector(-1.0f, 0.0f), C2HVector(-1.0f, -1.0f), C2HVector(0.0f, -1.0f), C2HVector(1.0f, 1.0f),

            C2HVector(0.0f, -3.0f), C2HVector(1.0f, 0.0f), C2HVector(1.0f, 1.0f), C2HVector(0.0f, 1.0f),
            C2HVector(-1.0f, 0.0f), C2HVector(0.0f, -3.0f), C2HVector(0.0f, 1.0f), C2HVector(-1.0f, 1.0f),
            C2HVector(-1.0f, 0.0f), C2HVector(2.0f, 0.0f), C2HVector(2.0f, 1.0f), C2HVector(-1.0f, 1.0f),
            C2HVector(-2.0f, 0.0f), C2HVector(1.0f, 0.0f), C2HVector(1.0f, 1.0f), C2HVector(-2.0f, 1.0f),

            C2HVector(-3.0f, 0.0f), C2HVector(0.0f, -1.0f), C2HVector(1.0f, -1.0f), C2HVector(1.0f, 0.0f),
            C2HVector(-1.0f, 0.0f), C2HVector(-1.0f, -1.0f), C2HVector(0.0f, -1.0f), C2HVector(3.0f, 0.0f),
            C2HVector(-1.0f, 0.0f), C2HVector(-1.0f, -1.0f), C2HVector(2.0f, -1.0f), C2HVector(2.0f, 0.0f),
            C2HVector(-2.0f, 0.0f), C2HVector(-2.0f, -1.0f), C2HVector(1.0f, -1.0f), C2HVector(1.0f, 0.0f),

            C2HVector(0.0f, -1.0f), C2HVector(1.0f, -1.0f), C2HVector(1.0f, 2.0f), C2HVector(0.0f, 2.0f),
            C2HVector(-1.0f, -1.0f), C2HVector(0.0f, -1.0f), C2HVector(0.0f, 2.0f), C2HVector(-1.0f, 2.0f),
            C2HVector(-1.0f, -1.0f), C2HVector(2.0f, -1.0f), C2HVector(2.0f, 2.0f), C2HVector(-1.0f, 2.0f),
            C2HVector(-2.0f, -1.0f), C2HVector(1.0f, -1.0f), C2HVector(1.0f, 2.0f), C2HVector(-2.0f, 2.0f),

            C2HVector(0.0f, -2.0f), C2HVector(1.0f, -2.0f), C2HVector(1.0f, 1.0f), C2HVector(0.0f, 1.0f),
            C2HVector(-1.0f, -2.0f), C2HVector(0.0f, -2.0f), C2HVector(0.0f, 1.0f), C2HVector(-1.0f, 1.0f),
            C2HVector(-1.0f, -2.0f), C2HVector(2.0f, -2.0f), C2HVector(2.0f, 1.0f), C2HVector(-1.0f, 1.0f),
            C2HVector(-2.0f, -2.0f), C2HVector(1.0f, -2.0f), C2HVector(1.0f, 1.0f), C2HVector(-2.0f, 1.0f),
        };
        sbinit.data = offsets;
        multiresoffsets.Initialize(sbinit, CMemoryContext::GpuStack());
    }
    return 0;
}
}

namespace NRadEngine {
void CGResolve::Shutdown()
{
    for (unsigned __int64 i = 0; i < 3; ++i) {
        customresolve[i].Shutdown();
        customresolvemultires[i].Shutdown();
    }
    fullscreentrivs.Shutdown();
    multiresinnervs.Shutdown();
    multiresouttervs.Shutdown();
    resolvecb.Shutdown();
    multiresmaskcb.Shutdown();
    multiresoffsets.Shutdown();
}
}

namespace NRadEngine {
void CGResolve::Render(const CGRenderer &renderer, SGThreadContext &context, CGSComputeContext *, unsigned __int64 viewportidx)
{
    CGlobal<CGRenderTargetManager> rtmgr(nullptr);
    C2iVector vpsize = CGRenderConfig::ViewportSize(viewportidx, rtmgr->DisplaySize());
    const unsigned __int64 currfame = CGS::CurrentFrame();
    const bool continuous = currfame != 0 && prevvpframes[viewportidx] == currfame - 1;
    if (!continuous)
        prevvpsizes[viewportidx] = vpsize;

    if (CGRenderConfig::EnableCustomResolve()) {
        unsigned int enabletemporal = !renderer.AnyCameraCut(0xfffffffd) && CGRenderConfig::EnableTemporalAA();
#ifdef LEQ_ANDROID
        if (::NLeq::gHistory && !continuous)
            enabletemporal = 0;
#endif
        RAD_ASSERT(viewportidx <= (sizeof(prevframemaps) / sizeof(prevframemaps[0])));
        const CGRenderTexture *prevframemap = prevframemaps[viewportidx];
        RAD_ASSERT(prevframemap != nullptr);
        Resolve(context, mainpassmap->MSAATextureData(), mainpassmap->RenderTarget(), resolvemap->TextureOutput(),
                resolvemap->RenderTarget(), enabletemporal, prevframemap->Texture(), renderer.GetViewUniforms(viewportidx), vpsize,
                prevvpsizes[viewportidx], viewportidx);
        if (CGRenderConfig::EnableTemporalAA())
#ifdef LEQ_ANDROID
            ::NLeq::CopyDrawn(context.data, prevframemap->TextureData().texture.data, resolvemap->TextureData().texture.data, vpsize.x, vpsize.y);
#else
            CGRawInterface::CopyTexture(context, prevframemap->TextureData(), resolvemap->TextureData(), 1);
#endif
    } else if (CGRenderConfig::MSAAEnabled()) {
        CGRawInterface::ResolveRenderTarget(context, mainpassmap->RenderTarget(), resolvemap->RenderTarget(), mainpassmap->Format(), 1, 1);
    } else {
#ifdef LEQ_ANDROID
        ::NLeq::CopyDrawn(context.data, resolvemap->TextureData().texture.data, mainpassmap->TextureData().texture.data, vpsize.x, vpsize.y);
#else
        CGRawInterface::CopyTexture(context, resolvemap->TextureData(), mainpassmap->TextureData(), 1);
#endif
    }

    prevvpsizes[viewportidx] = vpsize;
    prevvpframes[viewportidx] = currfame;
#ifdef LEQ_ANDROID
    // A frame without the copy is not a history frame, even if its size is unchanged.
    if (::NLeq::gHistory && !(CGRenderConfig::EnableCustomResolve() && CGRenderConfig::EnableTemporalAA()))
        prevvpframes[viewportidx] = ~0ull;
#endif
}
}
