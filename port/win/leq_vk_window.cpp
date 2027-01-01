#include <windows.h>
#include "leq_vk_window.h"
#include "../vk/leq_vk_recorder.h"
#include "leq_os.h"
#include "leq_platform.h"

#include <vector>
#include <vulkan/vulkan_win32.h>

namespace NLeqVk {
struct SWindow {
    HWND hwnd = nullptr;
    SImage *target = nullptr;
    VkSurfaceKHR surface = VK_NULL_HANDLE;
    VkSwapchainKHR chain = VK_NULL_HANDLE;
    VkExtent2D size = {};
    VkFormat format = VK_FORMAT_UNDEFINED;
    bool waits = false, stale = true;
    std::vector<VkImage> images;
    std::vector<VkSemaphore> drawn;    // one for each image: the display holds it until that image comes back
    VkSemaphore free[3] = {};          // one for each frame that may be in flight, and one more
    uint32_t image = 0;
    uint64_t frame = 0;                // the frame that holds the copy; 0: nothing to show
};
namespace {
bool Ok(VkResult r, const char *what) {
    if (r >= 0)
        return true;
    NLeq::Log("[ERROR] vk window: %s: %d", what, r);
    return false;
}
VkSemaphore Semaphore() {
    VkSemaphoreCreateInfo si = {VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO};
    VkSemaphore s = VK_NULL_HANDLE;
    Ok(vkCreateSemaphore(Device().device, &si, nullptr, &s), "semaphore");
    return s;
}
void DropChain(SWindow *w) {
    WaitIdle();
    for (VkSemaphore s : w->drawn)
        vkDestroySemaphore(Device().device, s, nullptr);
    w->drawn.clear(), w->images.clear();
    vkDestroySwapchainKHR(Device().device, w->chain, nullptr);
    w->chain = VK_NULL_HANDLE;
}

// The window has the format of what is shown in it: the copy must not change the numbers, as CopyResource does not
bool MakeChain(SWindow *w, VkFormat like, bool wait) {
    VkSurfaceCapabilitiesKHR caps;
    if (!Ok(vkGetPhysicalDeviceSurfaceCapabilitiesKHR(Device().physical, w->surface, &caps), "surface"))
        return false;
    if (!caps.currentExtent.width || !caps.currentExtent.height)  // minimised
        return false;
    const bool srgb = like == VK_FORMAT_R8G8B8A8_SRGB || like == VK_FORMAT_B8G8R8A8_SRGB;
    std::vector<VkSurfaceFormatKHR> formats(64);
    uint32_t n = 64;
    vkGetPhysicalDeviceSurfaceFormatsKHR(Device().physical, w->surface, &n, formats.data());
    VkSurfaceFormatKHR format = {};
    for (uint32_t i = 0; i < n; ++i)
        if (formats[i].colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR && (formats[i].format == (srgb ? VK_FORMAT_B8G8R8A8_SRGB : VK_FORMAT_B8G8R8A8_UNORM) || formats[i].format == (srgb ? VK_FORMAT_R8G8B8A8_SRGB : VK_FORMAT_R8G8B8A8_UNORM)))
            format = formats[i];
    if (!format.format)
        return Ok(VK_ERROR_FORMAT_NOT_SUPPORTED, "no format for the window");
    VkPresentModeKHR modes[16], mode = VK_PRESENT_MODE_FIFO_KHR;
    n = 16;
    vkGetPhysicalDeviceSurfacePresentModesKHR(Device().physical, w->surface, &n, modes);
    for (uint32_t i = 0; i < n && !wait; ++i)
        if (modes[i] == VK_PRESENT_MODE_MAILBOX_KHR || (modes[i] == VK_PRESENT_MODE_IMMEDIATE_KHR && mode == VK_PRESENT_MODE_FIFO_KHR))
            mode = modes[i];
    if (const char *e = getenv("LEQ_PRESENT"))  // for tests: a number of VkPresentModeKHR
        mode = (VkPresentModeKHR)atoi(e);
    if (w->chain)
        DropChain(w);
    VkSwapchainCreateInfoKHR ci = {VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR};
    ci.surface = w->surface;
    ci.minImageCount = caps.minImageCount < 3 && (!caps.maxImageCount || caps.maxImageCount >= 3) ? 3 : caps.minImageCount;
    ci.imageFormat = format.format, ci.imageColorSpace = format.colorSpace, ci.imageExtent = caps.currentExtent, ci.imageArrayLayers = 1;
    ci.imageUsage = VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    ci.preTransform = caps.currentTransform, ci.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR, ci.presentMode = mode, ci.clipped = VK_TRUE;
    if (!Ok(vkCreateSwapchainKHR(Device().device, &ci, nullptr, &w->chain), "swap chain"))
        return false;
    n = 0;
    vkGetSwapchainImagesKHR(Device().device, w->chain, &n, nullptr);
    w->images.resize(n);
    vkGetSwapchainImagesKHR(Device().device, w->chain, &n, w->images.data());
    for (uint32_t i = 0; i < n; ++i)
        w->drawn.push_back(Semaphore());
    w->size = caps.currentExtent, w->format = like, w->waits = wait, w->stale = false;
    NLeq::Log("vk window: %u x %u, format %d, %u images, present mode %d", w->size.width, w->size.height, (int)format.format, n, (int)mode);
    return true;
}
SImage *MakeTarget(uint32_t width, uint32_t height) {
    SImageInit init(VK_FORMAT_R8G8B8A8_UNORM, width ? width : 1, height ? height : 1);
    init.target = init.otherFormats = true;
    return CreateImage(init);
}
struct SSlow {  // calls that hold the game up
    const char *what;
    int64_t start = NLeq::MonotonicNow();
    explicit SSlow(const char *w) : what(w) {}
    ~SSlow() {
        static int said;
        const double ms = double(NLeq::MonotonicNow() - start) / 1e6;
        if (ms > 20 && said < 20)
            ++said, NLeq::Log("vk window: %s took %.1f ms", what, ms);
    }
};
}  // namespace

SWindow *OpenWindow(void *hwnd, uint32_t width, uint32_t height) {
    SWindow *w = new SWindow();
    w->hwnd = (HWND)hwnd;
    VkWin32SurfaceCreateInfoKHR si = {VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR, nullptr, 0, GetModuleHandleA(nullptr), w->hwnd};
    VkBool32 can = VK_FALSE;
    if (!Ok(vkCreateWin32SurfaceKHR(Device().instance, &si, nullptr, &w->surface), "surface of the window") || !Ok(vkGetPhysicalDeviceSurfaceSupportKHR(Device().physical, Device().family, w->surface, &can), "surface support") || !can)
        NLeq::Log("[ERROR] vk window: this card cannot show pictures in the window"), w->surface = VK_NULL_HANDLE;
    for (VkSemaphore &s : w->free)
        s = Semaphore();
    w->target = MakeTarget(width, height);
    return w;
}
void ResizeWindow(SWindow *w, uint32_t width, uint32_t height) {
    if (w->target)
        Release(w->target);  // views of it that are still in use hold it
    w->target = MakeTarget(width, height);
    w->stale = true;
}
void CloseWindow(SWindow *w) {
    if (!w)
        return;
    if (w->chain)
        DropChain(w);
    WaitIdle();
    for (VkSemaphore s : w->free)
        vkDestroySemaphore(Device().device, s, nullptr);
    if (w->surface)
        vkDestroySurfaceKHR(Device().instance, w->surface, nullptr);
    if (w->target)
        Release(w->target);
    delete w;
}
SImage *WindowTarget(SWindow *w) { return w->target; }

void CopyToWindow(SWindow *w, SImage *from, bool wait) {
    if (!w || !w->surface || w->frame)
        return;
    from = from ? from : w->target;
    if (!from || ((w->stale || w->format != from->format || w->waits != wait) && !MakeChain(w, from->format, wait)))
        return;
    SQueueHold hold;
    SSlow slow1("frame");
    Commands();  // opens the frame: from here on the semaphore of the frame before the last is free
    const VkSemaphore free = w->free[FrameNumber() % 3];
    SSlow slow("next image");
    const VkResult r = vkAcquireNextImageKHR(Device().device, w->chain, wait ? UINT64_MAX : 0, free, VK_NULL_HANDLE, &w->image);
    if (r == VK_ERROR_OUT_OF_DATE_KHR || r == VK_SUBOPTIMAL_KHR)
        w->stale = true;
    if (r != VK_SUCCESS && r != VK_SUBOPTIMAL_KHR) {
        if (r != VK_NOT_READY && r != VK_TIMEOUT && r != VK_ERROR_OUT_OF_DATE_KHR)
            Ok(r, "next image");
        return;
    }
    Recorder().BlitToWindow(w->images[w->image], w->size, from);
    SubmitWith(free, w->drawn[w->image]);
    w->frame = FrameNumber();
}
void ShowWindow(SWindow *w) {
    if (!w || !w->frame)
        return;
    SQueueHold hold;
    {
        SSlow slow("submit");
        if (FrameNumber() == w->frame && !Submit())
            return;
    }
    w->frame = 0;
    VkPresentInfoKHR pi = {VK_STRUCTURE_TYPE_PRESENT_INFO_KHR, nullptr, 1, &w->drawn[w->image], 1, &w->chain, &w->image};
    SSlow slow("present");
    const VkResult r = vkQueuePresentKHR(Device().queue, &pi);
    if (r == VK_ERROR_OUT_OF_DATE_KHR || r == VK_SUBOPTIMAL_KHR)
        w->stale = true;
    else
        Ok(r, "present");
}
}
