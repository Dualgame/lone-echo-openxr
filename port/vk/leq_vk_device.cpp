#include "leq_vk_device.h"

#include <string.h>
#include <vulkan/vulkan.h>

namespace NLeqVk {

const std::vector<const char *> &DeviceExtensions() {
    static const std::vector<const char *> names = {VK_EXT_ROBUSTNESS_2_EXTENSION_NAME, VK_EXT_LOAD_STORE_OP_NONE_EXTENSION_NAME
#ifdef _WIN32
        , VK_KHR_SWAPCHAIN_EXTENSION_NAME  // the window
#endif
    };
    return names;
}

bool SFeatures::Choose(VkPhysicalDevice physical, std::string &missing) {
    SFeatures have;
    have.core.pNext = &have.v11, have.v11.pNext = &have.v12, have.v12.pNext = &have.v13, have.v13.pNext = &have.robust;
    vkGetPhysicalDeviceFeatures2(physical, &have.core);
#define LEQ_NEED(part, name)          \
    if (have.part.name)               \
        part.name = VK_TRUE;          \
    else                              \
        missing += " " #name;
    // Bounds checks: never without them. Shaders of the game read past the end of buffers, and an unchecked read took the headset off USB
    LEQ_NEED(robust, robustBufferAccess2) LEQ_NEED(robust, nullDescriptor) LEQ_NEED(core.features, robustBufferAccess)
    LEQ_NEED(core.features, textureCompressionBC) LEQ_NEED(core.features, shaderClipDistance) LEQ_NEED(core.features, independentBlend) LEQ_NEED(core.features, imageCubeArray)
    LEQ_NEED(core.features, tessellationShader) LEQ_NEED(core.features, samplerAnisotropy) LEQ_NEED(core.features, depthClamp) LEQ_NEED(core.features, depthBiasClamp)
    LEQ_NEED(core.features, vertexPipelineStoresAndAtomics) LEQ_NEED(core.features, fragmentStoresAndAtomics) LEQ_NEED(core.features, shaderStorageImageWriteWithoutFormat) LEQ_NEED(core.features, shaderStorageImageReadWithoutFormat)
    LEQ_NEED(core.features, dualSrcBlend) LEQ_NEED(core.features, shaderImageGatherExtended) LEQ_NEED(core.features, drawIndirectFirstInstance) LEQ_NEED(core.features, fullDrawIndexUint32) LEQ_NEED(core.features, sampleRateShading)
    LEQ_NEED(v11, multiview) LEQ_NEED(v11, shaderDrawParameters)
    LEQ_NEED(v12, scalarBlockLayout) LEQ_NEED(v12, uniformBufferStandardLayout) LEQ_NEED(v12, vulkanMemoryModel) LEQ_NEED(v12, timelineSemaphore) LEQ_NEED(v12, hostQueryReset)
    LEQ_NEED(v12, separateDepthStencilLayouts)
    LEQ_NEED(v13, dynamicRendering) LEQ_NEED(v13, synchronization2) LEQ_NEED(v13, maintenance4) LEQ_NEED(v13, shaderDemoteToHelperInvocation) LEQ_NEED(v13, shaderZeroInitializeWorkgroupMemory)
#undef LEQ_NEED
    // Used where present
    robust.robustImageAccess2 = have.robust.robustImageAccess2;
    core.features.multiDrawIndirect = have.core.features.multiDrawIndirect;
    core.features.shaderCullDistance = have.core.features.shaderCullDistance;
    v12.shaderFloat16 = have.v12.shaderFloat16;
    v12.vulkanMemoryModelDeviceScope = have.v12.vulkanMemoryModelDeviceScope;
    core.pNext = &v11, v11.pNext = &v12, v12.pNext = &v13, v13.pNext = &robust, robust.pNext = nullptr;
    return missing.empty();
}

bool SFeatures::Covers(const SShader &shader, std::string &missing) const {
    const VkPhysicalDeviceFeatures &f = core.features;
    for (uint32_t c : shader.capabilities) {
        VkBool32 on = VK_FALSE;
        switch (c) {
        case 0: case 1: case 40: case 43: case 44: case 46: case 47: case 49: case 50: on = VK_TRUE; break;  // Matrix, Shader, InputAttachment and the image kinds of every device
        case 3: on = f.tessellationShader; break;
        case 9: case 22: on = c == 9 ? v12.shaderFloat16 : f.shaderInt16; break;
        case 25: on = f.shaderImageGatherExtended; break;
        case 32: on = f.shaderClipDistance; break;
        case 33: on = f.shaderCullDistance; break;
        case 34: case 45: on = f.imageCubeArray; break;
        case 35: on = f.sampleRateShading; break;
        case 55: on = f.shaderStorageImageReadWithoutFormat; break;
        case 56: on = f.shaderStorageImageWriteWithoutFormat; break;
        case 51: case 52: on = c == 51 ? VK_TRUE : f.sampleRateShading; break;
        case 4427: on = v11.shaderDrawParameters; break;
        case 4439: on = v11.multiview; break;
        case 5345: on = v12.vulkanMemoryModel; break;
        case 5346: on = v12.vulkanMemoryModelDeviceScope; break;
        case 5379: on = v13.shaderDemoteToHelperInvocation; break;
        case 4464: case 4465: case 4466: case 4467: case 4468: on = VK_TRUE; break;  // float controls: a property, checked on the headset
        }
        if (!on)
            missing += " capability" + std::to_string(c);
    }
    return missing.empty();
}

bool CreateDevice(SDevice &d, std::string &error) {
    VkApplicationInfo ai = {VK_STRUCTURE_TYPE_APPLICATION_INFO, nullptr, "loneecho", 1, "rad14", 1, VK_API_VERSION_1_3};
    VkInstanceCreateInfo ii = {VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO, nullptr, 0, &ai};
#ifdef _WIN32  // for the window
    static const char *const kExtensions[] = {"VK_KHR_surface", "VK_KHR_win32_surface"};
    ii.enabledExtensionCount = 2, ii.ppEnabledExtensionNames = kExtensions;
#endif
    VkPhysicalDevice all[8];
    uint32_t n = 8;
    if (vkCreateInstance(&ii, nullptr, &d.instance) || vkEnumeratePhysicalDevices(d.instance, &n, all) < 0 || !n)
        return error = "no Vulkan device", false;
    d.physical = all[0];
    for (uint32_t i = n; i-- > 0;) {  // the first card of its own, else the first of all
        VkPhysicalDeviceProperties p;
        vkGetPhysicalDeviceProperties(all[i], &p);
        if (p.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU)
            d.physical = all[i];
    }
    vkGetPhysicalDeviceProperties(d.physical, &d.properties);
    VkQueueFamilyProperties families[8];
    n = 8;
    vkGetPhysicalDeviceQueueFamilyProperties(d.physical, &n, families);
    for (d.family = 0; d.family < n && (families[d.family].queueFlags & 3) != 3;)
        ++d.family;
    SFeatures f;
    if (!f.Choose(d.physical, error))
        return error = "the driver lacks" + error, false;
    const float priority = 1;
    VkDeviceQueueCreateInfo q = {VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO, nullptr, 0, d.family, 1, &priority};
    VkDeviceCreateInfo di = {VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO, &f.core, 0, 1, &q, 0, nullptr, (uint32_t)DeviceExtensions().size(), DeviceExtensions().data()};
    if (const VkResult r = vkCreateDevice(d.physical, &di, nullptr, &d.device))
        return error = "vkCreateDevice " + std::to_string(r), false;
    vkGetDeviceQueue(d.device, d.family, 0, &d.queue);
    return true;
}

void DestroyDevice(SDevice &d) {
    if (d.device)
        vkDestroyDevice(d.device, nullptr);
    if (d.instance)
        vkDestroyInstance(d.instance, nullptr);
    d = SDevice();
}

std::vector<char> CPipelines::Save() const {
    size_t size = 0;
    vkGetPipelineCacheData(d.device, cache, &size, nullptr);
    std::vector<char> data(size);
    if (vkGetPipelineCacheData(d.device, cache, &size, data.data()))
        size = 0;
    data.resize(size);
    return data;
}

CPipelines::CPipelines(const SDevice &device, const std::vector<char> &saved) : d(device) {
    VkPipelineCacheCreateInfo ci = {VK_STRUCTURE_TYPE_PIPELINE_CACHE_CREATE_INFO, nullptr, 0, saved.size(), saved.data()};
    vkCreatePipelineCache(d.device, &ci, nullptr, &cache);
}

CPipelines::~CPipelines() {
    for (auto &l : layouts) vkDestroyPipelineLayout(d.device, l.second, nullptr);
    for (auto &s : sets) vkDestroyDescriptorSetLayout(d.device, s.second, nullptr);
    vkDestroyPipelineCache(d.device, cache, nullptr);
}

VkDescriptorSetLayout CPipelines::Set(const SShader *const *shaders, size_t count, uint32_t set) {
    std::vector<VkDescriptorSetLayoutBinding> bindings;
    std::vector<uint32_t> key;
    for (size_t i = 0; i < count; ++i)
        for (const SBinding &b : shaders[i]->bindings)
            if (b.set == set) {
                bindings.push_back({b.binding, b.type, b.count, (VkShaderStageFlags)shaders[i]->stage, nullptr});
                key.insert(key.end(), {b.binding, (uint32_t)b.type, b.count, (uint32_t)shaders[i]->stage});
            }
    auto found = sets.find(key);
    if (found != sets.end())
        return found->second;
    VkDescriptorSetLayoutCreateInfo ci = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO, nullptr, 0, (uint32_t)bindings.size(), bindings.data()};
    VkDescriptorSetLayout l = VK_NULL_HANDLE;
    vkCreateDescriptorSetLayout(d.device, &ci, nullptr, &l);
    return sets[key] = l;
}

VkPipelineLayout CPipelines::Layout(const SShader *const *shaders, size_t count) {
    std::lock_guard<std::mutex> hold(lock);
    uint32_t used = 1;
    for (size_t i = 0; i < count; ++i)
        for (const SBinding &b : shaders[i]->bindings)
            used = b.set + 1 > used ? b.set + 1 : used;
    std::vector<VkDescriptorSetLayout> key;
    for (uint32_t s = 0; s < used; ++s)
        key.push_back(Set(shaders, count, s));
    auto found = layouts.find(key);
    if (found != layouts.end())
        return found->second;
    VkPipelineLayoutCreateInfo ci = {VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO, nullptr, 0, (uint32_t)key.size(), key.data()};
    VkPipelineLayout l = VK_NULL_HANDLE;
    vkCreatePipelineLayout(d.device, &ci, nullptr, &l);
    return layouts[key] = l;
}

static VkResult Module(VkDevice device, const SShader &s, VkPipelineShaderStageCreateInfo &stage) {
    VkShaderModuleCreateInfo mi = {VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO, nullptr, 0, s.spirv.size() * 4, s.spirv.data()};
    stage = {VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO, nullptr, 0, s.stage, VK_NULL_HANDLE, "main"};
    return vkCreateShaderModule(device, &mi, nullptr, &stage.module);
}

VkResult CPipelines::Compute(const SShader &shader, VkPipeline *out) {
    const SShader *one = &shader;
    VkComputePipelineCreateInfo ci = {VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO};
    ci.layout = Layout(&one, 1);
    VkResult r = Module(d.device, shader, ci.stage);
    if (!r)
        r = vkCreateComputePipelines(d.device, cache, 1, &ci, nullptr, out);
    vkDestroyShaderModule(d.device, ci.stage.module, nullptr);
    return r;
}

VkResult CPipelines::Graphics(const SShader *const *shaders, size_t count, const SGraphicsState &s, VkPipeline *out) {
    VkPipelineShaderStageCreateInfo stages[4] = {};
    VkResult r = count > 4 ? VK_ERROR_UNKNOWN : VK_SUCCESS;
    for (size_t i = 0; i < count && !r; ++i)
        r = Module(d.device, *shaders[i], stages[i]);
    VkVertexInputBindingDescription streams[4];
    uint32_t streamCount = 0;
    for (uint32_t i = 0; i < 4; ++i)
        for (uint32_t a = 0; a < s.attributeCount; ++a)
            if (s.attributes[a].binding == i) {
                streams[streamCount++] = {i, s.strides[i], s.instanced & 1u << i ? VK_VERTEX_INPUT_RATE_INSTANCE : VK_VERTEX_INPUT_RATE_VERTEX};
                break;
            }
    VkPipelineVertexInputStateCreateInfo vi = {VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO, nullptr, 0, streamCount, streams, s.attributeCount, s.attributes};
    VkPipelineInputAssemblyStateCreateInfo ia = {VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO, nullptr, 0, s.topology, VK_FALSE};
    VkPipelineTessellationStateCreateInfo ts = {VK_STRUCTURE_TYPE_PIPELINE_TESSELLATION_STATE_CREATE_INFO, nullptr, 0, s.patch};
    VkPipelineViewportStateCreateInfo vp = {VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO, nullptr, 0, 1, nullptr, 1, nullptr};
    VkPipelineRasterizationStateCreateInfo rs = {VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO, nullptr, 0, s.depthClamp, VK_FALSE, VK_POLYGON_MODE_FILL, s.cull, s.front, s.depthBias};
    rs.lineWidth = 1;
    VkPipelineMultisampleStateCreateInfo ms = {VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO, nullptr, 0, s.samples};
    VkPipelineDepthStencilStateCreateInfo ds = {VK_STRUCTURE_TYPE_PIPELINE_DEPTH_STENCIL_STATE_CREATE_INFO, nullptr, 0, s.depthTest, s.depthWrite, s.compare, VK_FALSE, s.stencilTest, s.stencilFront, s.stencilBack};
    VkPipelineColorBlendStateCreateInfo cb = {VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO, nullptr, 0, VK_FALSE, VK_LOGIC_OP_COPY, s.colors, s.blend};
    static const VkDynamicState kDynamic[] = {VK_DYNAMIC_STATE_VIEWPORT, VK_DYNAMIC_STATE_SCISSOR, VK_DYNAMIC_STATE_BLEND_CONSTANTS, VK_DYNAMIC_STATE_DEPTH_BIAS, VK_DYNAMIC_STATE_DEPTH_BIAS_ENABLE,
        VK_DYNAMIC_STATE_CULL_MODE, VK_DYNAMIC_STATE_FRONT_FACE, VK_DYNAMIC_STATE_STENCIL_TEST_ENABLE, VK_DYNAMIC_STATE_STENCIL_OP, VK_DYNAMIC_STATE_STENCIL_COMPARE_MASK,
        VK_DYNAMIC_STATE_STENCIL_WRITE_MASK, VK_DYNAMIC_STATE_STENCIL_REFERENCE, VK_DYNAMIC_STATE_VERTEX_INPUT_BINDING_STRIDE, VK_DYNAMIC_STATE_PRIMITIVE_TOPOLOGY,
        VK_DYNAMIC_STATE_DEPTH_TEST_ENABLE, VK_DYNAMIC_STATE_DEPTH_WRITE_ENABLE, VK_DYNAMIC_STATE_DEPTH_COMPARE_OP};
    // Without vertex streams or for patches the stride and the topology have nothing to change
    std::vector<VkDynamicState> dynamic(kDynamic, kDynamic + (dynamicDepth ? 17 : 14));
    if (s.patch) dynamic.erase(dynamic.begin() + 13);
    if (!streamCount) dynamic.erase(dynamic.begin() + 12);
    VkPipelineDynamicStateCreateInfo dy = {VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO, nullptr, 0, (uint32_t)dynamic.size(), dynamic.data()};
    const bool stencil = s.depth == VK_FORMAT_D24_UNORM_S8_UINT || s.depth == VK_FORMAT_D32_SFLOAT_S8_UINT;
    VkPipelineRenderingCreateInfo ri = {VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO, nullptr, s.viewMask, s.colors, s.color, s.depth, stencil ? s.depth : VK_FORMAT_UNDEFINED};
    if (!r) {
        VkGraphicsPipelineCreateInfo ci = {VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO, &ri, 0, (uint32_t)count, stages, &vi, &ia, s.patch ? &ts : nullptr, &vp, &rs, &ms, &ds, &cb, &dy};
        ci.layout = Layout(shaders, count);
        r = vkCreateGraphicsPipelines(d.device, cache, 1, &ci, nullptr, out);
    }
    for (size_t i = 0; i < count && i < 4; ++i)
        vkDestroyShaderModule(d.device, stages[i].module, nullptr);
    return r;
}
}  // namespace NLeqVk
