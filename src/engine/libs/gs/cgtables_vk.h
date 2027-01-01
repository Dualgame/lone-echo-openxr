#pragma once
// cgtables_vk.h - the formats of the engine in Vulkan, and the way from a handle to its object. As cgtables_win7.h for D3D11
#include "../../../../port/vk/leq_vk_objects.h"
#include "gs/cgsurfacemanager.h"
#include "gs/gstypes_win7.h"

namespace NRadEngine {
static const VkFormat kVkFormat[] = {  // by ETextureFormat
    VK_FORMAT_R8_UNORM, VK_FORMAT_R8_SNORM, VK_FORMAT_R8_UINT, VK_FORMAT_R8_SINT, VK_FORMAT_R8_UNORM /* A8 */, VK_FORMAT_R8G8_UNORM, VK_FORMAT_R8G8_SNORM, VK_FORMAT_R8G8_UINT,
    VK_FORMAT_R8G8_SINT, VK_FORMAT_R8G8B8A8_UNORM, VK_FORMAT_R8G8B8A8_SNORM, VK_FORMAT_R8G8B8A8_UINT, VK_FORMAT_R8G8B8A8_SINT, VK_FORMAT_R8G8B8A8_SRGB, VK_FORMAT_B8G8R8A8_UNORM,
    VK_FORMAT_B8G8R8A8_SRGB, VK_FORMAT_B8G8R8A8_UNORM /* X8 */, VK_FORMAT_B8G8R8A8_SRGB /* X8 */, VK_FORMAT_R16_UNORM, VK_FORMAT_R16_SNORM, VK_FORMAT_R16_UINT, VK_FORMAT_R16_SINT,
    VK_FORMAT_R16_SFLOAT, VK_FORMAT_R16G16_UNORM, VK_FORMAT_R16G16_SNORM, VK_FORMAT_R16G16_UINT, VK_FORMAT_R16G16_SINT, VK_FORMAT_R16G16_SFLOAT, VK_FORMAT_R16G16B16A16_UNORM,
    VK_FORMAT_R16G16B16A16_SNORM, VK_FORMAT_R16G16B16A16_UINT, VK_FORMAT_R16G16B16A16_SINT, VK_FORMAT_R16G16B16A16_SFLOAT, VK_FORMAT_R32_UINT, VK_FORMAT_R32_SINT, VK_FORMAT_R32_SFLOAT,
    VK_FORMAT_R32G32_UINT, VK_FORMAT_R32G32_SINT, VK_FORMAT_R32G32_SFLOAT, VK_FORMAT_R32G32B32_UINT, VK_FORMAT_R32G32B32_SINT, VK_FORMAT_R32G32B32_SFLOAT, VK_FORMAT_R32G32B32A32_UINT,
    VK_FORMAT_R32G32B32A32_SINT, VK_FORMAT_R32G32B32A32_SFLOAT, VK_FORMAT_A2B10G10R10_UNORM_PACK32, VK_FORMAT_A2B10G10R10_UINT_PACK32, VK_FORMAT_B10G11R11_UFLOAT_PACK32,
    VK_FORMAT_E5B9G9R9_UFLOAT_PACK32, VK_FORMAT_BC1_RGBA_UNORM_BLOCK, VK_FORMAT_BC1_RGBA_SRGB_BLOCK, VK_FORMAT_BC2_UNORM_BLOCK, VK_FORMAT_BC2_SRGB_BLOCK, VK_FORMAT_BC3_UNORM_BLOCK,
    VK_FORMAT_BC3_SRGB_BLOCK, VK_FORMAT_BC4_UNORM_BLOCK, VK_FORMAT_BC4_SNORM_BLOCK, VK_FORMAT_BC5_UNORM_BLOCK, VK_FORMAT_BC5_SNORM_BLOCK, VK_FORMAT_BC6H_UFLOAT_BLOCK,
    VK_FORMAT_BC6H_SFLOAT_BLOCK, VK_FORMAT_BC7_UNORM_BLOCK, VK_FORMAT_BC7_SRGB_BLOCK, VK_FORMAT_D16_UNORM, VK_FORMAT_D24_UNORM_S8_UINT, VK_FORMAT_D32_SFLOAT, VK_FORMAT_D32_SFLOAT_S8_UINT,
};
static_assert(sizeof(kVkFormat) / sizeof(kVkFormat[0]) == kNumTextureFormats, "one Vulkan format for each of the engine");

inline NLeqVk::SBuffer *Object(const SGBuffer &h) { return reinterpret_cast<NLeqVk::SBuffer *>(h.data); }
inline NLeqVk::SView *Object(const SGShaderInput &h) { return reinterpret_cast<NLeqVk::SView *>(h.data); }
inline NLeqVk::SView *Object(const SGTextureData &h) { return reinterpret_cast<NLeqVk::SView *>(h.texture.data); }
inline NLeqVk::SView *Object(const SGBufferOutput &h) { return reinterpret_cast<NLeqVk::SView *>(h.data); }
inline NLeqVk::SView *Object(const SGTextureOutput &h) { return reinterpret_cast<NLeqVk::SView *>(h.data); }
inline NLeqVk::SView *Object(const SGRenderTarget &h) { return reinterpret_cast<NLeqVk::SView *>(h.data); }
inline NLeqVk::SView *Object(const SGDepthTargetData &h) { return reinterpret_cast<NLeqVk::SView *>(h.data); }
template <class T, class O> T *Handle(O *object) { return reinterpret_cast<T *>(object); }
}
