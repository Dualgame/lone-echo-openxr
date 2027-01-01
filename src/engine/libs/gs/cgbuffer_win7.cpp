#ifdef LEQ_ANDROID
#include "leq_draws.h"
#endif
#ifndef RAD_ASSERT_LOG
#define RAD_ASSERT_LOG(cond) do { do { } while (0); } while (0)
#endif
#ifdef LEQ_ANDROID
#include "leq_platform.h"
#include "leq_test.h"
#endif
#include "engine/libs/gs/cgresourcetracker.h"
#include "gs/cgbuffer.h"
#include <d3d11.h>
#include "engine/libs/gs/cgtables_win7.h"
#include "gs/cgs.h"
#include "essentials/callocator.h"
#include "gs/cgs_win_xb1.h"
#include "os/csysstring.h"

#include "engine/libs/essentials/csymbol64.h"
#include "gs/leq_backend.h"
namespace NRadEngine {
static const CSymbol64 kBufferTypeSymbols[] = {
    RAD_SYM("StructuredBuffer"),
    RAD_SYM("TypedBuffer"),
    RAD_SYM("ByteAddressBuffer"),
    RAD_SYM("ConstantBuffer"),
    RAD_SYM("VertexBuffer"),
    RAD_SYM("IndexBuffer"),
};
}
#include "engine/libs/gs/cgrawinterface.h"
#include "engine/libs/gs/cgsurfacemanager.h"

namespace NRadEngine {
void CGBuffer::CleanupResources()
{
    LEQ_TO_VK(CleanupResources_Vk());
    if (!buffer.data)
        return;
    buffer.data->Release();
    buffer.data = 0;
    if (bufferoutput.data) {
        bufferoutput.data->Release();
        bufferoutput.data = 0;
    }
    CGRawInterface::DestroyInputBuffer(bufferinput);
}
}

namespace NRadEngine {
extern CGSContext gContext;

void CGBuffer::Initialize(const SGStructuredBufferInit &init, CAllocator &allocator_) {
    LEQ_TO_VK(Initialize_Vk(init, allocator_));
    flags.SetTo(1, init.dynamic);
    flags.SetTo(0x40, init.lifetime == ePersistent);
    flags.SetTo(4, init.gpuwritable || init.computetarget);
    flags.SetTo(8, init.computetarget);
    flags.SetTo(0x10, init.appendconsume);
    flags.SetTo(0x20, init.usecounter);

    if (GPUWritable()) {
        RAD_ASSERT_LOG(Dynamic() == false);
    }
    RAD_ASSERT_LOG(init.numelements > 0);
    RAD_ASSERT_LOG(init.stride > 0);

    stride = (unsigned short)init.stride;
    numelements = (unsigned int)init.numelements;
    format = (unsigned char)kInvalidTextureFormat;
    buffertype = eStructuredBuffer;
    cbslot = 0xff;

    ID3D11Buffer *d3dbuff = NULL;
    ID3D11UnorderedAccessView *uav = NULL;

    D3D11_BUFFER_DESC bufferdesc;
    bufferdesc.ByteWidth = stride * numelements;
    bufferdesc.Usage = Dynamic() ? D3D11_USAGE_DYNAMIC : D3D11_USAGE_IMMUTABLE;
    if (GPUWritable())
        bufferdesc.Usage = D3D11_USAGE_DEFAULT;
    bufferdesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    if (init.computetarget)
        bufferdesc.BindFlags |= D3D11_BIND_UNORDERED_ACCESS;
    bufferdesc.CPUAccessFlags = Dynamic() ? D3D11_CPU_ACCESS_WRITE : 0;
    bufferdesc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;
    bufferdesc.StructureByteStride = stride;

    D3D11_SUBRESOURCE_DATA d3d11data;
    d3d11data.pSysMem = init.data;
    d3d11data.SysMemPitch = 0;
    d3d11data.SysMemSlicePitch = 0;

    RAD_ASSERT_LOG(init.data || init.dynamic || init.computetarget || init.gpuwritable);
    gContext.device->CreateBuffer(&bufferdesc, init.data ? &d3d11data : NULL, &d3dbuff);
    if (d3dbuff == NULL)
        return;

    buffer.data = d3dbuff;
#ifdef LEQ_ANDROID
    if (bufferdesc.BindFlags & D3D11_BIND_UNORDERED_ACCESS)
        NLeq::TestBuffer(d3dbuff, init.name);
#endif

    unsigned int namelen = 0;
    if (init.name)
        namelen = (unsigned int)CSysString::Length(init.name, (unsigned __int64)-1);
    if (namelen > 0)
        d3dbuff->SetPrivateData(WKPDID_D3DDebugObjectName, namelen, init.name);

    bufferinput = CreateSubView(0, numelements);
    if (bufferinput.data && namelen > 0)
        bufferinput.data->SetPrivateData(WKPDID_D3DDebugObjectName, namelen, init.name);

    if (init.computetarget) {
        D3D11_UNORDERED_ACCESS_VIEW_DESC uavdesc;
        uavdesc.Format = DXGI_FORMAT_UNKNOWN;
        uavdesc.ViewDimension = D3D11_UAV_DIMENSION_BUFFER;
        uavdesc.Buffer.FirstElement = 0;
        uavdesc.Buffer.Flags = init.appendconsume ? D3D11_BUFFER_UAV_FLAG_APPEND : 0;
        uavdesc.Buffer.Flags = init.usecounter ? D3D11_BUFFER_UAV_FLAG_COUNTER : uavdesc.Buffer.Flags;
        uavdesc.Buffer.NumElements = numelements;
        gContext.device->CreateUnorderedAccessView(d3dbuff, &uavdesc, &uav);
        if (uav && namelen > 0)
            uav->SetPrivateData(WKPDID_D3DDebugObjectName, namelen, init.name);
    }
    bufferoutput.data = uav;
}
}

namespace NRadEngine {

void CGBuffer::Initialize(const SGTypedBufferInit &init, CAllocator &allocator_) {
    LEQ_TO_VK(Initialize_Vk(init, allocator_));
    flags.SetTo(1, init.dynamic);
    flags.SetTo(0x40, init.lifetime == ePersistent);
    flags.SetTo(4, init.gpuwritable || init.computetarget);
    flags.SetTo(8, init.computetarget);

    if (GPUWritable()) {
        RAD_ASSERT_LOG(Dynamic() == false);
    }
    RAD_ASSERT_LOG(init.format < kNumTextureFormats);
    RAD_ASSERT_LOG(init.numelements > 0);

    stride = (unsigned short)kTextureSize[init.format];
    numelements = (unsigned int)init.numelements;
    format = (unsigned char)init.format;
    buffertype = eTypedBuffer;
    cbslot = 0xff;

    ID3D11Buffer *d3dbuff = NULL;
    const unsigned int size = stride * numelements;

    D3D11_BUFFER_DESC bufferdesc;
    bufferdesc.ByteWidth = size;
    bufferdesc.Usage = Dynamic() ? D3D11_USAGE_DYNAMIC : D3D11_USAGE_IMMUTABLE;
    if (GPUWritable())
        bufferdesc.Usage = D3D11_USAGE_DEFAULT;
    bufferdesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    if (init.computetarget)
        bufferdesc.BindFlags |= D3D11_BIND_UNORDERED_ACCESS;
    bufferdesc.CPUAccessFlags = Dynamic() ? D3D11_CPU_ACCESS_WRITE : 0;
    bufferdesc.MiscFlags = 0;
    bufferdesc.StructureByteStride = 0;

    D3D11_SUBRESOURCE_DATA srdata;
    srdata.pSysMem = init.data;
    srdata.SysMemPitch = 0;
    srdata.SysMemSlicePitch = 0;

    ID3D11Device *device = gContext.device;
    device->CreateBuffer(&bufferdesc, init.data ? &srdata : NULL, &d3dbuff);
    if (d3dbuff == NULL)
        return;

    buffer.data = d3dbuff;
#ifdef LEQ_ANDROID
    if (bufferdesc.BindFlags & D3D11_BIND_UNORDERED_ACCESS)
        NLeq::TestBuffer(d3dbuff, init.name);
#endif

    unsigned int namelen = 0;
    if (init.name)
        namelen = (unsigned int)CSysString::Length(init.name, (unsigned __int64)-1);
    if (namelen > 0)
        d3dbuff->SetPrivateData(WKPDID_D3DDebugObjectName, namelen, init.name);

    D3D11_SHADER_RESOURCE_VIEW_DESC srvdesc;
    srvdesc.Format = (DXGI_FORMAT)kTextureFmt[format];
    srvdesc.ViewDimension = D3D11_SRV_DIMENSION_BUFFER;
    srvdesc.Buffer.FirstElement = 0;
    srvdesc.Buffer.NumElements = numelements;
    device->CreateShaderResourceView(d3dbuff, &srvdesc, &bufferinput.data);
    if (bufferinput.data && namelen > 0)
        bufferinput.data->SetPrivateData(WKPDID_D3DDebugObjectName, namelen, init.name);

    if (init.computetarget) {
        D3D11_UNORDERED_ACCESS_VIEW_DESC uavdesc;
        uavdesc.Format = srvdesc.Format;
        uavdesc.ViewDimension = D3D11_UAV_DIMENSION_BUFFER;
        uavdesc.Buffer.FirstElement = 0;
        uavdesc.Buffer.NumElements = numelements;
        uavdesc.Buffer.Flags = 0;
        device->CreateUnorderedAccessView(d3dbuff, &uavdesc, &bufferoutput.data);
        if (bufferoutput.data && namelen > 0)
            bufferoutput.data->SetPrivateData(WKPDID_D3DDebugObjectName, namelen, init.name);
    }
}
}

namespace NRadEngine {
void CGBuffer::Initialize(const SGByteAddressBufferInit &init, CAllocator &allocator_) {
    LEQ_TO_VK(Initialize_Vk(init, allocator_));
    flags.SetTo(1, init.dynamic);
    flags.SetTo(0x40, init.lifetime == ePersistent);
    flags.SetTo(4, init.gpuwritable || init.computetarget);
    flags.SetTo(8, init.computetarget);

    if (GPUWritable()) {
        RAD_ASSERT_LOG(Dynamic() == false);
    }
    RAD_ASSERT_LOG(init.numelements > 0);

    stride = 4;
    numelements = (unsigned int)init.numelements;
    format = (unsigned char)kInvalidTextureFormat;
    buffertype = eByteAddressBuffer;
    cbslot = 0xff;

    ID3D11Buffer *d3dbuff = NULL;
    const unsigned int size = numelements * 4;

    D3D11_BUFFER_DESC bufferdesc;
    bufferdesc.ByteWidth = size;
    bufferdesc.Usage = Dynamic() ? D3D11_USAGE_DYNAMIC : D3D11_USAGE_IMMUTABLE;
    if (GPUWritable())
        bufferdesc.Usage = D3D11_USAGE_DEFAULT;
    bufferdesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    if (init.computetarget)
        bufferdesc.BindFlags |= D3D11_BIND_UNORDERED_ACCESS;
    bufferdesc.CPUAccessFlags = Dynamic() ? D3D11_CPU_ACCESS_WRITE : 0;
    bufferdesc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS;
    bufferdesc.StructureByteStride = 0;

    D3D11_SUBRESOURCE_DATA srdata;
    srdata.pSysMem = init.data;
    srdata.SysMemPitch = 0;
    srdata.SysMemSlicePitch = 0;

    ID3D11Device *device = gContext.device;
    device->CreateBuffer(&bufferdesc, init.data ? &srdata : NULL, &d3dbuff);
    if (d3dbuff == NULL)
        return;

    buffer.data = d3dbuff;
#ifdef LEQ_ANDROID
    if (bufferdesc.BindFlags & D3D11_BIND_UNORDERED_ACCESS)
        NLeq::TestBuffer(d3dbuff, init.name);
#endif

    unsigned int namelen = 0;
    if (init.name)
        namelen = (unsigned int)CSysString::Length(init.name, (unsigned __int64)-1);
    if (namelen > 0)
        d3dbuff->SetPrivateData(WKPDID_D3DDebugObjectName, namelen, init.name);

    D3D11_SHADER_RESOURCE_VIEW_DESC srvdesc;
    srvdesc.Format = DXGI_FORMAT_R32_TYPELESS;
    srvdesc.ViewDimension = D3D11_SRV_DIMENSION_BUFFEREX;
    srvdesc.BufferEx.FirstElement = 0;
    srvdesc.BufferEx.NumElements = numelements;
    srvdesc.BufferEx.Flags = D3D11_BUFFEREX_SRV_FLAG_RAW;
    device->CreateShaderResourceView(d3dbuff, &srvdesc, &bufferinput.data);
    if (bufferinput.data && namelen > 0)
        bufferinput.data->SetPrivateData(WKPDID_D3DDebugObjectName, namelen, init.name);

    if (init.computetarget) {
        D3D11_UNORDERED_ACCESS_VIEW_DESC uavdesc;
        uavdesc.Format = DXGI_FORMAT_R32_TYPELESS;
        uavdesc.ViewDimension = D3D11_UAV_DIMENSION_BUFFER;
        uavdesc.Buffer.FirstElement = 0;
        uavdesc.Buffer.NumElements = numelements;
        uavdesc.Buffer.Flags = D3D11_BUFFER_UAV_FLAG_RAW;
        device->CreateUnorderedAccessView(d3dbuff, &uavdesc, &bufferoutput.data);
        if (bufferoutput.data && namelen > 0)
            bufferoutput.data->SetPrivateData(WKPDID_D3DDebugObjectName, namelen, init.name);
    }
}
}

namespace NRadEngine {
void CGBuffer::Initialize(const SGConstantBufferInit &init, CAllocator &allocator_) {
    LEQ_TO_VK(Initialize_Vk(init, allocator_));
    flags.SetTo(1, init.dynamic);
    flags.SetTo(0x40, init.lifetime == ePersistent);
    flags.SetTo(4, init.gpuwritable);

    if (GPUWritable()) {
        RAD_ASSERT_LOG(Dynamic() == false);
    }
    RAD_ASSERT_LOG(init.computetarget == false);
    RAD_ASSERT_LOG(init.slot < kMaxCBuffers);

    stride = 16;
    numelements = (unsigned int)((init.size + 15) / 16);
    format = (unsigned char)kInvalidTextureFormat;
    buffertype = eConstantBuffer;
    cbslot = (unsigned char)init.slot;

    const unsigned int size = (unsigned int)Size();
    ID3D11Buffer *d3dbuff = NULL;

    D3D11_BUFFER_DESC bufferdesc;
    bufferdesc.ByteWidth = size;
    bufferdesc.Usage = Dynamic() ? D3D11_USAGE_DYNAMIC : D3D11_USAGE_IMMUTABLE;
    if (GPUWritable())
        bufferdesc.Usage = D3D11_USAGE_DEFAULT;
    bufferdesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    bufferdesc.CPUAccessFlags = Dynamic() ? D3D11_CPU_ACCESS_WRITE : 0;
    bufferdesc.MiscFlags = 0;
    bufferdesc.StructureByteStride = 0;

    D3D11_SUBRESOURCE_DATA srdata;
    srdata.pSysMem = init.data;
    srdata.SysMemPitch = 0;
    srdata.SysMemSlicePitch = 0;

    ID3D11Device *device = gContext.device;
    device->CreateBuffer(&bufferdesc, init.data ? &srdata : NULL, &d3dbuff);
    if (d3dbuff == NULL)
        return;

    buffer.data = d3dbuff;

    unsigned int namelen = 0;
    if (init.name)
        namelen = (unsigned int)CSysString::Length(init.name, (unsigned __int64)-1);
    if (namelen > 0)
        d3dbuff->SetPrivateData(WKPDID_D3DDebugObjectName, namelen, init.name);

    bufferinput = SGBufferInput();
    bufferoutput = SGBufferOutput();
}
}
namespace NRadEngine {
 extern CGSContext gContext;}

namespace NRadEngine { extern CGSContext gContext; }

void NRadEngine::CGBuffer::Initialize(const NRadEngine::SGVertexBufferInit &init, NRadEngine::CAllocator &allocator)
{
    LEQ_TO_VK(Initialize_Vk(init, allocator));
    flags.SetTo(1, init.dynamic);
    flags.SetTo(0x40, init.lifetime == NRadEngine::ePersistent);
    flags.SetTo(4, init.gpuwritable);

    stride = 1;
    numelements = (unsigned int)init.size;
    format = NRadEngine::kInvalidTextureFormat;
    buffertype = NRadEngine::CGBuffer::eVertexBuffer;
    cbslot = 0xff;

    const unsigned int size = (unsigned int)Size();
    ID3D11Buffer *d3dbuff = NULL;

    D3D11_BUFFER_DESC bufferdesc;
    bufferdesc.ByteWidth = size;
    bufferdesc.Usage = Dynamic() ? D3D11_USAGE_DYNAMIC : D3D11_USAGE_IMMUTABLE;
    if (GPUWritable())
        bufferdesc.Usage = D3D11_USAGE_DEFAULT;
    bufferdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
    bufferdesc.CPUAccessFlags = Dynamic() ? D3D11_CPU_ACCESS_WRITE : 0;
    bufferdesc.MiscFlags = 0;
    bufferdesc.StructureByteStride = 0;

    D3D11_SUBRESOURCE_DATA srdata;
    srdata.pSysMem = init.data;
    srdata.SysMemPitch = 0;
    srdata.SysMemSlicePitch = 0;

    const D3D11_SUBRESOURCE_DATA *initdata = init.data ? &srdata : NULL;
    ID3D11Device *device = gContext.device;
    device->CreateBuffer(&bufferdesc, initdata, &d3dbuff);
    if (d3dbuff == NULL)
        return;

    buffer.data = d3dbuff;

    unsigned int namelen = 0;
    if (init.name != NULL)
        namelen = (unsigned int)CSysString::Length(init.name, (unsigned __int64)-1);
    if (namelen > 0)
        d3dbuff->SetPrivateData(WKPDID_D3DDebugObjectName, namelen, init.name);

    bufferinput.data = NULL;
    bufferoutput.data = NULL;
}

void NRadEngine::CGBuffer::Initialize(const NRadEngine::SGIndexBufferInit & init, NRadEngine::CAllocator & allocator)
{
    LEQ_TO_VK(Initialize_Vk(init, allocator));
    flags.SetTo(1, init.dynamic);
    flags.SetTo(0x40, init.lifetime == ePersistent);
    flags.SetTo(4, init.gpuwritable);

    if (GPUWritable()) {
        RAD_ASSERT_LOG(!Dynamic());
        RAD_ASSERT_LOG(!init.computetarget);
    }

    stride = (init.ibtype == eIB_U16) ? 2 : 4;
    numelements = (unsigned int)init.numelements;
    format = (unsigned char)kInvalidTextureFormat;
    buffertype = eIndexBuffer;
    cbslot = 0xff;

    const unsigned int size = (unsigned int)Size();
    ID3D11Buffer * d3dbuff = NULL;

    D3D11_BUFFER_DESC bufferdesc;
    bufferdesc.ByteWidth = size;
    bufferdesc.Usage = Dynamic() ? D3D11_USAGE_DYNAMIC : D3D11_USAGE_IMMUTABLE;
    if (GPUWritable())
        bufferdesc.Usage = D3D11_USAGE_DEFAULT;
    bufferdesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
    bufferdesc.CPUAccessFlags = Dynamic() ? D3D11_CPU_ACCESS_WRITE : 0;
    bufferdesc.MiscFlags = 0;
    bufferdesc.StructureByteStride = 0;

    D3D11_SUBRESOURCE_DATA srdata;
    srdata.pSysMem = init.data;
    srdata.SysMemPitch = 0;
    srdata.SysMemSlicePitch = 0;

    const D3D11_SUBRESOURCE_DATA *initdata = init.data ? &srdata : NULL;
    ID3D11Device * device = gContext.device;
    device->CreateBuffer(&bufferdesc, initdata, &d3dbuff);

    if (d3dbuff) {
        buffer.data = d3dbuff;

        unsigned int namelen = 0;
        if (init.name)
            namelen = (unsigned int)CSysString::Length(init.name, (unsigned __int64)-1);
        if (namelen)
            d3dbuff->SetPrivateData(WKPDID_D3DDebugObjectName, namelen, init.name);

        bufferinput.data = 0;
        bufferoutput.data = 0;
    }
}

namespace NRadEngine {
void CGBuffer::Shutdown()
{
    LEQ_TO_VK(Shutdown_Vk());
    CleanupResources();
    numelements = 0;
    stride = 0;
    format = 0x43;
    buffertype = eInvalidBufferType;
    flags = CFlagsT<unsigned char, 1>(0);
}
}

namespace NRadEngine {
void CGBuffer::ConstantBufferBind(SGThreadContext& tc,unsigned flags) const {
    LEQ_TO_VK(ConstantBufferBind_Vk(tc, flags));
    if(!buffer.data) return;
    ID3D11DeviceContext* context=tc.data;
    ID3D11Buffer* cbuffers[]={buffer.data};
    if((flags&1) && buffer.data!=tc.vscbuffers[cbslot]) {
#ifdef LEQ_ANDROID
        if (::NLeq::Inventory()) ::NLeq::DrawBind(context, "cgbuffer_win7.cpp:CGBuffer::ConstantBufferBind", "VS", cbslot,1,cbuffers);
#endif
        context->VSSetConstantBuffers(cbslot,1,cbuffers);
        tc.vscbuffers[cbslot]=buffer.data;
    }
#ifdef LEQ_ANDROID
    if (flags&2 && ::NLeq::Inventory()) ::NLeq::DrawBind(context, "cgbuffer_win7.cpp:CGBuffer::ConstantBufferBind", "HS", cbslot,1,cbuffers);
#endif
    if(flags&2) context->HSSetConstantBuffers(cbslot,1,cbuffers);
#ifdef LEQ_ANDROID
    if (flags&4 && ::NLeq::Inventory()) ::NLeq::DrawBind(context, "cgbuffer_win7.cpp:CGBuffer::ConstantBufferBind", "DS", cbslot,1,cbuffers);
#endif
    if(flags&4) context->DSSetConstantBuffers(cbslot,1,cbuffers);
#ifdef LEQ_ANDROID
    if (flags&8 && ::NLeq::Inventory()) ::NLeq::DrawBind(context, "cgbuffer_win7.cpp:CGBuffer::ConstantBufferBind", "GS", cbslot,1,cbuffers);
#endif
    if(flags&8) context->GSSetConstantBuffers(cbslot,1,cbuffers);
    if((flags&16) && buffer.data!=tc.pscbuffers[cbslot]) {
#ifdef LEQ_ANDROID
        if (::NLeq::Inventory()) ::NLeq::DrawBind(context, "cgbuffer_win7.cpp:CGBuffer::ConstantBufferBind", "PS", cbslot,1,cbuffers);
#endif
        context->PSSetConstantBuffers(cbslot,1,cbuffers);
        tc.pscbuffers[cbslot]=buffer.data;
    }
#ifdef LEQ_ANDROID
    if (flags&32 && ::NLeq::Inventory()) ::NLeq::DrawBind(context, "cgbuffer_win7.cpp:CGBuffer::ConstantBufferBind", "CS", cbslot,1,cbuffers);
#endif
    if(flags&32) context->CSSetConstantBuffers(cbslot,1,cbuffers);
}
}

namespace NRadEngine {
void CGBuffer::ConstantBufferBind(CGSComputeContext &context) const {
    LEQ_TO_VK(ConstantBufferBind_Vk(context));
    if (buffer.data) {
        ID3D11Buffer *cbuffers[1] = {buffer.data};
#ifdef LEQ_ANDROID
        if (::NLeq::Inventory()) ::NLeq::DrawBind(context.data, "cgbuffer_win7.cpp:CGBuffer::ConstantBufferBind", "CS", cbslot, 1, cbuffers);
#endif
        context.data->CSSetConstantBuffers(cbslot, 1, cbuffers);
    }
}
}
namespace NRadEngine {

SGBufferInput CGBuffer::CreateSubView(unsigned __int64 firstelement, unsigned __int64 count) const {
    LEQ_TO_VK(CreateSubView_Vk(firstelement, count));
    RAD_ASSERT_LOG(IsValid());
    RAD_ASSERT_LOG(firstelement < NumElements());
    RAD_ASSERT_LOG(firstelement + count <= NumElements());
    RAD_ASSERT_LOG(buffertype == eStructuredBuffer);

    ID3D11ShaderResourceView *d3dview = NULL;
    D3D11_SHADER_RESOURCE_VIEW_DESC srvdesc;
    srvdesc.Format = DXGI_FORMAT_UNKNOWN;
    srvdesc.ViewDimension = D3D11_SRV_DIMENSION_BUFFER;
    srvdesc.Buffer.FirstElement = (unsigned int)firstelement;
    srvdesc.Buffer.NumElements = (unsigned int)count;
#ifdef LEQ_ANDROID
    if (firstelement % LeqViewStep(Stride())) {  // the GPU would read from the wrong place without any error
        static int left = 20;
        if (left > 0 && left--)
            NLeq::Log("PROBLEM: view of a buffer at element %llu, stride %u: not at a multiple of 64 bytes", (unsigned long long)firstelement, (unsigned)Stride());
    }
#endif
    gContext.device->CreateShaderResourceView(buffer.data, &srvdesc, &d3dview);

    SGBufferInput input;
    input.data = d3dview;
    return input;
}
}

namespace NRadEngine {
void* CGBuffer::Map() {
    LEQ_TO_VK(Map_Vk());
    D3D11_MAPPED_SUBRESOURCE mapped;
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory()) ::NLeq::DrawMap(CGS::MainThreadContextNoLock().data, buffer.data);
#endif
    CGS::MainThreadContextNoLock().data->Map(buffer.data, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
    return mapped.pData;
}
}

namespace NRadEngine {
void CGBuffer::Unmap()
{
    LEQ_TO_VK(Unmap_Vk());
    CGS::MainThreadContext().data->Unmap(buffer.data, 0);
}
}
namespace NRadEngine {
SGVertexBuffer CGBuffer::VertexBuffer() const
{
    LEQ_TO_VK(VertexBuffer_Vk());
    SGVertexBuffer result;
    result.data = buffer.data;
    return result;
}
}
namespace NRadEngine {
SGIndexBuffer CGBuffer::IndexBuffer() const
{
    LEQ_TO_VK(IndexBuffer_Vk());
    SGIndexBuffer result;
    result.data = buffer.data;
    return result;
}
}
