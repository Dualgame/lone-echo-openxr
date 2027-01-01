#ifdef LEQ_ANDROID
#include "leq_win.h"
#endif
#include "gs/cgs_win_xb1.h"
#include "engine/libs/numerics/srbftypes.h"
#include "gs/cgs.h"
#include "numerics/cquad.h"
#include <d3d11.h>
#include "engine/libs/gs/cgresourcetracker.h"
#include "gs/leq_backend.h"

namespace NRadEngine {
const char* DxLookupError(RAD_LONG result)
{
    if (result == 0x876086f) return "D3DOK_NOAUTOGEN";
    if (result == 0x88760821) return "D3DERR_CONFLICTINGRENDERSTATE";
    if (result == 0x8876081e) return "D3DERR_CONFLICTINGTEXTUREFILTER";
    if (result == 0x88760826) return "D3DERR_CONFLICTINGTEXTUREPALETTE";
    if (result == 0x88760874) return "D3DERR_DEVICEHUNG";
    if (result == 0x88760868) return "D3DERR_DEVICELOST";
    if (result == 0x88760869) return "D3DERR_DEVICENOTRESET";
    if (result == 0x88760870) return "D3DERR_DEVICEREMOVED";
    if (result == 0x88760827) return "D3DERR_DRIVERINTERNALERROR";
    if (result == 0x8876086d) return "D3DERR_DRIVERINVALIDCALL";
    if (result == 0x8876086c) return "D3DERR_INVALIDCALL";
    if (result == 0x8876086b) return "D3DERR_INVALIDDEVICE";
    if (result == 0x88760867) return "D3DERR_MOREDATA";
    if (result == 0x8876086a) return "D3DERR_NOTAVAILABLE";
    if (result == 0x88760866) return "D3DERR_NOTFOUND";
    if (result == 0) return "D3D_OK";
    if (result == 0x8876017c) return "D3DERR_OUTOFVIDEOMEMORY";
    if (result == 0x8876081d) return "D3DERR_TOOMANYOPERATIONS";
    if (result == 0x8876081c) return "D3DERR_UNSUPPORTEDALPHAARG";
    if (result == 0x8876081b) return "D3DERR_UNSUPPORTEDALPHAOPERATION";
    if (result == 0x8876081a) return "D3DERR_UNSUPPORTEDCOLORARG";
    if (result == 0x88760819) return "D3DERR_UNSUPPORTEDCOLOROPERATION";
    if (result == 0x8876081f) return "D3DERR_UNSUPPORTEDFACTORVALUE";
    if (result == 0x88760822) return "D3DERR_UNSUPPORTEDTEXTUREFILTER";
    if (result == 0x8876021c) return "D3DERR_WASSTILLDRAWING";
    if (result == 0x88760818) return "D3DERR_WRONGTEXTUREFORMAT";
    if (result == 0x80004005) return "E_FAIL";
    if (result == 0x80070057) return "E_INVALIDARG";
    if (result == 0x80004002) return "E_NOINTERFACE";
    if (result == 0x80004001) return "E_NOTIMPL";
    if (result == 0x8007000e) return "E_OUTOFMEMORY";
    if (result == 0x887a0006) return "DXGI_ERROR_DEVICE_HUNG";
    if (result == 0x887a0005) return "DXGI_ERROR_DEVICE_REMOVED";
    if (result == 0x887a0007) return "DXGI_ERROR_DEVICE_RESET";
    if (result == 0x887a0020) return "DXGI_ERROR_DRIVER_INTERNAL_ERROR";
    if (result == 0x887a000b) return "DXGI_ERROR_FRAME_STATISTICS_DISJOINT";
    if (result == 0x887a000c) return "DXGI_ERROR_GRAPHICS_VIDPN_SOURCE_IN_USE";
    if (result == 0x887a0001) return "DXGI_ERROR_INVALID_CALL";
    if (result == 0x887a0003) return "DXGI_ERROR_MORE_DATA";
    if (result == 0x887a0021) return "DXGI_ERROR_NONEXCLUSIVE";
    if (result == 0x887a0022) return "DXGI_ERROR_NOT_CURRENTLY_AVAILABLE";
    if (result == 0x887a0002) return "DXGI_ERROR_NOT_FOUND";
    if (result == 0x887a0023) return "DXGI_ERROR_REMOTE_CLIENT_DISCONNECTED";
    if (result == 0x887a0024) return "DXGI_ERROR_REMOTE_OUTOFMEMORY";
    if (result == 0x887a000a) return "DXGI_ERROR_WAS_STILL_DRAWING";
    if (result == 0x887a0004) return "DXGI_ERROR_UNSUPPORTED";
    return "UNKNOWN DX ERROR";
}
}

namespace NRadEngine {
void CGS::GpuYield() { LEQ_TO_VK(GpuYield_Vk()); }
}

namespace NRadEngine {
extern CGSContext gContext;

unsigned int NRadEngine::CGS::DisplayIndexFromRectangle(const NRadEngine::CQuad & extents)
{
    LEQ_TO_VK(DisplayIndexFromRectangle_Vk(extents));
    unsigned int displayidx = 0xffffffffu;
    RECT rect;
    rect.left = (LONG)extents.l.x;
    rect.top = (LONG)extents.l.y;
    rect.right = (LONG)extents.h.x;
    rect.bottom = (LONG)extents.h.y;

    HMONITOR mon = MonitorFromRect(&rect, MONITOR_DEFAULTTONEAREST);
    for (unsigned __int64 i = 0; i < displaycount; i++)
    {
        if (gContext.outputs[i] != NULL)
        {
            DXGI_OUTPUT_DESC outdesc;
            gContext.outputs[i]->GetDesc(&outdesc);
            if (outdesc.Monitor == mon)
            {
                displayidx = uint32_(i);
                break;
            }
        }
    }
    return displayidx;
}
}

extern "C" {
__declspec(dllexport) unsigned RAD_LONG AmdPowerXpressRequestHighPerformance = 1;
__declspec(dllexport) unsigned RAD_LONG NvOptimusEnablement = 1;
}
