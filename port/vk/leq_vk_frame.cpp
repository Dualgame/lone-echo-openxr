#include "leq_vk_frame.h"
#include "leq_vk_objects.h"

#include <mutex>
#include <string.h>
#include <vulkan/vulkan.h>
#define XR_USE_GRAPHICS_API_VULKAN
#include <openxr/openxr.h>
#include <openxr/openxr_platform.h>
#include "leq_platform.h"
#include "leq_prof.h"

namespace NLeqVk {
#define LEQ_VK_DEFINE(name) PFN_##name name;
LEQ_VK_LATE(LEQ_VK_DEFINE)
#undef LEQ_VK_DEFINE
namespace {
const uint32_t kInFlight = 2;
struct SFrame {
    VkCommandPool pool;
    VkCommandBuffer cmd, uploads;  // the uploads run first
};
SDevice gGpu;
SFrame gFrames[kInFlight];
VkSemaphore gTimeline;        // counts finished frames
std::atomic<uint64_t> gNumber{1};  // the open frame
bool gOpen;
std::recursive_mutex gQueue;  // the queue and the open command buffer

bool Ok(VkResult r, const char *what) {
    if (r >= 0)
        return true;
    NLeq::Log("[ERROR] vk: %s: %d", what, r);
    return false;
}
#define VKC(call) Ok(call, #call)

struct SUse {
    VkPipelineStageFlags2 stage;
    VkAccessFlags2 access;
};
SUse Use(VkImageLayout l) {
    const VkPipelineStageFlags2 shaders = VK_PIPELINE_STAGE_2_VERTEX_SHADER_BIT | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT | VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;
    const VkPipelineStageFlags2 tests = VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT;
    switch (l) {
    case VK_IMAGE_LAYOUT_UNDEFINED: return {VK_PIPELINE_STAGE_2_NONE, 0};
    case VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL: return {VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT, VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT};
    case VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL: return {tests, VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT};
    case VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL: return {tests | shaders, VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT | VK_ACCESS_2_SHADER_READ_BIT};
    case VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL: return {shaders, VK_ACCESS_2_SHADER_READ_BIT};
    case VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL: return {VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_READ_BIT};
    case VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL: return {VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT};
    default: return {VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT};
    }
}

template <class T> bool Get(XrInstance instance, const char *name, T &f) {
    return XR_SUCCEEDED(xrGetInstanceProcAddr(instance, name, (PFN_xrVoidFunction *)&f)) && f;
}
bool Wait(uint64_t value) {
    VkSemaphoreWaitInfo wi = {VK_STRUCTURE_TYPE_SEMAPHORE_WAIT_INFO, nullptr, 0, 1, &gTimeline, &value};
    return VKC(vkWaitSemaphores(gGpu.device, &wi, UINT64_MAX));
}
}

const SDevice &Device() { return gGpu; }

static bool Start(const char *from, std::string &error) {
    vkGetDeviceQueue(gGpu.device, gGpu.family, 0, &gGpu.queue);
#define LEQ_VK_LOAD(name)                                          \
    if (!(name = (PFN_##name)vkGetDeviceProcAddr(gGpu.device, #name))) \
        error += " " #name;
    LEQ_VK_LATE(LEQ_VK_LOAD)
#undef LEQ_VK_LOAD
    if (!error.empty())
        return error = "the driver lacks" + error, false;

    VkSemaphoreTypeCreateInfo ti = {VK_STRUCTURE_TYPE_SEMAPHORE_TYPE_CREATE_INFO, nullptr, VK_SEMAPHORE_TYPE_TIMELINE, 0};
    VkSemaphoreCreateInfo si = {VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO, &ti};
    if (!VKC(vkCreateSemaphore(gGpu.device, &si, nullptr, &gTimeline)))
        return error = "no timeline semaphore", false;
    for (SFrame &frame : gFrames) {
        VkCommandPoolCreateInfo pi = {VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO, nullptr, VK_COMMAND_POOL_CREATE_TRANSIENT_BIT, gGpu.family};
        if (!VKC(vkCreateCommandPool(gGpu.device, &pi, nullptr, &frame.pool)))
            return error = "no command pool", false;
        VkCommandBufferAllocateInfo bi = {VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO, nullptr, frame.pool, VK_COMMAND_BUFFER_LEVEL_PRIMARY, 2};
        if (!VKC(vkAllocateCommandBuffers(gGpu.device, &bi, &frame.cmd)))
            return error = "no command buffer", false;
    }
    NLeq::Log("vk: device from %s: %s, Vulkan %u.%u.%u, driver %x, queue family %u", from, gGpu.properties.deviceName, VK_API_VERSION_MAJOR(gGpu.properties.apiVersion),
              VK_API_VERSION_MINOR(gGpu.properties.apiVersion), VK_API_VERSION_PATCH(gGpu.properties.apiVersion), gGpu.properties.driverVersion, gGpu.family);
    return true;
}

bool CreateDevicePlain(std::string &error) { return gGpu.device || (CreateDevice(gGpu, error) && Start("Vulkan alone", error)); }

bool CreateDeviceXr(XrInstance_T *instance, uint64_t system, std::string &error) {
    if (gGpu.device)
        return true;
    PFN_xrGetVulkanGraphicsRequirements2KHR requirements;
    PFN_xrCreateVulkanInstanceKHR makeInstance;
    PFN_xrGetVulkanGraphicsDevice2KHR pick;
    PFN_xrCreateVulkanDeviceKHR makeDevice;
    if (!Get(instance, "xrGetVulkanGraphicsRequirements2KHR", requirements) || !Get(instance, "xrCreateVulkanInstanceKHR", makeInstance) ||
        !Get(instance, "xrGetVulkanGraphicsDevice2KHR", pick) || !Get(instance, "xrCreateVulkanDeviceKHR", makeDevice))
        return error = "the runtime lacks XR_KHR_vulkan_enable2", false;
    XrGraphicsRequirementsVulkan2KHR req = {XR_TYPE_GRAPHICS_REQUIREMENTS_VULKAN2_KHR};
    if (XR_FAILED(requirements(instance, system, &req)))  // the runtime refuses a session without this call
        return error = "xrGetVulkanGraphicsRequirements2KHR", false;

    VkApplicationInfo ai = {VK_STRUCTURE_TYPE_APPLICATION_INFO, nullptr, "loneecho", 1, "rad14", 1, VK_API_VERSION_1_3};
    VkInstanceCreateInfo ii = {VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO, nullptr, 0, &ai};
#ifdef _WIN32  // for the mirror
    static const char *const kExtensions[] = {"VK_KHR_surface", "VK_KHR_win32_surface"};
    ii.enabledExtensionCount = 2, ii.ppEnabledExtensionNames = kExtensions;
#endif
    XrVulkanInstanceCreateInfoKHR xi = {XR_TYPE_VULKAN_INSTANCE_CREATE_INFO_KHR};
    xi.systemId = system, xi.pfnGetInstanceProcAddr = &vkGetInstanceProcAddr, xi.vulkanCreateInfo = &ii;
    VkResult vk = VK_SUCCESS;
    XrResult xr = makeInstance(instance, &xi, &gGpu.instance, &vk);
    if (XR_FAILED(xr) || vk)
        return error = "xrCreateVulkanInstanceKHR " + std::to_string(xr) + ", Vulkan " + std::to_string(vk), false;
    XrVulkanGraphicsDeviceGetInfoKHR gi = {XR_TYPE_VULKAN_GRAPHICS_DEVICE_GET_INFO_KHR};
    gi.systemId = system, gi.vulkanInstance = gGpu.instance;
    if (XR_FAILED(xr = pick(instance, &gi, &gGpu.physical)))
        return error = "xrGetVulkanGraphicsDevice2KHR " + std::to_string(xr), false;
    vkGetPhysicalDeviceProperties(gGpu.physical, &gGpu.properties);
    VkQueueFamilyProperties families[8];
    uint32_t n = 8;
    vkGetPhysicalDeviceQueueFamilyProperties(gGpu.physical, &n, families);
    for (gGpu.family = 0; gGpu.family < n && (families[gGpu.family].queueFlags & 3) != 3;)
        ++gGpu.family;
    if (gGpu.family == n)
        return error = "no queue for graphics and compute", false;
    SFeatures f;
    if (!f.Choose(gGpu.physical, error))
        return error = "the driver lacks" + error, false;
    const float priority = 1;
    VkDeviceQueueCreateInfo q = {VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO, nullptr, 0, gGpu.family, 1, &priority};
    VkDeviceCreateInfo di = {VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO, &f.core, 0, 1, &q, 0, nullptr, (uint32_t)DeviceExtensions().size(), DeviceExtensions().data()};
    XrVulkanDeviceCreateInfoKHR xd = {XR_TYPE_VULKAN_DEVICE_CREATE_INFO_KHR};
    xd.systemId = system, xd.pfnGetInstanceProcAddr = &vkGetInstanceProcAddr, xd.vulkanPhysicalDevice = gGpu.physical, xd.vulkanCreateInfo = &di;
    xr = makeDevice(instance, &xd, &gGpu.device, &vk);
    if (XR_FAILED(xr) || vk)
        return error = "xrCreateVulkanDeviceKHR " + std::to_string(xr) + ", Vulkan " + std::to_string(vk), false;
    return Start("OpenXR", error);
}

void QueueLock() { gQueue.lock(); }
void QueueUnlock() { gQueue.unlock(); }
uint64_t FrameNumber() { return gNumber; }
uint64_t FrameDone() {
    uint64_t v = 0;
    vkGetSemaphoreCounterValue(gGpu.device, gTimeline, &v);
    return v;
}

VkCommandBuffer Commands() {
    SQueueHold hold;
    SFrame &f = gFrames[gNumber % kInFlight];
    if (!gOpen) {
        if (gNumber > kInFlight) {
            LEQ_ZONE("wait: GPU two frames behind");
            Wait(gNumber - kInFlight);
        }
        vkResetCommandPool(gGpu.device, f.pool, 0);
        VkCommandBufferBeginInfo bi = {VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO, nullptr, VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT};
        VKC(vkBeginCommandBuffer(f.cmd, &bi));
        gOpen = true;
    }
    return f.cmd;
}

void (*gBeforeSubmit)();
static VkSemaphore gWait, gSignal;
void SubmitWith(VkSemaphore wait, VkSemaphore signal) { gWait = wait, gSignal = signal; }
bool Submit() {
    SQueueHold hold;
    if (!gOpen)
        return true;
    LEQ_ZONE("vk submit");
    if (gBeforeSubmit)
        gBeforeSubmit();
    SFrame &f = gFrames[gNumber % kInFlight];
    gOpen = false;
    if (!VKC(vkEndCommandBuffer(f.cmd)))
        return false;
    VkCommandBufferSubmitInfo ci[2] = {{VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO, nullptr, f.cmd}, {VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO, nullptr, f.cmd}};
    uint32_t count = 1;
    if (HaveUploads()) {
        VkCommandBufferBeginInfo bi = {VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO, nullptr, VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT};
        VKC(vkBeginCommandBuffer(f.uploads, &bi));
        RecordUploads(f.uploads);
        VKC(vkEndCommandBuffer(f.uploads));
        ci[0].commandBuffer = f.uploads;
        count = 2;
    }
    const VkSemaphoreSubmitInfo done[2] = {{VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO, nullptr, gTimeline, gNumber, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT},
                                           {VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO, nullptr, gSignal, 0, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT}};
    const VkSemaphoreSubmitInfo first = {VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO, nullptr, gWait, 0, VK_PIPELINE_STAGE_2_TRANSFER_BIT};
    VkSubmitInfo2 si = {VK_STRUCTURE_TYPE_SUBMIT_INFO_2, nullptr, 0, gWait ? 1u : 0u, &first, count, ci, gSignal ? 2u : 1u, done};
    gWait = gSignal = VK_NULL_HANDLE;
    if (!VKC(vkQueueSubmit2(gGpu.queue, 1, &si, VK_NULL_HANDLE)))
        return false;  // the number stays: nobody would ever signal it
    ++gNumber;
    FreeFinished();
    return true;
}

void WaitIdle() {
    SQueueHold hold;
    VKC(vkDeviceWaitIdle(gGpu.device));
}

void ImageBarrier(VkCommandBuffer cmd, VkImage image, VkImageLayout from, VkImageLayout to, VkImageAspectFlags aspect) {
    const SUse a = Use(from), b = Use(to);
    VkImageMemoryBarrier2 ib = {VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2, nullptr, a.stage, a.access, b.stage, b.access, from, to, VK_QUEUE_FAMILY_IGNORED, VK_QUEUE_FAMILY_IGNORED, image,
                                {aspect, 0, VK_REMAINING_MIP_LEVELS, 0, VK_REMAINING_ARRAY_LAYERS}};
    VkDependencyInfo di = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    di.imageMemoryBarrierCount = 1, di.pImageMemoryBarriers = &ib;
    vkCmdPipelineBarrier2(cmd, &di);
}

void ClearEyes(VkImage image, float r, float g, float b) {
    SQueueHold hold;
    const VkCommandBuffer cmd = Commands();
    const VkClearColorValue color = {{r, g, b, 1}};
    const VkImageSubresourceRange all = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
    ImageBarrier(cmd, image, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    vkCmdClearColorImage(cmd, image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &color, 1, &all);
    ImageBarrier(cmd, image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
}
}
