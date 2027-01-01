#ifdef LEQ_ANDROID
#include "leq_win.h"
#endif
#include "engine/libs/gs/cgtextureresource.h"
#include <d3d11.h>
#include "engine/libs/gs/cgs.h"
#include "engine/libs/gs/cgs_win_xb1.h"
#include "engine/libs/threading/cspinlock.h"
#include "engine/libs/threading/cspinlocker.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "externals/directxtex_february_2016/ddstextureloader/ddstextureloader.h"
#include "gs/leq_backend.h"
#ifdef LEQ_ANDROID
#include "leq_font.h"
#include "leq_mem.h"
#include "leq_platform.h"
#endif
namespace NRadEngine {
extern CGSContext gContext;
extern const unsigned __int64 kMaxTextureSizeWin;
static __declspec(align(64)) CSpinLock creationlock;
#ifdef LEQ_ANDROID
unsigned __int64 ActiveLanguage();  // ctranslatetext.cpp
#endif
#ifdef LEQ_BOTH
int CreateDeviceResource_Vk(SDeviceTextureReplaceDesc *);  // cgtextureresource_vk.cpp
#endif
int CreateDeviceResource(SDeviceTextureReplaceDesc *desc)
{
    LEQ_TO_VK(CreateDeviceResource_Vk(desc));
    CSpinLocker l_(creationlock, 0, 1);
    unsigned int maxtexturesize = 0;
    if (CMath::IsPowerOf2(desc->width) && CMath::IsPowerOf2(desc->height) && !desc->volumetexture)
        maxtexturesize = (unsigned int)kMaxTextureSizeWin;
    ID3D11Resource *resource = 0;
#ifdef LEQ_ANDROID
    HRESULT hr;
    const unsigned __int64 language = ::NLeq::FontSheetLanguage((unsigned __int64)(__int64)desc->name);
    if (language && language != ActiveLanguage()) {
        static const unsigned int clear = 0;
        const CD3D11_TEXTURE2D_DESC texdesc(DXGI_FORMAT_B8G8R8A8_UNORM, 1, 1, 1, 1, D3D11_BIND_SHADER_RESOURCE, D3D11_USAGE_IMMUTABLE);
        const D3D11_SUBRESOURCE_DATA pixel = {&clear, 4, 4};
        hr = gContext.device->CreateTexture2D(&texdesc, &pixel, (ID3D11Texture2D **)&resource);
    } else
        hr = DirectX::CreateDDSTextureFromMemory(gContext.device, 0, (const uint8_t *)desc->gpuaddr, desc->memsize, &resource, 0, maxtexturesize, 0);
#else
    HRESULT hr = DirectX::CreateDDSTextureFromMemory(gContext.device, 0, (const uint8_t *)desc->gpuaddr, desc->memsize, &resource, 0, maxtexturesize, 0);
#endif
#ifdef LEQ_ANDROID
    if (::NLeq::gMemTrack && desc->memsize >= 65536)
        ::NLeq::Log("TEXTURE %llu %llux%llu format %u %s%s", (unsigned long long)desc->memsize, (unsigned long long)desc->width, (unsigned long long)desc->height, (unsigned)desc->hdr.hdr10.dxgiformat, desc->name.String(),
                    language && language != ActiveLanguage() ? " skipped" : "");
#endif
    if (FAILED(hr))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgtextureresource_win7.cpp", 52, RAD_SYM("RAD:CODE ERROR"),
            "Error creating a D3D texture from memory for resource '%s' (0x%X)", desc->name.String(), hr);
    D3D11_SHADER_RESOURCE_VIEW_DESC *srvdesc = 0;
    D3D11_SHADER_RESOURCE_VIEW_DESC arraydesc;
    if (desc->createasarray) {
        arraydesc.Format = (DXGI_FORMAT)desc->hdr.hdr10.dxgiformat;
        arraydesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DARRAY;
        arraydesc.Texture2DArray.MostDetailedMip = 0;
        arraydesc.Texture2DArray.MipLevels = desc->mipcount;
        arraydesc.Texture2DArray.FirstArraySlice = 0;
        arraydesc.Texture2DArray.ArraySize = desc->hdr.hdr10.arraysize;
        srvdesc = &arraydesc;
    }
    ID3D11ShaderResourceView *srv = 0;
    gContext.device->CreateShaderResourceView(resource, srvdesc, &srv);
    resource->Release();
    desc->native.texture.data = srv;
    return 0;
}
}
