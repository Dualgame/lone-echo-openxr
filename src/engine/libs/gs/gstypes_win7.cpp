#include "engine/libs/gs/gstypes_win7.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include <d3d11.h>
#include <string.h>
#include "gs/gstypes_win7.h"
#include "gs/cgdrawdata.h"
#include "gs/cgrawinterface.h"
#include "gs/cgrenderconfig.h"
#include "gs/leq_backend.h"
#include "engine/libs/essentials/csymbol64.h"

NRadEngine::SGVertexShader::SGVertexShader() : vsbytecode(nullptr), bytecodesize(0), bytecodehash(0xffffffff) {}

namespace NRadEngine {
SGStreamOutData::SGStreamOutData() : numsobuffers(0), _pad(0)
{
    for (unsigned __int64 i = 0; i < 4; ++i) {
        sobuffers[i] = 0;
        sobufferoffsets[i] = 0;
    }
}
}

namespace NRadEngine {
SGDrawData::SGDrawData() : inputlayout(0), ibuffer(0), vtxstart(0), vtxcount(0), ibfmt(0), idxcount(0), idxstart(0), primtype(0)
{
    for (unsigned __int64 i = 0; i < 4; ++i) {
        vbuffers[i] = 0;
        vtxoffsets[i] = 0;
        vtxstrides[i] = 0;
    }
}
}

namespace NRadEngine {
void SGThreadContext::PrepareForRendering(const SGDisplay* display, unsigned int clear, unsigned int)
{
    data->ClearState();
    CGDrawDataBase::ResetCachedState();
    CGRawInterface::UnbindIAResources(*this);
#ifndef LEQ_VK  // no window
    const unsigned int enabled = !CGRenderConfig::VREnabled();
    if (!LeqVulkan() && clear && display && enabled) {
        D3D11_BOX box;
        memset(&box, 0, sizeof(box));
        box.left = 0;
        box.right = 1;
        box.top = 0;
        box.bottom = 1;
        box.front = 0;
        box.back = 1;
        data->CopySubresourceRegion(display->backbuffer, 0, 0, 0, 0, display->dummytex, 0, &box);
    }
#endif
}
}

void NRadEngine::SGThreadContext::EndFrame() {}
