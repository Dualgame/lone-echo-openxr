#include "engine/libs/containers/clinearallocator.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/numerics/c2vector.h"

#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGui {
static CFixedStringT<64> gGuiWarningFile;
static CFixedStringT<64> gGuiWarningFunc;
}}

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c44matrix.h"
#include <stddef.h>
#include "essentials/callocator.h"
#include "essentials/callocatorselect.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "numerics/c2vector.h"
#include "engine/libs/containers/ctable.h"
#include "numerics/c4vector.h"
#include "numerics/cimvector.h"
#include "gui/gui.h"
#include "engine/libs/numerics/cimvector.h"
#include "engine/libs/numerics/c4vector.h"
#include <stdarg.h>
namespace NRadEngine { namespace NRadGui {
struct SGuiScope {
public:
    void (* popcb)();
    ::NRadEngine::CFixedStringT<64> file;
    ::NRadEngine::CFixedStringT<64> func;
    const char * desc;
    unsigned __int64 line;
};
}}
static_assert(sizeof(::NRadEngine::NRadGui::SGuiScope) == 152, "sizeof NRadEngine::NRadGui::SGuiScope");
static_assert(offsetof(::NRadEngine::NRadGui::SGuiScope, popcb) == 0, "offsetof NRadEngine::NRadGui::SGuiScope::popcb");
static_assert(offsetof(::NRadEngine::NRadGui::SGuiScope, file) == 8, "offsetof NRadEngine::NRadGui::SGuiScope::file");
static_assert(offsetof(::NRadEngine::NRadGui::SGuiScope, func) == 72, "offsetof NRadEngine::NRadGui::SGuiScope::func");
static_assert(offsetof(::NRadEngine::NRadGui::SGuiScope, desc) == 136, "offsetof NRadEngine::NRadGui::SGuiScope::desc");
static_assert(offsetof(::NRadEngine::NRadGui::SGuiScope, line) == 144, "offsetof NRadEngine::NRadGui::SGuiScope::line");
namespace NRadEngine { namespace NRadGui {
struct SGuiInputDemon {
public:
    ::NRadEngine::C2Vector pos;
    unsigned int buttondown[2];
    float wheel = 0.0f;
    unsigned int autodemon = 0;
    unsigned int enabled = 0;
    SGuiInputDemon() : pos(-1.0f, -1.0f) {}
};
}}
static_assert(sizeof(::NRadEngine::NRadGui::SGuiInputDemon) == 28, "sizeof NRadEngine::NRadGui::SGuiInputDemon");
static_assert(offsetof(::NRadEngine::NRadGui::SGuiInputDemon, pos) == 0, "offsetof NRadEngine::NRadGui::SGuiInputDemon::pos");
static_assert(offsetof(::NRadEngine::NRadGui::SGuiInputDemon, buttondown) == 8, "offsetof NRadEngine::NRadGui::SGuiInputDemon::buttondown");
static_assert(offsetof(::NRadEngine::NRadGui::SGuiInputDemon, wheel) == 16, "offsetof NRadEngine::NRadGui::SGuiInputDemon::wheel");
static_assert(offsetof(::NRadEngine::NRadGui::SGuiInputDemon, autodemon) == 20, "offsetof NRadEngine::NRadGui::SGuiInputDemon::autodemon");
static_assert(offsetof(::NRadEngine::NRadGui::SGuiInputDemon, enabled) == 24, "offsetof NRadEngine::NRadGui::SGuiInputDemon::enabled");
namespace NRadEngine { namespace NRadGui {
enum EGuiPopMode : int { ePopTop = 0, ePopAnywhere = 1, ePopUntilFound = 2 };
}}
namespace NRadEngine { namespace NRadGui {
struct SRenderCommand3DData {
public:
    ::NRadEngine::C44Matrix world;
    ::NRadEngine::C2Vector resolution;
};
}}
static_assert(sizeof(::NRadEngine::NRadGui::SRenderCommand3DData) == 72, "sizeof NRadEngine::NRadGui::SRenderCommand3DData");
static_assert(offsetof(::NRadEngine::NRadGui::SRenderCommand3DData, world) == 0, "offsetof NRadEngine::NRadGui::SRenderCommand3DData::world");
static_assert(offsetof(::NRadEngine::NRadGui::SRenderCommand3DData, resolution) == 64, "offsetof NRadEngine::NRadGui::SRenderCommand3DData::resolution");
namespace NRadEngine { namespace NRadGui {
enum eRectEdgePointType : int { eEdgeL = 0, eCornerLT = 1, eEdgeT = 2, eCornerRT = 3, eEdgeR = 4, eCornerRB = 5, eEdgeB = 6, eCornerLB = 7, eRectEdgePointInvalid = -1 };
}}

#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/essentials/utils.h"
#include "engine/libs/containers/clinearallocator.h"
#include "engine/libs/gs/cgdisplay.h"
#include "engine/libs/gs/cgdrawdata.h"
#include "engine/libs/gs/cgrawinterface.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/gs/cgrenderpasses.h"
#include "engine/libs/gs/cgs.h"
#include "engine/libs/numerics/c2ivector.h"
#include "engine/libs/numerics/c4ivector.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/containers/chashtable.h"
#include "engine/libs/containers/cstring.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/gs/cgrendertargetmanager.h"
#include "engine/libs/gs/cgspriterenderer.h"
#include "engine/libs/gs/cgsurfacemanager.h"
#include "engine/libs/gui/cguicursor.h"
#include "engine/libs/input/cinputdevice.h"
#include "engine/libs/input/cinputlistener.h"
#include "engine/libs/io/cfilesp.h"
#include "engine/libs/io/cfiletypes.h"
#include "engine/libs/os/csysfile.h"
#include "engine/libs/os/csyswindow.h"
#include "engine/libs/os/input/csyskeyboard.h"
#include "engine/libs/profile/ctimer.h"
#include "externals/imgui-rad/imgui.h"
#include "externals/imgui-rad/imgui_internal.h"
#include <string.h>

namespace NRadEngine { namespace NRadGui {
static bool gHideGuiWithEsc = true;
static bool gGuiStackWarnings = true;
static bool gGuiStackNoNewWarnings = true;
static unsigned int gEnableScissor = 1;
static unsigned __int64 gCursorViewport = 4;
static SKeyboardState gCurrKBState;
static SKeyboardState gPrevKBState;
static unsigned __int64 gGuiMatIdx = static_cast<unsigned __int64>(-1);
bool gTSStack[32];
unsigned int gTSNext;
bool gAutoViewportCorrection;
unsigned __int64 gVPStack[32];
unsigned __int64 gVPNext;
EWindowMode gLastSeenMode;
unsigned int gPanelHovered;
unsigned int gPreviousPanelHovered;
unsigned int gSWNext;
float gSRRotate;
static bool gHideGui = false;
static bool gInFrame;
static bool gDisplayReady;
static bool gAddingAssets = false;
static SGTextureData gFontTexture;
static CLinearAllocator gFrameAlloc;
static CAllocator *gAlloc;
static CAllocator *gGPUAlloc = nullptr;
static int gHideGuiOverride;
static int gCannotHideGui;
static unsigned int gCursorEnabled = 0;
static unsigned int gOverrideCursorEnabled;
static unsigned __int64 gBalancedCursorOverride = 0;
static int *gMouseCoopWindow;
static unsigned int gHiddenCursorExclusive;
static unsigned int gCursorLastExclusive = 0;

unsigned __int64 gVPSplitScreenMode = 1;
static unsigned __int64 gGuiLine = 0xffffffffffffffffULL;
static unsigned __int64 gGuiWarningLine = 0xffffffffffffffffULL;
static unsigned __int64 gCurrentRenderViewport = 0xffffffffffffffffULL;
static unsigned int gBackgroundHostWindowsEnabled = 1;
static EKeyboardInput gWaitingForKeyboard_ = eKeyboardInvalidInput;
C2Vector gPixelScale(1.0f, 1.0f);
C2Vector gVPCorrect[6] = {C2Vector(1.0f, 1.0f), C2Vector(1.0f, 1.0f), C2Vector(1.0f, 1.0f), C2Vector(1.0f, 1.0f), C2Vector(1.0f, 1.0f), C2Vector(1.0f, 1.0f)};
C2iVector gLastSeenViewportSize(-1, -1);
static SGuiInputDemon gDemon;
C2Vector gSRScale(1.0f, 1.0f);
static CGuiCursor *gCursor = nullptr;
extern C2Vector gTSStackOfs[];
C2Vector gTSStackOfs[32];
CImVector gTSStackCol[32];
SViewportConfig gVPConfig[4][6];
static C2Vector gCursorLastPos;
static __int64 gCursorExclusiveDelay = 0;
static int gGuiStackBusy;
static bool gGuiStackNewWarning;
static bool gWaitingForKeyboard;
static CProfileTimer *gTimer = nullptr;
static const CKeyboardInputDevice *gKeyboard = nullptr;
static unsigned __int64 gPrimaryGamepad;
static CInputListener *gMouse = nullptr;
static CInputListener *gGamepad[8];
static CString *gIniFilePath = nullptr;
static CString *gLogFilePath = nullptr;
static CHashTable<ImFont *, unsigned __int64, &CastHashKey<unsigned __int64> > *gFonts = nullptr;
static const char *gGuiFile;
static const char *gGuiFunc;
static CTable<SGuiScope> *gGuiScopes = nullptr;
static SGThreadContext *gCurrentRenderContext;
static SGUIRenderData *gCurrentRenderData;
static const SGRenderTarget *gCurrentRenderTarget;
static const CGRenderTexture *gCurrentRenderTexture;
C2Vector gSROriginOffset;
static C2Vector gMouseAnalogDelta;
static unsigned __int64 portindex[6];
static unsigned __int64 portix;

const unsigned __int64 kVPStateStackDepth = 32;
const unsigned __int64 kViewportConfigCount = 6;

static unsigned __int64 ClampedVpIx_(unsigned __int64 ix) { return CMath::Min(ix, kViewportConfigCount - 1); }
static unsigned __int64 Viewport() { return gVPNext > 0 && gVPNext < kVPStateStackDepth ? gVPStack[gVPNext - 1] : 4; }
static unsigned __int64 CursorViewport() { return gCursorViewport; }
static C2Vector ViewportCorrection(unsigned __int64 ix) { return gVPCorrect[ClampedVpIx_(ix)]; }
static bool TextShadowEnabled() { return gTSNext > 0 && gTSNext < 32 && gTSStack[gTSNext - 1]; }
static C2Vector TextShadowOffset() { return gTSStackOfs[gTSNext - 1]; }
static CImVector TextShadowColor() { return gTSStackCol[gTSNext - 1]; }

static void PushViewportDirect_(unsigned __int64 vp)
{
    RAD_ASSERT(gVPNext < kVPStateStackDepth);
    if (gVPNext < kVPStateStackDepth)
    {
        const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
        gVPStack[gVPNext] = vp < numviewports || vp == 4 ? vp : 5;
    }
    ++gVPNext;
}
static void PopViewportDirect_()
{
    RAD_ASSERT(gVPNext > 0);
    --gVPNext;
}

void PushItem(void (*)(), const char *);
void PopItem(void (*)(), const char *, EGuiPopMode);
void ValidateSubCanvasViewport();
void SendToBack(unsigned int);
void End();
void PopViewport();
C2Vector CursorPos();
void SetCursorPos(const C2Vector &);
void PushStyleColor(EGuiColors, const C4Vector &);
C2Vector WindowPos();
C2Vector WindowSize();
void SetNextWindowPos(const C2Vector &, const CFlagsT<unsigned int, 1> &);
void SetNextWindowSize(const C2Vector &, const CFlagsT<unsigned int, 1> &);
bool Begin(const char *, bool *, const CFlagsT<unsigned int, 1> &);
bool IsMouseHoveringRect(const C2Vector &, const C2Vector &, bool);
void PushViewport(unsigned __int64);
void UpdateSplitscreenViewports();
unsigned int CtrlKeyDigital();
unsigned int CursorEnabled();
unsigned int DemonEnabled();
void SetDemonEnabled(unsigned int);
}}

namespace NRadEngine { namespace NRadGui {
static unsigned __int64 RenderVpIx_(unsigned __int64 ix) { return ix < 4 ? ix : 0; }
}}
namespace NRadEngine { namespace NRadGui {
C2Vector gSWStackPos[32];
}}
namespace NRadEngine { namespace NRadGui {
C2Vector gSWStackSiz[32];
}}
namespace NRadEngine { extern const unsigned __int64 kGUIFrameSize; }

namespace NRadEngine { namespace NRadGui {
static void UpdatePanelHovered(const C2Vector &pos, const C2Vector &size)
{
    if (!gPanelHovered)
        gPanelHovered = IsMouseHoveringRect(pos, pos + size, true);
}
}}

namespace NRadEngine { namespace NRadGui {
static void *ImGuiMalloc_(size_t size) { return gAlloc->Alloc(size); }
static void ImGuiFree_(void *ptr)
{
    if (gAlloc)
        gAlloc->Free(ptr);
}
}}
namespace NRadEngine { namespace NRadGui {

static C2Vector C_(const ImVec2 &v) { return C2Vector(v.x, v.y); }
}}
namespace NRadEngine { namespace NRadGui {
static ImVec2 C_(const C2Vector &v) { return ImVec2(v.x, v.y); }
}}
namespace NRadEngine { namespace NRadGui {
static ImVec4 C_(const C4Vector &v) { return ImVec4(v.x, v.y, v.z, v.w); }
}}

namespace NRadEngine { namespace NRadGui {
void PushItem(void (*popcb)(), const char *desc)
{
    if (gGuiScopes)
    {
        SGuiScope s;
        s.popcb = popcb;
        s.desc = desc;
        s.file = gGuiFile;
        s.func = gGuiFunc;
        s.line = gGuiLine;
        gGuiScopes->Grow(s);
    }
}
}}

namespace NRadEngine { namespace NRadGui {
void PopItem(void (*popcb)(), const char *desc, EGuiPopMode mode)
{
    if (!gGuiScopes)
        return;
    if (mode == ePopUntilFound)
    {
        while (gGuiScopes->Used())
        {
            const SGuiScope &s = gGuiScopes->GetLast();
            if (s.popcb == popcb)
                break;
            const char *sdesc = s.desc ? s.desc : "<unknown>";
            if (gGuiStackWarnings)
            {
                if (s.file.Length() == 0)
                    do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Missing call to \"%s\" before \"%s\"", sdesc, desc); } while (0);
                else if (s.line == static_cast<unsigned __int64>(-1))
                    do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Missing call to \"%s\" before \"%s\" (from file: %s)", sdesc, desc, s.file.Ascii()); } while (0);
                else
                    do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Missing call to \"%s\" before \"%s\" (from file: %s, line: %llu)", sdesc, desc, s.file.Ascii(), s.line); } while (0);
            }
            gGuiStackNewWarning = gGuiStackNoNewWarnings;
            gGuiStackNoNewWarnings = false;
            if (gGuiStackNewWarning)
            {
                gGuiWarningFile = s.file;
                gGuiWarningFunc = s.func;
                gGuiWarningLine = s.line;
            }
            s.popcb();
            gGuiScopes->RemoveLast();
        }
        if (!popcb)
            return;
    }
    if (gGuiScopes->Used() == 0)
    {
        if (gGuiStackWarnings)
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Unable to perform \"%s\" because stack is empty", desc); } while (0);
        gGuiStackNewWarning = gGuiStackNoNewWarnings;
        gGuiStackNoNewWarnings = false;
        if (gGuiStackNewWarning)
        {
            gGuiWarningFile = "";
            gGuiWarningFunc = "";
            gGuiWarningLine = static_cast<unsigned __int64>(-1);
        }
        return;
    }
    const SGuiScope &s = gGuiScopes->GetLast();
    if (s.popcb == popcb)
    {
        popcb();
        gGuiScopes->RemoveLast();
        return;
    }
    unsigned int found = 0;
    unsigned __int64 i = gGuiScopes->Used() - 1;
    while (i-- > 0)
    {
        if ((*gGuiScopes)[i].popcb == popcb)
        {
            popcb();
            gGuiScopes->Remove(i, 1);
            found = 1;
            break;
        }
    }
    const char *op = s.desc ? s.desc : "<unknown>";
    if (found)
    {
        if (mode != ePopAnywhere)
        {
            if (gGuiStackWarnings)
            {
                if (s.file.Length() == 0)
                    do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Performing \"%s\" even though top of stack is %s", desc, op); } while (0);
                else if (s.line == static_cast<unsigned __int64>(-1))
                    do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Performing \"%s\" even though top of stack is %s (file: %s)", desc, op, s.file.Ascii()); } while (0);
                else
                    do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Performing \"%s\" even though top of stack is %s (file: %s, line: %llu)", desc, op, s.file.Ascii(), s.line); } while (0);
            }
            gGuiStackNewWarning = gGuiStackNoNewWarnings;
            gGuiStackNoNewWarnings = false;
            if (gGuiStackNewWarning)
            {
                gGuiWarningFile = s.file;
                gGuiWarningFunc = s.func;
                gGuiWarningLine = s.line;
            }
        }
    }
    else
    {
        if (gGuiStackWarnings)
        {
            if (mode == ePopUntilFound || mode == ePopAnywhere)
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Unable to perform \"%s\" because it could not be found anywhere in the stack", desc); } while (0);
            else if (s.file.Length() == 0)
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Unable to perform \"%s\" because top of stack is %s", desc, op); } while (0);
            else if (s.line == static_cast<unsigned __int64>(-1))
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Unable to perform \"%s\" because top of stack is %s (file: %s)", desc, op, s.file.Ascii()); } while (0);
            else
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Unable to perform \"%s\" because top of stack is %s (file: %s, line: %llu)", desc, op, s.file.Ascii(), s.line); } while (0);
        }
        gGuiStackNewWarning = gGuiStackNoNewWarnings;
        gGuiStackNoNewWarnings = false;
        if (gGuiStackNewWarning)
        {
            gGuiWarningFile = s.file;
            gGuiWarningFunc = s.func;
            gGuiWarningLine = s.line;
        }
    }
}
}}

namespace NRadEngine { namespace NRadGui {
static void RenderCommandSelectViewport(const ImDrawList *, const ImDrawCmd *cmd)
{
    RAD_ASSERT(gCurrentRenderContext != nullptr);
    RAD_ASSERT(gCurrentRenderData != nullptr);
    gCurrentRenderViewport = reinterpret_cast<unsigned __int64>(cmd->UserCallbackData);
    SGThreadContext &context = *gCurrentRenderContext;
    int x = 0;
    int y = 0;
    const C2iVector dispsz = CGlobal<CGDisplay>(nullptr)->Size();
    unsigned int w = uint32_(dispsz.x);
    unsigned int h = uint32_(dispsz.y);
    C44Matrix om;
    om.Ortho2D(static_cast<float>(w), static_cast<float>(h), -1.0f, 1.0f);
    const unsigned __int64 vpidx = RenderVpIx_(gCurrentRenderViewport);
    if (vpidx < 4)
    {
        C4iVector offsz = gCurrentRenderViewport < 4 ? CGRenderConfig::ViewportDisplayOffsetSize(vpidx, dispsz) : C4iVector(0, 0, w, h);
        if (CGRenderConfig::VREnabled() && vpidx == 0)
            offsz = C4iVector(0, 0, w, h);
        x = offsz.x;
        y = dispsz.y - offsz.y - offsz.w;
        w = offsz.z;
        h = offsz.w;
        const float height = static_cast<float>(dispsz.y);
        const C2Vector scale = C2Vector(1.0f) / ViewportCorrection(ClampedVpIx_(gCurrentRenderViewport));
        om.Translate(0.0f, height - height * scale.y, 0.0f);
        om.Scale(scale.x, scale.y, 1.0f);
    }
    for (unsigned __int64 i = 0; i < 2; ++i)
        gCurrentRenderData->constants.viewproj[i] = om;
    x = CMath::Max(x, 0);
    y = CMath::Max(y, 0);
    CGRawInterface::SetViewport(context, x, y, w, h, 0.0f, 1.0f);
}
}}

namespace NRadEngine { namespace NRadGui {
static void ImGuiInit(const char *, void (*fproc)(void *), void *cxt)
{
    RAD_ASSERT(gAlloc != 0);
    RAD_ASSERT(gGuiScopes == 0);
    gGuiScopes = RAD_NEW_IN_(*gAlloc, CTable<SGuiScope>)(CMemParmsT<unsigned __int64>());
    ImGuiIO &io = ImGui::GetIO();
    io.MemAllocFn = ImGuiMalloc_;
    io.MemFreeFn = ImGuiFree_;
    if (fproc)
    {
        io.Fonts->AddFontDefault(nullptr);
        gAddingAssets = true;
        fproc(cxt);
        gAddingAssets = false;
    }
    unsigned char *pixels;
    int width;
    int height;
    io.Fonts->GetTexDataAsRGBA32(&pixels, &width, &height, nullptr);
    unsigned __int64 texmemsize = 0;
    CGSurfaceManager::CreateTexture2D(gFontTexture, width, height, texmemsize, eR8G8B8A8eUNORM, 1, 0, 0, 0, 1, 0, 0,
                                      static_cast<EMSAAMode>(0), static_cast<EEQAASamples>(0), 0, *gGPUAlloc, pixels, "ImGui Font Texture");
    CGlobal<CGRenderTargetManager>(nullptr)->RegisterTexture(RAD_SYM("k_gui_font_map"), &gFontTexture.Texture());
    io.Fonts->ClearTexData();
    io.IniFilename = gIniFilePath->Ascii();
    io.LogFilename = gLogFilePath->Ascii();
    io.KeyMap[ImGuiKey_Tab] = ImGuiKey_Tab;
    io.KeyMap[ImGuiKey_LeftArrow] = ImGuiKey_LeftArrow;
    io.KeyMap[ImGuiKey_RightArrow] = ImGuiKey_RightArrow;
    io.KeyMap[ImGuiKey_UpArrow] = ImGuiKey_UpArrow;
    io.KeyMap[ImGuiKey_DownArrow] = ImGuiKey_DownArrow;
    io.KeyMap[ImGuiKey_Home] = ImGuiKey_Home;
    io.KeyMap[ImGuiKey_End] = ImGuiKey_End;
    io.KeyMap[ImGuiKey_Delete] = ImGuiKey_Delete;
    io.KeyMap[ImGuiKey_Backspace] = ImGuiKey_Backspace;
    io.KeyMap[ImGuiKey_Enter] = ImGuiKey_Enter;
    io.KeyMap[ImGuiKey_Escape] = ImGuiKey_Escape;
    io.KeyMap[ImGuiKey_A] = ImGuiKey_A;
    io.KeyMap[ImGuiKey_C] = ImGuiKey_C;
    io.KeyMap[ImGuiKey_V] = ImGuiKey_V;
    io.KeyMap[ImGuiKey_X] = ImGuiKey_X;
    io.KeyMap[ImGuiKey_Y] = ImGuiKey_Y;
    io.KeyMap[ImGuiKey_Z] = ImGuiKey_Z;
}
}}

namespace NRadEngine { namespace NRadGui {
static unsigned int Digital(unsigned __int64 ix) { return gCurrKBState.keys.True_(ix); }
}}

namespace NRadEngine { namespace NRadGui {
static unsigned int Pressed(unsigned __int64 ix) { return gCurrKBState.keys.True_(ix) && gPrevKBState.keys.False_(ix); }
}}

namespace NRadEngine { namespace NRadGui {
static bool WaitingForKeyboard() { return gWaitingForKeyboard; }

static void ImGuiStartFrame()
{
    ImGuiIO &io = ImGui::GetIO();
    CGlobal<CEngine> engine(nullptr);
    CGlobal<CGDisplay> display(nullptr);
    const float dw = static_cast<float>(display->Width());
    const float dh = static_cast<float>(display->Height());
    const C2iVector vp(static_cast<int>(dw), static_cast<int>(dh));
    const EWindowMode vm = engine->WindowMode();
    if (vp != gLastSeenViewportSize || vm != gLastSeenMode)
    {
        gLastSeenViewportSize = vp;
        gLastSeenMode = vm;
        UpdateSplitscreenViewports();
    }
    C2Vector maxvpc(1.0f);
    for (unsigned __int64 i = 0; i < kViewportConfigCount; ++i)
        maxvpc = C2Vector::Max(gVPCorrect[i], maxvpc);
    io.DisplaySize.x = maxvpc.x * dw;
    io.DisplaySize.y = maxvpc.y * dh;
    io.DisplayVisibleMin = ImVec2(0.0f, 0.0f);
    io.DisplayVisibleMax = io.DisplaySize;
    if (!gTimer)
        gTimer = RAD_NEW_IN_(*gAlloc, CProfileTimer)();
    else
        io.DeltaTime = gTimer->DeltaAsSecondsF();
    gTimer->Save();
    const unsigned int elapsed = static_cast<unsigned int>(io.DeltaTime * 1000000.0f);
    gPrevKBState = gCurrKBState;
    gCurrKBState = gKeyboard->State();
    gMouse->Refresh(elapsed);
    gMouseAnalogDelta.x = gMouse->Analog(1);
    gMouseAnalogDelta.y = gMouse->Analog(2);
    for (unsigned __int64 i = 0; i < 8; ++i)
        gGamepad[i]->Refresh(elapsed);
    if (gHideGuiWithEsc && Pressed(eKeyEscape))
        gHideGui = !gHideGui;
    io.MousePos.x = io.MousePos.y = -1.0f;
    for (unsigned __int64 i = 0; i < 5; ++i)
        io.MouseDown[i] = false;
    if (CursorEnabled())
    {
        const C2Vector pos = gCursor->ClientPosition();
        const C2Vector vpscale = ViewportCorrection(ClampedVpIx_(gCursorViewport));
        io.MousePos.x = pos.x * vpscale.x;
        io.MousePos.y = (dh - pos.y) * vpscale.y;
        io.MouseDown[0] = gCursor->LeftClicked() != 0;
        io.MouseDown[1] = gCursor->RightClicked() != 0;
        io.MouseDown[2] = gCursor->CenterClicked() != 0;
        io.MouseDown[3] = gCursor->Extra1Clicked() != 0;
        io.MouseDown[4] = gCursor->Extra2Clicked() != 0;
        io.KeyCtrl = !WaitingForKeyboard() && gCursor->RightClicked() ? true : false;
        io.MouseWheel += gMouse->Analog(0);
    }
    else if (DemonEnabled())
    {
        io.MousePos.x = gDemon.pos.x;
        io.MousePos.y = gDemon.pos.y;
        io.MouseDown[0] = gDemon.buttondown[0] != 0;
        io.MouseDown[1] = gDemon.buttondown[1] != 0;
        io.MouseWheel += gDemon.wheel;
    }
    if (WaitingForKeyboard())
    {
        if (gWaitingForKeyboard_ == eKeyboardInvalidInput)
        {
            for (unsigned __int64 i = 0; i < eKeyboardInputCount; ++i)
            {
                if (Pressed(i))
                {
                    gWaitingForKeyboard_ = static_cast<EKeyboardInput>(i);
                    break;
                }
            }
        }
    }
    else
    {
        io.KeyCtrl = io.KeyCtrl || CtrlKeyDigital() ? true : false;
        io.KeyShift = Digital(eKeyLeftShift) || Digital(eKeyRightShift);
        io.KeyAlt = Digital(eKeyLeftAlt) || Digital(eKeyRightAlt);
        io.KeysDown[ImGuiKey_Tab] = Pressed(eKeyTab) != 0;
        io.KeysDown[ImGuiKey_LeftArrow] = Pressed(eKeyLeft) != 0;
        io.KeysDown[ImGuiKey_RightArrow] = Pressed(eKeyRight) != 0;
        io.KeysDown[ImGuiKey_UpArrow] = Pressed(eKeyUp) != 0;
        io.KeysDown[ImGuiKey_DownArrow] = Pressed(eKeyDown) != 0;
        io.KeysDown[ImGuiKey_Home] = Pressed(eKeyHome) != 0;
        io.KeysDown[ImGuiKey_End] = Pressed(eKeyEnd) != 0;
        io.KeysDown[ImGuiKey_Delete] = Pressed(eKeyDelete) != 0;
        io.KeysDown[ImGuiKey_Backspace] = Pressed(eKeyBackspace) != 0;
        io.KeysDown[ImGuiKey_Enter] = (Pressed(eKeyEnter) && !io.KeyAlt) || Pressed(eKeyNumpadEnter) ? true : false;
        io.KeysDown[ImGuiKey_Escape] = Pressed(eKeyEscape) != 0;
        io.KeysDown[ImGuiKey_A] = Pressed(eKeyA) != 0;
        io.KeysDown[ImGuiKey_C] = Pressed(eKeyC) != 0;
        io.KeysDown[ImGuiKey_V] = Pressed(eKeyV) != 0;
        io.KeysDown[ImGuiKey_X] = Pressed(eKeyX) != 0;
        io.KeysDown[ImGuiKey_Y] = Pressed(eKeyY) != 0;
        io.KeysDown[ImGuiKey_Z] = Pressed(eKeyZ) != 0;
        if (!io.KeyCtrl)
        {
            const bool shift = io.KeyShift;
            for (unsigned __int64 i = 0; i < eKeyboardInputCount; ++i)
            {
                const char ascii = CSysKeyboard::GetAsciiCode(static_cast<EKeyboardInput>(i), shift);
                if (ascii >= 0 && Pressed(i))
                    io.AddInputCharacter(ascii);
            }
        }
    }
    ImGui::NewFrame();
}
}}

namespace NRadEngine { namespace NRadGui {
int AddFont(CSymbol64 name, const CFileSp &file, float size, const C2Vector &offset, const ImWchar *ranges)
{
    if (!gAddingAssets)
        return AddErrorImpl(CBasicErr(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gui/gui.cpp", 0x3ec, RAD_SYM("NRadGui::AddFont: can only be used from callback.")));
    if (gFonts->Exists(name))
        return AddErrorImpl(CBasicErr(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gui/gui.cpp", 0x3f0, RAD_SYM("NRadGui::AddFont: font id already in use.")));
    if (!CSysFile::FileExists(file.Path(), nullptr))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gui/gui.cpp", 0x3f4, RAD_SYM("RAD:DATA ERROR"), "NRadGui::AddFont: font file '%s' does not exist", file.Path().Ascii());
    ImFont *font = ImGui::GetIO().Fonts->AddFontFromFileTTF(file.Path().Ascii(), size, nullptr, ranges);
    if (!font)
        return AddErrorImpl(CBasicErr(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gui/gui.cpp", 0x3fa, RAD_SYM("NRadGui::AddFont: error loading font.")));
    font->DisplayOffset.x = offset.x;
    font->DisplayOffset.y = offset.y;
    gFonts->FindOrCreate(name) = font;
    return 0;
}
}}

#include "engine/libs/io/cfiletypes.h"
#include "engine/libs/io/cfilesp.h"
namespace NRadEngine {
int NRadGui::AddFont(CSymbol64 id, const char *family, const char *style, float size, const C2Vector &offset) {
    CFileSp fspec(MakeTStrPrintF<512>("%s|engine|core|ui|fonts|%s-%s.ttf", CGlobal<CFileTypes>::Instance()->GetSourceDbDirectory(), family, style));
    return AddFont(id, fspec, size, offset, nullptr);
}
}
namespace NRadEngine { namespace NRadGui {

static bool Available() { return gAlloc != 0; }
}}
namespace NRadEngine { namespace NRadGui {
static bool InFrame() { return Available() && gInFrame; }
}}

namespace NRadEngine { namespace NRadGui {
void Initialize(CAllocator *alloc, CAllocator *gpualloc, const char *appname, void (*fproc)(void *), void *cxt)
{
    typedef CHashTable<ImFont *, unsigned __int64, &CastHashKey<unsigned __int64> > FontTable;
    gAlloc = alloc;
    gGPUAlloc = gpualloc;
    gHideGuiWithEsc = true;
    gHideGui = false;
    gHideGuiOverride = 0;
    gBalancedCursorOverride = 0;
    gCannotHideGui = 0;
    CAllocatorSelect mem_(gAlloc);
    CGlobal<CInputDeviceSet> devices(nullptr);
    gKeyboard = &devices->Keyboard(0);
    for (unsigned __int64 i = 0; i < 8; ++i)
        gGamepad[i] = RAD_NEW_IN_(*alloc, CInputListener)(nullptr);
    gMouse = RAD_NEW_IN_(*alloc, CInputListener)(&devices->Mouse(0));
    gMouse->Bind(0, 2, 0);
    gMouse->Bind(1, 0, 0);
    gMouse->Bind(2, 1, 0);
    gIniFilePath = RAD_NEW_IN_(*alloc, CString)();
    gLogFilePath = RAD_NEW_IN_(*alloc, CString)();
    const char sep = CFileSp::PathSeparator();
    const char *localdir = CGlobal<CFileTypes>(nullptr)->GetLocalDirectory();
    CFixedStringT<512> path;
    path.SPrintF("%s%cgui%c%s", localdir, sep, sep, appname);
    RAD_CHECK_NOBREAK(CSysFile::EnsureDirsExist(path));
    gIniFilePath->SPrintF("%s%cgui%c%s%cgui.ini", localdir, sep, sep, appname, sep);
    gLogFilePath->SPrintF("%s%cgui%c%s%cgui.txt", localdir, sep, sep, appname, sep);
    gFonts = RAD_NEW_IN_(*alloc, FontTable)(CMemParmsT<unsigned __int64>(0, 64));
    ImGuiInit(appname, fproc, cxt);
    gGuiMatIdx = CGlobal<CGSpriteRenderer>(nullptr)->AddMaterial(RAD_SYM("imgui"), 0);
    gCursor = RAD_NEW_IN_(*alloc, CGuiCursor)();
    CSysWindow::ShowSystemCursor(0);
    gFrameAlloc.Initialize(CMemoryContext::System(), kGUIFrameSize, 0, nullptr, 1);
}
}}

namespace NRadEngine { namespace NRadGui {
void Terminate()
{
    ImGui::Shutdown();
    if (gAlloc)
    {
        CAllocatorSelect mem_(gAlloc);
        if (gTimer)
        {
            RAD_DELETE_IN_(*gAlloc, gTimer);
            gTimer = nullptr;
        }
        RAD_DELETE_IN_(*gAlloc, gFonts);
        gFonts = nullptr;
        for (unsigned __int64 i = 0; i < 8; ++i)
        {
            RAD_DELETE_IN_(*gAlloc, gGamepad[i]);
            gGamepad[i] = nullptr;
        }
        RAD_DELETE_IN_(*gAlloc, gMouse);
        gMouse = nullptr;
        gKeyboard = nullptr;
        RAD_DELETE_IN_(*gAlloc, gLogFilePath);
        gLogFilePath = nullptr;
        RAD_DELETE_IN_(*gAlloc, gIniFilePath);
        gIniFilePath = nullptr;
        if (gCursor)
        {
            RAD_DELETE_IN_(*gAlloc, gCursor);
            gCursor = nullptr;
        }
        CSysWindow::ShowSystemCursor(1);
        RAD_DELETE_IN_(*gAlloc, gGuiScopes);
        gGuiScopes = nullptr;
    }
    gAlloc = nullptr;
    if (!gFontTexture.IsNull())
        CGSurfaceManager::DestroyTexture(gFontTexture, 0, 1);
    gGPUAlloc = nullptr;
    if (gGuiMatIdx != static_cast<unsigned __int64>(-1))
    {
        CGlobal<CGSpriteRenderer>(nullptr)->DerefMaterial(gGuiMatIdx);
        gGuiMatIdx = static_cast<unsigned __int64>(-1);
    }
    gFrameAlloc.Shutdown();
}
}}

namespace NRadEngine { namespace NRadGui {
static bool CursorExists() { return gCursor != 0; }
}}

namespace NRadEngine { namespace NRadGui {
static unsigned int AutoDemonEnabled() { return gDemon.autodemon; }

void Heartbeat(unsigned __int64 elapsed)
{
    unsigned int exclusive = gHiddenCursorExclusive && !gDemon.enabled;
    if (gCursorLastExclusive != exclusive)
        gCursorExclusiveDelay = 4;
    gCursorLastExclusive = exclusive;
    gCursorExclusiveDelay = CMath::Max(gCursorExclusiveDelay - 1, static_cast<__int64>(0));
    if (CursorExists())
    {
        unsigned int show = 0;
        gCursor->Update(elapsed);
        const C2Vector pos = gCursor->ClientPosition();
        if (CursorEnabled())
        {
            exclusive = 0;
            if (gCursor->InClientArea())
                show = 1;
        }
        else if (gCursorExclusiveDelay == 0 && AutoDemonEnabled() && DemonEnabled() && (gCursorLastPos - pos).Mag() > 2.0f)
        {
            SetCursorEnabled(1);
            SetDemonEnabled(0);
        }
        gCursorLastPos = pos;
        if (show)
            gCursor->Show();
        else
            gCursor->Hide();
    }
    if (gMouseCoopWindow)
    {
        CMouseInputDevice *mouse = &CGlobal<CInputDeviceSet>::Instance()->Mouse(0);
        if (mouse && mouse->Valid())
            mouse->SetCooperativeLevel(gMouseCoopWindow, exclusive);
    }
}
}}

namespace NRadEngine { namespace NRadGui {
void RadGuiSetState(RadGuiState guistate) {
    ImGui::SetCurrentContext(guistate.imguicontext);
    gHideGui = guistate.previouslyhidegui;
}
}}

namespace NRadEngine { namespace NRadGui {
RadGuiState GetRadGuiState() {
    RadGuiState guistate;
    guistate.imguicontext = ImGui::GetCurrentContext();
    guistate.previouslyhidegui = gHideGui;
    return guistate;
}
}}
namespace NRadEngine { namespace NRadGui {
CInputListener *GamepadListener(unsigned __int64 idx) {
    if (idx < 8)
        return gGamepad[idx];
    return gPrimaryGamepad < 8 ? gGamepad[gPrimaryGamepad] : nullptr;
}
}}

namespace NRadEngine { namespace NRadGui {
bool Hidden() { return gHideGui; }
}}

namespace NRadEngine { namespace NRadGui {
void HideGui() { gHideGui = true; }
}}
namespace NRadEngine { namespace NRadGui {
static bool GuiHidden()
{
    return gCannotHideGui == 0 && (gHideGui || gHideGuiOverride > 0);
}
}}
namespace NRadEngine { namespace NRadGui {
void BeginVisibleGui() { gCannotHideGui++; }
}}
namespace NRadEngine { namespace NRadGui {
void EndVisibleGui() { gCannotHideGui--; }
}}

namespace NRadEngine { namespace NRadGui {
static void BeginViewportHost(const ImGuiIO &io, const CFlagsT<unsigned int, 1> &opts)
{
    RAD_ASSERT(portix < kViewportConfigCount);
    portindex[portix] = portix;
    PushViewportDirect_(portix);
    SetNextWindowPos(C2Vector(0.0f), CFlagsT<unsigned int, 1>(eGuiCondAlways));
    SetNextWindowSize(C2Vector(io.DisplaySize.x, io.DisplaySize.y), CFlagsT<unsigned int, 1>(eGuiCondAlways));
    Begin(MakeTStrPrintF<512>("<$vpx host %llu", portix).Ascii(), nullptr, opts);
    SetCursorPos(C2Vector(0.0f));
    PopViewportDirect_();
    portix++;
}
}}

namespace NRadEngine { namespace NRadGui {
static void EndViewportHosts()
{
    ImGui::SortByContext(false);
    while (portix + 1)
    {
        RAD_ASSERT(portindex[portix] != static_cast<unsigned __int64>(-1));
        PushViewportDirect_(portindex[portix]);
        SendToBack(0);
        End();
        PopViewportDirect_();
        portindex[portix] = static_cast<unsigned __int64>(-1);
        portix--;
    }
}
}}

namespace NRadEngine { namespace NRadGui {
static void BeginBackgroundHost()
{
    for (unsigned __int64 i = 0; i < kViewportConfigCount; ++i)
        portindex[i] = static_cast<unsigned __int64>(-1);
    BeginVisibleGui();
    ImGuiIO &io = ImGui::GetIO();
    ImGuiStyle &style = ImGui::GetStyle();
    const float fround = style.FrameRounding;
    const float wround = style.WindowRounding;
    const float wpadx = style.WindowPadding.x;
    const float wpady = style.WindowPadding.y;
    const float wminsx = style.WindowMinSize.x;
    const float wminsy = style.WindowMinSize.y;
    C4Vector wbkg;
    wbkg.x = style.Colors[ImGuiCol_WindowBg].x;
    wbkg.y = style.Colors[ImGuiCol_WindowBg].y;
    wbkg.z = style.Colors[ImGuiCol_WindowBg].z;
    wbkg.w = style.Colors[ImGuiCol_WindowBg].w;
    style.FrameRounding = 6.0f;
    style.GrabRounding = 4.0f;
    style.WindowMinSize.x = style.WindowMinSize.y = 0.0f;
    style.WindowPadding.x = style.WindowPadding.y = 0.0f;
    style.WindowRounding = 0.0f;
    style.Colors[ImGuiCol_WindowBg].x = style.Colors[ImGuiCol_WindowBg].y = style.Colors[ImGuiCol_WindowBg].z = style.Colors[ImGuiCol_WindowBg].w = 0.0f;
    CFlagsT<unsigned int, 1> opts;
    opts.Set(eGuiWindowNoTitleBar);
    opts.Set(eGuiWindowNoResize);
    opts.Set(eGuiWindowNoMove);
    opts.Set(eGuiWindowNoScrollbar);
    opts.Set(eGuiWindowNoScrollWithMouse);
    opts.Set(eGuiWindowNoCollapse);
    opts.Set(eGuiWindowNoSavedSettings);
    opts.Set(eGuiWindowNoFocusOnAppearing);
    opts.Set(eGuiWindowNoBringToFrontOnFocus);
    portix = 0;
    for (unsigned __int64 i = 0; i < kViewportConfigCount; ++i)
        BeginViewportHost(io, opts);
    portix--;
    style.FrameRounding = fround;
    style.WindowRounding = wround;
    style.WindowPadding.x = wpadx;
    style.WindowPadding.y = wpady;
    style.WindowMinSize.x = wminsx;
    style.WindowMinSize.y = wminsy;
    style.Colors[ImGuiCol_WindowBg].x = wbkg.x;
    style.Colors[ImGuiCol_WindowBg].y = wbkg.y;
    style.Colors[ImGuiCol_WindowBg].z = wbkg.z;
    style.Colors[ImGuiCol_WindowBg].w = wbkg.w;
    PushViewport(static_cast<unsigned __int64>(-1));
    EndVisibleGui();
}
}}

namespace NRadEngine { namespace NRadGui {
static void EndBackgroundHost()
{
    BeginVisibleGui();
    PopViewport();
    EndViewportHosts();
    EndVisibleGui();
}
}}

namespace NRadEngine { namespace NRadGui {
void ValidateSubCanvasViewport()
{
    unsigned __int64 ix = Viewport();
    if (ix > portix)
        ix = portix;
    if (ix == portindex[portix])
        return;
    unsigned __int64 ix_ = portix;
    for (unsigned __int64 i = 0; i < portix; ++i)
    {
        if (portindex[i] == ix)
        {
            ix_ = i;
            break;
        }
    }
    ImGui::SwapToTop(static_cast<int>(portix - ix_));
    swap(portindex[ix_], portindex[portix]);
}
}}

namespace NRadEngine { namespace NRadGui {
void StartFrame()
{
    if (!Available())
    {
        gDisplayReady = gInFrame = gPreviousPanelHovered = 0;
        return;
    }
    RAD_ASSERT(InFrame() == false);
    gPreviousPanelHovered = gPanelHovered;
    if (!gDisplayReady && CGlobal<CGDisplay>(nullptr).Valid())
    {
        CGlobal<CGDisplay> display(nullptr);
        gDisplayReady = display->Width() != 1 || display->Height() != 1;
    }
    if (gDisplayReady)
    {
        CAllocatorSelect mem_(gAlloc);
        gInFrame = true;
        ImGuiStartFrame();
        gFrameAlloc.Reset();
        if (gBackgroundHostWindowsEnabled)
            BeginBackgroundHost();
    }
    gPanelHovered = 0;
}
}}

namespace NRadEngine { namespace NRadGui {

void EndFrame()
{
    if (InFrame())
    {
        CAllocatorSelect mem_(gAlloc);
        RAD_ASSERT(gDisplayReady);
        if (gBackgroundHostWindowsEnabled)
            EndBackgroundHost();
        PopItem(nullptr, "EndFrame", ePopUntilFound);
        if (gGuiStackWarnings != gGuiStackNoNewWarnings)
        {
            if (gGuiStackWarnings)
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Gui warnings suspended"); } while (0);
            else
            {
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Gui warnings resumed"); } while (0);
                gGuiWarningFile = "";
                gGuiWarningFunc = "";
                gGuiWarningLine = static_cast<unsigned __int64>(-1);
            }
        }
        gGuiStackWarnings = gGuiStackNoNewWarnings;
        gGuiStackNoNewWarnings = true;
        gGuiStackNewWarning = false;
        ImGui::Render();
        gInFrame = false;
    }
}
}}

namespace NRadEngine { namespace NRadGui {
static void EndViewportWindow()
{
    const unsigned __int64 vp = Viewport();
    const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
    if (vp < numviewports || vp == 4)
    {
        ImDrawList *drawlist = ImGui::GetWindowDrawList();
        drawlist->AddCallback(RenderCommandSelectViewport, reinterpret_cast<void *>(-1));
    }
}
}}

namespace NRadEngine { namespace NRadGui {
static void BeginViewportWindow()
{
    ImDrawCmd cmd;
    ImDrawList *drawlist = ImGui::GetWindowDrawList();
    if (drawlist->CmdBuffer.Size == 0)
        drawlist->CmdBuffer.insert(drawlist->CmdBuffer.begin(), cmd);
    cmd.UserCallback = RenderCommandSelectViewport;
    cmd.UserCallbackData = reinterpret_cast<void *>(Viewport());
    drawlist->CmdBuffer.insert(drawlist->CmdBuffer.begin(), cmd);
}
}}

namespace NRadEngine { namespace NRadGui {
static void End_()
{
    EndViewportWindow();
    ImGui::End();
}
}}

namespace NRadEngine { namespace NRadGui {
void End()
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return;
    RAD_ASSERT(gGuiStackBusy > 0);
    gGuiStackBusy--;
    PopItem(End_, "End", ePopUntilFound);
}
}}

namespace NRadEngine { namespace NRadGui {

bool Begin(const char *name, bool *open, const CFlagsT<unsigned int, 1> &opts)
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return false;
    gGuiStackBusy++;
    PushItem(End_, "End");
    const bool ret = ImGui::Begin(name, open, opts.Flags());
    BeginViewportWindow();
    if (opts.False(eGuiWindowNoInputs))
    {
        const C2Vector pos = WindowPos();
        const C2Vector size = WindowSize();
        UpdatePanelHovered(pos, size);
    }
    return ret;
}
}}

namespace NRadEngine { namespace NRadGui {
static void PopViewport_()
{
    PopViewportDirect_();
    RAD_ASSERT(gGuiStackBusy > 0);
    gGuiStackBusy--;
}
}}

namespace NRadEngine { namespace NRadGui {
void PushViewport(unsigned __int64 vp)
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame())
        return;
    PushViewportDirect_(vp);
    PushItem(PopViewport_, "PopViewport");
    gGuiStackBusy++;
    ValidateSubCanvasViewport();
}
}}

namespace NRadEngine { namespace NRadGui {
void PopViewport()
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame())
        return;
    PopItem(PopViewport_, "PopViewport", ePopTop);
    ValidateSubCanvasViewport();
}
}}

namespace NRadEngine { namespace NRadGui {
void UpdateSplitscreenViewports()
{
    const C2Vector vs(1920.0f, 1080.0f);
    gPixelScale = C2Vector(1.0f);
    CGlobal<CEngine> engine(nullptr);
    if (engine->WindowMode() == eFullScreen)
    {
        const SGDisplayMode bestmode = CGS::GetBestDisplayMode(CGRenderConfig::DisplayIndex());
        SGDisplayMode mode = CGRenderConfig::TargetFSDisplayMode();
        if (mode.width == 0 || mode.height == 0)
            mode = CGS::GetInitialGuessDisplayMode(CGRenderConfig::DisplayIndex(), nullptr);
        const float sx = static_cast<float>(mode.width) / static_cast<float>(bestmode.width);
        const float sy = static_cast<float>(mode.height) / static_cast<float>(bestmode.height);
        gPixelScale = C2Vector(sx < sy ? sx / sy : 1.0f, sy < sx ? sy / sx : 1.0f);
    }
    SViewportConfig *config = gVPConfig[gVPSplitScreenMode - 1];
    const float autoscale = gAutoViewportCorrection
        ? CMath::Saturate(CMath::Max(static_cast<float>(gLastSeenViewportSize.x) / vs.x, static_cast<float>(gLastSeenViewportSize.y) / vs.y))
        : 1.0f;
    config[5] = SViewportConfig();
    const C2Vector correct(1.0f / gPixelScale.x, 1.0f / gPixelScale.y);
    gVPCorrect[4] = correct / (config[4].Scale() * autoscale);
    gVPCorrect[5] = correct;
    for (unsigned __int64 i = 0; i < 4; ++i)
    {
        const C2Vector size(CGRenderConfig::ViewportDisplaySize(i, C2iVector(vs)));
        gVPCorrect[i] = size * gVPCorrect[4] / (vs * config[i].Scale());
    }
}
}}

namespace NRadEngine { namespace NRadGui {
C2Vector WindowPos()
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return C2Vector(0.0f);
    return C_(ImGui::GetWindowPos());
}
}}

namespace NRadEngine { namespace NRadGui {
C2Vector WindowSize()
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return C2Vector(0.0f);
    return C_(ImGui::GetWindowSize());
}
}}

namespace NRadEngine { namespace NRadGui {
void SetNextWindowPos(const C2Vector &pos, const CFlagsT<unsigned int, 1> &cond)
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return;
    ImGui::SetNextWindowPos(C_(pos), cond.Flags());
}
}}

namespace NRadEngine { namespace NRadGui {
void SetNextWindowSize(const C2Vector &size, const CFlagsT<unsigned int, 1> &cond)
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return;
    ImGui::SetNextWindowSize(C_(size), cond.Flags());
}
}}

namespace NRadEngine { namespace NRadGui {
void SendToBack(unsigned int focus)
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return;
    ImGui::SendToBack(focus != 0);
}
}}

namespace NRadEngine { namespace NRadGui {
static void PopStyleColor_() { ImGui::PopStyleColor(1); }
}}

namespace NRadEngine { namespace NRadGui {
void PushStyleColor(EGuiColors idx, const C4Vector &col)
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return;
    gGuiStackBusy++;
    PushItem(PopStyleColor_, "PopStyleColor");
    ImGui::PushStyleColor(idx, C_(col));
}
}}

namespace NRadEngine { namespace NRadGui {
void PushStyleColor(EGuiColors idx, const CImVector &col)
{
    PushStyleColor(idx, C4Vector(col.r / 255.0f, col.g / 255.0f, col.b / 255.0f, col.a / 255.0f));
}
}}

namespace NRadEngine { namespace NRadGui {
void PopStyleColor()
{
    NRadEngine::CAllocatorSelect mem_(gAlloc);
    if (InFrame() && !GuiHidden())
    {
        gGuiStackBusy--;
        PopItem(PopStyleColor_, "PopStyleColor", ePopAnywhere);
    }
}
}}

namespace NRadEngine { namespace NRadGui {
static void PopStyleVar_() { ImGui::PopStyleVar(1); }
}}

namespace NRadEngine { namespace NRadGui {
void PushStyleVar(EGuiStyleVar idx, float val)
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return;
    gGuiStackBusy++;
    PushItem(PopStyleVar_, "PopStyleVar");
    ImGui::PushStyleVar(idx, val);
}
}}

namespace NRadEngine { namespace NRadGui {
void PushStyleVar(EGuiStyleVar idx, const C2Vector &val)
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return;
    gGuiStackBusy++;
    PushItem(PopStyleVar_, "PopStyleVar");
    ImGui::PushStyleVar(idx, C_(val));
}
}}

namespace NRadEngine { namespace NRadGui {
void PopStyleVar()
{
    NRadEngine::CAllocatorSelect mem_(gAlloc);
    if (InFrame() && !GuiHidden())
    {
        gGuiStackBusy--;
        PopItem(PopStyleVar_, "PopStyleVar", ePopAnywhere);
    }
}
}}

namespace NRadEngine { namespace NRadGui {
void PushFont(CSymbol64 name)
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return;
    gGuiStackBusy++;
    ImFont *font = nullptr;
    if (name != kEmptySymbol)
    {
        RAD_ASSERT(gFonts->Exists(name));
        font = *gFonts->Resolve(name);
    }
    else
        font = ImGui::GetFont();
    PushItem(ImGui::PopFont, "PopFont");
    ImGui::PushFont(font);
}
}}

namespace NRadEngine { namespace NRadGui {
void PopFont()
{
    NRadEngine::CAllocatorSelect mem_(gAlloc);
    if (InFrame() && !GuiHidden())
    {
        gGuiStackBusy--;
        PopItem(ImGui::PopFont, "PopFont", ePopTop);
    }
}
}}

namespace NRadEngine { namespace NRadGui {
void OpenPopup(const char * id)
{
    NRadEngine::CAllocatorSelect mem_(gAlloc);
    if (InFrame() && !GuiHidden())
        ImGui::OpenPopup(id);
}
}}

namespace NRadEngine { namespace NRadGui {
bool BeginPopupModal(const char *name, bool *open, const CFlagsT<unsigned int, 1> &flags)
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return false;
    if (ImGui::BeginPopupModal(name, open, flags.Flags()))
    {
        gGuiStackBusy++;
        PushItem(ImGui::EndPopup, "EndPopup");
        return true;
    }
    return false;
}
}}

namespace NRadEngine { namespace NRadGui {
void EndPopup()
{
    NRadEngine::CAllocatorSelect mem_(gAlloc);
    if (InFrame() && !GuiHidden())
    {
        gGuiStackBusy--;
        PopItem(ImGui::EndPopup, "EndPopup", ePopTop);
    }
}
}}

namespace NRadEngine { namespace NRadGui {

void Separator()
{
    NRadEngine::CAllocatorSelect mem_(gAlloc);
    if (InFrame() && !GuiHidden())
        ImGui::Separator();
}

}}

namespace NRadEngine { namespace NRadGui {
void SameLine(float pos_x, float spacing_w)
{
    NRadEngine::CAllocatorSelect mem_(gAlloc);
    if (InFrame() && !GuiHidden())
    {
        ImGui::SameLine(pos_x, spacing_w);
    }
}
}}

namespace NRadEngine { namespace NRadGui {
void Spacing(unsigned int count)
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return;
    for (unsigned int i = 0; i < count; ++i)
        ImGui::Spacing();
}
}}

namespace NRadEngine { namespace NRadGui {
void Columns(unsigned int count, const char * id, bool border)
{
    NRadEngine::CAllocatorSelect mem_(gAlloc);
    if (InFrame() && !GuiHidden())
    {
        ImGui::Columns(static_cast<int>(count), id, border);
    }
}
}}

namespace NRadEngine { namespace NRadGui {
void NextColumn(unsigned int count)
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return;
    while (count-- > 0)
        ImGui::NextColumn();
}
}}

namespace NRadEngine { namespace NRadGui {
C2Vector CursorPos()
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return C2Vector(0.0f);
    return C_(ImGui::GetCursorPos());
}
}}

namespace NRadEngine { namespace NRadGui {
void SetCursorPos(const C2Vector &pos)
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return;
    ImGui::SetCursorPos(C_(pos));
}
}}

namespace NRadEngine { namespace NRadGui {
void OffsetCursorPos(const C2Vector &ofs)
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return;
    SetCursorPos(CursorPos() + ofs);
}
}}

namespace NRadEngine { namespace NRadGui {
static void PopTextShadow_()
{
    RAD_ASSERT(gTSNext > 0);
    gTSNext--;
    RAD_ASSERT(gGuiStackBusy > 0);
    gGuiStackBusy--;
}
}}

namespace NRadEngine { namespace NRadGui {

void PushTextShadow(bool enable, const C2Vector &offset, const C4Vector &color)
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return;
    RAD_ASSERT(gTSNext < 32);
    if (gTSNext < 32)
    {
        gTSStack[gTSNext] = enable;
        gTSStackOfs[gTSNext] = offset;
        gTSStackCol[gTSNext] = CImVector(color);
    }
    PushItem(PopTextShadow_, "PopTextShadow");
    gTSNext++;
    gGuiStackBusy++;
}
}}

namespace NRadEngine { namespace NRadGui {
void PopTextShadow()
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return;
    PopItem(PopTextShadow_, "PopTextShadow", ePopTop);
}
}}

namespace NRadEngine { namespace NRadGui {
void TextV(const char * fmt, va_list args);

void TextF(const char * fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    TextV(fmt, args);
    va_end(args);
}
}}

namespace NRadEngine { namespace NRadGui {
void TextV(const char *fmt, va_list args)
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return;
    if (TextShadowEnabled())
    {
        const C2Vector pos = CursorPos();
        SetCursorPos(pos + TextShadowOffset());
        ImGui::TextColoredV(C_(TextShadowColor().AsC4Vector()), fmt, args);
        SetCursorPos(pos);
    }
    ImGui::TextV(fmt, args);
}
}}

namespace NRadEngine { namespace NRadGui {
void TextColoredV(const C4Vector & col, const char * fmt, va_list args);

void TextColoredF(const C4Vector & col, const char * fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    TextColoredV(col, fmt, args);
    va_end(args);
}
}}

namespace NRadEngine { namespace NRadGui {
void TextColoredV(const C4Vector &col, const char *fmt, va_list args)
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return;
    if (TextShadowEnabled())
    {
        const C2Vector pos = CursorPos();
        SetCursorPos(pos + TextShadowOffset());
        ImGui::TextColoredV(C_(TextShadowColor().AsC4Vector()), fmt, args);
        SetCursorPos(pos);
    }
    ImGui::TextColoredV(C_(col), fmt, args);
}
}}

namespace NRadEngine { namespace NRadGui {
bool Button(const char *label, const C2Vector &size)
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return false;
    return ImGui::Button(label, C_(size));
}
}}

namespace NRadEngine { namespace NRadGui {
bool SliderReal(const char *label, float *v, float vmin, float vmax, const char *format, float power) {
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return false;
    return ImGui::SliderFloat(label, v, vmin, vmax, format, power);
}
bool Checkbox_(const char *label, bool *v) {
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return false;
    return ImGui::Checkbox(label, v);
}
EInputStyle InputStyle(unsigned __int64 idx) {
    CInputListener *listener = GamepadListener(idx);
    if (listener) {
        for (unsigned __int64 i = 0; i < listener->NumDevices(); ++i) {
            const CInputDevice *device = listener->Device(i);
            if (device && device->Valid() && device->Type() == RAD_SYM("Gamepad")) {
                switch (static_cast<const CGamepadInputDevice *>(device)->Type()) {
                case eGamepadXBox: return eInputStyleXBox;
                case eGamepadPlayStation: return eInputStylePlayStation;
                }
            }
        }
    }
    return eInputStylePC;
}
unsigned __int64 PrimaryGamepadIndex() {
    RAD_ASSERT(gPrimaryGamepad < CInputDeviceSet::eMaxGamepads);
    return gPrimaryGamepad;
}
CInputListener *PrimaryGamepadListener() { return GamepadListener(gPrimaryGamepad); }
void SetPrimaryGamepadIndex(unsigned __int64 i) {
    RAD_ASSERT(i < CInputDeviceSet::eMaxGamepads);
    gPrimaryGamepad = i;
}
}}

namespace NRadEngine { namespace NRadGui {
bool Combo_(const char *label, int *current, const char **items, unsigned int count, int height)
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return false;
    if (ImGui::Combo(label, current, items, count, height))
    {
        BeginViewportWindow();
        return true;
    }
    return false;
}
}}

namespace NRadEngine { namespace NRadGui {
bool Combo_(const char *label, int *current, bool (*getter)(void *, int, const char **), void *data, unsigned int count, int height)
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return false;
    if (ImGui::Combo(label, current, getter, data, count, height))
    {
        BeginViewportWindow();
        return true;
    }
    return false;
}
}}

namespace NRadEngine { namespace NRadGui {
bool Selectable(const char *label, bool selected, const CFlagsT<unsigned int, 1> &flags, const C2Vector &size)
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return false;
    return ImGui::Selectable(label, selected, flags.Flags(), C_(size));
}
}}

namespace NRadEngine { namespace NRadGui {
bool IsMouseHoveringRect(const C2Vector &rectmin, const C2Vector &rectmax, bool clip)
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return false;
    if (ClampedVpIx_(Viewport()) != ClampedVpIx_(CursorViewport()))
        return false;
    bool result = ImGui::IsMouseHoveringRect(C_(rectmin), C_(rectmax), clip);
    return result;
}
}}

namespace NRadEngine { namespace NRadGui {
unsigned int CtrlKeyDigital()
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame())
        return 0;
    return Digital(eKeyLeftControl) || Digital(eKeyRightControl);
}
}}

namespace NRadEngine { namespace NRadGui {
unsigned int CursorEnabled()
{
    if (!gCursor)
        return 0;
    if (gCursorEnabled || gOverrideCursorEnabled || gBalancedCursorOverride > 0)
        return 1;
    if (!gHideGui)
        return 1;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGui {
void SetCursorEnabled(unsigned int on) { gCursorEnabled = on; }
}}

namespace NRadEngine { namespace NRadGui {
static ImVec2 SP_(const C2Vector &v)
{
    ImGui::SetCursorPos(ImVec2(v.x, v.y));
    return ImGui::GetCursorScreenPos();
}
}}

namespace NRadEngine { namespace NRadGui {
void Text(const char *text) { TextF("%s", text); }
}}

namespace NRadEngine { namespace NRadGui {
void SetMouseCooperativeWindow(int *win) { gMouseCoopWindow = win; }
}}

namespace NRadEngine {
namespace NRadGui {
RadGuiState CreateRadGuiState() {
    RadGuiState guistate;
    guistate.imguicontext = RAD_NEW_IN_(CMemoryContext::System(), ImGuiContext)();
    guistate.previouslyhidegui = false;
    return guistate;
}
void Frame(const C2Vector &pos, const C2Vector &size, const CImVector &col, float thickness, float rounding)
{
    CAllocatorSelect mem_(gAlloc);
    if (!InFrame() || GuiHidden())
        return;
    ImDrawList *drawlist = ImGui::GetWindowDrawList();
    const ImU32 color = col;
    const float right = pos.x + size.x - rounding;
    const float left = pos.x + rounding;
    const float bottom = pos.y + size.y - rounding;
    const float top = pos.y + rounding;
    drawlist->PathClear();
    drawlist->PathArcToFast(SP_(C2Vector(right, bottom)), rounding, 0, 3);
    drawlist->PathArcToFast(SP_(C2Vector(left, bottom)), rounding, 3, 6);
    drawlist->PathArcToFast(SP_(C2Vector(left, top)), rounding, 6, 9);
    drawlist->PathArcToFast(SP_(C2Vector(right, top)), rounding, 9, 12);
    drawlist->PathStroke(color, true, thickness);
}
void SetBackgroundHostsEnabled(unsigned int f) { gBackgroundHostWindowsEnabled = f; }
}
}

namespace NRadEngine { namespace NRadGui {
void SetCursorViewport(unsigned __int64 vp) { gCursorViewport = vp; }
unsigned int DemonEnabled() { return gDemon.enabled && !CursorEnabled(); }
}}

namespace NRadEngine { namespace NRadGui {
void SetDemonEnabled(unsigned int on) { gDemon.enabled = on; }
}}

namespace NRadEngine { namespace NRadGui {
void Render(SGThreadContext &context, const SGRenderTarget &rendertarget, SGUIRenderData &data)
{
    ImDrawData *drawdata = ImGui::GetDrawData();
    if (!drawdata)
        return;
    if (drawdata->CmdListsCount == 0)
        return;
    RAD_ASSERT(data.vbuffer.Stride() == sizeof(ImDrawVert));
    RAD_ASSERT(data.ibuffer.Stride() == sizeof(ImDrawIdx));
    unsigned __int64 totalvtxcount = drawdata->TotalVtxCount;
    unsigned __int64 totalidxcount = drawdata->TotalIdxCount;
    RAD_ASSERT(totalvtxcount < data.maxverts);
    RAD_ASSERT(totalidxcount < data.maxindices);
    if (totalvtxcount > data.maxverts || totalidxcount > data.maxindices)
        return;

    SGMarker marker(context, "ImGui Rendering");
    gCurrentRenderContext = &context;
    gCurrentRenderData = &data;
    gCurrentRenderTarget = &rendertarget;

    CGlobal<CGDisplay> display(nullptr);
    float dw = static_cast<float>(display->Width());
    float dh = static_cast<float>(display->Height());
    C44Matrix viewproj;
    viewproj.Ortho2D(dw, dh, -1.0f, 1.0f);
    data.constants.screenwidth = dw;
    data.constants.screenheight = dh;
    for (unsigned __int64 i = 0; i < 2; ++i)
        data.constants.viewproj[i] = viewproj;

    ImDrawVert *vertices = data.vbuffer.Map<ImDrawVert>();
    unsigned int *indices = data.ibuffer.Map<unsigned int>();
    for (int i = 0; i < drawdata->CmdListsCount; ++i)
    {
        const ImDrawList *cmdlist = drawdata->CmdLists[i];
        RAD_ASSERT(cmdlist);
        CMemory::Copy(vertices, cmdlist->VtxBuffer.Data, cmdlist->VtxBuffer.size() * sizeof(ImDrawVert));
        CMemory::Copy(indices, cmdlist->IdxBuffer.Data, cmdlist->IdxBuffer.size() * sizeof(ImDrawIdx));
        int ioffset = 0;
        const ImDrawVert *vertices_ = cmdlist->VtxBuffer.Data;
        for (const ImDrawCmd &cmd : cmdlist->CmdBuffer)
        {
            if (cmd.UserCallback)
                cmd.UserCallback(cmdlist, &cmd);
            else
            {
                if (gSRScale.x != 1.0f || gSRScale.y != 1.0f || gSRRotate != 0.0f)
                {
                    const C2Vector center = C2Vector((cmd.ClipRect.x + cmd.ClipRect.z) * 0.5f, (cmd.ClipRect.y + cmd.ClipRect.w) * 0.5f) + gSROriginOffset;
                    float cs, sn;
                    CMath::SinCos(gSRRotate, sn, cs);
                    for (unsigned __int64 j = 0; j < cmd.ElemCount; ++j)
                    {
                        const int idx = indices[ioffset + j];
                        const ImDrawVert &src = vertices_[idx];
                        ImDrawVert &dst = vertices[idx];
                        const float dx = (src.pos.x - center.x) * gSRScale.x;
                        const float dy = (src.pos.y - center.y) * gSRScale.y;
                        dst.pos.x = center.x + (dx * cs + dy * sn);
                        dst.pos.y = center.y + (-dx * sn + dy * cs);
                    }
                }
                ioffset += cmd.ElemCount;
            }
        }
        vertices += cmdlist->VtxBuffer.size();
        indices += cmdlist->IdxBuffer.size();
    }
    data.vbuffer.Unmap();
    data.ibuffer.Unmap();
    vertices = nullptr;
    indices = nullptr;

    CGRawInterface::UnbindIAResources(context);
    CGRawInterface::SetVertexShader(context, data.vshader.Shader());
    CGRawInterface::SetPixelShader(context, data.pshader.Shader());
    CGRawInterface::SetPrimitiveType(context, eTriangles);
    CGRawInterface::SetDepthStencilState(context, 0);
    CGRawInterface::SetRasterizerState(context, eRSNoCull, 0);
    CGRawInterface::SetBlendMode(context, eBlendTransparent);
    CGRawInterface::SetVSInputBuffers(context, data.vbuffer.BufferInput(), 0, 0, 0);
    CGRawInterface::SetPSSamplers(context, CGRawInterface::LinearClampSampler(), 0);

    ImVec2 displaysize(dw, dh);
    int voffset = 0;
    int ioffset = 0;
    for (int i = 0; i < drawdata->CmdListsCount; ++i)
    {
        const ImDrawList *cmdlist = drawdata->CmdLists[i];
        RAD_ASSERT(cmdlist);
        int idxstart = ioffset;
        for (const ImDrawCmd &cmd : cmdlist->CmdBuffer)
        {
            if (cmd.UserCallback)
                cmd.UserCallback(cmdlist, &cmd);
            else
            {
                data.constants.voffset = voffset;
                data.cbuffer.MapAndSetData(data.constants);
                data.cbuffer.ConstantBufferBind(context, 17);
                if (cmd.TextureId == nullptr)
                    CGRawInterface::SetPSInputTextures(context, gFontTexture.Texture(), 0);
                else
                    CGRawInterface::SetPSInputTextures(context, *static_cast<const SGTexture *>(cmd.TextureId), 0);

                unsigned int x = 0;
                unsigned int y = 0;
                unsigned int w = static_cast<unsigned int>(displaysize.x);
                unsigned int h = static_cast<unsigned int>(displaysize.y);
                if (gEnableScissor)
                {
                    x = static_cast<unsigned int>(cmd.ClipRect.x);
                    y = static_cast<unsigned int>(cmd.ClipRect.y);
                    w = static_cast<unsigned int>(cmd.ClipRect.z - cmd.ClipRect.x);
                    h = static_cast<unsigned int>(cmd.ClipRect.w - cmd.ClipRect.y);
                    const unsigned __int64 vpidx = RenderVpIx_(gCurrentRenderViewport);
                    if (vpidx < 4)
                    {
                        C2iVector dispsz(static_cast<unsigned int>(displaysize.x), static_cast<unsigned int>(displaysize.y));
                        C4Vector offscale = gCurrentRenderViewport < 4 ? CGRenderConfig::ViewportDisplayOffsetScale(vpidx, dispsz) : C4Vector(0.0f, 0.0f, 1.0f, 1.0f);
                        offscale.y = 1.0f - offscale.y - offscale.w;
                        const unsigned __int64 cidx = ClampedVpIx_(gCurrentRenderViewport);
                        offscale.z /= gVPCorrect[cidx].x;
                        offscale.w /= gVPCorrect[cidx].y;
                        x = static_cast<unsigned int>(x * offscale.z + dispsz.x * offscale.x);
                        y = static_cast<unsigned int>(y * offscale.w + dispsz.y * offscale.y);
                        w = static_cast<unsigned int>(w * offscale.z);
                        h = static_cast<unsigned int>(h * offscale.w);
                    }
                }
                RAD_ASSERT((cmd.ElemCount % 3) == 0);
                if (w > 0 && h > 0)
                {
                    CGRawInterface::SetScissor(context, x, y, w, h);
                    CGRawInterface::DrawIndexed(context, cmd.ElemCount, data.ibuffer.IndexBuffer(), data.ibuffer.Stride() == 2 ? 2 : 4, idxstart);
                }
                idxstart += cmd.ElemCount;
            }
        }
        voffset += cmdlist->VtxBuffer.size();
        ioffset += cmdlist->IdxBuffer.size();
        RAD_ASSERT(ioffset == idxstart);
    }

    CGRawInterface::SetScissor(context, 0, 0, static_cast<unsigned int>(displaysize.x), static_cast<unsigned int>(displaysize.y));
    context.InvalidateCachedState();
    CGDrawDataBase::ResetCachedState();
    CGRawInterface::UnbindIAResources(context);
    gCurrentRenderData = nullptr;
    gCurrentRenderTarget = nullptr;
    gCurrentRenderContext = nullptr;
}
}}

#include "engine/libs/gs/cgrendertexture.h"
#include "engine/libs/numerics/cquad.h"
namespace NRadEngine { namespace NRadGui {
static void RenderCommandSelectRenderTarget(const ImDrawList *, const ImDrawCmd *cmd)
{
    RAD_ASSERT(gCurrentRenderContext != nullptr);
    RAD_ASSERT(gCurrentRenderData != nullptr);
    CGRenderTexture *rt = static_cast<CGRenderTexture *>(cmd->UserCallbackData);
    RAD_ASSERT(rt != nullptr);
    SGThreadContext &context = *gCurrentRenderContext;
    CGRawInterface::SetRenderTarget(context, rt->RenderTarget());
    CGRawInterface::ClearRenderTarget(context, rt->RenderTarget(), C4Vector(0.0f));
    const float w = static_cast<float>(rt->Width());
    const float h = static_cast<float>(rt->Height());
    C44Matrix om;
    om.Ortho2D(w, h, -1.0f, 1.0f);
    for (unsigned __int64 i = 0; i < 2; ++i)
        gCurrentRenderData->constants.viewproj[i] = om;
    gCurrentRenderData->constants.screenwidth = w;
    gCurrentRenderData->constants.screenheight = h;
    CGRawInterface::SetViewport(context, 0, 0, static_cast<unsigned int>(w), static_cast<unsigned int>(h), 0.0f, 1.0f);
}

static void RenderCommandTextureGenerateMipMaps(const ImDrawList *, const ImDrawCmd *cmd)
{
    RAD_ASSERT(gCurrentRenderContext != nullptr);
    CGRenderTexture *rt = static_cast<CGRenderTexture *>(cmd->UserCallbackData);
    RAD_ASSERT(rt != nullptr);
    SGThreadContext &context = *gCurrentRenderContext;
    rt->GenerateMipMaps(context);
}

static void RenderCommandRestoreRenderTarget(const ImDrawList *, const ImDrawCmd *)
{
    RAD_ASSERT(gCurrentRenderContext != nullptr);
    RAD_ASSERT(gCurrentRenderTarget != nullptr);
    const SGRenderTarget *rt = gCurrentRenderTarget;
    RAD_ASSERT(rt != nullptr);
    SGThreadContext &context = *gCurrentRenderContext;
    CGRawInterface::SetRenderTarget(context, *rt);
    unsigned int w, h;
    CGRawInterface::GetRenderTargetInfo(*rt, w, h);
    C44Matrix om;
    om.Ortho2D(static_cast<float>(w), static_cast<float>(h), -1.0f, 1.0f);
    for (unsigned __int64 i = 0; i < 2; ++i)
        gCurrentRenderData->constants.viewproj[i] = om;
    gCurrentRenderData->constants.screenwidth = static_cast<float>(w);
    gCurrentRenderData->constants.screenheight = static_cast<float>(h);
    CGRawInterface::SetViewport(context, 0, 0, w, h, 0.0f, 1.0f);
}

void BeginRenderTexture(const char *name, const CGRenderTexture &texture)
{
    RAD_ASSERT(gCurrentRenderTexture == nullptr);
    gCurrentRenderTexture = &texture;
    const float w = static_cast<float>(texture.Width());
    const float h = static_cast<float>(texture.Height());
    ImGuiIO &io = ImGui::GetIO();
    io.DisplaySize.x = w;
    io.DisplaySize.y = h;
    io.DisplayVisibleMax.x = w;
    io.DisplayVisibleMax.y = h;
    BeginVisibleGui();
    PushStyleVar(eGuiStyleVarWindowRounding, 0.0f);
    PushStyleVar(eGuiStyleVarWindowPadding, C2Vector(0.0f, 0.0f));
    PushStyleVar(eGuiStyleVarWindowMinSize, C2Vector(0.0f, 0.0f));
    PushStyleColor(eGuiColorWindowBg, CImVector::kClear);
    SetNextWindowPos(C2Vector(0.0f, 0.0f), eGuiCondAlways);
    SetNextWindowSize(C2Vector(w, h), eGuiCondAlways);
    CFlagsT<unsigned int, 1> opts(0);
    opts.Set(eGuiWindowNoTitleBar);
    opts.Set(eGuiWindowNoResize);
    opts.Set(eGuiWindowNoMove);
    opts.Set(eGuiWindowNoScrollbar);
    opts.Set(eGuiWindowNoScrollWithMouse);
    opts.Set(eGuiWindowNoCollapse);
    opts.Set(eGuiWindowNoSavedSettings);
    opts.Set(eGuiWindowNoFocusOnAppearing);
    opts.Set(eGuiWindowNoBringToFrontOnFocus);
    bool open = true;
    Begin(name, &open, opts);
    SetCursorPos(C2Vector(0.0f, 0.0f));
    ImDrawList *drawlist = ImGui::GetWindowDrawList();
    drawlist->AddCallback(RenderCommandSelectRenderTarget, const_cast<CGRenderTexture *>(gCurrentRenderTexture));
}

#ifndef LEQ_ANDROID  // the PC linker dropped it: no user, and it calls functions that src/ does not have
void EndRenderTexture()
{
    RAD_ASSERT(gCurrentRenderTexture != nullptr);
    ImDrawList *drawlist = ImGui::GetWindowDrawList();
    drawlist->AddCallback(RenderCommandRestoreRenderTarget, nullptr);
    drawlist->AddCallback(RenderCommandTextureGenerateMipMaps, const_cast<CGRenderTexture *>(gCurrentRenderTexture));
    End();
    PopStyleColor();
    PopStyleVar();
    PopStyleVar();
    PopStyleVar();
    EndVisibleGui();
    ImGuiIO &io = ImGui::GetIO();
    CGlobal<CGDisplay> display(nullptr);
    io.DisplaySize.x = static_cast<float>(display->Width());
    io.DisplaySize.y = static_cast<float>(display->Height());
    const CQuad safe = CGRenderConfig::TextSafeRenderArea(C2Vector(io.DisplaySize.x, io.DisplaySize.y));
    io.DisplayVisibleMin = C_(safe.BottomLeft());
    io.DisplayVisibleMax = C_(safe.TopRight());
    gCurrentRenderTexture = nullptr;
}
#endif
}}

#ifndef LEQ_ANDROID  // only for the order of the PC exe
namespace NRadEngine {
template void CTableA<float, 0>::Grow(const float *, unsigned __int64);
template void CTableA<float, 0>::SetEntry(unsigned __int64, const float *, unsigned __int64) const;
template CTableA<float, 0>::~CTableA();
template CTable<float>::~CTable();
template CMemBlockTA<float, 0>::~CMemBlockTA();
}
#endif
#include "engine/libs/essentials/cglobal.h"
namespace NRadEngine { class CGRenderer; }
namespace NRadEngine {
const char *StandIn_gui_text() { return "Linear allocator %s is out of memory (used: %llu, available: %llu, requested: %llu)"; }
void StandIn_gui_const(float *p, float x) {
    p[0] = x * 4.76837158e-07f, p[2] = x * 0.0174532924f, p[4] = x * 1.4f, p[6] = x * 3.0f, p[8] = x * 3.14159274f, p[10] = x * 6.28318548f, p[12] = x * 57.2957802f, p[14] = x * 360.0f, p[16] = x * -360.0f;
}
CGRenderer *StandIn_gui_renderer() { return CGlobal<CGRenderer, 0>::Instance(); }
}
