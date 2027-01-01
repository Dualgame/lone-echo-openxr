#pragma once

#include "engine/libs/containers/cfixedstring.h"
#include <stddef.h>
namespace NRadEngine { struct SGDisplayMode; }
namespace NRadEngine { struct SGDisplayModeRange; }
namespace NRadEngine { class CGBufferPool; }
namespace NRadEngine { class CDeferredMethodQueue; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { class CGSComputeContext; }
namespace NRadEngine { struct SGDisplay; }
namespace NRadEngine { class CQuad; }
namespace NRadEngine {
class CGS {
public:
    enum EComputePipe : int { eAsyncPipe = 0, eIOPipe = 1, eGfxComputePipe = 2, eGfxComputePipe2 = 3, eNumPipes = 4 };
    static const unsigned __int64 kMaxAdapters;
    static const unsigned __int64 kMaxDisplays;
private:
    static unsigned __int64 currframe;
    static unsigned int initialized;
    static ::NRadEngine::SGDisplayMode * displaymodes;
    static ::NRadEngine::SGDisplayModeRange * displaymoderanges;
    static unsigned __int64 displaycount;
    static unsigned __int64 adaptercount;
    static unsigned __int64 desktopmodeidx;
    static ::NRadEngine::CFixedStringT<128> adapternames[10];
    static ::NRadEngine::CFixedStringT<128> displaynames[16];
    static ::NRadEngine::CGBufferPool * bonecachepool;
    static ::NRadEngine::CGBufferPool * bonecacheprevpool;
    static ::NRadEngine::CGBufferPool * bonecachevect;
    static ::NRadEngine::CDeferredMethodQueue * deferredqueue;
    static ::NRadEngine::SGThreadContext mainthreadcontext;
    static int InitCommon();
    static int ShutdownCommon();
public:
    static const unsigned __int64 kBoneCurrSize = 48;
    static const unsigned __int64 kBonePrevSize = 48;
    static const unsigned __int64 kBoneVectSize = 36;
    static const unsigned __int64 kBoneSize = kBoneCurrSize + kBonePrevSize + kBoneVectSize;
    static int Initialize(void *);
    static int Shutdown();
    static unsigned int Initialized();
    static void InstallFactories();
    static void InstallFactoriesHeadless();
    static void UninstallFactories();
    static void InitializeDisplayModes(const ::NRadEngine::SGDisplayMode *, unsigned __int64, const ::NRadEngine::SGDisplayModeRange *, unsigned __int64);
    static void ShutdownDisplayModes();
    static void InitializeComputeContext(::NRadEngine::CGSComputeContext &, unsigned __int64, const char *, ::NRadEngine::SGThreadContext *, unsigned int);
    static void ShutdownComputeContext(::NRadEngine::CGSComputeContext &);
    static void *Context();
    static void SetInvokeImmediate();
    static void ClearInvokeImmediate();
    static void FlushDeferred();
    static void PushMarker(::NRadEngine::SGThreadContext &, const char *);
    static void PushMarker(::NRadEngine::CGSComputeContext &, const char *);
    static void PopMarker(::NRadEngine::SGThreadContext &);
    static void PopMarker(::NRadEngine::CGSComputeContext &);
    static unsigned int IsPIXAttached();
    static void BeginFrame();
    static void EndFrame(::NRadEngine::SGThreadContext * *, unsigned __int64, ::NRadEngine::CGSComputeContext * *, ::NRadEngine::CGS::EComputePipe *, unsigned __int64, ::NRadEngine::SGDisplay *);
    static unsigned __int64 FrameTimeBeforeSync();
    static unsigned __int64 FrameTimeAfterSync();
    static unsigned __int64 GetGPUMemoryAmount();
    static void LockBoneCaches();
    static void UnlockBoneCaches();
    static unsigned __int64 CurrentFrame();
    static unsigned __int64 CurrentGPUFrame();
    static unsigned int NeoMode();
    static void FlushGPU();
    static void GpuYield();
    static void SetAlwaysGpuYield(unsigned int);
    static ::NRadEngine::SGThreadContext & MainThreadContext();
    static ::NRadEngine::SGThreadContext & MainThreadContextNoLock();
    static void UnlockMainThreadContext();
    static void LockMainThreadContext();
    static ::NRadEngine::CGBufferPool & GetBoneCachePool();
    static ::NRadEngine::CGBufferPool & GetBonePrevCachePool();
    static ::NRadEngine::CGBufferPool & GetBoneVecCachePool();
    static ::NRadEngine::CDeferredMethodQueue & DeferredMethodQueue();
    static unsigned __int64 DisplayCount();
    static unsigned int DisplayIndexFromRectangle(const ::NRadEngine::CQuad &);
    static unsigned __int64 GetDisplayModes(unsigned __int64, const ::NRadEngine::SGDisplayMode * &);
    static ::NRadEngine::SGDisplayMode GetBestDisplayMode(unsigned __int64);
    static ::NRadEngine::SGDisplayMode GetInitialGuessDisplayMode(unsigned __int64, unsigned __int64 *);
    static const ::NRadEngine::CFixedStringT<128> & GetDisplayName(unsigned __int64);
    static unsigned __int64 AdapterCount();
    static const ::NRadEngine::CFixedStringT<128> & GetAdapterName(unsigned __int64);
    static unsigned int GetGPUClockSpeed();
#ifndef LEQ_ANDROID  // the Vulkan twins (leq_backend.h)
    static int Initialize_Vk(void *);
    static int Shutdown_Vk();
    static void InitializeComputeContext_Vk(::NRadEngine::CGSComputeContext &, unsigned __int64, const char *, ::NRadEngine::SGThreadContext *, unsigned int);
    static void ShutdownComputeContext_Vk(::NRadEngine::CGSComputeContext &);
    static void PushMarker_Vk(::NRadEngine::SGThreadContext &, const char *);
    static void PushMarker_Vk(::NRadEngine::CGSComputeContext &, const char *);
    static void PopMarker_Vk(::NRadEngine::SGThreadContext &);
    static void PopMarker_Vk(::NRadEngine::CGSComputeContext &);
    static void BeginFrame_Vk();
    static void EndFrame_Vk(::NRadEngine::SGThreadContext * *, unsigned __int64, ::NRadEngine::CGSComputeContext * *, ::NRadEngine::CGS::EComputePipe *, unsigned __int64, ::NRadEngine::SGDisplay *);
    static unsigned __int64 FrameTimeBeforeSync_Vk();
    static void FlushGPU_Vk();
    static void GpuYield_Vk();
    static unsigned int DisplayIndexFromRectangle_Vk(const ::NRadEngine::CQuad &);
#endif
};
}
static_assert(sizeof(::NRadEngine::CGS) == 1, "sizeof NRadEngine::CGS");
namespace NRadEngine {
struct SGMarker {
public:
    ::NRadEngine::SGThreadContext & ctxt;
    SGMarker(::NRadEngine::SGThreadContext &, const char *);
    ~SGMarker();
};
}
static_assert(sizeof(::NRadEngine::SGMarker) == 8, "sizeof NRadEngine::SGMarker");
namespace NRadEngine {
struct SGComputeMarker {
public:
    ::NRadEngine::CGSComputeContext & ctxt;
    SGComputeMarker(::NRadEngine::CGSComputeContext &, const char *);
    ~SGComputeMarker();
};
}
static_assert(sizeof(::NRadEngine::SGComputeMarker) == 8, "sizeof NRadEngine::SGComputeMarker");
namespace NRadEngine { extern const unsigned __int64 kBoneCacheMemory; }

namespace NRadEngine {
#ifdef LEQ_ANDROID  // the profiler of the port
inline SGMarker::SGMarker(SGThreadContext &context, const char *name) : ctxt(context) { if (::NLeq::Prof()) CGS::PushMarker(context, name); }
inline SGMarker::~SGMarker() { if (::NLeq::Prof()) CGS::PopMarker(ctxt); }
inline SGComputeMarker::SGComputeMarker(CGSComputeContext &context, const char *name) : ctxt(context) { if (::NLeq::Prof()) CGS::PushMarker(context, name); }
inline SGComputeMarker::~SGComputeMarker() { if (::NLeq::Prof()) CGS::PopMarker(ctxt); }
#else
inline SGMarker::SGMarker(SGThreadContext &context, const char *) : ctxt(context) {}
inline SGMarker::~SGMarker() {}
inline SGComputeMarker::SGComputeMarker(CGSComputeContext &context, const char *) : ctxt(context) {}
inline SGComputeMarker::~SGComputeMarker() {}
#endif
}

inline unsigned __int64 NRadEngine::CGS::CurrentFrame() { return currframe; }

#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/numerics/cmath.h"
namespace NRadEngine {
inline void ConvertRealsRGBToLinear(float &val)
{
    if (val <= 0.04045f)
        val = val / 12.92f;
    else
        val = CMath::Pow((val + 0.055f) / 1.055f, 2.4f);
}
inline C4Vector ConvertsRGBToLinear(C4Vector color)
{
    ConvertRealsRGBToLinear(color.x);
    ConvertRealsRGBToLinear(color.y);
    ConvertRealsRGBToLinear(color.z);
    return color;
}
}

inline unsigned int NRadEngine::CGS::Initialized() { return initialized; }

namespace NRadEngine {
inline const CFixedStringT<128> &CGS::GetAdapterName(unsigned __int64 idx) { return adapternames[idx]; }
inline unsigned __int64 CGS::AdapterCount() { return adaptercount; }
}

inline unsigned __int64 NRadEngine::CGS::CurrentGPUFrame() { return 4294967295; }
inline void NRadEngine::CGS::SetAlwaysGpuYield(unsigned int) {}
