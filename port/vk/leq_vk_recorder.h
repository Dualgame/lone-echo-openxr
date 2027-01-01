#pragma once
// Native Vulkan renderer: what the engine binds, and what a draw or dispatch makes of it: pipeline, descriptor sets, barriers, render pass. One recorder, used by the render thread.
//. The methods with D3D11 names have the meaning of D3D11; all handles are objects of leq_vk_objects.h and leq_vk_states.h.
#include <vector>
#include <d3d11.h>  // only its enums and structs
#include "leq_vk_objects.h"
#include "leq_vk_states.h"

namespace NLeqVk {

class CRecorder {
public:
    enum EStage { eVS, eHS, eDS, ePS, eCS, kStages };

    // ---- called by the engine. `const void *` where D3D11 has its own handle type
    void ClearState();
    void IASetInputLayout(const void *l) { layout = (const SLayout *)l; }
    void IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY t);
    void IASetVertexBuffers(UINT start, UINT n, const void *b, const UINT *stride, const UINT *offset) {
        for (UINT i = 0; i < n; ++i)
            vertex[start + i] = {((SBuffer *const *)b)[i], stride[i], offset[i]};
    }
    void IASetIndexBuffer(const void *b, DXGI_FORMAT f, UINT offset) { index = {(SBuffer *)b, f == DXGI_FORMAT_R16_UINT ? 2u : 4u, offset}; }

#define LEQ_VK_STAGE(X)                                                                                                                                                            \
    void X##SetShader(const void *p, void *, UINT) { stages[e##X].program = (SProgram *)p; }                                                                           \
    void X##SetShaderResources(UINT s, UINT n, const void *v) { Put(stages[e##X].views, s, n, v); }                                                              \
    void X##SetSamplers(UINT s, UINT n, const void *v) { Put(stages[e##X].samplers, s, n, v); }                                                                  \
    void X##SetConstantBuffers(UINT s, UINT n, const void *v) { Put(stages[e##X].constants, s, n, v); }
    LEQ_VK_STAGE(VS) LEQ_VK_STAGE(HS) LEQ_VK_STAGE(DS) LEQ_VK_STAGE(PS) LEQ_VK_STAGE(CS)
#undef LEQ_VK_STAGE
    // The game has no geometry shader and no stream output
    void GSSetShader(const void *, void *, UINT) {}
    void GSSetShaderResources(UINT, UINT, const void *) {}
    void GSSetSamplers(UINT, UINT, const void *) {}
    void GSSetConstantBuffers(UINT, UINT, const void *) {}
    void SOSetTargets(UINT, const void *, const UINT *) {}

    void CSSetUnorderedAccessViews(UINT s, UINT n, const void *v, const UINT *counts) { SetWritten(eCS, s, n, (SView *const *)v, counts); }
    void OMSetRenderTargets(UINT n, const void *r, const void *d) { SetTargets(n, (SView *const *)r, (SView *)d), SetWritten(ePS, 0, 16, nullptr, nullptr); }
    void OMSetRenderTargetsAndUnorderedAccessViews(UINT n, const void *r, const void *d, UINT s, UINT m, const void *u, const UINT *counts) {
        SetTargets(n, (SView *const *)r, (SView *)d), SetWritten(ePS, s, m, (SView *const *)u, counts);
    }
    void OMSetBlendState(const void *b, const float f[4], UINT) {
        blend = (const SBlend *)b;
        for (int i = 0; i < 4; ++i)
            factor[i] = f ? f[i] : 1;
    }
    void OMSetDepthStencilState(const void *d, UINT ref) { depthState = (const SDepth *)d, stencilRef = ref; }
    void RSSetState(const void *r) { raster = (const SRaster *)r; }
    void RSSetViewports(UINT, const D3D11_VIEWPORT *v) { viewport = {v->TopLeftX, v->TopLeftY + v->Height, v->Width, -v->Height, v->MinDepth, v->MaxDepth}; }  // y points down in Vulkan
    void RSSetScissorRects(UINT, const D3D11_RECT *r);

    void Draw(UINT n, UINT start) { DrawInstanced(n, 1, start, 0); }
    void DrawIndexed(UINT n, UINT start, INT base) { DrawIndexedInstanced(n, 1, start, base, 0); }
    void DrawInstanced(UINT n, UINT instances, UINT start, UINT first);
    void DrawIndexedInstanced(UINT n, UINT instances, UINT start, INT base, UINT first);
    void DrawInstancedIndirect(const void *args, UINT offset) { Indirect((SBuffer *)args, offset, false); }
    void DrawIndexedInstancedIndirect(const void *args, UINT offset) { Indirect((SBuffer *)args, offset, true); }
    void Dispatch(UINT x, UINT y, UINT z);
    void DispatchIndirect(const void *args, UINT offset) { ComputeIndirect((SBuffer *)args, offset); }

    void ClearRenderTargetView(const void *v, const float c[4]) { ClearColor((SView *)v, c); }
    void ClearDepthStencilView(const void *v, UINT flags, float depth, UINT8 stencil) { ClearDepth((SView *)v, flags & 1, flags & 2, depth, stencil); }
    void ClearUnorderedAccessViewUint(const void *v, const UINT c[4]) { ClearWritten((SView *)v, c); }
    void CopyStructureCount(const void *dst, UINT offset, const void *v) { CopyBuffer((SBuffer *)dst, offset, ((SView *)v)->counter, 0, 4); }
    void GenerateMips(const void *v) { MakeMips(((SView *)v)->image); }

    // ---- for our own code
    void CopyBuffer(SBuffer *dst, uint32_t dstOffset, SBuffer *src, uint32_t srcOffset, uint32_t size);
    void CopyImage(SImage *dst, SImage *src);  // equal size, first mip of all layers
    void CopyRegion(SImage *dst, int x, int y, SImage *src, int left, int top, int w, int h);  // clipped to both
    void CopyToBuffer(SBuffer *dst, SImage *src, uint32_t layer = 0, uint32_t mip = 0);
    void CopyFromBuffer(SImage *dst, uint32_t layer, uint32_t mip, SBuffer *src);
    void CopyToForeign(VkImage dst, VkImageLayout layout, SImage *src);  // the image of the headset
    void BlitToWindow(VkImage dst, VkExtent2D size, SImage *src);         // an image of the window, in any state; afterwards it can be shown
    void MakeMips(SImage *image);
    VkCommandBuffer Outside();  // for a command of our own that must not be in a render pass
    void Finish();  // before the frame is handed over

    struct SCounts {
        uint32_t draws, dispatches, passes, barriers, sets, pipelines;
    } counts = {}, last = {};

private:
    struct SStage {
        SProgram *program;
        SView *views[128];
        SSampler *samplers[16];
        SBuffer *constants[16];
        SView *written[16];
    } stages[kStages] = {};
    struct SStream {
        SBuffer *buffer;
        uint32_t stride, offset;
    } vertex[4] = {}, index = {};
    const SLayout *layout = nullptr;
    const SBlend *blend = nullptr;
    const SDepth *depthState = nullptr;
    const SRaster *raster = nullptr;
    VkPrimitiveTopology topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    uint32_t patch = 0, stencilRef = 0;
    float factor[4] = {1, 1, 1, 1};
    VkViewport viewport = {};
    VkRect2D scissor = {};
    SView *targets[8] = {}, *depth = nullptr;

    // What waits to be done with the targets that are bound now
    uint32_t clearColors = 0;  // a bit for each target
    bool clearDepth = false, clearStencil = false;
    VkClearValue clears[9] = {};

    bool rendering = false;
    bool writes = false;    // shaders or copies wrote something that nobody has waited for
    bool inPass = false;    // ... only in the render pass that is still open
    uint64_t frame = 0;

    struct SPipe {
        VkPipeline pipeline = VK_NULL_HANDLE;
        VkPipelineLayout layout = VK_NULL_HANDLE;
        VkDescriptorSetLayout sets[kSets] = {};
    };
    struct SInfo {
        VkDescriptorImageInfo image;
        VkDescriptorBufferInfo buffer;
        VkBufferView texels;
    };
    struct SBound {
        std::vector<SInfo> infos, next;
        std::vector<uint32_t> offsets;  // of the constants
        VkDescriptorSetLayout layout = VK_NULL_HANDLE;
        VkDescriptorSet set = VK_NULL_HANDLE;
    } bound[2][kSets];  // [1]: compute
    struct SPools {
        std::vector<VkDescriptorPool> all;
        size_t current = 0;
    } pools[2];

    VkCommandBuffer Open();
    void Barrier();  // for writes
    void Need(SImage *image, VkImageLayout to);
    void Begin();
    void End();
    void Flush();  // clears that no draw has taken along
    void SetTargets(UINT n, SView *const *r, SView *d);
    void SetWritten(EStage s, UINT start, UINT n, SView *const *v, const UINT *counts);
    void ClearColor(SView *v, const float c[4]);
    void ClearDepth(SView *v, bool d, bool s, float depthValue, uint8_t stencil);
    void ClearWritten(SView *v, const UINT c[4]);
    void Indirect(SBuffer *args, uint32_t offset, bool indexed);
    void ComputeIndirect(SBuffer *args, uint32_t offset);
    VkImageLayout DepthLayout() const;
    bool Gather(EStage s, const SShader &shader, SBound &b, bool &wrote);
    bool Bind(EStage s, const SShader &shader, SBound &b, const SPipe &p, uint32_t set, VkPipelineBindPoint point);
    VkDescriptorSet Allocate(VkDescriptorSetLayout l);
    const SPipe *Graphics(const SShader *const *shaders, size_t n);
    const SShader *Pick(EStage s, bool dual = false);  // the form of the shader for what is bound
    bool Prepare(bool indexed, SBuffer *args);
    bool PrepareCompute(SBuffer *args);
    template <class T, size_t N> static void Put(T *(&to)[N], UINT s, UINT n, const void *v) {
        for (UINT i = 0; i < n && s + i < N; ++i)
            to[s + i] = v ? ((T *const *)v)[i] : nullptr;
    }
};

CRecorder &Recorder();
}
