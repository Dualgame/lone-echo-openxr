#ifndef RAD_ASSERT_LOG
#define RAD_ASSERT_LOG(cond) do { do { } while (0); } while (0)
#endif
#include "essentials/cmemorycontext.h"
#include "engine/libs/gs/data/cgvertexformat.h"
#include "engine/libs/threading/cspinlocker.h"
#include "engine/libs/error/errormacros.h"

#include "gs/cgstatecache_win7.h"
#include "gs/cgs_win_xb1.h"
#include <d3d11.h>
#include "engine/libs/gs/cgtables_win7.h"
#include <float.h>
#include "threading/cspinlocker.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "gs/cgrawinterface.h"
#include "gs/gstypes_win7.h"
#include "threading/cspinlockptr.h"
#include "error/errormacros.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/gs/cgrasterizerstate.h"
#include "engine/libs/gs/cgshaderset.h"
#include "engine/libs/gs/cgdepthstencilstate.h"
#include "gs/leq_backend.h"
namespace NRadEngine {
 extern CGSContext gContext;}
namespace NRadEngine {
extern CGSContext gContext;
}

namespace NRadEngine {

static ID3D11InputLayout *MakeInputLayout(const CGVertexFormat &fmt, const void *vsbytecode, unsigned int bytecodesize) {
    D3D11_INPUT_ELEMENT_DESC inputelems[36];
    const unsigned int numelems = (unsigned int)fmt.CountUsed();
    unsigned int inputelemcount = 0;
    for (unsigned int i = 0; i < numelems; ++i) {
        CGVertexFormat::SVertexElement elem;
        fmt.GetElement(i, elem);
        if (elem.usage == CGVertexFormat::eNeverUsage)
            continue;
        D3D11_INPUT_ELEMENT_DESC &desc = inputelems[inputelemcount++];
        desc.SemanticName = CGVertexFormat::kUsageSemantics[elem.usage];
        desc.SemanticIndex = elem.slot;
        desc.Format = (DXGI_FORMAT)kTextureFmt[CGVertexFormat::GetBufferFormat((CGVertexFormat::EType)elem.type, elem.count)];
        desc.InputSlot = elem.stream;
        desc.InputSlotClass = elem.instancerate > 0 ? D3D11_INPUT_PER_INSTANCE_DATA : D3D11_INPUT_PER_VERTEX_DATA;
        desc.InstanceDataStepRate = elem.instancerate;
        desc.AlignedByteOffset = elem.offset;
    }
    RAD_ASSERT_LOG(inputelemcount <= 36);
    ID3D11InputLayout *inputlayout = nullptr;
    gContext.device->CreateInputLayout(inputelems, inputelemcount, vsbytecode, bytecodesize, &inputlayout);
    return inputlayout;
}
}

namespace NRadEngine {
static ID3D11SamplerState *MakeSamplerState(const SSamplerData &sampler)
{
    D3D11_SAMPLER_DESC desc;
    if (sampler.maxaniso > 1) {
        desc.Filter = D3D11_FILTER_ANISOTROPIC;
    } else {
        const unsigned int filter = kFilterModes[sampler.minfilter][sampler.maxfilter][sampler.filtermips];
        RAD_ASSERT_LOG(filter != (unsigned int)-1);
        desc.Filter = (D3D11_FILTER)filter;
    }
    desc.AddressU = (D3D11_TEXTURE_ADDRESS_MODE)kSamplerAddress[sampler.wraps];
    desc.AddressV = (D3D11_TEXTURE_ADDRESS_MODE)kSamplerAddress[sampler.wrapt];
    desc.AddressW = (D3D11_TEXTURE_ADDRESS_MODE)kSamplerAddress[sampler.wrapr];
    desc.MipLODBias = sampler.bias;
    desc.MaxAnisotropy = sampler.maxaniso;
    desc.ComparisonFunc = D3D11_COMPARISON_ALWAYS;
    desc.BorderColor[0] = 0.0f;
    desc.BorderColor[1] = 0.0f;
    desc.BorderColor[2] = 0.0f;
    desc.BorderColor[3] = 0.0f;
    desc.MinLOD = (float)sampler.minlod;
    desc.MaxLOD = (float)sampler.maxlod;
    ID3D11SamplerState *state = nullptr;
    do {
        HRESULT hr_ = gContext.device->CreateSamplerState(&desc, &state);
        do { RAD_ASSERT(SUCCEEDED(hr_)); } while (0);
    } while (0);
    return state;
}
}

namespace NRadEngine {
static ID3D11RasterizerState *MakeRasterizerState(const SGRasterizerStateDesc &statedesc)
{
    D3D11_RASTERIZER_DESC rsdesc;
    rsdesc.FillMode = statedesc.wireframe ? D3D11_FILL_WIREFRAME : D3D11_FILL_SOLID;
    rsdesc.CullMode = (D3D11_CULL_MODE)kCullingMode[statedesc.cullmode];
    rsdesc.FrontCounterClockwise = 1;
    rsdesc.DepthBias = statedesc.depthbias;
    rsdesc.DepthBiasClamp = 0.0f;
    rsdesc.SlopeScaledDepthBias = 0.0f;
    rsdesc.DepthClipEnable = statedesc.enablezclip;
    rsdesc.ScissorEnable = 1;
    rsdesc.MultisampleEnable = 1;
    rsdesc.AntialiasedLineEnable = 0;
    ID3D11RasterizerState *rstate = nullptr;
    do {
        HRESULT hr_ = gContext.device->CreateRasterizerState(&rsdesc, &rstate);
        do { RAD_ASSERT(SUCCEEDED(hr_)); } while (0);
    } while (0);
    return rstate;
}
}

namespace NRadEngine {
CGStateCache::CGStateCache()
    : inputlayouts(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , rasterizerstates(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , depthstencilstates(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , samplerstates(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , vertexshaders(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , hullshaders(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , domainshaders(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , geometryshaders(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , pixelshaders(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , shadowstate(0) {}
}

NRadEngine::CGStateCache::~CGStateCache() {}

void NRadEngine::CGStateCache::Initialize()
{
    LEQ_TO_VK(Initialize_Vk());
    D3D11_SAMPLER_DESC desc;
    desc.Filter = D3D11_FILTER_COMPARISON_MIN_MAG_MIP_POINT;
    desc.AddressU = D3D11_TEXTURE_ADDRESS_BORDER;
    desc.AddressV = D3D11_TEXTURE_ADDRESS_BORDER;
    desc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    desc.MipLODBias = 0.0f;
    desc.MaxAnisotropy = 1;
    desc.ComparisonFunc = D3D11_COMPARISON_LESS_EQUAL;
    desc.BorderColor[3] = 1.0f;
    desc.BorderColor[2] = 1.0f;
    desc.BorderColor[1] = 1.0f;
    desc.BorderColor[0] = 1.0f;
    desc.MinLOD = 0.0f;
    desc.MaxLOD = FLT_MAX;

    gContext.device->CreateSamplerState(&desc, &shadowstate);
}

namespace NRadEngine {
void NRadEngine::CGStateCache::Shutdown()
{
    LEQ_TO_VK(Shutdown_Vk());
    {
        CSpinLocker l_(lock, 0, 1);

        for (unsigned __int64 i = 0; i < inputlayouts.Used(); ++i) {
            if (inputlayouts.GetValue(i)) {
                inputlayouts.GetValue(i)->Release();
                inputlayouts.GetValue(i) = nullptr;
            }
        }
        inputlayouts.RemoveAll();
        inputlayouts.SetSorted();
    }

    for (unsigned __int64 i = 0; i < rasterizerstates.Used(); ++i) {
        if (rasterizerstates.GetValue(i)) {
            rasterizerstates.GetValue(i)->Release();
            rasterizerstates.GetValue(i) = nullptr;
        }
    }
    rasterizerstates.RemoveAll();
    rasterizerstates.SetSorted();

    for (unsigned __int64 i = 0; i < depthstencilstates.Used(); ++i) {
        if (depthstencilstates.GetValue(i)) {
            depthstencilstates.GetValue(i)->Release();
            depthstencilstates.GetValue(i) = nullptr;
        }
    }
    depthstencilstates.RemoveAll();
    depthstencilstates.SetSorted();

    for (unsigned __int64 i = 0; i < samplerstates.Used(); ++i) {
        if (samplerstates.GetValue(i)) {
            samplerstates.GetValue(i)->Release();
            samplerstates.GetValue(i) = nullptr;
        }
    }
    samplerstates.RemoveAll();
    samplerstates.SetSorted();

    if (shadowstate) {
        shadowstate->Release();
        shadowstate = nullptr;
    }
}
}

namespace NRadEngine {
ID3D11InputLayout *CGStateCache::GetInputLayout(const CGVertexFormat &fmt, const void *vsbytecode, unsigned int bytecodesize, CSymbol64 arg3, unsigned int arg4, unsigned int bytecodehash) {
    LEQ_TO_VK(GetInputLayout_Vk(fmt, vsbytecode, bytecodesize, arg3, arg4, bytecodehash));
    SInputLayoutKey key;
    key.vfmthash = fmt.FormatID();
    key.bytecodehash = bytecodehash;
    CSpinLocker l_(lock, 0, 1);
    unsigned __int64 index = 0xffffffffffffffff;
    const unsigned int found = inputlayouts.FindKey(key, index);
    if (found)
        return inputlayouts.GetValue(index);
    ID3D11InputLayout *inputlayout = MakeInputLayout(fmt, vsbytecode, bytecodesize);
    inputlayouts.AddKeyAtIndex(key, inputlayout, index);
    return inputlayout;
}
}
namespace NRadEngine {
unsigned __int64 MakeRasterizerHash(const SGRasterizerStateDesc &);
}

namespace NRadEngine {
ID3D11RasterizerState *CGStateCache::GetRasterizerState(const SGRasterizerStateDesc &state, unsigned __int64 *rethash)
{
    LEQ_TO_VK(GetRasterizerState_Vk(state, rethash));
    const unsigned __int64 hash = MakeRasterizerHash(state);
    unsigned __int64 index = (unsigned __int64)-1;
    unsigned int found = rasterizerstates.FindKey(hash, index);
    if (found) {
        if (rethash)
            *rethash = hash;
        return rasterizerstates.GetValue(index);
    }
    ID3D11RasterizerState *rstate = MakeRasterizerState(state);
    rasterizerstates.AddKeyAtIndex(hash, rstate, index);
    if (rethash)
        *rethash = hash;
    return rstate;
}
}
namespace NRadEngine {
unsigned __int64 MakeSamplerHash(const SSamplerData &);
}

namespace NRadEngine {
ID3D11SamplerState *CGStateCache::GetSamplerState(const SSamplerData &sampler, unsigned __int64 *rethash)
{
    LEQ_TO_VK(GetSamplerState_Vk(sampler, rethash));
    const unsigned __int64 hash = MakeSamplerHash(sampler);
    unsigned __int64 index = (unsigned __int64)-1;
    unsigned int found = samplerstates.FindKey(hash, index);
    if (found) {
        if (rethash)
            *rethash = hash;
        return samplerstates.GetValue(index);
    }
    ID3D11SamplerState *samplerstate = MakeSamplerState(sampler);
    samplerstates.AddKeyAtIndex(hash, samplerstate, index);
    if (rethash)
        *rethash = hash;
    return samplerstate;
}
}

namespace NRadEngine {
int CGStateCache::GetVertexShader(void *data, unsigned __int64 size, unsigned int bytecodehash, SGVertexShader &shader, unsigned int &created)
{
    LEQ_TO_VK(GetVertexShader_Vk(data, size, bytecodehash, shader, created));
    CSpinLocker l_(lock, 0, 1);
    unsigned __int64 index;
    unsigned int found = vertexshaders.FindKey(bytecodehash, index);
    if (found) {
        SRefCountedShader<ID3D11VertexShader> &entry = vertexshaders.GetValue(index);
        ++entry.refcount;
        shader.data = entry.shader;
        shader.vsbytecode = data;
        shader.bytecodesize = (unsigned int)size;
        shader.bytecodehash = bytecodehash;
        created = 0;
    } else {
        RAD_RETURN_ON_ERROR(CGRawInterface::CreateVertexShader(data, size, NULL, 0, NULL, 0xffffffff, shader));
        SRefCountedShader<ID3D11VertexShader> value;
        value.shader = shader.data;
        value.refcount = 1;
        shader.bytecodehash = bytecodehash;
        vertexshaders.AddKeyAtIndex(bytecodehash, value, index);
        created = 1;
    }
    return 0;
}
}

namespace NRadEngine {
int CGStateCache::GetHullShader(void *data, unsigned __int64 size, unsigned int bytecodehash, SGHullShader &shader, unsigned int &created)
{
    LEQ_TO_VK(GetHullShader_Vk(data, size, bytecodehash, shader, created));
    CSpinLocker l_(lock, 0, 1);
    unsigned __int64 index;
    unsigned int found = hullshaders.FindKey(bytecodehash, index);
    if (found) {
        SRefCountedShader<ID3D11HullShader> &entry = hullshaders.GetValue(index);
        ++entry.refcount;
        shader.data = entry.shader;
        created = 0;
    } else {
        RAD_RETURN_ON_ERROR(CGRawInterface::CreateHullShader(data, size, NULL, 0, NULL, 0xffffffff, shader));
        SRefCountedShader<ID3D11HullShader> value;
        value.shader = shader.data;
        value.refcount = 1;
        hullshaders.AddKeyAtIndex(bytecodehash, value, index);
        created = 1;
    }
    return 0;
}
}

namespace NRadEngine {
int CGStateCache::GetDomainShader(void *data, unsigned __int64 size, unsigned int bytecodehash, SGDomainShader &shader, unsigned int &created)
{
    LEQ_TO_VK(GetDomainShader_Vk(data, size, bytecodehash, shader, created));
    CSpinLocker l_(lock, 0, 1);
    unsigned __int64 index;
    unsigned int found = domainshaders.FindKey(bytecodehash, index);
    if (found) {
        SRefCountedShader<ID3D11DomainShader> &entry = domainshaders.GetValue(index);
        ++entry.refcount;
        shader.data = entry.shader;
        created = 0;
    } else {
        RAD_RETURN_ON_ERROR(CGRawInterface::CreateDomainShader(data, size, NULL, 0, NULL, 0xffffffff, shader));
        SRefCountedShader<ID3D11DomainShader> value;
        value.shader = shader.data;
        value.refcount = 1;
        domainshaders.AddKeyAtIndex(bytecodehash, value, index);
        created = 1;
    }
    return 0;
}
}

namespace NRadEngine {
int CGStateCache::GetGeometryShader(void *data, unsigned __int64 size, unsigned int bytecodehash, SGGeometryShader &shader, unsigned int &created)
{
    LEQ_TO_VK(GetGeometryShader_Vk(data, size, bytecodehash, shader, created));
    CSpinLocker l_(lock, 0, 1);
    unsigned __int64 index;
    unsigned int found = geometryshaders.FindKey(bytecodehash, index);
    if (found) {
        SRefCountedShader<ID3D11GeometryShader> &entry = geometryshaders.GetValue(index);
        ++entry.refcount;
        shader.data = entry.shader;
        created = 0;
    } else {
        RAD_RETURN_ON_ERROR(CGRawInterface::CreateGeometryShader(data, size, NULL, 0, NULL, 0xffffffff, shader));
        SRefCountedShader<ID3D11GeometryShader> value;
        value.shader = shader.data;
        value.refcount = 1;
        geometryshaders.AddKeyAtIndex(bytecodehash, value, index);
        created = 1;
    }
    return 0;
}
}

namespace NRadEngine {
int CGStateCache::GetPixelShader(void *data, unsigned __int64 size, unsigned int bytecodehash, SGPixelShader &shader, unsigned int &created)
{
    LEQ_TO_VK(GetPixelShader_Vk(data, size, bytecodehash, shader, created));
    CSpinLocker l_(lock, 0, 1);
    unsigned __int64 index;
    unsigned int found = pixelshaders.FindKey(bytecodehash, index);
    if (found) {
        SRefCountedShader<ID3D11PixelShader> &entry = pixelshaders.GetValue(index);
        ++entry.refcount;
        shader.data = entry.shader;
        created = 0;
    } else {
        CTable<unsigned int> dummyusage;
        RAD_RETURN_ON_ERROR(CGRawInterface::CreatePixelShader(data, size, NULL, 0, NULL, 0xffffffff, dummyusage, shader));
        SRefCountedShader<ID3D11PixelShader> value;
        value.shader = shader.data;
        value.refcount = 1;
        pixelshaders.AddKeyAtIndex(bytecodehash, value, index);
        created = 1;
    }
    return 0;
}
}

namespace NRadEngine {
unsigned __int64 MakeDepthStencilHash(const SGDepthStencilStateDesc &);

static ID3D11DepthStencilState *MakeDepthStencilState(const SGDepthStencilStateDesc &statedesc)
{
    D3D11_DEPTH_STENCIL_DESC dsdesc;
    dsdesc.DepthEnable = statedesc.depthtest;
    dsdesc.DepthWriteMask = statedesc.depthwrite ? D3D11_DEPTH_WRITE_MASK_ALL : D3D11_DEPTH_WRITE_MASK_ZERO;
    dsdesc.DepthFunc = (D3D11_COMPARISON_FUNC)kTestFunc[statedesc.depthtestfunc];
    dsdesc.StencilEnable = statedesc.stencilmode == SGDepthStencilStateDesc::eStencilOneSided || statedesc.stencilmode == SGDepthStencilStateDesc::eStencilTwoSided;
    dsdesc.StencilReadMask = statedesc.readmask;
    dsdesc.StencilWriteMask = statedesc.writemask;

    const SGStencilStateDesc &front = statedesc.frontstencilstate;
    dsdesc.FrontFace.StencilPassOp = (D3D11_STENCIL_OP)kStencilOp[front.passop];
    dsdesc.FrontFace.StencilDepthFailOp = (D3D11_STENCIL_OP)kStencilOp[front.depthfailop];
    dsdesc.FrontFace.StencilFailOp = (D3D11_STENCIL_OP)kStencilOp[front.failop];
    dsdesc.FrontFace.StencilFunc = (D3D11_COMPARISON_FUNC)kTestFunc[front.func];

    const SGStencilStateDesc &back = statedesc.backstencilstate;
    dsdesc.BackFace.StencilPassOp = (D3D11_STENCIL_OP)kStencilOp[back.passop];
    dsdesc.BackFace.StencilDepthFailOp = (D3D11_STENCIL_OP)kStencilOp[back.depthfailop];
    dsdesc.BackFace.StencilFailOp = (D3D11_STENCIL_OP)kStencilOp[back.failop];
    dsdesc.BackFace.StencilFunc = (D3D11_COMPARISON_FUNC)kTestFunc[back.func];

    ID3D11DepthStencilState *dsstate = nullptr;
    do {
        HRESULT hr_ = gContext.device->CreateDepthStencilState(&dsdesc, &dsstate);
        do { RAD_ASSERT(SUCCEEDED(hr_)); } while (0);
    } while (0);
    return dsstate;
}
}

namespace NRadEngine {
ID3D11DepthStencilState *CGStateCache::GetDepthStencilState(const SGDepthStencilStateDesc &state, unsigned __int64 *rethash)
{
    LEQ_TO_VK(GetDepthStencilState_Vk(state, rethash));
    const unsigned __int64 hash = MakeDepthStencilHash(state);
    unsigned __int64 index = (unsigned __int64)-1;
    unsigned int found = depthstencilstates.FindKey(hash, index);
    if (found) {
        if (rethash)
            *rethash = hash;
        return depthstencilstates.GetValue(index);
    }
    ID3D11DepthStencilState *dsstate = MakeDepthStencilState(state);
    depthstencilstates.AddKeyAtIndex(hash, dsstate, index);
    if (rethash)
        *rethash = hash;
    return dsstate;
}
}

namespace NRadEngine {
template <class T> static unsigned __int64 ReleaseCachedShader(CSpinLockPtr &lock, CMap<unsigned int, SRefCountedShader<T> > &shadermap, unsigned int hash) {
    CSpinLocker l_(lock, 0, 1);
    unsigned __int64 index = (unsigned __int64)-1;
    const unsigned int found = shadermap.FindKey(hash, index);
    RAD_ASSERT_LOG(found);
    const unsigned __int64 refcount = --shadermap.GetValue(index).refcount;
    if (refcount == 0)
        shadermap.RemoveKeyAt(hash, index);
    return refcount;
}
}

namespace NRadEngine {
void CGStateCache::ReleaseVertexShader(unsigned int bytecodehash, SGVertexShader &shader) {
    LEQ_TO_VK(ReleaseVertexShader_Vk(bytecodehash, shader));
    unsigned __int64 refcount = ReleaseCachedShader<ID3D11VertexShader>(lock, vertexshaders, bytecodehash);
    if (refcount == 0)
        CGRawInterface::DestroyVertexShader(shader);
}
}

namespace NRadEngine {
void CGStateCache::ReleaseHullShader(unsigned int bytecodehash, SGHullShader &shader) {
    LEQ_TO_VK(ReleaseHullShader_Vk(bytecodehash, shader));
    unsigned __int64 refcount = ReleaseCachedShader<ID3D11HullShader>(lock, hullshaders, bytecodehash);
    if (refcount == 0)
        CGRawInterface::DestroyHullShader(shader);
}
}
namespace NRadEngine {
void CGStateCache::ReleaseDomainShader(unsigned int hash, SGDomainShader &shader) {
    LEQ_TO_VK(ReleaseDomainShader_Vk(hash, shader));
    if (ReleaseCachedShader(lock, domainshaders, hash) == 0)
        CGRawInterface::DestroyDomainShader(shader);
}
}

namespace NRadEngine {
void CGStateCache::ReleaseGeometryShader(unsigned int bytecodehash, SGGeometryShader &shader) {
    LEQ_TO_VK(ReleaseGeometryShader_Vk(bytecodehash, shader));
    unsigned __int64 refcount = ReleaseCachedShader<ID3D11GeometryShader>(lock, geometryshaders, bytecodehash);
    if (refcount == 0)
        CGRawInterface::DestroyGeometryShader(shader);
}
}

namespace NRadEngine {
void CGStateCache::ReleasePixelShader(unsigned int bytecodehash, SGPixelShader &shader) {
    LEQ_TO_VK(ReleasePixelShader_Vk(bytecodehash, shader));
    unsigned __int64 refcount = ReleaseCachedShader<ID3D11PixelShader>(lock, pixelshaders, bytecodehash);
    if (refcount == 0)
        CGRawInterface::DestroyPixelShader(shader);
}
}
