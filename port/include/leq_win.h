#pragma once
#include <windows.h>
#define _In_
#define _In_opt_
#define _In_reads_(x)
#define _In_reads_bytes_(x)
#define _In_reads_opt_(x)
#define _In_z_
#define _Out_
#define _Out_opt_
#define _Out_writes_(x)
#define _Inout_
#define _Inout_opt_
#define _Outptr_
#define _Outptr_opt_
#define _Outptr_opt_result_maybenull_
#define _Use_decl_annotations_
#define _Success_(x)
#ifdef __cplusplus
typedef RECT tagRECT;
enum { MONITOR_DEFAULTTONEAREST = 2, GWL_STYLE = -16 };
#define WS_POPUP 0x80000000u
#define WS_VISIBLE 0x10000000u
struct DISPLAY_DEVICEW {
    unsigned int cb;
    wchar_t DeviceName[32];
    wchar_t DeviceString[128];
    unsigned int StateFlags;
    wchar_t DeviceID[128];
    wchar_t DeviceKey[128];
};
inline HMONITOR MonitorFromRect(const RECT *, unsigned int) { return (HMONITOR)1; }  // the only monitor of DXVK's Android WSI
inline int EnumDisplayDevicesW(const wchar_t *, unsigned int, DISPLAY_DEVICEW *device, unsigned int) { wcscpy(device->DeviceString, L"Quest"); return 1; }
inline int GetWindowRect(HWND, RECT *rect) { rect->left = rect->top = 0; rect->right = 1280; rect->bottom = 720; return 1; }
inline LONG_PTR GetWindowLongPtrA(HWND, int) { return 0; }
inline LONG_PTR SetWindowLongPtrA(HWND, int, LONG_PTR) { return 0; }
void LeqSetWindowSize(int width, int height);  // csyswindow_android.cpp
// The size must be kept: CGDisplay compares it with the size it asked for on every frame, and a
// difference makes the engine flush the GPU and build all its render targets again.
inline int SetWindowPos(HWND, HWND, int, int, int width, int height, unsigned int) { LeqSetWindowSize(width, height); return 1; }
inline int AdjustWindowRect(RECT *, unsigned int, int) { return 1; }
#endif
