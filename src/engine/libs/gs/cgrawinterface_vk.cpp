// cgrawinterface_vk.cpp - the part of cgrawinterface_win7.cpp that is more than one call of the context: start and end, copies, sizes. For the native Vulkan renderer
//; the rest of that file is compiled as it is, its context is the recorder (port/vk/include/d3d11.h).
// What is missing here is still a stub that logs its name (port/vk/stubs.S).
#ifdef LEQ_ANDROID
#include "leq_win.h"
#endif
#include "gs/leq_backend.h"
#include "leq_platform.h"
#include "gs/cgrawinterface.h"
#include "gs/cgrendertargetallocator.h"
#include "gs/cgrendertargetstate.h"
#include <d3d11.h>
#include "gs/cgtables_vk.h"
#include "../../../../port/vk/leq_vk_recorder.h"
#include "gs/gstypes_win7.h"
#include "error/errormacros.h"

namespace NRadEngine {
int CGRawInterface::LEQ_FORK(Initialize)()
{
    RAD_RETURN_ON_ERROR(InitCommon());
    return 0;
}
int CGRawInterface::LEQ_FORK(Shutdown)() { return ShutdownCommon(); }
int CGRawInterface::LEQ_FORK(InitializeResources)() { return 0; }
int CGRawInterface::LEQ_FORK(ShutdownResources)() { return 0; }
void CGRawInterface::LEQ_FORK(DeferredFreeAllocations)(unsigned int) {}

// On Android the context is the recorder; in the PC exe it is the D3D11 interface in front of the only one (port/win/leq_vk_context_win.cpp), which has no such copies
#ifdef LEQ_BOTH
static NLeqVk::CRecorder &Recorder(ID3D11DeviceContext *) { return NLeqVk::Recorder(); }
#else
static NLeqVk::CRecorder &Recorder(ID3D11DeviceContext *c) { return *c; }
#endif
static NLeqVk::SImage *Image(NLeqVk::SView *v) { return v ? v->image : nullptr; }
static NLeqVk::SBuffer *Buffer(const void *readback) { return (NLeqVk::SBuffer *)readback; }

void CGRawInterface::LEQ_FORK(CopyRenderTarget)(SGThreadContext &c, const SGRenderTarget &dst, const SGRenderTarget &src, unsigned int) { Recorder(c.data).CopyImage(Image(Object(dst)), Image(Object(src))); }
void CGRawInterface::LEQ_FORK(CopyDepthTarget)(SGThreadContext &c, const SGDepthTarget &dst, const SGDepthTarget &src, unsigned int)
{
    Recorder(c.data).CopyImage(Image((NLeqVk::SView *)dst.data), Image((NLeqVk::SView *)src.data));
}
void CGRawInterface::LEQ_FORK(CopyTexture)(SGThreadContext &c, const SGTextureData &dst, const SGTextureData &src, unsigned int) { Recorder(c.data).CopyImage(Image(Object(dst)), Image(Object(src))); }
void CGRawInterface::LEQ_FORK(ResolveRenderTarget)(SGThreadContext &c, const SGRenderTarget &src, const SGRenderTarget &dst, ETextureFormat, unsigned int, unsigned int)
{
    Recorder(c.data).CopyImage(Image(Object(src)), Image(Object(dst)));  // as in the D3D11 file: the first one is written. One sample a pixel: a copy
}
void CGRawInterface::LEQ_FORK(CopyTextureSubresource)(CGSComputeContext &c, const SGTextureBuffer &src, const SGTextureData &dst, unsigned __int64, unsigned __int64, unsigned __int64 dstslice, unsigned __int64 dstmip)
{
    Recorder(c.data).CopyFromBuffer(Image(Object(dst)), (uint32_t)dstslice, (uint32_t)dstmip, Buffer(src.data));
}
void CGRawInterface::LEQ_FORK(CopyToReadbackTexture)(SGThreadContext &c, SGReadbackTexture2D &dst, const SGRenderTarget &src) { Recorder(c.data).CopyToBuffer(Buffer(dst.data), Image(Object(src))); }
void CGRawInterface::LEQ_FORK(CopyToReadbackBuffer)(CGSComputeContext &c, SGReadbackBuffer &dst, const SGBuffer &src) { Recorder(c.data).CopyBuffer(Buffer(dst.data), 0, Object(src), 0, ~0u); }

void CGRawInterface::LEQ_FORK(GetTextureInfo)(const SGTextureData &texture, unsigned int &width, unsigned int &height, EEQAASamples &samples)
{
    samples = (EEQAASamples)0;
    if (const NLeqVk::SImage *i = Image(Object(texture))) {
        width = i->size.width, height = i->size.height;
        samples = (EEQAASamples)(i->samples == 4 ? 2 : i->samples == 2 ? 1 : 0);
    }
}
void CGRawInterface::LEQ_FORK(GetRenderTargetInfo)(const SGRenderTarget &target, unsigned int &width, unsigned int &height)
{
    if (const NLeqVk::SImage *i = Image(Object(target)))
        width = i->size.width, height = i->size.height;
}
void CGRawInterface::LEQ_FORK(DisableAutoSync)(SGThreadContext &) {}  // an extension of the PC drivers
void CGRawInterface::LEQ_FORK(DisableAutoSync)(CGSComputeContext &) {}
void CGRawInterface::LEQ_FORK(EnableAutoSync)(SGThreadContext &) {}
void CGRawInterface::LEQ_FORK(EnableAutoSync)(CGSComputeContext &) {}

#ifdef LEQ_BOTH  // on Android stubs (port/vk/stubs.S)
int CGRawInterface::CreateGeometryShader_Vk(void *, unsigned __int64, void *, unsigned __int64, const char *, unsigned int, SGGeometryShader &shader)
{
    static bool said;
    if (!said)
        ::NLeq::Log("[ERROR] vk: CreateGeometryShader is not written");  // the game has none
    said = true;
    shader.data = nullptr;
    return 0;
}
// No times of the GPU yet: 0 ms, and the automatic resolution stays at the top
void CGRawInterface::InitTimer_Vk(SGTimer &) {}
void CGRawInterface::ShutdownTimer_Vk(SGTimer &) {}
void CGRawInterface::BeginTimer_Vk(SGThreadContext &, SGTimer &) {}
void CGRawInterface::EndTimer_Vk(SGThreadContext &, SGTimer &) {}
float CGRawInterface::GetElapsedTime_Vk(SGThreadContext &, SGTimer &) { return 0; }
#endif

void CGRenderTargetAllocator::LEQ_FORK(CreatePool)(SPool &pool, CAllocator &, unsigned __int64) { pool = SPool(); }
void CGRenderTargetAllocator::LEQ_FORK(DestroyPool)(SPool &pool, CAllocator &) { pool = SPool(); }
}
