#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/scene/ccanvasdisplay.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/numerics/cmath.h"
#include "numerics/c2vector.h"
namespace NRadEngine {
extern const CSymbol64 kBackBuffer;
int CCanvasDisplay::InitializeDisplay(int *hwnd, const CEngineConfig &config, CGRenderTarget *&target) {
    msaamode = CGRenderConfig::MSAAMode();
    splitscreenmode = CGRenderConfig::SplitScreenMode();
    const unsigned __int64 width = CMath::Max<unsigned __int64>(config.extents.Width(), 1);
    const unsigned __int64 height = CMath::Max<unsigned __int64>(config.extents.Height(), 1);
    RAD_CHECK_RETURN(display.Initialize(hwnd, kBackBuffer, width, height, config.initwindowmode));
    target = &display;
    return 0;
}
}

namespace NRadEngine {
int CCanvasDisplay::DestroyDisplay() {
    RAD_RETURN_ON_ERROR(display.Destroy());
    return 0;
}
}

namespace NRadEngine {
int CCanvasDisplay::Resize(unsigned __int64 &width, unsigned __int64 &height, EWindowMode mode) {
#if defined(LEQ_ANDROID)
    // A resize in every frame costs much and shows in nothing but the frame rate, so say so.
    static unsigned int resizes;
    if (++resizes <= 20 || resizes % 200 == 0)
        NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%sresize %u of all render targets: display %u x %u, mode %d", resizes == 20 ? "PROBLEM: many resizes: " : "", resizes, (unsigned int)width, (unsigned int)height, (int)mode);
#endif
    int err = CCanvas::BeforeResize();
    if (err)
        return err;
    err = display.Resize(width, height, mode);
    if (err)
        return err;
    err = CCanvas::Resize(width, height, mode);
    if (err)
        return err;
    msaamode = CGRenderConfig::MSAAMode();
    splitscreenmode = CGRenderConfig::SplitScreenMode();
    for (unsigned __int64 i = 0; i < CGRenderConfig::NumActiveViewports(); ++i)
        renderer.SetCameraCut(i, 1);
    return 0;
}
}

namespace NRadEngine {
unsigned int CCanvasDisplay::NeedsResize(unsigned __int64 width, unsigned __int64 height, EWindowMode mode) {
    const C2iVector size = CGRenderConfig::ViewportTargetSize(C2iVector((int)width, (int)height));
    const C2iVector current = rtmanager.VPTargetSize();
    const ESplitScreenMode split = CGRenderConfig::SplitScreenMode();
    if (splitscreenmode != split && current.x == size.x && current.y == size.y) {
        splitscreenmode = split;
        for (unsigned __int64 i = 0; i < CGRenderConfig::NumActiveViewports(); ++i)
            renderer.SetCameraCut(i, 1);
    }
    unsigned int needs = 0;
    if (display.NeedsResize(width, height, mode))
        needs = 1;
    if (msaamode != CGRenderConfig::MSAAMode())
        needs = 1;
    if (splitscreenmode != split)
        needs = 1;
    if (size != current)
        needs = 1;
    return needs || CCanvas::NeedsResize(width, height, mode);
}
}
