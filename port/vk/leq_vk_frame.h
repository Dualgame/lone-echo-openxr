#pragma once
// Native Vulkan renderer: the device that OpenXR makes, and the frame that is being recorded
#include <stdint.h>
#include "leq_vk_device.h"

struct XrInstance_T;
namespace NLeqVk {

// The game is linked for Android 29, whose libvulkan.so ends at Vulkan 1.1: the newer functions come from the device. Inside this namespace their names mean these pointers
#define LEQ_VK_LATE(X)                                                                                                                                                       \
    X(vkGetSemaphoreCounterValue) X(vkWaitSemaphores) X(vkQueueSubmit2) X(vkCmdPipelineBarrier2) X(vkCmdBeginRendering) X(vkCmdEndRendering) X(vkResetQueryPool) X(vkCmdWriteTimestamp2)                \
    X(vkCmdSetCullMode) X(vkCmdSetFrontFace) X(vkCmdSetPrimitiveTopology) X(vkCmdSetViewportWithCount) X(vkCmdSetScissorWithCount) X(vkCmdBindVertexBuffers2)                   \
    X(vkCmdSetDepthTestEnable) X(vkCmdSetDepthWriteEnable) X(vkCmdSetDepthCompareOp) X(vkCmdSetStencilTestEnable) X(vkCmdSetStencilOp) X(vkCmdSetDepthBiasEnable)
#define LEQ_VK_DECLARE(name) extern PFN_##name name;
LEQ_VK_LATE(LEQ_VK_DECLARE)
#undef LEQ_VK_DECLARE

// Instance and device come from the runtime (XR_KHR_vulkan_enable2): it adds the extensions it needs. Once for the process; false: `error` says why
bool CreateDeviceXr(XrInstance_T *instance, uint64_t system, std::string &error);
bool CreateDevicePlain(std::string &error);  // the same without a runtime
const SDevice &Device();

// One queue, one recorder. At most two frames are in flight: Submit waits for the one before the last, so what was freed two frames ago is not in use any more.
// The queue belongs to one thread at a time, and some calls of OpenXR use it as well: hold QueueLock for them.
VkCommandBuffer Commands();   // of the open frame; begins it
extern void (*gBeforeSubmit)();  // the recorder closes what it has open
void SubmitWith(VkSemaphore wait, VkSemaphore signal);  // for the next Submit, the window of the PC: its image is free (copies wait for it), the frame is done
bool Submit();                // ends the open frame and hands it to the GPU; true also when nothing was recorded
uint64_t FrameNumber();       // of the open frame, from 1
uint64_t FrameDone();         // the last one that the GPU has finished
void WaitIdle();
void QueueLock();
void QueueUnlock();

struct SQueueHold {
    SQueueHold() { QueueLock(); }
    ~SQueueHold() { QueueUnlock(); }
};

// From one layout to another, with the stages and accesses that belong to the two (leq_vk_frame.cpp). from UNDEFINED: the content may go
void ImageBarrier(VkCommandBuffer cmd, VkImage image, VkImageLayout from, VkImageLayout to, VkImageAspectFlags aspect = VK_IMAGE_ASPECT_COLOR_BIT);

// Step 2 of the plan, until the engine draws: the image of the headset in one colour. The runtime hands images over in COLOR_ATTACHMENT_OPTIMAL and wants them back like that
void ClearEyes(VkImage image, float r, float g, float b);
}
