// Android twin of csyswindow_win.cpp: one window of a fixed size that is always there; the picture goes to the headset (vr/cvr_android.cpp).
#include "containers/cfixedstring.h"
#include "containers/cflags.h"
#include "numerics/cquad.h"
#include "os/csyswindow.h"
#include "leq_platform.h"

namespace NRadEngine {
CFixedStringT<512> gHistory[20];
static void (*ttycb)(const char *);
static int kWindow = 1;
static float kWidth = 1280.0f, kHeight = 720.0f;

int *CSysWindow::Create(const char *, const CQuad &extents, unsigned int) {
    const C2Vector size = extents.Diagonal();
    if (size.x >= 64.0f && size.y >= 64.0f) {
        kWidth = size.x;
        kHeight = size.y;
    }
    return &kWindow;
}
void CSysWindow::Destroy(int *) {}
void CSysWindow::SetTTYInput(void (*cb)(const char *)) { ttycb = cb; }
unsigned int CSysWindow::IsActive(int *) { return 1; }
unsigned int CSysWindow::UpdateWindow(int *) { return NLeq::PumpEvents(); }
void CSysWindow::WindowExtents(int *, CQuad &extents) { extents = CQuad(C2Vector(0.0f, 0.0f), C2Vector(kWidth, kHeight)); }
void CSysWindow::AbsoluteWindowExtents(int *handle, CQuad &extents) { WindowExtents(handle, extents); }
unsigned int CSysWindow::GetAltEnterStatus(int *) { return 0; }
unsigned int CSysWindow::GetEscapePressed(int *) { return 0; }
void CSysWindow::MinimizeWindow(int *) {}
void CSysWindow::SetClientAreaSize(int *, unsigned int w, unsigned int h) {
    kWidth = (float)w;
    kHeight = (float)h;
}
void CSysWindow::ShowSystemCursor(unsigned int) {}
void CSysWindow::ShowMessageBox(int *, const char *msg, const char *caption) { NLeq::Log("MESSAGE BOX %s: %s", caption ? caption : "", msg ? msg : ""); }
unsigned int CSysWindow::ProcessWindowHasFocus() { return 1; }
unsigned int CSysWindow::ExternalProcessWindowHasFocus(int *) { return 1; }
}  // namespace NRadEngine
void LeqSetWindowSize(int width, int height) { NRadEngine::CSysWindow::SetClientAreaSize(nullptr, (unsigned int)width, (unsigned int)height); }
