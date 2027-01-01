// cgtextureresource_vk.cpp - the textures of the packages (DDS in memory) for the native Vulkan renderer; takes the place of cgtextureresource_win7.cpp.
#ifdef LEQ_ANDROID
#include "leq_win.h"
#endif
#include "gs/leq_backend.h"
#include "engine/libs/gs/cgtextureresource.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/gs/cgtables_vk.h"
#include <d3d11.h>
#include "engine/libs/gs/cgtables_win7.h"
#include "engine/libs/numerics/cmath.h"
#ifdef LEQ_ANDROID
#include "leq_font.h"
#endif
#include <string.h>

namespace NRadEngine {
using namespace NLeqVk;
unsigned __int64 ActiveLanguage();  // ctranslatetext.cpp

static VkFormat FromDxgi(unsigned int dxgi)
{
    for (unsigned int i = 0; i < kNumTextureFormats; ++i)
        if (kTextureFmt[i] == dxgi)
            return kVkFormat[i];
    return VK_FORMAT_UNDEFINED;
}

// The old headers without a DXGI format
static VkFormat FromPixelFormat(const uint32_t *pf)  // size, flags, fourCC, bits, masks of r, g, b, a
{
    static const struct { char name[5]; VkFormat format; } kNames[] = {
        {"DXT1", VK_FORMAT_BC1_RGBA_UNORM_BLOCK}, {"DXT2", VK_FORMAT_BC2_UNORM_BLOCK}, {"DXT3", VK_FORMAT_BC2_UNORM_BLOCK}, {"DXT4", VK_FORMAT_BC3_UNORM_BLOCK}, {"DXT5", VK_FORMAT_BC3_UNORM_BLOCK},
        {"ATI1", VK_FORMAT_BC4_UNORM_BLOCK}, {"BC4U", VK_FORMAT_BC4_UNORM_BLOCK}, {"BC4S", VK_FORMAT_BC4_SNORM_BLOCK}, {"ATI2", VK_FORMAT_BC5_UNORM_BLOCK}, {"BC5U", VK_FORMAT_BC5_UNORM_BLOCK},
        {"BC5S", VK_FORMAT_BC5_SNORM_BLOCK}};
    if (pf[1] & 4) {
        for (const auto &n : kNames)
            if (!memcmp(&pf[2], n.name, 4))
                return n.format;
        switch (pf[2]) {  // numbers of D3DFMT
        case 36: return VK_FORMAT_R16G16B16A16_UNORM;
        case 110: return VK_FORMAT_R16G16B16A16_SNORM;
        case 111: return VK_FORMAT_R16_SFLOAT;
        case 112: return VK_FORMAT_R16G16_SFLOAT;
        case 113: return VK_FORMAT_R16G16B16A16_SFLOAT;
        case 114: return VK_FORMAT_R32_SFLOAT;
        case 115: return VK_FORMAT_R32G32_SFLOAT;
        case 116: return VK_FORMAT_R32G32B32A32_SFLOAT;
        }
        return VK_FORMAT_UNDEFINED;
    }
    if (pf[3] == 32)
        return pf[4] == 0xff ? VK_FORMAT_R8G8B8A8_UNORM : pf[4] == 0xff0000 ? VK_FORMAT_B8G8R8A8_UNORM : pf[4] == 0xffff ? VK_FORMAT_R16G16_UNORM : VK_FORMAT_A2B10G10R10_UNORM_PACK32;
    return pf[3] == 8 ? VK_FORMAT_R8_UNORM : pf[3] == 16 ? (pf[7] ? VK_FORMAT_R8G8_UNORM : VK_FORMAT_R16_UNORM) : VK_FORMAT_UNDEFINED;
}

int LEQ_FORK(CreateDeviceResource)(SDeviceTextureReplaceDesc *desc)
{
    const uint32_t *h = (const uint32_t *)desc->gpuaddr;  // magic, then the header: [3] height, [4] width, [6] depth, [7] mips, [19] pixel format, [28] caps2
    SImageInit init = {};
    init.layers = 1;
    const void *data = h;
    unsigned __int64 size = 4;
    bool array = desc->createasarray;
#ifdef LEQ_ANDROID
    const unsigned __int64 language = ::NLeq::FontSheetLanguage((unsigned __int64)(__int64)desc->name);
    static const unsigned int clear = 0;
    if (language && language != ActiveLanguage())  // the letters of a language that nobody reads now
        init.format = VK_FORMAT_B8G8R8A8_UNORM, init.width = init.height = init.depth = init.mips = 1, data = &clear;
    else
#endif
    if (desc->memsize >= 128 && h[0] == 0x20534444) {
        const bool dx10 = (h[20] & 4) && !memcmp(&h[21], "DX10", 4);  // then: format, dimension, misc, array size, misc2
        init.format = dx10 ? FromDxgi(h[32]) : FromPixelFormat(&h[19]);
        init.width = h[4], init.height = h[3], init.mips = CMath::Max(h[7], 1u);
        init.volume = (h[28] & 0x200000) || (dx10 && h[33] == 4);  // also with one slice: the shader reads a volume
        init.depth = init.volume ? CMath::Max(h[6], 1u) : 1;
        init.cube = dx10 ? (h[34] & 4) != 0 : (h[28] & 0x200) != 0;
        init.layers = (dx10 && !init.volume ? CMath::Max(h[35], 1u) : 1) * (init.cube ? 6 : 1);
        const unsigned int start = dx10 ? 148 : 128;
        data = desc->gpuaddr + start, size = desc->memsize - start;
        array |= dx10 && h[35] > 1 && !init.volume;
    }
    SImage *image = init.format ? CreateImage(init) : nullptr;
    if (!image)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgtextureresource_win7.cpp", 52, RAD_SYM("RAD:CODE ERROR"),
                                          "Error creating a texture from memory for resource '%s' (0x%X)", desc->name.String(), init.format);
    Upload(image, data, size);
    const VkImageViewType type = init.volume ? VK_IMAGE_VIEW_TYPE_3D
                                 : init.cube && !desc->createasarray ? (init.layers > 6 ? VK_IMAGE_VIEW_TYPE_CUBE_ARRAY : VK_IMAGE_VIEW_TYPE_CUBE)
                                                                     : (array ? VK_IMAGE_VIEW_TYPE_2D_ARRAY : VK_IMAGE_VIEW_TYPE_2D);
    desc->native.texture.data = Handle<ID3D11ShaderResourceView>(ViewImage(image, type, init.format, VK_IMAGE_ASPECT_COLOR_BIT, 0, init.layers, init.mips));
    Release(image);
    return 0;
}
}
