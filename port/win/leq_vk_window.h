#pragma once
// The window of the PC game with Vulkan: the whole picture without a headset, the mirror with one. DXGI does this for Direct3D 11.
#include <stdint.h>
#include "../vk/leq_vk_frame.h"
#include "../vk/leq_vk_objects.h"

namespace NLeqVk {
struct SWindow;
SWindow *OpenWindow(void *hwnd, uint32_t width, uint32_t height);  // null: said in the log
void ResizeWindow(SWindow *w, uint32_t width, uint32_t height);
void CloseWindow(SWindow *w);
SImage *WindowTarget(SWindow *w);  // what the engine takes for the back buffer: an image of our own. Views as numbers and as sRGB

// Records the copy of `from` (null: WindowTarget) into the window, at the end of the open frame. wait: for the display (vsync); else the picture is left out when the window has no free image.
void CopyToWindow(SWindow *w, SImage *from, bool wait);
void ShowWindow(SWindow *w);  // after the frame was submitted; submits it if nobody did
}
