// The recorder of the Vulkan renderer behind the real ID3D11DeviceContext, for the PC exe that holds both renderers.
// The 127 functions of the engine that only pass calls on stay one text: with D3D11 their context is the one of the driver, with Vulkan this object. Handles are pointers to the
// objects of leq_vk_objects.h, cast to the D3D11 names; nobody calls a method of theirs. On Android port/vk/include/d3d11.h does the same at compile time, without a virtual call.
// The list follows d3d11.h of the Windows SDK. What the recorder does not know is only used in functions with a Vulkan twin: it names itself in the log and stops
#include <d3d11.h>
#include "leq_platform.h"
#include "../vk/leq_vk_recorder.h"
#include "leq_vk_context_win.h"

namespace NLeqVk {
namespace {
void Missing(const char *method) {
    NLeq::Log("[ERROR] vk: ID3D11DeviceContext::%s was called with the Vulkan renderer: a function without a twin", method);
    __debugbreak();
}

class CContextVk final : public ID3D11DeviceContext {
public:
    // One object for the whole run
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void **object) override {
        *object = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return 1; }
    ULONG STDMETHODCALLTYPE Release() override { return 1; }
    void STDMETHODCALLTYPE GetDevice(ID3D11Device **device) override { *device = nullptr, Missing("GetDevice"); }
    HRESULT STDMETHODCALLTYPE GetPrivateData(REFGUID, UINT *, void *) override { return E_NOTIMPL; }
    HRESULT STDMETHODCALLTYPE SetPrivateData(REFGUID, UINT, const void *) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE SetPrivateDataInterface(REFGUID, const IUnknown *) override { return S_OK; }
    D3D11_DEVICE_CONTEXT_TYPE STDMETHODCALLTYPE GetType() override { return D3D11_DEVICE_CONTEXT_IMMEDIATE; }
    UINT STDMETHODCALLTYPE GetContextFlags() override { return 0; }
    void STDMETHODCALLTYPE Flush() override {}  // the frame is handed over as a whole

    void STDMETHODCALLTYPE VSSetConstantBuffers(UINT StartSlot, UINT NumBuffers, ID3D11Buffer *const *ppConstantBuffers) override { Recorder().VSSetConstantBuffers(StartSlot, NumBuffers, ppConstantBuffers); }
    void STDMETHODCALLTYPE PSSetShaderResources(UINT StartSlot, UINT NumViews, ID3D11ShaderResourceView *const *ppShaderResourceViews) override { Recorder().PSSetShaderResources(StartSlot, NumViews, ppShaderResourceViews); }
    void STDMETHODCALLTYPE PSSetShader(ID3D11PixelShader *pPixelShader, ID3D11ClassInstance *const *, UINT) override { Recorder().PSSetShader(pPixelShader, nullptr, 0); }
    void STDMETHODCALLTYPE PSSetSamplers(UINT StartSlot, UINT NumSamplers, ID3D11SamplerState *const *ppSamplers) override { Recorder().PSSetSamplers(StartSlot, NumSamplers, ppSamplers); }
    void STDMETHODCALLTYPE VSSetShader(ID3D11VertexShader *pVertexShader, ID3D11ClassInstance *const *, UINT) override { Recorder().VSSetShader(pVertexShader, nullptr, 0); }
    void STDMETHODCALLTYPE DrawIndexed(UINT IndexCount, UINT StartIndexLocation, INT BaseVertexLocation) override { Recorder().DrawIndexed(IndexCount, StartIndexLocation, BaseVertexLocation); }
    void STDMETHODCALLTYPE Draw(UINT VertexCount, UINT StartVertexLocation) override { Recorder().Draw(VertexCount, StartVertexLocation); }
    HRESULT STDMETHODCALLTYPE Map(ID3D11Resource *, UINT, D3D11_MAP, UINT, D3D11_MAPPED_SUBRESOURCE *) override { return Missing("Map"), E_NOTIMPL; }
    void STDMETHODCALLTYPE Unmap(ID3D11Resource *, UINT) override { Missing("Unmap"); }
    void STDMETHODCALLTYPE PSSetConstantBuffers(UINT StartSlot, UINT NumBuffers, ID3D11Buffer *const *ppConstantBuffers) override { Recorder().PSSetConstantBuffers(StartSlot, NumBuffers, ppConstantBuffers); }
    void STDMETHODCALLTYPE IASetInputLayout(ID3D11InputLayout *pInputLayout) override { Recorder().IASetInputLayout(pInputLayout); }
    void STDMETHODCALLTYPE IASetVertexBuffers(UINT StartSlot, UINT NumBuffers, ID3D11Buffer *const *ppVertexBuffers, const UINT *pStrides, const UINT *pOffsets) override { Recorder().IASetVertexBuffers(StartSlot, NumBuffers, ppVertexBuffers, pStrides, pOffsets); }
    void STDMETHODCALLTYPE IASetIndexBuffer(ID3D11Buffer *pIndexBuffer, DXGI_FORMAT Format, UINT Offset) override { Recorder().IASetIndexBuffer(pIndexBuffer, Format, Offset); }
    void STDMETHODCALLTYPE DrawIndexedInstanced(UINT IndexCountPerInstance, UINT InstanceCount, UINT StartIndexLocation, INT BaseVertexLocation, UINT StartInstanceLocation) override { Recorder().DrawIndexedInstanced(IndexCountPerInstance, InstanceCount, StartIndexLocation, BaseVertexLocation, StartInstanceLocation); }
    void STDMETHODCALLTYPE DrawInstanced(UINT VertexCountPerInstance, UINT InstanceCount, UINT StartVertexLocation, UINT StartInstanceLocation) override { Recorder().DrawInstanced(VertexCountPerInstance, InstanceCount, StartVertexLocation, StartInstanceLocation); }
    void STDMETHODCALLTYPE GSSetConstantBuffers(UINT StartSlot, UINT NumBuffers, ID3D11Buffer *const *ppConstantBuffers) override { Recorder().GSSetConstantBuffers(StartSlot, NumBuffers, ppConstantBuffers); }
    void STDMETHODCALLTYPE GSSetShader(ID3D11GeometryShader *pShader, ID3D11ClassInstance *const *, UINT) override { Recorder().GSSetShader(pShader, nullptr, 0); }
    void STDMETHODCALLTYPE IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY Topology) override { Recorder().IASetPrimitiveTopology(Topology); }
    void STDMETHODCALLTYPE VSSetShaderResources(UINT StartSlot, UINT NumViews, ID3D11ShaderResourceView *const *ppShaderResourceViews) override { Recorder().VSSetShaderResources(StartSlot, NumViews, ppShaderResourceViews); }
    void STDMETHODCALLTYPE VSSetSamplers(UINT StartSlot, UINT NumSamplers, ID3D11SamplerState *const *ppSamplers) override { Recorder().VSSetSamplers(StartSlot, NumSamplers, ppSamplers); }
    void STDMETHODCALLTYPE Begin(ID3D11Asynchronous *) override { Missing("Begin"); }
    void STDMETHODCALLTYPE End(ID3D11Asynchronous *) override { Missing("End"); }
    HRESULT STDMETHODCALLTYPE GetData(ID3D11Asynchronous *, void *, UINT, UINT) override { return Missing("GetData"), E_NOTIMPL; }
    void STDMETHODCALLTYPE SetPredication(ID3D11Predicate *, BOOL) override { Missing("SetPredication"); }
    void STDMETHODCALLTYPE GSSetShaderResources(UINT StartSlot, UINT NumViews, ID3D11ShaderResourceView *const *ppShaderResourceViews) override { Recorder().GSSetShaderResources(StartSlot, NumViews, ppShaderResourceViews); }
    void STDMETHODCALLTYPE GSSetSamplers(UINT StartSlot, UINT NumSamplers, ID3D11SamplerState *const *ppSamplers) override { Recorder().GSSetSamplers(StartSlot, NumSamplers, ppSamplers); }
    void STDMETHODCALLTYPE OMSetRenderTargets(UINT NumViews, ID3D11RenderTargetView *const *ppRenderTargetViews, ID3D11DepthStencilView *pDepthStencilView) override { Recorder().OMSetRenderTargets(NumViews, ppRenderTargetViews, pDepthStencilView); }
    void STDMETHODCALLTYPE OMSetRenderTargetsAndUnorderedAccessViews(UINT NumRTVs, ID3D11RenderTargetView *const *ppRenderTargetViews, ID3D11DepthStencilView *pDepthStencilView, UINT UAVStartSlot, UINT NumUAVs, ID3D11UnorderedAccessView *const *ppUnorderedAccessViews, const UINT *pUAVInitialCounts) override { Recorder().OMSetRenderTargetsAndUnorderedAccessViews(NumRTVs, ppRenderTargetViews, pDepthStencilView, UAVStartSlot, NumUAVs, ppUnorderedAccessViews, pUAVInitialCounts); }
    void STDMETHODCALLTYPE OMSetBlendState(ID3D11BlendState *pBlendState, const FLOAT BlendFactor[4], UINT SampleMask) override { Recorder().OMSetBlendState(pBlendState, BlendFactor, SampleMask); }
    void STDMETHODCALLTYPE OMSetDepthStencilState(ID3D11DepthStencilState *pDepthStencilState, UINT StencilRef) override { Recorder().OMSetDepthStencilState(pDepthStencilState, StencilRef); }
    void STDMETHODCALLTYPE SOSetTargets(UINT NumBuffers, ID3D11Buffer *const *ppSOTargets, const UINT *pOffsets) override { Recorder().SOSetTargets(NumBuffers, ppSOTargets, pOffsets); }
    void STDMETHODCALLTYPE DrawAuto() override { Missing("DrawAuto"); }
    void STDMETHODCALLTYPE DrawIndexedInstancedIndirect(ID3D11Buffer *pBufferForArgs, UINT AlignedByteOffsetForArgs) override { Recorder().DrawIndexedInstancedIndirect(pBufferForArgs, AlignedByteOffsetForArgs); }
    void STDMETHODCALLTYPE DrawInstancedIndirect(ID3D11Buffer *pBufferForArgs, UINT AlignedByteOffsetForArgs) override { Recorder().DrawInstancedIndirect(pBufferForArgs, AlignedByteOffsetForArgs); }
    void STDMETHODCALLTYPE Dispatch(UINT ThreadGroupCountX, UINT ThreadGroupCountY, UINT ThreadGroupCountZ) override { Recorder().Dispatch(ThreadGroupCountX, ThreadGroupCountY, ThreadGroupCountZ); }
    void STDMETHODCALLTYPE DispatchIndirect(ID3D11Buffer *pBufferForArgs, UINT AlignedByteOffsetForArgs) override { Recorder().DispatchIndirect(pBufferForArgs, AlignedByteOffsetForArgs); }
    void STDMETHODCALLTYPE RSSetState(ID3D11RasterizerState *pRasterizerState) override { Recorder().RSSetState(pRasterizerState); }
    void STDMETHODCALLTYPE RSSetViewports(UINT NumViewports, const D3D11_VIEWPORT *pViewports) override { Recorder().RSSetViewports(NumViewports, pViewports); }
    void STDMETHODCALLTYPE RSSetScissorRects(UINT NumRects, const D3D11_RECT *pRects) override { Recorder().RSSetScissorRects(NumRects, pRects); }
    void STDMETHODCALLTYPE CopySubresourceRegion(ID3D11Resource *, UINT, UINT, UINT, UINT, ID3D11Resource *, UINT, const D3D11_BOX *) override { Missing("CopySubresourceRegion"); }
    void STDMETHODCALLTYPE CopyResource(ID3D11Resource *, ID3D11Resource *) override { Missing("CopyResource"); }
    void STDMETHODCALLTYPE UpdateSubresource(ID3D11Resource *, UINT, const D3D11_BOX *, const void *, UINT, UINT) override { Missing("UpdateSubresource"); }
    void STDMETHODCALLTYPE CopyStructureCount(ID3D11Buffer *pDstBuffer, UINT DstAlignedByteOffset, ID3D11UnorderedAccessView *pSrcView) override { Recorder().CopyStructureCount(pDstBuffer, DstAlignedByteOffset, pSrcView); }
    void STDMETHODCALLTYPE ClearRenderTargetView(ID3D11RenderTargetView *pRenderTargetView, const FLOAT ColorRGBA[4]) override { Recorder().ClearRenderTargetView(pRenderTargetView, ColorRGBA); }
    void STDMETHODCALLTYPE ClearUnorderedAccessViewUint(ID3D11UnorderedAccessView *pUnorderedAccessView, const UINT Values[4]) override { Recorder().ClearUnorderedAccessViewUint(pUnorderedAccessView, Values); }
    void STDMETHODCALLTYPE ClearUnorderedAccessViewFloat(ID3D11UnorderedAccessView *, const FLOAT [4]) override { Missing("ClearUnorderedAccessViewFloat"); }
    void STDMETHODCALLTYPE ClearDepthStencilView(ID3D11DepthStencilView *pDepthStencilView, UINT ClearFlags, FLOAT Depth, UINT8 Stencil) override { Recorder().ClearDepthStencilView(pDepthStencilView, ClearFlags, Depth, Stencil); }
    void STDMETHODCALLTYPE GenerateMips(ID3D11ShaderResourceView *pShaderResourceView) override { Recorder().GenerateMips(pShaderResourceView); }
    void STDMETHODCALLTYPE SetResourceMinLOD(ID3D11Resource *, FLOAT) override { Missing("SetResourceMinLOD"); }
    FLOAT STDMETHODCALLTYPE GetResourceMinLOD(ID3D11Resource *) override { return Missing("GetResourceMinLOD"), 0.0f; }
    void STDMETHODCALLTYPE ResolveSubresource(ID3D11Resource *, UINT, ID3D11Resource *, UINT, DXGI_FORMAT) override { Missing("ResolveSubresource"); }
    void STDMETHODCALLTYPE ExecuteCommandList(ID3D11CommandList *, BOOL) override { Missing("ExecuteCommandList"); }
    void STDMETHODCALLTYPE HSSetShaderResources(UINT StartSlot, UINT NumViews, ID3D11ShaderResourceView *const *ppShaderResourceViews) override { Recorder().HSSetShaderResources(StartSlot, NumViews, ppShaderResourceViews); }
    void STDMETHODCALLTYPE HSSetShader(ID3D11HullShader *pHullShader, ID3D11ClassInstance *const *, UINT) override { Recorder().HSSetShader(pHullShader, nullptr, 0); }
    void STDMETHODCALLTYPE HSSetSamplers(UINT StartSlot, UINT NumSamplers, ID3D11SamplerState *const *ppSamplers) override { Recorder().HSSetSamplers(StartSlot, NumSamplers, ppSamplers); }
    void STDMETHODCALLTYPE HSSetConstantBuffers(UINT StartSlot, UINT NumBuffers, ID3D11Buffer *const *ppConstantBuffers) override { Recorder().HSSetConstantBuffers(StartSlot, NumBuffers, ppConstantBuffers); }
    void STDMETHODCALLTYPE DSSetShaderResources(UINT StartSlot, UINT NumViews, ID3D11ShaderResourceView *const *ppShaderResourceViews) override { Recorder().DSSetShaderResources(StartSlot, NumViews, ppShaderResourceViews); }
    void STDMETHODCALLTYPE DSSetShader(ID3D11DomainShader *pDomainShader, ID3D11ClassInstance *const *, UINT) override { Recorder().DSSetShader(pDomainShader, nullptr, 0); }
    void STDMETHODCALLTYPE DSSetSamplers(UINT StartSlot, UINT NumSamplers, ID3D11SamplerState *const *ppSamplers) override { Recorder().DSSetSamplers(StartSlot, NumSamplers, ppSamplers); }
    void STDMETHODCALLTYPE DSSetConstantBuffers(UINT StartSlot, UINT NumBuffers, ID3D11Buffer *const *ppConstantBuffers) override { Recorder().DSSetConstantBuffers(StartSlot, NumBuffers, ppConstantBuffers); }
    void STDMETHODCALLTYPE CSSetShaderResources(UINT StartSlot, UINT NumViews, ID3D11ShaderResourceView *const *ppShaderResourceViews) override { Recorder().CSSetShaderResources(StartSlot, NumViews, ppShaderResourceViews); }
    void STDMETHODCALLTYPE CSSetUnorderedAccessViews(UINT StartSlot, UINT NumUAVs, ID3D11UnorderedAccessView *const *ppUnorderedAccessViews, const UINT *pUAVInitialCounts) override { Recorder().CSSetUnorderedAccessViews(StartSlot, NumUAVs, ppUnorderedAccessViews, pUAVInitialCounts); }
    void STDMETHODCALLTYPE CSSetShader(ID3D11ComputeShader *pComputeShader, ID3D11ClassInstance *const *, UINT) override { Recorder().CSSetShader(pComputeShader, nullptr, 0); }
    void STDMETHODCALLTYPE CSSetSamplers(UINT StartSlot, UINT NumSamplers, ID3D11SamplerState *const *ppSamplers) override { Recorder().CSSetSamplers(StartSlot, NumSamplers, ppSamplers); }
    void STDMETHODCALLTYPE CSSetConstantBuffers(UINT StartSlot, UINT NumBuffers, ID3D11Buffer *const *ppConstantBuffers) override { Recorder().CSSetConstantBuffers(StartSlot, NumBuffers, ppConstantBuffers); }
    void STDMETHODCALLTYPE VSGetConstantBuffers(UINT, UINT, ID3D11Buffer **) override { Missing("VSGetConstantBuffers"); }
    void STDMETHODCALLTYPE PSGetShaderResources(UINT, UINT, ID3D11ShaderResourceView **) override { Missing("PSGetShaderResources"); }
    void STDMETHODCALLTYPE PSGetShader(ID3D11PixelShader **, ID3D11ClassInstance **, UINT *) override { Missing("PSGetShader"); }
    void STDMETHODCALLTYPE PSGetSamplers(UINT, UINT, ID3D11SamplerState **) override { Missing("PSGetSamplers"); }
    void STDMETHODCALLTYPE VSGetShader(ID3D11VertexShader **, ID3D11ClassInstance **, UINT *) override { Missing("VSGetShader"); }
    void STDMETHODCALLTYPE PSGetConstantBuffers(UINT, UINT, ID3D11Buffer **) override { Missing("PSGetConstantBuffers"); }
    void STDMETHODCALLTYPE IAGetInputLayout(ID3D11InputLayout **) override { Missing("IAGetInputLayout"); }
    void STDMETHODCALLTYPE IAGetVertexBuffers(UINT, UINT, ID3D11Buffer **, UINT *, UINT *) override { Missing("IAGetVertexBuffers"); }
    void STDMETHODCALLTYPE IAGetIndexBuffer(ID3D11Buffer **, DXGI_FORMAT *, UINT *) override { Missing("IAGetIndexBuffer"); }
    void STDMETHODCALLTYPE GSGetConstantBuffers(UINT, UINT, ID3D11Buffer **) override { Missing("GSGetConstantBuffers"); }
    void STDMETHODCALLTYPE GSGetShader(ID3D11GeometryShader **, ID3D11ClassInstance **, UINT *) override { Missing("GSGetShader"); }
    void STDMETHODCALLTYPE IAGetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY *) override { Missing("IAGetPrimitiveTopology"); }
    void STDMETHODCALLTYPE VSGetShaderResources(UINT, UINT, ID3D11ShaderResourceView **) override { Missing("VSGetShaderResources"); }
    void STDMETHODCALLTYPE VSGetSamplers(UINT, UINT, ID3D11SamplerState **) override { Missing("VSGetSamplers"); }
    void STDMETHODCALLTYPE GetPredication(ID3D11Predicate **, BOOL *) override { Missing("GetPredication"); }
    void STDMETHODCALLTYPE GSGetShaderResources(UINT, UINT, ID3D11ShaderResourceView **) override { Missing("GSGetShaderResources"); }
    void STDMETHODCALLTYPE GSGetSamplers(UINT, UINT, ID3D11SamplerState **) override { Missing("GSGetSamplers"); }
    void STDMETHODCALLTYPE OMGetRenderTargets(UINT, ID3D11RenderTargetView **, ID3D11DepthStencilView **) override { Missing("OMGetRenderTargets"); }
    void STDMETHODCALLTYPE OMGetRenderTargetsAndUnorderedAccessViews(UINT, ID3D11RenderTargetView **, ID3D11DepthStencilView **, UINT, UINT, ID3D11UnorderedAccessView **) override { Missing("OMGetRenderTargetsAndUnorderedAccessViews"); }
    void STDMETHODCALLTYPE OMGetBlendState(ID3D11BlendState **, FLOAT [4], UINT *) override { Missing("OMGetBlendState"); }
    void STDMETHODCALLTYPE OMGetDepthStencilState(ID3D11DepthStencilState **, UINT *) override { Missing("OMGetDepthStencilState"); }
    void STDMETHODCALLTYPE SOGetTargets(UINT, ID3D11Buffer **) override { Missing("SOGetTargets"); }
    void STDMETHODCALLTYPE RSGetState(ID3D11RasterizerState **) override { Missing("RSGetState"); }
    void STDMETHODCALLTYPE RSGetViewports(UINT *, D3D11_VIEWPORT *) override { Missing("RSGetViewports"); }
    void STDMETHODCALLTYPE RSGetScissorRects(UINT *, D3D11_RECT *) override { Missing("RSGetScissorRects"); }
    void STDMETHODCALLTYPE HSGetShaderResources(UINT, UINT, ID3D11ShaderResourceView **) override { Missing("HSGetShaderResources"); }
    void STDMETHODCALLTYPE HSGetShader(ID3D11HullShader **, ID3D11ClassInstance **, UINT *) override { Missing("HSGetShader"); }
    void STDMETHODCALLTYPE HSGetSamplers(UINT, UINT, ID3D11SamplerState **) override { Missing("HSGetSamplers"); }
    void STDMETHODCALLTYPE HSGetConstantBuffers(UINT, UINT, ID3D11Buffer **) override { Missing("HSGetConstantBuffers"); }
    void STDMETHODCALLTYPE DSGetShaderResources(UINT, UINT, ID3D11ShaderResourceView **) override { Missing("DSGetShaderResources"); }
    void STDMETHODCALLTYPE DSGetShader(ID3D11DomainShader **, ID3D11ClassInstance **, UINT *) override { Missing("DSGetShader"); }
    void STDMETHODCALLTYPE DSGetSamplers(UINT, UINT, ID3D11SamplerState **) override { Missing("DSGetSamplers"); }
    void STDMETHODCALLTYPE DSGetConstantBuffers(UINT, UINT, ID3D11Buffer **) override { Missing("DSGetConstantBuffers"); }
    void STDMETHODCALLTYPE CSGetShaderResources(UINT, UINT, ID3D11ShaderResourceView **) override { Missing("CSGetShaderResources"); }
    void STDMETHODCALLTYPE CSGetUnorderedAccessViews(UINT, UINT, ID3D11UnorderedAccessView **) override { Missing("CSGetUnorderedAccessViews"); }
    void STDMETHODCALLTYPE CSGetShader(ID3D11ComputeShader **, ID3D11ClassInstance **, UINT *) override { Missing("CSGetShader"); }
    void STDMETHODCALLTYPE CSGetSamplers(UINT, UINT, ID3D11SamplerState **) override { Missing("CSGetSamplers"); }
    void STDMETHODCALLTYPE CSGetConstantBuffers(UINT, UINT, ID3D11Buffer **) override { Missing("CSGetConstantBuffers"); }
    void STDMETHODCALLTYPE ClearState() override { Recorder().ClearState(); }
    HRESULT STDMETHODCALLTYPE FinishCommandList(BOOL, ID3D11CommandList **) override { return Missing("FinishCommandList"), E_NOTIMPL; }
};
}

ID3D11DeviceContext *Context() {
    static CContextVk context;
    return &context;
}
}
