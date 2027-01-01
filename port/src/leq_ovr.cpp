// The LibOVR 1.12 functions of cvr_win.cpp (leq_ovr.h) over OpenXR, for the Quest 3 and the PC. The session shares the device of the renderer: native Vulkan, or D3D11 on the PC
// (chosen when the exe starts), or DXVK in the old Android build.
//
// Frame: LibOVR has one blocking call, ovr_SubmitFrame; OpenXR has xrWaitFrame, xrBeginFrame, xrEndFrame. A submit here ends frame N, then waits for and
// begins frame N + 1, so the game keeps its loop. The game draws into textures of its own; the commit copies them into the image of the OpenXR swap chain.
#ifdef _WIN32
#include <windows.h>
#endif
#include "leq_draws.h"
#include "leq_os.h"
#include "leq_ovr.h"
#include "leq_platform.h"
#include "leq_prof.h"
#include "leq_test.h"
#include "leq_warp.h"
#include <algorithm>
#include <atomic>
#include <d3d11.h>
#include <math.h>
#include <mutex>
#include <stdio.h>
#include <string>
#include <string.h>
#include <vector>
#ifndef _WIN32
#include <android_native_app_glue.h>
#include <dirent.h>
#include <dlfcn.h>
#include <jni.h>
#include <unistd.h>
#define XR_USE_PLATFORM_ANDROID
#else
#define XR_USE_PLATFORM_WIN32
#define XR_USE_GRAPHICS_API_D3D11
#endif
#ifndef VK_NO_PROTOTYPES
#define VK_NO_PROTOTYPES
#endif
#include <vulkan/vulkan.h>
#define XR_USE_GRAPHICS_API_VULKAN
#include <openxr/openxr.h>
#include <openxr/openxr_platform.h>
#include "../../src/engine/libs/gs/leq_backend.h"
#if defined(LEQ_VK) || defined(_WIN32)
#define LEQ_HAS_VK
#include "../vk/leq_vk_recorder.h"
#endif
#if !defined(LEQ_VK) && !defined(_WIN32)
#define LEQ_DXVK
#endif

#ifdef LEQ_DXVK
MIDL_INTERFACE("e2ef5fa5-dc21-4af7-90c4-f67ef6a09323")
IDXGIVkInteropDevice : public IUnknown {  // DXVK, src/dxgi/dxgi_interfaces.h
    virtual void STDMETHODCALLTYPE GetVulkanHandles(VkInstance *, VkPhysicalDevice *, VkDevice *) = 0;
    virtual void STDMETHODCALLTYPE GetSubmissionQueue(VkQueue *, uint32_t *family) = 0;
    virtual void STDMETHODCALLTYPE TransitionSurfaceLayout(void *, const VkImageSubresourceRange *, VkImageLayout, VkImageLayout) = 0;
    virtual void STDMETHODCALLTYPE FlushRenderingCommands() = 0;
    virtual void STDMETHODCALLTYPE LockSubmissionQueue() = 0;
    virtual void STDMETHODCALLTYPE ReleaseSubmissionQueue() = 0;
};
static const GUID kInteropDevice = {0xe2ef5fa5, 0xdc21, 0x4af7, {0x90, 0xc4, 0xf6, 0x7e, 0xf6, 0xa0, 0x93, 0x23}};
extern "C" {
void leqSetVulkanExtensions(uint32_t, const char *const *, uint32_t, const char *const *);  // libdxvk_dxgi.so
HRESULT leqWrapImage(ID3D11Device *, const D3D11_TEXTURE2D_DESC *, uint64_t, ID3D11Texture2D **);  // libdxvk_d3d11.so
}
#endif

struct ovrTextureSwapChainData {
    static const int kCount = 3;
    ID3D11Texture2D *textures[kCount];  // the game draws here
    int current;
    int width, height, format, gap;
    XrSwapchain xr;
    std::vector<ID3D11Texture2D *> images;  // the runtime's images
    std::vector<VkImage> raw;               // the same, for the native renderer
    int image;                              // acquired, or -1
};
struct ovrHmdStruct {};
static ovrTextureSwapChainData *gKept;  // the last destroyed one: the game makes the same again for every change of a graphics setting

namespace {
using NLeq::Log;
const float kRefresh = 72.0f;
ovrHmdStruct gHmd;
char gError[512];
XrInstance gInstance;
XrSystemId gSystem;
XrSession gSession;
XrSpace gLocal, gView, gAim[2], gGrip[2];
XrActionSet gActions;
XrPath gHandPath[2];
ID3D11Device *gDevice;
ID3D11DeviceContext *gContext;
#ifdef LEQ_DXVK
IDXGIVkInteropDevice *gInterop;
#endif
std::mutex gXr;                      // events, frame state and calls that change the session
std::atomic<bool> gRunning, gVisible, gFocused, gQuit;
bool gFilter, gResolution;  // the runtime has the extension
int gGameThread;
PFN_xrPerfSettingsSetPerformanceLevelEXT gPerf;
std::atomic<int64_t> gRecenterAt;  // time of a recentring by the system, 0: none
bool gBegun, gShould;                // a frame is open
std::atomic<int64_t> gDisplayTime;   // of the open frame, XrTime
std::atomic<int64_t> gDisplayFrame;  // the frame number of the game it belongs to
int64_t gPeriod = (int64_t)(1e9 / kRefresh);
ovrFovPort_ gFov[2] = {{0.966f, 1.428f, 1.376f, 0.839f}, {0.966f, 1.428f, 0.839f, 1.376f}};  // tangents up, down, left, right: 44, 55, 54, 40 degrees; logged against xrLocateViews
constexpr float gIpd = 0.063f;
std::atomic<float> gMeasuredIpd{gIpd};
std::atomic<bool> gViewsLogged;
std::atomic<bool> gFovNew;  // Windows: gFov is that of the runtime, the game has not taken it yet
bool gMetrics;  // the runtime has XR_META_performance_metrics

enum EAction { kAim, kGrip, kTrigger, kSqueeze, kStick, kStickClick, kStickTouch, kTriggerTouch, kThumbRest, kLower, kUpper, kLowerTouch, kUpperTouch, kMenu, kHaptic, kActions };
XrAction gAction[kActions];

bool Check(XrResult r, const char *what) {
    if (XR_SUCCEEDED(r))
        return true;
    char name[XR_MAX_RESULT_STRING_SIZE] = "?";
    if (gInstance)
        xrResultToString(gInstance, r, name);
    snprintf(gError, sizeof(gError), "%s: %s (%d)", what, name, r);
    Log("[ERROR] OpenXR %s", gError);
    return false;
}
#define XR(call) Check(call, #call)
template <class T> T Proc(const char *name) {
    PFN_xrVoidFunction f = nullptr;
    xrGetInstanceProcAddr(gInstance, name, &f);
    return (T)f;
}
// The queue of the GPU belongs to one thread at a time, and OpenXR uses it too
#ifndef LEQ_DXVK
void LockQueue() { if (LeqVulkan()) NLeqVk::QueueLock(); }  // D3D11 has its own lock
void UnlockQueue() { if (LeqVulkan()) NLeqVk::QueueUnlock(); }
void FlushRendering() {
    if (LeqVulkan())
        NLeqVk::Submit();
    else if (gContext)
        gContext->Flush();
}
#else
void LockQueue() { gInterop->LockSubmissionQueue(); }
void UnlockQueue() { gInterop->ReleaseSubmissionQueue(); }
void FlushRendering() { gInterop->FlushRenderingCommands(); }
#endif
struct SXrLock {  // of gXr; a wait for it shows in a recording
    SXrLock() {
        if (gXr.try_lock())
            return;
        LEQ_ZONE("wait for the OpenXR lock");
        gXr.lock();
    }
    ~SXrLock() { gXr.unlock(); }
};
int64_t Now() {  // XrTime of the Quest runtime is CLOCK_MONOTONIC in ns; on Windows the runtime says how it counts
#ifdef _WIN32
    static const auto convert = Proc<PFN_xrConvertWin32PerformanceCounterToTimeKHR>("xrConvertWin32PerformanceCounterToTimeKHR");
    LARGE_INTEGER c;
    XrTime t = 0;
    QueryPerformanceCounter(&c);
    if (convert && XR_SUCCEEDED(convert(gInstance, &c, &t)))
        return t;
#endif
    return NLeq::MonotonicNow();
}
XrPosef Identity() {
    XrPosef p = {};
    p.orientation.w = 1;
    return p;
}
ovrPosef_ Pose(const XrPosef &p) { return {{p.orientation.x, p.orientation.y, p.orientation.z, p.orientation.w}, {p.position.x, p.position.y, p.position.z}}; }
ovrVector3f_ Rotate(const ovrQuatf_ &q, const ovrVector3f_ &v) {
    const float tx = 2 * (q.y * v.z - q.z * v.y), ty = 2 * (q.z * v.x - q.x * v.z), tz = 2 * (q.x * v.y - q.y * v.x);
    return {v.x + q.w * tx + q.y * tz - q.z * ty, v.y + q.w * ty + q.z * tx - q.x * tz, v.z + q.w * tz + q.x * ty - q.y * tx};
}

XrPath Path(const char *s) {
    XrPath p = XR_NULL_PATH;
    xrStringToPath(gInstance, s, &p);
    return p;
}

bool CreateActions() {
    XrActionSetCreateInfo si = {XR_TYPE_ACTION_SET_CREATE_INFO};
    strcpy(si.actionSetName, "game");
    strcpy(si.localizedActionSetName, "Game");
    if (!XR(xrCreateActionSet(gInstance, &si, &gActions)))
        return false;
    gHandPath[0] = Path("/user/hand/left");
    gHandPath[1] = Path("/user/hand/right");
    static const struct {
        const char *name;
        XrActionType type;
        const char *left, *right;
    } kDefs[kActions] = {
        {"aim", XR_ACTION_TYPE_POSE_INPUT, "input/aim/pose", "input/aim/pose"},
        {"grip", XR_ACTION_TYPE_POSE_INPUT, "input/grip/pose", "input/grip/pose"},
        {"trigger", XR_ACTION_TYPE_FLOAT_INPUT, "input/trigger/value", "input/trigger/value"},
        {"squeeze", XR_ACTION_TYPE_FLOAT_INPUT, "input/squeeze/value", "input/squeeze/value"},
        {"stick", XR_ACTION_TYPE_VECTOR2F_INPUT, "input/thumbstick", "input/thumbstick"},
        {"stick_click", XR_ACTION_TYPE_BOOLEAN_INPUT, "input/thumbstick/click", "input/thumbstick/click"},
        {"stick_touch", XR_ACTION_TYPE_BOOLEAN_INPUT, "input/thumbstick/touch", "input/thumbstick/touch"},
        {"trigger_touch", XR_ACTION_TYPE_BOOLEAN_INPUT, "input/trigger/touch", "input/trigger/touch"},
        {"thumbrest", XR_ACTION_TYPE_BOOLEAN_INPUT, "input/thumbrest/touch", "input/thumbrest/touch"},
        {"lower", XR_ACTION_TYPE_BOOLEAN_INPUT, "input/x/click", "input/a/click"},
        {"upper", XR_ACTION_TYPE_BOOLEAN_INPUT, "input/y/click", "input/b/click"},
        {"lower_touch", XR_ACTION_TYPE_BOOLEAN_INPUT, "input/x/touch", "input/a/touch"},
        {"upper_touch", XR_ACTION_TYPE_BOOLEAN_INPUT, "input/y/touch", "input/b/touch"},
        {"menu", XR_ACTION_TYPE_BOOLEAN_INPUT, "input/menu/click", nullptr},
        {"haptic", XR_ACTION_TYPE_VIBRATION_OUTPUT, "output/haptic", "output/haptic"},
    };
    std::vector<XrActionSuggestedBinding> bindings;
    for (int i = 0; i < kActions; ++i) {
        XrActionCreateInfo ci = {XR_TYPE_ACTION_CREATE_INFO};
        strcpy(ci.actionName, kDefs[i].name);
        strcpy(ci.localizedActionName, kDefs[i].name);
        ci.actionType = kDefs[i].type;
        ci.countSubactionPaths = 2;
        ci.subactionPaths = gHandPath;
        if (!XR(xrCreateAction(gActions, &ci, &gAction[i])))
            return false;
        if (kDefs[i].left)
            bindings.push_back({gAction[i], Path((std::string("/user/hand/left/") + kDefs[i].left).c_str())});
        if (kDefs[i].right)
            bindings.push_back({gAction[i], Path((std::string("/user/hand/right/") + kDefs[i].right).c_str())});
    }
    XrInteractionProfileSuggestedBinding sb = {XR_TYPE_INTERACTION_PROFILE_SUGGESTED_BINDING};
    sb.interactionProfile = Path("/interaction_profiles/oculus/touch_controller");
    sb.countSuggestedBindings = (uint32_t)bindings.size();
    sb.suggestedBindings = bindings.data();
    return XR(xrSuggestInteractionProfileBindings(gInstance, &sb));
}

std::vector<std::string> Split(const std::string &s) {
    std::vector<std::string> out;
    for (size_t i = 0; i < s.size();) {
        size_t e = s.find(' ', i);
        if (e == std::string::npos)
            e = s.size();
        if (e > i && s[i])
            out.push_back(std::string(s.substr(i, e - i).c_str()));
        i = e + 1;
    }
    return out;
}

// The second and third swap chain of a frame for SpaceWarp (leq_warp.h); only with DXVK
struct SWarp {
    bool have, ready;
    int width, height;  // of one eye
    XrSwapchain xr[2];  // motion, depth
    std::vector<ID3D11Texture2D *> images[2];
    bool acquired, filled;  // images of this frame
};
SWarp gWarp;
float gNearZ = 0.1f, gFarZ = 1000;  // of the last projection matrix
#ifdef LEQ_DXVK
bool WarpStart() {
    if (!gWarp.have || gWarp.ready)
        return gWarp.ready;
    XrSystemSpaceWarpPropertiesFB wp = {XR_TYPE_SYSTEM_SPACE_WARP_PROPERTIES_FB};
    XrSystemProperties sp = {XR_TYPE_SYSTEM_PROPERTIES, &wp};
    if (!XR(xrGetSystemProperties(gInstance, gSystem, &sp)) || !wp.recommendedMotionVectorImageRectWidth)
        return false;
    gWarp.width = wp.recommendedMotionVectorImageRectWidth;
    gWarp.height = wp.recommendedMotionVectorImageRectHeight;
    const DXGI_FORMAT depth = DXGI_FORMAT_D24_UNORM_S8_UINT;  // as the depth of the game
    for (int k = 0; k < 2; ++k) {
        XrSwapchainCreateInfo ci = {XR_TYPE_SWAPCHAIN_CREATE_INFO};
        ci.usageFlags = (k ? XR_SWAPCHAIN_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT : XR_SWAPCHAIN_USAGE_COLOR_ATTACHMENT_BIT) | XR_SWAPCHAIN_USAGE_SAMPLED_BIT | XR_SWAPCHAIN_USAGE_TRANSFER_DST_BIT;
        ci.format = k ? VK_FORMAT_D24_UNORM_S8_UINT : VK_FORMAT_R16G16B16A16_SFLOAT;
        ci.sampleCount = ci.faceCount = ci.arraySize = ci.mipCount = 1;
        ci.width = gWarp.width * 2;
        ci.height = gWarp.height;
        if (!XR(xrCreateSwapchain(gSession, &ci, &gWarp.xr[k])))
            return false;
        uint32_t count = 0;
        xrEnumerateSwapchainImages(gWarp.xr[k], 0, &count, nullptr);
        std::vector<XrSwapchainImageVulkanKHR> images(count, {XR_TYPE_SWAPCHAIN_IMAGE_VULKAN_KHR});
        XR(xrEnumerateSwapchainImages(gWarp.xr[k], count, &count, (XrSwapchainImageBaseHeader *)images.data()));
        D3D11_TEXTURE2D_DESC td = {};
        td.Width = ci.width;
        td.Height = ci.height;
        td.MipLevels = td.ArraySize = td.SampleDesc.Count = 1;
        td.Format = k ? depth : DXGI_FORMAT_R16G16B16A16_FLOAT;
        td.BindFlags = k ? D3D11_BIND_DEPTH_STENCIL : D3D11_BIND_RENDER_TARGET;
        for (const XrSwapchainImageVulkanKHR &i : images) {
            ID3D11Texture2D *t = nullptr;
            if (FAILED(leqWrapImage(gDevice, &td, (uint64_t)i.image, &t)))
                return Log("[ERROR] SpaceWarp: cannot wrap an image"), false;
            gWarp.images[k].push_back(t);
        }
    }
    NLeq::WarpTargets(gDevice, gWarp.width * 2, gWarp.height, depth);
    Log("SpaceWarp: %d x %d for each eye", gWarp.width, gWarp.height);
    return gWarp.ready = true;
}
void WarpCopy() {  // gXr held, a frame has begun
    ID3D11Texture2D *from[2];
    if (!gWarp.ready || !NLeq::WarpTake(from[0], from[1]) || gWarp.acquired)
        return;
    uint32_t at[2] = {};
    XrSwapchainImageWaitInfo wi = {XR_TYPE_SWAPCHAIN_IMAGE_WAIT_INFO};
    wi.timeout = XR_INFINITE_DURATION;
    LockQueue();
    bool ok = true;
    for (int k = 0; k < 2; ++k)
        ok = XR(xrAcquireSwapchainImage(gWarp.xr[k], nullptr, &at[k])) && ok;
    UnlockQueue();
    for (int k = 0; ok && k < 2; ++k)
        ok = XR(xrWaitSwapchainImage(gWarp.xr[k], &wi));  // never touches the queue (OpenXR 12.24.2)
    for (int k = 0; ok && k < 2; ++k)
        gContext->CopyResource(gWarp.images[k][at[k]], from[k]);
    gWarp.acquired = true;
    gWarp.filled = ok;
}
#endif

bool CreateSession(ID3D11Device *device) {
    if (gSession)
        return true;
    XrGraphicsBindingVulkanKHR vk = {XR_TYPE_GRAPHICS_BINDING_VULKAN_KHR};
    const void *binding = &vk;
#ifdef LEQ_HAS_VK
    if (LeqVulkan()) {
        const NLeqVk::SDevice &gpu = NLeqVk::Device();  // from ovr_Create
        vk.instance = gpu.instance, vk.physicalDevice = gpu.physical, vk.device = gpu.device, vk.queueFamilyIndex = gpu.family;
    }
#endif
#ifdef _WIN32
    XrGraphicsBindingD3D11KHR d3d = {XR_TYPE_GRAPHICS_BINDING_D3D11_KHR};
    if (!LeqVulkan()) {
        d3d.device = gDevice = device;
        device->GetImmediateContext(&gContext);
        binding = &d3d;
    }
#endif
#ifdef LEQ_DXVK
    gDevice = device;
    device->GetImmediateContext(&gContext);
    NLeq::ProfDevice(device);
    if (FAILED(device->QueryInterface(kInteropDevice, (void **)&gInterop))) {
        snprintf(gError, sizeof(gError), "the D3D11 device is not from DXVK");
        return false;
    }
    gInterop->GetVulkanHandles(&vk.instance, &vk.physicalDevice, &vk.device);
    VkQueue queue;
    gInterop->GetSubmissionQueue(&queue, &vk.queueFamilyIndex);
    vk.queueIndex = 0;
    XrGraphicsRequirementsVulkanKHR req = {XR_TYPE_GRAPHICS_REQUIREMENTS_VULKAN_KHR};
    XR(Proc<PFN_xrGetVulkanGraphicsRequirementsKHR>("xrGetVulkanGraphicsRequirementsKHR")(gInstance, gSystem, &req));
    VkPhysicalDevice phys = VK_NULL_HANDLE;
    XR(Proc<PFN_xrGetVulkanGraphicsDeviceKHR>("xrGetVulkanGraphicsDeviceKHR")(gInstance, gSystem, vk.instance, &phys));
    if (phys != vk.physicalDevice)
        Log("[ERROR] OpenXR wants another Vulkan device than DXVK took");
#endif
    XrSessionCreateInfo ci = {XR_TYPE_SESSION_CREATE_INFO, binding};
    ci.systemId = gSystem;
    if (!XR(xrCreateSession(gInstance, &ci, &gSession)))
        return false;
    XrReferenceSpaceCreateInfo rs = {XR_TYPE_REFERENCE_SPACE_CREATE_INFO};
    rs.poseInReferenceSpace = Identity();
    rs.referenceSpaceType = XR_REFERENCE_SPACE_TYPE_LOCAL;
    XR(xrCreateReferenceSpace(gSession, &rs, &gLocal));
    rs.referenceSpaceType = XR_REFERENCE_SPACE_TYPE_VIEW;
    XR(xrCreateReferenceSpace(gSession, &rs, &gView));
    for (int h = 0; h < 2; ++h) {
        XrActionSpaceCreateInfo as = {XR_TYPE_ACTION_SPACE_CREATE_INFO};
        as.subactionPath = gHandPath[h];
        as.poseInActionSpace = Identity();
        as.action = gAction[kAim];
        XR(xrCreateActionSpace(gSession, &as, &gAim[h]));
        as.action = gAction[kGrip];
        XR(xrCreateActionSpace(gSession, &as, &gGrip[h]));
    }
    XrSessionActionSetsAttachInfo at = {XR_TYPE_SESSION_ACTION_SETS_ATTACH_INFO};
    at.countActionSets = 1;
    at.actionSets = &gActions;
    XR(xrAttachSessionActionSets(gSession, &at));
#ifndef _WIN32  // a PC headset keeps the rate its owner chose
    if (auto rate = Proc<PFN_xrRequestDisplayRefreshRateFB>("xrRequestDisplayRefreshRateFB"))
        XR(rate(gSession, kRefresh));
#endif
    if (auto perf = gPerf = Proc<PFN_xrPerfSettingsSetPerformanceLevelEXT>("xrPerfSettingsSetPerformanceLevelEXT")) {
        XR(perf(gSession, XR_PERF_SETTINGS_DOMAIN_CPU_EXT, XR_PERF_SETTINGS_LEVEL_SUSTAINED_HIGH_EXT));
        XR(perf(gSession, XR_PERF_SETTINGS_DOMAIN_GPU_EXT, XR_PERF_SETTINGS_LEVEL_SUSTAINED_HIGH_EXT));
    }
#ifdef LEQ_DXVK
    // without it there are no swap chains and "set spacewarp" does nothing
    char warp[NLeq::kPropertySize] = "";
    if (NLeq::Property("debug.leq.warp", warp) > 0 && atoi(warp) > 0 && gInterop && WarpStart())  // now, not in the middle of the game
        NLeq::gSpaceWarp = atoi(warp);
#endif
    Log("OpenXR session created");
    return true;
}

// What the runtime thinks of the size of the picture. The game has its own control and only logs the answer, but an app that asks gets level 5 of the GPU
// (599 in place of 545 MHz, "Dynres boost enabled" in the log of the system). Property debug.leq.sysres 0: do not ask
void AskResolution(const XrCompositionLayerProjection &layer) {
    static const bool on = [] {
        char prop[NLeq::kPropertySize] = "";
        return gResolution && !(NLeq::Property("debug.leq.sysres", prop) > 0 && !atoi(prop));
    }();
    if (!on)
        return;
    static auto ask = Proc<PFN_xrGetRecommendedLayerResolutionMETA>("xrGetRecommendedLayerResolutionMETA");
    XrRecommendedLayerResolutionGetInfoMETA gi = {XR_TYPE_RECOMMENDED_LAYER_RESOLUTION_GET_INFO_META};
    gi.layer = (const XrCompositionLayerBaseHeader *)&layer;
    gi.predictedDisplayTime = gDisplayTime;
    XrRecommendedLayerResolutionMETA out = {XR_TYPE_RECOMMENDED_LAYER_RESOLUTION_META};
    static XrExtent2Di last;
    if (ask && XR(ask(gSession, &gi, &out)) && out.isValid && (abs(out.recommendedImageDimensions.width - last.width) > 40)) {
        last = out.recommendedImageDimensions;
        NLeq::Log("OpenXR would like %d x %d for an eye", last.width, last.height);
    }
}

#ifdef _WIN32
void ThreadRoles() {}
#else
// Tells the runtime which threads matter; it gives them the priority it thinks right. Property debug.leq.threads 0: not
void ThreadRoles() {  // from the thread that ends the frames
    static bool done;
    if (done)
        return;
    done = true;
    char prop[NLeq::kPropertySize] = "";
    if (NLeq::Property("debug.leq.threads", prop) > 0 && !atoi(prop))
        return;
    auto set = Proc<PFN_xrSetAndroidApplicationThreadKHR>("xrSetAndroidApplicationThreadKHR");
    if (!set)
        return;
    XR(set(gSession, XR_ANDROID_THREAD_TYPE_APPLICATION_MAIN_KHR, (uint32_t)gGameThread));
    XR(set(gSession, XR_ANDROID_THREAD_TYPE_RENDERER_MAIN_KHR, (uint32_t)gettid()));
    if (DIR *d = opendir("/proc/self/task")) {
        while (const dirent *e = readdir(d)) {
            char path[64], name[32] = "";
            snprintf(path, sizeof(path), "/proc/self/task/%.16s/comm", e->d_name);
            if (FILE *f = e->d_name[0] == '.' ? nullptr : fopen(path, "r")) {
                fgets(name, sizeof(name), f);
                fclose(f);
            }
            if (!strncmp(name, "dxvk-cs", 7) || !strncmp(name, "dxvk-submit", 11))
                XR(set(gSession, XR_ANDROID_THREAD_TYPE_RENDERER_WORKER_KHR, (uint32_t)atoi(e->d_name)));
            else if (!strncmp(name, "Task Kernel", 11))
                XR(set(gSession, XR_ANDROID_THREAD_TYPE_APPLICATION_WORKER_KHR, (uint32_t)atoi(e->d_name)));
        }
        closedir(d);
    }
}
#endif

void PollEvents() {  // gXr held
    XrEventDataBuffer e = {XR_TYPE_EVENT_DATA_BUFFER};
    while (gInstance && xrPollEvent(gInstance, &e) == XR_SUCCESS) {
        if (e.type == XR_TYPE_EVENT_DATA_SESSION_STATE_CHANGED) {
            const XrSessionState s = ((const XrEventDataSessionStateChanged &)e).state;
            static const char *const kNames[] = {"unknown", "idle", "ready", "synchronized", "visible", "focused", "stopping", "loss pending", "exiting"};
            Log("OpenXR session %s", (unsigned)s < 9 ? kNames[s] : "?");
            gVisible = s == XR_SESSION_STATE_VISIBLE || s == XR_SESSION_STATE_FOCUSED;
            gFocused = s == XR_SESSION_STATE_FOCUSED;
            if (s == XR_SESSION_STATE_READY) {
                XrSessionBeginInfo bi = {XR_TYPE_SESSION_BEGIN_INFO};
                bi.primaryViewConfigurationType = XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO;
                gRunning = XR(xrBeginSession(gSession, &bi));
            } else if (s == XR_SESSION_STATE_STOPPING) {
                gRunning = gBegun = false;
                XR(xrEndSession(gSession));
            } else if (s == XR_SESSION_STATE_EXITING || s == XR_SESSION_STATE_LOSS_PENDING)
                gQuit = true;
        } else if (e.type == XR_TYPE_EVENT_DATA_REFERENCE_SPACE_CHANGE_PENDING) {
            const XrEventDataReferenceSpaceChangePending &r = (const XrEventDataReferenceSpaceChangePending &)e;
            Log("OpenXR recentred by the user, space %d", (int)r.referenceSpaceType);
            if (r.referenceSpaceType == XR_REFERENCE_SPACE_TYPE_LOCAL)
                gRecenterAt = std::max<int64_t>(r.changeTime, 1);
        }
        e = {XR_TYPE_EVENT_DATA_BUFFER};
    }
}

void LogViews(int64_t time) {
    XrViewLocateInfo li = {XR_TYPE_VIEW_LOCATE_INFO};
    li.viewConfigurationType = XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO;
    li.displayTime = time;
    li.space = gView;
    XrViewState vs = {XR_TYPE_VIEW_STATE};
    XrView v[2] = {{XR_TYPE_VIEW}, {XR_TYPE_VIEW}};
    uint32_t n = 0;
    if (XR_FAILED(xrLocateViews(gSession, &li, &vs, 2, &n, v)) || n != 2 || !(vs.viewStateFlags & XR_VIEW_STATE_ORIENTATION_VALID_BIT))
        return;
    const float separation = v[1].pose.position.x - v[0].pose.position.x;
    if ((vs.viewStateFlags & XR_VIEW_STATE_POSITION_VALID_BIT) && separation >= 0.05f && separation <= 0.08f)
        gMeasuredIpd = separation;
    if (gViewsLogged)
        return;
    gViewsLogged = true;
#ifdef _WIN32
    // The game draws both eyes in the direction of the head. A headset may turn its views outwards (Index): then the view that holds all four corners of the turned one
    for (int i = 0; i < 2; ++i) {
        const XrFovf &f = v[i].fov;
        const XrQuaternionf &q = v[i].pose.orientation;
        ovrFovPort_ t = {-10, -10, -10, -10};
        for (int corner = 0; corner < 4; ++corner) {
            const ovrVector3f_ d = Rotate({q.x, q.y, q.z, q.w}, {tanf(corner & 1 ? f.angleRight : f.angleLeft), tanf(corner & 2 ? f.angleUp : f.angleDown), -1});
            t.UpTan = std::max(t.UpTan, d.y / -d.z), t.DownTan = std::max(t.DownTan, -d.y / -d.z);
            t.LeftTan = std::max(t.LeftTan, -d.x / -d.z), t.RightTan = std::max(t.RightTan, d.x / -d.z);
        }
        if (t.LeftTan + t.RightTan > 0.2f && t.UpTan + t.DownTan > 0.2f && t.LeftTan < 8 && t.RightTan < 8 && t.UpTan < 8 && t.DownTan < 8)
            gFov[i] = t, gFovNew = true;
        else
            gViewsLogged = false;  // not known yet
    }
    if (!gViewsLogged)
        return;
#endif
    for (int i = 0; i < 2; ++i)
        Log("OpenXR eye %d: tan up %.3f down %.3f left %.3f right %.3f, position %.4f %.4f %.4f, orientation %.4f %.4f %.4f %.4f", i, tanf(v[i].fov.angleUp), -tanf(v[i].fov.angleDown),
            -tanf(v[i].fov.angleLeft), tanf(v[i].fov.angleRight), v[i].pose.position.x, v[i].pose.position.y, v[i].pose.position.z, v[i].pose.orientation.x, v[i].pose.orientation.y,
            v[i].pose.orientation.z, v[i].pose.orientation.w);
}

// Counters of the runtime (XR_META_performance_metrics) for a recording: frame times of the app and the compositor, dropped frames, load of the cores
void Metrics() {
    struct SMetric {
        XrPath path;
        unsigned name;
    };
    static std::vector<SMetric> metrics;
    static PFN_xrQueryPerformanceMetricsCounterMETA query;
    static bool on;
    const bool want = NLeq::ProfRecords() && gMetrics;
    if (want != on) {
        on = want;
        XrPerformanceMetricsStateMETA s = {XR_TYPE_PERFORMANCE_METRICS_STATE_META, nullptr, want};
        if (!XR(Proc<PFN_xrSetPerformanceMetricsStateMETA>("xrSetPerformanceMetricsStateMETA")(gSession, &s)))
            on = gMetrics = false;
    }
    if (!on)
        return;
    LEQ_ZONE("OpenXR metrics");
    if (!query) {
        query = Proc<PFN_xrQueryPerformanceMetricsCounterMETA>("xrQueryPerformanceMetricsCounterMETA");
        XrPath paths[64];
        uint32_t n = 0;
        if (!XR(Proc<PFN_xrEnumeratePerformanceMetricsCounterPathsMETA>("xrEnumeratePerformanceMetricsCounterPathsMETA")(gInstance, 64, &n, paths)) || n > 64)
            return;
        for (uint32_t i = 0; i < n; ++i) {
            char text[XR_MAX_PATH_LENGTH] = "xr ";
            uint32_t length = 0;
            if (XR_SUCCEEDED(xrPathToString(gInstance, paths[i], sizeof(text) - 3, &length, text + 3))) {
                const char *const skip = "xr /perfmetrics_meta/";
                std::string name = text;
                if (!name.compare(0, strlen(skip), skip))
                    name = "xr " + name.substr(strlen(skip));
                metrics.push_back({paths[i], NLeq::ProfName(name.c_str())});
            }
        }
    }
    for (const SMetric &m : metrics) {
        XrPerformanceMetricsCounterMETA c = {XR_TYPE_PERFORMANCE_METRICS_COUNTER_META};
        if (XR_FAILED(query(gSession, m.path, &c)))
            continue;
        if (c.counterFlags & XR_PERFORMANCE_METRICS_COUNTER_FLOAT_VALUE_VALID_BIT_META)
            NLeq::ProfCount(m.name, c.floatValue);
        else if (c.counterFlags & XR_PERFORMANCE_METRICS_COUNTER_UINT_VALUE_VALID_BIT_META)
            NLeq::ProfCount(m.name, c.uintValue);
    }
}

void BeginFrame(int64_t frame) {  // blocks until the runtime wants the next frame
    XrFrameState fs = {XR_TYPE_FRAME_STATE};
    Metrics();
    {
        LEQ_ZONE("wait: xrWaitFrame");
        if (!XR(xrWaitFrame(gSession, nullptr, &fs)))
            return;
    }
    NLeq::ProfDisplay(fs.predictedDisplayTime, fs.predictedDisplayPeriod);
    LEQ_ZONE("xrBeginFrame");
    SXrLock l;
    if (!gRunning)
        return;
    LockQueue();
    gBegun = XR(xrBeginFrame(gSession, nullptr));
    UnlockQueue();
    gShould = fs.shouldRender;
    gPeriod = fs.predictedDisplayPeriod;
    if (NLeq::gCameraSpin && NLeq::gCamera.on && gDisplayTime) {
        const float a = (float)((fs.predictedDisplayTime - gDisplayTime) * 1e-9) * NLeq::gCameraSpin * (3.14159265f / 360), s = sinf(a), c = cosf(a);
        float *q = NLeq::gCamera.q;  // a turn about the vertical axis of the level, in front of the pose
        const float x = q[0], y = q[1], z = q[2], w = q[3];
        q[0] = c * x + s * z, q[1] = c * y + s * w, q[2] = c * z - s * x, q[3] = c * w - s * y;
    }
    if (gDisplayTime)
        NLeq::WarpInterval((fs.predictedDisplayTime - gDisplayTime) * 1e-9 * kRefresh);
    gDisplayTime = fs.predictedDisplayTime;
    gDisplayFrame = frame;
    if (!gViewsLogged || (NLeq::gRuntimeIpd && frame % 72 == 0))  // pick up adjustments to the lens spacing
        LogViews(fs.predictedDisplayTime);
}

ovrPoseStatef_ Locate(XrSpace space, int64_t time, bool *position, bool *orientation) {
    ovrPoseStatef_ out;
    memset(&out, 0, sizeof(out));
    out.ThePose.Orientation.w = 1;
    out.TimeInSeconds = time * 1e-9;
    *position = *orientation = false;
    XrSpaceVelocity v = {XR_TYPE_SPACE_VELOCITY};
    XrSpaceLocation loc = {XR_TYPE_SPACE_LOCATION, &v};
    if (!space || XR_FAILED(xrLocateSpace(space, gLocal, time, &loc)))
        return out;
    if (loc.locationFlags & XR_SPACE_LOCATION_ORIENTATION_VALID_BIT) {
        out.ThePose.Orientation = {loc.pose.orientation.x, loc.pose.orientation.y, loc.pose.orientation.z, loc.pose.orientation.w};
        *orientation = true;
    }
    if (loc.locationFlags & XR_SPACE_LOCATION_POSITION_VALID_BIT) {
        out.ThePose.Position = {loc.pose.position.x, loc.pose.position.y, loc.pose.position.z};
        *position = true;
    }
    if (v.velocityFlags & XR_SPACE_VELOCITY_LINEAR_VALID_BIT)
        out.LinearVelocity = {v.linearVelocity.x, v.linearVelocity.y, v.linearVelocity.z};
    if (v.velocityFlags & XR_SPACE_VELOCITY_ANGULAR_VALID_BIT)
        out.AngularVelocity = {v.angularVelocity.x, v.angularVelocity.y, v.angularVelocity.z};
    return out;
}
void Override(ovrPoseStatef_ &p, const NLeq::STestPose &t) {
    p.ThePose = {{t.q[0], t.q[1], t.q[2], t.q[3]}, {t.p[0], t.p[1], t.p[2]}};
    p.LinearVelocity = p.AngularVelocity = {0, 0, 0};
}

float Float(EAction a, int hand) {
    XrActionStateGetInfo gi = {XR_TYPE_ACTION_STATE_GET_INFO, nullptr, gAction[a], gHandPath[hand]};
    XrActionStateFloat s = {XR_TYPE_ACTION_STATE_FLOAT};
    return XR_SUCCEEDED(xrGetActionStateFloat(gSession, &gi, &s)) && s.isActive ? s.currentState : 0;
}
bool Bool(EAction a, int hand) {
    XrActionStateGetInfo gi = {XR_TYPE_ACTION_STATE_GET_INFO, nullptr, gAction[a], gHandPath[hand]};
    XrActionStateBoolean s = {XR_TYPE_ACTION_STATE_BOOLEAN};
    return XR_SUCCEEDED(xrGetActionStateBoolean(gSession, &gi, &s)) && s.isActive && s.currentState;
}
bool Active(int hand) {
    if (!gSession)
        return false;
    XrActionStateGetInfo gi = {XR_TYPE_ACTION_STATE_GET_INFO, nullptr, gAction[kGrip], gHandPath[hand]};
    XrActionStatePose s = {XR_TYPE_ACTION_STATE_POSE};
    return XR_SUCCEEDED(xrGetActionStatePose(gSession, &gi, &s)) && s.isActive;
}
void FreeChain(ovrTextureSwapChainData *c) {
    SXrLock l;
    FlushRendering();
    for (ID3D11Texture2D *t : c->textures)
        if (t)  // a chain whose creation failed half way
            t->Release();
    for (ID3D11Texture2D *t : c->images)
        t->Release();
    LockQueue();
    // The runtime frees the images at once: a frame of the GPU that still writes to one hangs the device.
#ifdef LEQ_HAS_VK
    if (LeqVulkan())
        NLeqVk::WaitIdle();
#else
    static const auto waitidle = (PFN_vkDeviceWaitIdle)dlsym(dlopen("libvulkan.so", RTLD_NOW), "vkDeviceWaitIdle");
    VkInstance instance;
    VkPhysicalDevice physical;
    VkDevice device;
    gInterop->GetVulkanHandles(&instance, &physical, &device);
    waitidle(device);
#endif
    if (c->image >= 0)
        XR(xrReleaseSwapchainImage(c->xr, nullptr));
    xrDestroySwapchain(c->xr);
    UnlockQueue();
    delete c;
}
}  // namespace

#ifdef _WIN32
namespace NLeq {
bool NewFov(ovrFovPort_ *eyes);  // cvr_win.cpp
}
bool NLeq::NewFov(ovrFovPort_ *eyes) {
    if (!gFovNew.exchange(false))
        return false;
    eyes[0] = gFov[0], eyes[1] = gFov[1];
    return true;
}
#endif
float NLeq::EyeSeparation() { return gRuntimeIpd ? gMeasuredIpd.load() : gIpd; }

extern "C" {
int ovr_Initialize(const ovrInitParams_ *) {
    if (gInstance)
        return 0;
#ifdef _WIN32
    if (strstr(GetCommandLineA(), "-xrnull")) {  // a test without a headset: a runtime of your own in the folder xrnull next to the exe
        wchar_t path[MAX_PATH] = L"";
        GetModuleFileNameW(nullptr, path, MAX_PATH);
        SetEnvironmentVariableW(L"XR_RUNTIME_JSON", (std::wstring(path).substr(0, std::wstring(path).rfind(L'\\')) + L"\\xrnull\\xrnull.json").c_str());
    }
    if (!LoadLibraryA("openxr_loader.dll")) {  // loaded at its first use (/DELAYLOAD), so the game starts without it
        Log("OpenXR: no openxr_loader.dll next to the exe");
        return -1;
    }
#else
    android_app *app = NLeq::App();
    PFN_xrInitializeLoaderKHR init = nullptr;
    xrGetInstanceProcAddr(XR_NULL_HANDLE, "xrInitializeLoaderKHR", (PFN_xrVoidFunction *)&init);
    XrLoaderInitInfoAndroidKHR li = {XR_TYPE_LOADER_INIT_INFO_ANDROID_KHR};
    li.applicationVM = app->activity->vm;
    li.applicationContext = app->activity->clazz;
    if (!init || !XR(init((const XrLoaderInitInfoBaseHeaderKHR *)&li)))
        return -1;
#endif
    uint32_t n = 0;
    xrEnumerateInstanceExtensionProperties(nullptr, 0, &n, nullptr);
    std::vector<XrExtensionProperties> have(n, {XR_TYPE_EXTENSION_PROPERTIES});
    xrEnumerateInstanceExtensionProperties(nullptr, n, &n, have.data());
    std::vector<const char *> want = {
#ifdef LEQ_DXVK
        XR_KHR_VULKAN_ENABLE_EXTENSION_NAME,
#elif defined(_WIN32)
        LeqVulkan() ? XR_KHR_VULKAN_ENABLE2_EXTENSION_NAME : XR_KHR_D3D11_ENABLE_EXTENSION_NAME, XR_KHR_WIN32_CONVERT_PERFORMANCE_COUNTER_TIME_EXTENSION_NAME
#else
        XR_KHR_VULKAN_ENABLE2_EXTENSION_NAME,
#endif
#ifndef _WIN32
        XR_KHR_ANDROID_CREATE_INSTANCE_EXTENSION_NAME
#endif
    };
    for (const char *optional : {XR_FB_DISPLAY_REFRESH_RATE_EXTENSION_NAME, XR_EXT_PERFORMANCE_SETTINGS_EXTENSION_NAME, "XR_KHR_android_thread_settings", XR_META_PERFORMANCE_METRICS_EXTENSION_NAME, XR_FB_SPACE_WARP_EXTENSION_NAME,
                                 XR_META_RECOMMENDED_LAYER_RESOLUTION_EXTENSION_NAME, XR_FB_COMPOSITION_LAYER_SETTINGS_EXTENSION_NAME, XR_META_AUTOMATIC_LAYER_FILTER_EXTENSION_NAME})
        for (const XrExtensionProperties &e : have)
            if (!strcmp(e.extensionName, optional)) {
                want.push_back(optional);
                gMetrics |= !strcmp(optional, XR_META_PERFORMANCE_METRICS_EXTENSION_NAME);
                gWarp.have |= !strcmp(optional, XR_FB_SPACE_WARP_EXTENSION_NAME);
                gFilter |= !strcmp(optional, XR_META_AUTOMATIC_LAYER_FILTER_EXTENSION_NAME);
                gResolution |= !strcmp(optional, XR_META_RECOMMENDED_LAYER_RESOLUTION_EXTENSION_NAME);
            }
    XrInstanceCreateInfo ci = {XR_TYPE_INSTANCE_CREATE_INFO};
#ifndef _WIN32
    XrInstanceCreateInfoAndroidKHR ai = {XR_TYPE_INSTANCE_CREATE_INFO_ANDROID_KHR};
    ai.applicationVM = app->activity->vm;
    ai.applicationActivity = app->activity->clazz;
    ci.next = &ai;
#endif
    strcpy(ci.applicationInfo.applicationName, "Lone Echo");
    strcpy(ci.applicationInfo.engineName, "rad14");
    ci.applicationInfo.apiVersion = XR_API_VERSION_1_0;
    ci.enabledExtensionCount = (uint32_t)want.size();
    ci.enabledExtensionNames = want.data();
    if (!XR(xrCreateInstance(&ci, &gInstance)))
        return -1;
    XrInstanceProperties ip = {XR_TYPE_INSTANCE_PROPERTIES};
    xrGetInstanceProperties(gInstance, &ip);
    Log("OpenXR runtime %s %u.%u.%u", ip.runtimeName, (unsigned)XR_VERSION_MAJOR(ip.runtimeVersion), (unsigned)XR_VERSION_MINOR(ip.runtimeVersion), (unsigned)XR_VERSION_PATCH(ip.runtimeVersion));
    return 0;
}
void ovr_Shutdown() {}
int ovr_Create(ovrHmdStruct **session, ovrGraphicsLuid_ *luid) {
    gGameThread = NLeq::ThreadId();
    XrSystemGetInfo gi = {XR_TYPE_SYSTEM_GET_INFO};
    gi.formFactor = XR_FORM_FACTOR_HEAD_MOUNTED_DISPLAY;
    if (!XR(xrGetSystem(gInstance, &gi, &gSystem)))
        return -1;
    memset(luid, 0, sizeof(*luid));
#ifdef _WIN32
    if (!LeqVulkan()) {  // the card that the headset hangs on; CGS::Initialize looks for it
        XrGraphicsRequirementsD3D11KHR req = {XR_TYPE_GRAPHICS_REQUIREMENTS_D3D11_KHR};
        if (!XR(Proc<PFN_xrGetD3D11GraphicsRequirementsKHR>("xrGetD3D11GraphicsRequirementsKHR")(gInstance, gSystem, &req)))
            return -1;
        memcpy(luid, &req.adapterLuid, sizeof(req.adapterLuid));
    }
#endif
#ifndef LEQ_DXVK
    std::string error;
    if (LeqVulkan() && !NLeqVk::CreateDeviceXr(gInstance, gSystem, error)) {
        snprintf(gError, sizeof(gError), "%s", error.c_str());
        Log("[ERROR] vk: %s", gError);
        return -1;
    }
#else
    std::string names[2];
    PFN_xrGetVulkanInstanceExtensionsKHR get[2] = {Proc<PFN_xrGetVulkanInstanceExtensionsKHR>("xrGetVulkanInstanceExtensionsKHR"),
                                                   (PFN_xrGetVulkanInstanceExtensionsKHR)Proc<PFN_xrGetVulkanDeviceExtensionsKHR>("xrGetVulkanDeviceExtensionsKHR")};
    std::vector<std::string> list[2];
    std::vector<const char *> p[2];
    for (int i = 0; i < 2; ++i) {
        uint32_t n = 0;
        if (!get[i] || !XR(get[i](gInstance, gSystem, 0, &n, nullptr)))
            return -1;
        names[i].resize(n + 1);
        XR(get[i](gInstance, gSystem, n, &n, &names[i][0]));
        list[i] = Split(names[i].c_str());
        for (const std::string &s : list[i])
            p[i].push_back(s.c_str());
        Log("OpenXR Vulkan %s extensions: %s", i ? "device" : "instance", names[i].c_str());
    }
    leqSetVulkanExtensions((uint32_t)p[0].size(), p[0].data(), (uint32_t)p[1].size(), p[1].data());
#endif
    if (!gActions && !CreateActions())
        return -1;
    *session = &gHmd;
    return 0;
}
void ovr_Destroy(ovrHmdStruct *) {
    SXrLock l;
    if (gSession) {
        gRunning = false;
        xrDestroySession(gSession);
        gSession = XR_NULL_HANDLE;
    }
}
void ovr_GetLastErrorInfo(ovrErrorInfo_ *info) {
    info->Result = -1;
    snprintf(info->ErrorString, sizeof(info->ErrorString), "%s", gError);
}
ovrHmdDesc_ ovr_GetHmdDesc(ovrHmdStruct *) {
    ovrHmdDesc_ d;
    memset(&d, 0, sizeof(d));
    d.Type = (ovrHmdType_)14;  // ovrHmd_CV1
    strcpy(d.ProductName, "Quest 3");
    strcpy(d.Manufacturer, "Meta");
#ifdef _WIN32
    XrSystemProperties sp = {XR_TYPE_SYSTEM_PROPERTIES};
    if (gSystem && XR(xrGetSystemProperties(gInstance, gSystem, &sp))) {
        snprintf(d.ProductName, sizeof(d.ProductName), "%s", sp.systemName);
        strcpy(d.Manufacturer, "OpenXR");
        Log("OpenXR headset: %s", sp.systemName);
    }
#endif
    for (int i = 0; i < 2; ++i)
        d.DefaultEyeFov[i] = d.MaxEyeFov[i] = gFov[i];
    d.Resolution = {4128, 2208};
    d.DisplayRefreshRate = kRefresh;
    return d;
}
int ovr_GetSessionStatus(ovrHmdStruct *, ovrSessionStatus_ *s) {
    {
        SXrLock l;
        PollEvents();
    }
    // The game stops its simulation when it is not visible, as it must when the headset is taken off. Not before the
    // first picture, and not in an automated test, where nobody wears the headset and the head is placed by a command.
    static bool seen;
    seen |= gVisible;
    s->IsVisible = s->HmdMounted = gVisible || !seen || NLeq::TestInput().head.on;
    s->HmdPresent = 1;
    s->DisplayLost = 0;
    s->ShouldQuit = gQuit;
    const int64_t at = gRecenterAt;  // our origin lies on top of that of the system: the game calibrates again (CR14Game::UpdateGame)
    s->ShouldRecenter = at && Now() >= at && gRecenterAt.exchange(0);
    return 0;
}
double ovr_GetPredictedDisplayTime(ovrHmdStruct *, __int64 frame) {
    const int64_t t = gDisplayTime;
    if (!t || !gRunning)
        return (Now() + 2 * gPeriod) * 1e-9;
    int64_t ahead = frame - gDisplayFrame;
    ahead = ahead < 0 ? 0 : ahead > 2 ? 2 : ahead;
    return (t + ahead * gPeriod) * 1e-9;
}
ovrTrackingState_ ovr_GetTrackingState(ovrHmdStruct *, double seconds, char) {
    LEQ_ZONE("OpenXR tracking");
    ovrTrackingState_ s;
    memset(&s, 0, sizeof(s));
    s.CalibratedOrigin.Orientation.w = 1;
    const int64_t time = seconds > 0 ? (int64_t)(seconds * 1e9) : Now();
    bool p, o;
    s.HeadPose = Locate(gView, time, &p, &o);
    s.StatusFlags = (o ? 1 : 0) | (p ? 2 : 0) | 0x4 | 0x20;
    {
        const ovrPosef_ &r = s.HeadPose.ThePose;
        const ovrVector3f_ &w = s.HeadPose.AngularVelocity;
        const float at[3] = {r.Position.x, r.Position.y, r.Position.z}, q[4] = {r.Orientation.x, r.Orientation.y, r.Orientation.z, r.Orientation.w};
        NLeq::TestRealHead(at, q, sqrtf(w.x * w.x + w.y * w.y + w.z * w.z), p && o);
    }
    const NLeq::STestInput test = NLeq::TestInput();  // after the line above: it may end the test input
    if (test.head.on) {
        Override(s.HeadPose, test.head);
        s.StatusFlags |= 3;
    }
    for (int h = 0; h < 2; ++h) {
        // The hand of LibOVR lies in the grip and looks where the controller points
        s.HandPoses[h] = Locate(gGrip[h], time, &p, &o);
        bool ap, ao;
        const ovrPoseStatef_ aim = Locate(gAim[h], time, &ap, &ao);
        if (ao)
            s.HandPoses[h].ThePose.Orientation = aim.ThePose.Orientation;
        s.HandStatusFlags[h] = (o ? 1 : 0) | (p ? 2 : 0);
        if (test.hand[h].on) {
            Override(s.HandPoses[h], test.hand[h]);
            s.HandStatusFlags[h] = 3;
        }
    }
    return s;
}
ovrTrackerPose_ ovr_GetTrackerPose(ovrHmdStruct *, unsigned int) {  // no camera: one that always sees the player, 1.5 m in front
    ovrTrackerPose_ t;
    memset(&t, 0, sizeof(t));
    t.TrackerFlags = 0x20 | 0x4;
    t.Pose.Orientation.w = t.LeveledPose.Orientation.w = 1;
    t.Pose.Position.z = t.LeveledPose.Position.z = -1.5f;
    return t;
}
void ovr_CalcEyePoses(ovrPosef_ head, const ovrVector3f_ *offsets, ovrPosef_ *eyes) {
    for (int i = 0; i < 2; ++i) {
        const ovrVector3f_ o = Rotate(head.Orientation, offsets[i]);
        eyes[i].Orientation = head.Orientation;
        eyes[i].Position = {head.Position.x + o.x, head.Position.y + o.y, head.Position.z + o.z};
    }
}
char ovr_SetInt(ovrHmdStruct *, const char *, int) { return 1; }
char ovr_SetBool(ovrHmdStruct *, const char *, char) { return 1; }
ovrSizei_ ovr_GetFovTextureSize(ovrHmdStruct *, ovrEyeType_, ovrFovPort_, float scale) {
    int w = 1680, h = 1760;
#ifdef _WIN32  // what the runtime wants for this headset and its settings
    XrViewConfigurationView views[2] = {{XR_TYPE_VIEW_CONFIGURATION_VIEW}, {XR_TYPE_VIEW_CONFIGURATION_VIEW}};
    uint32_t n = 0;
    if (gSystem && XR_SUCCEEDED(xrEnumerateViewConfigurationViews(gInstance, gSystem, XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO, 2, &n, views)) && n == 2 && views[0].recommendedImageRectWidth)
        w = views[0].recommendedImageRectWidth, h = views[0].recommendedImageRectHeight;
#endif
    char prop[NLeq::kPropertySize] = "";
    if (NLeq::Property("debug.leq.eye", prop) > 0)
        sscanf(prop, "%d %d", &w, &h);
    return {(int)(w * scale) & ~15, (int)(h * scale) & ~15};
}
ovrEyeRenderDesc_ ovr_GetRenderDesc(ovrHmdStruct *, ovrEyeType_ eye, ovrFovPort_ fov) {
    ovrEyeRenderDesc_ d;
    memset(&d, 0, sizeof(d));
    d.Eye = eye;
    d.Fov = fov;
    d.DistortedViewport = {{eye == ovrEye_Left ? 0 : 2064, 0}, {2064, 2208}};
    d.PixelsPerTanAngleAtCenter = {2064 / (fov.LeftTan + fov.RightTan), 2208 / (fov.UpTan + fov.DownTan)};
    d.HmdToEyeOffset = {eye == ovrEye_Left ? -gIpd / 2 : gIpd / 2, 0, 0};
    return d;
}
ovrMatrix4f_ ovrMatrix4f_Projection(ovrFovPort_ f, float n, float z, unsigned int) {  // right-handed, depth 0 .. 1
    gNearZ = n, gFarZ = z;
    ovrMatrix4f_ m;
    memset(&m, 0, sizeof(m));
    m.M[0][0] = 2 / (f.LeftTan + f.RightTan);
    m.M[0][2] = (f.RightTan - f.LeftTan) / (f.LeftTan + f.RightTan);
    m.M[1][1] = 2 / (f.UpTan + f.DownTan);
    m.M[1][2] = (f.UpTan - f.DownTan) / (f.UpTan + f.DownTan);
    m.M[2][2] = z / (n - z);
    m.M[2][3] = z * n / (n - z);
    m.M[3][2] = -1;
    return m;
}

int ovr_CreateTextureSwapChainDX(ovrHmdStruct *, IUnknown *unknown, const ovrTextureSwapChainDesc_ *desc, ovrTextureSwapChainData **out) {
    LEQ_ZONE("create eye textures");
    ID3D11Device *device = nullptr;
    if (!LeqVulkan() && FAILED(unknown->QueryInterface(__uuidof(ID3D11Device), (void **)&device)))
        return -1;
    if (!CreateSession(device))
        return -1;
    const auto drop = [&] { if (device) device->Release(); };
    if (gKept) {
        ovrTextureSwapChainData *c = gKept;
        gKept = nullptr;
        if (c->width == desc->Width && c->height == desc->Height && c->format == (int)desc->Format) {
            drop();
            *out = c;
            return 0;
        }
        FreeChain(c);
    }
    const bool fp = desc->Format == OVR_FORMAT_R11G11B10_FLOAT;
    const DXGI_FORMAT format = fp ? DXGI_FORMAT_R11G11B10_FLOAT : DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
    XrSwapchainCreateInfo ci = {XR_TYPE_SWAPCHAIN_CREATE_INFO};
    ci.usageFlags = XR_SWAPCHAIN_USAGE_COLOR_ATTACHMENT_BIT | XR_SWAPCHAIN_USAGE_SAMPLED_BIT | XR_SWAPCHAIN_USAGE_TRANSFER_DST_BIT;
    ci.format = fp ? VK_FORMAT_B10G11R11_UFLOAT_PACK32 : VK_FORMAT_R8G8B8A8_SRGB;
#ifdef _WIN32
    if (!LeqVulkan())
        ci.format = format;
#endif
    ci.sampleCount = ci.faceCount = ci.arraySize = ci.mipCount = 1;
    ci.width = desc->Width;
    ci.height = desc->Height;
    ovrTextureSwapChainData *c = new ovrTextureSwapChainData();
    c->image = -1;
    c->width = desc->Width;
    c->height = desc->Height;
    c->format = (int)desc->Format;
    if (!XR(xrCreateSwapchain(gSession, &ci, &c->xr))) {
        delete c;
        drop();
        return -1;
    }
    uint32_t n = 0;
    xrEnumerateSwapchainImages(c->xr, 0, &n, nullptr);
    if (LeqVulkan()) {
        std::vector<XrSwapchainImageVulkanKHR> images(n, {XR_TYPE_SWAPCHAIN_IMAGE_VULKAN_KHR});
        XR(xrEnumerateSwapchainImages(c->xr, n, &n, (XrSwapchainImageBaseHeader *)images.data()));
        for (const XrSwapchainImageVulkanKHR &i : images)
            c->raw.push_back(i.image);
    } else {
        D3D11_TEXTURE2D_DESC td = {};
        td.Width = desc->Width;
        td.Height = desc->Height;
        td.MipLevels = td.ArraySize = td.SampleDesc.Count = 1;
        td.Format = format;
        td.BindFlags = D3D11_BIND_RENDER_TARGET;
#ifdef _WIN32
        std::vector<XrSwapchainImageD3D11KHR> images(n, {XR_TYPE_SWAPCHAIN_IMAGE_D3D11_KHR});
        XR(xrEnumerateSwapchainImages(c->xr, n, &n, (XrSwapchainImageBaseHeader *)images.data()));
        for (const XrSwapchainImageD3D11KHR &i : images) {
            i.texture->AddRef();
            c->images.push_back(i.texture);
        }
#elif defined(LEQ_DXVK)
        std::vector<XrSwapchainImageVulkanKHR> images(n, {XR_TYPE_SWAPCHAIN_IMAGE_VULKAN_KHR});
        XR(xrEnumerateSwapchainImages(c->xr, n, &n, (XrSwapchainImageBaseHeader *)images.data()));
        for (const XrSwapchainImageVulkanKHR &i : images) {
            ID3D11Texture2D *t = nullptr;
            if (FAILED(leqWrapImage(device, &td, (uint64_t)i.image, &t))) {
                snprintf(gError, sizeof(gError), "cannot wrap a swap chain image");
                FreeChain(c);
                drop();
                return -1;
            }
            c->images.push_back(t);
        }
#endif
        td.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
        for (ID3D11Texture2D *&t : c->textures)
            if (FAILED(device->CreateTexture2D(&td, nullptr, &t))) {
                snprintf(gError, sizeof(gError), "cannot create an eye texture");
                FreeChain(c);
                drop();
                return -1;
            }
        for (int i = 0; i < ovrTextureSwapChainData::kCount; ++i)
            NLeq::TestTexture(c->textures[i], ("eye " + std::to_string(i)).c_str());
    }
    drop();
    Log("eye textures %d x %d, format %d, %u OpenXR images", desc->Width, desc->Height, (int)format, n);
    *out = c;
    return 0;
}
int ovr_GetTextureSwapChainLength(ovrHmdStruct *, ovrTextureSwapChainData *, int *n) {
    *n = ovrTextureSwapChainData::kCount;
    return 0;
}
int ovr_GetTextureSwapChainBufferDX(ovrHmdStruct *, ovrTextureSwapChainData *c, int i, IID iid, void **out) { return c->textures[i]->QueryInterface(iid, out); }
int ovr_GetTextureSwapChainCurrentIndex(ovrHmdStruct *, ovrTextureSwapChainData *c, int *i) {
    *i = c ? c->current : 0;
    return 0;
}
void ovr_DestroyTextureSwapChain(ovrHmdStruct *, ovrTextureSwapChainData *c) {
    if (gKept)
        FreeChain(gKept);
    gKept = c;
}

int ovr_CommitTextureSwapChain(ovrHmdStruct *, ovrTextureSwapChainData *c) {
    ID3D11Texture2D *finished = c->textures[c->current];
#ifdef LEQ_HAS_VK
    if (LeqVulkan())
        finished = (ID3D11Texture2D *)NLeqVk::gEyes[c->current & 3];
#endif
    NLeq::TestFrame(gDevice, finished);
    SXrLock l;
    if (gRunning && gBegun && gShould && c->image < 0) {
        uint32_t i = 0;
        XrSwapchainImageWaitInfo wi = {XR_TYPE_SWAPCHAIN_IMAGE_WAIT_INFO};
        wi.timeout = XR_INFINITE_DURATION;
        LEQ_ZONE("eye copy and swap chain image");
        LockQueue();
        bool ok = XR(xrAcquireSwapchainImage(c->xr, nullptr, &i));
        UnlockQueue();
        if (ok) {
            LEQ_ZONE("wait: xrWaitSwapchainImage");
            ok = XR(xrWaitSwapchainImage(c->xr, &wi));  // never touches the queue (OpenXR 12.24.2): DXVK may go on
        }
        if (ok) {
            if (NLeq::Prof() || LeqVulkan())
                NLeq::ProfGpuBegin(gContext, "Eye copy to OpenXR");
#ifdef LEQ_HAS_VK
            if (LeqVulkan() && finished)
                NLeqVk::Recorder().CopyToForeign(c->raw[i], VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, (NLeqVk::SImage *)finished);
#endif
            if (!LeqVulkan())
                c->gap = NLeq::CopyEyes(gContext, c->images[i], finished);
            if (NLeq::Prof() || LeqVulkan())
                NLeq::ProfGpuEnd(gContext);
            c->image = (int)i;
#ifdef LEQ_DXVK
            if (NLeq::WarpMode())
                WarpCopy();
#endif
        }
    }
    NLeq::ProfGpuFrame(gContext);
    if (!LeqVulkan())
        NLeq::DrawCollect();
    c->current = (c->current + 1) % ovrTextureSwapChainData::kCount;
    return 0;
}

int ovr_SubmitFrame(ovrHmdStruct *, __int64 frame, const ovrViewScaleDesc_ *, const ovrLayerHeader_ *const *layers, unsigned int count) {
    {
        SXrLock l;
        PollEvents();
        const ovrLayerEyeFov_ *eyes = count && layers[0] && layers[0]->Type == ovrLayerType_EyeFov ? (const ovrLayerEyeFov_ *)layers[0] : nullptr;
        ovrTextureSwapChainData *c = eyes ? eyes->ColorTexture[0] : nullptr;
        {
            LEQ_ZONE("wait: DXVK records and submits");
            FlushRendering();
            LockQueue();
        }
        ThreadRoles();
        LEQ_ZONE("xrEndFrame");
        bool image = false;
        if (c && c->image >= 0) {
            image = XR(xrReleaseSwapchainImage(c->xr, nullptr));
            c->image = -1;
        }
        const bool warp = image && gWarp.acquired && gWarp.filled && NLeq::WarpMode() == 1;
        if (gWarp.acquired)
            for (XrSwapchain s : gWarp.xr)
                XR(xrReleaseSwapchainImage(s, nullptr));
        gWarp.acquired = false;
        XrCompositionLayerSpaceWarpInfoFB wi[2] = {{XR_TYPE_COMPOSITION_LAYER_SPACE_WARP_INFO_FB}, {XR_TYPE_COMPOSITION_LAYER_SPACE_WARP_INFO_FB}};
        if (gRunning && gBegun) {
            XrCompositionLayerProjectionView v[2] = {{XR_TYPE_COMPOSITION_LAYER_PROJECTION_VIEW}, {XR_TYPE_COMPOSITION_LAYER_PROJECTION_VIEW}};
            XrCompositionLayerProjection layer = {XR_TYPE_COMPOSITION_LAYER_PROJECTION};
            XrCompositionLayerSettingsFB sharp = {XR_TYPE_COMPOSITION_LAYER_SETTINGS_FB};  // the runtime decides for itself when it sharpens
            sharp.layerFlags = XR_COMPOSITION_LAYER_SETTINGS_NORMAL_SHARPENING_BIT_FB | XR_COMPOSITION_LAYER_SETTINGS_AUTO_LAYER_FILTER_BIT_META;
            const XrCompositionLayerBaseHeader *list[] = {(const XrCompositionLayerBaseHeader *)&layer};
            if (image) {
                for (int i = 0; i < 2; ++i) {
                    const ovrPosef_ &p = eyes->RenderPose[i];
                    const ovrFovPort_ &f = eyes->Fov[i];
                    const ovrRecti_ &r = eyes->Viewport[i];
                    v[i].pose = {{p.Orientation.x, p.Orientation.y, p.Orientation.z, p.Orientation.w}, {p.Position.x, p.Position.y, p.Position.z}};
                    v[i].fov = {-atanf(f.LeftTan), atanf(f.RightTan), atanf(f.UpTan), -atanf(f.DownTan)};
                    v[i].subImage.swapchain = c->xr;
                    v[i].subImage.imageRect = {{r.Pos.x + i * c->gap, r.Pos.y}, {r.Size.w, r.Size.h}};
                    if (warp) {
                        wi[i].motionVectorSubImage.swapchain = gWarp.xr[0];
                        wi[i].depthSubImage.swapchain = gWarp.xr[1];
                        wi[i].motionVectorSubImage.imageRect = wi[i].depthSubImage.imageRect = {{i * gWarp.width, 0}, {gWarp.width, gWarp.height}};
                        wi[i].appSpaceDeltaPose = Identity();
                        wi[i].minDepth = 0;
                        wi[i].maxDepth = 1;
                        wi[i].nearZ = gNearZ;
                        wi[i].farZ = gFarZ;
                        v[i].next = &wi[i];
                    }
                }
                if (NLeq::Prof()) {
                    static const unsigned kWidth = NLeq::ProfName("eye width px"), kHeight = NLeq::ProfName("eye height px");
                    NLeq::ProfCount(kWidth, eyes->Viewport[0].Size.w);
                    NLeq::ProfCount(kHeight, eyes->Viewport[0].Size.h);
                }
                layer.space = gLocal;
                layer.viewCount = 2;
                layer.views = v;
                if (gFilter && NLeq::gLayerFilter)
                    layer.next = &sharp;
                AskResolution(layer);
            }
            XrFrameEndInfo ei = {XR_TYPE_FRAME_END_INFO};
            ei.displayTime = gDisplayTime;
            ei.environmentBlendMode = XR_ENVIRONMENT_BLEND_MODE_OPAQUE;
            ei.layerCount = image ? 1 : 0;
            ei.layers = list;
            XR(xrEndFrame(gSession, &ei));
            gBegun = false;
        }
        UnlockQueue();
    }
    if (gRunning)
        BeginFrame(frame + 1);
    else
        NLeq::SleepMicroseconds((unsigned)(1e6 / kRefresh));
    return 0;
}

int ovr_GetInputState(ovrHmdStruct *, ovrControllerType_, ovrInputState_ *s) {
    LEQ_ZONE("OpenXR input");
    memset(s, 0, sizeof(*s));
    s->TimeInSeconds = Now() * 1e-9;
    s->ControllerType = ovrControllerType_Touch;
    if (gFocused) {
        XrActiveActionSet as = {gActions, XR_NULL_PATH};
        XrActionsSyncInfo si = {XR_TYPE_ACTIONS_SYNC_INFO};
        si.countActiveActionSets = 1;
        si.activeActionSets = &as;
        if (xrSyncActions(gSession, &si) == XR_SUCCESS) {
            for (int h = 0; h < 2; ++h) {
                const int sh = h ? 0 : 8;  // right: bits 0 .. 2, left: 8 .. 10
                s->IndexTriggerRaw[h] = Float(kTrigger, h);
                s->HandTriggerRaw[h] = Float(kSqueeze, h);
                XrActionStateGetInfo gi = {XR_TYPE_ACTION_STATE_GET_INFO, nullptr, gAction[kStick], gHandPath[h]};
                XrActionStateVector2f v = {XR_TYPE_ACTION_STATE_VECTOR2F};
                if (XR_SUCCEEDED(xrGetActionStateVector2f(gSession, &gi, &v)) && v.isActive)
                    s->ThumbstickRaw[h] = {v.currentState.x, v.currentState.y};
                s->Buttons |= (Bool(kLower, h) ? 1u : 0) << sh | (Bool(kUpper, h) ? 2u : 0) << sh | (Bool(kStickClick, h) ? 4u : 0) << sh;
                const unsigned thumb = (Bool(kLowerTouch, h) ? 1u : 0) | (Bool(kUpperTouch, h) ? 2u : 0) | (Bool(kStickTouch, h) ? 4u : 0) | (Bool(kThumbRest, h) ? 8u : 0);
                const bool index = Bool(kTriggerTouch, h);
                s->Touches |= (thumb | (index ? 0x10u : 0x20u) | (thumb ? 0 : 0x40u)) << sh;
            }
            if (Bool(kMenu, 0))
                s->Buttons |= 0x100000;
        }
    }
    const NLeq::STestInput test = NLeq::TestInput();
    s->Buttons |= test.buttons;
    s->Touches |= test.touches;
    for (int h = 0; h < 2; ++h) {
        if (test.analog) {
            s->IndexTriggerRaw[h] = test.trigger[h];
            s->HandTriggerRaw[h] = test.grip[h];
            s->ThumbstickRaw[h] = {test.stick[h][0], test.stick[h][1]};
        }
        const ovrVector2f_ raw = s->ThumbstickRaw[h];
        const float mag = sqrtf(raw.x * raw.x + raw.y * raw.y), k = mag > 0.24f ? fminf(1, (mag - 0.24f) / 0.76f) / mag : 0;
        s->Thumbstick[h] = {raw.x * k, raw.y * k};
        s->ThumbstickNoDeadzone[h] = raw;
        s->IndexTrigger[h] = s->IndexTriggerNoDeadzone[h] = s->IndexTriggerRaw[h];
        s->HandTrigger[h] = s->HandTriggerNoDeadzone[h] = s->HandTriggerRaw[h];
    }
    return 0;
}
int ovr_SubmitControllerVibration(ovrHmdStruct *, ovrControllerType_ hand, const ovrHapticsBuffer_ *b) {  // 8 bit amplitudes, 320 a second
    if (!gFocused || b->SamplesCount <= 0)
        return 0;
    unsigned sum = 0;
    for (int i = 0; i < b->SamplesCount; ++i)
        sum += ((const unsigned char *)b->Samples)[i];
    if (!sum)
        return 0;
    XrHapticActionInfo ai = {XR_TYPE_HAPTIC_ACTION_INFO, nullptr, gAction[kHaptic], gHandPath[hand == ovrControllerType_RTouch]};
    XrHapticVibration v = {XR_TYPE_HAPTIC_VIBRATION};
    v.amplitude = sum / (255.0f * b->SamplesCount);
    v.duration = b->SamplesCount * 1000000000ll / 320;
    v.frequency = XR_FREQUENCY_UNSPECIFIED;
    xrApplyHapticFeedback(gSession, &ai, (const XrHapticBaseHeader *)&v);
    return 0;
}
int ovr_GetAudioDeviceOutGuidStr(wchar_t *) { return -1; }
ovrDetectResult ovr_Detect(int) { return {1, 1, {}}; }
unsigned int ovr_GetTrackerCount(ovrHmdStruct *) { return 1; }
unsigned int ovr_GetConnectedControllerTypes(ovrHmdStruct *) {
    const NLeq::STestInput t = NLeq::TestInput();
    return (t.hand[0].on || Active(0) ? 1u : 0) | (t.hand[1].on || Active(1) ? 2u : 0);
}
int ovr_RecenterTrackingOrigin(ovrHmdStruct *) {  // yaw and position of the head become the origin
    SXrLock l;
    XrReferenceSpaceCreateInfo rs = {XR_TYPE_REFERENCE_SPACE_CREATE_INFO};
    rs.referenceSpaceType = XR_REFERENCE_SPACE_TYPE_LOCAL;
    rs.poseInReferenceSpace = Identity();
    XrSpace base = XR_NULL_HANDLE, next = XR_NULL_HANDLE;
    if (!gSession || !XR(xrCreateReferenceSpace(gSession, &rs, &base)))
        return -1;
    XrSpaceLocation loc = {XR_TYPE_SPACE_LOCATION};
    if (XR_SUCCEEDED(xrLocateSpace(gView, base, Now(), &loc)) && (loc.locationFlags & 3) == 3) {
        const XrQuaternionf q = loc.pose.orientation;
        const float yaw = atan2f(2 * (q.w * q.y + q.x * q.z), 1 - 2 * (q.x * q.x + q.y * q.y));
        rs.poseInReferenceSpace.orientation = {0, sinf(yaw / 2), 0, cosf(yaw / 2)};
        rs.poseInReferenceSpace.position = loc.pose.position;
        if (XR(xrCreateReferenceSpace(gSession, &rs, &next)))
            gLocal = next;  // the old space stays: another thread may use it now
    }
    xrDestroySpace(base);
    return 0;
}
}

// The faster CPU while levels load, and a second after. The system gives it for 45 s at a time and 20 % of the time an app runs. Property debug.leq.loadboost 0: not
volatile int NLeq::gLevelsLoading;
void NLeq::BoostWhileLoading(bool loading) {  // each frame, from the game thread
    static const bool off = [] {
        char prop[NLeq::kPropertySize] = "";
        return NLeq::Property("debug.leq.loadboost", prop) > 0 && !atoi(prop);
    }();
    static bool on;
    static int64_t started, seen;
    if (off || !gPerf || !gRunning)
        return;
    const int64_t now = Now(), second = 1000000000;
    if (loading)
        seen = now;
    const bool want = seen && now - seen < second && !(on && now - started > 40 * second);
    if (want == on || (want && now - started < 5 * second))
        return;
    on = want;
    if (on)
        started = now;
    const bool ok = XR(gPerf(gSession, XR_PERF_SETTINGS_DOMAIN_CPU_EXT, on ? XR_PERF_SETTINGS_LEVEL_BOOST_EXT : XR_PERF_SETTINGS_LEVEL_SUSTAINED_HIGH_EXT));
    Log("CPU boost %s%s", on ? "on, a level loads" : "off", ok ? "" : ": refused");
}
