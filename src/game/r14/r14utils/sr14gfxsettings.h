#pragma once

#include "engine/libs/gs/gstypes.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame {
enum EGfxQualityLevel : unsigned int { eGfxQualityCustom = 0, eGfxQualityLow = 1, eGfxQualityMed = 2, eGfxQualityHi = 3, kNumGfxQualityLevels = 4 };
}}
namespace NRadEngine { namespace NRadGame {
enum EGfxLightQualityLevel : unsigned int { eGfxLightQualityLow = 0, eGfxLightQualityMed = 1, eGfxLightQualityHi = 2, kNumGfxLightQualityLevels = 3 };
}}
namespace NRadEngine { namespace NRadGame {
enum EGfxTextureQualityLevel : unsigned int { eGfxTextureQualityLow = 0, eGfxTextureQualityMed = 1, eGfxTextureQualityHi = 2, kNumGfxTextureQualityLevels = 3 };
}}
namespace NRadEngine { namespace NRadGame {
enum EGfxMeshQualityLevel : unsigned int { eGfxMeshQualityLow = 0, eGfxMeshQualityMed = 1, eGfxMeshQualityHi = 2, kNumGfxMeshQualityLevels = 3 };
}}
namespace NRadEngine { namespace NRadGame {
enum EGfxFXQualityLevel : unsigned int { eGfxFXQualityLow = 0, eGfxFXQualityMed = 1, eGfxFXQualityHi = 2, kNumGfxFXQualityLevels = 3 };
}}
namespace NRadEngine { namespace NRadGame {
struct SR14GfxQualitySettings {
public:
    unsigned int shadowresolution = 0;
    unsigned int cascaderesolution = 0;
    float cascadedistance = 0.0f;
    ::NRadEngine::EMSAAMode shadowmsaa = (::NRadEngine::EMSAAMode)0;
    float shadowfilterscale = 0.0f;
    unsigned int staggerfarcascades = 0;
    unsigned int volumetrics = 0;
    unsigned int bloom = 0;
    ::NRadEngine::NRadGame::EGfxLightQualityLevel lights = (::NRadEngine::NRadGame::EGfxLightQualityLevel)0;
    ::NRadEngine::NRadGame::EGfxTextureQualityLevel textures = (::NRadEngine::NRadGame::EGfxTextureQualityLevel)0;
    ::NRadEngine::NRadGame::EGfxMeshQualityLevel meshes = (::NRadEngine::NRadGame::EGfxMeshQualityLevel)0;
    ::NRadEngine::NRadGame::EGfxFXQualityLevel fx = (::NRadEngine::NRadGame::EGfxFXQualityLevel)0;
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14GfxQualitySettings) == 48, "sizeof NRadEngine::NRadGame::SR14GfxQualitySettings");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxQualitySettings, shadowresolution) == 0, "offsetof NRadEngine::NRadGame::SR14GfxQualitySettings::shadowresolution");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxQualitySettings, cascaderesolution) == 4, "offsetof NRadEngine::NRadGame::SR14GfxQualitySettings::cascaderesolution");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxQualitySettings, cascadedistance) == 8, "offsetof NRadEngine::NRadGame::SR14GfxQualitySettings::cascadedistance");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxQualitySettings, shadowmsaa) == 12, "offsetof NRadEngine::NRadGame::SR14GfxQualitySettings::shadowmsaa");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxQualitySettings, shadowfilterscale) == 16, "offsetof NRadEngine::NRadGame::SR14GfxQualitySettings::shadowfilterscale");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxQualitySettings, staggerfarcascades) == 20, "offsetof NRadEngine::NRadGame::SR14GfxQualitySettings::staggerfarcascades");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxQualitySettings, volumetrics) == 24, "offsetof NRadEngine::NRadGame::SR14GfxQualitySettings::volumetrics");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxQualitySettings, bloom) == 28, "offsetof NRadEngine::NRadGame::SR14GfxQualitySettings::bloom");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxQualitySettings, lights) == 32, "offsetof NRadEngine::NRadGame::SR14GfxQualitySettings::lights");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxQualitySettings, textures) == 36, "offsetof NRadEngine::NRadGame::SR14GfxQualitySettings::textures");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxQualitySettings, meshes) == 40, "offsetof NRadEngine::NRadGame::SR14GfxQualitySettings::meshes");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxQualitySettings, fx) == 44, "offsetof NRadEngine::NRadGame::SR14GfxQualitySettings::fx");
namespace NRadEngine { namespace NRadGame {
struct SR14GfxSettings {
public:
    unsigned int fullscreen;
    unsigned int display;
    float resolutionscale;
    unsigned int adaptiveresolution;
    float adaptiveresminscale;
    float adaptiveresmaxscale;
    unsigned int adaptiverestargetframerate;
    float adaptiveresheadroom;
    ::NRadEngine::EMSAAMode msaa;
    unsigned int temporalaa;
    float sharpening;
    unsigned int multires;
    ::NRadEngine::NRadGame::EGfxQualityLevel qualitylevel;
    ::NRadEngine::NRadGame::SR14GfxQualitySettings quality;
    unsigned int renderer;  // +0x64; quest3: 0 Direct3D 11, 1 Vulkan, from the next start. "padding" in the original
    SR14GfxSettings();
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14GfxSettings) == 104, "sizeof NRadEngine::NRadGame::SR14GfxSettings");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxSettings, fullscreen) == 0, "offsetof NRadEngine::NRadGame::SR14GfxSettings::fullscreen");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxSettings, display) == 4, "offsetof NRadEngine::NRadGame::SR14GfxSettings::display");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxSettings, resolutionscale) == 8, "offsetof NRadEngine::NRadGame::SR14GfxSettings::resolutionscale");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxSettings, adaptiveresolution) == 12, "offsetof NRadEngine::NRadGame::SR14GfxSettings::adaptiveresolution");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxSettings, adaptiveresminscale) == 16, "offsetof NRadEngine::NRadGame::SR14GfxSettings::adaptiveresminscale");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxSettings, adaptiveresmaxscale) == 20, "offsetof NRadEngine::NRadGame::SR14GfxSettings::adaptiveresmaxscale");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxSettings, adaptiverestargetframerate) == 24, "offsetof NRadEngine::NRadGame::SR14GfxSettings::adaptiverestargetframerate");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxSettings, adaptiveresheadroom) == 28, "offsetof NRadEngine::NRadGame::SR14GfxSettings::adaptiveresheadroom");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxSettings, msaa) == 32, "offsetof NRadEngine::NRadGame::SR14GfxSettings::msaa");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxSettings, temporalaa) == 36, "offsetof NRadEngine::NRadGame::SR14GfxSettings::temporalaa");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxSettings, sharpening) == 40, "offsetof NRadEngine::NRadGame::SR14GfxSettings::sharpening");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxSettings, multires) == 44, "offsetof NRadEngine::NRadGame::SR14GfxSettings::multires");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxSettings, qualitylevel) == 48, "offsetof NRadEngine::NRadGame::SR14GfxSettings::qualitylevel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxSettings, quality) == 52, "offsetof NRadEngine::NRadGame::SR14GfxSettings::quality");
static_assert(offsetof(::NRadEngine::NRadGame::SR14GfxSettings, renderer) == 100, "offsetof NRadEngine::NRadGame::SR14GfxSettings::renderer");

namespace NRadEngine { class CJson; class CEngineConfig; }
namespace NRadEngine { namespace NRadGame {
void ApplyRuntimeGfxSettings(const SR14GfxSettings &);
void AutoPickGfxSettings(SR14GfxSettings &);
int ReadGfxSettingsFromJson(const CJson &, const char *, SR14GfxSettings &);
int WriteGfxSettingsToJson(CJson &, const char *, SR14GfxSettings &);
void ApplyInitialGfxSettings(const SR14GfxSettings &, CEngineConfig &);
unsigned __int64 GetGfxShadowQuality(const SR14GfxSettings &);
void GfxQualityTemplate(EGfxQualityLevel, SR14GfxQualitySettings &);
void SetGfxShadowQualityLevel(SR14GfxQualitySettings &, unsigned __int64);
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14GfxQualitySettings::Inspect(I &inspector) {
    RAD_INSPECT(shadowresolution);
    RAD_INSPECT(cascaderesolution);
    RAD_INSPECT(cascadedistance);
    RAD_INSPECT(shadowmsaa);
    RAD_INSPECT(shadowfilterscale);
    RAD_INSPECT(staggerfarcascades);
    RAD_INSPECT(volumetrics);
    RAD_INSPECT(bloom);
    RAD_INSPECT(lights);
    RAD_INSPECT(textures);
    RAD_INSPECT(meshes);
    RAD_INSPECT(fx);
    return 0;
}
template <class I> int SR14GfxSettings::Inspect(I &inspector) {
    RAD_INSPECT(fullscreen);
    RAD_INSPECT(display);
    RAD_INSPECT(resolutionscale);
    RAD_INSPECT(adaptiveresolution);
    RAD_INSPECT(adaptiveresminscale);
    RAD_INSPECT(adaptiveresmaxscale);
    RAD_INSPECT(adaptiverestargetframerate);
    RAD_INSPECT(adaptiveresheadroom);
    RAD_INSPECT(msaa);
    RAD_INSPECT(temporalaa);
    RAD_INSPECT(sharpening);
    RAD_INSPECT(multires);
    RAD_INSPECT(qualitylevel);
    RAD_INSPECT(quality);
    RAD_INSPECT(renderer);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
inline SR14GfxSettings::SR14GfxSettings()
    : fullscreen(1), display(0), resolutionscale(1.0f), adaptiveresolution(1), adaptiveresminscale(0.7f), adaptiveresmaxscale(1.0f), adaptiverestargetframerate(90),
      adaptiveresheadroom(0.05f), msaa(eMSAANone), temporalaa(1), sharpening(2.0f), multires(1), qualitylevel(eGfxQualityMed), renderer(0) {
    GfxQualityTemplate(qualitylevel, quality);
}
}}
