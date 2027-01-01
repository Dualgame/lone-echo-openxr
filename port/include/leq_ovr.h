// The part of the LibOVR 1.12 API that src/engine/libs/vr/cvr_win.cpp uses: a copy of the declarations there. leq_ovr.cpp implements it over OpenXR.
#pragma once
#include <unknwn.h>
struct ovrTextureSwapChainData;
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
    ovrPosef_ ThePose;                 // +0x0
    ovrVector3f_ AngularVelocity;      // +0x1c
    ovrVector3f_ LinearVelocity;       // +0x28
    ovrVector3f_ AngularAcceleration;  // +0x34
    ovrVector3f_ LinearAcceleration;   // +0x40
    char pad0[4];                      // +0x4c
    double TimeInSeconds;              // +0x50
};
struct __declspec(align(8)) ovrTrackingState_ {
    ovrPoseStatef_ HeadPose;           // +0x0
    unsigned int StatusFlags;          // +0x58
    ovrPoseStatef_ HandPoses[2];       // +0x60
    unsigned int HandStatusFlags[2];   // +0x110
    ovrPosef_ CalibratedOrigin;        // +0x118
};
struct ovrTrackerPose_ {  // not in r14.pdb under this tag: name and members after the OVR 1.12 API, 64 B by the shipped copy
    unsigned int TrackerFlags;  // +0x0
    ovrPosef_ Pose;             // +0x4
    ovrPosef_ LeveledPose;      // +0x20
    char pad0[4];               // +0x3c
};
struct __declspec(align(4)) ovrEyeRenderDesc_ {
    ovrEyeType_ Eye;                         // +0x0
    ovrFovPort_ Fov;                         // +0x4
    ovrRecti_ DistortedViewport;             // +0x14
    ovrVector2f_ PixelsPerTanAngleAtCenter;  // +0x24
    ovrVector3f_ HmdToEyeOffset;             // +0x2c
};
struct __declspec(align(8)) ovrLayerHeader_ { ovrLayerType_ Type; unsigned int Flags; };
struct __declspec(align(8)) ovrLayerEyeFov_ {
    ovrLayerHeader_ Header;                     // +0x0
    ovrTextureSwapChainData *ColorTexture[2];   // +0x8
    ovrRecti_ Viewport[2];                      // +0x18
    ovrFovPort_ Fov[2];                         // +0x38
    ovrPosef_ RenderPose[2];                    // +0x58
    double SensorSampleTime;                    // +0x90
};
struct __declspec(align(4)) ovrViewScaleDesc_ { ovrVector3f_ HmdToEyeOffset[2]; float HmdSpaceToWorldScaleInMeters; };
struct __declspec(align(8)) ovrHmdDesc_ {
    ovrHmdType_ Type;                    // +0x0
    char pad0[4];                        // +0x4
    char ProductName[64];                // +0x8
    char Manufacturer[64];               // +0x48
    short VendorId;                      // +0x88
    short ProductId;                     // +0x8a
    char SerialNumber[24];               // +0x8c
    short FirmwareMajor;                 // +0xa4
    short FirmwareMinor;                 // +0xa6
    unsigned int AvailableHmdCaps;       // +0xa8
    unsigned int DefaultHmdCaps;         // +0xac
    unsigned int AvailableTrackingCaps;  // +0xb0
    unsigned int DefaultTrackingCaps;    // +0xb4
    ovrFovPort_ DefaultEyeFov[2];        // +0xb8
    ovrFovPort_ MaxEyeFov[2];            // +0xd8
    ovrSizei_ Resolution;                // +0xf8
    float DisplayRefreshRate;            // +0x100
    char pad1[4];                        // +0x104
};
enum ovrControllerType_ : int { ovrControllerType_None = 0, ovrControllerType_LTouch = 1, ovrControllerType_RTouch = 2, ovrControllerType_Touch = 3 };
enum ovrTextureType_ : int { ovrTexture_2D = 0 };
enum ovrTextureFormat_ : int { OVR_FORMAT_R8G8B8A8_UNORM_SRGB = 5, OVR_FORMAT_R11G11B10_FLOAT = 25 };
enum ovrTextureBindFlags_ : int { ovrTextureBind_DX_RenderTarget = 1 };
enum ovrStatusBits_ : int { ovrStatus_PositionTracked = 2 };
enum ovrHapticsBufferSubmitMode_ : int { ovrHapticsBufferSubmit_Enqueue = 0 };
struct __declspec(align(8)) ovrInitParams_ {
    unsigned int Flags;                                             // +0x0
    unsigned int RequestedMinorVersion;                             // +0x4
    void (*LogCallback)(unsigned __int64, int, const char *);       // +0x8
    unsigned __int64 UserData;                                      // +0x10
    unsigned int ConnectionTimeoutMS;                               // +0x18
    char pad0[4];                                                   // +0x1c
};
struct ovrErrorInfo_ { int Result; char ErrorString[512]; };
struct ovrSessionStatus_ { char IsVisible, HmdPresent, HmdMounted, DisplayLost, ShouldQuit, ShouldRecenter; };
struct ovrInputState_ {
    double TimeInSeconds;                   // +0x0
    unsigned int Buttons;                   // +0x8
    unsigned int Touches;                   // +0xc
    float IndexTrigger[2];                  // +0x10
    float HandTrigger[2];                   // +0x18
    ovrVector2f_ Thumbstick[2];             // +0x20
    ovrControllerType_ ControllerType;      // +0x30
    float IndexTriggerNoDeadzone[2];        // +0x34
    float HandTriggerNoDeadzone[2];         // +0x3c
    ovrVector2f_ ThumbstickNoDeadzone[2];   // +0x44
    float IndexTriggerRaw[2];               // +0x54
    float HandTriggerRaw[2];                // +0x5c
    ovrVector2f_ ThumbstickRaw[2];          // +0x64
};
struct ovrHapticsBuffer_ { const void *Samples; int SamplesCount; ovrHapticsBufferSubmitMode_ SubmitMode; };
struct ovrTextureSwapChainDesc_ {
    ovrTextureType_ Type;       // +0x0
    ovrTextureFormat_ Format;   // +0x4
    int ArraySize;              // +0x8
    int Width;                  // +0xc
    int Height;                 // +0x10
    int MipLevels;              // +0x14
    int SampleCount;            // +0x18
    char StaticImage;           // +0x1c
    unsigned int MiscFlags;     // +0x20
    unsigned int BindFlags;     // +0x24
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
struct ovrDetectResult { char IsOculusServiceRunning; char IsOculusHMDConnected; char pad0_[6]; };
extern "C" {
ovrDetectResult ovr_Detect(int);
unsigned int ovr_GetTrackerCount(ovrHmdStruct *);
unsigned int ovr_GetConnectedControllerTypes(ovrHmdStruct *);
int ovr_RecenterTrackingOrigin(ovrHmdStruct *);
}
