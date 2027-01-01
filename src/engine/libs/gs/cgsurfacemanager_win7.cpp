#ifndef RAD_ASSERT_LOG
#define RAD_ASSERT_LOG(cond) do { do { } while (0); } while (0)
#endif
#ifdef LEQ_ANDROID
#include "leq_test.h"
#endif
#ifdef LEQ_ANDROID
#include "leq_win.h"
#endif
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/numerics/srbftypes.h"
#include "os/csysfile.h"
#include "externals/directxtex_february_2016/wictextureloader/wictextureloader.h"

#include "gs/cgs.h"
#include "gs/gstypes_win7.h"
#include <windows.h>
#include "numerics/c2ivector.h"
#include "gs/cgrenderconfig.h"
#include "gs/cgs_win_xb1.h"
#include <dxgi.h>
#include <dxgi1_5.h>
#ifdef LEQ_ANDROID
HRESULT leqCreateSwapChain(ID3D11Device *device, const DXGI_SWAP_CHAIN_DESC *desc, IDXGISwapChain **out);  // port/src/leq_swapchain.cpp
#endif
#include "gs/cgsurfacemanager.h"
#include "essentials/cmemorycontext.h"
#include "numerics/cmath.h"
#include "os/csyswindow.h"
#include "essentials/callocator.h"
#include "os/csysstring.h"
#include "gs/gstypes.h"
#include <d3d11.h>
#include "engine/libs/gs/cgtables_win7.h"
#include "containers/cfixedstring.h"
#include "gs/leq_backend.h"

namespace NRadEngine {
static void SetDebugName(ID3D11DeviceChild *object, const char *name) {
    const unsigned int namelen = (unsigned int)CSysString::Length(name, (unsigned __int64)-1);
    object->SetPrivateData(WKPDID_D3DDebugObjectName, namelen, name);
}
}

namespace NRadEngine {
extern CGSContext gContext;
}

namespace NRadEngine {
void GetFullScreenDisplayMode(unsigned __int64 width, unsigned __int64 height, DXGI_FORMAT format, DXGI_MODE_DESC &modedesc, int *hwnd)
{
    SGDisplayMode mode = CGRenderConfig::TargetFSDisplayMode();
    if (mode.width == 0 || mode.height == 0) {
        SGDisplayMode guess = CGS::GetInitialGuessDisplayMode(CGRenderConfig::DisplayIndex(), NULL);
        CGRenderConfig::SetTargetFSDisplayMode(guess);
        mode = guess;
    }
    DXGI_MODE_DESC desc;
    desc.Width = mode.width;
    desc.Height = mode.height;
    desc.RefreshRate.Numerator = mode.refreshnumerator;
    desc.RefreshRate.Denominator = mode.refreshdenominator;
    desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    desc.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;
    desc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;

    IDXGIOutput *output = gContext.outputs[CGRenderConfig::DisplayIndex()];
    if (output)
        output->FindClosestMatchingMode(&desc, &modedesc, gContext.device);
}
}
namespace NRadEngine {

void BeginBorderlessFullScreen(int *hwnd, SGDisplay &display, unsigned __int64 &width, unsigned __int64 &height) {
    tagRECT wrect;
    ::GetWindowRect((HWND)hwnd, &wrect);

    if (display.curmode != eBorderless) {
        display.savedpos = C2iVector(wrect.left, wrect.top);
        LONG_PTR style = ::GetWindowLongPtrA((HWND)hwnd, GWL_STYLE);
        display.savedws = (style == -1) ? 0xFFFFFFFFu : (unsigned int)style;
    }

    unsigned int displayidx = CGRenderConfig::DisplayIndex();
    DXGI_OUTPUT_DESC outdesc;
    gContext.outputs[displayidx]->GetDesc(&outdesc);

    tagRECT desktop = outdesc.DesktopCoordinates;
    width = desktop.right - desktop.left;
    height = desktop.bottom - desktop.top;

    ::SetWindowLongPtrA((HWND)hwnd, GWL_STYLE, WS_POPUP | WS_VISIBLE);
    ::SetWindowPos((HWND)hwnd, NULL, desktop.left, desktop.top, (int)width, (int)height, 0);
    display.curmode = eBorderless;
}
}

namespace NRadEngine {
void EndBorderlessFullScreen(int *hwnd, SGDisplay &display, unsigned __int64 width, unsigned __int64 height) {
    SetWindowLongPtrA((HWND)hwnd, GWL_STYLE, display.savedws);

    RECT wndrect = {};
    wndrect.right = (LONG)width;
    wndrect.bottom = (LONG)height;
    AdjustWindowRect(&wndrect, display.savedws, FALSE);

    SetWindowPos((HWND)hwnd, NULL, display.savedpos.x, display.savedpos.y,
                 wndrect.right - wndrect.left, wndrect.bottom - wndrect.top, 0);

    display.curmode = eWindowed;
}
}

namespace NRadEngine {

static void CalculateSubresourceData(const char *data, unsigned __int64 width, unsigned __int64 height, unsigned __int64 texelsize, unsigned int bcformat,
                                     unsigned __int64 arrayslices, unsigned __int64 nmips, D3D11_SUBRESOURCE_DATA *subresourcedata)
{
    for (unsigned __int64 slice = 0; slice < arrayslices; ++slice) {
        unsigned __int64 w = width;
        unsigned __int64 h = height;
        for (unsigned __int64 mip = 0; mip < nmips; ++mip) {
            unsigned __int64 pitch = w * texelsize;
            unsigned __int64 size = pitch * h;
            if (bcformat) {
                const unsigned __int64 blocksw = (w + 3) / 4;
                const unsigned __int64 blocksh = (h + 3) / 4;
                pitch = blocksw * texelsize;
                size = blocksh * blocksw * texelsize;
            }
            D3D11_SUBRESOURCE_DATA &subresource = subresourcedata[slice * nmips + mip];
            subresource.pSysMem = data;
            subresource.SysMemPitch = (unsigned int)pitch;
            subresource.SysMemSlicePitch = 0;
            data += size;
            w = CMath::Max<unsigned __int64>(w / 2, 1);
            h = CMath::Max<unsigned __int64>(h / 2, 1);
        }
    }
}
}

namespace NRadEngine {
void CGSurfaceManager::CreateTexture2D(SGTextureData &texture, unsigned __int64 width, unsigned __int64 height, unsigned __int64 &memsize, ETextureFormat fmt,
                                       unsigned __int64 nmips, unsigned int dynamic, unsigned int rendertarget, unsigned int cubemap,
                                       unsigned __int64 arrayslices, unsigned int computetarget, unsigned int autogenmips, EMSAAMode msaamode,
                                       EEQAASamples eqaasamples, unsigned int forcearray, CAllocator &allocator, const void *data, const char *name)
{
    LEQ_TO_VK(CreateTexture2D_Vk(texture, width, height, memsize, fmt, nmips, dynamic, rendertarget, cubemap, arrayslices, computetarget, autogenmips, msaamode, eqaasamples, forcearray, allocator, data, name));
    RAD_ASSERT_LOG(width > 0 && height > 0);
    RAD_ASSERT_LOG(fmt < kNumTextureFormats);
    const DXGI_FORMAT format = (DXGI_FORMAT)kTextureFmt[fmt];
    RAD_ASSERT_LOG(nmips > 0);
    if (cubemap)
        arrayslices *= 6;
    RAD_ASSERT_LOG(arrayslices >= 1);

    D3D11_TEXTURE2D_DESC texdesc;
    texdesc.Width = (unsigned int)width;
    texdesc.Height = (unsigned int)height;
    texdesc.MipLevels = (unsigned int)nmips;
    texdesc.ArraySize = (unsigned int)arrayslices;
    texdesc.SampleDesc.Count = kMSAASampleCounts[msaamode];
    texdesc.SampleDesc.Quality = 0;
    if (fmt == eR8G8B8A8eUNORM || fmt == eR8G8B8A8eSRGB || fmt == eB8G8R8A8eSRGB)
        texdesc.Format = (DXGI_FORMAT)kTypelessFmt[fmt];
    else
        texdesc.Format = format;
    if (rendertarget || computetarget)
        texdesc.Usage = D3D11_USAGE_DEFAULT;
    else if (dynamic)
        texdesc.Usage = D3D11_USAGE_DYNAMIC;
    else if (!data)
        texdesc.Usage = D3D11_USAGE_DEFAULT;
    else
        texdesc.Usage = D3D11_USAGE_IMMUTABLE;
    texdesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    if (rendertarget)
        texdesc.BindFlags |= D3D11_BIND_RENDER_TARGET;
    if (computetarget)
        texdesc.BindFlags |= D3D11_BIND_UNORDERED_ACCESS;
    texdesc.CPUAccessFlags = dynamic ? D3D11_CPU_ACCESS_WRITE : 0;
    texdesc.MiscFlags = cubemap ? D3D11_RESOURCE_MISC_TEXTURECUBE : 0;
    if (autogenmips)
        texdesc.MiscFlags |= D3D11_RESOURCE_MISC_GENERATE_MIPS;

    const unsigned __int64 texelsize = kTextureSize[fmt];
    const unsigned int bcformat = fmt >= kBCFormatStart && fmt < kBCFormatStart + kNumBCFormats;
    const D3D11_SUBRESOURCE_DATA *subresourcedata = nullptr;
    if (data) {
        const unsigned __int64 subdatacount = nmips * arrayslices;
        D3D11_SUBRESOURCE_DATA *subdata = RAD_NEW_ARRAY_IN_(CMemoryContext::System(), D3D11_SUBRESOURCE_DATA, subdatacount);
        CalculateSubresourceData((const char *)data, width, height, texelsize, bcformat, arrayslices, nmips, subdata);
        subresourcedata = subdata;
    }

    ID3D11Texture2D *textureresource = nullptr;
    gContext.device->CreateTexture2D(&texdesc, subresourcedata, &textureresource);
#ifdef LEQ_ANDROID
    if (textureresource && (texdesc.BindFlags & (D3D11_BIND_RENDER_TARGET | D3D11_BIND_DEPTH_STENCIL | D3D11_BIND_UNORDERED_ACCESS)))
        NLeq::TestTexture(textureresource, name);
#endif
    if (subresourcedata)
        RAD_DELETE_ARRAY_IN_(CMemoryContext::System(), subresourcedata);
    if (!textureresource) {
        texture = SGTextureData();
        return;
    }

    D3D11_SHADER_RESOURCE_VIEW_DESC srvdesc;
    srvdesc.Format = format;
    if (texdesc.SampleDesc.Count > 1) {
        srvdesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DMS;
    } else if (cubemap) {
        if (texdesc.ArraySize > 6 || forcearray) {
            srvdesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURECUBEARRAY;
            srvdesc.TextureCubeArray.MipLevels = texdesc.MipLevels;
            srvdesc.TextureCubeArray.MostDetailedMip = 0;
            srvdesc.TextureCubeArray.NumCubes = texdesc.ArraySize / 6;
            srvdesc.TextureCubeArray.First2DArrayFace = 0;
        } else {
            srvdesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURECUBE;
            srvdesc.TextureCube.MipLevels = texdesc.MipLevels;
            srvdesc.TextureCube.MostDetailedMip = 0;
        }
    } else {
        if (texdesc.ArraySize > 1 || forcearray) {
            srvdesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DARRAY;
            srvdesc.Texture2DArray.MipLevels = texdesc.MipLevels;
            srvdesc.Texture2DArray.MostDetailedMip = 0;
            srvdesc.Texture2DArray.ArraySize = texdesc.ArraySize;
            srvdesc.Texture2DArray.FirstArraySlice = 0;
        } else {
            srvdesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
            srvdesc.Texture2D.MipLevels = texdesc.MipLevels;
            srvdesc.Texture2D.MostDetailedMip = 0;
        }
    }

    ID3D11ShaderResourceView *srv = nullptr;
    gContext.device->CreateShaderResourceView(textureresource, &srvdesc, &srv);
    textureresource->Release();

    memsize = 0;
    unsigned __int64 w = width;
    unsigned __int64 h = height;
    for (unsigned __int64 i = 0; i < nmips; ++i) {
        memsize += w * h * texelsize;
        w = CMath::Max<unsigned __int64>(w / 2, 1);
        h = CMath::Max<unsigned __int64>(h / 2, 1);
    }
    memsize *= texdesc.ArraySize * texdesc.SampleDesc.Count;
    texture.texture.data = srv;
}
}

#include "engine/libs/gs/cgrendertargetallocator.h"
namespace NRadEngine {
void CGSurfaceManager::CreateTexture2D(SGTextureData &texture, unsigned __int64 width, unsigned __int64 height, unsigned __int64 &memsize, ETextureFormat fmt, unsigned __int64 nmips, unsigned int cubemap,
    unsigned __int64 arrayslices, unsigned int computetarget, unsigned int autogenmips, EMSAAMode msaamode, EEQAASamples eqaa, unsigned int forcearraytexture, SGRTAllocator &allocator, const char *name) {
    LEQ_TO_VK(CreateTexture2D_Vk(texture, width, height, memsize, fmt, nmips, cubemap, arrayslices, computetarget, autogenmips, msaamode, eqaa, forcearraytexture, allocator, name));
    CreateTexture2D(texture, width, height, memsize, fmt, nmips, 0, 1, cubemap, arrayslices, computetarget, autogenmips, msaamode, eqaa, forcearraytexture, *allocator.allocator, nullptr, name);
}
}

namespace NRadEngine {

void CGSurfaceManager::CreateStagingTexture(SGTextureBuffer &texture, unsigned __int64 width, unsigned __int64 height, ETextureFormat fmt, CAllocator &allocator) {
    LEQ_TO_VK(CreateStagingTexture_Vk(texture, width, height, fmt, allocator));
    D3D11_TEXTURE2D_DESC texdesc;
    texdesc.Width = (unsigned int)width;
    texdesc.Height = (unsigned int)height;
    texdesc.MipLevels = 1;
    texdesc.ArraySize = 1;
    texdesc.SampleDesc.Count = 1;
    texdesc.SampleDesc.Quality = 0;
    if (fmt == eR8G8B8A8eUNORM || fmt == eR8G8B8A8eSRGB || fmt == eB8G8R8A8eSRGB)
        texdesc.Format = (DXGI_FORMAT)kTypelessFmt[fmt];
    else
        texdesc.Format = (DXGI_FORMAT)kTextureFmt[fmt];
    texdesc.Usage = D3D11_USAGE_STAGING;
    texdesc.BindFlags = 0;
    texdesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    texdesc.MiscFlags = 0;

    ID3D11Texture2D *textureresource = NULL;
    gContext.device->CreateTexture2D(&texdesc, NULL, &textureresource);

    SetDebugName(textureresource, "Staging Texture");

    texture.data = textureresource;
}
}
namespace NRadEngine {
void CGSurfaceManager::CreateTexture3D(SGTextureData &result, unsigned __int64 width, unsigned __int64 height, unsigned __int64 depth, unsigned __int64 &memsize, unsigned __int64 nmips,
    ETextureFormat format, unsigned int computetarget, unsigned int autogenmips, SGRTAllocator &allocator, const char *name) {
    LEQ_TO_VK(CreateTexture3D_Vk(result, width, height, depth, memsize, nmips, format, computetarget, autogenmips, allocator, name));
    D3D11_TEXTURE3D_DESC texdesc;
    texdesc.Width = (unsigned int)width;
    texdesc.Height = (unsigned int)height;
    texdesc.Depth = (unsigned int)depth;
    texdesc.MipLevels = (unsigned int)nmips;
    texdesc.Format = (DXGI_FORMAT)kTextureFmt[format];
    texdesc.Usage = computetarget ? D3D11_USAGE_DEFAULT : D3D11_USAGE_IMMUTABLE;
    texdesc.BindFlags = computetarget ? D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS : D3D11_BIND_SHADER_RESOURCE;
    texdesc.CPUAccessFlags = 0;
    texdesc.MiscFlags = autogenmips ? D3D11_RESOURCE_MISC_GENERATE_MIPS : 0;
    const unsigned __int64 texelsize = kTextureSize[format];
    ID3D11Texture3D *textureresource = nullptr;
    gContext.device->CreateTexture3D(&texdesc, nullptr, &textureresource);
    if (!textureresource) {
        result.texture.data = nullptr;
        return;
    }
    ID3D11ShaderResourceView *view = nullptr;
    gContext.device->CreateShaderResourceView(textureresource, nullptr, &view);
    textureresource->Release();
    memsize = 0;
    unsigned __int64 w = width;
    unsigned __int64 h = height;
    unsigned __int64 d = depth;
    for (unsigned __int64 i = 0; i < nmips; ++i) {
        memsize += w * h * d * texelsize;
        w = CMath::Max<unsigned __int64>(w / 2, 1);
        h = CMath::Max<unsigned __int64>(h / 2, 1);
        d = CMath::Max<unsigned __int64>(d / 2, 1);
    }
    result.texture.data = view;
}
}
namespace NRadEngine {
void CGSurfaceManager::CreateTexture3D(SGTextureData &texture, unsigned __int64 width, unsigned __int64 height, unsigned __int64 depth, unsigned __int64 &memsize,
                                       unsigned __int64 nmips, ETextureFormat fmt, unsigned int dynamic, unsigned int rendertarget, unsigned int computetarget,
                                       unsigned int autogenmips, CAllocator &allocator, const void *data, const char *name)
{
    LEQ_TO_VK(CreateTexture3D_Vk(texture, width, height, depth, memsize, nmips, fmt, dynamic, rendertarget, computetarget, autogenmips, allocator, data, name));
    RAD_ASSERT_LOG(width > 0 && height > 0 && depth > 0);
    RAD_ASSERT_LOG(fmt < kNumTextureFormats);
    const DXGI_FORMAT format = (DXGI_FORMAT)kTextureFmt[fmt];
    RAD_ASSERT_LOG(nmips > 0);

    D3D11_TEXTURE3D_DESC texdesc;
    texdesc.Width = (unsigned int)width;
    texdesc.Height = (unsigned int)height;
    texdesc.Depth = (unsigned int)depth;
    texdesc.MipLevels = (unsigned int)nmips;
    texdesc.Format = format;
    if (rendertarget || computetarget)
        texdesc.Usage = D3D11_USAGE_DEFAULT;
    else if (dynamic)
        texdesc.Usage = D3D11_USAGE_DYNAMIC;
    else
        texdesc.Usage = D3D11_USAGE_IMMUTABLE;
    texdesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    if (rendertarget)
        texdesc.BindFlags |= D3D11_BIND_RENDER_TARGET;
    if (computetarget)
        texdesc.BindFlags |= D3D11_BIND_UNORDERED_ACCESS;
    texdesc.CPUAccessFlags = dynamic ? D3D11_CPU_ACCESS_WRITE : 0;
    texdesc.MiscFlags = autogenmips ? D3D11_RESOURCE_MISC_GENERATE_MIPS : 0;

    const unsigned __int64 texelsize = kTextureSize[fmt];
    const unsigned __int64 rowpitch = width * texelsize;
    const unsigned __int64 slicepitch = rowpitch * height;
    const D3D11_SUBRESOURCE_DATA *subresourcedata = nullptr;
    D3D11_SUBRESOURCE_DATA subdata[16];
    if (data) {
        RAD_ASSERT_LOG(nmips <= 16);
        const char *mipdata = (const char *)data;
        unsigned __int64 mipw = width;
        unsigned __int64 miph = height;
        unsigned __int64 mipd = depth;
        unsigned __int64 miprowpitch = rowpitch;
        unsigned __int64 mipslicepitch = slicepitch;
        for (unsigned __int64 i = 0; i < nmips; ++i) {
            subdata[i].pSysMem = mipdata;
            subdata[i].SysMemPitch = (unsigned int)miprowpitch;
            subdata[i].SysMemSlicePitch = (unsigned int)mipslicepitch;
            mipdata += mipslicepitch * mipd;
            mipw = CMath::Max<unsigned __int64>(mipw / 2, 1);
            miph = CMath::Max<unsigned __int64>(miph / 2, 1);
            mipd = CMath::Max<unsigned __int64>(mipd / 2, 1);
            miprowpitch = texelsize * mipw;
            mipslicepitch = miprowpitch * miph;
        }
        subresourcedata = subdata;
    }

    ID3D11Texture3D *textureresource = nullptr;
    gContext.device->CreateTexture3D(&texdesc, subresourcedata, &textureresource);
    if (!textureresource) {
        texture = SGTextureData();
        return;
    }

    ID3D11ShaderResourceView *srv = nullptr;
    gContext.device->CreateShaderResourceView(textureresource, nullptr, &srv);
    textureresource->Release();

    memsize = 0;
    unsigned __int64 w = width;
    unsigned __int64 h = height;
    unsigned __int64 d = depth;
    for (unsigned __int64 i = 0; i < nmips; ++i) {
        memsize += w * h * d * texelsize;
        w = CMath::Max<unsigned __int64>(w / 2, 1);
        h = CMath::Max<unsigned __int64>(h / 2, 1);
        d = CMath::Max<unsigned __int64>(d / 2, 1);
    }
    texture.texture.data = srv;
}
}

namespace NRadEngine {
void CGSurfaceManager::CreateTexture2DArraySlices(const SGTextureData &basetexture, SGTextureData *slices, unsigned __int64 slicescount, const char *name) {
    LEQ_TO_VK(CreateTexture2DArraySlices_Vk(basetexture, slices, slicescount, name));
    ID3D11ShaderResourceView *basesrv = basetexture.texture.data;
    ID3D11Resource *resource = nullptr;
    basesrv->GetResource(&resource);

    D3D11_SHADER_RESOURCE_VIEW_DESC basesrvdesc;
    basesrv->GetDesc(&basesrvdesc);

    ID3D11Texture2D *tex2D = static_cast<ID3D11Texture2D *>(resource);
    D3D11_TEXTURE2D_DESC desc;
    tex2D->GetDesc(&desc);

    for (unsigned int i = 0; i < desc.ArraySize; ++i) {
        ID3D11ShaderResourceView *srv = nullptr;

        D3D11_SHADER_RESOURCE_VIEW_DESC srvdsc;
        srvdsc.Format = basesrvdesc.Format;
        srvdsc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DARRAY;
        srvdsc.Texture2DArray.MostDetailedMip = 0;
        srvdsc.Texture2DArray.MipLevels = desc.MipLevels;
        srvdsc.Texture2DArray.FirstArraySlice = i;
        srvdsc.Texture2DArray.ArraySize = 1;

        gContext.device->CreateShaderResourceView(tex2D, &srvdsc, &srv);
        slices[i].texture.data = srv;

        if (name) {
            CFixedStringT<256> srvname;
            srvname.SPrintF("%s_%u", name, i);
            SetDebugName(srv, srvname.Ascii());
        }
    }

    resource->Release();
}
}

namespace NRadEngine {
void CGSurfaceManager::CloneTex2DDescriptor(SGTextureData &dst, const SGTextureData &src, const char *name)
{
    LEQ_TO_VK(CloneTex2DDescriptor_Vk(dst, src, name));
    dst.texture = src.texture;
    dst.texture.data->AddRef();
}
}

namespace NRadEngine {
void GetFullScreenDisplayMode(unsigned __int64, unsigned __int64, DXGI_FORMAT, DXGI_MODE_DESC &, int *);
SGDisplay CGSurfaceManager::CreateDisplay(int *hwnd, unsigned __int64 &width, unsigned __int64 &height, unsigned __int64 &memsize, ETextureFormat fmt,
                                          EWindowMode mode)
{
    LEQ_TO_VK(CreateDisplay_Vk(hwnd, width, height, memsize, fmt, mode));
    RAD_ASSERT_LOG(gContext.dxgifactory != nullptr);
    RAD_ASSERT_LOG(gContext.device != nullptr);
    RAD_ASSERT_LOG(fmt < kNumTextureFormats);
    const DXGI_FORMAT format = (DXGI_FORMAT)kTextureFmt[fmt];

    DXGI_SWAP_CHAIN_DESC desc = {};
    desc.BufferCount = 2;
    desc.BufferDesc.Format = format;
    desc.BufferDesc.Width = (unsigned int)width;
    desc.BufferDesc.Height = (unsigned int)height;
    desc.BufferDesc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
    desc.BufferDesc.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;
    desc.BufferDesc.RefreshRate.Numerator = 0;
    desc.BufferDesc.RefreshRate.Denominator = 0;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    desc.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
    desc.OutputWindow = (HWND)hwnd;
    desc.Windowed = TRUE;
    desc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    IDXGIFactory5 *factory5 = nullptr;
    gContext.dxgifactory->QueryInterface(IID_PPV_ARGS(&factory5));
    if (factory5) {
        unsigned int featuresupported = 0;
        if (SUCCEEDED(factory5->CheckFeatureSupport(DXGI_FEATURE_PRESENT_ALLOW_TEARING, &featuresupported, sizeof(featuresupported))))
            gContext.flipmodelsupported = featuresupported;
    }
    if (factory5) {
        factory5->Release();
        factory5 = nullptr;
    }
    if (CGRenderConfig::VREnabled())
        gContext.flipmodelsupported = 0;
    if (gContext.flipmodelsupported) {
        desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
        desc.Flags |= DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING;
    }

    DXGI_MODE_DESC fsmode = {};
    SGDisplay display;
    const unsigned __int64 displayidx = CGRenderConfig::DisplayIndex();
    if (!gContext.canfullscreen[displayidx] && mode == eFullScreen)
        mode = eBorderless;
    if (mode == eFullScreen) {
        GetFullScreenDisplayMode(width, height, format, fsmode, hwnd);
        desc.BufferDesc = fsmode;
        width = desc.BufferDesc.Width;
        height = desc.BufferDesc.Height;
    } else if (mode == eBorderless) {
        BeginBorderlessFullScreen(hwnd, display, width, height);
    }
    display.curmode = mode;

    IDXGISwapChain *swapchain = nullptr;
#ifdef LEQ_ANDROID
    leqCreateSwapChain(gContext.device, &desc, &swapchain);  // no window on the headset
#else
    gContext.dxgifactory->CreateSwapChain(gContext.device, &desc, &swapchain);
#endif
    if (!swapchain)
        return SGDisplay();
#ifndef LEQ_ANDROID
    gContext.dxgifactory->MakeWindowAssociation(desc.OutputWindow, DXGI_MWA_NO_ALT_ENTER);
#endif
    if (mode == eFullScreen) {
        swapchain->ResizeTarget(&fsmode);
        swapchain->SetFullscreenState(TRUE, gContext.outputs[displayidx]);
    }
    if (mode != eWindowed)
        swapchain->ResizeBuffers(2, (unsigned int)width, (unsigned int)height, desc.BufferDesc.Format, desc.Flags);
    memsize = width * height * kTextureSize[fmt] * 2;

    display.data = swapchain;
    swapchain->GetBuffer(0, IID_PPV_ARGS(&display.backbuffer));

    D3D11_TEXTURE2D_DESC texdesc = {};
    texdesc.Width = 1;
    texdesc.Height = 1;
    texdesc.MipLevels = 1;
    texdesc.ArraySize = 1;
    texdesc.SampleDesc.Count = 1;
    texdesc.SampleDesc.Quality = 0;
    texdesc.Usage = D3D11_USAGE_IMMUTABLE;
    texdesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
    texdesc.Format = desc.BufferDesc.Format;
    const unsigned int dummydata = 0;
    D3D11_SUBRESOURCE_DATA initdata = {};
    initdata.pSysMem = &dummydata;
    initdata.SysMemPitch = sizeof(dummydata);
    initdata.SysMemSlicePitch = 0;
    gContext.device->CreateTexture2D(&texdesc, &initdata, &display.dummytex);
    return display;
}
}

namespace NRadEngine {

SGRenderTarget CGSurfaceManager::CreateRenderTargetFromTexture(const SGTextureData &texture, ETextureFormat format, EMSAAMode msaamode, EEQAASamples eqaamode, const char *name) {
    LEQ_TO_VK(CreateRenderTargetFromTexture_Vk(texture, format, msaamode, eqaamode, name));
    ID3D11Resource *resource = nullptr;
    texture.texture.data->GetResource(&resource);

    ID3D11Texture2D *tex2d = static_cast<ID3D11Texture2D *>(resource);
    D3D11_TEXTURE2D_DESC texdesc;
    tex2d->GetDesc(&texdesc);

    D3D11_RENDER_TARGET_VIEW_DESC desc;
    desc.Format = (DXGI_FORMAT)kTextureFmt[format];
    if (texdesc.SampleDesc.Count > 1) {
        desc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2DMS;
    } else if (texdesc.ArraySize > 1) {
        desc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2DARRAY;
        desc.Texture2DArray.MipSlice = 0;
        desc.Texture2DArray.ArraySize = texdesc.ArraySize;
        desc.Texture2DArray.FirstArraySlice = 0;
    } else {
        desc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
        desc.Texture2D.MipSlice = 0;
    }

    ID3D11RenderTargetView *rtv = nullptr;
    gContext.device->CreateRenderTargetView(resource, &desc, &rtv);
    resource->Release();

    if (name) {
        SetDebugName(rtv, name);
    }

    SGRenderTarget result;
    result.data = rtv;
    return result;
}
}

namespace NRadEngine {
void CGSurfaceManager::CreateRenderTargetArrayFromTexture(const SGTextureData &texture, ETextureFormat format, EMSAAMode msaamode, EEQAASamples eqaamode, SGRenderTarget *const rts, const char *name)
{
    LEQ_TO_VK(CreateRenderTargetArrayFromTexture_Vk(texture, format, msaamode, eqaamode, rts, name));
    ID3D11Resource *resource = nullptr;
    texture.texture.data->GetResource(&resource);

    ID3D11Texture2D *tex2d = static_cast<ID3D11Texture2D *>(resource);
    D3D11_TEXTURE2D_DESC desc;
    tex2d->GetDesc(&desc);

    for (unsigned int i = 0; i < desc.ArraySize; ++i) {
        ID3D11RenderTargetView *rtv = nullptr;

        D3D11_RENDER_TARGET_VIEW_DESC rtvdesc;
        rtvdesc.Format = (DXGI_FORMAT)kTextureFmt[format];
        rtvdesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2DARRAY;
        rtvdesc.Texture2DArray.MipSlice = 0;
        rtvdesc.Texture2DArray.FirstArraySlice = i;
        rtvdesc.Texture2DArray.ArraySize = 1;

        gContext.device->CreateRenderTargetView(resource, &rtvdesc, &rtv);
        rts[i] = SGRenderTarget(rtv);

        if (name) {
            CFixedStringT<256> rtname;
            rtname.SPrintF("%s_%u", name, i);
            SetDebugName(rtv, rtname.Ascii());
        }
    }

    resource->Release();
}
}

namespace NRadEngine {
SGRenderTarget CGSurfaceManager::CreateRenderTargetFromDisplay(const SGDisplay &display, unsigned __int64 index, ETextureFormat format, const char *name)
{
    LEQ_TO_VK(CreateRenderTargetFromDisplay_Vk(display, index, format, name));
    IDXGISwapChain *swapchain = display.data;
    ID3D11Texture2D *bbtexture = nullptr;
    ID3D11RenderTargetView *rtview = nullptr;
    swapchain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void **)&bbtexture);
    if (!bbtexture)
        return SGRenderTarget();

    D3D11_RENDER_TARGET_VIEW_DESC desc = {};
    desc.Format = (DXGI_FORMAT)kTextureFmt[format];
    desc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
    desc.Texture2D.MipSlice = 0;

    gContext.device->CreateRenderTargetView(bbtexture, &desc, &rtview);
    if (name) {
        SetDebugName(bbtexture, name);
        SetDebugName(rtview, name);
    }
    bbtexture->Release();
    return SGRenderTarget(rtview);
}
}

namespace NRadEngine {
SGRenderTarget CGSurfaceManager::CreateRenderTargetFromDepthTarget(const SGDepthTarget &arg0) { LEQ_TO_VK(CreateRenderTargetFromDepthTarget_Vk(arg0)); return SGRenderTarget(); }
}

namespace NRadEngine {

SGReadbackTexture2D CGSurfaceManager::CreateReadbackTexture2D(unsigned __int64 width, unsigned __int64 height, unsigned int &rowpitch, ETextureFormat fmt, ETileMode tilemode, const char *name)
{
    LEQ_TO_VK(CreateReadbackTexture2D_Vk(width, height, rowpitch, fmt, tilemode, name));
    unsigned int format = kTextureFmt[fmt];

    D3D11_TEXTURE2D_DESC desc;
    desc.Width = (unsigned int)width;
    desc.Height = (unsigned int)height;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = (DXGI_FORMAT)format;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = D3D11_USAGE_STAGING;
    desc.BindFlags = 0;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    desc.MiscFlags = 0;

    ID3D11Texture2D *texture;
    gContext.device->CreateTexture2D(&desc, NULL, &texture);
    SetDebugName(texture, name);

    rowpitch = (unsigned int)width * kTextureSize[format];

    SGReadbackTexture2D result;
    result.data = texture;
    return result;
}
}

NRadEngine::SGReadbackBuffer NRadEngine::CGSurfaceManager::CreateReadbackBuffer(unsigned __int64 size, const char * name) {
    LEQ_TO_VK(CreateReadbackBuffer_Vk(size, name));
    D3D11_BUFFER_DESC desc;
    desc.ByteWidth = (unsigned int)size;
    desc.Usage = D3D11_USAGE_STAGING;
    desc.BindFlags = 0;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    desc.MiscFlags = 0;
    desc.StructureByteStride = 0;

    NRadEngine::SGReadbackBuffer result;
    NRadEngine::gContext.device->CreateBuffer(&desc, NULL, &result.data);

    ::ID3D11DeviceChild * dc = result.data;
    SetDebugName(dc, name);
    return result;
}

namespace NRadEngine {

SGDepthTargetData CGSurfaceManager::CreateDepthBuffer(unsigned __int64 width, unsigned __int64 height, unsigned __int64 arraysize, SGTextureData &texture,
                                                      SGTextureData &stenciltexture, SGBufferInput &htilebuffer, SGDepthTargetData *readonlydepth,
                                                      unsigned __int64 &memsize, ETextureFormat fmt, unsigned int textureinput, unsigned int shadowbuffer,
                                                      unsigned int unused0, unsigned int unused1, EMSAAMode msaamode, SGRTAllocator &allocator, const char *name)
{
    LEQ_TO_VK(CreateDepthBuffer_Vk(width, height, arraysize, texture, stenciltexture, htilebuffer, readonlydepth, memsize, fmt, textureinput, shadowbuffer, unused0, unused1, msaamode, allocator, name));
    RAD_ASSERT_LOG(width > 0 && height > 0);
    RAD_ASSERT_LOG(fmt < kNumTextureFormats);
    RAD_ASSERT_LOG(kTextureFmt[fmt] != (unsigned int)-1);
    RAD_ASSERT_LOG(arraysize > 0 && arraysize <= kMaxRTArraySize);
    RAD_ASSERT_LOG(arraysize == 1 || msaamode == eMSAANone);
    memsize = 0;
    htilebuffer = SGBufferInput();

    const unsigned int shaderinput = textureinput || shadowbuffer;
    const unsigned int texfmt = shaderinput ? kTypelessFmt[fmt] : kTextureFmt[fmt];

    RAD_ASSERT_LOG(texfmt != (unsigned int)-1);

    D3D11_TEXTURE2D_DESC texdesc;
    texdesc.Width = (unsigned int)width;
    texdesc.Height = (unsigned int)height;
    texdesc.ArraySize = (unsigned int)arraysize;
    texdesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
    if (shaderinput)
        texdesc.BindFlags |= D3D11_BIND_SHADER_RESOURCE;
    texdesc.CPUAccessFlags = 0;
    texdesc.Format = (DXGI_FORMAT)texfmt;
    texdesc.MipLevels = 1;
    texdesc.MiscFlags = 0;
    texdesc.SampleDesc.Count = kMSAASampleCounts[msaamode];
    texdesc.SampleDesc.Quality = 0;
    texdesc.Usage = D3D11_USAGE_DEFAULT;

    ID3D11Texture2D *texture2d = nullptr;
    gContext.device->CreateTexture2D(&texdesc, nullptr, &texture2d);
    if (!texture2d)
        return SGDepthTargetData();
    memsize = width * height * kTextureSize[fmt] * arraysize;

    D3D11_DEPTH_STENCIL_VIEW_DESC dsvdesc;
    dsvdesc.Format = (DXGI_FORMAT)kTextureFmt[fmt];
    dsvdesc.Flags = 0;
    if (msaamode == eMSAANone) {
        if (arraysize > 1) {
            dsvdesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DARRAY;
            dsvdesc.Texture2DArray.MipSlice = 0;
            dsvdesc.Texture2DArray.FirstArraySlice = 0;
            dsvdesc.Texture2DArray.ArraySize = (unsigned int)arraysize;
        } else {
            dsvdesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
            dsvdesc.Texture2D.MipSlice = 0;
        }
    } else {
        dsvdesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DMS;
    }

    ID3D11DepthStencilView *dsv = nullptr;
    gContext.device->CreateDepthStencilView(texture2d, &dsvdesc, &dsv);
    if (readonlydepth) {
        if (!shadowbuffer) {
            readonlydepth[0] = readonlydepth[1] = readonlydepth[2] = SGDepthTargetData();
            ID3D11DepthStencilView *rodsv = nullptr;
            const unsigned int hasstencil = kStencilSRVFmt[fmt - kDepthFormatStart] != DXGI_FORMAT_FORCE_UINT;
            dsvdesc.Flags = D3D11_DSV_READ_ONLY_DEPTH;
            if (hasstencil)
                dsvdesc.Flags |= D3D11_DSV_READ_ONLY_STENCIL;
            gContext.device->CreateDepthStencilView(texture2d, &dsvdesc, &rodsv);
            readonlydepth[0] = SGDepthTargetData(rodsv);
            dsvdesc.Flags = D3D11_DSV_READ_ONLY_DEPTH;
            gContext.device->CreateDepthStencilView(texture2d, &dsvdesc, &rodsv);
            readonlydepth[1] = SGDepthTargetData(rodsv);
            dsvdesc.Flags = hasstencil ? D3D11_DSV_READ_ONLY_STENCIL : 0;
            gContext.device->CreateDepthStencilView(texture2d, &dsvdesc, &rodsv);
            readonlydepth[2] = SGDepthTargetData(rodsv);
        } else {
            readonlydepth[0] = readonlydepth[1] = readonlydepth[2] = SGDepthTargetData(dsv);
        }
    }

    if (shaderinput) {
        unsigned int srvfmt = kDepthSRVFmt[fmt - kDepthFormatStart];
        RAD_ASSERT_LOG(srvfmt != (unsigned int)-1);
        D3D11_SHADER_RESOURCE_VIEW_DESC srvdesc;
        srvdesc.Format = (DXGI_FORMAT)srvfmt;
        if (msaamode == eMSAANone) {
            if (arraysize > 1) {
                srvdesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DARRAY;
                srvdesc.Texture2DArray.MipLevels = 1;
                srvdesc.Texture2DArray.MostDetailedMip = 0;
                srvdesc.Texture2DArray.FirstArraySlice = 0;
                srvdesc.Texture2DArray.ArraySize = (unsigned int)arraysize;
            } else {
                srvdesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
                srvdesc.Texture2D.MipLevels = 1;
                srvdesc.Texture2D.MostDetailedMip = 0;
            }
        } else {
            srvdesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DMS;
        }
        ID3D11ShaderResourceView *srv = nullptr;
        gContext.device->CreateShaderResourceView(texture2d, &srvdesc, &srv);
        texture = SGTextureData(srv);

        srvfmt = kStencilSRVFmt[fmt - kDepthFormatStart];
        if (srvfmt != (unsigned int)-1) {
            srvdesc.Format = (DXGI_FORMAT)srvfmt;
            gContext.device->CreateShaderResourceView(texture2d, &srvdesc, &srv);
            stenciltexture = SGTextureData(srv);
        }
    }

    if (name) {
        SetDebugName(texture2d, name);
        SetDebugName(dsv, name);
        if (readonlydepth) {
            ID3D11DepthStencilView *readonlydsv = readonlydepth[0].data;
            SetDebugName(readonlydsv, name);
            readonlydsv = readonlydepth[1].data;
            SetDebugName(readonlydsv, name);
            readonlydsv = readonlydepth[2].data;
            SetDebugName(readonlydsv, name);
        }
        if (texture.texture.data)
            SetDebugName(texture.texture.data, name);
    }
    texture2d->Release();

    return SGDepthTargetData(dsv);
}
}

namespace NRadEngine {
void CGSurfaceManager::CreateDepthBufferArraySlices(SGDepthTargetData basedepth, SGDepthTargetData *const slices, const char *name)
{
    LEQ_TO_VK(CreateDepthBufferArraySlices_Vk(basedepth, slices, name));
    ID3D11DepthStencilView *basedsv = basedepth.data;
    ID3D11Resource *resource = nullptr;
    basedsv->GetResource(&resource);

    D3D11_DEPTH_STENCIL_VIEW_DESC basedsvdesc;
    basedsv->GetDesc(&basedsvdesc);

    D3D11_TEXTURE2D_DESC desc;
    static_cast<ID3D11Texture2D *>(resource)->GetDesc(&desc);

    for (unsigned int i = 0; i < desc.ArraySize; ++i) {
        ID3D11DepthStencilView *dsv = nullptr;

        D3D11_DEPTH_STENCIL_VIEW_DESC dsvdesc;
        dsvdesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DARRAY;
        dsvdesc.Flags = 0;
        dsvdesc.Format = basedsvdesc.Format;
        dsvdesc.Texture2DArray.MipSlice = 0;
        dsvdesc.Texture2DArray.FirstArraySlice = i;
        dsvdesc.Texture2DArray.ArraySize = 1;

        gContext.device->CreateDepthStencilView(resource, &dsvdesc, &dsv);
        slices[i].data = dsv;

        if (name) {
            CFixedStringT<256> dsname;
            dsname.SPrintF("%s_%u", name, i);
            SetDebugName(dsv, dsname.Ascii());
        }
    }

    resource->Release();
}
}

namespace NRadEngine {
void GetFullScreenDisplayMode(unsigned __int64, unsigned __int64, DXGI_FORMAT, DXGI_MODE_DESC &, int *);

void CGSurfaceManager::ResizeDisplay(SGDisplay &display, unsigned __int64 &width, unsigned __int64 &height, unsigned __int64 &memsize, unsigned __int64 &arg4,
                                     ETextureFormat fmt, EWindowMode mode, int *hwnd)
{
    LEQ_TO_VK(ResizeDisplay_Vk(display, width, height, memsize, arg4, fmt, mode, hwnd));
    RAD_ASSERT_LOG(display != nullptr);
    RAD_ASSERT_LOG(gContext.device != nullptr);
    RAD_ASSERT_LOG(width > 0 && height > 0);
    if (display.backbuffer) {
        display.backbuffer->Release();
        display.backbuffer = nullptr;
    }

    IDXGISwapChain *swapchain = display.data;
    DXGI_SWAP_CHAIN_DESC scdesc;
    swapchain->GetDesc(&scdesc);
    const unsigned __int64 displayidx = CGRenderConfig::DisplayIndex();
    if (!gContext.canfullscreen[displayidx] && mode == eFullScreen)
        mode = eBorderless;

    if (mode == eFullScreen) {
        if (display.curmode == eBorderless)
            EndBorderlessFullScreen(hwnd, display, width, height);
        DXGI_MODE_DESC fsmode = {};
        GetFullScreenDisplayMode(width, height, scdesc.BufferDesc.Format, fsmode, hwnd);
        width = fsmode.Width;
        height = fsmode.Height;
        swapchain->ResizeBuffers(2, (unsigned int)width, (unsigned int)height, scdesc.BufferDesc.Format, scdesc.Flags);
        swapchain->ResizeTarget(&fsmode);
        swapchain->SetFullscreenState(TRUE, gContext.outputs[displayidx]);
    } else if (mode == eBorderless) {
        if (display.curmode == eFullScreen)
            swapchain->SetFullscreenState(FALSE, nullptr);
        BeginBorderlessFullScreen(hwnd, display, width, height);
    } else if (display.curmode == eBorderless) {
        EndBorderlessFullScreen(hwnd, display, width, height);
    } else {
        swapchain->SetFullscreenState(FALSE, nullptr);
        NRadEngine::CSysWindow::SetClientAreaSize(hwnd, (unsigned int)width, (unsigned int)height);
    }

    const unsigned int w = (unsigned int)width;
    const unsigned int h = (unsigned int)height;
    swapchain->ResizeBuffers(2, w, h, scdesc.BufferDesc.Format, scdesc.Flags);
    display.curmode = mode;
    memsize = w * h * kTextureSize[fmt];
    swapchain->GetBuffer(0, IID_PPV_ARGS(&display.backbuffer));
}
}
namespace NRadEngine {
void CGSurfaceManager::DestroyTexture(SGTextureData &texture, unsigned int arg1, unsigned int arg2)
{
    LEQ_TO_VK(DestroyTexture_Vk(texture, arg1, arg2));
    if (texture.texture.data) { texture.texture.data->Release(); texture.texture.data = nullptr; }
}
}
namespace NRadEngine {
void CGSurfaceManager::DestroyStagingTexture(SGTextureBuffer &texture)
{
    LEQ_TO_VK(DestroyStagingTexture_Vk(texture));
    if (texture.data) { texture.data->Release(); texture.data = nullptr; }
}
}

namespace NRadEngine {
void CGSurfaceManager::DestroyDisplay(SGDisplay &display)
{
    LEQ_TO_VK(DestroyDisplay_Vk(display));
    if (!display.data)
        return;
    if (display.backbuffer) {
        display.backbuffer->Release();
        display.backbuffer = 0;
    }
    if (display.dummytex) {
        display.dummytex->Release();
        display.dummytex = 0;
    }
    IDXGISwapChain *swapchain = display.data;
    swapchain->SetFullscreenState(0, 0);
    swapchain->Release();
    display.data = 0;
}
}
namespace NRadEngine {
void CGSurfaceManager::DestroyRenderTarget(SGRenderTarget &target)
{
    LEQ_TO_VK(DestroyRenderTarget_Vk(target));
    if (target.data) { target.data->Release(); target.data = nullptr; }
}
}
namespace NRadEngine {
void CGSurfaceManager::DestroyOutputTexture(SGTextureOutput &texture)
{
    LEQ_TO_VK(DestroyOutputTexture_Vk(texture));
    if (texture.data) { texture.data->Release(); texture.data = nullptr; }
}
}
namespace NRadEngine {
void CGSurfaceManager::DestroyDepthBuffer(SGDepthTargetData &depth)
{
    LEQ_TO_VK(DestroyDepthBuffer_Vk(depth));
    if (depth.data) { depth.data->Release(); depth.data = nullptr; }
}
}
namespace NRadEngine {
void CGSurfaceManager::DestroyDepthBuffer(SGDepthTargetData &depth, SGDepthTargetData *const readonlydepth, SGBufferInput &htilebuffer, unsigned int destroydescriptors)
{
    LEQ_TO_VK(DestroyDepthBuffer_Vk(depth, readonlydepth, htilebuffer, destroydescriptors));
    if (!depth.data)
        return;
    depth.data->Release();
    if (readonlydepth[0].data && depth.data != readonlydepth[0].data) {
        readonlydepth[0].data->Release();
        readonlydepth[1].data->Release();
        readonlydepth[2].data->Release();
    }
    depth.data = 0;
    readonlydepth[0].data = 0;
    readonlydepth[1].data = 0;
    readonlydepth[2].data = 0;
    htilebuffer.data = 0;
}
}
namespace NRadEngine {
void CGSurfaceManager::DestroyReadbackTexture(SGReadbackTexture2D &texture)
{
    LEQ_TO_VK(DestroyReadbackTexture_Vk(texture));
    if (texture.data) { texture.data->Release(); texture.data = nullptr; }
}
}
namespace NRadEngine {
void CGSurfaceManager::DestroyReadbackBuffer(SGReadbackBuffer &buffer)
{
    LEQ_TO_VK(DestroyReadbackBuffer_Vk(buffer));
    if (buffer.data) { buffer.data->Release(); buffer.data = nullptr; }
}
}
namespace NRadEngine {
void CGSurfaceManager::DestroyBufferOutput(SGBufferOutput &bufferoutput)
{
    LEQ_TO_VK(DestroyBufferOutput_Vk(bufferoutput));
    if (!bufferoutput.data)
        return;
    bufferoutput.data->Release();
    bufferoutput.data = 0;
}
}
namespace NRadEngine {
void *CGSurfaceManager::Lock(const SGTextureBuffer &texture, unsigned int &pitch) {
    LEQ_TO_VK(Lock_Vk(texture, pitch));
    ID3D11Resource *resource = texture.data;
    SGThreadContext &context = CGS::MainThreadContext();
    D3D11_MAPPED_SUBRESOURCE mapped;
    context.data->Map(resource, 0, D3D11_MAP_WRITE, 0, &mapped);
    pitch = mapped.RowPitch;
    return mapped.pData;
}
}
namespace NRadEngine {
void CGSurfaceManager::Unlock(const SGTextureBuffer &texture) {
    LEQ_TO_VK(Unlock_Vk(texture));
    ID3D11Resource *resource = texture.data;
    SGThreadContext &context = CGS::MainThreadContext();
    context.data->Unmap(resource, 0);
}
}
namespace NRadEngine {
void *CGSurfaceManager::Lock(SGReadbackTexture2D &texture, unsigned int &pitch)
{
    LEQ_TO_VK(Lock_Vk(texture, pitch));
    D3D11_MAPPED_SUBRESOURCE mapped;
    CGS::MainThreadContext().data->Map(texture.data, 0, D3D11_MAP_READ, 0, &mapped);
    if (!mapped.pData) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "The GPU or driver has crashed or become non-responsive"); } while (0);
        __debugbreak();
    }
    pitch = mapped.RowPitch;
    return mapped.pData;
}
}
namespace NRadEngine {
void CGSurfaceManager::Unlock(SGReadbackTexture2D &texture)
{
    LEQ_TO_VK(Unlock_Vk(texture));
    CGS::MainThreadContext().data->Unmap(texture.data, 0);
}
}
namespace NRadEngine {
void *CGSurfaceManager::Lock(const SGReadbackBuffer &buffer)
{
    LEQ_TO_VK(Lock_Vk(buffer));
    D3D11_MAPPED_SUBRESOURCE mapped;
    CGS::MainThreadContext().data->Map(buffer.data, 0, D3D11_MAP_READ, 0, &mapped);
    if (!mapped.pData) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "The GPU or driver has crashed or become non-responsive"); } while (0);
        __debugbreak();
    }
    return mapped.pData;
}
}
namespace NRadEngine {
void CGSurfaceManager::Unlock(const SGReadbackBuffer &buffer)
{
    LEQ_TO_VK(Unlock_Vk(buffer));
    CGS::MainThreadContext().data->Unmap(buffer.data, 0);
}
}

namespace NRadEngine {
unsigned __int64 CGSurfaceManager::PresentDisplay(SGDisplay &display, unsigned __int64 buffer, EWindowMode windowmode)
{
    LEQ_TO_VK(PresentDisplay_Vk(display, buffer, windowmode));
    if (CGRenderConfig::VREnabled())
        return 0;
    IDXGISwapChain *swapchain = display.data;
    unsigned int interval = CGRenderConfig::SyncInterval();
    if (windowmode == eWindowed)
        interval = CMath::Min(interval, 1u);
    else
        interval = CMath::Min(interval, 2u);
    if (CGRenderConfig::VREnabled())
        interval = 0;
    unsigned int flags = 0;
    if (interval == 0 && windowmode != eFullScreen && gContext.flipmodelsupported)
        flags = 0x200;
    swapchain->Present(interval, flags);
    return 0;
}
}

namespace NRadEngine {
unsigned int CGSurfaceManager::GetTextureFormatSize(ETextureFormat format) { LEQ_TO_VK(GetTextureFormatSize_Vk(format)); return kTextureSize[format]; }
}

namespace NRadEngine {
void CGSurfaceManager::CopyImageToTarget(SGRenderTarget target, const char *filepath) {
    LEQ_TO_VK(CopyImageToTarget_Vk(target, filepath));
    if (!CSysFile::FileExists(filepath, 0))
        return;
    static ID3D11Resource *imagetexture;
    static CFixedStringT<512> imagepath;
    ID3D11Resource *rttexture = nullptr;
    target.data->GetResource(&rttexture);
    if (imagepath != filepath) {
        do {
            if (imagetexture) {
                imagetexture->Release();
                imagetexture = nullptr;
            }
        } while (0);
        D3D11_TEXTURE2D_DESC desc;
        static_cast<ID3D11Texture2D *>(rttexture)->GetDesc(&desc);
        wchar_t filepath_[260] = { 0 };
        const unsigned __int64 len = CMath::Min<unsigned __int64>(CSysString::Length(filepath), 260);
        for (unsigned __int64 i = 0; i < len; ++i)
            filepath_[i] = filepath[i];
        if (FAILED(DirectX::CreateWICTextureFromFileEx(gContext.device, filepath_, 0, D3D11_USAGE_IMMUTABLE, D3D11_BIND_SHADER_RESOURCE, 0, 0, true, &imagetexture, nullptr)))
            return;
        imagepath = filepath;
    }
    if (imagetexture)
        CGS::MainThreadContext().data->CopyResource(rttexture, imagetexture);
    do {
        if (imagetexture) {
            imagetexture->Release();
            imagetexture = nullptr;
        }
    } while (0);
    do {
        if (rttexture) {
            rttexture->Release();
            rttexture = nullptr;
        }
    } while (0);
}
}

namespace NRadEngine {
SGTextureData CGSurfaceManager::CreateCubeTexture(unsigned __int64 size, ETextureFormat fmt, unsigned __int64 nmips, const void *init, unsigned __int64 &memsize, unsigned __int64 arrayslices, unsigned int forcearraytexture, CAllocator &allocator, const char *name)
{
    LEQ_TO_VK(CreateCubeTexture_Vk(size, fmt, nmips, init, memsize, arrayslices, forcearraytexture, allocator, name));
    SGTextureData result;
    CreateTexture2D(result, size, size, memsize, fmt, nmips, 0, 0, 1, arrayslices, 0, 0, (EMSAAMode)0, (EEQAASamples)5, forcearraytexture, allocator, init, name);
    return result;
}
}

namespace NRadEngine {
SGTextureOutput CGSurfaceManager::CreateOutputTexture(SGTextureData tex, ETextureFormat format, const char *name) {
    LEQ_TO_VK(CreateOutputTexture_Vk(tex, format, name));
    ID3D11Resource *resource = NULL;
    tex.texture.data->GetResource(&resource);

    D3D11_TEXTURE2D_DESC texdesc;
    static_cast<ID3D11Texture2D *>(resource)->GetDesc(&texdesc);

    D3D11_UNORDERED_ACCESS_VIEW_DESC desc = {};
    desc.Format = (DXGI_FORMAT)kTextureFmt[format];
    if (texdesc.ArraySize > 1) {
        desc.ViewDimension = D3D11_UAV_DIMENSION_TEXTURE2DARRAY;
        desc.Texture2DArray.MipSlice = 0;
        desc.Texture2DArray.ArraySize = texdesc.ArraySize;
        desc.Texture2DArray.FirstArraySlice = 0;
    } else {
        desc.ViewDimension = D3D11_UAV_DIMENSION_TEXTURE2D;
        desc.Texture2D.MipSlice = 0;
    }

    ID3D11UnorderedAccessView *uav = NULL;
    gContext.device->CreateUnorderedAccessView(resource, &desc, &uav);
    resource->Release();

    if (name != NULL) {
        SetDebugName(uav, name);
    }

    SGTextureOutput output;
    output.data = uav;
    return output;
}
}

namespace NRadEngine {
SGIndirectArgs CGSurfaceManager::CreateIndirectArgs(unsigned __int64 size, unsigned int useasbufferinput, unsigned int useasbufferoutput, CAllocator &allocator, const void *init, const char *name)
{
    LEQ_TO_VK(CreateIndirectArgs_Vk(size, useasbufferinput, useasbufferoutput, allocator, init, name));
    SGIndirectArgs result;
    D3D11_BUFFER_DESC desc;
    desc.BindFlags = 0;
    desc.ByteWidth = (unsigned int)size;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = D3D11_RESOURCE_MISC_DRAWINDIRECT_ARGS;
    desc.StructureByteStride = 0;
    desc.Usage = D3D11_USAGE_DEFAULT;
    if (useasbufferinput)
        desc.BindFlags |= D3D11_BIND_SHADER_RESOURCE;
    if (useasbufferoutput)
        desc.BindFlags |= D3D11_BIND_UNORDERED_ACCESS;
    D3D11_SUBRESOURCE_DATA srdata;
    srdata.pSysMem = init;
    srdata.SysMemPitch = 0;
    srdata.SysMemSlicePitch = 0;
    gContext.device->CreateBuffer(&desc, init ? &srdata : 0, &result.data);
    SetDebugName(result.data, name ? name : "Indirect Args Buffer");
    return result;
}
}

namespace NRadEngine {
SGBufferOutput CGSurfaceManager::CreateBufferOutputFromIndirectArgs(const SGIndirectArgs &args)
{
    LEQ_TO_VK(CreateBufferOutputFromIndirectArgs_Vk(args));
    SGBufferOutput result;
    D3D11_BUFFER_DESC desc;
    args.data->GetDesc(&desc);
    D3D11_UNORDERED_ACCESS_VIEW_DESC uavdesc;
    uavdesc.ViewDimension = D3D11_UAV_DIMENSION_BUFFER;
    uavdesc.Format = DXGI_FORMAT_R32_UINT;
    uavdesc.Buffer.FirstElement = 0;
    uavdesc.Buffer.NumElements = desc.ByteWidth / 4;
    uavdesc.Buffer.Flags = 0;
    gContext.device->CreateUnorderedAccessView(args.data, &uavdesc, &result.data);
    return result;
}
}
namespace NRadEngine {
void CGSurfaceManager::DestroyIndirectArgs(SGIndirectArgs &args)
{
    LEQ_TO_VK(DestroyIndirectArgs_Vk(args));
    if (args.data) { args.data->Release(); args.data = nullptr; }
}
}
