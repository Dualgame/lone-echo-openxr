#ifndef RAD_ASSERT_LOG
#define RAD_ASSERT_LOG(cond) do { do { } while (0); } while (0)
#endif
#include "engine/libs/gs/cgsystemsurface.h"
#include "gs/cgsystemsurface.h"
#include "error/cerrordb.h"
#include "gs/cgsurfacemanager.h"
#include "numerics/cmath.h"
#include "gs/gstypes.h"
#include "engine/libs/gs/cgsurfacemanager.h"
#include "engine/libs/gs/cgrawinterface.h"
#include "engine/libs/gs/cgtables_win7.h"
#include "engine/libs/gs/cgresourcetracker.h"

#ifndef LEQ_ANDROID
#include "directxtex.h"
#endif
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/utils.h"
#include "engine/libs/gs/gstypes_win7.h"
#include "engine/libs/essentials/cstream.h"
#include "engine/libs/gs/cgrendertarget.h"
#include "engine/libs/essentials/csymbol64.h"

#define SURFACE_CHECK()                     \
        if (err != 0)                       \
            success = 0;                    \
        if (err != 0)                       \
            ProxyHandleError(err);          \
        if (!success) {                     \
            Unlock();                       \
            return 0;                       \
        }
#define SURFACE_WRITE(size, src) do { err = stream.Write((size), reinterpret_cast<const char *>(src)); SURFACE_CHECK() } while (0)
#define EXR_WRITE(size, src) do { err = stream.Write((size), reinterpret_cast<const char *>(src)); fileoffset += (size); SURFACE_CHECK() } while (0)

NRadEngine::CGSystemSurface::CGSystemSurface() { width = 0; height = 0; pitch = 0; format = (::NRadEngine::ETextureFormat)67; tileformat = (::NRadEngine::ETileMode)2; }

namespace NRadEngine {
CGSystemSurface::~CGSystemSurface() {}
}

namespace NRadEngine {
int CGSystemSurface::Initialize(unsigned __int64 width_, unsigned __int64 height_, ETextureFormat format_, ETileMode tileformat_, const char *name) {
    RAD_RETURN_ON_ERROR(Destroy());
    width = CMath::Max((unsigned int)width_, 1u);
    height = CMath::Max((unsigned int)height_, 1u);
    pitch = 0;

    format = format_;

    tileformat = tileformat_;

    texture = CGSurfaceManager::CreateReadbackTexture2D(width, height, pitch, format, tileformat, name);

    if (texture.IsNull()) {
        return AddErrorImpl(CBasicErr(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgsystemsurface.cpp", 76, RAD_SYM("GS: Failed creating COM interface")));
    }

    return 0;
}
}

namespace NRadEngine {
int CGSystemSurface::Destroy() {
    CGSurfaceManager::DestroyReadbackTexture(texture);
    width = 0;
    height = 0;
    pitch = 0;
    format = (ETextureFormat)67;
    tileformat = (ETileMode)2;
    return 0;
}
void CGSystemSurface::Copy(SGThreadContext &context, CGRenderTarget *target) {
    if (!target || texture.IsNull()) return;
    if (!target->ResolveTarget().IsNull()) Copy(context, target->ResolveTarget());
    else if (!target->RenderTarget().IsNull()) Copy(context, target->RenderTarget());
}
}

namespace NRadEngine {
void CGSystemSurface::Copy(SGThreadContext &context, const SGRenderTarget &target) {
    if (target.IsNull() || texture.IsNull())
        return;
    CGRawInterface::CopyToReadbackTexture(context, texture, target);
}
}

namespace NRadEngine {
unsigned int CGSystemSurface::SaveBitmap(CStream &stream) {
    unsigned int success = 1;
    if (!Valid())
        return 0;
    const char *data = static_cast<const char *>(Lock());
    int err;
    unsigned int headersize = 40;
    headersize += 16;
    const unsigned int imgwidth = (unsigned int)Width();
    const unsigned int imgheight = (unsigned int)Height();
    const unsigned short planes = 1;
    const unsigned short bitcount = 32;
    unsigned int compression = 0;
    compression = 3;
    const unsigned int imgsize = imgwidth * imgheight * 4;
    const unsigned int xpelspermeter = 2835;
    const unsigned int ypelspermeter = 2835;
    const unsigned int colorsused = 0;
    const unsigned int colorsimportant = 0;
    const unsigned int fileheadersize = 14;
    const unsigned int dataoffset = headersize + fileheadersize;
    const unsigned int filesize = dataoffset + imgsize;
    unsigned int temp32;
    unsigned short temp16;
    SURFACE_WRITE(2, "BM");
    temp32 = BFlip_(filesize);
    SURFACE_WRITE(4, &temp32);
    temp32 = BFlip_(0u);
    SURFACE_WRITE(4, &temp32);
    temp32 = BFlip_(dataoffset);
    SURFACE_WRITE(4, &temp32);
    temp32 = BFlip_(headersize);
    SURFACE_WRITE(4, &temp32);
    temp32 = BFlip_(imgwidth);
    SURFACE_WRITE(4, &temp32);
    temp32 = BFlip_(imgheight);
    SURFACE_WRITE(4, &temp32);
    temp16 = BFlip_(planes);
    SURFACE_WRITE(2, &temp16);
    temp16 = BFlip_(bitcount);
    SURFACE_WRITE(2, &temp16);
    temp32 = BFlip_(compression);
    SURFACE_WRITE(4, &temp32);
    temp32 = BFlip_(imgsize);
    SURFACE_WRITE(4, &temp32);
    temp32 = BFlip_(xpelspermeter);
    SURFACE_WRITE(4, &temp32);
    temp32 = BFlip_(ypelspermeter);
    SURFACE_WRITE(4, &temp32);
    temp32 = BFlip_(colorsused);
    SURFACE_WRITE(4, &temp32);
    temp32 = BFlip_(colorsimportant);
    SURFACE_WRITE(4, &temp32);
    unsigned int redmask;
    unsigned int greenmask;
    unsigned int bluemask;
    unsigned int alphamask;
    switch (format) {
    case eR8G8B8A8eSRGB:
        redmask = 0xff;
        greenmask = 0xff00;
        bluemask = 0xff0000;
        alphamask = 0xff000000;
        break;
    default:
        redmask = 0xff;
        greenmask = 0xff00;
        bluemask = 0xff0000;
        alphamask = 0xff000000;
        break;
    }
    temp32 = BFlip_(redmask);
    SURFACE_WRITE(4, &temp32);
    temp32 = BFlip_(greenmask);
    SURFACE_WRITE(4, &temp32);
    temp32 = BFlip_(bluemask);
    SURFACE_WRITE(4, &temp32);
    temp32 = BFlip_(alphamask);
    SURFACE_WRITE(4, &temp32);
    switch (format) {
    case eB8G8R8A8eUNORM:
    case eB8G8R8A8eSRGB:
        for (unsigned __int64 y = 0; y < height; ++y) {
            const char *src = data + (height - y - 1) * pitch;
            SURFACE_WRITE(pitch, src);
        }
        break;
    case eR8G8B8A8eSRGB:
        for (unsigned __int64 y = 0; y < height; ++y) {
            const char *src = data + (height - y - 1) * pitch;
            SURFACE_WRITE(pitch, src);
        }
        break;
    default:
        success = 0;
        break;
    }
    Unlock();
    return success;
}
}

namespace NRadEngine {
unsigned int CGSystemSurface::SaveTga(CStream &stream) {
    unsigned int success = 1;
    if (!Valid())
        return 0;
    const char *data = static_cast<const char *>(Lock());
    int err;
    const unsigned char imgtype = 2;
    const unsigned short imgwidth = (unsigned short)Width();
    const unsigned short imgheight = (unsigned short)Height();
    const unsigned char imgbits = 32;
    unsigned char temp8;
    unsigned short temp16;
    temp8 = 0;
    SURFACE_WRITE(1, &temp8);
    temp8 = 0;
    SURFACE_WRITE(1, &temp8);
    temp8 = imgtype;
    SURFACE_WRITE(1, &temp8);
    temp16 = BFlip_((unsigned short)0);
    SURFACE_WRITE(2, &temp16);
    temp16 = BFlip_((unsigned short)0);
    SURFACE_WRITE(2, &temp16);
    temp8 = 32;
    SURFACE_WRITE(1, &temp8);
    temp16 = BFlip_((unsigned short)0);
    SURFACE_WRITE(2, &temp16);
    temp16 = BFlip_((unsigned short)0);
    SURFACE_WRITE(2, &temp16);
    temp16 = BFlip_(imgwidth);
    SURFACE_WRITE(2, &temp16);
    temp16 = BFlip_(imgheight);
    SURFACE_WRITE(2, &temp16);
    temp8 = imgbits;
    SURFACE_WRITE(1, &temp8);
    temp8 = 0;
    SURFACE_WRITE(1, &temp8);
    switch (format) {
    case eB8G8R8A8eUNORM:
    case eB8G8R8A8eSRGB:
        for (unsigned __int64 y = 0; y < height; ++y) {
            const char *src = data + (height - y - 1) * pitch;
            SURFACE_WRITE(pitch, src);
        }
        break;
    case eR8G8B8A8eSRGB: {
        char *cb = new char[pitch];
        for (unsigned __int64 y = 0; y < height; ++y) {
            const char *src = data + (height - y - 1) * pitch;
            for (unsigned __int64 x = 0; x < pitch; x += 4) {
                cb[x] = src[x + 2];
                cb[x + 1] = src[x + 1];
                cb[x + 2] = src[x];
                cb[x + 3] = src[x + 3];
            }
            SURFACE_WRITE(pitch, cb);
        }
        delete[] cb;
        break;
    }
    default:
        success = 0;
        break;
    }
    Unlock();
    return success;
}
}

namespace NRadEngine {
unsigned int CGSystemSurface::SaveRaw(CStream &stream) {
    unsigned int success = 1;
    if (Valid()) {
        unsigned __int64 pixelsize = 0;
        switch (format) {
        case eR32G32B32A32eFLOAT:
            pixelsize = 16;
            break;
        case eR16G16B16A16eFLOAT:
            pixelsize = 8;
            break;
        case eB8G8R8A8eUNORM:
        case eB8G8R8A8eSRGB:
            pixelsize = 4;
            break;
        case eR8G8B8A8eUNORM:
        case eR8G8B8A8eSRGB:
            pixelsize = 4;
            break;
        case eD24eS8eUNORM:
            pixelsize = 4;
            break;
        case eR10G10B10A2eUNORM:
            pixelsize = 4;
            break;
        case eR8eUNORM:
            pixelsize = 1;
            break;
        case eR16G16eFLOAT:
            pixelsize = 4;
            break;
        case eR11G11B10eFLOAT:
            pixelsize = 4;
            break;
        default:
            return 0;
        }
        RAD_ASSERT_LOG(pixelsize != 0);
        const char *data = static_cast<const char *>(Lock());
        for (unsigned __int64 y = 0; success && y < height; ++y) {
            int err = stream.Write(width * pixelsize, data + pitch * y);
            success = success && err == 0;
            if (err != 0)
                ProxyHandleError(err);
        }
        Unlock();
    }
    return success;
}
}

namespace NRadEngine {
unsigned int CGSystemSurface::SaveExr(CStream &stream) {
    unsigned int success = 1;
    if (!Valid())
        return 0;
    const char *data = static_cast<const char *>(Lock());
    int err;
    unsigned int fileoffset = 0;
    unsigned int pixelsize = 0;
    switch (format) {
    case eR16G16B16A16eFLOAT:
        pixelsize = 8;
        break;
    case eB8G8R8A8eUNORM:
    case eB8G8R8A8eSRGB:
        pixelsize = 4;
        break;
    case eR8G8B8A8eUNORM:
    case eR8G8B8A8eSRGB:
        pixelsize = 4;
        break;
    case eD24eS8eUNORM:
        pixelsize = 4;
        break;
    case eR10G10B10A2eUNORM:
        pixelsize = 4;
        break;
    case eR8eUNORM:
        pixelsize = 1;
        break;
    case eR16G16eFLOAT:
        pixelsize = 4;
        break;
    case eR11G11B10eFLOAT:
        pixelsize = 4;
        break;
    default:
        return 0;
    }
    unsigned int temp32;
    unsigned char temp8;
    float tempreal;
    temp32 = BFlip_(20000630u);
    EXR_WRITE(4, &temp32);
    temp32 = BFlip_(2u);
    EXR_WRITE(4, &temp32);
    EXR_WRITE(sizeof("channels"), "channels");
    EXR_WRITE(sizeof("chlist"), "chlist");
    const unsigned int numchannels = 4;
    const unsigned int channelsize = 18;
    const unsigned int chlistsize = numchannels * channelsize + 1;
    temp32 = BFlip_(chlistsize);
    EXR_WRITE(4, &temp32);
    const char *channels[numchannels] = {"A", "B", "G", "R"};
    for (unsigned int c = 0; c < numchannels; ++c) {
        EXR_WRITE(2, channels[c]);
        temp32 = BFlip_(1u);
        EXR_WRITE(4, &temp32);
        temp32 = BFlip_(0u);
        EXR_WRITE(4, &temp32);
        temp32 = BFlip_(1u);
        EXR_WRITE(4, &temp32);
        temp32 = BFlip_(1u);
        EXR_WRITE(4, &temp32);
    }
    temp8 = 0;
    EXR_WRITE(1, &temp8);
    EXR_WRITE(sizeof("compression"), "compression");
    EXR_WRITE(sizeof("compression"), "compression");
    temp32 = BFlip_(1u);
    EXR_WRITE(4, &temp32);
    temp8 = 0;
    EXR_WRITE(1, &temp8);
    const unsigned int imgwidth = (unsigned int)Width();
    const unsigned int imgheight = (unsigned int)Height();
    EXR_WRITE(sizeof("dataWindow"), "dataWindow");
    EXR_WRITE(sizeof("box2i"), "box2i");
    temp32 = BFlip_(16u);
    EXR_WRITE(4, &temp32);
    temp32 = BFlip_(0u);
    EXR_WRITE(4, &temp32);
    temp32 = BFlip_(0u);
    EXR_WRITE(4, &temp32);
    temp32 = BFlip_(imgwidth - 1);
    EXR_WRITE(4, &temp32);
    temp32 = BFlip_(imgheight - 1);
    EXR_WRITE(4, &temp32);
    EXR_WRITE(sizeof("displayWindow"), "displayWindow");
    EXR_WRITE(sizeof("box2i"), "box2i");
    temp32 = BFlip_(16u);
    EXR_WRITE(4, &temp32);
    temp32 = BFlip_(0u);
    EXR_WRITE(4, &temp32);
    temp32 = BFlip_(0u);
    EXR_WRITE(4, &temp32);
    temp32 = BFlip_(imgwidth - 1);
    EXR_WRITE(4, &temp32);
    temp32 = BFlip_(imgheight - 1);
    EXR_WRITE(4, &temp32);
    EXR_WRITE(sizeof("lineOrder"), "lineOrder");
    EXR_WRITE(sizeof("lineOrder"), "lineOrder");
    temp32 = BFlip_(1u);
    EXR_WRITE(4, &temp32);
    temp8 = 0;
    EXR_WRITE(1, &temp8);
    EXR_WRITE(sizeof("pixelAspectRatio"), "pixelAspectRatio");
    EXR_WRITE(sizeof("float"), "float");
    temp32 = BFlip_(4u);
    EXR_WRITE(4, &temp32);
    tempreal = BFlip_(1.0f);
    EXR_WRITE(4, &tempreal);
    EXR_WRITE(sizeof("screenWindowCenter"), "screenWindowCenter");
    EXR_WRITE(sizeof("v2f"), "v2f");
    temp32 = BFlip_(8u);
    EXR_WRITE(4, &temp32);
    tempreal = BFlip_(0.0f);
    EXR_WRITE(4, &tempreal);
    tempreal = BFlip_(0.0f);
    EXR_WRITE(4, &tempreal);
    EXR_WRITE(sizeof("screenWindowWidth"), "screenWindowWidth");
    EXR_WRITE(sizeof("float"), "float");
    temp32 = BFlip_(4u);
    EXR_WRITE(4, &temp32);
    tempreal = BFlip_(1.0f);
    EXR_WRITE(4, &tempreal);
    temp8 = 0;
    EXR_WRITE(1, &temp8);
    const unsigned int scantablestart = fileoffset + imgheight * 8;
    const unsigned int scanlinesize = imgwidth * pixelsize + 8;
    for (unsigned int s = 0; s < imgheight; ++s) {
        const unsigned int scanlineoffset = scantablestart + scanlinesize * s;
        temp32 = BFlip_(scanlineoffset);
        EXR_WRITE(4, &temp32);
        temp32 = BFlip_(0u);
        EXR_WRITE(4, &temp32);
    }
    for (unsigned __int64 y = 0; success && y < height; ++y) {
        temp32 = BFlip_((unsigned int)y);
        EXR_WRITE(4, &temp32);
        temp32 = BFlip_(width * pixelsize);
        EXR_WRITE(4, &temp32);
        const unsigned __int64 scanline = pitch * y;
        const unsigned __int64 channelorder[numchannels] = {3, 2, 1, 0};
        for (unsigned __int64 c = 0; c < numchannels; ++c) {
            const unsigned __int64 component = channelorder[c] * 2;
            for (unsigned __int64 x = 0; x < width; ++x) {
                int err_ = stream.Write(2, data + component + scanline + pixelsize * x);
                success = success && err_ == 0;
                if (err_ != 0)
                    ProxyHandleError(err_);
            }
        }
    }
    Unlock();
    return success;
}
}

#ifdef LEQ_ANDROID
unsigned int NRadEngine::CGSystemSurface::SavePng(CStream &) { return 0; }  // DirectXTex; SaveTga and SaveBitmap work
#else
namespace NRadEngine {

unsigned int CGSystemSurface::SavePng(CStream &stream) {
    if (!Valid())
        return 0;
    DirectX::ScratchImage scratchimg;
    const DXGI_FORMAT dxgiformat = (DXGI_FORMAT)kTextureFmt[format];
    HRESULT hr = scratchimg.Initialize2D(dxgiformat, width, height, 1, 1);
    if (FAILED(hr)) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to create DirectXTex scratch image (0x%X)", hr); } while (0);
        return 0;
    }
    const unsigned char *srcdata = static_cast<const unsigned char *>(Lock());
    unsigned char *dstdata = scratchimg.GetPixels();
    const unsigned __int64 dstpitch = scratchimg.GetImages()->rowPitch;
    const unsigned __int64 srcpitch = pitch;
    for (unsigned __int64 row = 0; row < height; ++row) {
        CMemory::Copy(dstdata, srcdata, dstpitch);
        dstdata += dstpitch;
        srcdata += srcpitch;
    }
    Unlock();
    DirectX::Blob blob;
    hr = DirectX::SaveToWICMemory(scratchimg.GetImages(), scratchimg.GetImageCount(), DirectX::WIC_FLAGS_NONE,
                                  DirectX::GetWICCodec(DirectX::WIC_CODEC_PNG), blob);
    if (FAILED(hr)) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Failed to save image as PNG with DirectXTex (0x%X)", hr); } while (0);
        return 0;
    }
    if (OutputError(stream.Write(blob.GetBufferSize(), static_cast<const char *>(blob.GetBufferPointer())), NWriteLog::eError))
        return 0;
    return 1;
}
}
#endif

namespace NRadEngine {
void *CGSystemSurface::Lock()
{
    CGRawInterface::SyncOnReadbackTexture(texture);
    return CGSurfaceManager::Lock(texture, pitch);
}
}

namespace NRadEngine {
void CGSystemSurface::Unlock() { CGSurfaceManager::Unlock(texture); }
}
