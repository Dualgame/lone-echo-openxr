// cgs_vk.cpp - the graphics device of the native Vulkan renderer; takes the place of cgs_win7.cpp and cgs_win_xb1.cpp with LEQ_VK.
#ifdef LEQ_ANDROID
#include "leq_win.h"
#include "leq_prof.h"
#else
#include "../../../../port/vk/leq_vk_recorder.h"
#include "../../../../port/win/leq_vk_context_win.h"
#endif
#include "leq_platform.h"
#include "gs/leq_backend.h"
#include "gs/cgs.h"
#include "gs/cgrenderconfig.h"
#include "gs/cgs_win_xb1.h"
#include "gs/cgstatecache_win7.h"
#include "gs/gstypes_win7.h"
#include "gs/gstypes.h"
#include "error/cerrmsg.h"
#include "error/errormacros.h"
#include "essentials/callocatorselect.h"
#include "essentials/cglobal.h"
#include "os/csysinfo.h"
#include "profile/ctimer.h"
#include "vr/cvr.h"
#include <d3d11.h>

namespace NRadEngine {
// Used by name in the VR code. Its D3D11 pointers stay null here: whoever still draws through them shows up at once.
#ifdef LEQ_BOTH
extern CGSContext gContext;  // these three: cgs_win7.cpp
extern CTimer gFrameTimer;
extern unsigned __int64 gFrameTime;
#else
CGSContext gContext;
static CTimer gFrameTimer;
static unsigned __int64 gFrameTime;
#endif

int CGS::LEQ_FORK(Initialize)(void *)
{
#ifdef LEQ_BOTH
    std::string error;
    if (!NLeqVk::CreateDevicePlain(error))  // without a headset; else OpenXR has made it already
        return CErrMsg::CreateAndAddError(__FILE__, __LINE__, RAD_SYM("RAD:CODE ERROR"), "No Vulkan device: %s", error.c_str());
#endif
    adaptercount = 1;
    adapternames[0].SPrintF("%s", NLeqVk::Device().properties.deviceName);
    CSysInfo::SetAdapterName(adapternames[0]);
    CSysInfo::SetGPUType(eGPUTypeUnknown);
    // The headset is the only display; the game asks for the count and for one mode
    SGDisplayMode mode;
    mode.width = 3360, mode.height = 1760, mode.refreshnumerator = 72, mode.refreshdenominator = 1;
    SGDisplayModeRange range;
    range.first = 0, range.count = 1;
    displaynames[0].SPrintF("Headset");
    InitializeDisplayModes(&mode, 1, &range, 1);
    CGRenderConfig::SetTargetFSDisplayMode(mode);
    {
        CSystemAllocatorSelect sel_;
        CGlobal<CGStateCache> statecache(RAD_NEW(CGStateCache));
        statecache->Initialize();
    }
    RAD_RETURN_ON_ERROR(InitCommon());
#ifdef LEQ_BOTH
    mainthreadcontext.data = NLeqVk::Context();  // the recorder behind the interface
#else
    mainthreadcontext.data = static_cast<ID3D11DeviceContext *>(&NLeqVk::Recorder());  // the same object: the type only has the name that the engine uses
#endif
    NLeqVk::gBeforeSubmit = [] { NLeqVk::Recorder().Finish(); };
    gFrameTimer.RememberMicroSeconds();
    ::NLeq::Log("vk: graphics system started");
    return 0;
}

int CGS::LEQ_FORK(Shutdown)()
{
    RAD_CHECK(ShutdownCommon());
    CSystemAllocatorSelect sel_;
    CGlobal<CGStateCache> statecache(nullptr);
    if (CGlobal<CGStateCache>::Instance()) {
        statecache->Shutdown();
        RAD_DELETE(CGlobal<CGStateCache>::Instance());
        CGlobal<CGStateCache>::UnselectInstance();
    }
    return 0;
}

// One queue and one recorder: a compute context is the main one
void CGS::LEQ_FORK(InitializeComputeContext)(CGSComputeContext &context, unsigned __int64, const char *, SGThreadContext *gfxctxt, unsigned int) { context.data = gfxctxt ? gfxctxt->data : mainthreadcontext.data; }
void CGS::LEQ_FORK(ShutdownComputeContext)(CGSComputeContext &context) { context.data = nullptr; }

#ifdef LEQ_ANDROID
void CGS::LEQ_FORK(PushMarker)(SGThreadContext &context, const char *name) { ::NLeq::ProfGpuBegin(context.data, name); }
void CGS::LEQ_FORK(PushMarker)(CGSComputeContext &context, const char *name) { ::NLeq::ProfGpuBegin(context.data, name); }
void CGS::LEQ_FORK(PopMarker)(SGThreadContext &context) { ::NLeq::ProfGpuEnd(context.data); }
void CGS::LEQ_FORK(PopMarker)(CGSComputeContext &context) { ::NLeq::ProfGpuEnd(context.data); }
#else  // the profiler of the port is not in the PC exe
void CGS::LEQ_FORK(PushMarker)(SGThreadContext &, const char *) {}
void CGS::LEQ_FORK(PushMarker)(CGSComputeContext &, const char *) {}
void CGS::LEQ_FORK(PopMarker)(SGThreadContext &) {}
void CGS::LEQ_FORK(PopMarker)(CGSComputeContext &) {}
#endif

void CGS::LEQ_FORK(GpuYield)() {}
void CGS::LEQ_FORK(FlushGPU)()
{
    if (CGRenderConfig::VREnabled())
        CVR::WaitForSubmission();
}
unsigned int CGS::LEQ_FORK(DisplayIndexFromRectangle)(const CQuad &) { return 0; }

void CGS::LEQ_FORK(BeginFrame)() {}
void CGS::LEQ_FORK(EndFrame)(SGThreadContext **, unsigned __int64, CGSComputeContext **, EComputePipe *, unsigned __int64, SGDisplay *)
{
    gFrameTime = gFrameTimer.DeltaMicroSeconds();
    gFrameTimer.RememberMicroSeconds();
    ++currframe;
}
unsigned __int64 CGS::LEQ_FORK(FrameTimeBeforeSync)() { return gFrameTime; }
}
