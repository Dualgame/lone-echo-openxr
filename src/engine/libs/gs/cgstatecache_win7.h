#pragma once

#include "engine/libs/containers/cmap.h"
#include "engine/libs/threading/cspinlockptr.h"
#include <stddef.h>
namespace NRadEngine { struct SInputLayoutKey; }
struct ID3D11InputLayout;
struct ID3D11RasterizerState;
struct ID3D11DepthStencilState;
struct ID3D11SamplerState;
namespace NRadEngine { template <class T0> struct SRefCountedShader; }
struct ID3D11VertexShader;
struct ID3D11HullShader;
struct ID3D11DomainShader;
struct ID3D11GeometryShader;
struct ID3D11PixelShader;
namespace NRadEngine { class CGVertexFormat; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SGRasterizerStateDesc; }
namespace NRadEngine { struct SGDepthStencilStateDesc; }
namespace NRadEngine { struct SSamplerData; }
namespace NRadEngine { struct SGVertexShader; }
namespace NRadEngine { struct SGHullShader; }
namespace NRadEngine { struct SGDomainShader; }
namespace NRadEngine { struct SGGeometryShader; }
namespace NRadEngine { struct SGPixelShader; }
namespace NRadEngine {
struct SInputLayoutKey {
public:
    unsigned __int64 vfmthash;
    unsigned __int64 bytecodehash;
};
}
static_assert(sizeof(::NRadEngine::SInputLayoutKey) == 16, "sizeof NRadEngine::SInputLayoutKey");
static_assert(offsetof(::NRadEngine::SInputLayoutKey, vfmthash) == 0, "offsetof NRadEngine::SInputLayoutKey::vfmthash");
static_assert(offsetof(::NRadEngine::SInputLayoutKey, bytecodehash) == 8, "offsetof NRadEngine::SInputLayoutKey::bytecodehash");
namespace NRadEngine {
class CGStateCache {
public:
    ::NRadEngine::CMap<::NRadEngine::SInputLayoutKey,::ID3D11InputLayout *> inputlayouts;
    ::NRadEngine::CMap<unsigned __int64,::ID3D11RasterizerState *> rasterizerstates;
    ::NRadEngine::CMap<unsigned __int64,::ID3D11DepthStencilState *> depthstencilstates;
    ::NRadEngine::CMap<unsigned __int64,::ID3D11SamplerState *> samplerstates;
    ::NRadEngine::CMap<unsigned int,::NRadEngine::SRefCountedShader<::ID3D11VertexShader> > vertexshaders;
    ::NRadEngine::CMap<unsigned int,::NRadEngine::SRefCountedShader<::ID3D11HullShader> > hullshaders;
    ::NRadEngine::CMap<unsigned int,::NRadEngine::SRefCountedShader<::ID3D11DomainShader> > domainshaders;
    ::NRadEngine::CMap<unsigned int,::NRadEngine::SRefCountedShader<::ID3D11GeometryShader> > geometryshaders;
    ::NRadEngine::CMap<unsigned int,::NRadEngine::SRefCountedShader<::ID3D11PixelShader> > pixelshaders;
    ::ID3D11SamplerState * shadowstate;
    ::NRadEngine::CSpinLockPtr lock;
    CGStateCache();
    ~CGStateCache();
    void Initialize();
    void Shutdown();
    ::ID3D11InputLayout * GetInputLayout(const ::NRadEngine::CGVertexFormat &, const void *, unsigned int, ::NRadEngine::CSymbol64, unsigned int, unsigned int);
    ::ID3D11RasterizerState * GetRasterizerState(const ::NRadEngine::SGRasterizerStateDesc &, unsigned __int64 *);
    ::ID3D11DepthStencilState * GetDepthStencilState(const ::NRadEngine::SGDepthStencilStateDesc &, unsigned __int64 *);
    ::ID3D11SamplerState * GetSamplerState(const ::NRadEngine::SSamplerData &, unsigned __int64 *);
    ::ID3D11SamplerState * GetShadowSamplerState();
    int GetVertexShader(void *, unsigned __int64, unsigned int, ::NRadEngine::SGVertexShader &, unsigned int &);
    int GetHullShader(void *, unsigned __int64, unsigned int, ::NRadEngine::SGHullShader &, unsigned int &);
    int GetDomainShader(void *, unsigned __int64, unsigned int, ::NRadEngine::SGDomainShader &, unsigned int &);
    int GetGeometryShader(void *, unsigned __int64, unsigned int, ::NRadEngine::SGGeometryShader &, unsigned int &);
    int GetPixelShader(void *, unsigned __int64, unsigned int, ::NRadEngine::SGPixelShader &, unsigned int &);
    void ReleaseVertexShader(unsigned int, ::NRadEngine::SGVertexShader &);
    void ReleaseHullShader(unsigned int, ::NRadEngine::SGHullShader &);
    void ReleaseDomainShader(unsigned int, ::NRadEngine::SGDomainShader &);
    void ReleaseGeometryShader(unsigned int, ::NRadEngine::SGGeometryShader &);
    void ReleasePixelShader(unsigned int, ::NRadEngine::SGPixelShader &);
#ifndef LEQ_ANDROID  // the Vulkan twins (leq_backend.h)
    void Initialize_Vk();
    void Shutdown_Vk();
    ::ID3D11InputLayout * GetInputLayout_Vk(const ::NRadEngine::CGVertexFormat &, const void *, unsigned int, ::NRadEngine::CSymbol64, unsigned int, unsigned int);
    ::ID3D11RasterizerState * GetRasterizerState_Vk(const ::NRadEngine::SGRasterizerStateDesc &, unsigned __int64 *);
    ::ID3D11DepthStencilState * GetDepthStencilState_Vk(const ::NRadEngine::SGDepthStencilStateDesc &, unsigned __int64 *);
    ::ID3D11SamplerState * GetSamplerState_Vk(const ::NRadEngine::SSamplerData &, unsigned __int64 *);
    int GetVertexShader_Vk(void *, unsigned __int64, unsigned int, ::NRadEngine::SGVertexShader &, unsigned int &);
    int GetHullShader_Vk(void *, unsigned __int64, unsigned int, ::NRadEngine::SGHullShader &, unsigned int &);
    int GetDomainShader_Vk(void *, unsigned __int64, unsigned int, ::NRadEngine::SGDomainShader &, unsigned int &);
    int GetGeometryShader_Vk(void *, unsigned __int64, unsigned int, ::NRadEngine::SGGeometryShader &, unsigned int &);
    int GetPixelShader_Vk(void *, unsigned __int64, unsigned int, ::NRadEngine::SGPixelShader &, unsigned int &);
    void ReleaseVertexShader_Vk(unsigned int, ::NRadEngine::SGVertexShader &);
    void ReleaseHullShader_Vk(unsigned int, ::NRadEngine::SGHullShader &);
    void ReleaseDomainShader_Vk(unsigned int, ::NRadEngine::SGDomainShader &);
    void ReleaseGeometryShader_Vk(unsigned int, ::NRadEngine::SGGeometryShader &);
    void ReleasePixelShader_Vk(unsigned int, ::NRadEngine::SGPixelShader &);
#endif
};
}
static_assert(sizeof(::NRadEngine::CGStateCache) == 600, "sizeof NRadEngine::CGStateCache");
static_assert(offsetof(::NRadEngine::CGStateCache, inputlayouts) == 0, "offsetof NRadEngine::CGStateCache::inputlayouts");
static_assert(offsetof(::NRadEngine::CGStateCache, rasterizerstates) == 64, "offsetof NRadEngine::CGStateCache::rasterizerstates");
static_assert(offsetof(::NRadEngine::CGStateCache, depthstencilstates) == 128, "offsetof NRadEngine::CGStateCache::depthstencilstates");
static_assert(offsetof(::NRadEngine::CGStateCache, samplerstates) == 192, "offsetof NRadEngine::CGStateCache::samplerstates");
static_assert(offsetof(::NRadEngine::CGStateCache, vertexshaders) == 256, "offsetof NRadEngine::CGStateCache::vertexshaders");
static_assert(offsetof(::NRadEngine::CGStateCache, hullshaders) == 320, "offsetof NRadEngine::CGStateCache::hullshaders");
static_assert(offsetof(::NRadEngine::CGStateCache, domainshaders) == 384, "offsetof NRadEngine::CGStateCache::domainshaders");
static_assert(offsetof(::NRadEngine::CGStateCache, geometryshaders) == 448, "offsetof NRadEngine::CGStateCache::geometryshaders");
static_assert(offsetof(::NRadEngine::CGStateCache, pixelshaders) == 512, "offsetof NRadEngine::CGStateCache::pixelshaders");
static_assert(offsetof(::NRadEngine::CGStateCache, shadowstate) == 576, "offsetof NRadEngine::CGStateCache::shadowstate");
static_assert(offsetof(::NRadEngine::CGStateCache, lock) == 584, "offsetof NRadEngine::CGStateCache::lock");

namespace NRadEngine {
inline unsigned int operator>(const SInputLayoutKey &a, const SInputLayoutKey &b) {
    if (a.vfmthash != b.vfmthash)
        return a.vfmthash > b.vfmthash;
    else if (a.bytecodehash != b.bytecodehash)
        return a.bytecodehash > b.bytecodehash;
    return 0;
}
inline unsigned int operator<(const SInputLayoutKey &a, const SInputLayoutKey &b) { return b > a; }
}

namespace NRadEngine {
template <class T> struct SRefCountedShader {
    T *shader;
    unsigned __int64 refcount;
};
}
