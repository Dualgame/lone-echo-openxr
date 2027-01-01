#ifdef LEQ_ANDROID
#include "leq_draws.h"
#include "leq_history.h"
#include "leq_platform.h"
#include <sys/system_properties.h>
static bool LeqShaderOption(const char *key, bool preset) {  // read once, at the first shader
    char value[PROP_VALUE_MAX] = {};
    return __system_property_get(key, value) > 0 ? value[0] == '1' : preset;
}
#endif
#ifdef LEQ_ANDROID
#include <unistd.h>
#endif
#include "gs/cgrawinterface_win7.h"
#include "gs/cgrawinterface.h"
#include "gs/gstypes_win7.h"
#include <windows.h>
#include <d3d11.h>
#include "engine/libs/gs/cgtables_win7.h"
#include "error/cerrmsg.h"
#include "error/cerrordb.h"
#include "error/errormacros.h"
#include "essentials/csymbol64.h"
#include "essentials/cmemorycontext.h"
#include "gs/cgs_win_xb1.h"
#include "gs/cgstatecache_win7.h"
#include "gs/gstypes.h"
#include "profile/ctimer.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "gs/leq_backend.h"

namespace NRadEngine {
static unsigned int initcounts[8] = {0};
extern CGSContext gContext;
const char *DxLookupError(RAD_LONG);

#ifndef LEQ_VK
int CGRawInterface::Initialize()
{
    LEQ_TO_VK(Initialize_Vk());
    RAD_RETURN_ON_ERROR(InitCommon());

    D3D11_SAMPLER_DESC desc;
    desc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    desc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
    desc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
    desc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    desc.MipLODBias = 0.0f;
    desc.MaxAnisotropy = 1;
    desc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
    desc.BorderColor[0] = desc.BorderColor[1] = desc.BorderColor[2] = desc.BorderColor[3] = 0.0f;
    desc.MinLOD = 0.0f;
    desc.MaxLOD = D3D11_FLOAT32_MAX;

    ID3D11SamplerState *state = nullptr;
    {
        const HRESULT result_ = gContext.device->CreateSamplerState(&desc, &state);
        if (FAILED(result_))
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgrawinterface_win7.cpp", 92, RAD_SYM("GS: System Error"), "DX Call [%s] failed with result [%s]",
                                        "gContext.device->CreateSamplerState(&desc, &state)", DxLookupError(result_)));
    }
    linearclamp.data = state;

    desc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
    {
        const HRESULT result_ = gContext.device->CreateSamplerState(&desc, &state);
        if (FAILED(result_))
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgrawinterface_win7.cpp", 96, RAD_SYM("GS: System Error"), "DX Call [%s] failed with result [%s]",
                                        "gContext.device->CreateSamplerState(&desc, &state)", DxLookupError(result_)));
    }
    pointclamp.data = state;

    desc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
    desc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
    desc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
    {
        const HRESULT result_ = gContext.device->CreateSamplerState(&desc, &state);
        if (FAILED(result_))
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgrawinterface_win7.cpp", 102, RAD_SYM("GS: System Error"), "DX Call [%s] failed with result [%s]",
                                        "gContext.device->CreateSamplerState(&desc, &state)", DxLookupError(result_)));
    }
    pointwrap.data = state;

    desc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    {
        const HRESULT result_ = gContext.device->CreateSamplerState(&desc, &state);
        if (FAILED(result_))
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgrawinterface_win7.cpp", 106, RAD_SYM("GS: System Error"), "DX Call [%s] failed with result [%s]",
                                        "gContext.device->CreateSamplerState(&desc, &state)", DxLookupError(result_)));
    }
    linearwrap.data = state;

    desc.AddressU = D3D11_TEXTURE_ADDRESS_BORDER;
    desc.AddressV = D3D11_TEXTURE_ADDRESS_BORDER;
    desc.AddressW = D3D11_TEXTURE_ADDRESS_BORDER;
    {
        const HRESULT result_ = gContext.device->CreateSamplerState(&desc, &state);
        if (FAILED(result_))
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgrawinterface_win7.cpp", 112, RAD_SYM("GS: System Error"), "DX Call [%s] failed with result [%s]",
                                        "gContext.device->CreateSamplerState(&desc, &state)", DxLookupError(result_)));
    }
    linearborder.data = state;

    desc.Filter = D3D11_FILTER_COMPARISON_MIN_MAG_MIP_POINT;
    desc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
    desc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
    desc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    desc.ComparisonFunc = D3D11_COMPARISON_LESS_EQUAL;
    {
        const HRESULT result_ = gContext.device->CreateSamplerState(&desc, &state);
        if (FAILED(result_))
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgrawinterface_win7.cpp", 120, RAD_SYM("GS: System Error"), "DX Call [%s] failed with result [%s]",
                                        "gContext.device->CreateSamplerState(&desc, &state)", DxLookupError(result_)));
    }
    shadowcompare.data = state;
    return 0;
}
#endif
}

namespace NRadEngine {
#ifndef LEQ_VK
int CGRawInterface::Shutdown()
{
    LEQ_TO_VK(Shutdown_Vk());
    RAD_RETURN_ON_ERROR(ShutdownCommon());
    if (linearclamp.data) {
        linearclamp.data->Release();
        linearclamp.data = nullptr;
    }
    if (linearwrap.data) {
        linearwrap.data->Release();
        linearwrap.data = nullptr;
    }
    if (linearborder.data) {
        linearborder.data->Release();
        linearborder.data = nullptr;
    }
    if (pointclamp.data) {
        pointclamp.data->Release();
        pointclamp.data = nullptr;
    }
    if (pointwrap.data) {
        pointwrap.data->Release();
        pointwrap.data = nullptr;
    }
    if (shadowcompare.data) {
        shadowcompare.data->Release();
        shadowcompare.data = nullptr;
    }
    return 0;
}
#endif
}
namespace NRadEngine {
#ifndef LEQ_VK
int CGRawInterface::InitializeResources() { LEQ_TO_VK(InitializeResources_Vk()); return 0; }
#endif
}
namespace NRadEngine {
#ifndef LEQ_VK
int CGRawInterface::ShutdownResources() { LEQ_TO_VK(ShutdownResources_Vk()); return 0; }
#endif
}
namespace NRadEngine {
#ifndef LEQ_VK
void CGRawInterface::DeferredFreeAllocations(unsigned int arg0) { LEQ_TO_VK(DeferredFreeAllocations_Vk(arg0)); }
#endif
}

namespace NRadEngine {
#ifndef LEQ_VK
int CGRawInterface::CreateVertexShader(void *header, unsigned __int64 headersize, void *arg2, unsigned __int64 arg3, const char *arg4, unsigned int arg5, SGVertexShader &shader)
{
    LEQ_TO_VK(CreateVertexShader_Vk(header, headersize, arg2, arg3, arg4, arg5, shader));
#ifdef LEQ_ANDROID
    LEQ_ZONE("create shader");
#endif
    ID3D11Device *device = gContext.device;
    {
        const HRESULT result_ = device->CreateVertexShader(header, headersize, nullptr, &shader.data);
#ifdef LEQ_ANDROID
        if (SUCCEEDED(result_))
            ::NLeq::DrawShader(shader.data, header, headersize);
#endif
        if (FAILED(result_))
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgrawinterface_win7.cpp", 199, RAD_SYM("GS: System Error"), "DX Call [%s] failed with result [%s]",
                                        "device->CreateVertexShader(header, headersize, nullptr, &shader.data)", DxLookupError(result_)));
    }
    shader.vsbytecode = header;
    shader.bytecodesize = (unsigned int)headersize;
    return 0;
}
#endif
}

namespace NRadEngine {
#ifndef LEQ_VK
int CGRawInterface::CreateHullShader(void *header, unsigned __int64 headersize, void *arg2, unsigned __int64 arg3, const char *arg4, unsigned int arg5, SGHullShader &shader)
{
    LEQ_TO_VK(CreateHullShader_Vk(header, headersize, arg2, arg3, arg4, arg5, shader));
#ifdef LEQ_ANDROID
    LEQ_ZONE("create shader");
#endif
    ID3D11Device *device = gContext.device;
    {
        const HRESULT result_ = device->CreateHullShader(header, headersize, nullptr, &shader.data);
#ifdef LEQ_ANDROID
        if (SUCCEEDED(result_))
            ::NLeq::DrawShader(shader.data, header, headersize);
#endif
        if (FAILED(result_))
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgrawinterface_win7.cpp", 213, RAD_SYM("GS: System Error"), "DX Call [%s] failed with result [%s]",
                                        "device->CreateHullShader(header, headersize, nullptr, &shader.data)", DxLookupError(result_)));
    }
    return 0;
}
#endif
}

namespace NRadEngine {
#ifndef LEQ_VK
int CGRawInterface::CreateDomainShader(void *header, unsigned __int64 headersize, void *arg2, unsigned __int64 arg3, const char *arg4, unsigned int arg5, SGDomainShader &shader)
{
    LEQ_TO_VK(CreateDomainShader_Vk(header, headersize, arg2, arg3, arg4, arg5, shader));
#ifdef LEQ_ANDROID
    LEQ_ZONE("create shader");
#endif
    ID3D11Device *device = gContext.device;
    {
        const HRESULT result_ = device->CreateDomainShader(header, headersize, nullptr, &shader.data);
#ifdef LEQ_ANDROID
        if (SUCCEEDED(result_))
            ::NLeq::DrawShader(shader.data, header, headersize);
#endif
        if (FAILED(result_))
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgrawinterface_win7.cpp", 224, RAD_SYM("GS: System Error"), "DX Call [%s] failed with result [%s]",
                                        "device->CreateDomainShader(header, headersize, nullptr, &shader.data)", DxLookupError(result_)));
    }
    return 0;
}
#endif
}

namespace NRadEngine {
#ifndef LEQ_VK
int CGRawInterface::CreateGeometryShader(void *header, unsigned __int64 headersize, void *arg2, unsigned __int64 arg3, const char *arg4, unsigned int arg5, SGGeometryShader &shader)
{
    LEQ_TO_VK(CreateGeometryShader_Vk(header, headersize, arg2, arg3, arg4, arg5, shader));
#ifdef LEQ_ANDROID
    LEQ_ZONE("create shader");
#endif
    ID3D11Device *device = gContext.device;
    {
        const HRESULT result_ = device->CreateGeometryShader(header, headersize, nullptr, &shader.data);
#ifdef LEQ_ANDROID
        if (SUCCEEDED(result_))
            ::NLeq::DrawShader(shader.data, header, headersize);
#endif
        if (FAILED(result_))
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgrawinterface_win7.cpp", 235, RAD_SYM("GS: System Error"), "DX Call [%s] failed with result [%s]",
                                        "device->CreateGeometryShader(header, headersize, nullptr, &shader.data)", DxLookupError(result_)));
    }
    return 0;
}
#endif
}

namespace NRadEngine {
extern "C" int agsDriverExtensionsDX11_BeginUAVOverlap(::AGSContext *);
extern "C" int __cdecl NvAPI_D3D11_BeginUAVOverlap(IUnknown *);
extern "C" int __cdecl NvAPI_D3D11_EndUAVOverlap(IUnknown *);
#ifndef LEQ_VK
int CGRawInterface::CreatePixelShader(void *header, unsigned __int64 headersize, void *bytecode, unsigned __int64 bytecodesize, const char *filename, unsigned int apitype, const CTable<unsigned int> &psusagetbl,
    SGPixelShader &shader) {
    LEQ_TO_VK(CreatePixelShader_Vk(header, headersize, bytecode, bytecodesize, filename, apitype, psusagetbl, shader));
#ifdef LEQ_ANDROID
    LEQ_ZONE("create shader");
#endif
    ID3D11Device *device = gContext.device;
    {
#ifdef LEQ_ANDROID
        static const bool history = LeqShaderOption("debug.leq.reproject", true);
        static const bool composite = LeqShaderOption("debug.leq.composite", false);
        std::vector<uint32_t> code;
        if ((history && ::NLeq::GuardHistory(header, headersize, code)) ||
            (composite && ::NLeq::GuardComposite(header, headersize, code))) {
            const auto bytes = code.size() * sizeof(uint32_t);
            if (SUCCEEDED(device->CreatePixelShader(code.data(), bytes, nullptr, &shader.data))) {
                ::NLeq::Log("Pixel guard active (%zu -> %zu bytes)", (size_t)headersize, bytes);
                ::NLeq::DrawShader(shader.data, code.data(), bytes);
                return 0;
            }
            ::NLeq::Log("Pixel guard failed, using original");
        }
#endif
        const HRESULT result_ = device->CreatePixelShader(header, headersize, nullptr, &shader.data);
#ifdef LEQ_ANDROID
        if (SUCCEEDED(result_))
            ::NLeq::DrawShader(shader.data, header, headersize);
#endif
        if (FAILED(result_))
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgrawinterface_win7.cpp", 246, RAD_SYM("GS: System Error"), "DX Call [%s] failed with result [%s]",
                                        "device->CreatePixelShader(header, headersize, nullptr, &shader.data)", DxLookupError(result_)));
    }
    return 0;
}
#endif
}
namespace NRadEngine {
#ifndef LEQ_VK
int CGRawInterface::CreateComputeShader(void *header, unsigned __int64 headersize, void *arg2, unsigned __int64 arg3, const char *arg4, unsigned int arg5, SGComputeShader &shader)
{
    LEQ_TO_VK(CreateComputeShader_Vk(header, headersize, arg2, arg3, arg4, arg5, shader));
#ifdef LEQ_ANDROID
    LEQ_ZONE("create shader");
#endif
    ID3D11Device *device = gContext.device;
    {
#ifdef LEQ_ANDROID
        static const bool guard = LeqShaderOption("debug.leq.blur", false);
        std::vector<uint32_t> code;
        if (guard && ::NLeq::GuardBlur(header, headersize, code)) {
            const auto bytes = code.size() * sizeof(uint32_t);
            if (SUCCEEDED(device->CreateComputeShader(code.data(), bytes, nullptr, &shader.data))) {
                ::NLeq::Log("GuardBlur active (%zu bytes)", bytes);
                ::NLeq::DrawShader(shader.data, code.data(), bytes);
                return 0;
            }
            ::NLeq::Log("GuardBlur failed, using original");
        }
#endif
        const HRESULT result_ = device->CreateComputeShader(header, headersize, nullptr, &shader.data);
#ifdef LEQ_ANDROID
        if (SUCCEEDED(result_))
            ::NLeq::DrawShader(shader.data, header, headersize);
#endif
        if (FAILED(result_))
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgrawinterface_win7.cpp", 257, RAD_SYM("GS: System Error"), "DX Call [%s] failed with result [%s]",
                                        "device->CreateComputeShader(header, headersize, nullptr, &shader.data)", DxLookupError(result_)));
    }
    return 0;
}
#endif
}
namespace NRadEngine {
#ifndef LEQ_VK
void CGRawInterface::DestroyComputeShader(SGComputeShader &shader)
{
    LEQ_TO_VK(DestroyComputeShader_Vk(shader));
    if (shader.data) { shader.data->Release(); shader.data = nullptr; }
}
#endif
#ifndef LEQ_VK
void CGRawInterface::DestroyVertexShader(SGVertexShader &shader)
{
    LEQ_TO_VK(DestroyVertexShader_Vk(shader));
    if (shader.data) { shader.data->Release(); shader.data = nullptr; }
}
#endif
#ifndef LEQ_VK
void CGRawInterface::DestroyHullShader(SGHullShader &shader)
{
    LEQ_TO_VK(DestroyHullShader_Vk(shader));
    if (shader.data) { shader.data->Release(); shader.data = nullptr; }
}
#endif
#ifndef LEQ_VK
void CGRawInterface::DestroyDomainShader(SGDomainShader &shader)
{
    LEQ_TO_VK(DestroyDomainShader_Vk(shader));
    if (shader.data) { shader.data->Release(); shader.data = nullptr; }
}
#endif
#ifndef LEQ_VK
void CGRawInterface::DestroyGeometryShader(SGGeometryShader &shader)
{
    LEQ_TO_VK(DestroyGeometryShader_Vk(shader));
    if (shader.data) { shader.data->Release(); shader.data = nullptr; }
}
#endif
#ifndef LEQ_VK
void CGRawInterface::DestroyPixelShader(SGPixelShader &shader)
{
    LEQ_TO_VK(DestroyPixelShader_Vk(shader));
    if (shader.data) { shader.data->Release(); shader.data = nullptr; }
}
#endif
#ifndef LEQ_VK
void CGRawInterface::DestroyInputBuffer(SGBufferInput &buffer)
{
    LEQ_TO_VK(DestroyInputBuffer_Vk(buffer));
    if (buffer.data) { buffer.data->Release(); buffer.data = nullptr; }
}
#endif
}

namespace NRadEngine {
#ifndef LEQ_VK
SGSamplerState CGRawInterface::GetSampler(const SSamplerData &data) {
    LEQ_TO_VK(GetSampler_Vk(data));
    SGSamplerState sampler;
    unsigned __int64 hash = 0;
    sampler.data = CGlobal<CGStateCache>::Instance()->GetSamplerState(data, &hash);
    return sampler;
}
#endif
}

namespace NRadEngine {

#ifndef LEQ_VK
void CGRawInterface::CreateBlendState(const SGBlendStateDesc &desc, SGBlendState &state)
{
    LEQ_TO_VK(CreateBlendState_Vk(desc, state));
    D3D11_BLEND_DESC blenddesc;
    blenddesc.AlphaToCoverageEnable = desc.alphatocoverage;
    blenddesc.IndependentBlendEnable = desc.seperateblend;
    for (unsigned __int64 i = 0; i < 8; ++i) {
        D3D11_RENDER_TARGET_BLEND_DESC &rt = blenddesc.RenderTarget[i];
        SGRTBlendStateDesc rtblend = desc.rtblends[i];
        rt.BlendEnable = rtblend.enable;
        rt.SrcBlend = (D3D11_BLEND)kBlendFunc[rtblend.colorsrcop];
        rt.DestBlend = (D3D11_BLEND)kBlendFunc[rtblend.colordestop];
        rt.BlendOp = (D3D11_BLEND_OP)kBlendEq[rtblend.coloreq];
        rt.SrcBlendAlpha = (D3D11_BLEND)kBlendFunc[rtblend.alphasrcop];
        rt.DestBlendAlpha = (D3D11_BLEND)kBlendFunc[rtblend.alphadestop];
        rt.BlendOpAlpha = (D3D11_BLEND_OP)kBlendEq[rtblend.alphaeq];
        rt.RenderTargetWriteMask = (UINT8)rtblend.colorwritemask;
    }
    gContext.device->CreateBlendState(&blenddesc, &state.data);
}
#endif
}
namespace NRadEngine {
#ifndef LEQ_VK
void CGRawInterface::DestroyBlendState(SGBlendState &state)
{
    LEQ_TO_VK(DestroyBlendState_Vk(state));
    if (state.data) { state.data->Release(); state.data = nullptr; }
}
#endif
}

namespace NRadEngine {
void SetInputLayout(SGThreadContext &, ::ID3D11InputLayout *);
void SetIndices(SGThreadContext &, ::ID3D11Buffer *, unsigned);
void ClearVertexBuffers(SGThreadContext &);
void SetPrimitiveTopology(SGThreadContext &, unsigned);
void CGRawInterface::UnbindIAResources(SGThreadContext &ctx) {
    SetInputLayout(ctx, nullptr);
    SetIndices(ctx, nullptr, 0x39);
    ClearVertexBuffers(ctx);
    SetPrimitiveTopology(ctx, 0);
}
}

namespace NRadEngine {
void CGRawInterface::UnbindRenderTargets(SGThreadContext &context, unsigned int count)
{
    ID3D11RenderTargetView *views[8] = {};
    context.data->OMSetRenderTargets(count, views, nullptr);
}
}

namespace NRadEngine {
void CGRawInterface::SetRenderTarget(SGThreadContext &context, const SGRenderTarget &target)
{
    ID3D11RenderTargetView *views[1] = { target.data };
    context.data->OMSetRenderTargets(1, views, nullptr);
}
}

namespace NRadEngine {
void CGRawInterface::SetRenderTargets(SGThreadContext &context, const SGRenderTarget &target0, const SGRenderTarget &target1)
{
    ID3D11RenderTargetView *views[2] = { target0.data, target1.data };
    context.data->OMSetRenderTargets(2, views, nullptr);
}
void CGRawInterface::SetRenderTargets(SGThreadContext &context, const SGRenderTarget *targets, unsigned int count, const SGDepthTarget &depth)
{
    ID3D11RenderTargetView *views[8] = {};
    for (unsigned int i = 0; i < count; ++i) views[i] = targets[i].data;
    context.data->OMSetRenderTargets(count, views, depth.data);
}
void CGRawInterface::SetAppendConsumeOffset(::NRadEngine::CGSComputeContext &, ::NRadEngine::EAppendConsumeOffset) {}
void CGRawInterface::UnbindCSOutputs(SGThreadContext &context, unsigned int count)
{
    ID3D11UnorderedAccessView *views[8] = {};
    context.data->CSSetUnorderedAccessViews(0, count, views, nullptr);
}
void CGRawInterface::UnbindCSOutputs(CGSComputeContext &context, unsigned int count)
{
    ID3D11UnorderedAccessView *views[8] = {};
    context.data->CSSetUnorderedAccessViews(0, count, views, nullptr);
}
void CGRawInterface::UnbindCSInputs(SGThreadContext &context, unsigned int num)
{
    CGRawInterfaceWin::UnbindCSInputs(context.data, num);
}
void CGRawInterface::UnbindCSInputs(CGSComputeContext &context, unsigned int num)
{
    CGRawInterfaceWin::UnbindCSInputs(context.data, num);
}
void CGRawInterface::SetCSInputTextures(SGThreadContext &context, const SGTexture &a0, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[1] = { a0.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetCSInputTextures", "CS", startslot, 1, srvs);
#endif
    context.data->CSSetShaderResources(startslot, 1, srvs);
}
void CGRawInterface::SetCSInputTextures(SGThreadContext &context, const SGTexture &a0, const SGTexture &a1, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[2] = { a0.data, a1.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetCSInputTextures", "CS", startslot, 2, srvs);
#endif
    context.data->CSSetShaderResources(startslot, 2, srvs);
}
void CGRawInterface::SetCSInputTextures(CGSComputeContext &context, const SGTexture &a0, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[1] = { a0.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetCSInputTextures", "CS", startslot, 1, srvs);
#endif
    context.data->CSSetShaderResources(startslot, 1, srvs);
}
void CGRawInterface::SetCSInputTextures(CGSComputeContext &context, const SGTexture &a0, const SGTexture &a1, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[2] = { a0.data, a1.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetCSInputTextures", "CS", startslot, 2, srvs);
#endif
    context.data->CSSetShaderResources(startslot, 2, srvs);
}
void CGRawInterface::SetCSInputTextures(CGSComputeContext &context, const SGTexture &a0, const SGTexture &a1, const SGTexture &a2, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[3] = { a0.data, a1.data, a2.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetCSInputTextures", "CS", startslot, 3, srvs);
#endif
    context.data->CSSetShaderResources(startslot, 3, srvs);
}
void CGRawInterface::SetCSInputTextures(CGSComputeContext &context, const SGTexture &a0, const SGTexture &a1, const SGTexture &a2, const SGTexture &a3, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[4] = { a0.data, a1.data, a2.data, a3.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetCSInputTextures", "CS", startslot, 4, srvs);
#endif
    context.data->CSSetShaderResources(startslot, 4, srvs);
}
void CGRawInterface::SetCSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[1] = { a0.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetCSInputBuffers", "CS", startslot, 1, srvs);
#endif
    context.data->CSSetShaderResources(startslot, 1, srvs);
}
void CGRawInterface::SetCSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, const SGBufferInput &a1, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[2] = { a0.data, a1.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetCSInputBuffers", "CS", startslot, 2, srvs);
#endif
    context.data->CSSetShaderResources(startslot, 2, srvs);
}
void CGRawInterface::SetCSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, const SGBufferInput &a1, const SGBufferInput &a2, const SGBufferInput &a3, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[4] = { a0.data, a1.data, a2.data, a3.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetCSInputBuffers", "CS", startslot, 4, srvs);
#endif
    context.data->CSSetShaderResources(startslot, 4, srvs);
}
void CGRawInterface::SetCSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, const SGBufferInput &a1, const SGBufferInput &a2, const SGBufferInput &a3, const SGBufferInput &a4, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[5] = { a0.data, a1.data, a2.data, a3.data, a4.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetCSInputBuffers", "CS", startslot, 5, srvs);
#endif
    context.data->CSSetShaderResources(startslot, 5, srvs);
}
void CGRawInterface::SetCSInputBuffers(CGSComputeContext &context, const SGBufferInput &a0, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[1] = { a0.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetCSInputBuffers", "CS", startslot, 1, srvs);
#endif
    context.data->CSSetShaderResources(startslot, 1, srvs);
}
void CGRawInterface::SetCSInputBuffers(CGSComputeContext &context, const SGBufferInput &a0, const SGBufferInput &a1, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[2] = { a0.data, a1.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetCSInputBuffers", "CS", startslot, 2, srvs);
#endif
    context.data->CSSetShaderResources(startslot, 2, srvs);
}
void CGRawInterface::SetCSInputBuffers(CGSComputeContext &context, const SGBufferInput &a0, const SGBufferInput &a1, const SGBufferInput &a2, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[3] = { a0.data, a1.data, a2.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetCSInputBuffers", "CS", startslot, 3, srvs);
#endif
    context.data->CSSetShaderResources(startslot, 3, srvs);
}
void CGRawInterface::SetCSInputBuffers(CGSComputeContext &context, const SGBufferInput &a0, const SGBufferInput &a1, const SGBufferInput &a2, const SGBufferInput &a3, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[4] = { a0.data, a1.data, a2.data, a3.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetCSInputBuffers", "CS", startslot, 4, srvs);
#endif
    context.data->CSSetShaderResources(startslot, 4, srvs);
}
void CGRawInterface::SetCSInputBuffers(CGSComputeContext &context, const SGBufferInput &a0, const SGBufferInput &a1, const SGBufferInput &a2, const SGBufferInput &a3, const SGBufferInput &a4, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[5] = { a0.data, a1.data, a2.data, a3.data, a4.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetCSInputBuffers", "CS", startslot, 5, srvs);
#endif
    context.data->CSSetShaderResources(startslot, 5, srvs);
}
void CGRawInterface::SetCSOutputTextures(SGThreadContext &context, const SGTextureOutput &a0, unsigned int startslot)
{
    ID3D11UnorderedAccessView *uavs[1] = { a0.data };
    context.data->CSSetUnorderedAccessViews(startslot, 1, uavs, nullptr);
}
void CGRawInterface::SetCSOutputTextures(SGThreadContext &context, const SGTextureOutput &a0, const SGTextureOutput &a1, unsigned int startslot)
{
    ID3D11UnorderedAccessView *uavs[2] = { a0.data, a1.data };
    context.data->CSSetUnorderedAccessViews(startslot, 2, uavs, nullptr);
}
void CGRawInterface::SetCSOutputTextures(CGSComputeContext &context, const SGTextureOutput &a0, unsigned int startslot)
{
    ID3D11UnorderedAccessView *uavs[1] = { a0.data };
    context.data->CSSetUnorderedAccessViews(startslot, 1, uavs, nullptr);
}
void CGRawInterface::SetCSOutputTextures(CGSComputeContext &context, SGTextureOutput *uavs, unsigned int count, unsigned int startslot)
{
    context.data->CSSetUnorderedAccessViews(startslot, count, reinterpret_cast<ID3D11UnorderedAccessView **>(uavs), nullptr);
}
void CGRawInterface::SetCSOutputBuffers(SGThreadContext &context, const SGBufferOutput &buffer, unsigned int slot, unsigned int clearcounts) {
    ID3D11UnorderedAccessView *uav = buffer.data;
    context.data->CSSetUnorderedAccessViews(slot, 1, &uav, clearcounts ? initcounts : nullptr);
}
void CGRawInterface::SetCSOutputBuffers(SGThreadContext &context, const SGBufferOutput &a0, const SGBufferOutput &a1, unsigned int startslot, unsigned int clearcounts)
{
    ID3D11UnorderedAccessView *uavs[2] = { a0.data, a1.data };
    context.data->CSSetUnorderedAccessViews(startslot, 2, uavs, clearcounts ? initcounts : nullptr);
}
void CGRawInterface::SetCSOutputBuffers(SGThreadContext &context, const SGBufferOutput &a0, const SGBufferOutput &a1, const SGBufferOutput &a2, unsigned int startslot, unsigned int clearcounts)
{
    ID3D11UnorderedAccessView *uavs[3] = { a0.data, a1.data, a2.data };
    context.data->CSSetUnorderedAccessViews(startslot, 3, uavs, clearcounts ? initcounts : nullptr);
}
void CGRawInterface::SetCSOutputBuffers(SGThreadContext &context, SGBufferOutput *uavs, unsigned int count, unsigned int startslot, unsigned int clearcounts)
{
    context.data->CSSetUnorderedAccessViews(startslot, count, reinterpret_cast<ID3D11UnorderedAccessView **>(uavs), clearcounts ? initcounts : nullptr);
}
}

namespace NRadEngine {
void CGRawInterface::SetCSOutputBuffers(CGSComputeContext &context, const SGBufferOutput &buffer, unsigned int slot, unsigned int resetcounter) {
    ID3D11UnorderedAccessView *uav = buffer.data;
    const unsigned int *counts = resetcounter ? initcounts : 0;
    context.data->CSSetUnorderedAccessViews(slot, 1, &uav, counts);
}
}
namespace NRadEngine {
void CGRawInterface::SetCSOutputBuffers(CGSComputeContext &context, const SGBufferOutput &a0, const SGBufferOutput &a1, unsigned int startslot, unsigned int clearcounts)
{
    ID3D11UnorderedAccessView *uavs[2] = { a0.data, a1.data };
    context.data->CSSetUnorderedAccessViews(startslot, 2, uavs, clearcounts ? initcounts : nullptr);
}
void CGRawInterface::SetCSOutputBuffers(CGSComputeContext &context, const SGBufferOutput &a0, const SGBufferOutput &a1, const SGBufferOutput &a2, unsigned int startslot, unsigned int clearcounts)
{
    ID3D11UnorderedAccessView *uavs[3] = { a0.data, a1.data, a2.data };
    context.data->CSSetUnorderedAccessViews(startslot, 3, uavs, clearcounts ? initcounts : nullptr);
}
void CGRawInterface::SetCSOutputBuffers(CGSComputeContext &context, const SGBufferOutput &a0, const SGBufferOutput &a1, const SGBufferOutput &a2, const SGBufferOutput &a3, unsigned int startslot, unsigned int clearcounts)
{
    ID3D11UnorderedAccessView *uavs[4] = { a0.data, a1.data, a2.data, a3.data };
    context.data->CSSetUnorderedAccessViews(startslot, 4, uavs, clearcounts ? initcounts : nullptr);
}
void CGRawInterface::SetCSOutputBuffers(CGSComputeContext &context, const SGBufferOutput &a0, const SGBufferOutput &a1, const SGBufferOutput &a2, const SGBufferOutput &a3, const SGBufferOutput &a4, unsigned int startslot, unsigned int clearcounts)
{
    ID3D11UnorderedAccessView *uavs[5] = { a0.data, a1.data, a2.data, a3.data, a4.data };
    context.data->CSSetUnorderedAccessViews(startslot, 5, uavs, clearcounts ? initcounts : nullptr);
}
void CGRawInterface::SetCSOutputBuffers(CGSComputeContext &context, SGBufferOutput *uavs, unsigned int count, unsigned int startslot, unsigned int clearcounts)
{
    context.data->CSSetUnorderedAccessViews(startslot, count, reinterpret_cast<ID3D11UnorderedAccessView **>(uavs), clearcounts ? initcounts : nullptr);
}
void CGRawInterface::SetCSSamplers(SGThreadContext &context, const SGSamplerState &a0, unsigned int startslot)
{
    ID3D11SamplerState *samplers[1] = { a0.data };
    context.data->CSSetSamplers(startslot, 1, samplers);
}
void CGRawInterface::SetCSSamplers(SGThreadContext &context, const SGSamplerState &a0, const SGSamplerState &a1, const SGSamplerState &a2, unsigned int startslot)
{
    ID3D11SamplerState *samplers[3] = { a0.data, a1.data, a2.data };
    context.data->CSSetSamplers(startslot, 3, samplers);
}
void CGRawInterface::SetCSSamplers(CGSComputeContext &context, const SGSamplerState &a0, unsigned int startslot)
{
    ID3D11SamplerState *samplers[1] = { a0.data };
    context.data->CSSetSamplers(startslot, 1, samplers);
}
void CGRawInterface::SetCSSamplers(CGSComputeContext &context, const SGSamplerState &a0, const SGSamplerState &a1, unsigned int startslot)
{
    ID3D11SamplerState *samplers[2] = { a0.data, a1.data };
    context.data->CSSetSamplers(startslot, 2, samplers);
}
void CGRawInterface::SetVSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, unsigned int startslot, unsigned int , unsigned int )
{
    ID3D11ShaderResourceView *srvs[1] = { a0.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetVSInputBuffers", "VS", startslot, 1, srvs);
#endif
    context.data->VSSetShaderResources(startslot, 1, srvs);
}
void CGRawInterface::SetVSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, const SGBufferInput &a1, unsigned int startslot, unsigned int , unsigned int )
{
    ID3D11ShaderResourceView *srvs[2] = { a0.data, a1.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetVSInputBuffers", "VS", startslot, 2, srvs);
#endif
    context.data->VSSetShaderResources(startslot, 2, srvs);
}
void CGRawInterface::SetVSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, const SGBufferInput &a1, const SGBufferInput &a2, unsigned int startslot, unsigned int , unsigned int )
{
    ID3D11ShaderResourceView *srvs[3] = { a0.data, a1.data, a2.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetVSInputBuffers", "VS", startslot, 3, srvs);
#endif
    context.data->VSSetShaderResources(startslot, 3, srvs);
}
void CGRawInterface::SetVSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, const SGBufferInput &a1, const SGBufferInput &a2, const SGBufferInput &a3, const SGBufferInput &a4, unsigned int startslot, unsigned int , unsigned int )
{
    ID3D11ShaderResourceView *srvs[5] = { a0.data, a1.data, a2.data, a3.data, a4.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetVSInputBuffers", "VS", startslot, 5, srvs);
#endif
    context.data->VSSetShaderResources(startslot, 5, srvs);
}
void CGRawInterface::SetVSInputTextures(SGThreadContext &context, const SGTexture &a0, unsigned int startslot, unsigned int , unsigned int )
{
    ID3D11ShaderResourceView *srvs[1] = { a0.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetVSInputTextures", "VS", startslot, 1, srvs);
#endif
    context.data->VSSetShaderResources(startslot, 1, srvs);
}
void CGRawInterface::SetVSInputTextures(SGThreadContext &context, const SGTexture &a0, const SGTexture &a1, unsigned int startslot, unsigned int , unsigned int )
{
    ID3D11ShaderResourceView *srvs[2] = { a0.data, a1.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetVSInputTextures", "VS", startslot, 2, srvs);
#endif
    context.data->VSSetShaderResources(startslot, 2, srvs);
}
void CGRawInterface::SetVSInputTextures(SGThreadContext &context, const SGTexture &a0, const SGTexture &a1, const SGTexture &a2, const SGTexture &a3, const SGTexture &a4, unsigned int startslot, unsigned int , unsigned int )
{
    ID3D11ShaderResourceView *srvs[5] = { a0.data, a1.data, a2.data, a3.data, a4.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetVSInputTextures", "VS", startslot, 5, srvs);
#endif
    context.data->VSSetShaderResources(startslot, 5, srvs);
}
void CGRawInterface::SetVSSamplers(SGThreadContext &context, const SGSamplerState &a0, const SGSamplerState &a1, const SGSamplerState &a2, unsigned int startslot, unsigned int , unsigned int )
{
    ID3D11SamplerState *samplers[3] = { a0.data, a1.data, a2.data };
    context.data->VSSetSamplers(startslot, 3, samplers);
}
}

namespace NRadEngine {
void CGRawInterface::UnbindVSInputs(SGThreadContext &context, unsigned int count, unsigned int, unsigned int) {
    ID3D11ShaderResourceView *views[116] = {};
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::UnbindVSInputs", "VS", 0, count, views);
#endif
    context.data->VSSetShaderResources(0, count, views);
}
}
namespace NRadEngine {
void CGRawInterface::SetHSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[1] = { a0.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetHSInputBuffers", "HS", startslot, 1, srvs);
#endif
    context.data->HSSetShaderResources(startslot, 1, srvs);
}
void CGRawInterface::UnbindHSInputs(SGThreadContext &context, unsigned int count)
{
    ID3D11ShaderResourceView *views[116] = {};
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::UnbindHSInputs", "HS", 0, count, views);
#endif
    context.data->HSSetShaderResources(0, count, views);
}
void CGRawInterface::SetDSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, unsigned int startslot, unsigned int clearcounts)
{
    ID3D11ShaderResourceView *srvs[1] = { a0.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetDSInputBuffers", "DS", startslot, 1, srvs);
#endif
    context.data->DSSetShaderResources(startslot, 1, srvs);
}
void CGRawInterface::SetDSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, const SGBufferInput &a1, const SGBufferInput &a2, const SGBufferInput &a3, const SGBufferInput &a4, unsigned int startslot, unsigned int clearcounts)
{
    ID3D11ShaderResourceView *srvs[5] = { a0.data, a1.data, a2.data, a3.data, a4.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetDSInputBuffers", "DS", startslot, 5, srvs);
#endif
    context.data->DSSetShaderResources(startslot, 5, srvs);
}
void CGRawInterface::SetDSInputTextures(SGThreadContext &context, const SGTexture &a0, unsigned int startslot, unsigned int )
{
    ID3D11ShaderResourceView *srvs[1] = { a0.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetDSInputTextures", "DS", startslot, 1, srvs);
#endif
    context.data->DSSetShaderResources(startslot, 1, srvs);
}
void CGRawInterface::SetDSInputTextures(SGThreadContext &context, const SGTexture &a0, const SGTexture &a1, const SGTexture &a2, const SGTexture &a3, const SGTexture &a4, unsigned int startslot, unsigned int )
{
    ID3D11ShaderResourceView *srvs[5] = { a0.data, a1.data, a2.data, a3.data, a4.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetDSInputTextures", "DS", startslot, 5, srvs);
#endif
    context.data->DSSetShaderResources(startslot, 5, srvs);
}
void CGRawInterface::SetDSSamplers(SGThreadContext &context, const SGSamplerState &a0, const SGSamplerState &a1, const SGSamplerState &a2, unsigned int startslot, unsigned int clearcounts)
{
    ID3D11SamplerState *samplers[3] = { a0.data, a1.data, a2.data };
    context.data->DSSetSamplers(startslot, 3, samplers);
}
void CGRawInterface::UnbindDSInputs(SGThreadContext &context, unsigned int count, unsigned int )
{
    ID3D11ShaderResourceView *views[116] = {};
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::UnbindDSInputs", "DS", 0, count, views);
#endif
    context.data->DSSetShaderResources(0, count, views);
}
void CGRawInterface::SetPSInputTextures(SGThreadContext &context, const SGTexture &a0, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[1] = { a0.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetPSInputTextures", "PS", startslot, 1, srvs);
#endif
    context.data->PSSetShaderResources(startslot, 1, srvs);
}
void CGRawInterface::SetPSInputTextures(SGThreadContext &context, const SGTexture &a0, const SGTexture &a1, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[2] = { a0.data, a1.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetPSInputTextures", "PS", startslot, 2, srvs);
#endif
    context.data->PSSetShaderResources(startslot, 2, srvs);
}
void CGRawInterface::SetPSInputTextures(SGThreadContext &context, const SGTexture &a0, const SGTexture &a1, const SGTexture &a2, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[3] = { a0.data, a1.data, a2.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetPSInputTextures", "PS", startslot, 3, srvs);
#endif
    context.data->PSSetShaderResources(startslot, 3, srvs);
}
void CGRawInterface::SetPSInputTextures(SGThreadContext &context, const SGTexture &a0, const SGTexture &a1, const SGTexture &a2, const SGTexture &a3, const SGTexture &a4, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[5] = { a0.data, a1.data, a2.data, a3.data, a4.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetPSInputTextures", "PS", startslot, 5, srvs);
#endif
    context.data->PSSetShaderResources(startslot, 5, srvs);
}
void CGRawInterface::SetPSInputTextures(SGThreadContext &context, SGTexture *srvs, unsigned int count, unsigned int startslot)
{
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetPSInputTextures", "PS", startslot, count, reinterpret_cast<ID3D11ShaderResourceView **>(srvs));
#endif
    context.data->PSSetShaderResources(startslot, count, reinterpret_cast<ID3D11ShaderResourceView **>(srvs));
}
void CGRawInterface::SetPSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[1] = { a0.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetPSInputBuffers", "PS", startslot, 1, srvs);
#endif
    context.data->PSSetShaderResources(startslot, 1, srvs);
}
void CGRawInterface::SetPSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, const SGBufferInput &a1, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[2] = { a0.data, a1.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetPSInputBuffers", "PS", startslot, 2, srvs);
#endif
    context.data->PSSetShaderResources(startslot, 2, srvs);
}
void CGRawInterface::SetPSInputBuffers(SGThreadContext &context, const SGBufferInput &a0, const SGBufferInput &a1, const SGBufferInput &a2, const SGBufferInput &a3, const SGBufferInput &a4, unsigned int startslot)
{
    ID3D11ShaderResourceView *srvs[5] = { a0.data, a1.data, a2.data, a3.data, a4.data };
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetPSInputBuffers", "PS", startslot, 5, srvs);
#endif
    context.data->PSSetShaderResources(startslot, 5, srvs);
}
void CGRawInterface::SetPSSamplers(SGThreadContext &context, const SGSamplerState &a0, unsigned int startslot)
{
    ID3D11SamplerState *samplers[1] = { a0.data };
    context.data->PSSetSamplers(startslot, 1, samplers);
}
void CGRawInterface::SetPSSamplers(SGThreadContext &context, const SGSamplerState &a0, const SGSamplerState &a1, const SGSamplerState &a2, unsigned int startslot)
{
    ID3D11SamplerState *samplers[3] = { a0.data, a1.data, a2.data };
    context.data->PSSetSamplers(startslot, 3, samplers);
}
}

namespace NRadEngine {
void CGRawInterface::UnbindPSInputs(SGThreadContext &context, unsigned int count) {
    ID3D11ShaderResourceView *views[116] = {};
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::UnbindPSInputs", "PS", 0, count, views);
#endif
    context.data->PSSetShaderResources(0, count, views);
}
}
namespace NRadEngine {
void CGRawInterface::SetComputeShader(SGThreadContext &context, const SGComputeShader &shader)
{
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetComputeShader", "CS", shader.data);
#endif
    context.data->CSSetShader(shader.data, nullptr, 0);
}
void CGRawInterface::SetComputeShader(CGSComputeContext &context, const SGComputeShader &shader)
{
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetComputeShader", "CS", shader.data);
#endif
    context.data->CSSetShader(shader.data, nullptr, 0);
}
void CGRawInterface::SetVertexShader(SGThreadContext &context, const SGVertexShader &shader)
{
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetVertexShader", "VS", shader.data);
#endif
    context.data->VSSetShader(shader.data, nullptr, 0);
}
}

namespace NRadEngine {
void CGRawInterface::SetTessellationShaders(SGThreadContext &context, const SGVertexShader &vs, const SGHullShader &hs, const SGDomainShader &ds, unsigned int) {
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetTessellationShaders", "VS", vs.data);
#endif
    context.data->VSSetShader(vs.data, nullptr, 0);
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetTessellationShaders", "HS", hs.data);
#endif
    context.data->HSSetShader(hs.data, nullptr, 0);
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetTessellationShaders", "DS", ds.data);
#endif
    context.data->DSSetShader(ds.data, nullptr, 0);
}
}
namespace NRadEngine {
void CGRawInterface::SetGeometryShader(SGThreadContext &context, const SGGeometryShader &shader)
{
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetGeometryShader", "GS", shader.data);
#endif
    context.data->GSSetShader(shader.data, nullptr, 0);
}
void CGRawInterface::SetPixelShader(SGThreadContext &context, const SGPixelShader &shader)
{
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::SetPixelShader", "PS", shader.data);
#endif
    context.data->PSSetShader(shader.data, nullptr, 0);
}
void CGRawInterface::UnbindVertexShader(SGThreadContext &context, unsigned int )
{
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::UnbindVertexShader", "VS", nullptr);
#endif
    context.data->VSSetShader(nullptr, nullptr, 0);
}
}

namespace NRadEngine {
void CGRawInterface::UnbindTessellationShaders(SGThreadContext &context) {
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::UnbindTessellationShaders", "VS", nullptr);
#endif
    context.data->VSSetShader(nullptr, nullptr, 0);
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::UnbindTessellationShaders", "HS", nullptr);
#endif
    context.data->HSSetShader(nullptr, nullptr, 0);
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::UnbindTessellationShaders", "DS", nullptr);
#endif
    context.data->DSSetShader(nullptr, nullptr, 0);
}
}
namespace NRadEngine {
void CGRawInterface::UnbindGeometryShader(SGThreadContext &context)
{
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::UnbindGeometryShader", "GS", nullptr);
#endif
    context.data->GSSetShader(nullptr, nullptr, 0);
}
void CGRawInterface::UnbindPixelShader(SGThreadContext &context)
{
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgrawinterface_win7.cpp:CGRawInterface::UnbindPixelShader", "PS", nullptr);
#endif
    context.data->PSSetShader(nullptr, nullptr, 0);
}
void CGRawInterface::Dispatch(SGThreadContext &context, unsigned int x, unsigned int y, unsigned int z)
{
#ifdef LEQ_ANDROID
    ::NLeq::SDrawCall call;
    if (::NLeq::Drawing() && call.Begin(context.data, "Dispatch", x, y, z))
        return;
#endif
    context.data->Dispatch(x, y, z);
#ifdef LEQ_ANDROID
    ::NLeq::ProfAdd(::NLeq::kProfDispatches);
#endif
}
void CGRawInterface::Dispatch(CGSComputeContext &context, unsigned int x, unsigned int y, unsigned int z)
{
#ifdef LEQ_ANDROID
    ::NLeq::SDrawCall call;
    if (::NLeq::Drawing() && call.Begin(context.data, "Dispatch", x, y, z))
        return;
#endif
    context.data->Dispatch(x, y, z);
#ifdef LEQ_ANDROID
    ::NLeq::ProfAdd(::NLeq::kProfDispatches);
#endif
}
void CGRawInterface::DispatchIndirect(SGThreadContext &context, const SGIndirectArgs &args, unsigned int offset)
{
#ifdef LEQ_ANDROID
    ::NLeq::SDrawCall call;
    if (::NLeq::Drawing() && call.Begin(context.data, "DispatchIndirect", 0, 0))
        return;
#endif
    context.data->DispatchIndirect(args.data, offset);
#ifdef LEQ_ANDROID
    ::NLeq::ProfAdd(::NLeq::kProfDispatches);
#endif
}
void CGRawInterface::DispatchIndirect(CGSComputeContext &context, const SGIndirectArgs &args, unsigned int offset)
{
#ifdef LEQ_ANDROID
    ::NLeq::SDrawCall call;
    if (::NLeq::Drawing() && call.Begin(context.data, "DispatchIndirect", 0, 0))
        return;
#endif
    context.data->DispatchIndirect(args.data, offset);
#ifdef LEQ_ANDROID
    ::NLeq::ProfAdd(::NLeq::kProfDispatches);
#endif
}
void CGRawInterface::SetBlendState(SGThreadContext &context, SGBlendState &state, const C4Vector &factor)
{
    if (!context.blendstatelocked) {
        const float blendfactor[4] = { factor.x, factor.y, factor.z, factor.w };
        context.data->OMSetBlendState(state.data, blendfactor, 0xffffffff);
    }
}
}

namespace NRadEngine {
void CGRawInterface::SetViewport(SGThreadContext &context, unsigned int x, unsigned int y, unsigned int width, unsigned int height, float zmin, float zmax) {
    D3D11_VIEWPORT viewport = { (float)x, (float)y, (float)width, (float)height, zmin, zmax };
    context.data->RSSetViewports(1, &viewport);
    D3D11_RECT rect = { (LONG)x, (LONG)y, (LONG)(x + width), (LONG)(y + height) };
    context.data->RSSetScissorRects(1, &rect);
}
}
namespace NRadEngine {
void CGRawInterface::SetScissor(SGThreadContext &context, unsigned int x, unsigned int y, unsigned int width, unsigned int height)
{
    D3D11_RECT rect = { (LONG)x, (LONG)y, (LONG)(x + width), (LONG)(y + height) };
    context.data->RSSetScissorRects(1, &rect);
}
void CGRawInterface::SetPrimitiveType(SGThreadContext &context, EPrimType type)
{
    SetPrimitiveTopology(context, kPrimType[type]);
}
}

namespace NRadEngine {
void CGRawInterface::SetActiveShaderStages(::NRadEngine::SGThreadContext &, unsigned int, unsigned int) {}
}
namespace NRadEngine {
void CGRawInterface::ClearRenderTarget(SGThreadContext &context, const SGRenderTarget &target, const C4Vector &color)
{
    const float clearcolor[4] = { color.x, color.y, color.z, color.w };
    context.data->ClearRenderTargetView(target.data, clearcolor);
}
}

namespace NRadEngine {
void CGRawInterface::GenerateMips(SGThreadContext &context, const SGTextureData &texture) { context.data->GenerateMips(texture.texture.data); }
}

namespace NRadEngine {
#ifndef LEQ_VK
void CGRawInterface::CopyToReadbackTexture(SGThreadContext &context, SGReadbackTexture2D &dst, const SGRenderTarget &src)
{
    LEQ_TO_VK(CopyToReadbackTexture_Vk(context, dst, src));
    ID3D11Resource *resource = nullptr;
    src.data->GetResource(&resource);
    context.data->CopyResource(dst.data, resource);
    resource->Release();
}
#endif
}

namespace NRadEngine {
#ifndef LEQ_VK
void CGRawInterface::CopyToReadbackBuffer(CGSComputeContext &context, SGReadbackBuffer &dst, const SGBuffer &src)
{
    LEQ_TO_VK(CopyToReadbackBuffer_Vk(context, dst, src));
    context.data->CopyResource(dst.data, src.data);
}
#endif
}
namespace NRadEngine {
void CGRawInterface::CopyAppendBufferCount(SGThreadContext &context, const SGBuffer &dst, const SGBufferOutput &src, unsigned int offset, unsigned int, EShaderType)
{
    context.data->CopyStructureCount(dst.data, offset, src.data);
}
}
namespace NRadEngine {
void CGRawInterface::CopyAppendBufferCount(CGSComputeContext &context, const SGIndirectArgs &dst, const SGBufferOutput &src, unsigned int offset, unsigned int )
{
    context.data->CopyStructureCount(dst.data, offset, src.data);
}
}
namespace NRadEngine {
void CGRawInterface::StoreAppendBufferCount(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput &, unsigned int) {}
}
namespace NRadEngine {
#ifndef LEQ_VK
void CGRawInterface::CopyRenderTarget(SGThreadContext &context, const SGRenderTarget &dst, const SGRenderTarget &src, unsigned int arg3) {
    LEQ_TO_VK(CopyRenderTarget_Vk(context, dst, src, arg3));
    ID3D11Resource *srcres = nullptr;
    src.data->GetResource(&srcres);
    ID3D11Resource *dstres = nullptr;
    dst.data->GetResource(&dstres);
    context.data->CopyResource(dstres, srcres);
    srcres->Release();
    dstres->Release();
}
#endif
}
namespace NRadEngine {
#ifndef LEQ_VK
void CGRawInterface::CopyDepthTarget(SGThreadContext &context, const SGDepthTarget &dst, const SGDepthTarget &src, unsigned int arg3) {
    LEQ_TO_VK(CopyDepthTarget_Vk(context, dst, src, arg3));
    ID3D11Resource *srcres = nullptr;
    src.data->GetResource(&srcres);
    ID3D11Resource *dstres = nullptr;
    dst.data->GetResource(&dstres);
    context.data->CopyResource(dstres, srcres);
    srcres->Release();
    dstres->Release();
}
#endif
}

namespace NRadEngine {
#ifndef LEQ_VK
void CGRawInterface::CopyTexture(SGThreadContext &context, const SGTextureData &dst, const SGTextureData &src, unsigned int arg3) {
    LEQ_TO_VK(CopyTexture_Vk(context, dst, src, arg3));
    ID3D11Resource *srcres = nullptr;
    src.texture.data->GetResource(&srcres);
    ID3D11Resource *dstres = nullptr;
    dst.texture.data->GetResource(&dstres);
    context.data->CopyResource(dstres, srcres);
    srcres->Release();
    dstres->Release();
}
#endif
}

namespace NRadEngine {
#ifndef LEQ_VK
void CGRawInterface::CopyTextureSubresource(CGSComputeContext &context, const SGTextureBuffer &src, const SGTextureData &dst, unsigned __int64 srcslice, unsigned __int64 srcmip, unsigned __int64 dstslice, unsigned __int64 dstmip) {
    LEQ_TO_VK(CopyTextureSubresource_Vk(context, src, dst, srcslice, srcmip, dstslice, dstmip));
    ID3D11Resource *dstres = nullptr;
    dst.texture.data->GetResource(&dstres);
    D3D11_TEXTURE2D_DESC srcdesc;
    src.data->GetDesc(&srcdesc);
    D3D11_TEXTURE2D_DESC dstdesc;
    static_cast<ID3D11Texture2D *>(dstres)->GetDesc(&dstdesc);
    context.data->CopySubresourceRegion(dstres, D3D11CalcSubresource((unsigned int)dstmip, (unsigned int)dstslice, dstdesc.MipLevels), 0, 0, 0, src.data,
                                        D3D11CalcSubresource((unsigned int)srcmip, (unsigned int)srcslice, srcdesc.MipLevels), nullptr);
    dstres->Release();
}
#endif
}

namespace NRadEngine {
#ifndef LEQ_VK
void CGRawInterface::ResolveRenderTarget(SGThreadContext &context, const SGRenderTarget &dst, const SGRenderTarget &src, ETextureFormat format, unsigned int arg4, unsigned int arg5) {
    LEQ_TO_VK(ResolveRenderTarget_Vk(context, dst, src, format, arg4, arg5));
    ID3D11RenderTargetView *srcview = src.data;
    ID3D11Resource *dstres = nullptr;
    ID3D11Resource *srcres = nullptr;
    dst.data->GetResource(&dstres);
    srcview->GetResource(&srcres);
    context.data->ResolveSubresource(srcres, 0, dstres, 0, (DXGI_FORMAT)kTextureFmt[format]);
    if (dstres) {
        dstres->Release();
        dstres = nullptr;
    }
    if (srcres)
        srcres->Release();
}
#endif
}
namespace NRadEngine {
void CGRawInterface::ClearBufferOutput(SGThreadContext &context, const SGBufferOutput &output, unsigned int value)
{
    const unsigned int values[4] = { value, value, value, value };
    context.data->ClearUnorderedAccessViewUint(output.data, values);
}
}
namespace NRadEngine {
void CGRawInterface::ClearBufferOutput(CGSComputeContext &context, const SGBufferOutput &output, unsigned int value)
{
    const unsigned int values[4] = { value, value, value, value };
    context.data->ClearUnorderedAccessViewUint(output.data, values);
}
}

namespace NRadEngine {
#ifndef LEQ_VK
void CGRawInterface::GetTextureInfo(const SGTextureData &texture, unsigned int &width, unsigned int &height, EEQAASamples &samples)
{
    LEQ_TO_VK(GetTextureInfo_Vk(texture, width, height, samples));
    ID3D11Texture2D *resource = nullptr;
    texture.texture.data->GetResource(reinterpret_cast<ID3D11Resource **>(&resource));
    D3D11_TEXTURE2D_DESC desc;
    resource->GetDesc(&desc);
    width = desc.Width;
    height = desc.Height;
    samples = (EEQAASamples)0;
    if (desc.SampleDesc.Count == 16) samples = (EEQAASamples)4;
    else if (desc.SampleDesc.Count == 8) samples = (EEQAASamples)3;
    else if (desc.SampleDesc.Count == 4) samples = (EEQAASamples)2;
    else if (desc.SampleDesc.Count == 2) samples = (EEQAASamples)1;
    if (resource) resource->Release();
}
#endif
}

namespace NRadEngine {
#ifndef LEQ_VK
void CGRawInterface::GetRenderTargetInfo(const SGRenderTarget &target, unsigned int &width, unsigned int &height)
{
    LEQ_TO_VK(GetRenderTargetInfo_Vk(target, width, height));
    if (target.data) {
        ID3D11Texture2D *resource = nullptr;
        target.data->GetResource(reinterpret_cast<ID3D11Resource **>(&resource));
        D3D11_TEXTURE2D_DESC desc;
        resource->GetDesc(&desc);
        width = desc.Width;
        height = desc.Height;
        if (resource) resource->Release();
    }
}
#endif
}

namespace NRadEngine {
void CGRawInterface::Draw(SGThreadContext &context, unsigned int vertexcount)
{
#ifdef LEQ_ANDROID
    ::NLeq::SDrawCall call;
    if (::NLeq::Drawing() && call.Begin(context.data, "Draw", vertexcount, 1))
        return;
#endif
    context.data->Draw(vertexcount, 0);
#ifdef LEQ_ANDROID
    ::NLeq::ProfAdd(::NLeq::kProfDraws);
#endif
}
}

namespace NRadEngine {
void CGRawInterface::DrawIndexed(SGThreadContext &context, unsigned int indexcount, const SGIndexBuffer &indices, unsigned __int64 indexsize, unsigned __int64 startindex)
{
    context.data->IASetIndexBuffer(indices.data, indexsize == 2 ? DXGI_FORMAT_R16_UINT : DXGI_FORMAT_R32_UINT, 0);
#ifdef LEQ_ANDROID
    ::NLeq::SDrawCall call;
    if (::NLeq::Drawing() && call.Begin(context.data, "DrawIndexed", indexcount, 1))
        return;
#endif
    context.data->DrawIndexed(indexcount, (unsigned int)startindex, 0);
#ifdef LEQ_ANDROID
    ::NLeq::ProfAdd(::NLeq::kProfDraws);
#endif
}
}

namespace NRadEngine {
void CGRawInterface::DrawIndexedInstanced(SGThreadContext &context, unsigned int indexcount, const SGIndexBuffer &indices, unsigned __int64 indexsize, unsigned int instancecount, unsigned int startindex)
{
    context.data->IASetIndexBuffer(indices.data, indexsize == 2 ? DXGI_FORMAT_R16_UINT : DXGI_FORMAT_R32_UINT, 0);
#ifdef LEQ_ANDROID
    ::NLeq::SDrawCall call;
    if (::NLeq::Drawing() && call.Begin(context.data, "DrawIndexedInstanced", indexcount, instancecount))
        return;
#endif
    context.data->DrawIndexedInstanced(indexcount, instancecount, startindex, 0, 0);
#ifdef LEQ_ANDROID
    ::NLeq::ProfAdd(::NLeq::kProfDraws);
#endif
}
}

namespace NRadEngine {
void CGRawInterface::DrawIndirect(SGThreadContext &context, const SGIndirectArgs &args, unsigned int offset)
{
#ifdef LEQ_ANDROID
    ::NLeq::SDrawCall call;
    if (::NLeq::Drawing() && call.Begin(context.data, "DrawInstancedIndirect", 0, 0))
        return;
#endif
    context.data->DrawInstancedIndirect(args.data, offset);
#ifdef LEQ_ANDROID
    ::NLeq::ProfAdd(::NLeq::kProfDraws);
#endif
}
}

namespace NRadEngine {
void CGRawInterface::DrawIndexedIndirect(SGThreadContext &context, const SGIndirectArgs &args, const SGIndexBuffer &indices, unsigned __int64 indexsize, unsigned __int64 startindex, unsigned int offset)
{
    context.data->IASetIndexBuffer(indices.data, indexsize == 2 ? DXGI_FORMAT_R16_UINT : DXGI_FORMAT_R32_UINT, 0);
#ifdef LEQ_ANDROID
    ::NLeq::SDrawCall call;
    if (::NLeq::Drawing() && call.Begin(context.data, "DrawIndexedInstancedIndirect", 0, 0))
        return;
#endif
    context.data->DrawIndexedInstancedIndirect(args.data, offset);
#ifdef LEQ_ANDROID
    ::NLeq::ProfAdd(::NLeq::kProfDraws);
#endif
}
}
namespace NRadEngine {
void CGRawInterface::FlushGPUCaches(::NRadEngine::SGThreadContext &, unsigned int) {}
}
namespace NRadEngine {
void CGRawInterface::BeginComputeTargets(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput *, unsigned int, const ::NRadEngine::SGTextureOutput *, unsigned int) {}
}
namespace NRadEngine {
void CGRawInterface::BeginComputeTargets(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput *, unsigned int, const ::NRadEngine::SGTextureOutput *, unsigned int) {}
}
namespace NRadEngine {
void CGRawInterface::SyncBetweenComputeAndCompute(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput *, unsigned int, const ::NRadEngine::SGTextureOutput *, unsigned int) {}
}
namespace NRadEngine {
void CGRawInterface::SyncBetweenComputeAndCompute(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput *, unsigned int, const ::NRadEngine::SGTextureOutput *, unsigned int) {}
}
namespace NRadEngine {
void CGRawInterface::EndComputeTargets(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput *, unsigned int, const ::NRadEngine::SGTextureOutput *, unsigned int) {}
}
namespace NRadEngine {
void CGRawInterface::EndComputeTargets(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput *, unsigned int, const ::NRadEngine::SGTextureOutput *, unsigned int) {}
}
namespace NRadEngine {
void CGRawInterface::BeginIndirectComputeTarget(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput &) {}
}
namespace NRadEngine {
void CGRawInterface::BeginIndirectComputeTargets(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput *, unsigned int) {}
}
namespace NRadEngine {
void CGRawInterface::EndIndirectComputeTarget(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGBufferOutput &) {}
}
namespace NRadEngine {
void CGRawInterface::EndIndirectComputeTargets(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGBufferOutput *, unsigned int) {}
}
namespace NRadEngine {
void CGRawInterface::BeginRenderTargets(SGThreadContext &, const SGRenderTarget *, unsigned int) {}
}

namespace NRadEngine {
void CGRawInterface::EndRenderTargets(SGThreadContext &, const SGRenderTarget *, unsigned int) {}
}
namespace NRadEngine {
void CGRawInterface::SyncOnReadbackTexture(const ::NRadEngine::SGReadbackTexture2D &) {}
}
namespace NRadEngine {
#ifndef LEQ_VK
void CGRawInterface::DisableAutoSync(SGThreadContext &context) {
    LEQ_TO_VK(DisableAutoSync_Vk(context));
    ID3D11DeviceContext *d3dcontext = context.data;
    if (CGRenderConfig::NVExtensionsEnabled()) NvAPI_D3D11_BeginUAVOverlap(d3dcontext);
    else if (CGRenderConfig::AMDExtensionsEnabled()) agsDriverExtensionsDX11_BeginUAVOverlap(gContext.agscontext);
}
#endif
}
namespace NRadEngine {
#ifndef LEQ_VK
void CGRawInterface::DisableAutoSync(CGSComputeContext &context)
{
    LEQ_TO_VK(DisableAutoSync_Vk(context));
    ID3D11DeviceContext *d3dcontext = context.data;
    if (CGRenderConfig::NVExtensionsEnabled()) NvAPI_D3D11_BeginUAVOverlap(d3dcontext);
    else if (CGRenderConfig::AMDExtensionsEnabled()) agsDriverExtensionsDX11_BeginUAVOverlap(gContext.agscontext);
}
#endif
}
namespace NRadEngine {
#ifndef LEQ_VK
void CGRawInterface::EnableAutoSync(SGThreadContext &context) {
    LEQ_TO_VK(EnableAutoSync_Vk(context));
    ID3D11DeviceContext *d3dcontext = context.data;
    if (CGRenderConfig::NVExtensionsEnabled()) NvAPI_D3D11_EndUAVOverlap(d3dcontext);
    else if (CGRenderConfig::AMDExtensionsEnabled()) agsDriverExtensionsDX11_BeginUAVOverlap(gContext.agscontext);
}
#endif
}
namespace NRadEngine {
#ifndef LEQ_VK
void CGRawInterface::EnableAutoSync(CGSComputeContext &context)
{
    LEQ_TO_VK(EnableAutoSync_Vk(context));
    ID3D11DeviceContext *d3dcontext = context.data;
    if (CGRenderConfig::NVExtensionsEnabled()) NvAPI_D3D11_EndUAVOverlap(d3dcontext);
    else if (CGRenderConfig::AMDExtensionsEnabled()) agsDriverExtensionsDX11_BeginUAVOverlap(gContext.agscontext);
}
#endif
}
namespace NRadEngine {
void CGRawInterface::BeginComputeContext(::NRadEngine::CGSComputeContext &) {}
}
namespace NRadEngine {
void CGRawInterface::SubmitComputeContext(::NRadEngine::CGSComputeContext &, ::NRadEngine::CGS::EComputePipe) {}
}

namespace NRadEngine {
#ifndef LEQ_VK
void CGRawInterface::InitTimer(SGTimer &timer)
{
    LEQ_TO_VK(InitTimer_Vk(timer));
    D3D11_QUERY_DESC desc = { D3D11_QUERY_TIMESTAMP_DISJOINT, 0 };
    gContext.device->CreateQuery(&desc, &timer.disjointquery);
    desc.Query = D3D11_QUERY_TIMESTAMP;
    gContext.device->CreateQuery(&desc, &timer.timestampstart);
    gContext.device->CreateQuery(&desc, &timer.timestampend);
}
#endif
}

namespace NRadEngine {
#ifndef LEQ_VK
void CGRawInterface::ShutdownTimer(SGTimer &timer)
{
    LEQ_TO_VK(ShutdownTimer_Vk(timer));
    if (timer.disjointquery) {
        timer.disjointquery->Release();
        timer.disjointquery = nullptr;
        if (timer.timestampstart) { timer.timestampstart->Release(); timer.timestampstart = nullptr; }
        if (timer.timestampend) { timer.timestampend->Release(); timer.timestampend = nullptr; }
    }
}
#endif
}

namespace NRadEngine {
#ifndef LEQ_VK
void CGRawInterface::BeginTimer(SGThreadContext &context, SGTimer &timer)
{
    LEQ_TO_VK(BeginTimer_Vk(context, timer));
    context.data->Begin(timer.disjointquery);
    context.data->End(timer.timestampstart);
}
#endif
}

namespace NRadEngine {
#ifndef LEQ_VK
void CGRawInterface::EndTimer(SGThreadContext &context, SGTimer &timer)
{
    LEQ_TO_VK(EndTimer_Vk(context, timer));
    context.data->End(timer.timestampend);
    context.data->End(timer.disjointquery);
}
#endif
}

namespace NRadEngine {
#ifndef LEQ_VK
float CGRawInterface::GetElapsedTime(SGThreadContext &context, SGTimer &timer)
{
    LEQ_TO_VK(GetElapsedTime_Vk(context, timer));
#ifdef LEQ_ANDROID
    LEQ_ZONE("wait for the GPU timer");
#endif
    CTimer watchdog;
    watchdog.RememberMilliSeconds();

    HRESULT res;
    unsigned __int64 starttime = 0;
    res = -1;
    while (res != 0) {
        res = context.data->GetData(timer.timestampstart, &starttime, sizeof(starttime), 0);
#ifdef LEQ_ANDROID
        if (res != 0)
            usleep(200);  // the shipped loop keeps a core busy for the whole time of the GPU
#endif
        if (watchdog.DeltaMilliSeconds() > 5000) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "The GPU or driver has crashed or become non-responsive"); } while (0);
            __debugbreak();
            return 0.0f;
        }
    }

    unsigned __int64 endtime = 0;
    res = -1;
    while (res != 0) {
        res = context.data->GetData(timer.timestampend, &endtime, sizeof(endtime), 0);
#ifdef LEQ_ANDROID
        if (res != 0)
            usleep(200);  // the shipped loop keeps a core busy for the whole time of the GPU
#endif
        if (watchdog.DeltaMilliSeconds() > 5000) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "The GPU or driver has crashed or become non-responsive"); } while (0);
            __debugbreak();
            return 0.0f;
        }
    }

    D3D11_QUERY_DATA_TIMESTAMP_DISJOINT disjointdata;
    res = -1;
    while (res != 0) {
        res = context.data->GetData(timer.disjointquery, &disjointdata, sizeof(disjointdata), 0);
        if (watchdog.DeltaMilliSeconds() > 5000) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "The GPU or driver has crashed or become non-responsive"); } while (0);
            __debugbreak();
            return 0.0f;
        }
    }

    if (!disjointdata.Disjoint) {
        const unsigned __int64 delta = endtime - starttime;
        const float frequency = (float)disjointdata.Frequency;
        return (float)delta / frequency * 1000.0f;
    }
    return 0.0f;
}
#endif
}
namespace NRadEngine {
void CGRawInterface::DeferredGpuFree(CAllocator &allocator, const void *mem)
{
    if (mem)
        allocator.FreeAligned(mem);
}
}

namespace NRadEngine {
void CGRawInterface::SignalFence(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGGPUFence &, unsigned __int64) {}
void CGRawInterface::SignalFence(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGGPUFence &, unsigned __int64) {}
void CGRawInterface::WaitFenceGPU(::NRadEngine::SGThreadContext &, const ::NRadEngine::SGGPUFence &, unsigned __int64) {}
void CGRawInterface::WaitFenceGPU(::NRadEngine::CGSComputeContext &, const ::NRadEngine::SGGPUFence &, unsigned __int64) {}
}

namespace NRadEngine {
void CGRawInterface::WaitFenceCPU(const ::NRadEngine::SGGPUFence &, unsigned __int64) {}
}
namespace NRadEngine {
void CGRawInterface::AliasBarrier(::NRadEngine::SGThreadContext &) {}
}
namespace NRadEngine {
#ifndef LEQ_VK
const SGBufferInput &CGRawInterface::NullBufferInput() { LEQ_TO_VK(NullBufferInput_Vk()); static SGBufferInput nullinput; return nullinput; }
#endif
}

namespace NRadEngine {
#ifndef LEQ_VK
const SGTexture &CGRawInterface::NullTexture() { LEQ_TO_VK(NullTexture_Vk()); static SGTexture nullinput; return nullinput; }
#endif
}

namespace NRadEngine {
void CGRawInterfaceWin::UnbindCSInputs(ID3D11DeviceContext *context, unsigned int num)
{
    ID3D11ShaderResourceView *srvs[116] = {};
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawBind(context, "cgrawinterface_win7.cpp:CGRawInterfaceWin::UnbindCSInputs", "CS", 0, num, srvs);
#endif
    context->CSSetShaderResources(0, num, srvs);
}
}
