#pragma once
// Native Vulkan renderer: states, samplers, shaders and vertex layouts behind the handles of the engine. Made once and kept: there are some hundred
#include <atomic>
#include <memory>
#include <mutex>
#include <vector>
#include "leq_vk_shader.h"

namespace NLeqVk {

struct SRaster {
    VkCullModeFlags cull = VK_CULL_MODE_BACK_BIT;
    bool wireframe = false, clamp = false;  // clamp: depth outside of near and far is kept
    float bias = 0;
};
struct SDepth {
    VkBool32 test = VK_TRUE, write = VK_TRUE, stencil = VK_FALSE;
    VkCompareOp compare = VK_COMPARE_OP_LESS;
    VkStencilOpState front = {}, back = {};
};
struct SBlend {
    VkPipelineColorBlendAttachmentState targets[8] = {};
    bool alphaToCoverage = false;
};
struct SSampler {
    VkSampler sampler = VK_NULL_HANDLE;
};
struct SLayout {
    VkVertexInputAttributeDescription attributes[16] = {};
    uint32_t count = 0, instanced = 0;  // instanced: a bit for each stream
};

struct SProgram {
    std::vector<char> dxbc;
    const SShader *Get();  // translated at the first use (21 ms), then the same. Null: the shader cannot be translated, once in the log
    const SShader *Dual();  // the second colour of this pixel shader goes into the blending of the first target (glass), not into a target of its own. One thread
    const SShader *Many();  // reads images with several samples a pixel; null: there is no such form of it, or it is the same. Only from shaders.leqspv. One thread

private:
    std::mutex once;  // not std::call_once: its exception code is not in the libraries of the PC link
    std::atomic<bool> tried{false};
    std::unique_ptr<SShader> shader, dual, many;
    bool askedMany = false;
};
SProgram *CreateProgram(const void *dxbc, size_t size);

// The register of an input of a shader, by its name: that is its location in SPIR-V. -1: the shader does not read it
int InputRegister(const void *dxbc, size_t size, const char *semantic, uint32_t index);
VkSampler CreateSampler(const VkSamplerCreateInfo &info);
}
