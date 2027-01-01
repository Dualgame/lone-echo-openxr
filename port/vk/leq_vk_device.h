#pragma once
// Native Vulkan renderer: device, binding layouts and pipelines
#include <map>
#include <mutex>
#include "leq_vk_shader.h"

namespace NLeqVk {

struct SDevice {
    VkInstance instance = VK_NULL_HANDLE;
    VkPhysicalDevice physical = VK_NULL_HANDLE;
    VkDevice device = VK_NULL_HANDLE;
    VkQueue queue = VK_NULL_HANDLE;
    uint32_t family = 0;
    VkPhysicalDeviceProperties properties = {};
};

// What the renderer cannot do without. False and a list of names if the driver lacks something.
struct SFeatures {
    VkPhysicalDeviceFeatures2 core = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};
    VkPhysicalDeviceVulkan11Features v11 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES};
    VkPhysicalDeviceVulkan12Features v12 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES};
    VkPhysicalDeviceVulkan13Features v13 = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES};
    VkPhysicalDeviceRobustness2FeaturesEXT robust = {VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ROBUSTNESS_2_FEATURES_EXT};
    bool Choose(VkPhysicalDevice physical, std::string &missing);
    bool Covers(const SShader &shader, std::string &missing) const;  // every capability of the shader is switched on
};
const std::vector<const char *> &DeviceExtensions();

bool CreateDevice(SDevice &d, std::string &error);  // without OpenXR, for tests; the game gets its device from xrCreateVulkanDeviceKHR
void DestroyDevice(SDevice &d);

// What a pipeline is made for. A pipeline costs 110 ms, so as much as Vulkan 1.3 allows is set while drawing instead: viewport, scissor, topology (within its kind), strides, cull
// mode, front face, depth bias, stencil, blend constants, and depth test, write and compare unless CPipelines::dynamicDepth is off.
// The front face of the engine is counter-clockwise in every state (cgstatecache_win7.cpp), with a viewport of negative height.
struct SGraphicsState {
    VkFormat color[8] = {}, depth = VK_FORMAT_UNDEFINED;
    VkPipelineColorBlendAttachmentState blend[8] = {};
    VkVertexInputAttributeDescription attributes[16] = {};
    uint32_t strides[4] = {}, instanced = 0, colors = 0, attributeCount = 0, viewMask = 0, patch = 0;
    VkPrimitiveTopology topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    VkCullModeFlags cull = VK_CULL_MODE_NONE;
    VkFrontFace front = VK_FRONT_FACE_COUNTER_CLOCKWISE;
    VkSampleCountFlagBits samples = VK_SAMPLE_COUNT_1_BIT;
    VkBool32 depthTest = VK_FALSE, depthWrite = VK_FALSE, stencilTest = VK_FALSE, depthClamp = VK_FALSE, depthBias = VK_FALSE;
    VkCompareOp compare = VK_COMPARE_OP_LESS_OR_EQUAL;
    VkStencilOpState stencilFront = {}, stencilBack = {};
};

class CPipelines {
    const SDevice &d;
    std::mutex lock;
    std::map<std::vector<uint32_t>, VkDescriptorSetLayout> sets;
    std::map<std::vector<VkDescriptorSetLayout>, VkPipelineLayout> layouts;
    VkPipelineCache cache = VK_NULL_HANDLE;
    VkDescriptorSetLayout Set(const SShader *const *shaders, size_t count, uint32_t set);

public:
    bool dynamicDepth = true;  // to measure: does the driver keep its early depth test with it?
    explicit CPipelines(const SDevice &device, const std::vector<char> &saved = {});  // saved: from Save() of an earlier run; the driver refuses one that is not its own
    std::vector<char> Save() const;
    ~CPipelines();
    VkPipelineLayout Layout(const SShader *const *shaders, size_t count);  // equal layouts are one object: the sets stay bound across pipelines
    VkDescriptorSetLayout SetLayout(const SShader *const *shaders, size_t count, uint32_t set) {
        std::lock_guard<std::mutex> hold(lock);
        return Set(shaders, count, set);
    }
    VkResult Graphics(const SShader *const *shaders, size_t count, const SGraphicsState &s, VkPipeline *out);
    VkResult Compute(const SShader &shader, VkPipeline *out);
    size_t SetLayouts() const { return sets.size(); }
    size_t PipelineLayouts() const { return layouts.size(); }
};
}
