#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/numerics/srbftypes.h"
#include "gs/cgdepthstencilstate.h"
#include "gs/cgs_win_xb1.h"
#include <d3d11.h>
#include "engine/libs/gs/cgtables_win7.h"
#include "gs/leq_backend.h"

namespace NRadEngine {
    extern CGSContext gContext;
}

void NRadEngine::CGDepthStencilState::Initialize(const NRadEngine::SGDepthStencilStateDesc &statedesc_)
{
    LEQ_TO_VK(Initialize_Vk(statedesc_));
    statedesc = statedesc_;

    if (statedesc.stencilmode == SGDepthStencilStateDesc::eStencilOneSided)
    {
        statedesc.backstencilstate = statedesc.frontstencilstate;
    }

    D3D11_DEPTH_STENCIL_DESC dsdesc;
    dsdesc.DepthEnable = (statedesc.depthtest != 0) || (statedesc.depthwrite != 0);
    dsdesc.DepthWriteMask = statedesc.depthwrite ? D3D11_DEPTH_WRITE_MASK_ALL : D3D11_DEPTH_WRITE_MASK_ZERO;
    dsdesc.DepthFunc = (D3D11_COMPARISON_FUNC)kTestFunc[statedesc.depthtestfunc];
    if (statedesc.depthtest == 0)
    {
        dsdesc.DepthFunc = D3D11_COMPARISON_ALWAYS;
    }
    dsdesc.StencilEnable = (statedesc.stencilmode == SGDepthStencilStateDesc::eStencilOneSided) ||
                           (statedesc.stencilmode == SGDepthStencilStateDesc::eStencilTwoSided);
    dsdesc.StencilReadMask = statedesc.readmask;
    dsdesc.StencilWriteMask = statedesc.writemask;
    dsstate.stencilref = statedesc.stencilref;

    const SGStencilStateDesc &front = statedesc.frontstencilstate;
    dsdesc.FrontFace.StencilPassOp = (D3D11_STENCIL_OP)kStencilOp[front.passop];
    dsdesc.FrontFace.StencilDepthFailOp = (D3D11_STENCIL_OP)kStencilOp[front.depthfailop];
    dsdesc.FrontFace.StencilFailOp = (D3D11_STENCIL_OP)kStencilOp[front.failop];
    dsdesc.FrontFace.StencilFunc = (D3D11_COMPARISON_FUNC)kTestFunc[front.func];

    const SGStencilStateDesc &back = statedesc.backstencilstate;
    dsdesc.BackFace.StencilPassOp = (D3D11_STENCIL_OP)kStencilOp[back.passop];
    dsdesc.BackFace.StencilDepthFailOp = (D3D11_STENCIL_OP)kStencilOp[back.depthfailop];
    dsdesc.BackFace.StencilFailOp = (D3D11_STENCIL_OP)kStencilOp[back.failop];
    dsdesc.BackFace.StencilFunc = (D3D11_COMPARISON_FUNC)kTestFunc[back.func];

    ID3D11DepthStencilState *state = NULL;
    gContext.device->CreateDepthStencilState(&dsdesc, &state);
    dsstate.data = state;
}

namespace NRadEngine {
void CGDepthStencilState::Shutdown()
{
    LEQ_TO_VK(Shutdown_Vk());
    if (dsstate.data)
        dsstate.data->Release();
    dsstate.data = 0;
}
void CGDepthStencilState::Apply(SGThreadContext &context) const
{
    LEQ_TO_VK(Apply_Vk(context));
    context.data->OMSetDepthStencilState(dsstate.data, dsstate.stencilref);
}
}
