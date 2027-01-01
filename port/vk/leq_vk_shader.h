#pragma once
// Native Vulkan renderer, shader stage: the DXBC of the game becomes SPIR-V with a binding layout of our own. No DXVK; the compiler is dxbc-spirv (MIT)
#include <stddef.h>
#include <stdint.h>
#include <string>
#include <vector>
#include <vulkan/vulkan_core.h>

namespace NLeqVk {

// Set = stage, binding = kind of register + number. A set thus belongs to one stage, and the set of a vertex shader stays bound when only the pixel shader changes.
enum : uint32_t { kSetVertex = 0, kSetCompute = 0, kSetPixel = 1, kSetHull = 2, kSetDomain = 3, kSets = 4 };
enum : uint32_t { kBindConstants = 0 /* b0-b15 */, kBindSampler = 16 /* s0-s15 */, kBindView = 32 /* t0-t127 */, kBindUav = 160 /* u0-u63 */, kBindCounter = 224 /* of u0-u63 */, kBindEnd = 288 };

struct SBinding {
    uint32_t set, binding, count;
    VkDescriptorType type;
    bool written;  // a view that the shader writes: needs a barrier behind it
    bool many;     // an image with several samples a pixel
};

struct SShader {
    VkShaderStageFlagBits stage = VK_SHADER_STAGE_VERTEX_BIT;
    std::vector<uint32_t> spirv;
    std::vector<SBinding> bindings;  // sorted by set and binding
    uint32_t inputs = 0, outputs = 0;  // locations 0 to 31. Vertex shader: the attributes; pixel shader: the targets
    uint8_t inputType[32] = {};        // 0 float, 1 signed, 2 unsigned: vertex attributes
    std::vector<uint32_t> capabilities;  // of SPIR-V: each needs its device feature, SFeatures::Covers
    bool instance = false, clip = false, depth = false;  // reads the instance number (both eyes), writes clip distances, writes depth
};

// many: for targets with several samples a pixel (MSAA, PC only); else such inputs become plain images, SingleSample.
// Safe to call from several threads. metres: far end of the light grid (leq_vk_slices.h), 0 as on the PC
bool Convert(const void *dxbc, size_t size, float metres, SShader &out, std::string &error, bool many = false);  // with dxbc-spirv; not in the PC exe
bool Translate(const void *dxbc, size_t size, float metres, SShader &out, std::string &error);  // out of shaders.leqspv (leq_vk_shaderfile.h); what is not in it, or without that file: Convert
}
