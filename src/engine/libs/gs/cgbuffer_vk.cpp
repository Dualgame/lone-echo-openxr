// cgbuffer_vk.cpp - buffers of the native Vulkan renderer; takes the place of cgbuffer_win7.cpp with LEQ_VK.
#ifdef LEQ_ANDROID
#include "leq_win.h"
#endif
#include "gs/leq_backend.h"
#include "../../../../port/vk/leq_vk_objects.h"
#include "gs/cgbuffer.h"
#include "gs/cgrawinterface.h"
#include "gs/cgtables_vk.h"
#include "gs/gstypes_win7.h"
#include <d3d11.h>

namespace NRadEngine {
using namespace NLeqVk;

void CGBuffer::LEQ_FORK(CleanupResources)()
{
    if (!buffer.data)
        return;
    Release(Object(buffer));
    buffer.data = nullptr;
    Release(Object(bufferoutput));
    bufferoutput.data = nullptr;
    CGRawInterface::DestroyInputBuffer(bufferinput);
}

// What the six kinds have in common. The view for shaders that write also carries the counter of append, consume and counter buffers
static void Make(CGBuffer &b, const void *data, VkFormat texel, bool input, bool output, bool counter)
{
    const uint32_t size = (uint32_t)b.Size();
    SBuffer *made = CreateBuffer(size, b.stride, b.Dynamic(), output, data);
    if (!made)
        return;
    b.buffer.data = Handle<ID3D11Buffer>(made);
    b.bufferinput.data = input ? Handle<ID3D11ShaderResourceView>(ViewBuffer(made, 0, size, texel)) : nullptr;
    b.bufferoutput.data = nullptr;
    if (output) {
        SView *view = ViewBuffer(made, 0, size, texel);
        if (counter)
            view->counter = CreateBuffer(4, 4, false, true, nullptr);
        b.bufferoutput.data = Handle<ID3D11UnorderedAccessView>(view);
    }
}

void CGBuffer::LEQ_FORK(Initialize)(const SGStructuredBufferInit &init, CAllocator &)
{
    flags.SetTo(1, init.dynamic);
    flags.SetTo(0x40, init.lifetime == ePersistent);
    flags.SetTo(4, init.gpuwritable || init.computetarget);
    flags.SetTo(8, init.computetarget);
    flags.SetTo(0x10, init.appendconsume);
    flags.SetTo(0x20, init.usecounter);
    stride = (unsigned short)init.stride;
    numelements = (unsigned int)init.numelements;
    format = (unsigned char)kInvalidTextureFormat;
    buffertype = eStructuredBuffer;
    cbslot = 0xff;
    Make(*this, init.data, VK_FORMAT_UNDEFINED, true, init.computetarget, init.appendconsume || init.usecounter);
}

void CGBuffer::LEQ_FORK(Initialize)(const SGTypedBufferInit &init, CAllocator &)
{
    flags.SetTo(1, init.dynamic);
    flags.SetTo(0x40, init.lifetime == ePersistent);
    flags.SetTo(4, init.gpuwritable || init.computetarget);
    flags.SetTo(8, init.computetarget);
    stride = (unsigned short)CGSurfaceManager::GetTextureFormatSize(init.format);
    numelements = (unsigned int)init.numelements;
    format = (unsigned char)init.format;
    buffertype = eTypedBuffer;
    cbslot = 0xff;
    Make(*this, init.data, kVkFormat[init.format], true, init.computetarget, false);
}

void CGBuffer::LEQ_FORK(Initialize)(const SGByteAddressBufferInit &init, CAllocator &)
{
    flags.SetTo(1, init.dynamic);
    flags.SetTo(0x40, init.lifetime == ePersistent);
    flags.SetTo(4, init.gpuwritable || init.computetarget);
    flags.SetTo(8, init.computetarget);
    stride = 4;
    numelements = (unsigned int)init.numelements;
    format = (unsigned char)kInvalidTextureFormat;
    buffertype = eByteAddressBuffer;
    cbslot = 0xff;
    Make(*this, init.data, VK_FORMAT_UNDEFINED, true, init.computetarget, false);
}

void CGBuffer::LEQ_FORK(Initialize)(const SGConstantBufferInit &init, CAllocator &)
{
    flags.SetTo(1, init.dynamic);
    flags.SetTo(0x40, init.lifetime == ePersistent);
    flags.SetTo(4, init.gpuwritable);
    stride = 16;
    numelements = (unsigned int)((init.size + 15) / 16);
    format = (unsigned char)kInvalidTextureFormat;
    buffertype = eConstantBuffer;
    cbslot = (unsigned char)init.slot;
    Make(*this, init.data, VK_FORMAT_UNDEFINED, false, false, false);
}

void CGBuffer::LEQ_FORK(Initialize)(const SGVertexBufferInit &init, CAllocator &)
{
    flags.SetTo(1, init.dynamic);
    flags.SetTo(0x40, init.lifetime == ePersistent);
    flags.SetTo(4, init.gpuwritable);
    stride = 1;
    numelements = (unsigned int)init.size;
    format = (unsigned char)kInvalidTextureFormat;
    buffertype = eVertexBuffer;
    cbslot = 0xff;
    Make(*this, init.data, VK_FORMAT_UNDEFINED, false, false, false);
}

void CGBuffer::LEQ_FORK(Initialize)(const SGIndexBufferInit &init, CAllocator &)
{
    flags.SetTo(1, init.dynamic);
    flags.SetTo(0x40, init.lifetime == ePersistent);
    flags.SetTo(4, init.gpuwritable);
    stride = init.ibtype == eIB_U16 ? 2 : 4;
    numelements = (unsigned int)init.numelements;
    format = (unsigned char)kInvalidTextureFormat;
    buffertype = eIndexBuffer;
    cbslot = 0xff;
    Make(*this, init.data, VK_FORMAT_UNDEFINED, false, false, false);
}

void CGBuffer::LEQ_FORK(Shutdown)()
{
    CleanupResources();
    numelements = 0;
    stride = 0;
    format = 0x43;
    buffertype = eInvalidBufferType;
    flags = CFlagsT<unsigned char, 1>(0);
}

SGBufferInput CGBuffer::LEQ_FORK(CreateSubView)(unsigned __int64 firstelement, unsigned __int64 count) const
{
    SGBufferInput input;
    input.data = buffer.data ? Handle<ID3D11ShaderResourceView>(ViewBuffer(Object(buffer), (uint32_t)(firstelement * stride), (uint32_t)(count * stride))) : nullptr;
    return input;
}

void *CGBuffer::LEQ_FORK(Map)() { return NLeqVk::Map(Object(buffer)); }
void CGBuffer::LEQ_FORK(Unmap)() {}  // the memory is coherent and stays mapped

SGVertexBuffer CGBuffer::LEQ_FORK(VertexBuffer)() const
{
    SGVertexBuffer result;
    result.data = buffer.data;
    return result;
}
SGIndexBuffer CGBuffer::LEQ_FORK(IndexBuffer)() const
{
    SGIndexBuffer result;
    result.data = buffer.data;
    return result;
}

void CGBuffer::LEQ_FORK(ConstantBufferBind)(SGThreadContext &c, unsigned int stages) const
{
    if (!buffer.data)
        return;
    if (stages & 1)
        c.data->VSSetConstantBuffers(cbslot, 1, &buffer.data), c.vscbuffers[cbslot] = buffer.data;
    if (stages & 2)
        c.data->HSSetConstantBuffers(cbslot, 1, &buffer.data);
    if (stages & 4)
        c.data->DSSetConstantBuffers(cbslot, 1, &buffer.data);
    if (stages & 16)
        c.data->PSSetConstantBuffers(cbslot, 1, &buffer.data), c.pscbuffers[cbslot] = buffer.data;
    if (stages & 32)
        c.data->CSSetConstantBuffers(cbslot, 1, &buffer.data);
}
void CGBuffer::LEQ_FORK(ConstantBufferBind)(CGSComputeContext &c) const { c.data->CSSetConstantBuffers(cbslot, 1, &buffer.data); }
}
