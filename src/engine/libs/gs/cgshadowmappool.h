#pragma once

#include "engine/libs/essentials/csymbol64.h"

namespace NRadEngine {
static ::NRadEngine::CSymbol64 kShadowMap = RAD_SYM("k_shadow_map");
static ::NRadEngine::CSymbol64 kShadowMapCascade = RAD_SYM("k_shadow_map_cascade");
static ::NRadEngine::CSymbol64 kCascadeDepthMap0 = RAD_SYM("k_cascade_depth_map0");
static ::NRadEngine::CSymbol64 kTempCascadeEVSMTexture = RAD_SYM("k_temp_cascade_evsm_texture");
static ::NRadEngine::CSymbol64 kShadowDepthMap0 = RAD_SYM("k_shadow_depth_map0");
static ::NRadEngine::CSymbol64 kTempEVSMTexture = RAD_SYM("k_temp_evsm_texture");
}

#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cgdepthstencilstate.h"
#include "engine/libs/gs/cgengineuniforms.h"
#include "engine/libs/gs/cgrasterizerstate.h"
#include "engine/libs/gs/cgstandaloneshader.h"
#include "engine/libs/gs/gstypes_win7.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
namespace NRadEngine { class CGDepthBuffer; }
namespace NRadEngine { class CGRenderTexture; }
namespace NRadEngine { class CGLightInstance; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { struct SGShadowUniforms; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { class CGSComputeContext; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { class CGRenderTargetManager; }
namespace NRadEngine { class CGFullScreenEffectSettings; }
namespace NRadEngine { struct SGTexture; }
namespace NRadEngine {
class CGShadowMapPool {
public:
    struct SReductionBuffer {
    public:
        ::NRadEngine::CGBuffer buffer;
        ::NRadEngine::CFixedTable<::NRadEngine::SGReadbackBuffer,2> readbackbuffers;
    };
    static const float kMaxFilterSize;
    ::NRadEngine::CGDepthBuffer * cascadedepthmap[1];
    ::NRadEngine::CGRenderTexture * cascademap;
    ::NRadEngine::CGRenderTexture * tempcascadeevsm;
    ::NRadEngine::CGDepthBuffer * shadowdepthmap[1];
    ::NRadEngine::CGRenderTexture * shadowmap;
    ::NRadEngine::CGRenderTexture * tempevsm;
    ::NRadEngine::CFixedTable<::NRadEngine::CGLightInstance *,16> shadowlights;
    ::NRadEngine::CFixedTable<::NRadEngine::CGLightInstance *,16> cachedshadowlights;
    ::NRadEngine::CFixedTable<::NRadEngine::CGLightInstance *,16> cascadelights;
    RAD_LONG totalnumshadowlights;
    RAD_LONG totalnumcascadelights;
    unsigned __int64 warningframecounter;
    ::NRadEngine::CGLightInstance * tempshadowlights[16];
    ::NRadEngine::CGLightInstance * tempcascadelights[16];
    ::NRadEngine::CSimpleTable<::NRadEngine::C44Matrix> cascadeviewproj;
    ::NRadEngine::CSimpleTable<::NRadEngine::CGEngineUniforms<::NRadEngine::SGShadowUniforms> > uniforms;
    ::NRadEngine::CSimpleTable<::NRadEngine::C44Matrix> invcascademats;
    unsigned int activeshadowmapmask;
    ::NRadEngine::C3Vector lastprimarydirection;
    unsigned int primarydirlightchanged;
    unsigned int padding;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> depthreductioncs[3][2][2];
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> depthreductionclearcs[2];
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> depthreductionfinalpass;
    ::NRadEngine::CGDepthBuffer * depthbuffer;
    ::NRadEngine::CGBuffer reductionimmbuffer;
    unsigned __int64 currframe;
    unsigned __int64 nextframe;
    ::NRadEngine::CGBuffer reductioncbuffer;
    ::NRadEngine::CSimpleTable<::NRadEngine::CGShadowMapPool::SReductionBuffer> reductionbuffers;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGVertexShader> fullscreentrivs;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> evsmconvert[3];
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> evsmblurh[5];
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> evsmblurv[5];
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> evsmconvertcs[3];
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> evsmblurcsh[5];
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> evsmblurcsv[5];
    ::NRadEngine::CGBuffer evsmconstants;
    ::NRadEngine::CGRasterizerState rsstate;
    ::NRadEngine::CGDepthStencilState dsstate;
protected:
    unsigned int FindShadowLightCache(const ::NRadEngine::CGLightInstance *) const;
    void ThrottleShadowLights(::NRadEngine::CFlagsT<unsigned int,1> &);
    void ReadbackReducedDepth(unsigned __int64, ::NRadEngine::C3Vector &, ::NRadEngine::C3Vector &);
    void CalculateCascadePartitions(unsigned __int64, ::NRadEngine::C4Vector &, ::NRadEngine::C4Vector &, ::NRadEngine::C3Vector &, ::NRadEngine::C3Vector &);
    void ResizeShadowMaps();
    void ReduceDepthBufferPriv(::NRadEngine::CGSComputeContext &, unsigned __int64, unsigned __int64, unsigned __int64);
    void ConvertToEVSM(::NRadEngine::SGThreadContext &, ::NRadEngine::CGSComputeContext &, ::NRadEngine::CGDepthBuffer *, ::NRadEngine::CGRenderTexture *, ::NRadEngine::CGRenderTexture *, const ::NRadEngine::C3Vector &, unsigned int, float, float, float, float, float, float, unsigned int);
public:
    CGShadowMapPool();
    int Initialize(::NRadEngine::CGRenderTargetManager &);
    int Shutdown();
    void SubmitBegin();
    void SubmitEnd();
    void ReduceDepthBuffer(::NRadEngine::CGSComputeContext &, unsigned __int64);
    unsigned int AddShadowLight(::NRadEngine::CGLightInstance &);
    unsigned int AddCascadeLight(::NRadEngine::CGLightInstance &);
    void AssignShadowMapsToLights(const ::NRadEngine::CGLightInstance *);
    void SetupDirectionalShadow(unsigned __int64, const ::NRadEngine::CGLightInstance &);
    void ConvertCascadeToEVSM(::NRadEngine::SGThreadContext &, ::NRadEngine::CGSComputeContext &, unsigned __int64, unsigned int, unsigned int, float, unsigned __int64);
    void ConvertShadowMapToEVSM(::NRadEngine::SGThreadContext &, ::NRadEngine::CGSComputeContext &, unsigned int, unsigned int, float, float, float, float);
    static unsigned __int64 CurrentReadbackLatency();
    static unsigned int ShouldUpdateCascade(unsigned __int64);
    static unsigned int SDSMEnabled(const ::NRadEngine::CGFullScreenEffectSettings &);
    void UpdateBuffers();
    void UpdateUniforms(unsigned __int64);
    unsigned int CheckForResize();
    const ::NRadEngine::SGTexture & ShadowMapTexture() const;
    const ::NRadEngine::SGTexture & ShadowMapTexture(unsigned int) const;
    const ::NRadEngine::SGTexture & CascadeMapTexture() const;
    const ::NRadEngine::CFixedTable<::NRadEngine::CGLightInstance *,16> & ShadowLights() const;
    const ::NRadEngine::CFixedTable<::NRadEngine::CGLightInstance *,16> & CascadeLights() const;
    const ::NRadEngine::C44Matrix & CascadeViewProj(unsigned __int64, unsigned __int64, unsigned __int64) const;
    const ::NRadEngine::CGEngineUniforms<::NRadEngine::SGShadowUniforms> & ShadowUniforms(unsigned __int64) const;
    unsigned int ActiveShadowMapMask() const;
    static const unsigned __int64 CascadeCountForViewport(unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::CGShadowMapPool) == 2648, "sizeof NRadEngine::CGShadowMapPool");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, cascadedepthmap) == 0, "offsetof NRadEngine::CGShadowMapPool::cascadedepthmap");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, cascademap) == 8, "offsetof NRadEngine::CGShadowMapPool::cascademap");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, tempcascadeevsm) == 16, "offsetof NRadEngine::CGShadowMapPool::tempcascadeevsm");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, shadowdepthmap) == 24, "offsetof NRadEngine::CGShadowMapPool::shadowdepthmap");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, shadowmap) == 32, "offsetof NRadEngine::CGShadowMapPool::shadowmap");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, tempevsm) == 40, "offsetof NRadEngine::CGShadowMapPool::tempevsm");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, shadowlights) == 48, "offsetof NRadEngine::CGShadowMapPool::shadowlights");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, cachedshadowlights) == 184, "offsetof NRadEngine::CGShadowMapPool::cachedshadowlights");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, cascadelights) == 320, "offsetof NRadEngine::CGShadowMapPool::cascadelights");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, totalnumshadowlights) == 456, "offsetof NRadEngine::CGShadowMapPool::totalnumshadowlights");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, totalnumcascadelights) == 460, "offsetof NRadEngine::CGShadowMapPool::totalnumcascadelights");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, warningframecounter) == 464, "offsetof NRadEngine::CGShadowMapPool::warningframecounter");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, tempshadowlights) == 472, "offsetof NRadEngine::CGShadowMapPool::tempshadowlights");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, tempcascadelights) == 600, "offsetof NRadEngine::CGShadowMapPool::tempcascadelights");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, cascadeviewproj) == 728, "offsetof NRadEngine::CGShadowMapPool::cascadeviewproj");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, uniforms) == 760, "offsetof NRadEngine::CGShadowMapPool::uniforms");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, invcascademats) == 792, "offsetof NRadEngine::CGShadowMapPool::invcascademats");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, activeshadowmapmask) == 824, "offsetof NRadEngine::CGShadowMapPool::activeshadowmapmask");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, lastprimarydirection) == 828, "offsetof NRadEngine::CGShadowMapPool::lastprimarydirection");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, primarydirlightchanged) == 840, "offsetof NRadEngine::CGShadowMapPool::primarydirlightchanged");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, padding) == 844, "offsetof NRadEngine::CGShadowMapPool::padding");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, depthreductioncs) == 848, "offsetof NRadEngine::CGShadowMapPool::depthreductioncs");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, depthreductionclearcs) == 1232, "offsetof NRadEngine::CGShadowMapPool::depthreductionclearcs");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, depthreductionfinalpass) == 1296, "offsetof NRadEngine::CGShadowMapPool::depthreductionfinalpass");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, depthbuffer) == 1328, "offsetof NRadEngine::CGShadowMapPool::depthbuffer");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, reductionimmbuffer) == 1336, "offsetof NRadEngine::CGShadowMapPool::reductionimmbuffer");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, currframe) == 1384, "offsetof NRadEngine::CGShadowMapPool::currframe");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, nextframe) == 1392, "offsetof NRadEngine::CGShadowMapPool::nextframe");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, reductioncbuffer) == 1400, "offsetof NRadEngine::CGShadowMapPool::reductioncbuffer");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, reductionbuffers) == 1448, "offsetof NRadEngine::CGShadowMapPool::reductionbuffers");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, fullscreentrivs) == 1480, "offsetof NRadEngine::CGShadowMapPool::fullscreentrivs");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, evsmconvert) == 1528, "offsetof NRadEngine::CGShadowMapPool::evsmconvert");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, evsmblurh) == 1624, "offsetof NRadEngine::CGShadowMapPool::evsmblurh");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, evsmblurv) == 1784, "offsetof NRadEngine::CGShadowMapPool::evsmblurv");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, evsmconvertcs) == 1944, "offsetof NRadEngine::CGShadowMapPool::evsmconvertcs");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, evsmblurcsh) == 2040, "offsetof NRadEngine::CGShadowMapPool::evsmblurcsh");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, evsmblurcsv) == 2200, "offsetof NRadEngine::CGShadowMapPool::evsmblurcsv");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, evsmconstants) == 2360, "offsetof NRadEngine::CGShadowMapPool::evsmconstants");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, rsstate) == 2408, "offsetof NRadEngine::CGShadowMapPool::rsstate");
static_assert(offsetof(::NRadEngine::CGShadowMapPool, dsstate) == 2576, "offsetof NRadEngine::CGShadowMapPool::dsstate");
static_assert(sizeof(::NRadEngine::CGShadowMapPool::SReductionBuffer) == 72, "sizeof NRadEngine::CGShadowMapPool::SReductionBuffer");
static_assert(offsetof(::NRadEngine::CGShadowMapPool::SReductionBuffer, buffer) == 0, "offsetof NRadEngine::CGShadowMapPool::SReductionBuffer::buffer");
static_assert(offsetof(::NRadEngine::CGShadowMapPool::SReductionBuffer, readbackbuffers) == 48, "offsetof NRadEngine::CGShadowMapPool::SReductionBuffer::readbackbuffers");

#include "engine/libs/gs/cgrendertexture.h"
namespace NRadEngine {
inline const SGTexture &CGShadowMapPool::ShadowMapTexture() const { return shadowmap->Texture(); }
inline const SGTexture &CGShadowMapPool::CascadeMapTexture() const { return cascademap->Texture(); }
}

inline const ::NRadEngine::CFixedTable<::NRadEngine::CGLightInstance *,16> & NRadEngine::CGShadowMapPool::CascadeLights() const { return cascadelights; }
inline const ::NRadEngine::CFixedTable<::NRadEngine::CGLightInstance *,16> & NRadEngine::CGShadowMapPool::ShadowLights() const { return shadowlights; }
inline const ::NRadEngine::CGEngineUniforms<::NRadEngine::SGShadowUniforms> & NRadEngine::CGShadowMapPool::ShadowUniforms(unsigned __int64 a0) const { return uniforms[a0]; }
