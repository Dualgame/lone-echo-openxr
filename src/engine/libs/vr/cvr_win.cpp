#ifndef RAD_ASSERT_LOG
#define RAD_ASSERT_LOG(cond) do { do { } while (0); } while (0)
#endif
#ifdef LEQ_ANDROID
#include "leq_test.h"
#endif
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgrendertarget.h"
#include "engine/libs/gs/gstypes_win7.h"
#include "engine/libs/gs/leq_backend.h"
#include "engine/libs/threading/cthread.h"
#include <stddef.h>
#include "vr/cvr.h"
#include "engine/libs/gs/cgdisplay.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/gs/cgrendertexture.h"
#include "engine/libs/gs/cgs_win_xb1.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/numerics/c2ivector.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/threading/cwaitevent.h"
#include <d3d11_1.h>
struct ovrTextureSwapChainData;
namespace NRadEngine { enum ETextureFormat : int; }
namespace NRadEngine { struct SGRenderTarget; }
namespace NRadEngine {
struct SOVRTarget {
public:
    ::ovrTextureSwapChainData *swapchain = nullptr;
    ::NRadEngine::SGRenderTarget rendertargets[3];
    ::NRadEngine::SGTexture textures[3];
    int numtextures = 0;
    int currtexture = 0;
};
}
static_assert(sizeof(::NRadEngine::SOVRTarget) == 64, "sizeof NRadEngine::SOVRTarget");
static_assert(offsetof(::NRadEngine::SOVRTarget, swapchain) == 0, "offsetof NRadEngine::SOVRTarget::swapchain");
static_assert(offsetof(::NRadEngine::SOVRTarget, rendertargets) == 8, "offsetof NRadEngine::SOVRTarget::rendertargets");
static_assert(offsetof(::NRadEngine::SOVRTarget, textures) == 32, "offsetof NRadEngine::SOVRTarget::textures");
static_assert(offsetof(::NRadEngine::SOVRTarget, numtextures) == 56, "offsetof NRadEngine::SOVRTarget::numtextures");
static_assert(offsetof(::NRadEngine::SOVRTarget, currtexture) == 60, "offsetof NRadEngine::SOVRTarget::currtexture");
namespace NRadEngine {
class CVRTarget : public ::NRadEngine::CGRenderTarget {
public:
    void Initialize(unsigned __int64, unsigned __int64, ::NRadEngine::ETextureFormat);
    void SetRenderTarget(const ::NRadEngine::SGRenderTarget &);
};
}
static_assert(sizeof(::NRadEngine::CVRTarget) == 224, "sizeof NRadEngine::CVRTarget");
namespace NRadEngine {
class CVRSubmissionThread : public ::NRadEngine::CThread {
public:
protected:
    virtual const char *ThreadName() const { return "VR Submission Thread"; }
public:
    virtual void Main();
};
}
static_assert(sizeof(::NRadEngine::CVRSubmissionThread) == 40, "sizeof NRadEngine::CVRSubmissionThread");

#include "engine/libs/containers/cfixedqueue.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/gs/cgrendertargetmanager.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cquaternion.h"
#include <d3d10.h>
#include <dxgi.h>
#include <string.h>
#include <AK/SoundEngine/Common/AkSoundEngine.h>

struct ovrHmdStruct;
enum ovrEyeType_ : int { ovrEye_Left = 0, ovrEye_Right = 1, ovrEye_Count = 2 };
enum ovrErrorType_ : int { ovrError_DisplayLost = -6000 };
enum ovrProjectionModifier_ : int { ovrProjection_None = 0 };
enum ovrLayerType_ : int { ovrLayerType_Disabled = 0, ovrLayerType_EyeFov = 1, ovrLayerType_Quad = 3, ovrLayerType_EyeMatrix = 5 };
enum ovrHmdType_ : int { ovrHmd_None = 0 };
struct __declspec(align(4)) ovrQuatf_ { float x, y, z, w; };
struct __declspec(align(4)) ovrVector2f_ { float x, y; };
struct __declspec(align(4)) ovrVector3f_ { float x, y, z; };
struct __declspec(align(4)) ovrVector2i_ { int x, y; };
struct __declspec(align(4)) ovrSizei_ { int w, h; };
struct __declspec(align(4)) ovrRecti_ { ovrVector2i_ Pos; ovrSizei_ Size; };
struct __declspec(align(4)) ovrPosef_ { ovrQuatf_ Orientation; ovrVector3f_ Position; };
struct __declspec(align(4)) ovrFovPort_ { float UpTan, DownTan, LeftTan, RightTan; };
struct __declspec(align(4)) ovrMatrix4f_ { float M[4][4]; };
struct __declspec(align(8)) ovrGraphicsLuid_ { char Reserved[8]; };
struct __declspec(align(8)) ovrPoseStatef_ {
    ovrPosef_ ThePose;
    ovrVector3f_ AngularVelocity;
    ovrVector3f_ LinearVelocity;
    ovrVector3f_ AngularAcceleration;
    ovrVector3f_ LinearAcceleration;
    char pad0[4];
    double TimeInSeconds;
};
struct __declspec(align(8)) ovrTrackingState_ {
    ovrPoseStatef_ HeadPose;
    unsigned int StatusFlags;
    ovrPoseStatef_ HandPoses[2];
    unsigned int HandStatusFlags[2];
    ovrPosef_ CalibratedOrigin;
};
struct ovrTrackerPose_ {
    unsigned int TrackerFlags;
    ovrPosef_ Pose;
    ovrPosef_ LeveledPose;
    char pad0[4];
};
struct __declspec(align(4)) ovrEyeRenderDesc_ {
    ovrEyeType_ Eye;
    ovrFovPort_ Fov;
    ovrRecti_ DistortedViewport;
    ovrVector2f_ PixelsPerTanAngleAtCenter;
    ovrVector3f_ HmdToEyeOffset;
};
struct __declspec(align(8)) ovrLayerHeader_ { ovrLayerType_ Type; unsigned int Flags; };
struct __declspec(align(8)) ovrLayerEyeFov_ {
    ovrLayerHeader_ Header;
    ovrTextureSwapChainData *ColorTexture[2];
    ovrRecti_ Viewport[2];
    ovrFovPort_ Fov[2];
    ovrPosef_ RenderPose[2];
    double SensorSampleTime;
};
struct __declspec(align(4)) ovrViewScaleDesc_ { ovrVector3f_ HmdToEyeOffset[2]; float HmdSpaceToWorldScaleInMeters; };
struct __declspec(align(8)) ovrHmdDesc_ {
    ovrHmdType_ Type;
    char pad0[4];
    char ProductName[64];
    char Manufacturer[64];
    short VendorId;
    short ProductId;
    char SerialNumber[24];
    short FirmwareMajor;
    short FirmwareMinor;
    unsigned int AvailableHmdCaps;
    unsigned int DefaultHmdCaps;
    unsigned int AvailableTrackingCaps;
    unsigned int DefaultTrackingCaps;
    ovrFovPort_ DefaultEyeFov[2];
    ovrFovPort_ MaxEyeFov[2];
    ovrSizei_ Resolution;
    float DisplayRefreshRate;
    char pad1[4];
};
enum ovrControllerType_ : int { ovrControllerType_None = 0, ovrControllerType_LTouch = 1, ovrControllerType_RTouch = 2, ovrControllerType_Touch = 3 };
enum ovrTextureType_ : int { ovrTexture_2D = 0 };
enum ovrTextureFormat_ : int { OVR_FORMAT_R8G8B8A8_UNORM_SRGB = 5, OVR_FORMAT_R11G11B10_FLOAT = 25 };
enum ovrTextureBindFlags_ : int { ovrTextureBind_DX_RenderTarget = 1 };
enum ovrStatusBits_ : int { ovrStatus_PositionTracked = 2 };
enum ovrHapticsBufferSubmitMode_ : int { ovrHapticsBufferSubmit_Enqueue = 0 };
struct __declspec(align(8)) ovrInitParams_ {
    unsigned int Flags;
    unsigned int RequestedMinorVersion;
    void (*LogCallback)(unsigned __int64, int, const char *);
    unsigned __int64 UserData;
    unsigned int ConnectionTimeoutMS;
    char pad0[4];
};
struct ovrErrorInfo_ { int Result; char ErrorString[512]; };
struct ovrSessionStatus_ { char IsVisible, HmdPresent, HmdMounted, DisplayLost, ShouldQuit, ShouldRecenter; };
struct ovrInputState_ {
    double TimeInSeconds;
    unsigned int Buttons;
    unsigned int Touches;
    float IndexTrigger[2];
    float HandTrigger[2];
    ovrVector2f_ Thumbstick[2];
    ovrControllerType_ ControllerType;
    float IndexTriggerNoDeadzone[2];
    float HandTriggerNoDeadzone[2];
    ovrVector2f_ ThumbstickNoDeadzone[2];
    float IndexTriggerRaw[2];
    float HandTriggerRaw[2];
    ovrVector2f_ ThumbstickRaw[2];
};
struct ovrHapticsBuffer_ { const void *Samples; int SamplesCount; ovrHapticsBufferSubmitMode_ SubmitMode; };
struct ovrTextureSwapChainDesc_ {
    ovrTextureType_ Type;
    ovrTextureFormat_ Format;
    int ArraySize;
    int Width;
    int Height;
    int MipLevels;
    int SampleCount;
    char StaticImage;
    unsigned int MiscFlags;
    unsigned int BindFlags;
};
static_assert(sizeof(ovrInitParams_) == 32, "sizeof ovrInitParams_");
static_assert(sizeof(ovrErrorInfo_) == 516, "sizeof ovrErrorInfo_");
static_assert(sizeof(ovrSessionStatus_) == 6, "sizeof ovrSessionStatus_");
static_assert(sizeof(ovrInputState_) == 120, "sizeof ovrInputState_");
static_assert(sizeof(ovrHapticsBuffer_) == 16, "sizeof ovrHapticsBuffer_");
static_assert(sizeof(ovrTextureSwapChainDesc_) == 40, "sizeof ovrTextureSwapChainDesc_");
static_assert(sizeof(ovrTrackingState_) == 312, "sizeof ovrTrackingState_");
static_assert(sizeof(ovrTrackerPose_) == 64, "sizeof ovrTrackerPose_");
static_assert(sizeof(ovrEyeRenderDesc_) == 56, "sizeof ovrEyeRenderDesc_");
#ifdef LEQ_BOTH
namespace NLeq { bool NewFov(ovrFovPort_ *eyes); float EyeSeparation(); }  // leq_ovr.cpp
#endif
static_assert(sizeof(ovrLayerEyeFov_) == 152, "sizeof ovrLayerEyeFov_");
static_assert(sizeof(ovrViewScaleDesc_) == 28, "sizeof ovrViewScaleDesc_");
static_assert(sizeof(ovrHmdDesc_) == 264, "sizeof ovrHmdDesc_");
extern "C" {
void ovr_Shutdown();
void ovr_Destroy(ovrHmdStruct *);
double ovr_GetPredictedDisplayTime(ovrHmdStruct *, __int64);
ovrTrackingState_ ovr_GetTrackingState(ovrHmdStruct *, double, char);
ovrTrackerPose_ ovr_GetTrackerPose(ovrHmdStruct *, unsigned int);
void ovr_CalcEyePoses(ovrPosef_, const ovrVector3f_ *, ovrPosef_ *);
char ovr_SetInt(ovrHmdStruct *, const char *, int);
char ovr_SetBool(ovrHmdStruct *, const char *, char);
ovrSizei_ ovr_GetFovTextureSize(ovrHmdStruct *, ovrEyeType_, ovrFovPort_, float);
int ovr_GetTextureSwapChainCurrentIndex(ovrHmdStruct *, ovrTextureSwapChainData *, int *);
int ovr_CommitTextureSwapChain(ovrHmdStruct *, ovrTextureSwapChainData *);
void ovr_DestroyTextureSwapChain(ovrHmdStruct *, ovrTextureSwapChainData *);
int ovr_SubmitFrame(ovrHmdStruct *, __int64, const ovrViewScaleDesc_ *, const ovrLayerHeader_ *const *, unsigned int);
ovrMatrix4f_ ovrMatrix4f_Projection(ovrFovPort_, float, float, unsigned int);
int ovr_Initialize(const ovrInitParams_ *);
void ovr_GetLastErrorInfo(ovrErrorInfo_ *);
int ovr_Create(ovrHmdStruct **, ovrGraphicsLuid_ *);
ovrHmdDesc_ ovr_GetHmdDesc(ovrHmdStruct *);
int ovr_GetSessionStatus(ovrHmdStruct *, ovrSessionStatus_ *);
ovrEyeRenderDesc_ ovr_GetRenderDesc(ovrHmdStruct *, ovrEyeType_, ovrFovPort_);
int ovr_GetInputState(ovrHmdStruct *, ovrControllerType_, ovrInputState_ *);
int ovr_GetAudioDeviceOutGuidStr(wchar_t *);
int ovr_SubmitControllerVibration(ovrHmdStruct *, ovrControllerType_, const ovrHapticsBuffer_ *);
int ovr_CreateTextureSwapChainDX(ovrHmdStruct *, IUnknown *, const ovrTextureSwapChainDesc_ *, ovrTextureSwapChainData **);
int ovr_GetTextureSwapChainLength(ovrHmdStruct *, ovrTextureSwapChainData *, int *);
int ovr_GetTextureSwapChainBufferDX(ovrHmdStruct *, ovrTextureSwapChainData *, int, IID, void **);
}

namespace NRadEngine {
struct SSubmitData {
    unsigned int frameidx = static_cast<unsigned int>(-1);
    ::ovrEyeRenderDesc_ eyerenderdesc[2];
    unsigned int displaylost = 0;
    ::ovrLayerEyeFov_ eyelayer;
    const CGDisplay *display = nullptr;
    SGRenderTarget eyetarget;
    const CGRenderTexture *fakedisplay = nullptr;
    void Refresh();
};
static_assert(sizeof(SSubmitData) == 296, "sizeof NRadEngine::SSubmitData");
static_assert(offsetof(SSubmitData, eyelayer) == 0x78, "offsetof NRadEngine::SSubmitData::eyelayer");
static_assert(offsetof(SSubmitData, fakedisplay) == 0x120, "offsetof NRadEngine::SSubmitData::fakedisplay");

extern CGSContext gContext;
static ::ovrHmdStruct *gSession = NULL;
::ovrHapticsBuffer_ leftbuffer;
::ovrHapticsBuffer_ rightbuffer;
static ID3D11Query *gFlushQuery = NULL;
static ID3DDeviceContextState *gD3D10State = NULL;
static ID3D11DeviceContext1 *gDevCtxt1 = NULL;
static unsigned int gEnableHeadTracking = 1;
static unsigned int gUseOverlappedSubmission = 1;
static double prevtime = -1.0;
static double currtime = -1.0;
static double deltatime = 1.0 / 90.0;
static double mindelta = 1.0 / 270.0;
static ::ovrHmdDesc_ gHmdDesc;
static ::ovrGraphicsLuid_ gGraphicsLuid;
static ::ovrTrackingState_ gTrackingState;
static ::ovrTrackingState_ gPrevTrackingState;
static ::ovrTrackingState_ gTrackingStateNoPredict;
static ::ovrTrackerPose_ gTrackerPose;
static ::ovrInputState_ gInputState;
static ::ovrSessionStatus_ gSessionStatus;
static float gPrevIndexTrigger[2];
static unsigned int gIndexTriggerDigital[2];
static float gPrevHandTrigger[2];
static unsigned int gHandTriggerDigital[2];
static ::ovrEyeRenderDesc_ gEyeRenderDesc[2];
static C2iVector gRTSizeOverride(0, 0);
static C2iVector gLeftRTSize(0, 0);
static C2iVector gRightRTSize(0, 0);
static SOVRTarget gEyeTarget;
static ::ovrPosef_ gEyeRenderPose[2];
static unsigned __int64 gInitCount;
static unsigned int gEnableQueueAhead = 1;

static int gPerfHUDMode;
static unsigned int kPerfHudModeChangedThisFrame;
static double untrackedhandtime[2];
static C3Vector untrackedvelestimate[2] = {C3Vector(0.0f, 0.0f, 0.0f), C3Vector(0.0f, 0.0f, 0.0f)};
static unsigned char gVibrationSamplesLeft[256];
static unsigned char gVibrationSamplesRight[256];
static ::ovrLayerEyeFov_ gEyeLayer;
static const CGDisplay *gDisplay;
static const CGRenderTexture *gFakeDisplay;
static unsigned int gFrameIndex;
static CFixedQueue<C3Vector, 45> gTouchAccelerationHistory[2];
static CFixedQueue<C3Vector, 45> gTouchVelocityHistory[2];
static CFixedQueue<C3Vector, 45> gTouchNoPredVelocityHistory[2];
static CFixedQueue<C3Vector, 45> gTouchAngularVelocityHistory[2];
static CFixedQueue<C3Vector, 45> gTouchNoPredAngularVelocityHistory[2];
static CFixedQueue<C3Vector, 45> gTouchPositionHistory[2];
static unsigned int gSubmissionPending;
static unsigned int gFlushBeforeSubmit;
static unsigned int gDisplayLost;
static __int64 gDisplayLostCounter;

extern const unsigned __int64 kEnableVRLogging;
extern const unsigned __int64 kEnableVRUntrackedVelocities;
extern const float kUntrackedVelocitiesIntegrateTime;
extern const float kUntrackedVelocitiesBlendOutTime;
extern const float kUntrackedVelocitiesMaxMag;
extern const float kVRTriggerDigitalDistance;
extern const float kVRTriggerDigitalDeadzone;
extern const CSymbol64 kViewportTarget;
extern const CSymbol64 kBackBuffer;

void CVRTarget::Initialize(unsigned __int64 width_, unsigned __int64 height_, ETextureFormat format_)
{
    width = width_;
    height = height_;
    arraysize = 1;
    name = kViewportTarget;
    format = format_;
}
void CVRTarget::SetRenderTarget(const SGRenderTarget &target) { rt = target; }
static CVRTarget gVRTarget;
#ifdef LEQ_ANDROID
static unsigned int gEnablePresent = 0;
#else
static unsigned int gEnablePresent = 1;
#endif
static unsigned int gReQueryTrackerPos = 1;
static unsigned int gSubmitToOVR = 1;
static SSubmitData gSubmitData;
static CWaitEvent gSubmissionRequestEvent;
static CWaitEvent gSubmissionDoneEvent;
}

namespace NRadEngine {
void SSubmitData::Refresh()
{
    frameidx = gFrameIndex;
    eyerenderdesc[0] = gEyeRenderDesc[0];
    eyerenderdesc[1] = gEyeRenderDesc[1];
    eyelayer = gEyeLayer;

    const C2iVector vpsize = CGRenderConfig::ViewportSize(0, CVR::RTSize());
    const ::ovrRecti_ leftvp = { { 0, 0 }, { vpsize.x / 2, vpsize.y } };
    const ::ovrRecti_ rightvp = { { vpsize.x / 2, 0 }, { vpsize.x / 2, vpsize.y } };
    eyelayer.Viewport[0] = leftvp;
    eyelayer.Viewport[1] = rightvp;
#ifdef LEQ_ANDROID
    ::NLeq::DrawnSize(vpsize.x, vpsize.y);
#endif

    display = gDisplay;
    eyetarget = gEyeTarget.rendertargets[gEyeTarget.currtexture];
    fakedisplay = gFakeDisplay;
    displaylost = gDisplayLost;
}
}

namespace NRadEngine {
static void LogCallback(unsigned __int64 userData, int level, const char *message)
{
    if (message == nullptr)
        return;
    const unsigned __int64 kMaxLength = 4096;
    CFixedStringT<kMaxLength> str;
    for (unsigned __int64 i = 0; i < kMaxLength; ++i)
    {
        if (message[i] == '\0' || str.Length() >= kMaxLength - 2)
            break;
        if (message[i] == '%')
        {
            str.Append('%');
            str.Append('%');
        }
        else
            str.Append(message[i]);
    }
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, str.Ascii()); } while (0);
}
}

namespace NRadEngine {
static C3Vector GetTouchVelocity(unsigned __int64 hand, unsigned int predicted)
{
    const ::ovrVector3f_ t = predicted ? gTrackingState.HandPoses[hand].LinearVelocity : gTrackingStateNoPredict.HandPoses[hand].LinearVelocity;
    C3Vector vel(t.x, t.y, t.z);
    vel.x *= -1.0f;
    vel.z *= -1.0f;
    return vel;
}

static C3Vector GetTouchAcceleration(unsigned __int64 hand, unsigned int predicted)
{
    const ::ovrVector3f_ t = predicted ? gTrackingState.HandPoses[hand].LinearAcceleration : gTrackingStateNoPredict.HandPoses[hand].LinearAcceleration;
    C3Vector accel(t.x, t.y, t.z);
    accel.x *= -1.0f;
    accel.z *= -1.0f;
    return accel;
}

static C3Vector GetTouchAngularVelocity(unsigned __int64 hand, unsigned int predicted)
{
    const ::ovrQuatf_ q = predicted ? gTrackingState.HandPoses[hand].ThePose.Orientation : gTrackingStateNoPredict.HandPoses[hand].ThePose.Orientation;
    const CQuaternion orient(q.w, q.x, q.y, q.z);
    const ::ovrVector3f_ t = predicted ? gTrackingStateNoPredict.HandPoses[hand].AngularVelocity : gTrackingState.HandPoses[hand].AngularVelocity;
    C3Vector vel(t.x, t.y, t.z);
    vel = vel * orient;
    vel.x *= -1.0f;
    vel.z *= -1.0f;
    return vel;
}
}

namespace NRadEngine {
static C3Vector BlendVelocityHistory(const CFixedQueue<C3Vector, 45> &velhistory, float duration)
{
    if (velhistory.IsEmpty())
        return C3Vector::zero;
    if (duration < 1.1920929e-07f)
        return velhistory.GetLast();
    unsigned __int64 steps = CMath::Min(static_cast<unsigned __int64>(duration / (1.0f / 90.0f)), velhistory.Used());
    steps = CMath::Max(steps, static_cast<unsigned __int64>(1));
    C3Vector vel = C3Vector::zero;
    unsigned __int64 currstep = 0;
    unsigned int curridx = velhistory.GetLastIndex();
    while (currstep < steps && curridx != static_cast<unsigned int>(-1))
    {
        vel += velhistory.GetEntry(curridx);
        curridx = velhistory.GetPrevIndex(curridx);
        ++currstep;
    }
    vel = vel / static_cast<float>(steps);
    return vel;
}
}

namespace NRadEngine {
void leqVkMirror(const SGDisplay &display, const SGTexture &picture, unsigned int wait);  // cgsurfacemanager_vk.cpp
void leqVkShowMirror(const SGDisplay &display);
void DoVRSubmission()
{
#ifdef LEQ_ANDROID
    LEQ_ZONE("VR submission");
#endif
    if (gFlushBeforeSubmit)
    {
#ifdef LEQ_ANDROID
    LEQ_ZONE("wait for the GPU before submission");
#endif
#ifndef LEQ_VK
        if (!LeqVulkan())
        {
            gContext.immcontext->End(gFlushQuery);
            gContext.immcontext->Flush();
            while (gContext.immcontext->GetData(gFlushQuery, 0, 0, 0) != S_OK) {}
        }
#endif
    }

#ifndef LEQ_VK
    const bool mirror = LeqVulkan() && gEnablePresent;  // the copy goes into the frame that the headset gets
    if (mirror)
        leqVkMirror(gSubmitData.display->Display(), gSubmitData.fakedisplay->Texture(), CGRenderConfig::EnableVRVSync());
#endif
    if (!gSubmitData.displaylost && gSubmitToOVR)
        ovr_CommitTextureSwapChain(gSession, gSubmitData.eyelayer.ColorTexture[0]);

    ::ovrViewScaleDesc_ viewscaledesc;
    viewscaledesc.HmdSpaceToWorldScaleInMeters = 1.0f;
    viewscaledesc.HmdToEyeOffset[0] = gSubmitData.eyerenderdesc[0].HmdToEyeOffset;

    ::ovrLayerHeader_ *layerlist[2];
    layerlist[0] = &gSubmitData.eyelayer.Header;

    if (!gSubmitData.displaylost && gSubmitToOVR)
    {
        const int result = ovr_SubmitFrame(gSession, gSubmitData.frameidx, &viewscaledesc, layerlist, 1);
        if (result == ovrError_DisplayLost)
        {
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Oculus display lost, will attempt to re-connect."); } while (0);
            gSubmitData.displaylost = 1;
        }
    }

    const SGDisplay &display = gSubmitData.display->Display();
    const unsigned int syncinterval = CGRenderConfig::EnableVRVSync() ? 1 : 0;
    const EWindowMode wndmode = gSubmitData.display->WindowMode();
    const unsigned int flipmodelsupported = (unsigned int)gContext.flipmodelsupported;
    unsigned int presentflags = 0;
    if (!syncinterval && wndmode != eFullScreen && flipmodelsupported)
        presentflags |= 0x200;

#ifndef LEQ_VK
    if (mirror)
        leqVkShowMirror(display);
    if (!LeqVulkan() && gEnablePresent)
    {
        ID3D11ShaderResourceView *fakedisplaysrv = gSubmitData.fakedisplay->Texture().data;
        ID3D11Resource *fakedisplayres = 0;
        fakedisplaysrv->GetResource(&fakedisplayres);

        ID3D11RenderTargetView *displayrtv = gSubmitData.display->RenderTarget().data;
        ID3D11Resource *displayres = 0;
        displayrtv->GetResource(&displayres);

        gContext.immcontext->CopyResource(displayres, fakedisplayres);

        ID3DDeviceContextState *prevstate = 0;
        if (gDevCtxt1 && gD3D10State)
            gDevCtxt1->SwapDeviceContextState(gD3D10State, &prevstate);

        display.data->Present(syncinterval, presentflags);

        if (gDevCtxt1 && gD3D10State)
            gDevCtxt1->SwapDeviceContextState(prevstate, 0);

        if (prevstate)
        {
            prevstate->Release();
            prevstate = 0;
        }
        if (fakedisplayres)
        {
            fakedisplayres->Release();
            fakedisplayres = 0;
        }
        if (displayres)
        {
            displayres->Release();
            displayres = 0;
        }
    }
#endif
}
}

namespace NRadEngine {
inline void CVRSubmissionThread::Main()
{
    while (Running())
    {
        gSubmissionRequestEvent.WaitOnEvent((unsigned __int64)-1);
        if (Running())
            DoVRSubmission();
        gSubmissionDoneEvent.SignalEvent();
    }
}
}
namespace NRadEngine {
CVRSubmissionThread gSubmissionThread;
}

namespace NRadEngine {
static void SetAdapterFromLuid(::ovrGraphicsLuid_ luid)
{
    IDXGIFactory1 *factory = nullptr;
    HRESULT hr = CreateDXGIFactory1(IID_PPV_ARGS(&factory));
    if (FAILED(hr) || factory == nullptr)
    {
        do { if (factory) { factory->Release(); factory = nullptr; } } while (0);
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to create IDXGIFactory when assigning adapter index from LUID (%x)", hr); } while (0);
        return;
    }
    IDXGIAdapter1 *adapter = nullptr;
    unsigned int adapteridx = 0;
    while (factory->EnumAdapters1(adapteridx, &adapter) != DXGI_ERROR_NOT_FOUND)
    {
        DXGI_ADAPTER_DESC1 desc = {};
        adapter->GetDesc1(&desc);
        if (memcmp(&desc.AdapterLuid, &luid, sizeof(luid)) == 0)
        {
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "OVR is specifying adapter index %u (%ls) to create a D3D device", adapteridx, desc.Description); } while (0);
            CGRenderConfig::OverrideAdapterIndex(adapteridx);
            break;
        }
        ++adapteridx;
    }
}
}

namespace NRadEngine {
int CVR::Init()
{
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Initializing OVR session..."); } while (0);
    ::ovrInitParams_ params = { 0, 0, nullptr, 0, 0, "" };
    if (kEnableVRLogging)
        params.LogCallback = LogCallback;
    CFixedStringT<256> errmsghelp("\t    1) Is the service running?\n\t    2) Do you have the proper runtime installed?\n\t    3) Is your headset powered on and running?\n\t    4) Can you run the demo scene in the configuration utility?\n\t    5) Are your display drivers up to date?\n");
    int result = ovr_Initialize(&params);
    if (result < 0)
    {
        ::ovrErrorInfo_ info;
        ovr_GetLastErrorInfo(&info);
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to initialize OVR library: %s", info.ErrorString); } while (0);
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/vr/cvr_win.cpp", 594, RAD_SYM("OVRInitFail"),
                                          "Failed to initialize Oculus API (%i) - \n\n %s", result, errmsghelp.Ascii());
    }
    result = ovr_Create(&gSession, &gGraphicsLuid);
    if (result < 0)
    {
        ::ovrErrorInfo_ info;
        ovr_GetLastErrorInfo(&info);
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to create OVR session: %s", info.ErrorString); } while (0);
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/vr/cvr_win.cpp", 604, RAD_SYM("OVRInitFail"),
                                          "Failed to find/create the VR Device (%i) \n\n %s", result, errmsghelp.Ascii());
    }
    if (gInitCount == 0)
        SetAdapterFromLuid(gGraphicsLuid);
    gHmdDesc = ovr_GetHmdDesc(gSession);
    gSubmissionRequestEvent.Initialize(0, 0);
    gSubmissionDoneEvent.Initialize(0, 0);
    gSubmissionThread.Fork(0);
    CMemory::Fill(gVibrationSamplesLeft, 0, sizeof(gVibrationSamplesLeft));
    CMemory::Fill(gVibrationSamplesRight, 0, sizeof(gVibrationSamplesRight));
    leftbuffer.SubmitMode = ::ovrHapticsBufferSubmit_Enqueue;
    leftbuffer.SamplesCount = 0;
    leftbuffer.Samples = gVibrationSamplesLeft;
    rightbuffer.SubmitMode = ::ovrHapticsBufferSubmit_Enqueue;
    rightbuffer.SamplesCount = 0;
    rightbuffer.Samples = gVibrationSamplesRight;
    gFrameIndex = 0;
    gDisplayLost = 0;
    gSubmitData = SSubmitData();
    RefreshRTSize();
    ++gInitCount;
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Successfully initialized OVR session."); } while (0);
    return 0;
}
}

namespace NRadEngine {
void CVR::Shutdown()
{
    if (!gSession)
        return;

    ovr_Destroy(gSession);
    gSession = 0;
    ovr_Shutdown();

    gSubmissionThread.SetRunning(0);
    gSubmissionRequestEvent.SignalEvent();
    gSubmissionThread.Join(1);
    gSubmissionRequestEvent.Shutdown();
    gSubmissionDoneEvent.Shutdown();
}
}
namespace NRadEngine {
unsigned int CVR::Initialized() { return gSession != nullptr; }
}

namespace NRadEngine {
int CVR::InitGraphics(CGRenderTargetManager &rtmgr, const CGDisplay *display)
{
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Initializing OVR D3D components..."); } while (0);
    RAD_ASSERT_LOG(display != nullptr);
    gDisplay = display;
    const ::ovrFovPort_ eyefov[2] = { gHmdDesc.DefaultEyeFov[0], gHmdDesc.DefaultEyeFov[1] };
    gEyeRenderDesc[0] = ovr_GetRenderDesc(gSession, ::ovrEye_Left, eyefov[0]);
    gEyeRenderDesc[1] = ovr_GetRenderDesc(gSession, ::ovrEye_Right, eyefov[1]);
    RAD_RETURN_ON_ERROR(Resize(display->Size()));
    if (!rtmgr.FindRenderTarget(kViewportTarget))
        rtmgr.RegisterTarget(kViewportTarget, &gVRTarget, 1);
    gFakeDisplay = rtmgr.FindRenderTexture(kBackBuffer);
#ifndef LEQ_VK
    if (!LeqVulkan())
    {
        D3D11_QUERY_DESC querydesc;
        CMemory::Fill(&querydesc, 0, sizeof(querydesc));
        querydesc.Query = D3D11_QUERY_EVENT;
        querydesc.MiscFlags = 0;
        gContext.device->CreateQuery(&querydesc, &gFlushQuery);
        ID3D11Device1 *dev1 = nullptr;
        gContext.device->QueryInterface(IID_PPV_ARGS(&dev1));
        if (dev1)
        {
            const D3D_FEATURE_LEVEL featurelevels10[] = { D3D_FEATURE_LEVEL_10_0 };
            dev1->CreateDeviceContextState(0, featurelevels10, 1, D3D11_SDK_VERSION, __uuidof(ID3D10Device), nullptr, &gD3D10State);
            gContext.immcontext->QueryInterface(IID_PPV_ARGS(&gDevCtxt1));
            RAD_ASSERT_LOG(gDevCtxt1 != nullptr);
            do { if (dev1) { dev1->Release(); dev1 = nullptr; } } while (0);
        }
    }
#endif
    ovr_GetSessionStatus(gSession, &gSessionStatus);
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Successfully initialized OVR D3D components."); } while (0);
    return 0;
}
}

namespace NRadEngine {
void CVR::ShutdownGraphics()
{
    BeforeResize();

    if (gFlushQuery)
    {
        gFlushQuery->Release();
        gFlushQuery = 0;
    }

#ifndef LEQ_VK
    if (gDevCtxt1)
    {
        gDevCtxt1->Release();
        gDevCtxt1 = 0;
    }
#endif

    if (gD3D10State)
    {
        gD3D10State->Release();
        gD3D10State = 0;
    }
}
}

namespace NRadEngine {
void CVR::UpdateTracking()
{
    RAD_ASSERT_LOG(gSession != nullptr);
    ovr_GetSessionStatus(gSession, &gSessionStatus);
    const double predframetime = ovr_GetPredictedDisplayTime(gSession, gFrameIndex);
    gPrevTrackingState = gTrackingState;
    gTrackingState = ovr_GetTrackingState(gSession, predframetime, 1);
    gTrackingStateNoPredict = ovr_GetTrackingState(gSession, 0.0, 0);
    ovr_GetInputState(gSession, ::ovrControllerType_Touch, &gInputState);
    gTrackerPose = ovr_GetTrackerPose(gSession, 0);
    ovr_SubmitControllerVibration(gSession, ::ovrControllerType_LTouch, &leftbuffer);
    ovr_SubmitControllerVibration(gSession, ::ovrControllerType_RTouch, &rightbuffer);
    prevtime = currtime;
    currtime = predframetime;
    if (prevtime < 0.0)
        prevtime = currtime - 1.0 / 90.0;
    deltatime = CMath::Max(currtime - prevtime, mindelta);
    if (gFrameIndex == 0)
        gPrevTrackingState = gTrackingState;
    for (int i = 0; i < 2; ++i)
    {
        const float indextriggerval = gInputState.IndexTriggerRaw[i];
        const float handtriggerval = gInputState.HandTriggerRaw[i];
        if (indextriggerval < kVRTriggerDigitalDeadzone)
        {
            gIndexTriggerDigital[i] = 0;
            gPrevIndexTrigger[i] = kVRTriggerDigitalDeadzone;
        }
        else
        {
            const float indexdiff = gPrevIndexTrigger[i] - indextriggerval;
            if (CMath::Abs(indexdiff) > kVRTriggerDigitalDistance)
            {
                if (indexdiff < 0.0f)
                    gIndexTriggerDigital[i] = 1;
                else
                    gIndexTriggerDigital[i] = 0;
                gPrevIndexTrigger[i] = indextriggerval;
            }
        }
        if (indextriggerval > 1.0f - 2.3841858e-07f && gIndexTriggerDigital[i])
            gPrevIndexTrigger[i] = 1.0f;
        if (indextriggerval < 2.3841858e-07f && !gIndexTriggerDigital[i])
            gPrevIndexTrigger[i] = 0.0f;
        if (handtriggerval < kVRTriggerDigitalDeadzone)
        {
            gHandTriggerDigital[i] = 0;
            gPrevHandTrigger[i] = kVRTriggerDigitalDeadzone;
        }
        else
        {
            const float handdiff = gPrevHandTrigger[i] - handtriggerval;
            if (CMath::Abs(handdiff) > kVRTriggerDigitalDistance)
            {
                if (handdiff < 0.0f)
                    gHandTriggerDigital[i] = 1;
                else
                    gHandTriggerDigital[i] = 0;
                gPrevHandTrigger[i] = handtriggerval;
            }
        }
        if (handtriggerval > 1.0f - 2.3841858e-07f && gHandTriggerDigital[i])
            gPrevHandTrigger[i] = 1.0f;
        if (handtriggerval < 2.3841858e-07f && !gHandTriggerDigital[i])
            gPrevHandTrigger[i] = 0.0f;

        if (gTouchVelocityHistory[i].Full())
            gTouchVelocityHistory[i].Dequeue();
        if (gTouchAccelerationHistory[i].Full())
            gTouchAccelerationHistory[i].Dequeue();
        if (gTouchNoPredVelocityHistory[i].Full())
            gTouchNoPredVelocityHistory[i].Dequeue();
        if (gTouchAngularVelocityHistory[i].Full())
            gTouchAngularVelocityHistory[i].Dequeue();
        gTouchAngularVelocityHistory[i].Enqueue(GetTouchAngularVelocity(i, 1));
        if (gTouchNoPredAngularVelocityHistory[i].Full())
            gTouchNoPredAngularVelocityHistory[i].Dequeue();
        gTouchNoPredAngularVelocityHistory[i].Enqueue(GetTouchAngularVelocity(i, 0));

        if (!kEnableVRUntrackedVelocities || (gTrackingState.HandStatusFlags[i] & ::ovrStatus_PositionTracked) || gTouchVelocityHistory[i].IsEmpty())
        {
            gTouchAccelerationHistory[i].Enqueue(GetTouchAcceleration(i, 1));
            gTouchVelocityHistory[i].Enqueue(GetTouchVelocity(i, 1));
            gTouchNoPredVelocityHistory[i].Enqueue(GetTouchVelocity(i, 0));
            untrackedhandtime[i] = 0.0;
            untrackedvelestimate[i] = GetTouchVelocity(i, 0);
        }
        else
        {
            C3Vector velestimate = C3Vector::zero;
            C3Vector accelestimate = C3Vector::zero;
            if (untrackedhandtime[i] < kUntrackedVelocitiesIntegrateTime + 4.7683716e-07f)
            {
                untrackedvelestimate[i] = untrackedvelestimate[i] + gTouchAccelerationHistory[i].GetLast() * static_cast<float>(deltatime);
                const float maxmag = CMath::Max(kUntrackedVelocitiesMaxMag, gTouchVelocityHistory[i].GetLast().Mag());
                velestimate = untrackedvelestimate[i];
                if (velestimate.SquaredMag() > maxmag * maxmag)
                    velestimate = velestimate.Normalized() * maxmag;
                accelestimate = gTouchAccelerationHistory[i].GetLast();
            }
            else
            {
                float blendoutpct = static_cast<float>((untrackedhandtime[i] - kUntrackedVelocitiesIntegrateTime) / kUntrackedVelocitiesBlendOutTime);
                blendoutpct = CMath::Min(blendoutpct, 1.0f);
                velestimate = CMath::Lerp(blendoutpct, gTouchVelocityHistory[i].GetLast(), C3Vector::zero);
                accelestimate = C3Vector::zero;
            }
            gTouchVelocityHistory[i].Enqueue(velestimate);
            gTouchNoPredVelocityHistory[i].Enqueue(velestimate);
            gTouchAccelerationHistory[i].Enqueue(accelestimate);
            untrackedhandtime[i] += deltatime;
        }
    }
    const ::ovrVector3f_ hmdeyeviewoffset[2] = { gEyeRenderDesc[0].HmdToEyeOffset, gEyeRenderDesc[1].HmdToEyeOffset };
    ovr_CalcEyePoses(gTrackingState.HeadPose.ThePose, hmdeyeviewoffset, gEyeRenderPose);
}
}

namespace NRadEngine {
void CVR::BeginFrame()
{
    WaitForSubmission();

    const unsigned int prevdisplaylost = gDisplayLost;
    gDisplayLost = gSubmitData.displaylost;
    if (gDisplayLost)
    {
        if (!prevdisplaylost)
            gDisplayLostCounter = 100;
        else
            --gDisplayLostCounter;
    }

    if (gReQueryTrackerPos)
    {
        const double predframetime = ovr_GetPredictedDisplayTime(gSession, gFrameIndex);
        gTrackingState = ovr_GetTrackingState(gSession, predframetime, 1);
        gTrackerPose = ovr_GetTrackerPose(gSession, 0);

#ifdef LEQ_BOTH
        if (::NLeq::NewFov(gHmdDesc.DefaultEyeFov))  // the runtime tells it with the first picture, LibOVR did before
            for (int i = 0; i < 2; ++i)
                gEyeRenderDesc[i] = ovr_GetRenderDesc(gSession, i ? ::ovrEye_Right : ::ovrEye_Left, gHmdDesc.DefaultEyeFov[i]), gEyeLayer.Fov[i] = gEyeRenderDesc[i].Fov;
#endif
#if defined(LEQ_ANDROID) || defined(LEQ_BOTH)
        // One snapshot for both the view matrices and the poses sent to OpenXR.
        const float half = ::NLeq::EyeSeparation() * 0.5f;
        gEyeRenderDesc[0].HmdToEyeOffset.x = -half;
        gEyeRenderDesc[1].HmdToEyeOffset.x = half;
#endif
        const ::ovrVector3f_ hmdeyeviewoffset[2] = { gEyeRenderDesc[0].HmdToEyeOffset, gEyeRenderDesc[1].HmdToEyeOffset };
        ovr_CalcEyePoses(gTrackingState.HeadPose.ThePose, hmdeyeviewoffset, gEyeRenderPose);
    }

    if (kPerfHudModeChangedThisFrame)
    {
        ovr_SetInt(gSession, "PerfHudMode", gPerfHUDMode);
        kPerfHudModeChangedThisFrame = 0;
    }

    ovr_SetBool(gSession, "QueueAheadEnabled", gEnableQueueAhead ? 1 : 0);
    ovr_GetTextureSwapChainCurrentIndex(gSession, gEyeTarget.swapchain, &gEyeTarget.currtexture);
    gVRTarget.SetRenderTarget(RenderTarget());
}
}

namespace NRadEngine {
void CVR::EndFrame()
{
    gEyeLayer.RenderPose[0] = gEyeRenderPose[0];
    gEyeLayer.RenderPose[1] = gEyeRenderPose[1];

    gSubmitData.Refresh();

    // Vulkan: the recorder belongs to this thread, and the submission records the copy into the image of the headset
    if (!LeqVulkan() && gUseOverlappedSubmission)
    {
        gSubmissionPending = 1;
        gSubmissionRequestEvent.SignalEvent();
    }
    else
        DoVRSubmission();

    ++gFrameIndex;
}
}
namespace NRadEngine {
void CVR::WaitForSubmission()
{
    if (gSubmissionPending)
    {
#ifdef LEQ_ANDROID
    LEQ_ZONE("wait for the submission thread");
#endif
        gSubmissionDoneEvent.WaitOnEvent((unsigned __int64)-1);
        gSubmissionPending = 0;
    }
}
}

struct ovrDetectResult { char IsOculusServiceRunning; char IsOculusHMDConnected; char pad0_[6]; };
extern "C" {
ovrDetectResult ovr_Detect(int);
unsigned int ovr_GetTrackerCount(ovrHmdStruct *);
unsigned int ovr_GetConnectedControllerTypes(ovrHmdStruct *);
int ovr_RecenterTrackingOrigin(ovrHmdStruct *);
}
namespace NRadEngine {
extern const unsigned __int64 kEnableVRHeadTracking;
unsigned int CVR::Visible() { return gSessionStatus.IsVisible == 1; }
unsigned int CVR::ShouldRecenter() { return gSessionStatus.ShouldRecenter == 1; }
unsigned int CVR::ShouldQuit() { return gSessionStatus.ShouldQuit == 1; }
unsigned int CVR::WearingHeadset() { return gSessionStatus.HmdMounted == 1; }
unsigned int CVR::HeadsetConnected() { return gSessionStatus.HmdPresent == 1; }
unsigned int CVR::DisplayLost() { return gDisplayLost; }
unsigned int CVR::DeviceAvailable()
{
    if (gDisplayLostCounter > 0) return 0;
    const ::ovrDetectResult result = ovr_Detect(0);
    return result.IsOculusServiceRunning && result.IsOculusHMDConnected;
}
unsigned __int64 CVR::TrackerCount()
{
    return ovr_GetTrackerCount(gSession);
}
unsigned int CVR::TrackerConnected(unsigned __int64 tracker)
{
    return (ovr_GetTrackerPose(gSession, (unsigned int)tracker).TrackerFlags & 0x20) != 0;
}
unsigned int CVR::TrackerTracking(unsigned __int64 index) {
    return (ovr_GetTrackerPose(gSession, (unsigned int)index).TrackerFlags & 4) && (gTrackingState.StatusFlags & 2);
}
C3Vector CVR::TrackerPosition(unsigned __int64 index) {
    const ::ovrPosef_ pose = ovr_GetTrackerPose(gSession, (unsigned int)index).Pose;
    return C3Vector(-pose.Position.x, pose.Position.y, -pose.Position.z);
}
CQuaternion CVR::TrackerOrientation(unsigned __int64 index) {
    const ::ovrTrackerPose_ pose = ovr_GetTrackerPose(gSession, (unsigned int)index);
    CQuaternion result(pose.Pose.Orientation.w, pose.Pose.Orientation.x, pose.Pose.Orientation.y, pose.Pose.Orientation.z);
    CQuaternion rot;
    rot.FromEulerAngles(3.14159274f, 0.0f, 0.0f);
    result = rot * result;
    return result;
}
C3Vector CVR::TrackerLeveledPosition(unsigned __int64 index) {
    const ::ovrPosef_ pose = ovr_GetTrackerPose(gSession, (unsigned int)index).LeveledPose;
    return C3Vector(-pose.Position.x, pose.Position.y, -pose.Position.z);
}
CQuaternion CVR::TrackerLeveledOrientation(unsigned __int64 index) {
    const ::ovrTrackerPose_ pose = ovr_GetTrackerPose(gSession, (unsigned int)index);
    CQuaternion result(pose.LeveledPose.Orientation.w, pose.LeveledPose.Orientation.x, pose.LeveledPose.Orientation.y, pose.LeveledPose.Orientation.z);
    CQuaternion rot;
    rot.FromEulerAngles(3.14159274f, 0.0f, 0.0f);
    result = rot * result;
    return result;
}
CQuaternion CVR::Orientation() {
    if (!gSession || !kEnableVRHeadTracking || !gEnableHeadTracking) return CQuaternion();
    return CQuaternion(gTrackingState.HeadPose.ThePose.Orientation.w, -gTrackingState.HeadPose.ThePose.Orientation.x, gTrackingState.HeadPose.ThePose.Orientation.y,
        -gTrackingState.HeadPose.ThePose.Orientation.z);
}
C3Vector CVR::Position()
{
    if (gSession && kEnableVRHeadTracking && gEnableHeadTracking) {
        const ::ovrVector3f_ &position = gTrackingState.HeadPose.ThePose.Position;
        return C3Vector(-position.x, position.y, -position.z);
    }
    return C3Vector::zero;
}
}

namespace NRadEngine {
C44Matrix CVR::Projection(EEyeIdx eyeidx, float znear, float zfar)
{
    C44Matrix m;
    const ::ovrFovPort_ fov = gHmdDesc.DefaultEyeFov[eyeidx];
    const ::ovrMatrix4f_ proj = ovrMatrix4f_Projection(fov, znear, zfar, ovrProjection_None);
    CMemory::Copy(&m, &proj, sizeof(m));
    m = m.Transpose();

    const C4Vector xaxis = m.Row0();
    const C4Vector zaxis = m.Row2();
    m.Row0() = -xaxis;
    m.Row2() = -zaxis;
    return m;
}
}

namespace NRadEngine {
C44Matrix CVR::CombinedProjection(float znear, float zfar)
{
    const ::ovrFovPort_ &leftfov = gHmdDesc.DefaultEyeFov[0];
    const ::ovrFovPort_ &rightfov = gHmdDesc.DefaultEyeFov[1];

    ::ovrFovPort_ fov;
    fov.UpTan = CMath::Max(leftfov.UpTan, rightfov.UpTan);
    fov.DownTan = CMath::Max(leftfov.DownTan, rightfov.DownTan);
    fov.LeftTan = CMath::Max(leftfov.LeftTan, rightfov.LeftTan);
    fov.RightTan = CMath::Max(leftfov.RightTan, rightfov.RightTan);

    const ::ovrMatrix4f_ proj = ovrMatrix4f_Projection(fov, znear, zfar, ovrProjection_None);
    C44Matrix m;
    CMemory::Copy(&m, &proj, sizeof(m));
    m = m.Transpose();

    const C4Vector xaxis = m.Row0();
    const C4Vector zaxis = m.Row2();
    m.Row0() = -xaxis;
    m.Row2() = -zaxis;
    return m;
}
}
namespace NRadEngine {
C2iVector CVR::LeftRTSize() { return gLeftRTSize; }
}
namespace NRadEngine {
C2iVector CVR::RightRTSize() { return gRightRTSize; }
}
namespace NRadEngine {
C2iVector CVR::RTSize() { return gLeftRTSize * C2iVector(2, 1); }
}
namespace NRadEngine {
void CVR::SetRTSizeOverride(C2iVector size)
{
    gRTSizeOverride = size;
    RefreshRTSize();
}
}

namespace NRadEngine {
void CVR::RefreshRTSize()
{
    const float scale = CGRenderConfig::CustomViewportScale(0);

    if (gRTSizeOverride != C2iVector(0, 0))
    {
        gLeftRTSize = C2iVector(C2Vector(gRTSizeOverride) * scale);
        gRightRTSize = gLeftRTSize;
    }
    else if (!gSession)
    {
        const int w = (int)(1344.0f * scale);
        const int h = (int)(1600.0f * scale);
        gLeftRTSize = C2iVector(w, h);
        gRightRTSize = gLeftRTSize;
    }
    else
    {
        const ::ovrSizei_ leftrtsz = ovr_GetFovTextureSize(gSession, ovrEye_Left, gHmdDesc.DefaultEyeFov[0], scale);
        const ::ovrSizei_ rightrtsz = ovr_GetFovTextureSize(gSession, ovrEye_Right, gHmdDesc.DefaultEyeFov[1], scale);
        const C2iVector rtsize(CMath::Max(leftrtsz.w, rightrtsz.w), CMath::Max(leftrtsz.h, rightrtsz.h));
        gLeftRTSize = rtsize;
        gRightRTSize = rtsize;
    }
}
}
namespace NRadEngine {
unsigned int CVR::RTFormat() { return CGRenderConfig::UseFPVRTarget() ? 47 : 13; }
}
namespace NRadEngine {
float CVR::LeftEyeFovy()
{
    if (!gSession) return 1.3962634f;
    return CMath::ArcTan(gHmdDesc.DefaultEyeFov[0].UpTan) * 2.0f;
}
}
namespace NRadEngine {
C3Vector CVR::EyeOffset(EEyeIdx eye)
{
    return C3Vector(-gEyeRenderDesc[eye].HmdToEyeOffset.x, gEyeRenderDesc[eye].HmdToEyeOffset.y, -gEyeRenderDesc[eye].HmdToEyeOffset.z);
}
}
namespace NRadEngine {
void CVR::CalibrateOrigin()
{
    if (gSession) ovr_RecenterTrackingOrigin(gSession);
}
}
namespace NRadEngine {
SGRenderTarget CVR::RenderTarget() { return gEyeTarget.rendertargets[gEyeTarget.currtexture]; }
}
namespace NRadEngine {
SGTexture CVR::RenderTargetTexture()
{
    return gEyeTarget.textures[gEyeTarget.currtexture];
}
}
namespace NRadEngine {
SGRenderTarget CVR::HUDRenderTarget() { return SGRenderTarget(); }
}
namespace NRadEngine {
unsigned int CVR::HUDEnabled() { return 0; }
}
namespace NRadEngine {
unsigned int CVR::HUDVisible() { return 0; }
}

namespace NRadEngine {
void CVR::SetHUDVisible(unsigned int) {}
}

namespace NRadEngine {
void CVR::ResetHUDTransform() {}
}

namespace NRadEngine {
void leqVkEyeTarget(int index, C2iVector size, unsigned int format, SGRenderTarget &target, SGTexture &texture);  // cgsurfacemanager_vk.cpp
void leqVkDropEyeTarget(SGRenderTarget &target, SGTexture &texture);
}
namespace NRadEngine {
void CVR::BeforeResize()
{
    ::ovrTextureSwapChainData *swapchain = gEyeTarget.swapchain;
    if (swapchain)
    {
        if (LeqVulkan())
        {
            for (unsigned __int64 i = 0; i < 3; ++i)
                leqVkDropEyeTarget(gEyeTarget.rendertargets[i], gEyeTarget.textures[i]);
        }
        else
        {
            for (unsigned __int64 i = 0; i < 3; ++i)
                if (gEyeTarget.rendertargets[i].data) { gEyeTarget.rendertargets[i].data->Release(); gEyeTarget.rendertargets[i].data = 0; }
            for (unsigned __int64 i = 0; i < 3; ++i)
                if (gEyeTarget.textures[i].data) { gEyeTarget.textures[i].data->Release(); gEyeTarget.textures[i].data = 0; }
        }

        ovr_DestroyTextureSwapChain(gSession, swapchain);
        gEyeTarget.swapchain = 0;
    }

    gVRTarget.SetRenderTarget(SGRenderTarget());
}
}

namespace NRadEngine {
int CVR::Resize(C2iVector displaysize)
{
    RefreshRTSize();
    const C2iVector rtsize = RTSize();
    const C2iVector leftrtsize = LeftRTSize();
    const C2iVector rightrtsize = RightRTSize();

    ::ovrTextureSwapChainDesc_ swapdesc = {};
    swapdesc.Type = ::ovrTexture_2D;
    swapdesc.Format = CGRenderConfig::UseFPVRTarget() ? ::OVR_FORMAT_R11G11B10_FLOAT : ::OVR_FORMAT_R8G8B8A8_UNORM_SRGB;
    swapdesc.Width = rtsize.x;
    swapdesc.Height = rtsize.y;
    swapdesc.MipLevels = 1;
    swapdesc.ArraySize = 1;
    swapdesc.SampleCount = 1;
    swapdesc.StaticImage = 0;
    swapdesc.BindFlags = ::ovrTextureBind_DX_RenderTarget;
    int res = ovr_CreateTextureSwapChainDX(gSession, gContext.device, &swapdesc, &gEyeTarget.swapchain);
    if (res < 0)
    {
        ::ovrErrorInfo_ info;
        ovr_GetLastErrorInfo(&info);
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to create OVR D3D swap chain: %s", info.ErrorString); } while (0);
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/vr/cvr_win.cpp", 1619, RAD_SYM("OVRD3DFail"),
                                          "Failed to create OVR D3D swap chain (%i)", res);
    }
    ::ovrTextureSwapChainData *swapchain = gEyeTarget.swapchain;
    res = ovr_GetTextureSwapChainLength(gSession, swapchain, &gEyeTarget.numtextures);
    if (res != 0)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/vr/cvr_win.cpp", 1625, RAD_SYM("RAD:CODE ERROR"),
                                          "Failed to get OVR swap chain length (%i)", res);
    RAD_ASSERT_LOG(gEyeTarget.numtextures <= 3);
    for (int swpidx = 0; swpidx < gEyeTarget.numtextures; ++swpidx)
    {
        if (LeqVulkan())
        {
            leqVkEyeTarget(swpidx, rtsize, RTFormat(), gEyeTarget.rendertargets[swpidx], gEyeTarget.textures[swpidx]);
            continue;
        }
        ID3D11Texture2D *swaptexture = nullptr;
        res = ovr_GetTextureSwapChainBufferDX(gSession, swapchain, swpidx, IID_PPV_ARGS(&swaptexture));
        if (res != 0)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/vr/cvr_win.cpp", 1636, RAD_SYM("RAD:CODE ERROR"),
                                              "Failed to get OVR swap chain texture");
        ID3D11RenderTargetView *rtv = nullptr;
        gContext.device->CreateRenderTargetView(swaptexture, nullptr, &rtv);
        gEyeTarget.rendertargets[swpidx].data = rtv;
        ID3D11ShaderResourceView *srv = nullptr;
        gContext.device->CreateShaderResourceView(swaptexture, nullptr, &srv);
        gEyeTarget.textures[swpidx].data = srv;
        do { if (swaptexture) { swaptexture->Release(); swaptexture = nullptr; } } while (0);
    }
    gVRTarget.Initialize(rtsize.x, rtsize.y, static_cast<ETextureFormat>(RTFormat()));
    gVRTarget.SetRenderTarget(RenderTarget());

    const ::ovrRecti_ leftvp = { { 0, 0 }, { leftrtsize.x, leftrtsize.y } };
    const ::ovrRecti_ rightvp = { { leftrtsize.x, 0 }, { rightrtsize.x, rightrtsize.y } };
    gEyeLayer.Header.Type = ::ovrLayerType_EyeFov;
    gEyeLayer.Header.Flags = 0;
    gEyeLayer.ColorTexture[0] = gEyeTarget.swapchain;
    gEyeLayer.ColorTexture[1] = gEyeTarget.swapchain;
    gEyeLayer.Fov[0] = gEyeRenderDesc[0].Fov;
    gEyeLayer.Fov[1] = gEyeRenderDesc[1].Fov;
    gEyeLayer.Viewport[0] = leftvp;
    gEyeLayer.Viewport[1] = rightvp;
    return 0;
}
}
namespace NRadEngine {
C3Vector CVR::LeftHandPos(unsigned int predicted)
{
    const ::ovrVector3f_ position = predicted ? gTrackingState.HandPoses[0].ThePose.Position : gTrackingStateNoPredict.HandPoses[0].ThePose.Position;
    return C3Vector(-position.x, position.y, -position.z);
}
}
namespace NRadEngine {
C3Vector CVR::RightHandPos(unsigned int predicted)
{
    const ::ovrVector3f_ position = predicted ? gTrackingState.HandPoses[1].ThePose.Position : gTrackingStateNoPredict.HandPoses[1].ThePose.Position;
    return C3Vector(-position.x, position.y, -position.z);
}
}
namespace NRadEngine {
float CVR::LeftShoulder2Digital() { return gIndexTriggerDigital[0] ? 1.0f : 0.0f; }
}
namespace NRadEngine {
float CVR::RightShoulder2Digital() { return gIndexTriggerDigital[1] ? 1.0f : 0.0f; }
}
namespace NRadEngine {
float CVR::LeftShoulderDigital() { return gHandTriggerDigital[0] ? 1.0f : 0.0f; }
}
namespace NRadEngine {
float CVR::RightShoulderDigital() { return gHandTriggerDigital[1] ? 1.0f : 0.0f; }
}
namespace NRadEngine {
float CVR::LeftShoulder2Analog() { return gInputState.IndexTrigger[0]; }
}
namespace NRadEngine {
float CVR::RightShoulder2Analog() { return gInputState.IndexTrigger[1]; }
}
namespace NRadEngine {
float CVR::LeftShoulderAnalog() { return gInputState.HandTrigger[0]; }
}
namespace NRadEngine {
float CVR::RightShoulderAnalog() { return gInputState.HandTrigger[1]; }
}

namespace NRadEngine {
unsigned int CVR::ControllerCalibrated()
{
    return 1;
}
}
namespace NRadEngine {
unsigned int CVR::LeftTouchConnected()
{
    return (ovr_GetConnectedControllerTypes(gSession) & 1) != 0;
}
}
namespace NRadEngine {
unsigned int CVR::RightTouchConnected()
{
    return (ovr_GetConnectedControllerTypes(gSession) & 2) != 0;
}
}
namespace NRadEngine {
C3Vector CVR::LeftHandVel(float duration, unsigned int predicted)
{
    return BlendVelocityHistory(predicted ? gTouchVelocityHistory[0] : gTouchNoPredVelocityHistory[0], duration);
}
}
namespace NRadEngine {
C3Vector CVR::RightHandVel(float duration, unsigned int predicted)
{
    return BlendVelocityHistory(predicted ? gTouchVelocityHistory[1] : gTouchNoPredVelocityHistory[1], duration);
}
}
namespace NRadEngine {
C3Vector CVR::LeftHandAngularVel(float duration, unsigned int predicted)
{
    return BlendVelocityHistory(predicted ? gTouchAngularVelocityHistory[0] : gTouchNoPredAngularVelocityHistory[0], duration);
}
}

namespace NRadEngine {
C3Vector CVR::RightHandAngularVel(float duration, unsigned int predicted)
{
    return BlendVelocityHistory(predicted ? gTouchAngularVelocityHistory[1] : gTouchNoPredAngularVelocityHistory[1], duration);
}
}
namespace NRadEngine {
float CVR::RightAnalogStickX() { return gInputState.Thumbstick[1].x; }
}
namespace NRadEngine {
float CVR::RightAnalogStickY() { return gInputState.Thumbstick[1].y; }
}
namespace NRadEngine {
float CVR::LeftAnalogStickX() { return gInputState.Thumbstick[0].x; }
}
namespace NRadEngine {
float CVR::LeftAnalogStickY() { return gInputState.Thumbstick[0].y; }
}
namespace NRadEngine {
float CVR::FaceButton1() { return (gInputState.Buttons & 0x1) ? 1.0f : 0.0f; }
}
namespace NRadEngine {
float CVR::FaceButton2() { return (gInputState.Buttons & 0x2) ? 1.0f : 0.0f; }
}
namespace NRadEngine {
float CVR::FaceButton3() { return (gInputState.Buttons & 0x100) ? 1.0f : 0.0f; }
}
namespace NRadEngine {
float CVR::FaceButton4() { return (gInputState.Buttons & 0x200) ? 1.0f : 0.0f; }
}
namespace NRadEngine {
float CVR::LeftAnalogStickClick() { return (gInputState.Buttons & 0x400) ? 1.0f : 0.0f; }
}
namespace NRadEngine {
float CVR::RightAnalogStickClick() { return (gInputState.Buttons & 0x4) ? 1.0f : 0.0f; }
}
namespace NRadEngine {
float CVR::EnterButton() { return (gInputState.Buttons & 0x100000) ? 1.0f : 0.0f; }
}
namespace NRadEngine {
float CVR::LeftShoulder2Gesture() { return (gInputState.Touches & 0x1000) ? 1.0f : 0.0f; }
}
namespace NRadEngine {
float CVR::RightShoulder2Gesture() { return (gInputState.Touches & 0x10) ? 1.0f : 0.0f; }
}
namespace NRadEngine {
float CVR::LeftShoulder2Point() { return (gInputState.Touches & 0x2000) ? 1.0f : 0.0f; }
}
namespace NRadEngine {
float CVR::RightShoulder2Point() { return (gInputState.Touches & 0x20) ? 1.0f : 0.0f; }
}
namespace NRadEngine {
float CVR::FaceButton1Gesture() { return (gInputState.Touches & 0x1) ? 1.0f : 0.0f; }
}
namespace NRadEngine {
float CVR::FaceButton2Gesture() { return (gInputState.Touches & 0x2) ? 1.0f : 0.0f; }
}
namespace NRadEngine {
float CVR::FaceButton3Gesture() { return (gInputState.Touches & 0x100) ? 1.0f : 0.0f; }
}
namespace NRadEngine {
float CVR::FaceButton4Gesture() { return (gInputState.Touches & 0x200) ? 1.0f : 0.0f; }
}
namespace NRadEngine {
float CVR::LeftAnalogStickGesture() { return (gInputState.Touches & 0x400) ? 1.0f : 0.0f; }
}
namespace NRadEngine {
float CVR::RightAnalogStickGesture() { return (gInputState.Touches & 0x4) ? 1.0f : 0.0f; }
}
namespace NRadEngine {
float CVR::LeftAnalogStickGestureThumbUp() { return (gInputState.Touches & 0x4000) ? 1.0f : 0.0f; }
}
namespace NRadEngine {
float CVR::RightAnalogStickGestureThumbUp() { return (gInputState.Touches & 0x40) ? 1.0f : 0.0f; }
}

namespace NRadEngine {
CQuaternion CVR::LeftHandOrientation(unsigned int usePrediction) {
    if (!gSession) return CQuaternion();
    const ::ovrQuatf_ q = usePrediction ? gTrackingState.HandPoses[0].ThePose.Orientation : gTrackingStateNoPredict.HandPoses[0].ThePose.Orientation;
    return CQuaternion(q.w, -q.x, q.y, -q.z);
}
CQuaternion CVR::RightHandOrientation(unsigned int usePrediction) {
    if (!gSession) return CQuaternion();
    const ::ovrQuatf_ q = usePrediction ? gTrackingState.HandPoses[1].ThePose.Orientation : gTrackingStateNoPredict.HandPoses[1].ThePose.Orientation;
    return CQuaternion(q.w, -q.x, q.y, -q.z);
}
}
namespace NRadEngine {
void CVR::LeftHandBufferedVibration(const CTable<unsigned char> &samples)
{
    leftbuffer.SamplesCount = (int)samples.Used();
    CMemory::Copy(gVibrationSamplesLeft, samples.Get(), leftbuffer.SamplesCount);
}
}
namespace NRadEngine {
void CVR::RightHandBufferedVibration(const CTable<unsigned char> &samples)
{
    rightbuffer.SamplesCount = (int)samples.Used();
    CMemory::Copy(gVibrationSamplesRight, samples.Get(), rightbuffer.SamplesCount);
}
}

namespace NRadEngine {
double CVR::DeltaTime()
{
    return deltatime;
}
}

namespace NRadEngine {
void CVR::DetectRiftHeadphones(::AkInitSettings &initSettings, ::AkPlatformInitSettings &platformInitSettings) {
#ifndef LEQ_ANDROID  // OpenSL ES has one output
    wchar_t outStr[128];
    if (ovr_GetAudioDeviceOutGuidStr(outStr) >= 0) {
        initSettings.eMainOutputType = AkAPI_Wasapi;
        platformInitSettings.idAudioDevice = AK::GetDeviceIDFromName(outStr);
    }
#endif
}
}
