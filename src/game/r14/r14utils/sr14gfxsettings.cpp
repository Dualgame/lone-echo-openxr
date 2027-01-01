#ifdef LEQ_ANDROID
#include "leq_lod.h"
#include <stdlib.h>
#include <sys/system_properties.h>
#endif
#include "game/r14/r14utils/sr14gfxsettings.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
namespace NRadEngine {
static const char *const kMSAAModeNames[] = {"None", "2x", "4x"};
}
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "game/r14/r14game/cr14game.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/json/cjsoninspectorread.h"
#include "engine/libs/json/cjsoninspectorwrite.h"
#include "engine/libs/os/csysinfo.h"
#include "engine/libs/os/csysstring.h"
#include "engine/libs/gui/gui.h"
namespace NRadEngine { namespace NRadGame {
static void ChangeQualitySetting(SR14GfxSettings &gfxsettings, EGfxTextureQualityLevel &setting, EGfxTextureQualityLevel value)
{
    if (setting != value) {
        setting = value;
        gfxsettings.qualitylevel = eGfxQualityCustom;
    }
}
}}
namespace NRadEngine { namespace NRadGame {
void GfxQualityTemplate(EGfxQualityLevel, SR14GfxQualitySettings &);
}}

namespace NRadEngine { namespace NRadGame {
static void ChangeGfxQualityLevel(SR14GfxSettings &gfxsettings, EGfxQualityLevel level)
{
    gfxsettings.qualitylevel = level;
    GfxQualityTemplate(level, gfxsettings.quality);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned __int64 GetGfxShadowQuality(const SR14GfxSettings &settings) {
    static const unsigned int kShadowResolutions[3] = { 0x180, 0x200, 0x300 };
    unsigned int quality = 0;
    for (unsigned int i = 1; i < 3; ++i) {
        if (settings.quality.shadowresolution >= kShadowResolutions[i])
            quality = i;
    }
    return quality;
}
}}

namespace NRadEngine { namespace NRadGame {

static const unsigned int kShadowTiers[3] = { 384u, 512u, 768u };
static const unsigned int kCascadeTiers[3] = { 512u, 1024u, 2048u };

void SetGfxShadowQualityLevel(SR14GfxQualitySettings& settings, unsigned __int64 level)
{
    if (level >= 3)
        return;

    settings.shadowresolution = kShadowTiers[level];
    settings.cascaderesolution = kCascadeTiers[level];

    if (level == 0)
    {
        settings.cascadedistance = 0.5f;
        settings.shadowmsaa = eMSAANone;
        settings.shadowfilterscale = 0.0f;
        settings.staggerfarcascades = 1u;
    }
    else if (level == 1)
    {
        settings.cascadedistance = 1.0f;
        settings.shadowmsaa = eMSAA4x;
        settings.shadowfilterscale = 0.5f;
        settings.staggerfarcascades = 1u;
    }
    else if (level == 2)
    {
        settings.cascadedistance = 1.0f;
        settings.shadowmsaa = eMSAA4x;
        settings.shadowfilterscale = 1.0f;
        settings.staggerfarcascades = 0u;
    }
}

} }
namespace NRadEngine { namespace NRadGame {

static const char *kShadowTierNames[] = {"Low", "Medium", "High"};
static const char *kCascadeTierNames[] = {"Low", "Medium", "High"};
static const char *kGfxQualityLevelNames[] = {"Custom", "Low", "Medium", "High"};
static const char *kGfxLightQualityLevelNames[] = {"Low", "Medium", "High"};
static const char *kGfxTextureQualityLevelNames[] = {"Low", "Medium", "High"};
static const char *kGfxMeshQualityLevelNames[] = {"Low", "Medium", "High"};
static const char *kGfxFXQualityLevelNames[] = {"Low", "Medium", "High"};

bool DrawGfxSettingsUI(SR14GfxSettings &settings)
{
    NRadGui::Separator();
    NRadGui::Text("General");
    NRadGui::Separator();
    bool changed = NRadGui::Checkbox("Fullscreen", &settings.fullscreen);
    changed |= NRadGui::SliderReal("Resolution Scale", &settings.resolutionscale, 0.01f, 2.0f, "%.2f", 1.0f);
    changed |= NRadGui::Checkbox("Adaptive Resolution", &settings.adaptiveresolution);
    changed |= NRadGui::Checkbox("Multi-Res Shading", &settings.multires);
    bool levelchanged = NRadGui::Combo("Quality Level", reinterpret_cast<unsigned int *>(&settings.qualitylevel), kGfxQualityLevelNames, kNumGfxQualityLevels, -1);

    NRadGui::Separator();
    NRadGui::Text("Antialiasing");
    NRadGui::Separator();
    changed |= NRadGui::Combo("MSAA Mode", reinterpret_cast<unsigned int *>(&settings.msaa), const_cast<const char **>(kMSAAModeNames), kNumMSAAModes, -1);
    changed |= NRadGui::Checkbox("Temporal AA", &settings.temporalaa);
    changed |= NRadGui::SliderReal("Sharpening", &settings.sharpening, 0.0f, 2.0f, "%.2f", 1.0f);
    changed |= NRadGui::Checkbox("Multi-Res Shading", &settings.multires);

    SR14GfxQualitySettings &quality = settings.quality;
    NRadGui::Separator();
    NRadGui::Text("Textures");
    NRadGui::Separator();
    bool qualitychanged = NRadGui::Combo("Texture Quality", reinterpret_cast<unsigned int *>(&quality.textures), kGfxTextureQualityLevelNames, kNumGfxTextureQualityLevels, -1);

    NRadGui::Separator();
    NRadGui::Text("Meshes");
    NRadGui::Separator();
    qualitychanged |= NRadGui::Combo("Mesh Quality", reinterpret_cast<unsigned int *>(&quality.meshes), kGfxMeshQualityLevelNames, kNumGfxMeshQualityLevels, -1);

    NRadGui::Separator();
    NRadGui::Text("FX");
    NRadGui::Separator();
    qualitychanged |= NRadGui::Combo("FX Quality", reinterpret_cast<unsigned int *>(&quality.fx), kGfxFXQualityLevelNames, kNumGfxFXQualityLevels, -1);

    NRadGui::Separator();
    NRadGui::Text("Lighting and Shadows");
    NRadGui::Separator();
    qualitychanged |= NRadGui::Combo("Lighting Quality", reinterpret_cast<unsigned int *>(&quality.lights), kGfxLightQualityLevelNames, kNumGfxLightQualityLevels, -1);
    unsigned int shadowtier = 0;
    for (unsigned int i = 1; i < 3; ++i) {
        if (quality.shadowresolution < kShadowTiers[i])
            break;
        shadowtier = i;
    }
    if (NRadGui::Combo("Spotlight Shadow Quality", &shadowtier, kShadowTierNames, 3, -1)) {
        quality.shadowresolution = kShadowTiers[shadowtier];
        qualitychanged = true;
    }
    unsigned int cascadetier = 0;
    for (unsigned int i = 1; i < 3; ++i) {
        if (quality.cascaderesolution < kCascadeTiers[i])
            break;
        cascadetier = i;
    }
    if (NRadGui::Combo("Sun Shadow Quality", &cascadetier, kCascadeTierNames, 3, -1)) {
        quality.cascaderesolution = kCascadeTiers[cascadetier];
        qualitychanged = true;
    }
    qualitychanged |= NRadGui::SliderReal("Shadow Softening", &quality.shadowfilterscale, 0.0f, 1.0f, "%.2f", 1.0f);
    qualitychanged |= NRadGui::SliderReal("Sun Shadow Distance", &quality.cascadedistance, 0.0f, 1.0f, "%.3f", 1.0f);
    qualitychanged |= NRadGui::Combo("Shadow MSAA Mode", reinterpret_cast<unsigned int *>(&quality.shadowmsaa), const_cast<const char **>(kMSAAModeNames), kNumMSAAModes, -1);
    qualitychanged |= NRadGui::Checkbox("Stagger Far Cascades", &quality.staggerfarcascades);

    NRadGui::Separator();
    NRadGui::Text("PostFX");
    NRadGui::Separator();
    qualitychanged |= NRadGui::Checkbox("Volumetrics", &quality.volumetrics);
    qualitychanged |= NRadGui::Checkbox("Bloom", &quality.bloom);

    if (levelchanged && settings.qualitylevel != eGfxQualityCustom) {
        GfxQualityTemplate(settings.qualitylevel, quality);
        changed = true;
    }
    if (qualitychanged) {
        settings.qualitylevel = eGfxQualityCustom;
        changed = true;
    }
    return changed;
}
}}

namespace NRadEngine { namespace NRadGame {
void GfxQualityTemplate(EGfxQualityLevel level, SR14GfxQualitySettings& s) {
    int q = CMath::Clamp<int>(level, 0, 3);
    if (q == 3) {
        s.shadowresolution = 768;
        s.cascaderesolution = 2048;
        s.cascadedistance = 1.0f;
        s.shadowmsaa = static_cast<EMSAAMode>(2);
        s.shadowfilterscale = 1.0f;
        s.staggerfarcascades = 0;
        s.volumetrics = 1;
        s.bloom = 1;
        s.lights = static_cast<EGfxLightQualityLevel>(2);
        s.textures = static_cast<EGfxTextureQualityLevel>(2);
        s.meshes = static_cast<EGfxMeshQualityLevel>(2);
        s.fx = static_cast<EGfxFXQualityLevel>(2);
    } else if (q == 2) {
        s.shadowresolution = 512;
        s.cascaderesolution = 1024;
        s.cascadedistance = 1.0f;
        s.shadowmsaa = static_cast<EMSAAMode>(2);
        s.shadowfilterscale = 0.5f;
        s.staggerfarcascades = 1;
        s.volumetrics = 1;
        s.bloom = 1;
        s.lights = static_cast<EGfxLightQualityLevel>(1);
        s.textures = static_cast<EGfxTextureQualityLevel>(1);
        s.meshes = static_cast<EGfxMeshQualityLevel>(1);
        s.fx = static_cast<EGfxFXQualityLevel>(1);
    } else if (q == 1) {
        s.shadowresolution = 384;
        s.cascaderesolution = 512;
        s.cascadedistance = 0.5f;
        s.shadowmsaa = static_cast<EMSAAMode>(0);
        s.shadowfilterscale = 0;
        s.staggerfarcascades = 1;
        s.volumetrics = 0;
        s.bloom = 0;
        s.lights = static_cast<EGfxLightQualityLevel>(0);
        s.textures = static_cast<EGfxTextureQualityLevel>(0);
        s.meshes = static_cast<EGfxMeshQualityLevel>(0);
        s.fx = static_cast<EGfxFXQualityLevel>(0);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void ApplyInitialGfxSettings(const SR14GfxSettings &settings, CEngineConfig &config) {
    config.msaamode = settings.msaa;
    CGRenderConfig::SetCustomViewportScale(0, settings.resolutionscale);
    config.displayidx = settings.display;
    config.initwindowmode = settings.fullscreen ? (EWindowMode)2 : (EWindowMode)0;
}
}}
namespace NRadEngine { namespace NRadGame {
void ValidateGfxSettings(SR14GfxSettings &s) {
    s.fullscreen = CMath::Min<int>(s.fullscreen, 1);
    s.resolutionscale = CMath::Clamp<float>(s.resolutionscale, 0.25f, 4.0f);
    s.adaptiveresolution = CMath::Min<int>(s.adaptiveresolution, 1);
    s.adaptiveresminscale = CMath::Clamp<float>(s.adaptiveresminscale, 0.25f, 1.0f);
    s.adaptiveresmaxscale = CMath::Clamp<float>(s.adaptiveresmaxscale, 0.25f, 1.0f);
    s.adaptiverestargetframerate = CMath::Clamp<unsigned int>(s.adaptiverestargetframerate, 1, 1000);
    s.adaptiveresheadroom = CMath::Clamp<float>(s.adaptiveresheadroom, 0.0f, 0.5f);
    s.msaa = static_cast<EMSAAMode>(CMath::Clamp<int>(s.msaa, 0, 2));
    s.temporalaa = CMath::Min<int>(s.temporalaa, 1);
    s.sharpening = CMath::Clamp<float>(s.sharpening, 0.0f, 2.0f);
    s.multires = CMath::Min<int>(s.multires, 1);
    s.qualitylevel = static_cast<EGfxQualityLevel>(CMath::Clamp<int>(s.qualitylevel, 0, 3));
    s.quality.shadowresolution = CMath::Clamp<unsigned int>(s.quality.shadowresolution, CGRenderConfig::MinShadowMapSize(), CGRenderConfig::MaxShadowMapSize());
    s.quality.cascaderesolution = CMath::Clamp<unsigned int>(s.quality.cascaderesolution, CGRenderConfig::MinShadowCascadeMapSize(), CGRenderConfig::MaxShadowCascadeMapSize());
    s.quality.cascadedistance = CMath::Saturate(s.quality.cascadedistance);
    s.quality.shadowmsaa = static_cast<EMSAAMode>(CMath::Min<unsigned int>(s.quality.shadowmsaa, 2));
    s.quality.shadowfilterscale = CMath::Saturate(s.quality.shadowfilterscale);
    s.quality.volumetrics = CMath::Min<int>(s.quality.volumetrics, 1);
    s.quality.bloom = CMath::Min<int>(s.quality.bloom, 1);
    s.quality.lights = static_cast<EGfxLightQualityLevel>(CMath::Min<unsigned int>(s.quality.lights, 2));
    s.quality.textures = static_cast<EGfxTextureQualityLevel>(CMath::Min<unsigned int>(s.quality.textures, 2));
    s.quality.meshes = static_cast<EGfxMeshQualityLevel>(CMath::Min<unsigned int>(s.quality.meshes, 2));
    s.quality.fx = static_cast<EGfxFXQualityLevel>(CMath::Min<unsigned int>(s.quality.fx, 2));
}
}}

namespace NRadEngine { namespace NRadGame {
void ApplyRuntimeGfxSettings(const SR14GfxSettings &settings)
{
    const SR14GfxQualitySettings &quality = settings.quality;
    CGRenderConfig::SetMSAAMode(settings.msaa);
    CGRenderConfig::SetEnableCustomResolve(settings.msaa != 0 || settings.temporalaa != 0);
    CGRenderConfig::SetEnableTemporalAA(settings.temporalaa);
    CGRenderConfig::SetSharpeningAmount(settings.sharpening);
    CGRenderConfig::SetEnableMultiResVR(settings.multires);
    CGRenderConfig::SetShadowCascadeMapSize(quality.cascaderesolution);
    CGRenderConfig::SetShadowMapSize(quality.shadowresolution);
    CGRenderConfig::SetShadowMSAAMode(quality.shadowmsaa);
    CGRenderConfig::SetShadowFilteringScale(quality.shadowfilterscale);
    CGRenderConfig::SetShadowCascadeDistanceScale(quality.cascadedistance);
    CGRenderConfig::SetStaggerCascadeUpdates(quality.staggerfarcascades);
    CGRenderConfig::SetEnableVolumetrics(quality.volumetrics);
#ifdef LEQ_ANDROID
    // The common settings of all builds: level 1 with bloom. The level 1 of the PC has none; own settings (level 0) count
    const unsigned int bloom = settings.qualitylevel == eGfxQualityLow ? 1u : (unsigned int)quality.bloom;
    CGRenderConfig::SetEnableBloom(bloom);
#else
    CGRenderConfig::SetEnableBloom(quality.bloom);
#endif
    CGRenderConfig::SetLightQualityLevel((ELightQualityLevel)(1 << quality.lights));
    CGRenderConfig::SetParticleQualityLevel((EParticleQualityLevel)(1 << quality.fx));
    CGRenderConfig::SetCustomViewportScale(0, settings.resolutionscale);
    CGRenderConfig::SetEnableMultiResVR(settings.multires);
    CGRenderConfig::SetEnableAutoResolution(settings.adaptiveresolution);
    CGRenderConfig::SetAutoResolutionMinScale(settings.adaptiveresminscale);
    CGRenderConfig::SetAutoResolutionMaxScale(settings.adaptiveresmaxscale);
#ifdef LEQ_ANDROID
    ::NLeq::Log("graphics: level %d, shadows %u msaa %d, cascades %u, bloom %u, volumetrics %u, lights %d, meshes %d, fx %d, textures %d", (int)settings.qualitylevel, quality.shadowresolution,
                (int)quality.shadowmsaa, quality.cascaderesolution, bloom, quality.volumetrics, (int)quality.lights, (int)quality.meshes, (int)quality.fx, (int)quality.textures);
    // The whole eye picture is drawn, always. Property debug.leq.res: part of it in percent, 0: the dynamic resolution of the PC (down to 0.7)
    char part[PROP_VALUE_MAX] = "";
    const int percent = __system_property_get("debug.leq.res", part) > 0 ? atoi(part) : 100;
    CGRenderConfig::SetEnableAutoResolution(percent == 0);
    CGRenderConfig::SetManualResolutionScale((percent ? percent : 100) * 0.01f);
    ::NLeq::Log("picture: %d %% of the eye texture (0: dynamic, %.2f to %.2f), viewport scale %.2f, multires %u, taa %u, msaa %d", percent, settings.adaptiveresminscale, settings.adaptiveresmaxscale,
                settings.resolutionscale, settings.multires, settings.temporalaa, (int)settings.msaa);
    CGRenderConfig::SetAutoResolutionFrameRate(72);  // the refresh rate of port/src/leq_ovr.cpp; the default of the PC is 90
    // measured in the tutorial: the sharpening pass costs 0.4 ms, the smaller zones of multires save 1.1 ms
    CGRenderConfig::SetSharpeningAmount(0.0f);
    CGRenderConfig::SetVRHiResolutionCutoff(0.35f);
    CGRenderConfig::SetVRMedResolutionCutoff(0.65f);
#else
    CGRenderConfig::SetAutoResolutionFrameRate(settings.adaptiverestargetframerate);
#endif
    CGRenderConfig::SetAutoResolutionHeadRoom(settings.adaptiveresheadroom);
    if (quality.textures == eGfxTextureQualityLow) {
        CGRenderConfig::SetMaxStreamedTextureMips(10);
        CGRenderConfig::SetMaxHiPriorityStreamedTextureMips(11);
        CGRenderConfig::SetTextureHeapSize(0x30000000);
    } else if (quality.textures == eGfxTextureQualityMed) {
        CGRenderConfig::SetMaxStreamedTextureMips(11);
        CGRenderConfig::SetMaxHiPriorityStreamedTextureMips(12);
        CGRenderConfig::SetTextureHeapSize(0x60000000);
    } else if (quality.textures == eGfxTextureQualityHi) {
        CGRenderConfig::SetMaxStreamedTextureMips(16);
        CGRenderConfig::SetMaxHiPriorityStreamedTextureMips(16);
        CGRenderConfig::SetTextureHeapSize(0xc0000000);
    }
    const unsigned int multiplayer = CGlobal<CR14Game>::Instance()->MultiplayerApp() || CGlobal<CR14Game>::Instance()->Multiplayer();
    if (quality.meshes == eGfxMeshQualityLow) {
        CGRenderConfig::SetGlobalLODDistanceScale(0.7f);
        CGRenderConfig::SetGlobalModelDistanceThreshold(multiplayer ? 0.0f : 5.0f);
    } else if (quality.meshes == eGfxMeshQualityMed) {
        CGRenderConfig::SetGlobalLODDistanceScale(1.0f);
        CGRenderConfig::SetGlobalModelDistanceThreshold(multiplayer ? 0.0f : 2.5f);
    } else if (quality.meshes == eGfxMeshQualityHi) {
        CGRenderConfig::SetGlobalLODDistanceScale(2.0f);
        CGRenderConfig::SetGlobalModelDistanceThreshold(0.0f);
    }
#ifdef LEQ_ANDROID
    CGRenderConfig::SetGlobalLODDistanceScale(CGRenderConfig::GlobalLODDistanceScale() * NLeq::LodNear());
#endif
    CGlobal<CEngine>::Instance()->SetWindowMode(settings.fullscreen ? eBorderless : eWindowed);
    CGRenderConfig::SetDisplayIndex(settings.display);
}
}}

namespace NRadEngine { namespace NRadGame {
int ReadGfxSettingsFromJson(const CJson &json, const char *name, SR14GfxSettings &gfxsettings)
{
    CJsonInspectorRead inspector(json, 0, CMemoryContext::System());
    int err = -1;
    if (name) {
        CJsonReadContext ctxt_ = inspector.PushContext(name);
        err = gfxsettings.Inspect(inspector);
    } else {
        err = gfxsettings.Inspect(inspector);
    }
    ValidateGfxSettings(gfxsettings);
    return err;
}
}}

namespace NRadEngine { namespace NRadGame {
int WriteGfxSettingsToJson(CJson &json, const char *name, SR14GfxSettings &gfxsettings)
{
    ValidateGfxSettings(gfxsettings);
    CJsonInspectorWrite inspector(json, CMemoryContext::System());
    if (name) {
        CJsonWriteContext ctxt_ = inspector.PushContext(name);
        RAD_RETURN_ON_ERROR(gfxsettings.Inspect(inspector));
    } else {
        RAD_RETURN_ON_ERROR(gfxsettings.Inspect(inspector));
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void AutoPickGfxSettings(SR14GfxSettings &gfxsettings)
{
    const EGPUType gputype = CSysInfo::GPUType();
    const double teraflops = CSysInfo::GPUTeraFlops();
    if (gputype == eGPUTypeNvidia) {
        if (teraflops >= 8.0)
            ChangeGfxQualityLevel(gfxsettings, eGfxQualityHi);
        else if (teraflops >= 4.5)
            ChangeGfxQualityLevel(gfxsettings, eGfxQualityMed);
        else
            ChangeGfxQualityLevel(gfxsettings, eGfxQualityLow);
    } else if (gputype == eGPUTypeAMD) {
        if (teraflops >= 10.0)
            ChangeGfxQualityLevel(gfxsettings, eGfxQualityHi);
        else if (teraflops >= 6.0)
            ChangeGfxQualityLevel(gfxsettings, eGfxQualityMed);
        else
            ChangeGfxQualityLevel(gfxsettings, eGfxQualityLow);
    } else if (gputype == eGPUTypeIntel) {
        ChangeGfxQualityLevel(gfxsettings, eGfxQualityLow);
    } else {
        ChangeGfxQualityLevel(gfxsettings, eGfxQualityLow);
    }
    const unsigned __int64 gpumemory = CSysInfo::GPUMemory();
    if (gpumemory > 0x177000000) {
    } else if (gpumemory >= 0xfa000000) {
        if (gfxsettings.quality.textures > eGfxTextureQualityMed)
            ChangeQualitySetting(gfxsettings, gfxsettings.quality.textures, eGfxTextureQualityMed);
    } else if (gpumemory > 0) {
        if (gfxsettings.quality.textures > eGfxTextureQualityLow)
            ChangeQualitySetting(gfxsettings, gfxsettings.quality.textures, eGfxTextureQualityLow);
    } else if (gpumemory == 0) {
        ChangeGfxQualityLevel(gfxsettings, eGfxQualityLow);
    }
    const char *adapter = CSysInfo::AdapterName();
    if (CSysString::Equal(adapter, "NVIDIA GeForce GTX 970", 0, (unsigned __int64)-1))
        ChangeQualitySetting(gfxsettings, gfxsettings.quality.textures, eGfxTextureQualityLow);
    const unsigned __int64 cpumemory = CSysInfo::PhysicalCPUMemory();
    if (cpumemory < 0x400000000)
        ChangeGfxQualityLevel(gfxsettings, eGfxQualityLow);
}
}}
