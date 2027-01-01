#include "engine/libs/gs/cgresourcetracker.h"
#include <windows.h>
#include <d3d11.h>
#include "essentials/cglobal.h"
#include "essentials/cmemory.h"
#include "gs/cgrasterizerstate.h"
#include "gs/cgrenderconfig.h"
#include "gs/cgs_win_xb1.h"
#include "gs/cgstatecache_win7.h"
#include "gs/gstypes_win7.h"
#include "numerics/c2vector.h"
#include "numerics/cmath.h"
#include "gs/leq_backend.h"
enum _NvAPI_Status : int { NVAPI_OK = 0 };
enum NVAPI_QUAD_FILLMODE : int { NVAPI_QUAD_FILLMODE_DISABLED = 0, NVAPI_QUAD_FILLMODE_BBOX = 1, NVAPI_QUAD_FILLMODE_FULL_VIEWPORT = 2 };
struct NvAPI_D3D11_RASTERIZER_DESC_EX {
    D3D11_FILL_MODE FillMode;
    D3D11_CULL_MODE CullMode;
    int FrontCounterClockwise;
    int DepthBias;
    float DepthBiasClamp;
    float SlopeScaledDepthBias;
    int DepthClipEnable;
    int ScissorEnable;
    int MultisampleEnable;
    int AntialiasedLineEnable;
    unsigned RAD_LONG ForcedSampleCount;
    bool ProgrammableSamplePositionsEnable;
    bool InterleavedSamplingEnable;
    unsigned char SampleCount;
    unsigned char SamplePositionsX[16];
    unsigned char SamplePositionsY[16];
    bool ConservativeRasterEnable;
    NVAPI_QUAD_FILLMODE QuadFillMode;
    bool PostZCoverageEnable;
    bool CoverageToColorEnable;
    unsigned char CoverageToColorRTIndex;
    unsigned RAD_LONG reserved[16];
};
static_assert(sizeof(NvAPI_D3D11_RASTERIZER_DESC_EX) == 152, "sizeof NvAPI_D3D11_RASTERIZER_DESC_EX");
extern "C" _NvAPI_Status __cdecl NvAPI_D3D11_CreateRasterizerState(ID3D11Device *, const NvAPI_D3D11_RASTERIZER_DESC_EX *, ID3D11RasterizerState **);
namespace NRadEngine {
extern CGSContext gContext;
static const D3D11_CULL_MODE kCullingMode[SGRasterizerStateDesc::kNumCullMode] = { D3D11_CULL_BACK, D3D11_CULL_FRONT, D3D11_CULL_NONE };

void CGRasterizerState::Initialize(const SGRasterizerStateDesc &statedesc_)
{
    LEQ_TO_VK(Initialize_Vk(statedesc_));
    statedesc = statedesc_;
    if (statedesc_.programmablesampling && CGRenderConfig::NVExtensionsEnabled()) {
        NvAPI_D3D11_RASTERIZER_DESC_EX rsdesc;
        CMemory::Fill(&rsdesc, 0, sizeof(rsdesc));
        rsdesc.FillMode = statedesc.wireframe ? D3D11_FILL_WIREFRAME : D3D11_FILL_SOLID;
        rsdesc.CullMode = kCullingMode[statedesc.cullmode];
        rsdesc.FrontCounterClockwise = TRUE;
        rsdesc.DepthBias = statedesc.depthbias;
        rsdesc.DepthBiasClamp = 0.0f;
        rsdesc.SlopeScaledDepthBias = 0.0f;
        rsdesc.DepthClipEnable = statedesc.enablezclip;
        rsdesc.ScissorEnable = TRUE;
        rsdesc.MultisampleEnable = TRUE;
        rsdesc.AntialiasedLineEnable = FALSE;
        rsdesc.ForcedSampleCount = 0;
        rsdesc.ProgrammableSamplePositionsEnable = true;
        rsdesc.InterleavedSamplingEnable = statedesc.interleavedsampling ? true : false;
        rsdesc.SampleCount = (unsigned char)statedesc.numsamples;
        for (unsigned __int64 i = 0; i < 16; ++i) {
            const C2Vector &position = statedesc.samplepositions[i];
            rsdesc.SamplePositionsX[i] = (unsigned char)(unsigned int)CMath::Round(position.x * 16.0f);
            rsdesc.SamplePositionsY[i] = (unsigned char)(unsigned int)CMath::Round(position.y * 16.0f);
        }
        rsdesc.ConservativeRasterEnable = false;
        rsdesc.QuadFillMode = NVAPI_QUAD_FILLMODE_DISABLED;
        rsdesc.PostZCoverageEnable = false;
        rsdesc.CoverageToColorEnable = false;
        rsdesc.CoverageToColorRTIndex = 0;
        ID3D11RasterizerState *rstate = nullptr;
        _NvAPI_Status status = NVAPI_OK;
        status = NvAPI_D3D11_CreateRasterizerState(gContext.device, &rsdesc, &rstate);
        rsstate.data = rstate;
    } else {
        CGlobal<CGStateCache> statecache(nullptr);
        rsstate.data = statecache->GetRasterizerState(statedesc, nullptr);
    }
}
}

namespace NRadEngine {
void CGRasterizerState::Shutdown()
{
    LEQ_TO_VK(Shutdown_Vk());
    if (statedesc.programmablesampling && CGRenderConfig::NVExtensionsEnabled()) {
        if (!rsstate.data)
            return;
        rsstate.data->Release();
    }
    rsstate.data = 0;
}
void CGRasterizerState::Apply(SGThreadContext &context) const
{
    LEQ_TO_VK(Apply_Vk(context));
    context.data->RSSetState(rsstate.data);
}
}
