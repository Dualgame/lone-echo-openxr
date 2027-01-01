#ifdef LEQ_ANDROID
#include "leq_warp.h"
#include "leq_simplify.h"
#include "leq_prof.h"
#include "leq_test.h"
#endif
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "gs/cgrenderpool.h"
#include "multicore/ctaskkernel.h"
#include "gs/cgrenderconfig.h"
#include "numerics/cmath.h"
#include "gs/cgrenderpass.h"
#include "essentials/csymbol64.h"
#include "engine/libs/numerics/cbox.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/essentials/utils.h"
#include "engine/libs/gs/cfrustumculler.h"
#include "engine/libs/gs/cgrawinterface.h"
#include "engine/libs/gs/cgrendercollector.h"
#include "engine/libs/gs/cgs.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/numerics/c2ivector.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/gs/cgengineuniforms.h"
#include "engine/libs/gs/cgrendertargetmanager.h"
#include "engine/libs/numerics/ccolor3f.h"
#include "engine/libs/numerics/ccolor4f.h"
#include "gs/cgrenderuniformscontext.h"
#include "engine/libs/gs/cgrenderer.h"
#include "engine/libs/gs/data/sgirradiancevolumedata.h"
#include "engine/libs/multicore/ctaskscheduler.h"
#include "gs/cgrenderer.h"

namespace NRadEngine {
static SGRenderStateDesc poolrenderstates[53];
}

namespace NRadEngine {
static unsigned __int64 NumRenderPools()
{
    return CGRenderConfig::MaxViewports() * CGRenderPool::kNumViewportPools + (CGRenderPool::kNumRenderPools - CGRenderPool::kNumViewportPools);
}
}

namespace NRadEngine {
static void SortRenderPoolTask(CTaskKernel &, const STask &task) { ((CGRenderPool *)task.mem)->SortDescendingUint32(); }
}

namespace NRadEngine {
static void ValidateFSEffectSettings()
{
    CGFullScreenEffectSettings &settings = *CGlobal<CGFullScreenEffectSettings>::Instance();
    SGPerFrameUniforms &perframe = CGlobal<CGEngineUniforms<SGPerFrameUniforms> >::Instance()->Uniforms();

    const CGlobal<CGRenderer> renderer(nullptr);
    const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
    for (unsigned __int64 i = 0; i < numviewports; ++i)
    {
        const float nearclip = renderer->GetNearClip(i);
        if (settings.shadow.cascadedistance < nearclip)
            settings.shadow.cascadedistance = nearclip;
    }

    settings.shadow.fadedistance = CMath::Max(settings.shadow.fadedistance, 0.00001f);
    settings.tonemapping.type = CMath::Min(settings.tonemapping.type, 7u);
    settings.fxaa.mode = CMath::Min(settings.fxaa.mode, 6u);
    if (settings.dofquality.bluriterations == 0)
        settings.dofquality.bluriterations = 1;
    settings.bokeh.brightnessthreshold = CMath::Max(settings.bokeh.brightnessthreshold, 0.0f);
    settings.bokeh.blurthreshold = CMath::Max(settings.bokeh.blurthreshold, 0.0f);
    settings.bloom.hiqualityspread = CMath::Max(settings.bloom.hiqualityspread, 0.0f);
    settings.motionblur.amount = CMath::Max(settings.motionblur.amount, 0.0f);
    settings.motionblur.maxvelocity = CMath::Clamp(settings.motionblur.maxvelocity, 0.0f, 32.0f);
    settings.motionblur.geometrystretchamount = CMath::Saturate(settings.motionblur.geometrystretchamount);
    settings.ssao.radius = CMath::Max(settings.ssao.radius, 0.0001f);
    settings.ssao.rejectradius = CMath::Max(settings.ssao.rejectradius, 0.0001f);
    settings.ssao.ambientscale = CMath::Max(settings.ssao.ambientscale, 0.0f);
    settings.ssao.diffusescale = CMath::Max(settings.ssao.diffusescale, 0.0f);
    settings.ssao.fadedistance = CMath::Max(settings.ssao.fadedistance, 0.00001f);
    settings.fog.color = CColor4f(C4Vector::Max(settings.fog.color, C4Vector(0.0f)));
    settings.fog.color.a = CMath::Saturate(settings.fog.color.a);
    settings.fog.density = CMath::Clamp(settings.fog.density, 0.0f, 2.0f);
    settings.fog.enddepth = CMath::Max(settings.fog.enddepth, settings.fog.startdepth);
    settings.fog.endheight = CMath::Max(settings.fog.endheight, settings.fog.startheight);
    settings.fog.startcolor = CColor4f(C4Vector::Max(settings.fog.startcolor, C4Vector(0.0f)));
    settings.fog.startcolor.a = CMath::Saturate(settings.fog.startcolor.a);
    settings.fog.endcolor = CColor4f(C4Vector::Max(settings.fog.endcolor, C4Vector(0.0f)));
    settings.fog.endcolor.a = CMath::Saturate(settings.fog.endcolor.a);
    settings.fog.bluramount = CMath::Max(settings.fog.bluramount, 0.0f);
    settings.exposure.autoexposurekeyvalue = CMath::Max(settings.exposure.autoexposurekeyvalue, 0.0001f);
    settings.exposure.autoexposuremax = CMath::Max(settings.exposure.autoexposuremin, settings.exposure.autoexposuremax);
    settings.exposure.adaptationrate = CMath::Max(settings.exposure.adaptationrate, 0.0f);
    settings.exposure.exposuredelay = CMath::Min(settings.exposure.exposuredelay, 255u);
    settings.screentint.tint = CColor3f(C3Vector::Max(settings.screentint.tint, C3Vector(0.0f)));
    settings.screentint.tintscalar = CMath::Max(settings.screentint.tintscalar, 0.0f);
    settings.screentint.saturation = CMath::Max(settings.screentint.saturation, 0.0f);
    settings.screentint.saturationlevels = CColor3f(C3Vector::Max(settings.screentint.saturationlevels, C3Vector(0.0f)));
    settings.screentint.colorinversion = CMath::Max(settings.screentint.colorinversion, 0.0f);
    settings.screentint.offsetlow = CColor3f(C3Vector::Max(settings.screentint.offsetlow, C3Vector(-1.0f)));
    settings.screentint.offsetlow = CColor3f(C3Vector::Min(settings.screentint.offsetlow, C3Vector(1.0f)));
    settings.screentint.offsetmid = CColor3f(C3Vector::Max(settings.screentint.offsetmid, C3Vector(-1.0f)));
    settings.screentint.offsetmid = CColor3f(C3Vector::Min(settings.screentint.offsetmid, C3Vector(1.0f)));
    settings.screentint.offsethigh = CColor3f(C3Vector::Max(settings.screentint.offsethigh, C3Vector(-1.0f)));
    settings.screentint.offsethigh = CColor3f(C3Vector::Min(settings.screentint.offsethigh, C3Vector(1.0f)));
    settings.outline.intensity = CMath::Max(settings.outline.intensity, 0.0f);
    settings.tonemapping.shoulderstrength = CMath::Max(settings.tonemapping.shoulderstrength, 0.0f);
    settings.tonemapping.linearstrength = CMath::Max(settings.tonemapping.linearstrength, 0.0f);
    settings.tonemapping.linearangle = CMath::Max(settings.tonemapping.linearangle, 0.0f);
    settings.tonemapping.toestrength = CMath::Max(settings.tonemapping.toestrength, 0.0f);
    settings.tonemapping.whitepoint = CMath::Max(settings.tonemapping.whitepoint, 0.0f);
    settings.tesselation.smoothalpha = CMath::Saturate(settings.tesselation.smoothalpha);
    settings.tesselation.displacemaxdistance = CMath::Saturate(settings.tesselation.displacemaxdistance);
    settings.tesselation.pixelspertriangle = CMath::Max(settings.tesselation.pixelspertriangle, 1.0f);
    settings.tesselation.startfadedist = CMath::Max(settings.tesselation.startfadedist, 0.0f);
    settings.tesselation.endfadedist = CMath::Max(settings.tesselation.endfadedist, 0.0f);
    settings.lensflare.threshold = CMath::Max(settings.lensflare.threshold, 0.0f);
    settings.lensflare.magnitude = CMath::Max(settings.lensflare.magnitude, 0.0f);
    settings.lensdirt.magnitude = CMath::Max(settings.lensdirt.magnitude, 0.0f);
    settings.lensdirt.level = CMath::Max(settings.lensdirt.level, 0.0f);
    settings.filmgrain.colormin = CMath::Saturate(settings.filmgrain.colormin);
    settings.filmgrain.alpha = CMath::Saturate(settings.filmgrain.alpha);
    settings.filmgrain.size = CMath::Clamp(settings.filmgrain.size, 0.001f, 110000.0f);
    settings.altdof.bluramount = CMath::Saturate(settings.altdof.bluramount);
    settings.altfog.color = CColor4f(C4Vector::Max(settings.altfog.color, C4Vector(0.0f)));
    settings.altfog.color.a = CMath::Saturate(settings.altfog.color.a);
    settings.altfog.enddepth = CMath::Max(settings.altfog.enddepth, settings.altfog.startdepth);
    settings.altfog.endheight = CMath::Max(settings.altfog.endheight, settings.altfog.startheight);
    settings.altfog.startcolor = CColor4f(C4Vector::Max(settings.altfog.startcolor, C4Vector(0.0f)));
    settings.altfog.startcolor.a = CMath::Saturate(settings.altfog.startcolor.a);
    settings.altfog.endcolor = CColor4f(C4Vector::Max(settings.altfog.endcolor, C4Vector(0.0f)));
    settings.altfog.endcolor.a = CMath::Saturate(settings.altfog.endcolor.a);
    settings.altfog.bluramount = CMath::Max(settings.altfog.bluramount, 0.0f);
    settings.altscreentint.tint = CColor3f(C3Vector::Max(settings.altscreentint.tint, C3Vector(0.0f)));
    settings.altscreentint.saturation = CMath::Max(settings.altscreentint.saturation, 0.0f);
    settings.altscreentint.saturationlevels = CColor3f(C3Vector::Max(settings.altscreentint.saturationlevels, C3Vector(0.0f)));
    settings.altscreentint.colorinversion = CMath::Max(settings.altscreentint.colorinversion, 0.0f);
    settings.altlensflare.threshold = CMath::Max(settings.altlensflare.threshold, 0.0f);
    settings.altlensflare.magnitude = CMath::Max(settings.altlensflare.magnitude, 0.0f);
    settings.altlensdirt.magnitude = CMath::Max(settings.altlensdirt.magnitude, 0.0f);
    settings.altlensdirt.level = CMath::Max(settings.altlensdirt.level, 0.0f);
    settings.altdistortion.amount = CMath::Clamp(settings.altdistortion.amount, -1.0f, 1.0f);
    settings.altfilmgrain.colormin = CMath::Saturate(settings.altfilmgrain.colormin);
    settings.altfilmgrain.alpha = CMath::Saturate(settings.altfilmgrain.alpha);
    settings.altfilmgrain.size = CMath::Clamp(settings.altfilmgrain.size, 0.001f, 110000.0f);
    settings.dof.bluramount = CMath::Saturate(settings.dof.bluramount);
    settings.lensbokeh.type = CMath::Min(settings.lensbokeh.type, 7u);
    settings.lensbokeh.maxsize = CMath::Max(settings.lensbokeh.maxsize, 0.0f);
    settings.lensbokeh.falloff = CMath::Max(settings.lensbokeh.falloff, 0.0f);
    settings.lensbokeh.depthcutoff = CMath::Max(settings.lensbokeh.depthcutoff, 0.0f);
    settings.distortion.amount = CMath::Clamp(settings.distortion.amount, -1.0f, 1.0f);
    settings.vignette.curve = CMath::Max(settings.vignette.curve, 0.001f);
    settings.altvignette.curve = CMath::Max(settings.altvignette.curve, 0.001f);

    perframe.SetFromFSEffectSettings(settings);
}
}

namespace NRadEngine {
CGRenderPool &CGRenderer::RenderPool(CGRenderPool::ERenderPool pool, unsigned __int64 viewportidx) const
{
    const unsigned __int64 idx = pool < CGRenderPool::kNumViewportPools
                                     ? viewportidx * CGRenderPool::kNumViewportPools + pool
                                     : CGRenderConfig::MaxViewports() * CGRenderPool::kNumViewportPools + (pool - CGRenderPool::kNumViewportPools);
    return renderpools[idx];
}
}

namespace NRadEngine {
void CGRenderer::SetupPerFrameConstants(unsigned __int64 displaywidth, unsigned __int64 displayheight)
{
    SGPerFrameUniforms &uniforms = CGlobal<CGEngineUniforms<SGPerFrameUniforms> >::Instance()->Uniforms();

    CGlobal<CClock> clock(nullptr);
    const unsigned __int64 ttime = CGlobal<CClock>::Instance() ? clock->TotalUnpausedTime() : 0;
    const float time = (float)ttime * 0.000001f;
    uniforms.k_prev_time0_x = uniforms.k_time0_X;
    uniforms.k_time0_1 = CMath::Frac(time);
    uniforms.k_time0_X = time;
    uniforms.k_display_size.x = (float)displaywidth;
    uniforms.k_display_size.y = (float)displayheight;
    uniforms.k_enable_vr = CGRenderConfig::VREnabled();

    const unsigned int sdsmenabled = CGShadowMapPool::SDSMEnabled(*CGlobal<CGFullScreenEffectSettings>::Instance());
    uniforms.k_cascade_blend_edges = sdsmenabled ? 0 : CGRenderConfig::BlendCascadeEdges();
    uniforms.k_neo_mode = CGS::NeoMode() ? 1 : 0;

    const CGlobal<CGRenderTargetManager> rtmgr(nullptr);
    const C2Vector vptargetsize = rtmgr->VPTargetSize();
    const C2iVector displaysize = rtmgr->DisplaySize();
    const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
    for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx)
    {
        SViewportData &vp = viewports[vpidx];
        SGPerViewUniforms &vu = vp.viewuniforms.Uniforms();
        vu.k_eye_xaxis = vp.viewinv[0].Row0AsVec3();
        vu.k_eye_yaxis = vp.viewinv[0].Row1AsVec3();
        vu.k_eye_zaxis = vp.viewinv[0].Row2AsVec3();
        vu.k_viewport_idx = (unsigned int)vpidx;
        vu.k_near_clip_plane = vp.nearclip;
        vu.k_far_clip_plane = vp.farclip;
        vu.k_vp_target_size = vptargetsize;
        vu.k_inv_vp_target_size = 1.0f / vptargetsize;
        const C2Vector vpsize = CGRenderConfig::ViewportSize(vpidx, displaysize);
        vu.k_vp_size = vpsize;
        vu.k_inv_vp_size = 1.0f / vpsize;
        vu.k_vp_fraction = vpsize / vptargetsize;
        vu.k_is_vp_fractional = CGRenderConfig::IsFractionalViewport(vpidx, displaysize);

        const unsigned __int64 numeyes = EnableVR() ? 2 : 1;
        for (unsigned __int64 eye = 0; eye < numeyes; ++eye)
        {
            vu.k_eye_position[eye] = C4Vector(vp.viewinv[eye].Row3AsVec3(), 0.0f);
            vu.k_proj[eye] = vp.proj[eye];
            vu.k_proj_inverse[eye] = vp.projinv[eye];
            vu.k_view[eye] = vp.view[eye];
            vu.k_view_inverse[eye] = vp.viewinv[eye];
            vu.k_view_proj[eye] = vp.viewproj[eye];
            vu.k_view_proj_inverse[eye] = vp.viewprojinv[eye];
            vu.k_prev_proj[eye] = vp.projprev[eye];
            vu.k_prev_proj_inverse[eye] = vp.projinvprev[eye];
            vu.k_prev_view_proj[eye] = vp.viewprojprev[eye];
            vu.k_prev_view_proj_inverse[eye] = vp.viewprojinvprev[eye];
            vu.k_prev_view[eye] = vp.viewprev[eye];
            if (CameraCut(vpidx, 0xfffffffd))
            {
                vu.k_prev_proj[eye] = vp.proj[eye];
                vu.k_prev_proj_inverse[eye] = vp.projinv[eye];
                vu.k_prev_view_proj[eye] = vp.viewproj[eye];
                vu.k_prev_view_proj_inverse[eye] = vp.viewprojinv[eye];
                vu.k_prev_view[eye] = vp.view[eye];
            }
            vu.k_eye_position[eye] = C4Vector(vp.viewinv[eye].Row3AsVec3());
        }
        vu.UpdateProjectionConstants();
    }

    CGlobal<CGComputeLighting> computelighting(nullptr);
    uniforms.k_num_x_clusters = computelighting->NumClustersX();
    uniforms.k_num_xy_clusters = computelighting->NumClustersX() * computelighting->NumClustersY();
    uniforms.k_num_area_lights = 0;
    if (CGRenderConfig::EnableAreaLightPreview())
        uniforms.k_num_area_lights = computelighting->AreaLightCounts();
    computelighting->UpdateBuffers();
    CGlobal<CGShadowMapPool> shadowmappool(nullptr);
    shadowmappool->UpdateBuffers();
}
}

namespace NRadEngine {
void CGRenderer::CheckIfSorted(CGRenderPool::ERenderPool poolidx) const
{
    if ((1ull << poolidx) & 0x200e11100ull)
    {
        if (CThreadData<CTaskKernel, 0>::SlotValid())
        {
            CThreadData<CTaskKernel, 0> kernel;
            if (kernel.Instance() != 0)
            {
                kernel->SyncOnGroup(&sorttaskgroup, eTaskGroupSyncGroupOnly, "<sync>");
            }
        }
    }
}
}

namespace NRadEngine {
extern float gAutoResScale;

void CGRenderer::UpdateAutoResolution(float frametime)
{
    float targetframetime = 1.0f / (float)CGRenderConfig::AutoResolutionFrameRate();
#ifdef LEQ_ANDROID
    ::NLeq::WarpGpu(frametime * 1000.0f, CGRenderConfig::EnableAutoResolution() ? gAutoResScale : 1.0f, CGRenderConfig::AutoResolutionMinScale());
#endif
    targetframetime *= 1.0f - CGRenderConfig::AutoResolutionHeadRoom();
#ifdef LEQ_ANDROID
    if (::NLeq::WarpMode() == 1)
        targetframetime = 0.025f;  // of 27.8: measured, up to 25.7 the rate holds; the rest is the compositor
#endif

    float minscale = CGRenderConfig::AutoResolutionMinScale();
    float maxscale = CMath::Max(CGRenderConfig::AutoResolutionMaxScale(), minscale);
#ifdef LEQ_ANDROID
    // A person close to the player took 28 ms: below 36 pictures a second SpaceWarp has nothing to work with. Rather a smaller picture for that time
    if (::NLeq::WarpMode() == 1 && minscale < maxscale)
        minscale = CMath::Min(minscale, 0.6f);
#endif
    float changespeed = CGRenderConfig::AutoResolutionChangeSpeed();
    unsigned int quantization = CGRenderConfig::AutoResolutionQuantization();

    float newscale = gAutoResScale + gAutoResScale * changespeed * (targetframetime - frametime) / targetframetime;
#ifdef LEQ_ANDROID
    // The rounding below throws small steps upwards away: the picture would stay at its smallest for good after one heavy moment
    static float exact = 1.0f;
    if (::NLeq::WarpMode() == 1 && quantization != 0) {
        exact = CMath::Clamp(exact + exact * changespeed * (targetframetime - frametime) / targetframetime, minscale, maxscale);
        const float step = 1.0f / (float)quantization;
        newscale = exact > gAutoResScale + 1.5f * step || exact < gAutoResScale - 0.5f * step ? exact : gAutoResScale + 0.01f * step;
    } else
        exact = gAutoResScale;
#endif
    if (quantization != 0)
    {
        newscale = CMath::Floor(newscale * (float)quantization) / (float)quantization;
    }

    if (CGRenderConfig::EnableAutoResolution())
    {
        gAutoResScale = CMath::Clamp(newscale, minscale, maxscale);
    }
    else
    {
        gAutoResScale = CGRenderConfig::ManualResolutionScale();
    }
#ifdef LEQ_ANDROID
    ::NLeq::gLevelWidth = (float)CGRenderConfig::ViewportSize(0, CGlobal<CGRenderTargetManager>(nullptr)->DisplaySize()).x;
#endif

    lastgpuframetime = frametime;
}
}

namespace NRadEngine {

void CGRenderer::Initialize(unsigned int enablevr)
{
    Shutdown();

    const unsigned __int64 numpools = NumRenderPools();
    renderpools.InitConstruct(numpools, 0, CMemoryContext::CurrentPtr());
    flags.SetTo(1, enablevr);
    for (unsigned __int64 i = 0; i < 2; ++i)
        CGRawInterface::InitTimer(frametimer[i]);
    currtimeridx = 0;
    currgputime = 0.0f;
    cascadeboxes.Reserve(4096);

    const unsigned __int64 numvps = CGRenderConfig::MaxViewports();
    viewports.InitConstruct(numvps, 0, CMemoryContext::CurrentPtr());
    CAllocator &gpuallocator = CMemoryContext::GpuStack();
    for (unsigned __int64 i = 0; i < numvps; ++i)
    {
        SViewportData &viewport = viewports[i];
        viewport.cameracut = 0xffffffff;
        viewport.viewuniforms.Initialize(gpuallocator, ePersistent);
    }
    uirenderer.Initialize();
}
}

namespace NRadEngine {

void CGRenderer::Shutdown()
{
    passes.Reset();
    RemoveAllRenderPoolContexts();
    for (unsigned __int64 i = 0; i < 2; ++i)
        CGRawInterface::ShutdownTimer(frametimer[i]);
    for (unsigned __int64 i = 0; i < asynccomputecontexts.Used(); ++i)
        CGS::ShutdownComputeContext(asynccomputecontexts[i]);
    asynccomputecontexts.RemoveAll();
    uirenderer.Shutdown();
    for (unsigned __int64 i = 0; i < viewports.Used(); ++i)
        viewports[i].viewuniforms.Shutdown();
    viewports.RemoveAll();
    for (unsigned __int64 i = 0; i < renderpools.Used(); ++i)
        CMemory::Destruct(&renderpools[i]);
    renderpools.RemoveAll();
}
}

namespace NRadEngine {
void CGRenderer::Reset()
{
    for (unsigned __int64 i = 0; i < renderpools.Used(); ++i)
        renderpools[i].Reset();
    uirenderer.Reset();
}
}
void NRadEngine::CGRenderer::Finished() {}

namespace NRadEngine {
void CGRenderer::AddRenderUniformsContext(CGRenderUniformsContext *rpcontext) {
    rucontexts.Grow(rpcontext);
}
}

namespace NRadEngine {
void CGRenderer::RemoveAllRenderPoolContexts()
{
    rucontexts.SetUsed(0, 0);
}
}

namespace NRadEngine {
void CGRenderer::Begin(unsigned __int64 displaywidth, unsigned __int64 displayheight)
{
    UpdateAutoResolution(currgputime * 0.001f);

    CGlobal<CGRenderTargetManager> rtmgr(nullptr);
    rtmgr->SwapLowResDepth();
    for (unsigned __int64 i = 0; i < capreqcount; ++i)
        capreqs[i].syssurface = rtmgr->GetCaptureSurface(capreqs[i].surface);

    SetupPerFrameConstants(displaywidth, displayheight);
    ValidateFSEffectSettings();

    CGlobal<CGEngineUniforms<SGPerFrameUniforms> > perframe(nullptr);
    perframe->SetData();
    for (unsigned __int64 i = 0; i < viewports.Used(); ++i)
        viewports[i].viewuniforms.SetData();
}
}

namespace NRadEngine {
static unsigned __int64 sCurrentCollector = 0;

void CGRenderer::End(SGDisplay *display)
{
    SGThreadContext *contexts[1] = {&CGS::MainThreadContextNoLock()};
    {
        const unsigned __int64 timeridx = currtimeridx % 2;
        CGRawInterface::EndTimer(*contexts[0], frametimer[timeridx]);
        ++currtimeridx;
    }
    SGThreadContext &maincontext = CGS::MainThreadContextNoLock();
    maincontext.EndFrame();

    CGSComputeContext **asynccontexts = nullptr;
    CGS::EComputePipe *asyncpipes = nullptr;
    const unsigned __int64 numasync = submitasynccontexts.Used();
    if (numasync > 0)
    {
        asynccontexts = &submitasynccontexts[0];
        asyncpipes = &asynccomputepipes[0];
    }
    CGS::EndFrame(contexts, 1, asynccontexts, asyncpipes, numasync, display);

    if (currtimeridx >= 2)
    {
        const unsigned __int64 timeridx = currtimeridx % 2;
        SGThreadContext &timercontext = CGS::MainThreadContextNoLock();
        currgputime = CGRawInterface::GetElapsedTime(timercontext, frametimer[timeridx]);
#ifdef LEQ_ANDROID
        if (::NLeq::Prof())
            ::NLeq::ProfCount(::NLeq::ProfName("GPU timer of the engine"), currgputime);
#endif
    }

    const CGlobal<CGRenderTargetManager> rtmgr(nullptr);
    for (unsigned __int64 i = 0; i < capreqcount; ++i)
    {
        if (!capreqs[i].captured)
            continue;
        CGS::UnlockMainThreadContext();
        rtmgr->FinishCapture(*capreqs[i].stream, capreqs[i].syssurface, capreqs[i].filetype);
        CGS::LockMainThreadContext();
        capreqs[i].captured = 0;
    }
    capreqcount = 0;
    cascadeboxes.RemoveAll();

    for (unsigned __int64 i = 0; i < viewports.Used(); ++i)
    {
        SViewportData &vp = viewports[i];
        vp.cameracut = 0;
        for (unsigned __int64 j = 0; j < 3; ++j)
        {
            vp.viewprev[j] = vp.view[j];
            vp.viewinvprev[j] = vp.viewinv[j];
            vp.projprev[j] = vp.proj[j];
            vp.projinvprev[j] = vp.projinv[j];
            vp.viewprojprev[j] = vp.viewproj[j];
            vp.viewprojinvprev[j] = vp.viewprojinv[j];
        }
    }
    for (unsigned __int64 i = 0; i < rendercollectors.Used(); ++i)
        rendercollectors[i]->Reset();
    sCurrentCollector = 0;
}
}

namespace NRadEngine {
static const CGRenderPool::ERenderPool kSortPools[] = {
    CGRenderPool::eTransparents, CGRenderPool::eLowResTransparents, CGRenderPool::eSkirts, CGRenderPool::eDynamicTransparents,
    CGRenderPool::eParticles, CGRenderPool::eLowResParticles, CGRenderPool::eTransparentsPostAA};

void CGRenderer::Render(const SGDisplay *display)
{
    const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
    RAD_ASSERT(numviewports <= 16);
    for (unsigned __int64 c = 0; c < sCurrentCollector; ++c)
    {
        const CGRenderCollector &rendercollector = *rendercollectors[c];
        const unsigned __int64 totaldrawcount = rendercollector.DrawCount();
        const CTable<SGRenderQueueEntry> &draws = rendercollector.Draws();
        const CTable<C4Vector> &sortpositions = rendercollector.SortPositions();
        for (unsigned __int64 d = 0; d < totaldrawcount; ++d)
        {
            const SGRenderQueueEntry &draw = draws[d];
            const CGRenderPool::ERenderPool renderpool = (CGRenderPool::ERenderPool)draw.renderpool;
            if (draw.renderpool < CGRenderPool::kNumViewportPools)
            {
                for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx)
                {
                    if (!(draw.viewportmask & (unsigned short)(1 << vpidx)))
                        continue;
                    CGRenderPool &pool = RenderPool(renderpool, vpidx);
                    realuint32 sortkey;
                    if ((1ull << (unsigned __int64)renderpool) & 0x200e11100ull)
                    {
                        sortkey.u = 0xffffffff;
                        if (draw.payload != -1)
                        {
                            const C4Vector sortpos = sortpositions[draw.payload];
                            const C3Vector &camerapos = GetViewInv(vpidx, eRenderViewMono).Row3AsVec3();
                            const C3Vector &cameradir = GetViewInv(vpidx, eRenderViewMono).Row2AsVec3();
                            float f = (sortpos.To3D() - camerapos).Dot(cameradir) + sortpos.w;
                            float n = 2.0f * viewports[vpidx].farclip;
                            f = CMath::Saturate(f / n + 0.5f);
                            sortkey.u = (unsigned int)(f * 16777215.0f);
                            sortkey.u |= CMath::Clamp<int>(draw.sortpriority + 0x80, 0, 0xff) << 24;
                        }
                    }
                    else
                    {
                        sortkey.u = draw.payload;
                    }
                    pool.AddRenderData(draw.draw, sortkey);
                }
            }
            else
            {
                CGRenderPool &pool = RenderPool(renderpool, 0);
                realuint32 sortkey;
                sortkey.u = draw.payload;
                pool.AddRenderData(draw.draw, sortkey);
            }
        }
    }

#ifdef LEQ_ANDROID
    if (::NLeq::gStateSort) {
        LEQ_ZONE("sort by state");
        for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx) {
            if (::NLeq::gStateSort & 1) {
                RenderPool(CGRenderPool::eForwardOpaques, vpidx).SortByState();
                RenderPool(CGRenderPool::eOpaqueAlphaTested, vpidx).SortByState();
            }
            if (::NLeq::gStateSort & 2) {
                RenderPool(CGRenderPool::ePrepass, vpidx).SortByState();
                RenderPool(CGRenderPool::eAlphaTestPrepass, vpidx).SortByState();
            }
        }
    }
#endif
    CGlobal<CTaskScheduler> scheduler(nullptr);
    for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx)
    {
        if (CGlobal<CTaskScheduler>::Instance())
        {
            for (unsigned __int64 i = 0; i < 7; ++i)
            {
                const CGRenderPool::ERenderPool poolidx = kSortPools[i];
                CGRenderPool *pool = &RenderPool(poolidx, vpidx);
                scheduler->AddTask(SortRenderPoolTask, pool, sizeof(CGRenderPool), &sorttaskgroup, nullptr, 0xffffffff, 0xffffffff, eTaskPriorityNormal,
                                   CGRenderPool::RenderPoolName(poolidx), 0x800000ff);
            }
        }
        else
        {
            for (unsigned __int64 i = 0; i < 7; ++i)
            {
                const CGRenderPool::ERenderPool poolidx = kSortPools[i];
                CGRenderPool *pool = &RenderPool(poolidx, vpidx);
                pool->SortDescendingUint32();
            }
        }
    }

    CGlobal<CGEngineUniforms<SGPerFrameUniforms> > frameuniforms(nullptr);
    frameuniforms->Uniforms().k_enable_alt_fx = CountDrawData(CGRenderPool::eAlternateFXGeo) > 0;

#ifdef LEQ_ANDROID
    {
        SGMarker marker_(CGS::MainThreadContextNoLock(), "Uploads");
#endif
    for (unsigned __int64 ruciter = 0; ruciter < rucontexts.Used(); ++ruciter)
        rucontexts[ruciter]->UploadDataToGPU();
#ifdef LEQ_ANDROID
    }
#endif

    {
        SGThreadContext &mainctxt = CGS::MainThreadContextNoLock();
        mainctxt.PrepareForRendering(display, 1, 0);
        CGlobal<CGEngineUniforms<SGPerFrameUniforms> > uniforms(nullptr);
        uniforms->Bind(mainctxt, 0x3f);
        const unsigned __int64 timeridx = currtimeridx % 2;
        CGRawInterface::BeginTimer(mainctxt, frametimer[timeridx]);

        unsigned __int64 nummttasks = 0;
        auto domainctxtpasses = [&](CGRenderPass::EPriority priority, unsigned __int64 viewportidx)
        {
            for (unsigned __int64 i = nummttasks; i < passes.Used(); ++i)
            {
                CGRenderPass *pass = passes[i];
                if (pass->RenderPriority() != priority)
                    continue;
                CGSComputeContext *asyncctxt = nullptr;
                if (pass->AsyncComputeEnabled())
                    asyncctxt = mainthreadasyncctxt;
                pass->Begin(*this, mainctxt, viewportidx);
                pass->Render(*this, mainctxt, asyncctxt, viewportidx);
                pass->End(*this, mainctxt, viewportidx);
                for (unsigned __int64 j = 0; j < capreqcount; ++j)
                {
                    if (capreqs[j].passname == pass->Identity() && capreqs[j].viewport == viewportidx)
                    {
                        const CGlobal<CGRenderTargetManager> mgr(nullptr);
                        mgr->BeginCapture(mainctxt, capreqs[j].surface, capreqs[j].syssurface);
                        capreqs[j].captured = 1;
                    }
                }
            }
        };
        domainctxtpasses(CGRenderPass::ePreViewport, 0);
        for (unsigned __int64 vp = 0; vp < numviewports; ++vp)
        {
            GetViewUniforms(vp).Bind(mainctxt, 0x3f);
            domainctxtpasses(CGRenderPass::eViewport, vp);
        }
        domainctxtpasses(CGRenderPass::ePostViewport, 0);
    }
}
}

namespace NRadEngine {
int CGRenderer::Capture(CStream &stream, CSymbol64 passname, CSymbol64 surface, unsigned __int64 viewport, ECaptureFormat filetype)
{
    if (capreqcount == 16)
        return AddErrorImpl(CBasicErr(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgrenderer.cpp", 1069, RAD_SYM("Too many capture requests")));

    capreqs[capreqcount].stream = &stream;
    capreqs[capreqcount].passname = passname;
    capreqs[capreqcount].surface = surface;
    capreqs[capreqcount].viewport = viewport;
    capreqs[capreqcount].filetype = filetype;
    capreqs[capreqcount].captured = 0;
    ++capreqcount;
    return 0;
}
}
namespace NRadEngine {
CGRenderPass *CGRenderer::FindFirstRenderPass(CSymbol64 type)
{
    for (unsigned __int64 i = 0; i < passes.Used(); ++i) {
        CGRenderPass *pass = passes[i];
        if (pass->Identity() == type)
            return pass;
    }
    return 0;
}
}

namespace NRadEngine {
void CGRenderer::AddRenderPass(CGRenderPass *pass, CSymbol64 insertafter)
{
    if (!pass)
        return;
    if (insertafter == RAD_SYM("RP_Begin"))
    {
        passes.Insert(0, &pass, 1);
        return;
    }
    if (insertafter != kEmptySymbol)
    {
        for (unsigned __int64 i = 0; i < passes.Used(); ++i)
        {
            if (passes[i]->Identity() == insertafter)
            {
                passes.Insert(i + 1, &pass, 1);
                return;
            }
        }
    }
    passes.Grow(pass);
}
}

namespace NRadEngine {
int CGRenderer::InitializeRenderPasses()
{
    CGRenderConfig::MaxViewports();

    CSimpleTable<CGRenderPass *> temppasses;
    temppasses.AllocTemp(CThreadData<CStackAllocator, 0>::Instance_(), passes.Used());
    temppasses.SetUsed(passes.Used());
    StableSort(passes, temppasses, 0, passes.Used(), [](const CGRenderPass *a, const CGRenderPass *b) -> __int64 {
        return CompareSimpleTypes<unsigned int, unsigned int>::Compare(a->RenderPriority(), b->RenderPriority());
    });
    temppasses.FreeTemp();

    unsigned int enablemainthreadasync = 0;
    for (CGRenderPass *pass : passes)
    {
        RAD_RETURN_ON_ERROR(pass->Initialize());
        if (pass->options.True(4))
            enablemainthreadasync = 1;
    }
    if (enablemainthreadasync)
    {
        asynccomputecontexts.GrowByCount(1);
        mainthreadasyncctxt = &asynccomputecontexts[0];
        CGS::InitializeComputeContext(*mainthreadasyncctxt, 0x100000, "Gfx async context", &CGS::MainThreadContextNoLock(), 0);
    }

    CGRenderCollector *nullcollector = nullptr;
    rendercollectors.Grow(&nullcollector, 20);
    for (unsigned __int64 i = 0; i < 20; ++i)
        rendercollectors[i] = RAD_NEW(CGRenderCollector)();
    RAD_RETURN_ON_ERROR(uirenderer.LoadShaders());
    return 0;
}
}

namespace NRadEngine {
int CGRenderer::ShutdownRenderPasses()
{
    for (unsigned __int64 i = 0; i < passes.Used(); ++i)
    {
        CGRenderPass *pass = passes[i];
        RAD_RETURN_ON_ERROR(pass->Shutdown());
    }
    for (unsigned __int64 i = 0; i < rendercollectors.Used(); ++i)
        RAD_DELETE(rendercollectors[i]);
    rendercollectors.RemoveAll();
    return 0;
}
}

namespace NRadEngine {
void CGRenderer::SetViewProj(unsigned __int64 viewportidx, const C44Matrix &view, const C44Matrix &proj, float nearclip, float farclip)
{
    SViewportData &vp = viewports[viewportidx];
    vp.view[0] = vp.view[1] = vp.view[2] = view;
    vp.viewinv[0] = vp.viewinv[1] = vp.viewinv[2] = view.Inverse();
    vp.proj[0] = vp.proj[1] = vp.proj[2] = proj;
    vp.projinv[0] = vp.projinv[1] = vp.projinv[2] = proj.Inverse();
    vp.viewproj[0] = vp.viewproj[1] = vp.viewproj[2] = view * proj;
    vp.viewprojinv[0] = vp.viewprojinv[1] = vp.viewprojinv[2] = vp.viewproj[0].Inverse();
    vp.unscaledviewproj[0] = vp.viewproj[0];
    vp.unscaledviewproj[1] = vp.viewproj[0];
    vp.unscaledviewproj[2] = vp.viewproj[0];
    vp.nearclip = nearclip;
    vp.farclip = farclip;
}
}

namespace NRadEngine {
void CGRenderer::SetViewProj(unsigned __int64 viewportidx, const C44Matrix &lview_, const C44Matrix &lproj_, const C44Matrix &rview_, const C44Matrix &rproj_, const C44Matrix &mview_,
                             const C44Matrix &mproj_, float nearclip, float farclip)
{
    SViewportData &vp = viewports[viewportidx];

    C44Matrix scalebias;
    scalebias.Scale(0.5f, 1.0f, 1.0f);
    scalebias.Row3AsVec3() = C3Vector(-0.5f, 0.0f, 0.0f);
    const C44Matrix lproj = lproj_ * scalebias;
    scalebias.Row3AsVec3() = C3Vector(0.5f, 0.0f, 0.0f);
    const C44Matrix rproj = rproj_ * scalebias;

    vp.view[0] = lview_;
    vp.viewinv[0] = lview_.Inverse();
    vp.proj[0] = lproj;
    vp.projinv[0] = lproj.Inverse();
    vp.viewproj[0] = lview_ * lproj;
    vp.viewprojinv[0] = vp.viewproj[0].Inverse();

    vp.view[1] = rview_;
    vp.viewinv[1] = rview_.Inverse();
    vp.proj[1] = rproj;
    vp.projinv[1] = rproj.Inverse();
    vp.viewproj[1] = rview_ * rproj;
    vp.viewprojinv[1] = vp.viewproj[1].Inverse();

    vp.view[2] = mview_;
    vp.viewinv[2] = mview_.Inverse();
    vp.proj[2] = mproj_;
    vp.projinv[2] = mproj_.Inverse();
    vp.viewproj[2] = mview_ * mproj_;
    vp.viewprojinv[2] = vp.viewproj[2].Inverse();

    vp.unscaledviewproj[0] = lview_ * lproj_;
    vp.unscaledviewproj[1] = rview_ * rproj_;
    vp.unscaledviewproj[2] = vp.viewproj[2];
    vp.nearclip = nearclip;
    vp.farclip = farclip;
}
}

namespace NRadEngine {
const C44Matrix &CGRenderer::GetView(unsigned __int64 viewport, ERenderView renderview) const
{
    return viewports[viewport].view[renderview];
}
}

namespace NRadEngine {
const C44Matrix &CGRenderer::GetViewInv(unsigned __int64 viewportidx, ERenderView view) const { return viewports[viewportidx].viewinv[view]; }
}

namespace NRadEngine {
const C44Matrix &CGRenderer::GetProj(unsigned __int64 viewport, ERenderView renderview) const
{
    return viewports[viewport].proj[renderview];
}
}

namespace NRadEngine {
const C44Matrix &CGRenderer::GetProjInv(unsigned __int64 viewport, ERenderView renderview) const
{
    return viewports[viewport].projinv[renderview];
}
}

namespace NRadEngine {
const C44Matrix &CGRenderer::GetViewProj(unsigned __int64 viewport, ERenderView renderview) const
{
    return viewports[viewport].viewproj[renderview];
}
}

namespace NRadEngine {
float CGRenderer::GetNearClip(unsigned __int64 viewportidx) const { return viewports[viewportidx].nearclip; }
}

namespace NRadEngine {
float CGRenderer::GetFarClip(unsigned __int64 viewport) const
{
    return viewports[viewport].farclip;
}
}

namespace NRadEngine {
const CGEngineUniforms<SGPerViewUniforms> &CGRenderer::GetViewUniforms(unsigned __int64 viewportidx) const { return viewports[viewportidx].viewuniforms; }
}

namespace NRadEngine {
int CGRenderer::OnResize()
{
    for (unsigned __int64 i = 0; i < passes.Used(); ++i)
        RAD_RETURN_ON_ERROR(passes[i]->OnResize());
    return 0;
}
}

namespace NRadEngine {
unsigned int CGRenderer::AddCascadeBox(const CBox &box)
{
    const unsigned int idx = (unsigned int)cascadeboxes.Used();
    cascadeboxes.Grow(box);
    return idx;
}
}

namespace NRadEngine {

void CGRenderer::CullCascadeBoxes(unsigned __int64 viewportidx, unsigned __int64 smidx, unsigned __int64 cascadeidx, CTable<CFlagsT<unsigned __int64, 1> > &cullingstring,
                                  CGRenderPool::ERenderPool bucketidx) const
{
    const CGRenderPool &rpool = RenderPool(bucketidx, viewportidx);
    const unsigned __int64 count = rpool.RenderCount();
    if (count == 0)
        return;

    const CTable<realuint32> &keys = rpool.RenderSortKeys();
    CGlobal<CGShadowMapPool> shadowpool(nullptr);
    CFrustumCuller culler;
    culler.Prepare(shadowpool->CascadeViewProj(viewportidx, smidx, cascadeidx), 0);
    for (unsigned __int64 i = 0; i < count; ++i)
    {
        const unsigned int boxidx = keys[i].u;
        if (boxidx == 0xffffffff)
            continue;
        const CBox &box = cascadeboxes[boxidx];
        const unsigned int visible = culler.AABBVisibleIgnoreNearZ(box);
        cullingstring[boxidx / 64].SetTo_(boxidx % 64, visible);
    }
}
}
namespace NRadEngine {
unsigned __int64 CGRenderer::CountDrawData(CGRenderPool::ERenderPool pool) const
{
    unsigned __int64 count = 0;
    if (pool < CGRenderPool::kNumViewportPools)
    {
        for (unsigned __int64 i = 0; i < CGRenderConfig::NumActiveViewports(); ++i)
            count += CountDrawData(pool, i);
    }
    else
    {
        count = CountDrawData(pool, 0);
    }
    return count;
}
}
namespace NRadEngine {
unsigned __int64 CGRenderer::CountDrawData(CGRenderPool::ERenderPool pool, unsigned __int64 viewportidx) const { return RenderPool(pool, viewportidx).RenderCount(); }
}

namespace NRadEngine {
void CGRenderer::SetCameraCut(unsigned __int64 viewport, unsigned int cut)
{
    viewports[viewport].cameracut |= cut;
}
}

namespace NRadEngine {
CGRenderCollector *CGRenderer::GetRenderCollector()
{
    return rendercollectors[sCurrentCollector++];
}
}
namespace NRadEngine {
static const CGRenderPool::ERenderPool kMainPassPools[17] = { (CGRenderPool::ERenderPool)10, (CGRenderPool::ERenderPool)10, (CGRenderPool::ERenderPool)12, (CGRenderPool::ERenderPool)16, (CGRenderPool::ERenderPool)12, (CGRenderPool::ERenderPool)53, (CGRenderPool::ERenderPool)22, (CGRenderPool::ERenderPool)53, (CGRenderPool::ERenderPool)53, (CGRenderPool::ERenderPool)11, (CGRenderPool::ERenderPool)8, (CGRenderPool::ERenderPool)18, (CGRenderPool::ERenderPool)11, (CGRenderPool::ERenderPool)19, (CGRenderPool::ERenderPool)44, (CGRenderPool::ERenderPool)44, (CGRenderPool::ERenderPool)21 };
}
namespace NRadEngine {
CGRenderPool::ERenderPool CGRenderer::MainPassRenderPool(CGMaterial::EMaterialType type)
{
    return kMainPassPools[type];
}
}
namespace NRadEngine {
static const CGRenderPool::ERenderPool kPrepassPools[17] = {
    CGRenderPool::kViewportPoolsStart, CGRenderPool::kViewportPoolsStart, CGRenderPool::kNumRenderPools, CGRenderPool::kNumRenderPools,
    CGRenderPool::kNumTimedPools, CGRenderPool::kNumRenderPools, CGRenderPool::kNumRenderPools, CGRenderPool::kNumRenderPools,
    CGRenderPool::kNumRenderPools, CGRenderPool::eAlphaTestPrepass, CGRenderPool::kNumRenderPools, CGRenderPool::kNumRenderPools,
    CGRenderPool::eAlphaTestPrepass, CGRenderPool::eSkydomePrepass, CGRenderPool::kNumRenderPools, CGRenderPool::kNumRenderPools,
    CGRenderPool::kNumRenderPools,
};
}
namespace NRadEngine {
static const CGRenderPool::ERenderPool kPrepassOutlinePools[4] = {
    CGRenderPool::eOutlinesDepthFailPrepass0, CGRenderPool::eOutlinesDepthFailPrepass1, CGRenderPool::eOutlinesDepthFailPrepass2, CGRenderPool::eOutlinesDepthFailPrepass3,
};
}
namespace NRadEngine {
CGRenderPool::ERenderPool CGRenderer::PrepassRenderPool(CGMaterial::EMaterialType mattype, EMeshOutlineMode outlinemode, unsigned int ditherfade)
{
    if ((unsigned int)outlinemode >= 5 && mattype == CGMaterial::eMTForwardOpaque && CGRenderConfig::EnableOutlineRendering())
        return kPrepassOutlinePools[(unsigned int)outlinemode - 5];
    if (ditherfade)
        return (CGRenderPool::ERenderPool)1;
    return kPrepassPools[mattype];
}
}

namespace NRadEngine {
CGRenderPool::ERenderPool CGRenderer::ShadowRenderPool(unsigned int a1, unsigned int a2)
{
    if (a1) return (CGRenderPool::ERenderPool)0x2f;
    return (CGRenderPool::ERenderPool)(a2 ? 0x2e : 0x2d);
}
}

namespace NRadEngine {
CGRenderPool::ERenderPool CGRenderer::CascadeRenderPool(unsigned int a1, unsigned int a2)
{
    if (a1) return (CGRenderPool::ERenderPool)0x24;
    return (CGRenderPool::ERenderPool)(a2 ? 0x23 : 0x22);
}
}
namespace NRadEngine {
static const CGRenderPool::ERenderPool kOutlinePools[kNumOutlineModes] = { (CGRenderPool::ERenderPool)53, (CGRenderPool::ERenderPool)39, (CGRenderPool::ERenderPool)39, (CGRenderPool::ERenderPool)39, (CGRenderPool::ERenderPool)39, (CGRenderPool::ERenderPool)40, (CGRenderPool::ERenderPool)41, (CGRenderPool::ERenderPool)42, (CGRenderPool::ERenderPool)43 };
}
namespace NRadEngine {
CGRenderPool::ERenderPool CGRenderer::OutlineRenderPool(EMeshOutlineMode mode)
{
    return kOutlinePools[mode];
}
}

namespace NRadEngine {
void CGRenderer::SetRenderPoolState(CGRenderPool::ERenderPool pool, const SGRenderStateDesc &desc)
{
    poolrenderstates[pool] = desc;
}
}

namespace NRadEngine {
const SGRenderStateDesc &CGRenderer::RenderPoolState(CGRenderPool::ERenderPool pool)
{
    return poolrenderstates[pool];
}
}
