#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/gs/data/sgirradiancevolumedata.h"
#include "gs/cgrenderconfig.h"
#include "numerics/c2vector.h"
#include "numerics/c2ivector.h"
#include "numerics/cmath.h"
#include "essentials/utils.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"

#include "numerics/c4ivector.h"
#include "numerics/c4vector.h"
#include "engine/libs/gs/gstypes.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/vr/cvr.h"
#ifdef LEQ_ANDROID
#include "leq_test.h"
#endif
#include "engine/libs/gs/cgs.h"

namespace NRadEngine {
static const unsigned __int64 kMaxViewports = 4;
static const unsigned int kSplitScreenViewports[kNumSplitScreenModes] = {1, 2, 1, 1, 1, 2, 2, 2, 3, 4};
static SGInitialRenderConfig initialconfig;
static unsigned int syncinterval = 1;
static unsigned int enablecustomresolve = 1;
static unsigned int enabletemporalaa = 1;
static unsigned int enablefxaa = 1;
static float temporalblendweight = 0.85f;
static float lowrestemporalblendweight = 0.98f;
static unsigned int enablebackgroundtaa = 1;
static unsigned int enablesdsm = 1;
static unsigned int sdsmreadbacklatency = 2;
static unsigned int scalecascadefiltering = 1;
static unsigned int stabilizecascades = 1;
static float shadowfilterscale = 1.0f;
static float pssmlambda = 0.5f;
static unsigned int blendcascadeedges = 1;
static unsigned int shadowmapsize = 512;
static unsigned int shadowcascademapsize = 1024;
static float shadowcascadedistscale = 1.0f;
static unsigned int staggercascadeupdates = 1;
static unsigned int enablesplitscreenshadows = 1;
static unsigned int minshadowmapsize = 256;
static unsigned int mincascademapsize = 256;
static EMSAAMode shadowmsaamode = (EMSAAMode)2;
static float manualresscale = 1.0f;
static C4Vector vpcustomoffsetscale[kMaxViewports] = {C4Vector(0.0f, 0.0f, 1.0f, 1.0f), C4Vector(0.0f, 0.0f, 1.0f, 1.0f), C4Vector(0.0f, 0.0f, 1.0f, 1.0f), C4Vector(0.0f, 0.0f, 1.0f, 1.0f)};
static float vpcustomscale[kMaxViewports] = {1.0f, 1.0f, 1.0f, 1.0f};
static float viewportfade[kMaxViewports] = {1.0f, 1.0f, 1.0f, 1.0f};
static float autoresminscale = 0.5f;
static float autoresmaxscale = 1.0f;
static unsigned int autoresframerate = 60;
static float autoresheadroom = 0.05f;
static float autoreschangespeed = 0.2f;
static unsigned int autoresquantization = 40;
static unsigned int enabledof = 1;
static unsigned int enabledofnearfield = 1;
static float dofmaxblur = 1.0f;
static unsigned int enablemotionblur = 1;
static unsigned int enableautoexposure = 1;
static unsigned int enablevolumetrics = 1;
static unsigned int enablelensflares = 1;
static unsigned int enablehiqualityscaling = 1;
static unsigned int enableaovolumes = 1;
static unsigned int enablebloom = 1;
static ELightQualityLevel lightqualitylevel = (ELightQualityLevel)7;
static EParticleQualityLevel particlequalitylevel = (EParticleQualityLevel)7;
static unsigned int enablemultiresvr = 1;
static float hirescutoff = 0.5f;
static float medrescutoff = 0.85f;
static unsigned int enablebackgroundmultires = 1;
static float vrdisplayscale = 1.0f;
static unsigned int maxstreamedtexmips = 16;
static unsigned int maxhiprioritymips = 16;
static float globalloddistscale = 1.0f;
static SGDisplayMode fsdisplaymode = SGDisplayMode();
static C2iVector forceduires;
static float displaygamma;
static EMSAAMode msaamode;
static float sharpeningamt;
static unsigned int disableshadowthrottling;
static unsigned int shadowcascadecountoverride[kMaxViewports];
static ESplitScreenMode splitscreenmode;
static unsigned int enableautores;
static float vrdisplaywarp;
static unsigned int enablevrvsync;
static unsigned int forcemonovr;
static float globalmodeldistancethreshold;
static unsigned __int64 textureheapsize;
static unsigned int enablenvapi;
static unsigned int enableags;
static unsigned int displayidx;
}

namespace NRadEngine {
static C4iVector ViewportFromAspectRatio(float aspect, C2iVector displaysize)
{
    int vpwidth = 0;
    int vpheight = 0;
    const float currentaspect = (float)displaysize.x / (float)displaysize.y;
    if (currentaspect > aspect) {
        vpwidth = (int)CMath::Round(aspect * (float)displaysize.y);
        vpheight = displaysize.y;
    } else {
        vpwidth = displaysize.x;
        vpheight = (int)CMath::Round((float)displaysize.x / aspect);
    }
    vpwidth = CMath::Max<int>(vpwidth, 1);
    vpheight = CMath::Max<int>(vpheight, 1);
    RAD_ASSERT(displaysize.x >= vpwidth);
    RAD_ASSERT(displaysize.y >= vpheight);
    return C4iVector((displaysize.x - vpwidth) / 2, (displaysize.y - vpheight) / 2, vpwidth, vpheight);
}
}

namespace NRadEngine {
C2iVector CGRenderConfig::BaseViewportSizeFor(unsigned __int64 vpidx, C2iVector displaysize, ESplitScreenMode mode)
{
    if (initialconfig.enablevr && vpidx == 0) {
        return CVR::RTSize();
    } else if (mode == eSplitScreenModeFullScreen) {
        return displaysize;
    } else if (mode == eSplitScreenMode2FullScreen) {
        return displaysize;
    } else if (mode == eSplitScreenMode16_9) {
        C4iVector vpt = ViewportFromAspectRatio(16.0f / 9.0f, displaysize);
        return C2iVector(vpt.z, vpt.w);
    } else if (mode == eSplitScreenMode4_3) {
        C4iVector vpt = ViewportFromAspectRatio(4.0f / 3.0f, displaysize);
        return C2iVector(vpt.z, vpt.w);
    } else if (mode == eSplitScreenMode2point4) {
        C4iVector vpt = ViewportFromAspectRatio(2.4f, displaysize);
        return C2iVector(vpt.z, vpt.w);
    } else if (mode == eSplitScreenModeHorizontal) {
        const int vpwidth = CMath::Max(displaysize.x / 2, 1);
        return C2iVector(vpwidth, displaysize.y);
    } else if (mode == eSplitScreenModeVertical) {
        const int vpheight = CMath::Max(displaysize.y / 2, 1);
        return C2iVector(displaysize.x, vpheight);
    } else if (mode == eSplitScreenModeVerticalStaggered) {
        const int vpwidth = CMath::Max((int)((float)displaysize.x / 1.6f), 1);
        const int vpheight = CMath::Max(displaysize.y / 2, 1);
        return C2iVector(vpwidth, vpheight);
    } else if (mode == eSplitScreenModeGrid) {
        const int vpwidth = CMath::Max(displaysize.x / 2, 1);
        const int vpheight = CMath::Max(displaysize.y / 2, 1);
        return C2iVector(vpwidth, vpheight);
    } else if (mode == eSplitScreenModeInvPyramid) {
        const int vpwidth = CMath::Max(displaysize.x / 2, 1);
        const int vpheight = CMath::Max(displaysize.y / 2, 1);
        return C2iVector(vpwidth, vpheight);
    } else {
        RAD_ASSERT(false);
    }
    return C2iVector(0);
}
}

namespace NRadEngine {
float gAutoResScale = 1.0f;
extern const unsigned __int64 kEnableVRMultiRes;
extern const float kDefaultVRHiResCutoff;
extern const float kDefaultVRMedResCutoff;
extern const float kDefaultVRDisplayGamma;
extern const float kDefaultVRDisplayScale;
extern const float kDefaultVRDisplayWarp;
C2iVector CGRenderConfig::BaseViewportSize(unsigned __int64 vpidx, C2iVector displaysize) { return BaseViewportSizeFor(vpidx, displaysize, splitscreenmode); }
void CGRenderConfig::SetCustomViewportDisplayOffsetScale(unsigned __int64 vp, const C4Vector &offscl)
{
    RAD_ASSERT(vp < kMaxViewports);
    vpcustomoffsetscale[vp] = offscl;
}
void CGRenderConfig::SetManualResolutionScale(float scale) { manualresscale = CMath::Clamp(scale, 0.01f, 1.0f); }
}

namespace NRadEngine {
static C2iVector ViewportSize_(unsigned __int64 vpidx, C2iVector displaysize)
{
    C2iVector size = CGRenderConfig::BaseViewportSize(vpidx, displaysize);
    float scale = (initialconfig.enablevr && vpidx == 0) ? 1.0f : vpcustomscale[vpidx];
    return C2iVector(C2Vector(size) * scale);
}
}

namespace NRadEngine {
C2iVector CGRenderConfig::BaseViewportDisplayOffsetFor(unsigned __int64 vpidx, C2iVector displaysize, ESplitScreenMode mode)
{
    if (initialconfig.enablevr && vpidx == 0) {
        return C2iVector(0);
    } else if (mode == eSplitScreenModeFullScreen) {
        return C2iVector(0);
    } else if (mode == eSplitScreenMode2FullScreen) {
        return C2iVector(0);
    } else if (mode == eSplitScreenMode16_9) {
        C4iVector vpt = ViewportFromAspectRatio(16.0f / 9.0f, displaysize);
        return C2iVector(vpt.x, vpt.y);
    } else if (mode == eSplitScreenMode4_3) {
        C4iVector vpt = ViewportFromAspectRatio(4.0f / 3.0f, displaysize);
        return C2iVector(vpt.x, vpt.y);
    } else if (mode == eSplitScreenMode2point4) {
        C4iVector vpt = ViewportFromAspectRatio(2.4f, displaysize);
        return C2iVector(vpt.x, vpt.y);
    } else if (mode == eSplitScreenModeHorizontal) {
        const int halfwidth = CMath::Max(displaysize.x / 2, 1);
        const int offsetx = vpidx == 0 ? 0 : halfwidth;
        return C2iVector(offsetx, 0);
    } else if (mode == eSplitScreenModeVertical) {
        const int halfheight = CMath::Max(displaysize.y / 2, 1);
        const int offsety = vpidx == 0 ? halfheight : 0;
        return C2iVector(0, offsety);
    } else if (mode == eSplitScreenModeVerticalStaggered) {
        const int halfheight = CMath::Max(displaysize.y / 2, 1);
        const int offsetx = CMath::Max(displaysize.x * (vpidx == 0 ? 0 : 3) / 8, 0);
        const int offsety = vpidx == 0 ? halfheight : 0;
        return C2iVector(offsetx, offsety);
    } else if (mode == eSplitScreenModeGrid) {
        const int halfwidth = CMath::Max(displaysize.x / 2, 1);
        const int offsetx = vpidx % 2 == 0 ? 0 : halfwidth;
        const int halfheight = CMath::Max(displaysize.y / 2, 1);
        const int offsety = vpidx < 2 ? halfheight : 0;
        return C2iVector(offsetx, offsety);
    } else if (mode == eSplitScreenModeInvPyramid) {
        const int halfwidth = CMath::Max(displaysize.x / 2, 1);
        const int halfheight = CMath::Max(displaysize.y / 2, 1);
        int offsetx;
        int offsety;
        if (vpidx < 2) {
            offsetx = vpidx % 2 == 0 ? 0 : halfwidth;
            offsety = halfheight;
        } else {
            offsetx = halfwidth / 2;
            offsety = 0;
        }
        return C2iVector(offsetx, offsety);
    } else {
        RAD_ASSERT(false);
    }
    return C2iVector(0);
}
}

namespace NRadEngine {
C2iVector CGRenderConfig::BaseViewportDisplayOffset(unsigned __int64 vpidx, C2iVector displaysize) { return BaseViewportDisplayOffsetFor(vpidx, displaysize, splitscreenmode); }
}

namespace NRadEngine {
static void ValidateParticleConfig(SGParticleConfig &config)
{
    config.maxpointspriteparticles = CMath::Clamp<unsigned int>(config.maxpointspriteparticles, 1024, 0x4000000);
    config.maxbspriteparticles = CMath::Clamp<unsigned int>(config.maxbspriteparticles, 1024, 0x4000000);
    config.maxmeshparticles = CMath::Clamp<unsigned int>(config.maxmeshparticles, 1024, 0x10400);
    config.maxribbonparticles = CMath::Clamp<unsigned int>(config.maxribbonparticles, 1024, 0x4000000);
    config.maxpspritesystems = CMath::Clamp<unsigned int>(config.maxpspritesystems, 16, 2048);
    config.maxbspritesystems = CMath::Clamp<unsigned int>(config.maxbspritesystems, 16, 2048);
    config.maxmeshsystems = CMath::Clamp<unsigned int>(config.maxmeshsystems, 16, 2048);
    config.maxribbonsystems = CMath::Clamp<unsigned int>(config.maxribbonsystems, 16, 2048);
    config.maxnewsystemsperframe = CMath::Clamp<unsigned int>(config.maxnewsystemsperframe, 1, 1024);
    config.avgdrawspermeshinst = CMath::Clamp<unsigned int>(config.avgdrawspermeshinst, 1, 16);
}
}

namespace NRadEngine {
void CGRenderConfig::Initialize(const SGInitialRenderConfig &config)
{
    initialconfig = config;
    initialconfig.numshadowcascademaps = CMath::Min((int)initialconfig.numshadowcascademaps, 2);
    initialconfig.maxviewports = CMath::Min((int)initialconfig.maxviewports, 4);
    shadowmapsize = 512;
    shadowcascademapsize = 1024;
    RAD_ASSERT(shadowmapsize >= minshadowmapsize && shadowmapsize <= 4096);
    RAD_ASSERT(shadowcascademapsize >= mincascademapsize && shadowcascademapsize <= 4096);
    ValidateParticleConfig(initialconfig.particleconfig);
    textureheapsize = 0x40000000;
}
}

namespace NRadEngine {
void CGRenderConfig::InitializeVRSettings(const SGInitialRenderConfig &config)
{
    Initialize(config);
    initialconfig.enablefullprepass = 0;
    initialconfig.usehighprecisionevsm = 0;
    initialconfig.usemediumqualitybloom = 1;
    initialconfig.numshadowcascademaps = 1;
    initialconfig.enabledof = 0;
    initialconfig.enablemotionblur = 0;
    initialconfig.enablelensflares = 0;
    scalecascadefiltering = 0;
    enabledof = 0;
    enablemotionblur = 0;
    enabletemporalaa = 1;
    enablecustomresolve = 1;
    temporalblendweight = 0.95f;
    enablehiqualityscaling = 0;
    enablefxaa = 0;
    autoresframerate = 90;
    msaamode = eMSAA2x;
    initialconfig.enableblendshapepass = 1;
    enablemultiresvr = kEnableVRMultiRes ? 1 : 0;
    SetVRHiResolutionCutoff(kDefaultVRHiResCutoff);
    SetVRMedResolutionCutoff(kDefaultVRMedResCutoff);
    SetDisplayGamma(kDefaultVRDisplayGamma);
    SetVRDisplayScale(kDefaultVRDisplayScale);
    SetVRDisplayWarp(kDefaultVRDisplayWarp);
}
}

namespace NRadEngine {
const SGDisplayMode & CGRenderConfig::TargetFSDisplayMode() { return fsdisplaymode; }
}

namespace NRadEngine {
void CGRenderConfig::SetTargetFSDisplayMode(const SGDisplayMode &mode) { fsdisplaymode = mode; }
}

namespace NRadEngine {
float CGRenderConfig::DisplayGamma() { return displaygamma; }
}

namespace NRadEngine {
void CGRenderConfig::SetDisplayGamma(float gamma) { displaygamma = CMath::Clamp(gamma, -1.0f, 1.0f); }
}

namespace NRadEngine {
unsigned int CGRenderConfig::SyncInterval() { return syncinterval; }
}

namespace NRadEngine {
void CGRenderConfig::SetSyncInterval(unsigned int interval) { syncinterval = CMath::Min<unsigned int>(interval, 2); }
}

namespace NRadEngine {
EMSAAMode CGRenderConfig::MSAAMode() { return msaamode; }
}

namespace NRadEngine {
void CGRenderConfig::SetMSAAMode(EMSAAMode a1) { msaamode = a1; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::MSAAEnabled() { return msaamode != 0; }
}

namespace NRadEngine {
void CGRenderConfig::SetEnableCustomResolve(unsigned int a1) { enablecustomresolve = a1; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableCustomResolve() { return enablecustomresolve; }
}

namespace NRadEngine {
void CGRenderConfig::SetEnableTemporalAA(unsigned int a1) { enabletemporalaa = a1; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableTemporalAA() { return enabletemporalaa; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableFXAA() { return enablefxaa; }
}

namespace NRadEngine {
float CGRenderConfig::TemporalAABlendWeight() { return temporalblendweight; }
}

namespace NRadEngine {
float CGRenderConfig::LowResTemporalAABlendWeight() { return lowrestemporalblendweight; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableBackgroundTAA() { return enablebackgroundtaa; }
}

namespace NRadEngine {
void CGRenderConfig::SetEnableBackgroundTAA(unsigned int a1) { enablebackgroundtaa = a1; }
}

namespace NRadEngine {
float CGRenderConfig::SharpeningAmount() { return sharpeningamt; }
}

namespace NRadEngine {
void CGRenderConfig::SetSharpeningAmount(float amount) { sharpeningamt = CMath::Max(amount, 0.0f); }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableSDSM() { return enablesdsm; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::SDSMReadbackLatency() { return EnableFullPrepass() ? sdsmreadbacklatency : CMath::Max<unsigned int>(sdsmreadbacklatency, 2); }
}

namespace NRadEngine {
unsigned int CGRenderConfig::DisableShadowThrottling() { return disableshadowthrottling; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::ShadowMapSize() { return shadowmapsize; }
}

namespace NRadEngine {
void CGRenderConfig::SetShadowMapSize(unsigned int size) { shadowmapsize = CMath::Clamp<unsigned int>(size, minshadowmapsize, 4096); }
}

namespace NRadEngine {
unsigned int CGRenderConfig::ShadowCascadeCountOverride(unsigned __int64 cascade) { return shadowcascadecountoverride[cascade]; }
}

namespace NRadEngine {
float CGRenderConfig::ShadowCascadeDistanceScale() { return shadowcascadedistscale; }
}

namespace NRadEngine {
void CGRenderConfig::SetShadowCascadeDistanceScale(float a1) { shadowcascadedistscale = a1; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::ShadowCascadeMapSize() { return shadowcascademapsize; }
}

namespace NRadEngine {
void CGRenderConfig::SetShadowCascadeMapSize(unsigned int size) { shadowcascademapsize = CMath::Clamp<unsigned int>(size, mincascademapsize, 4096); }
}

namespace NRadEngine {
unsigned int CGRenderConfig::ScaleCascadeFiltering() { return scalecascadefiltering; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::UseHighPrecisionEVSM() { return initialconfig.usehighprecisionevsm; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::NumShadowCascadeMaps() { return initialconfig.numshadowcascademaps; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::StabilizeCascades() { return stabilizecascades; }
}

namespace NRadEngine {
float CGRenderConfig::ShadowFilteringScale() { return shadowfilterscale; }
}

namespace NRadEngine {
void CGRenderConfig::SetShadowFilteringScale(float scale) { shadowfilterscale = CMath::Max(scale, 0.0f); }
}

namespace NRadEngine {
float CGRenderConfig::PSSMLambda() { return pssmlambda; }
}

namespace NRadEngine {
void CGRenderConfig::SetPSSMLambda(float lambda) { pssmlambda = CMath::Clamp(lambda, 0.0f, 1.0f); }
}

namespace NRadEngine {
unsigned int CGRenderConfig::BlendCascadeEdges() { return blendcascadeedges; }
}

namespace NRadEngine {
EMSAAMode CGRenderConfig::ShadowMSAAMode() { return shadowmsaamode; }
}

namespace NRadEngine {
void CGRenderConfig::SetShadowMSAAMode(EMSAAMode mode) { shadowmsaamode = (EMSAAMode)CMath::Min<unsigned int>(mode, 2); }
}

namespace NRadEngine {
unsigned int CGRenderConfig::StaggerCascadeUpdates() { return stabilizecascades && staggercascadeupdates; }
}

namespace NRadEngine {
void CGRenderConfig::SetStaggerCascadeUpdates(unsigned int a1) { staggercascadeupdates = a1; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableSplitscreenSpotlightShadows() { return enablesplitscreenshadows; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::MinShadowMapSize() { return minshadowmapsize; }
}

unsigned int NRadEngine::CGRenderConfig::MaxShadowMapSize() { return 4096; }

namespace NRadEngine {
unsigned int CGRenderConfig::MinShadowCascadeMapSize() { return mincascademapsize; }
}
unsigned int NRadEngine::CGRenderConfig::MaxShadowCascadeMapSize() { return 4096; }

namespace NRadEngine {
unsigned int CGRenderConfig::MaxViewports() { return initialconfig.maxviewports; }
}

namespace NRadEngine {
ESplitScreenMode CGRenderConfig::SplitScreenMode() { return splitscreenmode; }
}

namespace NRadEngine {
void CGRenderConfig::SetSplitScreenMode(ESplitScreenMode mode)
{
    splitscreenmode = mode;
    RAD_ASSERT(MaxViewports() >= NumActiveViewports());
}
}

namespace NRadEngine {
unsigned int CGRenderConfig::NumActiveViewports() { return kSplitScreenViewports[splitscreenmode]; }
}

namespace NRadEngine {
unsigned short CGRenderConfig::ActiveViewportMask() { return (unsigned short)((1 << NumActiveViewports()) - 1); }
}

namespace NRadEngine {
C4iVector CGRenderConfig::ViewportDisplayOffsetSize(unsigned __int64 vpidx, C2iVector displaysize)
{
    C2iVector offset = BaseViewportDisplayOffset(vpidx, displaysize);
    C2iVector size = BaseViewportSize(vpidx, displaysize);
    const C4Vector &offscl = vpcustomoffsetscale[vpidx];
    const int x = offset.x + (int)(offscl.x * (float)size.x);
    const int y = offset.y + (int)(offscl.y * (float)size.y);
    const int width = (int)(offscl.z * (float)size.x);
    const int height = (int)(offscl.w * (float)size.y);
    return C4iVector(x, y, width, height);
}
}

namespace NRadEngine {
C4Vector CGRenderConfig::ViewportDisplayOffsetScale(unsigned __int64 vpidx, C2iVector displaysize)
{
    C4Vector offsetscale(ViewportDisplayOffsetSize(vpidx, displaysize));
    offsetscale.x /= (float)displaysize.x;
    offsetscale.y /= (float)displaysize.y;
    offsetscale.z /= (float)displaysize.x;
    offsetscale.w /= (float)displaysize.y;
    return offsetscale;
}
}

namespace NRadEngine {
C2iVector CGRenderConfig::ViewportDisplaySize(unsigned __int64 vpidx, C2iVector displaysize)
{
    C4iVector offsetsize = ViewportDisplayOffsetSize(vpidx, displaysize);
    return C2iVector(offsetsize.z, offsetsize.w);
}
}

namespace NRadEngine {
C2iVector CGRenderConfig::ViewportSize(unsigned __int64 vpidx, C2iVector displaysize)
{
    C2iVector vpsize = ViewportSize_(vpidx, displaysize);
    float finalscale = enableautores ? AutoResolutionScale() : manualresscale;
    C2iVector size = vpsize;
    size.x = (int)CMath::Round((float)vpsize.x * finalscale);
    size.y = (int)CMath::Round((float)vpsize.y * finalscale);
#ifdef LEQ_ANDROID
    if (::NLeq::gAlignEyes && initialconfig.enablevr && vpidx == 0) {
        // Each eye needs integral texels even on the smallest active post target.
        const int step = EnableBloom() ? 8 : 2;
        size.x = CMath::Max(2 * step, ((size.x + step) / (2 * step)) * (2 * step));
        size.y = CMath::Max(step, ((size.y + step / 2) / step) * step);
    }
#endif
    size = C2iVector(align<2>(size.x), align<2>(size.y));
    size.x = CMath::Clamp<int>(size.x, 1, vpsize.x);
    size.y = CMath::Clamp<int>(size.y, 1, vpsize.y);
    return size;
}
}

namespace NRadEngine {

float CGRenderConfig::ViewportAspectRatio(unsigned __int64 vpidx, C2iVector displaysize)
{
    C2iVector size = ViewportSize_(vpidx, displaysize);
    return (float)size.x / (float)size.y;
}
}

namespace NRadEngine {
C2iVector CGRenderConfig::ViewportTargetSize(C2iVector displaysize)
{
    const unsigned __int64 numviewports = NumActiveViewports();
    C2iVector targetsize(0);
    for (unsigned __int64 i = 0; i < numviewports; ++i) {
        C2iVector vpsize = ViewportSize_(i, displaysize);
        targetsize.x = CMath::Max(targetsize.x, vpsize.x);
        targetsize.y = CMath::Max(targetsize.y, vpsize.y);
    }
    return C2iVector(CMath::Max(targetsize.x, 1), CMath::Max(targetsize.y, 1));
}
}

namespace NRadEngine {
unsigned int CGRenderConfig::IsFractionalViewport(unsigned __int64 vpidx, C2iVector displaysize)
{
    RAD_ASSERT(vpidx < NumActiveViewports());
    C2iVector size = ViewportSize(vpidx, displaysize);
    C2iVector target = ViewportTargetSize(displaysize);
    return size.x < target.x || size.y < target.y;
}
}
namespace NRadEngine {
C2Vector CGRenderConfig::ViewportFraction(unsigned __int64 vpidx, C2iVector displaysize, C2iVector &viewportsize)
{
    RAD_ASSERT(vpidx < NumActiveViewports());
    viewportsize = ViewportSize(vpidx, displaysize);
    C2iVector target = ViewportTargetSize(displaysize);
    return C2Vector(viewportsize) / C2Vector(target);
}
}
namespace NRadEngine {
C2Vector CGRenderConfig::ViewportFraction(unsigned __int64 vpidx, C2iVector displaysize)
{
    C2iVector viewportsize(0);
    return ViewportFraction(vpidx, displaysize, viewportsize);
}
}

namespace NRadEngine {
float CGRenderConfig::CustomViewportScale(unsigned __int64 vpidx) { return vpcustomscale[vpidx]; }
}

namespace NRadEngine {
void CGRenderConfig::SetCustomViewportScale(unsigned __int64 vpidx, float scale)
{
    RAD_ASSERT(vpidx < kMaxViewports);
    vpcustomscale[vpidx] = CMath::Max(scale, 0.01f);
}
}

namespace NRadEngine {
float CGRenderConfig::ViewportFade(unsigned __int64 vpidx) { return viewportfade[vpidx]; }
}

namespace NRadEngine {
C2iVector CGRenderConfig::ComputeFractionalViewportSize(C2iVector rtsize, C2iVector vpsize, C2iVector displaysize, C2Vector fraction)
{
    C2iVector vptargetsize = ViewportTargetSize(displaysize);
    const C2Vector scale = C2Vector(rtsize) / C2Vector(vptargetsize);
    return C2iVector(C2Vector(vpsize) * scale);
}
}

namespace NRadEngine {
float CGRenderConfig::ManualResolutionScale() { return manualresscale; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableAutoResolution() { return enableautores; }
}

namespace NRadEngine {
void CGRenderConfig::SetEnableAutoResolution(unsigned int enable) { enableautores = enable; }
}
namespace NRadEngine {
float CGRenderConfig::AutoResolutionScale() { return gAutoResScale; }
}

namespace NRadEngine {
float CGRenderConfig::AutoResolutionMinScale() { return autoresminscale; }
}

namespace NRadEngine {
void CGRenderConfig::SetAutoResolutionMinScale(float scale) { autoresminscale = CMath::Clamp(scale, 0.01f, 1.0f); }
}

namespace NRadEngine {
float CGRenderConfig::AutoResolutionMaxScale() { return autoresmaxscale; }
}

namespace NRadEngine {
void CGRenderConfig::SetAutoResolutionMaxScale(float scale) { autoresmaxscale = CMath::Clamp(scale, 0.01f, 1.0f); }
}

namespace NRadEngine {
unsigned int CGRenderConfig::AutoResolutionFrameRate() { return autoresframerate; }
}

namespace NRadEngine {
void CGRenderConfig::SetAutoResolutionFrameRate(unsigned int rate) { autoresframerate = CMath::Max((int)rate, 1); }
}

namespace NRadEngine {
float CGRenderConfig::AutoResolutionHeadRoom() { return autoresheadroom; }
}

namespace NRadEngine {
void CGRenderConfig::SetAutoResolutionHeadRoom(float headroom) { autoresheadroom = CMath::Clamp(headroom, 0.0f, 0.99f); }
}

namespace NRadEngine {
float CGRenderConfig::AutoResolutionChangeSpeed() { return autoreschangespeed; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::AutoResolutionQuantization() { return autoresquantization; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::VREnabled() { return initialconfig.enablevr; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableMultiResVR() { return VREnabled() && EnableCustomResolve() && enablemultiresvr; }
}

namespace NRadEngine {
float CGRenderConfig::VRHiResolutionCutoff() { return hirescutoff; }
}

namespace NRadEngine {
float CGRenderConfig::VRMedResolutionCutoff() { return CMath::Max(medrescutoff, hirescutoff); }
}

namespace NRadEngine {
void CGRenderConfig::SetEnableMultiResVR(unsigned int a1) { enablemultiresvr = a1; }
}

namespace NRadEngine {
void CGRenderConfig::SetVRHiResolutionCutoff(float cutoff) { hirescutoff = CMath::Saturate(cutoff); }
}

namespace NRadEngine {
void CGRenderConfig::SetVRMedResolutionCutoff(float cutoff) { medrescutoff = CMath::Saturate(cutoff); }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableBackgroundMultiRes() { return enablebackgroundmultires; }
}

namespace NRadEngine {
void CGRenderConfig::SetEnableBackgroundMultiRes(unsigned int a1) { enablebackgroundmultires = a1; }
}

namespace NRadEngine {
float CGRenderConfig::VRDisplayScale() { return vrdisplayscale; }
}

namespace NRadEngine {
void CGRenderConfig::SetVRDisplayScale(float scale) { vrdisplayscale = CMath::Max(scale, 1.0f); }
}

namespace NRadEngine {
float CGRenderConfig::VRDisplayWarp() { return vrdisplaywarp; }
}

namespace NRadEngine {
void CGRenderConfig::SetVRDisplayWarp(float warp) { vrdisplaywarp = CMath::Saturate(warp); }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableVRVSync() { return enablevrvsync; }
}

namespace NRadEngine {
void CGRenderConfig::SetEnableVRVSync(unsigned int a1) { enablevrvsync = a1; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::ForceVRMonoRender() { return initialconfig.enablevr && forcemonovr; }
}

namespace NRadEngine {
void CGRenderConfig::SetForceVRMonoRender(unsigned int a1) { forcemonovr = a1; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::UseFPVRTarget() { return initialconfig.usefpvrtarget; }
}
namespace NRadEngine {
unsigned int CGRenderConfig::EnablePrepass() { return initialconfig.enableprepass; }
}

namespace NRadEngine {

unsigned int CGRenderConfig::EnableFullPrepass() { return initialconfig.enableprepass && initialconfig.enablefullprepass; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableMinimalPrepass() { return initialconfig.enableprepass && !initialconfig.enablefullprepass; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableAltFX() { return !VREnabled() && EnableFullPrepass(); }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableDecals() { return initialconfig.enabledecals && initialconfig.enableprepass; }
}
namespace NRadEngine {
unsigned int CGRenderConfig::EnableAOVolumes() { return EnableFullPrepass(); }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableAOVolumeRendering() { return EnableFullPrepass() && enableaovolumes; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableDynamicLighting() { return initialconfig.enabledynamiclighting; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableRefraction() { return initialconfig.enableprepass; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::CanEnableDepthOfField() { return initialconfig.enabledof; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableDepthOfField() { return initialconfig.enabledof && enabledof; }
}

namespace NRadEngine {
void CGRenderConfig::SetEnableDepthOfField(unsigned int enable) { enabledof = enable; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableDOFNearField() { return enabledofnearfield; }
}

namespace NRadEngine {
float CGRenderConfig::DOFMaxBlur() { return dofmaxblur; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::CanEnableMotionBlur() { return initialconfig.enablemotionblur; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableMotionBlur() { return initialconfig.enablemotionblur && enablemotionblur; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableAutoExposure() { return enableautoexposure; }
}

namespace NRadEngine {
void CGRenderConfig::SetEnableAutoExposure(unsigned int a1) { enableautoexposure = a1; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableViewportTargetMSAA() { return 0; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::CanEnableLensFlares() { return initialconfig.enablelensflares; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableLensFlares() { return initialconfig.enablelensflares && enablelensflares; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::UseMediumQualityBloom() { return initialconfig.usemediumqualitybloom; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableBlendShapePass() { return initialconfig.enableblendshapepass; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableAreaLightPreview() { return initialconfig.enablearealightpreview; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableSolidTransparents() { return initialconfig.enablesolidtransparents && initialconfig.enablefullprepass; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableOutlineRendering() { return initialconfig.enableoutlinerendering; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableVolumetrics() { return enablevolumetrics; }
}

namespace NRadEngine {
void CGRenderConfig::SetEnableVolumetrics(unsigned int a1) { enablevolumetrics = a1; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableHiQualityVPScaling() { return enablehiqualityscaling; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::EnableBloom() { return enablebloom; }
}

namespace NRadEngine {
void CGRenderConfig::SetEnableBloom(unsigned int a1) { enablebloom = a1; }
}

namespace NRadEngine {
ELightQualityLevel CGRenderConfig::LightQualityLevel() { return lightqualitylevel; }
}

namespace NRadEngine {
void CGRenderConfig::SetLightQualityLevel(ELightQualityLevel level) { lightqualitylevel = (ELightQualityLevel)(level & 7); }
}

namespace NRadEngine {
EParticleQualityLevel CGRenderConfig::ParticleQualityLevel() { return particlequalitylevel; }
}

namespace NRadEngine {
void CGRenderConfig::SetParticleQualityLevel(EParticleQualityLevel level) { particlequalitylevel = (EParticleQualityLevel)(level & 7); }
}

namespace NRadEngine {
C2iVector CGRenderConfig::ForcedUIResolution() { return forceduires; }
}

namespace NRadEngine {
void CGRenderConfig::SetForcedUIResolution(C2iVector a1) { forceduires = a1; }
}

namespace NRadEngine {
const SGParticleConfig & CGRenderConfig::ParticleConfig() { return initialconfig.particleconfig; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::MaxStreamedTextureMips() { return maxstreamedtexmips; }
}

namespace NRadEngine {
void CGRenderConfig::SetMaxStreamedTextureMips(unsigned int mips) { maxstreamedtexmips = CMath::Clamp<unsigned int>(mips, 8, 16); }
}

namespace NRadEngine {
unsigned int CGRenderConfig::MaxHiPriorityStreamedTextureMips() { return maxhiprioritymips; }
}

namespace NRadEngine {
void CGRenderConfig::SetMaxHiPriorityStreamedTextureMips(unsigned int mips) { maxhiprioritymips = CMath::Clamp<unsigned int>(mips, 8, 16); }
}

namespace NRadEngine {
unsigned __int64 CGRenderConfig::TextureHeapSize() { return textureheapsize; }
}

namespace NRadEngine {
void CGRenderConfig::SetTextureHeapSize(unsigned __int64 size) { textureheapsize = CMath::Clamp<unsigned __int64>(size, 0x2000000, 0x1000000000); }
}

namespace NRadEngine {
float CGRenderConfig::GlobalLODDistanceScale() { return globalloddistscale; }
}

namespace NRadEngine {
void CGRenderConfig::SetGlobalLODDistanceScale(float a1) { globalloddistscale = a1; }
}

namespace NRadEngine {
float CGRenderConfig::GlobalModelDistanceThreshold() { return globalmodeldistancethreshold; }
}

namespace NRadEngine {
void CGRenderConfig::SetGlobalModelDistanceThreshold(float threshold) { globalmodeldistancethreshold = CMath::Max(threshold, 0.0f); }
}

namespace NRadEngine {
unsigned int CGRenderConfig::AdapterIndex() { return initialconfig.adapteridx; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::DisplayIndex() { return displayidx; }
}

namespace NRadEngine {
void CGRenderConfig::SetDisplayIndex(unsigned int idx)
{
    displayidx = idx;
    const unsigned __int64 count = CGS::DisplayCount();
    if (count > 0) displayidx = CMath::Min<unsigned int>(displayidx, (unsigned int)(count - 1));
}
}

namespace NRadEngine {
unsigned int CGRenderConfig::UseWarpDevice() { return initialconfig.usewarpdevice; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::ForceDebugLayer() { return initialconfig.forcedebuglayer; }
}

namespace NRadEngine {
void CGRenderConfig::InvalidateAdapterIndex() { initialconfig.adapteridx = 0; }
}

namespace NRadEngine {
void CGRenderConfig::InvalidateDisplayIndex() { displayidx = 0; }
}

namespace NRadEngine {
void CGRenderConfig::OverrideAdapterIndex(unsigned int a1) { initialconfig.adapteridx = a1; }
}

namespace NRadEngine {
void CGRenderConfig::EnableNVExtensions() { enablenvapi = 1; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::NVExtensionsEnabled() { return enablenvapi; }
}

namespace NRadEngine {
void CGRenderConfig::EnableAMDExtensions() { enableags = 1; }
}

namespace NRadEngine {
unsigned int CGRenderConfig::AMDExtensionsEnabled() { return enableags; }
}
