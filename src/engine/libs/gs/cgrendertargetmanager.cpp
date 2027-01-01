#ifdef LEQ_ANDROID
#include <sys/system_properties.h>
#endif
#include "gs/cgrendertargetmanager.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "gs/cgrendertexture.h"
#include "gs/cgdepthbuffer.h"
#include "gs/cgsystemsurface.h"
#include "essentials/cmemorycontext.h"
#include "error/errormacros.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
extern const CSymbol64 kViewportTarget = RAD_SYM("k_viewport_target");
extern const CSymbol64 kBackBuffer = RAD_SYM("k_back_buffer");
extern const CSymbol64 kHiResMap = RAD_SYM("k_highres_map");
extern const CSymbol64 kHiResMap2 = RAD_SYM("k_highres_map2");
extern const CSymbol64 kBloom = RAD_SYM("k_bloom_map");
extern const CSymbol64 kBloomSrc = RAD_SYM("k_bloom_src");
extern const CSymbol64 kBloomThreshold = RAD_SYM("k_bloom_threshold");
extern const CSymbol64 kBloomDownscale0 = RAD_SYM("k_bloom_downscale0");
extern const CSymbol64 kBloomDownscale1 = RAD_SYM("k_bloom_downscale1");
extern const CSymbol64 kBloomUpscale0 = RAD_SYM("k_bloom_upscale0");
extern const CSymbol64 kBloomBlurH = RAD_SYM("k_bloom_blur_h");
extern const CSymbol64 kBloomBlurV = RAD_SYM("k_bloom_blur_v");
extern const CSymbol64 kMainPassMap = RAD_SYM("k_main_pass_map");
extern const CSymbol64 kResolveMap = RAD_SYM("k_resolve_map");
extern const CSymbol64 kBlurMap = RAD_SYM("k_blur_map");
extern const CSymbol64 kDOF = RAD_SYM("k_dof");
extern const CSymbol64 kDOFDownscale = RAD_SYM("k_dof_downscale");
extern const CSymbol64 kDOFBlurH = RAD_SYM("k_dof_blur_h");
extern const CSymbol64 kDOFBlurV = RAD_SYM("k_dof_blur_v");
extern const CSymbol64 kDOFSrc = RAD_SYM("k_dof_src");
extern const CSymbol64 kDOFTemp = RAD_SYM("k_dof_temp");
extern const CSymbol64 kDOFBokeh = RAD_SYM("k_dof_bokeh");
extern const CSymbol64 kMotionBlur = RAD_SYM("k_motion_blur");
extern const CSymbol64 kMotionBlurDownscale = RAD_SYM("k_motion_blur_downscale");
extern const CSymbol64 kVelocityMap = RAD_SYM("k_velocity_map");
extern const CSymbol64 kVelocityTiles = RAD_SYM("k_velocity_tiles");
extern const CSymbol64 kVelocityTileMap_2 = RAD_SYM("k_velocity_tile_map_2");
extern const CSymbol64 kVelocityTileMap_4 = RAD_SYM("k_velocity_tile_map_4");
extern const CSymbol64 kVelocityTileMap_8 = RAD_SYM("k_velocity_tile_map_8");
extern const CSymbol64 kVelocityTileMap_16 = RAD_SYM("k_velocity_tile_map_16");
extern const CSymbol64 kVelocityTileMap_32 = RAD_SYM("k_velocity_tile_map_32");
extern const CSymbol64 kDefaultDepth = RAD_SYM("k_default_depth");
extern const CSymbol64 kAmbientOcclusion = RAD_SYM("k_ambient_occlusion");
extern const CSymbol64 kLowResTransparents = RAD_SYM("k_lowres_transparents");
extern const CSymbol64 kLowResDepth = RAD_SYM("k_lowres_depth");
extern const CSymbol64 kLowResDepth0 = RAD_SYM("k_lowres_depth0");
extern const CSymbol64 kLowResDepth1 = RAD_SYM("k_lowres_depth1");
extern const CSymbol64 kRefractionMap = RAD_SYM("k_refraction_map");
extern const CSymbol64 kForegroundBlurMap_2 = RAD_SYM("k_fg_blur_map_2");
extern const CSymbol64 kForegroundBlurMap_4 = RAD_SYM("k_fg_blur_map_4");
extern const CSymbol64 kForegroundBlurMap_8 = RAD_SYM("k_fg_blur_map_8");
extern const CSymbol64 kForegroundBlurMap2_8 = RAD_SYM("k_fg_blur_map2_8");
extern const CSymbol64 kAltFXMap = RAD_SYM("k_alt_fx_map");
extern const CSymbol64 kDamageMap = RAD_SYM("k_damage_map");
extern const CSymbol64 kNormalsMap = RAD_SYM("k_normals_map");
extern const CSymbol64 kVtxNormalsMap = RAD_SYM("k_vtx_normals_map");
extern const CSymbol64 kLowResOpaqueDepth = RAD_SYM("k_low_res_opaque_depth");
extern const CSymbol64 kLowResAO = RAD_SYM("k_low_res_ao");
extern const CSymbol64 kPrevFrameMaps[4] = {
    RAD_SYM("k_prev_frame_map0"),
    RAD_SYM("k_prev_frame_map1"),
    RAD_SYM("k_prev_frame_map2"),
    RAD_SYM("k_prev_frame_map3"),
};
extern const CSymbol64 kToneMapped = RAD_SYM("k_tone_mapped");
extern const CSymbol64 kHiResBloomBlur = RAD_SYM("k_hi_res_bloom_blur");
extern const CSymbol64 kFlareThresholdMap = RAD_SYM("k_flare_threshold_map");
extern const CSymbol64 kFlareInputMap = RAD_SYM("k_flare_input_map");
extern const CSymbol64 kFlareTmpMap = RAD_SYM("k_flare_tmp_map");
extern const CSymbol64 kFlareSplatMap = RAD_SYM("k_flare_splat_map");
extern const CSymbol64 kFlareTmpResultMap = RAD_SYM("k_flare_tmp_result_map");
extern const CSymbol64 kFlareMap = RAD_SYM("k_flare_map");
extern const CSymbol64 kLensDirtMap = RAD_SYM("k_lens_dirt_map");
extern const CSymbol64 kSolidTransparentDepth = RAD_SYM("k_solid_transparent_depth");
extern const CSymbol64 kNonMSAADepth = RAD_SYM("k_non_msaa_depth");
extern const CSymbol64 kDOFDownscaleNear = RAD_SYM("k_dof_downscale_near");
extern const CSymbol64 kDOFDownscaleFar = RAD_SYM("k_dof_downscale_far");
extern const CSymbol64 kDOFGatherNear = RAD_SYM("k_dof_gather_near");
extern const CSymbol64 kDOFGatherFar = RAD_SYM("k_dof_gather_far");
extern const CSymbol64 kDOFFloodFillNear = RAD_SYM("k_dof_flood_fill_near");
extern const CSymbol64 kDOFFloodFillFar = RAD_SYM("k_dof_flood_fill_far");
extern const CSymbol64 kDOFNearMask = RAD_SYM("k_dof_near_mask");
extern const CSymbol64 kDOFNearMaskTemp = RAD_SYM("k_dof_near_mask_temp");
extern const CSymbol64 kOutlineTarget = RAD_SYM("k_outline_target");
extern const CSymbol64 kOutlineEdgeTarget = RAD_SYM("k_outline_edge_target");
extern const CSymbol64 kPointClampSampler = RAD_SYM("k_point_clamp_sampler");
extern const CSymbol64 kLinearClampSampler = RAD_SYM("k_linear_clamp_sampler");
extern const CSymbol64 kLinearWrapSampler = RAD_SYM("k_linear_wrap_sampler");
extern const CSymbol64 kLinearBorderSampler = RAD_SYM("k_linear_border_sampler");
extern const CSymbol64 kShadowSampler = RAD_SYM("k_shadow_sampler");
extern const CSymbol64 kAniso4xSampler = RAD_SYM("k_aniso4x_sampler");
extern const CSymbol64 kAniso8xSampler = RAD_SYM("k_aniso8x_sampler");
extern const CSymbol64 kAniso16xSampler = RAD_SYM("k_aniso16x_sampler");
}
#include "engine/libs/gs/cgrawinterface.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/gs/cgrendertargetallocator.h"
#include "engine/libs/gs/cgshaderset.h"
#include "engine/libs/gs/cgsurfacemanager.h"
#include "engine/libs/numerics/c2ivector.h"
#include "engine/libs/vr/cvr.h"
#include "engine/libs/gs/cgbuffer.h"

namespace NRadEngine {

template <class T, class M>
T *GenericFind(CSymbol64 name, M *first, M *second = 0, M *third = 0)
{
    if (first) {
        unsigned __int64 index = first->FindKey(name);
        if (index != (unsigned __int64)-1)
            return &first->GetValue(index);
    }
    if (second) {
        unsigned __int64 index = second->FindKey(name);
        if (index != (unsigned __int64)-1)
            return &second->GetValue(index);
    }
    if (third) {
        unsigned __int64 index = third->FindKey(name);
        if (index != (unsigned __int64)-1)
            return &third->GetValue(index);
    }
    return 0;
}

}

namespace NRadEngine {
CGRenderTargetManager::STarget *CGRenderTargetManager::FindReadTarget(CSymbol64 name) { return GenericFind<STarget>(name, &internal, &external, &aliases); }
const CGRenderTargetManager::STarget *CGRenderTargetManager::FindReadTarget(CSymbol64 name) const { return GenericFind<const STarget>(name, &internal, &external, &aliases); }
}

namespace NRadEngine {
CGRenderTargetManager::STarget *CGRenderTargetManager::FindWriteTarget(CSymbol64 name)
{
    return GenericFind<STarget>(name, &external, &internal);
}
}
namespace NRadEngine {
CGRenderTargetManager::STarget *CGRenderTargetManager::FindDepthTarget(CSymbol64 name) { return GenericFind<STarget>(name, &depth); }
const CGRenderTargetManager::STarget *CGRenderTargetManager::FindTarget(CSymbol64 name) const { return GenericFind<const STarget>(name, &internal, &external, &depth); }
}

namespace NRadEngine {
void CGRenderTargetManager::AddAlias(CSymbol64 name, CSymbol64 alias, unsigned int copytexture)
{
    RAD_ASSERT(locked == false);
    STarget *target = FindWriteTarget(name);
    RAD_ASSERT(target);
    STarget newtarget = *target;
    if (copytexture) {
        newtarget.textureidx = (unsigned int)textures.Used();
        newtarget.aliasidx = target->textureidx;
        textures.Grow(textures[target->textureidx]);
    }
    aliases.InsertSorted(alias, newtarget);
}
}

namespace NRadEngine {
void NRadEngine::CGRenderTargetManager::UpdateAlias(CSymbol64 original, CSymbol64 alias)
{
    STarget *aliastarget = GenericFind<STarget>(alias, &aliases);
    const STarget *newsource = FindWriteTarget(original);
    unsigned __int64 texidx = aliastarget->textureidx;
    *aliastarget = *newsource;
    aliastarget->textureidx = texidx;
    aliastarget->aliasidx = newsource->textureidx;
    textures[texidx] = textures[newsource->textureidx];
}
}

namespace NRadEngine {
extern const CSymbol64 kPrevFrameMaps[4];
}

namespace NRadEngine {
extern const CSymbol64 kMainPassMap;
extern const CSymbol64 kResolveMap;
extern const CSymbol64 kHiResMap;
extern const CSymbol64 kHiResMap2;
extern const CSymbol64 kMotionBlur;
extern const CSymbol64 kDOFSrc;
extern const CSymbol64 kRefractionMap;
extern const CSymbol64 kNormalsMap;
extern const CSymbol64 kVtxNormalsMap;
extern const CSymbol64 kAmbientOcclusion;
extern const CSymbol64 kLowResOpaqueDepth;
extern const CSymbol64 kLowResAO;
extern const CSymbol64 kAltFXMap;
extern const CSymbol64 kDamageMap;
extern const CSymbol64 kBloomSrc;
extern const CSymbol64 kBloomDownscale0;
extern const CSymbol64 kBloomDownscale1;
extern const CSymbol64 kBloomBlurH;
extern const CSymbol64 kBloom;
extern const CSymbol64 kBloomUpscale0;
extern const CSymbol64 kBloomBlurV;
extern const CSymbol64 kHiResBloomBlur;
extern const CSymbol64 kVelocityMap;
extern const CSymbol64 kVelocityTileMap_2;
extern const CSymbol64 kVelocityTileMap_4;
extern const CSymbol64 kVelocityTileMap_8;
extern const CSymbol64 kVelocityTileMap_16;
extern const CSymbol64 kVelocityTileMap_32;
extern const CSymbol64 kVelocityTiles;
extern const CSymbol64 kDOF;
extern const CSymbol64 kDOFBlurH;
extern const CSymbol64 kDOFBlurV;
extern const CSymbol64 kDOFDownscale;
extern const CSymbol64 kDOFBokeh;
extern const CSymbol64 kDOFDownscaleNear;
extern const CSymbol64 kDOFDownscaleFar;
extern const CSymbol64 kDOFGatherNear;
extern const CSymbol64 kDOFGatherFar;
extern const CSymbol64 kDOFFloodFillNear;
extern const CSymbol64 kDOFFloodFillFar;
extern const CSymbol64 kDOFNearMask;
extern const CSymbol64 kDOFNearMaskTemp;
extern const CSymbol64 kDefaultDepth;
extern const CSymbol64 kSolidTransparentDepth;
extern const CSymbol64 kNonMSAADepth;
extern const CSymbol64 kLowResTransparents;
extern const CSymbol64 kLowResDepth0;
extern const CSymbol64 kLowResDepth1;
extern const CSymbol64 kLowResDepth;
extern const CSymbol64 kToneMapped;
extern const CSymbol64 kFlareThresholdMap;
extern const CSymbol64 kFlareInputMap;
extern const CSymbol64 kFlareTmpMap;
extern const CSymbol64 kFlareSplatMap;
extern const CSymbol64 kFlareMap;
extern const CSymbol64 kViewportTarget;
extern const CSymbol64 kOutlineTarget;
extern const CSymbol64 kOutlineEdgeTarget;
extern const CSymbol64 kBackBuffer;
extern const CSymbol64 kPointClampSampler;
extern const CSymbol64 kLinearClampSampler;
extern const CSymbol64 kLinearWrapSampler;
extern const CSymbol64 kShadowSampler;
extern const CSymbol64 kLinearBorderSampler;
extern const CSymbol64 kAniso4xSampler;
extern const CSymbol64 kAniso8xSampler;
extern const CSymbol64 kAniso16xSampler;
extern const CSymbol64 kPrevFrameMaps[4];

int CGRenderTargetManager::Initialize(unsigned __int64 displaywidth_, unsigned __int64 displayheight_)
{
    RAD_RETURN_ON_ERROR(Shutdown());

    rtallocator.Initialize(&CMemoryContext::GpuStack(), &CMemoryContext::FastGpuStack());
    displaywidth = displaywidth_;
    displayheight = displayheight_;
    const C2iVector displaysize((int)displaywidth_, (int)displayheight_);
    const C2iVector vptargetsize = CGRenderConfig::ViewportTargetSize(displaysize);
    vptargetwidth = vptargetsize.x;
    vptargetheight = vptargetsize.y;

    ETextureFormat mainpassfmt = CGRenderConfig::VREnabled() ? eR11G11B10eFLOAT : eR16G16B16A16eFLOAT;
#ifdef LEQ_ANDROID
    char history16[92] = "";  // debug.leq.history16 1: resolve and history in 16 bits a channel, to measure what the rounding of R11G11B10F does to the history
    const ETextureFormat historyfmt = __system_property_get("debug.leq.history16", history16) > 0 && history16[0] == '1' ? eR16G16B16A16eFLOAT : mainpassfmt;
#else
    const ETextureFormat historyfmt = mainpassfmt;
#endif
    RAD_RETURN_ON_ERROR(CreateTarget(kMainPassMap, mainpassfmt, 1.0f, 1.0f, 1, 0, 1, 0, eRTBucketFastMemVolatileMain, eRTBucketNone, eEQAASamples4x));
    RAD_RETURN_ON_ERROR(CreateTarget(kResolveMap, historyfmt, 1.0f, 1.0f, 1, 1, 0, 0, eRTBucketFastMem, eRTBucketNone, eEQAASamples4x));
    AddAlias(kResolveMap, kHiResMap, 0);
    if (CGRenderConfig::CanEnableDepthOfField() || CGRenderConfig::CanEnableMotionBlur())
    {
        RAD_RETURN_ON_ERROR(CreateTarget(kHiResMap2, mainpassfmt, 1.0f, 1.0f, 1, 0, 0, 0, eRTBucketFastMemVolatilePost, eRTBucketNone, eEQAASamplesDefault));
        AddAlias(kHiResMap2, kMotionBlur, 0);
        AddAlias(kHiResMap2, kDOFSrc, 0);
    }
    RAD_RETURN_ON_ERROR(CreateTarget(kRefractionMap, mainpassfmt, 1.0f, 1.0f, 1, 0, 0, 0, eRTBucketTempMain, eRTBucketNone, eEQAASamplesDefault));
    RAD_RETURN_ON_ERROR(CreateTarget(kNormalsMap, eR10G10B10A2eUNORM, 1.0f, 1.0f, 1, 0, 1, 1, eRTBucketTempMain, eRTBucketTempMain, eEQAASamplesDefault));
    if (CGRenderConfig::EnableFullPrepass())
        RAD_RETURN_ON_ERROR(CreateTarget(kVtxNormalsMap, eR10G10B10A2eUNORM, 1.0f, 1.0f, 1, 0, 1, 1, eRTBucketTempPrepass, eRTBucketNone, eEQAASamples4x));

    if (CGRenderConfig::EnableAOVolumes())
    {
        RAD_RETURN_ON_ERROR(CreateTarget(kAmbientOcclusion, eR8G8eUNORM, 1.0f, 1.0f, 1, 1, 0, 0, eRTBucketNone, eRTBucketNone, eEQAASamplesDefault));
        RAD_RETURN_ON_ERROR(CreateTarget(kLowResOpaqueDepth, eR16G16B16A16eUNORM, 0.5f, 0.5f, 1, 1, 0, 0, eRTBucketNone, eRTBucketNone, eEQAASamplesDefault));
        RAD_RETURN_ON_ERROR(CreateTarget(kLowResAO, eR8G8eUNORM, 0.5f, 0.5f, 1, 1, 0, 0, eRTBucketNone, eRTBucketNone, eEQAASamplesDefault));
    }
    else
    {
        unsigned short initdata = 0xffff;
        unsigned __int64 memsize = 0;
        CGSurfaceManager::CreateTexture2D(dummyao, 1, 1, memsize, eR8G8eUNORM, 1, 0, 0, 0, 1, 0, 0, eMSAANone, eEQAASamples1x, 0, CMemoryContext::GpuStack(), &initdata, nullptr);
        RegisterTexture(kAmbientOcclusion, &dummyao.Texture());
        RegisterTexture(kLowResOpaqueDepth, &dummyao.Texture());
        RegisterTexture(kLowResAO, &dummyao.Texture());
        if (!CGRenderConfig::EnableFullPrepass())
            RegisterTexture(kVtxNormalsMap, &dummyao.Texture());
    }

    if (CGRenderConfig::EnableAltFX())
    {
        RAD_RETURN_ON_ERROR(CreateTarget(kAltFXMap, eR8eUNORM, 1.0f, 1.0f, 1, 0, 0, 0, eRTBucketNone, eRTBucketNone, eEQAASamplesDefault));
    }
    else
    {
        unsigned __int64 memsize = 0;
        unsigned char initdata = 0;
        CGSurfaceManager::CreateTexture2D(dummyaltfx, 1, 1, memsize, eR8eUNORM, 1, 0, 0, 0, 1, 0, 0, eMSAANone, eEQAASamples1x, 0, CMemoryContext::GpuStack(), &initdata, nullptr);
        RegisterTexture(kAltFXMap, &dummyaltfx.Texture());
    }

    if (CGRenderConfig::EnableDecals())
    {
        RAD_RETURN_ON_ERROR(CreateTarget(kDamageMap, eR16G16B16A16eFLOAT, 1.0f, 1.0f, 1, 0, 0, 0, eRTBucketVolatileMain, eRTBucketVolatileMain, eEQAASamplesDefault));
    }
    else
    {
        unsigned __int64 memsize = 0;
        unsigned int initdata = 0;
        CGSurfaceManager::CreateTexture2D(dummydecals, 1, 1, memsize, eR8G8B8A8eUNORM, 1, 0, 0, 0, 1, 0, 0, eMSAANone, eEQAASamples1x, 0, CMemoryContext::GpuStack(), &initdata, nullptr);
        RegisterTexture(kDamageMap, &dummydecals.Texture());
    }

    RAD_RETURN_ON_ERROR(CreateTarget(kBloomSrc, eR11G11B10eFLOAT, 0.5f, 0.5f, 1, 1, 0, 0, eRTBucketVolatilePost, eRTBucketNone, eEQAASamplesDefault));
    RAD_RETURN_ON_ERROR(CreateTarget(kBloomDownscale0, eR11G11B10eFLOAT, 0.25f, 0.25f, 1, 1, 0, 0, eRTBucketVolatilePost, eRTBucketNone, eEQAASamplesDefault));
    RAD_RETURN_ON_ERROR(CreateTarget(kBloomDownscale1, eR11G11B10eFLOAT, 0.125f, 0.125f, 1, 0, 0, 0, eRTBucketVolatilePost, eRTBucketNone, eEQAASamplesDefault));
    RAD_RETURN_ON_ERROR(CreateTarget(kBloomBlurH, eR11G11B10eFLOAT, 0.125f, 0.125f, 1, 0, 0, 0, eRTBucketVolatilePost, eRTBucketNone, eEQAASamplesDefault));
    AddAlias(kBloomSrc, kBloom, 0);
    AddAlias(kBloomDownscale0, kBloomUpscale0, 0);
    AddAlias(kBloomDownscale1, kBloomBlurV, 0);
    float bloomdownscalefactor = 1.0f;
    if (CGRenderConfig::UseMediumQualityBloom())
        bloomdownscalefactor = 0.5f;
    RAD_RETURN_ON_ERROR(CreateTarget(kHiResBloomBlur, eR11G11B10eFLOAT, bloomdownscalefactor / 2.0f, bloomdownscalefactor / 2.0f, 1, 1, 0, 0, eRTBucketVolatilePost, eRTBucketNone, eEQAASamplesDefault));

    RAD_RETURN_ON_ERROR(CreateTarget(kVelocityMap, eR16G16eSNORM, 1.0f, 1.0f, 1, 0, 1, 1, eRTBucketFastMem, eRTBucketFastMem, eEQAASamplesDefault));
    if (CGRenderConfig::CanEnableMotionBlur())
    {
        RAD_RETURN_ON_ERROR(CreateTarget(kVelocityTileMap_2, eR16G16eFLOAT, 0.5f, 0.5f, 1, 0, 0, 0, eRTBucketVolatilePost, eRTBucketNone, eEQAASamplesDefault));
        RAD_RETURN_ON_ERROR(CreateTarget(kVelocityTileMap_4, eR16G16eFLOAT, 0.25f, 0.25f, 1, 0, 0, 0, eRTBucketVolatilePost, eRTBucketNone, eEQAASamplesDefault));
        RAD_RETURN_ON_ERROR(CreateTarget(kVelocityTileMap_8, eR16G16eFLOAT, 0.125f, 0.125f, 1, 0, 0, 0, eRTBucketVolatilePost, eRTBucketNone, eEQAASamplesDefault));
        RAD_RETURN_ON_ERROR(CreateTarget(kVelocityTileMap_16, eR16G16eFLOAT, 0.0625f, 0.0625f, 1, 0, 0, 0, eRTBucketVolatilePost, eRTBucketNone, eEQAASamplesDefault));
        RAD_RETURN_ON_ERROR(CreateTarget(kVelocityTileMap_32, eR16G16eFLOAT, 0.03125f, 0.03125f, 1, 0, 0, 0, eRTBucketVolatilePost, eRTBucketNone, eEQAASamplesDefault));
        RAD_RETURN_ON_ERROR(CreateTarget(kVelocityTiles, eR16G16eFLOAT, 0.03125f, 0.03125f, 1, 0, 0, 0, eRTBucketVolatilePost, eRTBucketNone, eEQAASamplesDefault));
    }

    if (CGRenderConfig::CanEnableDepthOfField())
        RAD_RETURN_ON_ERROR(CreateTarget(kDOF, mainpassfmt, 1.0f, 1.0f, 1, 0, 0, 0, eRTBucketFastMemVolatilePost, eRTBucketNone, eEQAASamplesDefault));

    const unsigned __int64 maxviewports = CGRenderConfig::MaxViewports();
    RAD_ASSERT(maxviewports > 0 && maxviewports <= (sizeof(kPrevFrameMaps)/sizeof(kPrevFrameMaps[0])));
    const unsigned __int64 activeviewports = CGRenderConfig::NumActiveViewports();
    for (unsigned __int64 i = 0; i < maxviewports; ++i)
    {
        const float size = (i < activeviewports || i < 2) ? 1.0f : 0.01f;
        RAD_RETURN_ON_ERROR(CreateTarget(kPrevFrameMaps[i], historyfmt, size, size, 1, 0, 0, 0, eRTBucketNone, eRTBucketNone, eEQAASamplesDefault));
    }

    if (!false && CGRenderConfig::CanEnableDepthOfField())
    {
        RAD_RETURN_ON_ERROR(CreateTarget(kDOFBlurH, eR16G16B16A16eFLOAT, 0.5f, 0.5f, 1, 1, 0, 0, eRTBucketVolatilePost, eRTBucketNone, eEQAASamplesDefault));
        RAD_RETURN_ON_ERROR(CreateTarget(kDOFBlurV, eR16G16B16A16eFLOAT, 0.5f, 0.5f, 1, 1, 0, 0, eRTBucketVolatilePost, eRTBucketNone, eEQAASamplesDefault));
        AddAlias(kDOFBlurV, kDOFDownscale, 0);
        RAD_RETURN_ON_ERROR(CreateTarget(kDOFBokeh, eR16G16B16A16eFLOAT, 0.5f, 0.5f, 1, 0, 0, 0, eRTBucketVolatilePost, eRTBucketNone, eEQAASamplesDefault));
        AddAlias(kDOFBlurH, kDOFDownscaleNear, 0);
        AddAlias(kDOFBlurV, kDOFDownscaleFar, 0);
        RAD_RETURN_ON_ERROR(CreateTarget(kDOFGatherNear, eR16G16B16A16eFLOAT, 0.5f, 0.5f, 1, 0, 0, 0, eRTBucketTempPost, eRTBucketNone, eEQAASamplesDefault));
        RAD_RETURN_ON_ERROR(CreateTarget(kDOFGatherFar, eR16G16B16A16eFLOAT, 0.5f, 0.5f, 1, 0, 0, 0, eRTBucketTempPost, eRTBucketNone, eEQAASamplesDefault));
        AddAlias(kDOFBlurH, kDOFFloodFillNear, 0);
        AddAlias(kDOFBlurV, kDOFFloodFillFar, 0);
        RAD_RETURN_ON_ERROR(CreateTarget(kDOFNearMask, eR8eUNORM, 0.03125f, 0.03125f, 1, 1, 0, 0, eRTBucketVolatilePost, eRTBucketNone, eEQAASamplesDefault));
        RAD_RETURN_ON_ERROR(CreateTarget(kDOFNearMaskTemp, eR8eUNORM, 0.03125f, 0.03125f, 1, 1, 0, 0, eRTBucketVolatilePost, eRTBucketNone, eEQAASamplesDefault));
    }

    RAD_RETURN_ON_ERROR(CreateDepthTarget(kDefaultDepth, eD24eS8eUNORM, 1.0f, 1.0f, 1, 0, 1, 1, 0, eRTBucketFastMem));
    buffers.InsertSorted(RAD_SYM("k_cutting_instance_buffer"), &CGRawInterface::NullBufferInput());
    RegisterTexture(RAD_SYM("k_cutting_decal_map"), &CGRawInterface::NullTexture());
    RegisterTexture(RAD_SYM("k_cutting_normal_map"), &CGRawInterface::NullTexture());
    RegisterTexture(RAD_SYM("k_cutting_scorch_map"), &CGRawInterface::NullTexture());

    if (CGRenderConfig::EnableFullPrepass())
    {
        if (CGRenderConfig::EnableSolidTransparents())
        {
            RAD_RETURN_ON_ERROR(CreateDepthTarget(kSolidTransparentDepth, eD24eS8eUNORM, 1.0f, 1.0f, 1, 0, 1, 1, 0, eRTBucketNone));
        }
        else
            AddAlias(kDefaultDepth, kSolidTransparentDepth, 0);
    }
    else
    {
        AddAlias(kDefaultDepth, kSolidTransparentDepth, 0);
    }

    if (CGRenderConfig::EnablePrepass())
    {
        RAD_RETURN_ON_ERROR(CreateDepthTarget(kNonMSAADepth, eD24eS8eUNORM, 1.0f, 1.0f, 1, 0, 0, 1, 0, eRTBucketNone));
    }
    else
        RegisterTexture(kNonMSAADepth, &dummyao.Texture());

    RAD_RETURN_ON_ERROR(CreateTarget(kLowResTransparents, eR16G16B16A16eFLOAT, 0.5f, 0.5f, 1, 1, 0, 0, eRTBucketNone, eRTBucketNone, eEQAASamplesDefault));
    RAD_RETURN_ON_ERROR(CreateDepthTarget(kLowResDepth0, eD24eS8eUNORM, 0.5f, 0.5f, 1, 0, 0, 0, 0, eRTBucketNone));
    RAD_RETURN_ON_ERROR(CreateDepthTarget(kLowResDepth1, eD24eS8eUNORM, 0.5f, 0.5f, 1, 0, 0, 0, 0, eRTBucketNone));
    AddAlias(kLowResDepth0, kLowResDepth, 1);
    RAD_RETURN_ON_ERROR(CreateTarget(kToneMapped, eR11G11B10eFLOAT, 1.0f, 1.0f, 1, 0, 0, 0, eRTBucketVolatilePost, eRTBucketNone, eEQAASamplesDefault));

    if (CGRenderConfig::CanEnableLensFlares())
    {
        RAD_RETURN_ON_ERROR(CreateTarget(kFlareThresholdMap, eR11G11B10eFLOAT, 0.5f, 0.5f, 1, 0, 0, 0, eRTBucketVolatilePost, eRTBucketNone, eEQAASamplesDefault));
        RAD_RETURN_ON_ERROR(CreateFixedSizeTarget(kFlareInputMap, 256, 256, 1, eR11G11B10eFLOAT, 0, 0, eMSAANone, 0, eRTBucketNone, eRTBucketNone, eEQAASamplesDefault));
        RAD_RETURN_ON_ERROR(CreateFixedSizeTarget(kFlareTmpMap, 256, 256, 1, eR11G11B10eFLOAT, 0, 0, eMSAANone, 0, eRTBucketNone, eRTBucketNone, eEQAASamplesDefault));
        RAD_RETURN_ON_ERROR(CreateFixedSizeTarget(kFlareSplatMap, 256, 256, 1, eR11G11B10eFLOAT, 0, 0, eMSAANone, 0, eRTBucketNone, eRTBucketNone, eEQAASamplesDefault));
        RAD_RETURN_ON_ERROR(CreateFixedSizeTarget(kFlareMap, 256, 256, 1, eR11G11B10eFLOAT, 0, 1, eMSAANone, 0, eRTBucketNone, eRTBucketNone, eEQAASamplesDefault));
    }

    if (!CGRenderConfig::VREnabled() || maxviewports > 1)
    {
        const unsigned int msaa = CGRenderConfig::EnableViewportTargetMSAA();
        const ETextureFormat format = CGRenderConfig::VREnabled() ? (ETextureFormat)CVR::RTFormat() : eR8G8B8A8eSRGB;
        RAD_RETURN_ON_ERROR(CreateTarget(kViewportTarget, format, 1.0f, 1.0f, 1, 0, msaa, msaa, eRTBucketTempPost, eRTBucketTempPost, eEQAASamplesDefault));
    }

    if (CGRenderConfig::EnableOutlineRendering())
    {
        RAD_RETURN_ON_ERROR(CreateTarget(kOutlineTarget, eR8G8B8A8eSRGB, 1.0f, 1.0f, 1, 0, 1, 1, eRTBucketVolatileOutline, eRTBucketVolatileOutline, eEQAASamples4x));
        RAD_RETURN_ON_ERROR(CreateTarget(kOutlineEdgeTarget, eR8G8B8A8eSRGB, 1.0f, 1.0f, 1, 0, 0, 0, eRTBucketVolatilePost, eRTBucketNone, eEQAASamplesDefault));
    }
    else
    {
        RAD_RETURN_ON_ERROR(CreateFixedSizeTarget(kOutlineEdgeTarget, 1, 1, 1, eR8G8B8A8eSRGB, 0, 0, eMSAANone, 0, eRTBucketNone, eRTBucketNone, eEQAASamplesDefault));
    }

    if (CGRenderConfig::VREnabled())
        RAD_RETURN_ON_ERROR(CreateDisplaySizeTarget(kBackBuffer, eR8G8B8A8eUNORM, 1.0f, 1.0f, 1, 0, 0, 0, eRTBucketNone, eRTBucketNone, eEQAASamplesDefault));

    samplers.AddKey(kPointClampSampler, CGRawInterface::PointClampSampler());
    samplers.AddKey(kLinearClampSampler, CGRawInterface::LinearClampSampler());
    samplers.AddKey(kLinearWrapSampler, CGRawInterface::LinearWrapSampler());
    samplers.AddKey(kShadowSampler, CGRawInterface::ShadowCompareSampler());
    samplers.AddKey(kLinearBorderSampler, CGRawInterface::LinearBorderSampler());

    SSamplerData sampdata;
    sampdata.wraps = sampdata.wrapt = sampdata.wrapr = 2;
    sampdata.maxaniso = 4;
    sampdata.minfilter = sampdata.maxfilter = 1;
    sampdata.filtermips = 1;
    samplers.AddKey(kAniso4xSampler, CGRawInterface::GetSampler(sampdata));
    sampdata.maxaniso = 8;
    samplers.AddKey(kAniso8xSampler, CGRawInterface::GetSampler(sampdata));
    sampdata.maxaniso = 16;
    samplers.AddKey(kAniso16xSampler, CGRawInterface::GetSampler(sampdata));
    samplers.Prepare();

    needresize = 0;
    return 0;
}
}

namespace NRadEngine {
int CGRenderTargetManager::Shutdown()
{
    unsigned __int64 iused = internal.Used();
    for (unsigned __int64 i = 0; i < iused; ++i) {
        STarget &target = internal.GetValue(i);
        if (target.depthbuffer)
            continue;
        CGRenderTexture *texture = static_cast<CGRenderTexture *>(target.target);
        if (texture) {
            RAD_RETURN_ON_ERROR(texture->Destroy());
            RAD_DELETE_IN_(CMemoryContext::System(), texture);
        }
        target.target = 0;
    }
    iused = depth.Used();
    for (unsigned __int64 i = 0; i < iused; ++i) {
        STarget &target = depth.GetValue(i);
        if (target.depthstencilbuffer)
            continue;
        CGDepthBuffer *buffer = static_cast<CGDepthBuffer *>(target.target);
        if (buffer) {
            RAD_RETURN_ON_ERROR(buffer->Destroy());
            RAD_DELETE_IN_(CMemoryContext::System(), buffer);
        }
        target.target = 0;
    }
    const unsigned __int64 numcaptargets = capturetargets.Used();
    for (unsigned __int64 i = 0; i < numcaptargets; ++i) {
        SCaptureTarget &capture = capturetargets[i];
        if (capture.surface) {
            RAD_RETURN_ON_ERROR(capture.surface->Destroy());
            RAD_DELETE_IN_(CMemoryContext::System(), capture.surface);
            capture.surface = 0;
        }
    }
    capturetargets.RemoveAll();
    depth.RemoveAllKeys();
    internal.RemoveAllKeys();
    external.RemoveAllKeys();
    CGSurfaceManager::DestroyTexture(dummyao, 0, 1);
    CGSurfaceManager::DestroyTexture(dummydecals, 0, 1);
    CGSurfaceManager::DestroyTexture(dummyaltfx, 0, 1);
    return 0;
}
}

namespace NRadEngine {
int CGRenderTargetManager::BeforeResize()
{
    const unsigned __int64 numtargets = internal.Used();
    for (unsigned __int64 i = 0; i < numtargets; ++i) {
        STarget &target = internal.GetValue(i);
        if (!target.depthbuffer && target.target) {
            CGRenderTexture *texture = static_cast<CGRenderTexture *>(target.target);
            RAD_RETURN_ON_ERROR(texture->BeforeResize());
        }
    }
    const unsigned __int64 numdepth = depth.Used();
    for (unsigned __int64 i = 0; i < numdepth; ++i) {
        CGDepthBuffer *buffer = static_cast<CGDepthBuffer *>(depth.GetValue(i).target);
        if (buffer)
            RAD_RETURN_ON_ERROR(buffer->BeforeResize());
    }
    const unsigned __int64 numcaptargets = capturetargets.Used();
    for (unsigned __int64 i = 0; i < numcaptargets; ++i) {
        SCaptureTarget &capture = capturetargets[i];
        if (capture.surface) {
            RAD_RETURN_ON_ERROR(capture.surface->Destroy());
            RAD_DELETE_IN_(CMemoryContext::System(), capture.surface);
            capture.surface = 0;
        }
    }
    capturetargets.RemoveAll();
    rtallocator.FreeAll();
    return 0;
}
}

namespace NRadEngine {

int CGRenderTargetManager::Resize(unsigned __int64 width_, unsigned __int64 height_)
{
    displaywidth = CMath::Max<unsigned __int64>(width_, 1);
    displayheight = CMath::Max<unsigned __int64>(height_, 1);
    C2iVector displaysize((int)displaywidth, (int)displayheight);
    C2iVector vptargetsize = CGRenderConfig::ViewportTargetSize(displaysize);
    if (CGRenderConfig::VREnabled())
        vptargetsize = CVR::RTSize();
    vptargetwidth = vptargetsize.x;
    vptargetheight = vptargetsize.y;

    const unsigned __int64 maxviewports = CGRenderConfig::MaxViewports();
    RAD_ASSERT(maxviewports > 0 && maxviewports <= (sizeof(kPrevFrameMaps)/sizeof(kPrevFrameMaps[0])));
    const unsigned __int64 activeviewports = CGRenderConfig::NumActiveViewports();
    for (unsigned __int64 i = 0; i < maxviewports; ++i) {
        const float size = i < activeviewports || i < 2 ? 1.0f : 0.01f;
        const unsigned __int64 index = internal.FindKey(kPrevFrameMaps[i]);
        if (index != (unsigned __int64)-1) {
            STarget &target = internal.GetValue(index);
            target.width = size;
            target.height = size;
        }
    }

    unsigned __int64 iused = internal.Used();
    for (unsigned __int64 i = 0; i < iused; ++i) {
        STarget &target = internal.GetValue(i);
        if (target.depthbuffer || !target.target)
            continue;
        CGRenderTexture *texture = static_cast<CGRenderTexture *>(target.target);
        if (target.sizetype == 0) {
            RAD_RETURN_ON_ERROR(texture->Resize(target.fixedwidth, target.fixedheight, 1, (EMSAAMode)target.fixedmsaamode, target.eqaamode));
        } else {
            const EMSAAMode msaamode = target.msaa ? CGRenderConfig::MSAAMode() : eMSAANone;
            const EEQAASamples eqaamode = CGRenderConfig::MSAAEnabled() ? target.eqaamode : eEQAASamples1x;
            unsigned __int64 twidth = target.sizetype == 1 ? displaywidth : vptargetwidth;
            unsigned __int64 theight = target.sizetype == 1 ? displayheight : vptargetheight;
            twidth = CMath::Max<unsigned __int64>((unsigned __int64)((float)twidth * target.width), 1);
            theight = CMath::Max<unsigned __int64>((unsigned __int64)((float)theight * target.height), 1);
            RAD_RETURN_ON_ERROR(texture->Resize(twidth, theight, 1, msaamode, eqaamode));
        }
        textures[target.textureidx] = texture->Texture();
    }

    iused = depth.Used();
    for (unsigned __int64 i = 0; i < iused; ++i) {
        STarget &target = depth.GetValue(i);
        if (!target.target)
            continue;
        CGDepthBuffer *buffer = static_cast<CGDepthBuffer *>(target.target);
        if (target.sizetype == 0) {
            RAD_RETURN_ON_ERROR(buffer->Resize(target.fixedwidth, target.fixedheight, (EMSAAMode)target.fixedmsaamode));
        } else {
            const EMSAAMode msaamode = target.msaa ? CGRenderConfig::MSAAMode() : eMSAANone;
            unsigned __int64 twidth = target.sizetype == 1 ? displaywidth : vptargetwidth;
            unsigned __int64 theight = target.sizetype == 1 ? displayheight : vptargetheight;
            twidth = CMath::Max<unsigned __int64>((unsigned __int64)((float)twidth * target.width), 1);
            theight = CMath::Max<unsigned __int64>((unsigned __int64)((float)theight * target.height), 1);
            RAD_RETURN_ON_ERROR(buffer->Resize(twidth, theight, msaamode));
        }
        textures[target.textureidx] = buffer->Texture();
    }

    iused = stencil.Used();
    for (unsigned __int64 i = 0; i < iused; ++i) {
        STarget &target = stencil.GetValue(i);
        RAD_ASSERT(target.depthstencilbuffer);
        CGDepthBuffer *buffer = static_cast<CGDepthBuffer *>(target.target);
        if (buffer)
            textures[target.textureidx] = buffer->StencilTexture();
    }

    iused = aliases.Used();
    for (unsigned __int64 i = 0; i < iused; ++i) {
        STarget &target = aliases.GetValue(i);
        if (target.aliasidx != 0xffffffff)
            textures[target.textureidx] = textures[target.aliasidx];
    }

    needresize = 0;
    ++resizetoken;
    return 0;
}
}

namespace NRadEngine {
int CGRenderTargetManager::ResizeFixedTarget(CSymbol64 name, unsigned __int64 width, unsigned __int64 height, EMSAAMode msaamode, EEQAASamples eqaamode)
{
    STarget *target = FindWriteTarget(name);
    if (target->fixedwidth != width || target->fixedheight != height || target->fixedmsaamode != (unsigned char)msaamode || target->eqaamode != eqaamode) {
        target->fixedwidth = width;
        target->fixedheight = height;
        target->fixedmsaamode = (unsigned char)msaamode;
        target->eqaamode = eqaamode;
        needresize = 1;
    }
    return 0;
}
}

namespace NRadEngine {
int CGRenderTargetManager::ResizeFixedDepthTarget(CSymbol64 name, unsigned __int64 width, unsigned __int64 height, EMSAAMode msaamode)
{
    STarget *target = FindDepthTarget(name);
    RAD_ASSERT(target != nullptr);
    RAD_ASSERT(target->sizetype == eFixedSize);
    RAD_ASSERT(target->depthbuffer);
    if (target->fixedwidth == width && target->fixedheight == height && target->fixedmsaamode == (unsigned char)msaamode)
        return 0;
    target->fixedwidth = width;
    target->fixedheight = height;
    target->fixedmsaamode = (unsigned char)msaamode;
    needresize = 1;
    return 0;
}
}

namespace NRadEngine {
void CGRenderTargetManager::RegisterTarget(CSymbol64 name, CGRenderTarget *target, unsigned int writeonly)
{
    RAD_ASSERT(locked == false);
    RAD_ASSERT(target != 0);
    STarget target_;
    target_.target = target;
    target_.width = 1.0f;
    target_.height = 1.0f;
    target_.writeonly = (unsigned char)writeonly;
    target_.depthbuffer = 0;
    external.InsertSorted(name, target_);
}
}

namespace NRadEngine {
void CGRenderTargetManager::RegisterBuffer(CSymbol64 name, CGBuffer *buffer)
{
    buffers.InsertSorted(name, &buffer->BufferInputUnsafe());
}
}

namespace NRadEngine {
void CGRenderTargetManager::RegisterTexture(CSymbol64 name, const SGTexture *texture)
{
    RAD_ASSERT(locked == false);
    RAD_ASSERT(texture != 0);
    statictextures.InsertSorted(name, texture);
}
}

namespace NRadEngine {
int CGRenderTargetManager::CreateTarget(CSymbol64 name, ETextureFormat format, float width_, float height_, unsigned __int64 arraysize, unsigned int computetarget,
                                        unsigned int msaa, unsigned int resolvable, ERenderTargetBucket bucket, ERenderTargetBucket resolvebucket, EEQAASamples eqaa)
{
    RAD_ASSERT(locked == false);
    const unsigned __int64 twidth = (unsigned __int64)((float)vptargetwidth * width_);
    const unsigned __int64 theight = (unsigned __int64)((float)vptargetheight * height_);
    const EMSAAMode msaamode = msaa ? CGRenderConfig::MSAAMode() : eMSAANone;
    const EEQAASamples eqaamode = CGRenderConfig::MSAAEnabled() ? eqaa : eEQAASamples1x;
    SGRTAllocator bucketalloc = rtallocator.BucketAllocator(bucket);
    SGRTAllocator resolvealloc = rtallocator.BucketAllocator(resolvebucket);
    CGRenderTexture *texture = RAD_NEW_IN_(CMemoryContext::System(), CGRenderTexture)();
    RAD_RETURN_ON_ERROR(texture->Initialize(format, twidth, theight, 1, arraysize, name, computetarget, 0, msaamode, eqaamode, resolvable, bucketalloc, resolvealloc));

    STarget target;
    target.target = texture;
    target.width = width_;
    target.height = height_;
    target.writeonly = 0;
    target.depthbuffer = 0;
    target.sizetype = 2;
    target.fixedwidth = 0;
    target.fixedheight = 0;
    target.msaa = (unsigned char)msaa;
    target.eqaamode = eqaa;
    target.resolvable = (unsigned char)resolvable;
    target.textureidx = (unsigned int)textures.Used();
    textures.Grow(texture->Texture());
    internal.InsertSorted(name, target);
    return 0;
}
}

namespace NRadEngine {
int CGRenderTargetManager::CreateDisplaySizeTarget(CSymbol64 name, ETextureFormat format, float width_, float height_, unsigned __int64 arraysize, unsigned int computetarget,
                                        unsigned int msaa, unsigned int resolvable, ERenderTargetBucket bucket, ERenderTargetBucket resolvebucket, EEQAASamples eqaa)
{
    RAD_ASSERT(locked == false);
    const unsigned __int64 twidth = (unsigned __int64)((float)displaywidth * width_);
    const unsigned __int64 theight = (unsigned __int64)((float)displayheight * height_);
    const EMSAAMode msaamode = msaa ? CGRenderConfig::MSAAMode() : eMSAANone;
    const EEQAASamples eqaamode = CGRenderConfig::MSAAEnabled() ? eqaa : eEQAASamples1x;
    SGRTAllocator bucketalloc = rtallocator.BucketAllocator(bucket);
    SGRTAllocator resolvealloc = rtallocator.BucketAllocator(resolvebucket);
    CGRenderTexture *texture = RAD_NEW_IN_(CMemoryContext::System(), CGRenderTexture)();
    RAD_RETURN_ON_ERROR(texture->Initialize(format, twidth, theight, 1, arraysize, name, computetarget, 0, msaamode, eqaamode, resolvable, bucketalloc, resolvealloc));

    STarget target;
    target.target = texture;
    target.width = width_;
    target.height = height_;
    target.writeonly = 0;
    target.depthbuffer = 0;
    target.sizetype = 1;
    target.fixedwidth = 0;
    target.fixedheight = 0;
    target.msaa = (unsigned char)msaa;
    target.eqaamode = eqaa;
    target.resolvable = (unsigned char)resolvable;
    target.textureidx = (unsigned int)textures.Used();
    textures.Grow(texture->Texture());
    internal.InsertSorted(name, target);
    return 0;
}
}

namespace NRadEngine {
int CGRenderTargetManager::CreateFixedSizeTarget(CSymbol64 name, unsigned __int64 width_, unsigned __int64 height_, unsigned __int64 arraysize, ETextureFormat format,
                                                 unsigned int computetarget, unsigned int autogenmips, EMSAAMode msaamode, unsigned int resolvable, ERenderTargetBucket bucket,
                                                 ERenderTargetBucket resolvebucket, EEQAASamples eqaa)
{
    RAD_ASSERT(locked == false);
    SGRTAllocator bucketalloc = rtallocator.BucketAllocator(bucket);
    SGRTAllocator resolvealloc = rtallocator.BucketAllocator(resolvebucket);
    CGRenderTexture *texture = RAD_NEW_IN_(CMemoryContext::System(), CGRenderTexture)();
    RAD_RETURN_ON_ERROR(texture->Initialize(format, width_, height_, 1, arraysize, name, computetarget, autogenmips, msaamode, eqaa, resolvable, bucketalloc, resolvealloc));

    STarget target;
    target.target = texture;
    target.width = 1.0f;
    target.height = 1.0f;
    target.writeonly = 0;
    target.depthbuffer = 0;
    target.sizetype = 0;
    target.fixedwidth = width_;
    target.fixedheight = height_;
    target.fixeddepth = 1;
    target.msaa = 0;
    target.eqaamode = eqaa;
    target.resolvable = (unsigned char)resolvable;
    target.fixedmsaamode = (unsigned char)msaamode;
    target.textureidx = (unsigned int)textures.Used();
    textures.Grow(texture->Texture());
    internal.InsertSorted(name, target);
    return 0;
}
}

namespace NRadEngine {
int CGRenderTargetManager::CreateDepthTarget(CSymbol64 name, ETextureFormat format, float width_, float height_, unsigned __int64 arraysize, unsigned int computetarget, unsigned int msaa,
                                             unsigned int usehtile, unsigned int shadowbuffer, ERenderTargetBucket bucket)
{
    RAD_ASSERT(locked == false);
    const unsigned __int64 dwidth = (unsigned __int64)((float)vptargetwidth * width_);
    const unsigned __int64 dheight = (unsigned __int64)((float)vptargetheight * height_);
    const EMSAAMode msaamode = msaa ? CGRenderConfig::MSAAMode() : eMSAANone;
    SGRTAllocator bucketalloc = rtallocator.BucketAllocator(bucket);
    CGDepthBuffer *buffer = RAD_NEW_IN_(CMemoryContext::System(), CGDepthBuffer)();
    RAD_RETURN_ON_ERROR(buffer->Initialize(format, dwidth, dheight, arraysize, computetarget, usehtile, shadowbuffer, msaamode, bucketalloc, name));

    STarget target;
    target.target = buffer;
    target.width = width_;
    target.height = height_;
    target.writeonly = 0;
    target.depthbuffer = 1;
    target.sizetype = 2;
    target.fixedwidth = 0;
    target.fixedheight = 0;
    target.msaa = (unsigned char)msaa;
    target.usehtile = (unsigned char)usehtile;
    target.textureidx = (unsigned int)textures.Used();
    textures.Grow(buffer->Texture());
    depth.InsertSorted(name, target);
    internal.InsertSorted(name, target);
    if (!buffer->StencilTexture().IsNull()) {
        STarget starget = target;
        starget.depthstencilbuffer = 1;
        starget.textureidx = (unsigned int)textures.Used();
        textures.Grow(buffer->StencilTexture());
        const CSymbol64 stencilname = CSymbol64::Append(name, "_stencil", 1);
        stencil.InsertSorted(stencilname, starget);
        internal.InsertSorted(stencilname, starget);
    }
    return 0;
}
}

namespace NRadEngine {
int CGRenderTargetManager::CreateFixedSizeDepthTarget(CSymbol64 name, unsigned __int64 width_, unsigned __int64 height_, unsigned __int64 arraysize, ETextureFormat format,
                                                      unsigned int computetarget, EMSAAMode msaamode, unsigned int usehtile, unsigned int shadowbuffer, ERenderTargetBucket bucket)
{
    RAD_ASSERT(locked == false);
    SGRTAllocator bucketalloc = rtallocator.BucketAllocator(bucket);
    CGDepthBuffer *buffer = RAD_NEW_IN_(CMemoryContext::System(), CGDepthBuffer)();
    RAD_RETURN_ON_ERROR(buffer->Initialize(format, width_, height_, arraysize, computetarget, usehtile, shadowbuffer, msaamode, bucketalloc, name));

    STarget target;
    target.target = buffer;
    target.width = 1.0f;
    target.height = 1.0f;
    target.writeonly = 0;
    target.depthbuffer = 1;
    target.sizetype = 0;
    target.fixedwidth = width_;
    target.fixedheight = height_;
    target.msaa = 0;
    target.fixedmsaamode = (unsigned char)msaamode;
    target.textureidx = (unsigned int)textures.Used();
    textures.Grow(buffer->Texture());
    depth.InsertSorted(name, target);
    internal.InsertSorted(name, target);
    if (!buffer->StencilTexture().IsNull()) {
        STarget starget = target;
        starget.depthstencilbuffer = 1;
        starget.textureidx = (unsigned int)textures.Used();
        textures.Grow(buffer->StencilTexture());
        const CSymbol64 stencilname = CSymbol64::Append(name, "_stencil", 1);
        stencil.InsertSorted(stencilname, starget);
        internal.InsertSorted(stencilname, starget);
    }
    return 0;
}
}
namespace NRadEngine {
CGRenderTexture *CGRenderTargetManager::FindRenderTexture(CSymbol64 name)
{
    STarget *target = FindReadTarget(name);
    if (!target || target->depthbuffer)
        return 0;
    return static_cast<CGRenderTexture *>(target->target);
}
}
namespace NRadEngine {
const CGRenderTexture *CGRenderTargetManager::FindRenderTexture(CSymbol64 name) const
{
    const STarget *target = FindReadTarget(name);
    if (!target || target->depthbuffer)
        return 0;
    return static_cast<const CGRenderTexture *>(target->target);
}
}
namespace NRadEngine {
CGDepthBuffer *CGRenderTargetManager::FindDepthBuffer(CSymbol64 name)
{
    STarget *target = FindReadTarget(name);
    if (!target || !target->depthbuffer)
        return 0;
    return static_cast<CGDepthBuffer *>(target->target);
}
}
namespace NRadEngine {
const CGDepthBuffer *CGRenderTargetManager::FindDepthBuffer(CSymbol64 name) const
{
    const STarget *target = FindReadTarget(name);
    if (!target || !target->depthbuffer)
        return 0;
    return static_cast<const CGDepthBuffer *>(target->target);
}
}
namespace NRadEngine {
CGRenderTarget *CGRenderTargetManager::FindRenderTarget(CSymbol64 name)
{
    STarget *target = FindReadTarget(name);
    return target ? target->target : 0;
}
}
namespace NRadEngine {
const CGRenderTarget *CGRenderTargetManager::FindRenderTarget(CSymbol64 name) const
{
    const STarget *target = FindReadTarget(name);
    return target ? target->target : 0;
}
}

namespace NRadEngine {
const SGTexture *CGRenderTargetManager::FindStaticTexture(CSymbol64 name)
{
    unsigned __int64 idx;
    if (statictextures.FindKey(name, idx))
        return statictextures.GetValue(idx);
    return 0;
}
}

namespace NRadEngine {
const SGTexture *CGRenderTargetManager::FindStaticTexture(CSymbol64 key) const {
    unsigned __int64 idx;
    if (statictextures.FindKey(key, idx))
        return statictextures.GetValue(idx);
    return 0;
}
}

namespace NRadEngine {
const SGSamplerState *CGRenderTargetManager::FindSampler(CSymbol64 name) const
{
    return GenericFind<const SGSamplerState>(name, &samplers);
}
}
namespace NRadEngine {
const SGTexture *CGRenderTargetManager::FindTexture(CSymbol64 name) {
    STarget *target = FindReadTarget(name);
    if (target) return &textures[target->textureidx];
    return FindStaticTexture(name);
}
}

namespace NRadEngine {
const SGTexture *CGRenderTargetManager::FindTexture(CSymbol64 name) const
{
    const STarget *target = FindReadTarget(name);
    if (target)
        return &textures[target->textureidx];
    else
        return FindStaticTexture(name);
}
}

namespace NRadEngine {
const SGBufferInput *CGRenderTargetManager::FindBuffer(CSymbol64 name)
{
    unsigned __int64 idx = (unsigned __int64)-1;
    if (buffers.FindKey(name, idx))
        return buffers.GetValue(idx);
    return 0;
}
}

namespace NRadEngine {
const SGBufferInput *CGRenderTargetManager::FindBuffer(CSymbol64 key) const {
    unsigned __int64 idx;
    if (buffers.FindKey(key, idx))
        return buffers.GetValue(idx);
    return 0;
}
}

namespace NRadEngine {
CGSystemSurface *CGRenderTargetManager::GetCaptureSurface(CSymbol64 surface)
{
    const STarget *target = FindTarget(surface);
    if (!target)
        return 0;
    const ETextureFormat format = target->target->Format();
    const unsigned __int64 width = target->target->Width();
    const unsigned __int64 height = target->target->Height();
    const unsigned __int64 numcaptargets = capturetargets.Used();
    CGSystemSurface *dstsurface = 0;
    for (unsigned __int64 i = 0; i < numcaptargets; ++i) {
        SCaptureTarget &capture = capturetargets[i];
        if (capture.inuse)
            continue;
        CGSystemSurface *syssurface = capture.surface;
        if (syssurface->Width() == width && syssurface->Height() == height && syssurface->Format() == format) {
            capture.inuse = 1;
            dstsurface = syssurface;
            break;
        }
    }
    if (!dstsurface) {
        dstsurface = RAD_NEW_IN_(CMemoryContext::System(), CGSystemSurface)();
        if (OutputError(dstsurface->Initialize(width, height, format, eTileLinear, "Capture surface"), NWriteLog::eError)) {
            RAD_DELETE_IN_(CMemoryContext::System(), dstsurface);
            return 0;
        }
        SCaptureTarget newcaptarget;
        newcaptarget.surface = dstsurface;
        newcaptarget.inuse = 1;
        capturetargets.Grow(newcaptarget);
    }
    return dstsurface;
}
}

namespace NRadEngine {
unsigned int CGRenderTargetManager::BeginCapture(SGThreadContext &context, CSymbol64 surface, CGSystemSurface *syssurface) const
{
    const STarget *target = FindTarget(surface);
    if (!target)
        return 0;
    syssurface->Copy(context, target->target);
    return 1;
}
}

namespace NRadEngine {
unsigned int CGRenderTargetManager::FinishCapture(CStream &stream, CGSystemSurface *syssurface, ECaptureFormat filetype) const
{
    if (filetype == eCaptureFormatBmp)
        return syssurface->SaveBitmap(stream);
    if (filetype == eCaptureFormatRaw)
        return syssurface->SaveRaw(stream);
    if (filetype == eCaptureFormatExr)
        return syssurface->SaveExr(stream);
    if (filetype == eCaptureFormatTga)
        return syssurface->SaveTga(stream);
    if (filetype == eCaptureFormatPng)
        return syssurface->SavePng(stream);
    return 0;
}
}

namespace NRadEngine {
unsigned int CGRenderTargetManager::GetCapturePath(CFixedStringT<512> &path, CSymbol64 surface, unsigned int usenewcapturepath) const {
    const STarget *target = FindTarget(surface);
    if (!target) return 0;
    const CGRenderTarget *rt = target->target;
    if (usenewcapturepath) {
        const char *pixeltype;
        switch (rt->Format()) {
        case eR16G16B16A16eFLOAT: pixeltype = "RGBA_F16"; break;
        case eR32G32B32A32eFLOAT: pixeltype = "RGBA_F32"; break;
        case eB8G8R8A8eUNORM:
        case eB8G8R8A8eSRGB: pixeltype = "BGRA_U8"; break;
        case eR8G8B8A8eUNORM:
        case eR8G8B8A8eSRGB: pixeltype = "RGBA_U8"; break;
        case eR8eUNORM: pixeltype = "R_U8"; break;
        case eR16G16eFLOAT: pixeltype = "RG_F16"; break;
        case eR10G10B10A2eUNORM: pixeltype = "RGBA_U10U10U10U2"; break;
        case eR11G11B10eFLOAT: pixeltype = "RGB_F11F11F10"; break;
        default: return 0;
        }
        path.SPrintF("%s.%s.%ux%u", path.Ascii(), pixeltype, (unsigned int)rt->Width(), (unsigned int)rt->Height());
    } else {
        const char *pixeltype;
        const char *pixelformat;
        switch (rt->Format()) {
        case eR16G16B16A16eFLOAT: pixeltype = "float.16"; pixelformat = "abgr"; break;
        case eB8G8R8A8eUNORM:
        case eB8G8R8A8eSRGB: pixeltype = "char.8"; pixelformat = "argb"; break;
        case eR8G8B8A8eUNORM:
        case eR8G8B8A8eSRGB: pixeltype = "char.8"; pixelformat = "abgr"; break;
        default: return 0;
        }
        path.SPrintF("%s.%s.%ux%u.%s.%s", path.Ascii(), pixeltype, (unsigned int)rt->Width(), (unsigned int)rt->Height(), pixelformat, "rgba");
    }
    return 1;
}
}

namespace NRadEngine {
void CGRenderTargetManager::AllCapturesFinished()
{
    const unsigned __int64 used = capturetargets.Used();
    for (unsigned __int64 i = 0; i < used; ++i)
        capturetargets[i].inuse = 0;
}
}

namespace NRadEngine {
unsigned int CGRenderTargetManager::GetTargetInfo(CSymbol64 surface, unsigned int &width, unsigned int &height, unsigned int &bpp, unsigned int &fmt) const {
    const STarget *target = FindTarget(surface);
    if (!target) return 0;
    width = (unsigned int)target->target->width;
    height = (unsigned int)target->target->height;
    fmt = target->target->Format();
    bpp = (unsigned int)CGSurfaceManager::GetTextureFormatSize(target->target->Format());
    return 1;
}
}

namespace NRadEngine {
void CGRenderTargetManager::SwapLowResDepth()
{
    curlowresdepth = 1 - curlowresdepth;
    UpdateAlias(curlowresdepth ? kLowResDepth1 : kLowResDepth0, kLowResDepth);
}
}
