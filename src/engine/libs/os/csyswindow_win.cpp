#include "numerics/cmath.h"
#include "containers/chashtable.h"
#include "containers/cfixedstring.h"
#include "essentials/cmemorycontext.h"
#include "essentials/callocator.h"
#include "essentials/cmemory.h"
#include "containers/cflags.h"
#include "numerics/c2vector.h"
#include "numerics/cquad.h"
#include "essentials/callocatorselect.h"
#include "containers/cmemparms.h"
#include "os/csyswindow.h"
#include <windows.h>
#include <stdio.h>
#include <io.h>
#include <fcntl.h>
namespace NRadEngine {
enum EWindowEvents : int { eWEAltEnterPressed = 1, eWEEscapePressed = 2, eWEF10Pressed = 4, eWEF11Pressed = 8, eWEWindowDestroyed = 16 };
}

namespace NRadEngine {

CFixedStringT<512> gHistory[20];

static CFlagsT<unsigned int, 1> gWindowEvents;
static void (*ttycb)(const char *);
void CSysWindow::SetTTYInput(void (*cb)(const char *)) { ttycb = cb; }
static unsigned int gShowSystemCursor = 1;

}
namespace NRadEngine {
static LRESULT CALLBACK WindowProc(HWND wnd, UINT msg, WPARAM wparam, LPARAM lparam) {
    switch (msg) {
    case WM_KEYDOWN:
        switch (wparam) {
        case VK_ESCAPE:
            gWindowEvents.Set(eWEEscapePressed);
            break;
        case VK_F10:
            gWindowEvents.Set(eWEF10Pressed);
            break;
        case VK_F11:
            gWindowEvents.Set(eWEF11Pressed);
            break;
        }
        break;

    case WM_CLOSE:
        DestroyWindow(wnd);
        return 0;

    case WM_DESTROY:
        gWindowEvents.Set(eWEWindowDestroyed);
        break;

    case WM_SYSKEYDOWN:
        if (wparam == VK_RETURN)
            gWindowEvents.Set(eWEAltEnterPressed);
        else if (wparam == VK_F10)
            gWindowEvents.Set(eWEF10Pressed);
        else if (wparam == VK_F4)
            return DefWindowProcA(wnd, msg, wparam, lparam);
        break;

    case WM_SETCURSOR:
        if (!gShowSystemCursor) {
            POINT pt = {};
            GetCursorPos(&pt);
            ScreenToClient(wnd, &pt);
            RECT rc = {};
            GetClientRect(wnd, &rc);
            rc.right -= rc.left;
            rc.bottom -= rc.top;
            if (pt.x >= 0 && pt.x <= rc.right && pt.y >= 0 && pt.y <= rc.bottom) {
                SetCursor(NULL);
                return TRUE;
            }
            return DefWindowProcA(wnd, msg, wparam, lparam);
        }
        return DefWindowProcA(wnd, msg, wparam, lparam);

    default:
        return DefWindowProcA(wnd, msg, wparam, lparam);
    }
    return 0;
}
}
namespace NRadEngine {

static const char *const kWindowClassName = "WindowsClass";

}
namespace NRadEngine {
int *CSysWindow::Create(const char *name, const CQuad &extents, unsigned int hidden) {
    WNDCLASSEXA winclass;
    winclass.cbSize = sizeof(WNDCLASSEXA);
    winclass.style = CS_HREDRAW | CS_VREDRAW;
    winclass.lpfnWndProc = WindowProc;
    winclass.lpszClassName = kWindowClassName;
    winclass.hInstance = GetModuleHandleA(NULL);
    winclass.hIcon = NULL;
    winclass.hIconSm = NULL;
    winclass.hCursor = LoadCursorA(NULL, IDC_ARROW);
    winclass.hbrBackground = NULL;
    winclass.lpszMenuName = NULL;
    winclass.cbClsExtra = 0;
    winclass.cbWndExtra = 0;
    RegisterClassExA(&winclass);

    const C2Vector wpos = extents.BottomLeft();
    const C2Vector diag = extents.Diagonal();
    const unsigned RAD_LONG style = hidden ? WS_OVERLAPPEDWINDOW : WS_OVERLAPPEDWINDOW | WS_VISIBLE;
    const RAD_LONG xpos = (RAD_LONG)wpos.x;
    const RAD_LONG ypos = (RAD_LONG)wpos.y;
    RECT rect = {};
    rect.left = xpos;
    rect.top = ypos;
    rect.right = (RAD_LONG)(diag.x + wpos.x);
    rect.bottom = (RAD_LONG)(diag.y + wpos.y);
    AdjustWindowRectEx(&rect, style, FALSE, 0);

    int *window = (int *)CreateWindowExA(0, kWindowClassName, name, style, xpos, ypos, rect.right - rect.left,
                                         rect.bottom - rect.top, NULL, NULL, winclass.hInstance, NULL);
    if (window) {
        if (!hidden)
            ShowWindow((HWND)window, SW_SHOWNORMAL);
        ::UpdateWindow((HWND)window);
    }

    return window;
}
}

namespace NRadEngine {

void CSysWindow::Destroy(int *handle) {
    DestroyWindow((HWND)handle);
    UnregisterClassA(kWindowClassName, GetModuleHandleA(NULL));
}

void CSysWindow::SetPosition(int *handle, int x, int y) {
    SetWindowPos((HWND)handle, NULL, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
}

unsigned int CSysWindow::IsValid(int *handle) {
    return IsWindow((HWND)handle) != 0;
}

unsigned int CSysWindow::HasFocus(int *handle) {
    return ExternalProcessWindowHasFocus(handle);
}

unsigned int CSysWindow::IsForeground(int *handle) {
    return (HWND)handle == GetForegroundWindow();
}
}

namespace NRadEngine {
unsigned int CSysWindow::IsActive(int *handle) {
    return (HWND)handle == GetActiveWindow();
}

void CSysWindow::Show(int *handle) {
    ShowWindow((HWND)handle, SW_SHOW);
}

unsigned int CSysWindow::CreateTTY(const char *title) {
    if (!AllocConsole())
        return 0;
    freopen("CONOUT$", "w", stdout);
    freopen("CONOUT$", "w", stdout);
    SetConsoleTitleA(title);
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO info;
    GetConsoleScreenBufferInfo(console, &info);
    if (info.dwSize.Y < 800)
        info.dwSize.Y = 800;
    SetConsoleScreenBufferSize(console, info.dwSize);
    *stdout = *_fdopen(_open_osfhandle((intptr_t)console, _O_TEXT), "w");
    setvbuf(stdout, NULL, _IONBF, 0);
    const int input = _open_osfhandle((intptr_t)GetStdHandle(STD_INPUT_HANDLE), _O_TEXT);
    if (input != -1) {
        *stdin = *_fdopen(input, "r");
        setvbuf(stdin, NULL, _IONBF, 0);
        *stderr = *_fdopen(_open_osfhandle((intptr_t)GetStdHandle(STD_ERROR_HANDLE), _O_TEXT), "w");
        setvbuf(stderr, NULL, _IONBF, 0);
    }
    return 1;
}

void CSysWindow::PositionTTY(const C2Vector &pos) {
    SetWindowPos(GetConsoleWindow(), HWND_NOTOPMOST, (int)pos.x, (int)pos.y, 400, 600, SWP_NOSIZE);
}

void CSysWindow::DestroyTTY() {
    FreeConsole();
}
}
namespace NRadEngine {
unsigned int CSysWindow::UpdateWindow(int *handle) {
    gWindowEvents = 0;
    if (!IsWindow((HWND)handle))
        return 0;

    MSG msg = {};
    while (PeekMessageA(&msg, (HWND)handle, 0, 0, PM_REMOVE)) {
        if (msg.message == WM_TIMER && msg.hwnd == (HWND)handle)
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Timer generated for our window"); } while (0);
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }

    SetThreadExecutionState(ES_SYSTEM_REQUIRED | ES_DISPLAY_REQUIRED);

    const unsigned int destroyed = gWindowEvents.True(eWEWindowDestroyed);
    SetWindowLongPtrA(msg.hwnd, GWLP_USERDATA, gWindowEvents.flags[0]);
    gWindowEvents = 0;
    return !destroyed;
}
}
namespace NRadEngine {

void CSysWindow::WindowExtents(int *handle, CQuad &extents) {
    RECT rect = {};
    GetClientRect((HWND)handle, &rect);
    extents = CQuad(C2Vector((float)rect.left, (float)rect.top), C2Vector((float)rect.right, (float)rect.bottom));
}

void CSysWindow::AbsoluteWindowExtents(int *handle, CQuad &extents) {
    RECT rect = {};
    GetWindowRect((HWND)handle, &rect);
    extents = CQuad(C2Vector((float)rect.left, (float)rect.top), C2Vector((float)rect.right, (float)rect.bottom));
}

unsigned int CSysWindow::GetAltEnterStatus(int *handle) {
    return CFlagsT<unsigned int, 1>(GetWindowLongPtrA((HWND)handle, GWLP_USERDATA)).True(eWEAltEnterPressed);
}

unsigned int CSysWindow::GetEscapePressed(int *handle) {
    return CFlagsT<unsigned int, 1>(GetWindowLongPtrA((HWND)handle, GWLP_USERDATA)).True(eWEEscapePressed);
}

unsigned int CSysWindow::GetF10Pressed(int *handle) {
    return CFlagsT<unsigned int, 1>(GetWindowLongPtrA((HWND)handle, GWLP_USERDATA)).True(eWEF10Pressed);
}

unsigned int CSysWindow::GetF11Pressed(int *handle) {
    return CFlagsT<unsigned int, 1>(GetWindowLongPtrA((HWND)handle, GWLP_USERDATA)).True(eWEF11Pressed);
}

void CSysWindow::SetWindowExtents(int *handle, const CQuad &extents) {
    const C2Vector pos = extents.BottomLeft();
    const C2Vector size = extents.Diagonal();
    SetWindowPos((HWND)handle, (HWND)handle, (int)pos.x, (int)pos.y, (int)size.x, (int)size.y, SWP_NOZORDER);
}

void CSysWindow::MinimizeWindow(int *handle) {
    ShowWindow((HWND)handle, SW_SHOWMINNOACTIVE);
}

void CSysWindow::MaximizeWindow(int *handle) {
    HWND hwnd = (HWND)handle;
    WINDOWPLACEMENT placement;
    placement.length = sizeof(placement);
    GetWindowPlacement(hwnd, &placement);
    placement.flags = 0;
    placement.showCmd = SW_SHOWMAXIMIZED;
    SetWindowPlacement(hwnd, &placement);
}

}
namespace NRadEngine {
void CSysWindow::SetClientAreaSize(int *handle, unsigned int w, unsigned int h) {
    RECT rect = {};
    GetWindowRect((HWND)handle, &rect);
    rect.right = rect.left + w;
    rect.bottom = rect.top + h;
    AdjustWindowRectEx(&rect, GetWindowLongA((HWND)handle, GWL_STYLE), FALSE, GetWindowLongA((HWND)handle, GWL_EXSTYLE));
    const int windowwidth = rect.right - rect.left;
    const int windowheight = rect.bottom - rect.top;
    SetWindowPos((HWND)handle, (HWND)handle, 0, 0, windowwidth, windowheight,
                 SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOSENDCHANGING);
}
}
namespace NRadEngine {

void CSysWindow::ShowSystemCursor(unsigned int show) {
    gShowSystemCursor = show;
}

int *CSysWindow::FindWindowByName(const char *name) {
    return (int *)FindWindowA(NULL, name);
}

void CSysWindow::BringToFront(int *handle) {
    SetForegroundWindow((HWND)handle);
}

void CSysWindow::ShowMessageBox(int *handle, const char *msg, const char *caption) {
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0,
                        "================================================================================="); } while (0);
    if (caption)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s\n", caption); } while (0);
    if (msg)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s", msg); } while (0);
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0,
                        "================================================================================="); } while (0);

    MessageBoxA((HWND)handle, msg, caption, MB_OK);
}

}
namespace NRadEngine {
unsigned int CSysWindow::ProcessWindowHasFocus() {
    const unsigned RAD_LONG procid = ::GetCurrentProcessId();
    HWND foreground = GetForegroundWindow();
    unsigned RAD_LONG procid_ = 0;
    GetWindowThreadProcessId(foreground, &procid_);
    return procid_ == procid;
}
}
namespace NRadEngine {

}
namespace NRadEngine {
unsigned int CSysWindow::ExternalProcessWindowHasFocus(int *extwinhandle) {
    const unsigned RAD_LONG threadid = GetWindowThreadProcessId((HWND)extwinhandle, NULL);
    GUITHREADINFO threadinfo;
    threadinfo.cbSize = sizeof(GUITHREADINFO);
    GetGUIThreadInfo(threadid, &threadinfo);
    return threadinfo.hwndFocus == (HWND)extwinhandle;
}
}
namespace NRadEngine {
float CSysWindow::DisplaySafeArea() { return 1.0f; }

float CSysWindow::DisplaySafeAreaMin() { return 1.0f; }
}
