#ifndef RAD_ASSERT_LOG
#define RAD_ASSERT_LOG(cond) do { do { } while (0); } while (0)
#endif
#include "gs/leq_backend.h"
#ifdef LEQ_VK
#include "../../../../port/vk/leq_vk_objects.h"
#define LEQ_RELEASE(view) NLeqVk::Release((NLeqVk::SView *)(view))
#elif defined(LEQ_BOTH)
namespace NLeqVk {
struct SView;
void Release(SView *);  // leq_vk_objects.h, which needs the Vulkan headers
}
#define LEQ_RELEASE(view) (LeqVulkan() ? NLeqVk::Release((NLeqVk::SView *)(view)) : (void)(view)->Release())
#else
#define LEQ_RELEASE(view) (view)->Release()
#endif
#include "essentials/safecast.h"
#include "essentials/cmemorycontext.h"
#include "gs/data/cgtextureresourcedata.h"
#include "gs/cgtextureresource.h"
#include "gs/gstextypes_win_xb1.h"
#include "essentials/cmemory.h"
#include "error/errormacros.h"
#include "gs/cgtexturecache.h"
#include "io/cmemstream.h"
#include "resource/cresource.h"
#include <d3d11.h>
#ifdef LEQ_ANDROID
#include <atomic>
#include <mutex>
#include <vector>
#endif

namespace NRadEngine {
static void CopyDDSHeader(char *gpuaddr, const DDSSurface &surf, const DDSHeaderDXT10 &hdr10)
{
    unsigned int magic = 0x20534444;
    CMemory::Copy(gpuaddr, &magic, 4);
    CMemory::Copy(gpuaddr + 4, &surf, 0x7c);
    CMemory::Copy(gpuaddr + 0x80, &hdr10, 0x14);
}
}

namespace NRadEngine {
void FillDDSHeader(DDSSurface &surf, DDSHeaderDXT10 &hdr10, unsigned int pitchorlinearsize, unsigned int mipcount, unsigned int width, unsigned int height,
                   unsigned int arraysize, unsigned int srgb_or_tilemode, unsigned int cubemap, unsigned int format)
{
    CMemory::Fill(&surf, 0, sizeof(surf));
    surf.size = sizeof(surf);
    surf.width = width;
    surf.height = height;
    surf.depth = 1;
    surf.mipcount = mipcount;
    surf.flags = 0;
    surf.flags |= 0x1;
    surf.flags |= 0x4;
    surf.flags |= 0x2;
    surf.flags |= 0x1000;
    surf.flags |= 0x20000;
    surf.flags |= 0x80000;
    surf.caps.caps = 0x401008;
    surf.pitchorsize = pitchorlinearsize;
    surf.pixelfmt.size = 0x20;
    surf.pixelfmt.flags = 4;
    surf.pixelfmt.fourcc = 0x30315844;
    hdr10.resourcedimension = 3;
    hdr10.miscflag = cubemap ? 4 : 0;
    hdr10.arraysize = cubemap ? 1 : arraysize;
    hdr10.reserved = 0;
    hdr10.dxgiformat = format;
}
}

namespace NRadEngine {
void CGTextureResource::Cleanup(unsigned int cleanupdescriptor)
{
    if (gpuaddr && gpuaddr != gpuresdata && !data->streamingdisabled) {
        CMemoryContext::Texture().Free(gpuaddr);
        gpuaddr = 0;
    }
    if (texture.texture.data) {
        if (texture.texture.data) {
            LEQ_RELEASE(texture.texture.data);
            texture.texture.data = 0;
        }
        memsize = 0;
    }
}
}

namespace NRadEngine {
int CreateDeviceResource(SDeviceTextureReplaceDesc *desc);
}

namespace NRadEngine {
static unsigned __int64 DDSHeaderSize() { return sizeof(unsigned int) + sizeof(STextureHeader); }

unsigned int CGTextureResource::EvictMipmaps(CGSComputeContext &, CGTextureResource *resource, unsigned __int64 desiredmipcount, unsigned __int64 remainingsize, unsigned __int64 width,
                                             unsigned __int64 height, unsigned __int64 pitchorlinearsize, SDeviceTextureReplaceDesc *desc, volatile unsigned __int64 *label)
{
    RAD_ASSERT_LOG(resource != nullptr);
    RAD_ASSERT_LOG(resource->gpuaddr != nullptr || desiredmipcount == 8);
    const unsigned __int64 totalsize = DDSHeaderSize() + remainingsize;
    const CGTextureResourceData &data = resource->Data();
    char *newmem = nullptr;
    if (desiredmipcount > 8) {
        char *oldmem = resource->gpuaddr;
        newmem = (char *)CMemoryContext::Texture().Alloc(totalsize);
        if (newmem == nullptr)
            return 0;
        const unsigned __int64 oldsize = resource->memsize;
        CMemory::Copy(newmem, oldmem + (oldsize - totalsize), totalsize);
    } else {
        RAD_ASSERT_LOG(desiredmipcount == 8);
        RAD_ASSERT_LOG(resource->gpuresdata != nullptr);
        newmem = resource->gpuresdata;
    }

    desc->gpuaddr = newmem;
    desc->name = resource->Name();
    desc->memsize = uint32_(totalsize);
    desc->width = uint32_(width);
    desc->height = uint32_(height);
    desc->mipcount = uint32_(desiredmipcount);
    desc->createasarray = (unsigned short)data.createasarray;
    desc->volumetexture = (unsigned short)data.volume;
    FillDDSHeader(desc->hdr.hdr, desc->hdr.hdr10, (unsigned int)pitchorlinearsize, (unsigned int)desiredmipcount, (unsigned int)width, (unsigned int)height,
                  data.arraysize, data.srgb_or_tilemode, data.cubemap, data.format);
    CopyDDSHeader(desc->gpuaddr, desc->hdr.hdr, desc->hdr.hdr10);
    RAD_RETURN_ON_ERROR(CreateDeviceResource(desc));
    if (label)
        *label = 1;
    return 1;
}
}

namespace NRadEngine {
unsigned int CGTextureResource::BeginMipLoad(CGSComputeContext &, const CGTextureResource *__restrict resource, unsigned __int64 totalsz, unsigned __int64 width, unsigned __int64 height,
                                             unsigned __int64 mipcount, unsigned __int64 pitchorlinearsize, SDeviceTextureReplaceDesc *__restrict desc, volatile unsigned __int64 *label)
{
    RAD_ASSERT_LOG(resource != nullptr);
    RAD_ASSERT_LOG(resource->gpuresdata != nullptr);
    RAD_ASSERT_LOG(desc != nullptr);
    totalsz += DDSHeaderSize();
    char *newmem = (char *)CMemoryContext::Texture().Alloc(totalsz);
    if (newmem == nullptr)
        return 0;

    const char *resdata = resource->gpuresdata;
    const unsigned __int64 ressize = resource->gpuresourcedatasize;
    CMemory::Copy(newmem + (totalsz - ressize), resdata, ressize);
    newmem += DDSHeaderSize();

    const CGTextureResourceData &data = resource->Data();
    desc->native = SGTextureData();
    desc->gpuaddr = newmem;
    desc->name = resource->Name();
    desc->memsize = uint32_(totalsz);
    desc->width = uint32_(width);
    desc->height = uint32_(height);
    desc->mipcount = uint32_(mipcount);
    desc->createasarray = (unsigned short)data.createasarray;
    desc->volumetexture = (unsigned short)data.volume;
    FillDDSHeader(desc->hdr.hdr, desc->hdr.hdr10, (unsigned int)pitchorlinearsize, (unsigned int)mipcount, (unsigned int)width, (unsigned int)height,
                  data.arraysize, data.srgb_or_tilemode, data.cubemap, data.format);
    *label = 1;
    return 1;
}
}
namespace NRadEngine {

int CGTextureResource::FinalizeMipLoad(SDeviceTextureReplaceDesc *desc)
{
    desc->gpuaddr -= 0x94;
    CopyDDSHeader(desc->gpuaddr, desc->hdr.hdr, desc->hdr.hdr10);
    return CreateDeviceResource(desc);
}
}

namespace NRadEngine {
void CGTextureResource::CleanupCanceledLoad(SDeviceTextureReplaceDesc *desc)
{
    if (desc->gpuaddr && desc->mipcount > 8)
        CMemoryContext::Texture().Free(desc->gpuaddr);
    if (desc->native.texture.data) {
        LEQ_RELEASE(desc->native.texture.data);
        desc->native.texture.data = 0;
    }
}
}

#ifdef LEQ_ANDROID
// RenderOverlapTask replaces streamed textures while the main thread binds them in SubmitToGPU. Releasing the old view at once
// leaves the main thread with a dead pointer now and then (crash in vkUpdateDescriptorSets; within ten changes of
// the texture heap size). The old views live until CEngine::Render has both threads together again.
namespace NRadEngine {
static std::mutex replacedlock;
static std::vector<ID3D11ShaderResourceView *> replacedviews;
void ReleaseReplacedTextures()
{
    std::vector<ID3D11ShaderResourceView *> views;
    {
        std::lock_guard<std::mutex> lock(replacedlock);
        views.swap(replacedviews);
    }
    for (ID3D11ShaderResourceView *view : views)
        LEQ_RELEASE(view);
}
}
#endif
namespace NRadEngine {
void CGTextureResource::ReplaceDeviceTexture(const SDeviceTextureReplaceDesc* d)
{
#ifdef LEQ_ANDROID
    if (gpuaddr && gpuaddr != gpuresdata && !data->streamingdisabled) {
        CMemoryContext::Texture().Free(gpuaddr);
        gpuaddr = 0;
    }
    if (texture.texture.data) {
        std::lock_guard<std::mutex> lock(replacedlock);
        replacedviews.push_back(texture.texture.data);
    }
    std::atomic_thread_fence(std::memory_order_release);  // the new view is complete before the main thread can see its address
#else
    Cleanup(0);
#endif
    gpuaddr = d->gpuaddr;
    name = d->name;
    memsize = uint32_(d->memsize);
    curmipcount = d->mipcount;
    curwidth = d->width;
    curheight = d->height;
    texture = d->native;
    if (!forcekeeptexeldata && gpuaddr && gpuaddr != gpuresdata && !data->streamingdisabled) {
        CMemoryContext::Texture().Free(gpuaddr);
        gpuaddr = nullptr;
    }
}
}

namespace NRadEngine {
void CGTextureResource::Reset() {
    Cleanup(1);
}
}

namespace NRadEngine {
int CGTextureResource::Load(SResourceLoadContext &context)
{
    if (!texture.IsNull())
        return 0;

    char *resdata = nullptr;
    RAD_CHECK_RETURN(context.data[0].Attach(resdata, sizeof(CGTextureResourceData)));
    data = (CGTextureResourceData *)resdata;

    unsigned int width, height, mipcount, resmemsize, pitchorlinearsize, padding;
    RAD_CHECK_RETURN(context.data[0].Read(sizeof(width), (char *)&width, 1));
    RAD_CHECK_RETURN(context.data[0].Read(sizeof(height), (char *)&height, 1));
    RAD_CHECK_RETURN(context.data[0].Read(sizeof(mipcount), (char *)&mipcount, 1));
    RAD_CHECK_RETURN(context.data[0].Read(sizeof(resmemsize), (char *)&resmemsize, 1));
    RAD_CHECK_RETURN(context.data[0].Read(sizeof(pitchorlinearsize), (char *)&pitchorlinearsize, 1));
    RAD_CHECK_RETURN(context.data[0].Read(sizeof(padding), (char *)&padding, 1));
    RAD_CHECK_RETURN(context.data[0].Read(sizeof(tadd), (char *)&tadd, 1));
    RAD_CHECK_RETURN(context.data[0].Read(sizeof(tmul), (char *)&tmul, 1));

    blockcompressed = (data->format >= 70 && data->format <= 84) || (data->format >= 94 && data->format <= 99);

    SDeviceTextureReplaceDesc desc;
    desc.name = name;
    desc.memsize = resmemsize;
    desc.width = width;
    desc.height = height;
    desc.mipcount = mipcount;
    desc.createasarray = (unsigned short)data->createasarray;
    desc.volumetexture = (unsigned short)data->volume;
    FillDDSHeader(desc.hdr.hdr, desc.hdr.hdr10, pitchorlinearsize, mipcount, width, height, data->arraysize, data->srgb_or_tilemode, data->cubemap, data->format);

    const unsigned int streamable = data->streamingdisabled == 0;
    if (streamable) {
        RAD_CHECK_RETURN(context.data[0].Attach(gpuresdata, desc.memsize));
        desc.gpuaddr = gpuresdata;
        gpuresourcedatasize = uint32_(desc.memsize);
    } else {
        CStream &gpustream = context.data[1];
        RAD_CHECK_RETURN(gpustream.Attach(desc.gpuaddr, desc.memsize));
    }
    flags.SetTo(2, data->streamingdisabled == 0);

    if (streamable && !CGTextureCache::TextureStreamingEnabled()) {
        gpuaddr = desc.gpuaddr;
        memsize = uint32_(desc.memsize);
        curmipcount = desc.mipcount;
        curwidth = desc.width;
        curheight = desc.height;
        if (CGTextureCache::TextureStreamingCritical()) {
            RAD_CHECK_RETURN(ForceLoadAllMips(this));
        } else {
            OutputError(ForceLoadAllMips(this), NWriteLog::eError);
        }
        if (gpuaddr != gpuresdata) {
            CMemoryContext::Texture().Free(gpuaddr);
            gpuaddr = nullptr;
            DisableStreaming();
        }
        return 0;
    }

    ComputeMipClampOffset();
    RAD_CHECK_RETURN(CreateDeviceResource(&desc));
    ReplaceDeviceTexture(&desc);
    return 0;
}
}
#include "engine/libs/essentials/cglobal.h"
namespace NRadEngine { class CGTextureCache; }
namespace NRadEngine {
CGTextureCache *StandIn_cgtextureresource_win() { return CGlobal<CGTextureCache, 0>::Instance(); }
}
