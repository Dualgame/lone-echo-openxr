#pragma once

#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine { union realuint32; }
namespace NRadEngine { class CGDrawData; }
namespace NRadEngine {
class CGRenderPool {
public:
    enum ERenderPool : int { ePrepass = 0, eAlphaTestPrepass = 1, eSkydomePrepass = 2, eSolidTransparentPrepass = 3, eOutlinesDepthFailPrepass0 = 4, eOutlinesDepthFailPrepass1 = 5, eOutlinesDepthFailPrepass2 = 6, eOutlinesDepthFailPrepass3 = 7, eSkirts = 8, eAlternateFXGeo = 9, eForwardOpaques = 10, eOpaqueAlphaTested = 11, eTransparents = 12, eForwardOpaquesTIMED = 13, eOpaqueAlphaTestedTIMED = 14, eTransparentsTIMED = 15, eLowResTransparents = 16, eDynamicTransNoZTest = 17, eRefractions = 18, eSkydome = 19, eVelocity = 20, eTransparentsPostAA = 21, eParticles = 22, eLowResParticles = 23, eLightShaftBackFace = 24, eLightShaftFrontFace = 25, eAirlightBackFace = 26, eAirlightFrontFace = 27, eDirAirLight = 28, eDebugOpaques = 29, eDebugTransparents = 30, eDynamicPrepass = 31, eDynamicForwardOpaques = 32, eDynamicTransparents = 33, eCascadeGeo = 34, eCascadeInstanced = 35, eCascadeDynamicGeo = 36, eCascadeGeo2 = 37, eCascadeInstanced2 = 38, eOutlines = 39, eOutlinesDepthFail0 = 40, eOutlinesDepthFail1 = 41, eOutlinesDepthFail2 = 42, eOutlinesDepthFail3 = 43, eOutlineLegacy = 44, eShadowMapGeo = 45, eShadowMapInstanced = 46, eShadowMapDynamicGeo = 47, eDebugs2d = 48, eOpaques2d = 49, eTransparents2d = 50, eText = 51, eUI2 = 52, kNumRenderPools = 53, kViewportPoolsStart = 0, kViewportPoolsEnd = 38, kNumViewportPools = 39, kTimedPoolsStart = 10, kTimedPoolsEnd = 12, kNumTimedPools = 3 };
    ::NRadEngine::CTable<unsigned int> indices1;
    ::NRadEngine::CTable<unsigned int> indices2;
    ::NRadEngine::CTable<unsigned int> * renderorder;
    ::NRadEngine::CTable<::NRadEngine::realuint32> primkeys;
    ::NRadEngine::CTable<::NRadEngine::CGDrawData const *> pooldata;
    CGRenderPool() : renderorder(&indices1) {}
    ~CGRenderPool();
    void AddRenderData(const CGDrawData *drawdata, const realuint32 &key)
    {
        primkeys.Grow(key);
        pooldata.Grow(drawdata);
        indices1.Grow((unsigned int)indices1.Used());
        indices2.Grow((unsigned int)indices2.Used());
    }
    void Reset();
    void SortAscendingUint32();
    void SortDescendingUint32();
#ifdef LEQ_ANDROID
    void SortByState();  // for pools whose order does not change the picture
#endif
    void SortAscendingReal();
    void SortDescendingReal();
    const ::NRadEngine::realuint32 & SortKey(unsigned __int64) const;
    ::NRadEngine::realuint32 & SortKey(unsigned __int64);
    unsigned __int64 RenderCount() const;
    const ::NRadEngine::CTable<unsigned int> & RenderOrder() const;
    ::NRadEngine::CTable<unsigned int> & RenderOrder();
    const ::NRadEngine::CTable<::NRadEngine::realuint32> & RenderSortKeys() const;
    ::NRadEngine::CTable<::NRadEngine::realuint32> & RenderSortKeys();
    const ::NRadEngine::CTable<::NRadEngine::CGDrawData const *> & RenderPoolData() const;
    ::NRadEngine::CTable<::NRadEngine::CGDrawData const *> & RenderPoolData();
    static const char * RenderPoolName(::NRadEngine::CGRenderPool::ERenderPool);
};
}
static_assert(sizeof(::NRadEngine::CGRenderPool) == 232, "sizeof NRadEngine::CGRenderPool");
static_assert(offsetof(::NRadEngine::CGRenderPool, indices1) == 0, "offsetof NRadEngine::CGRenderPool::indices1");
static_assert(offsetof(::NRadEngine::CGRenderPool, indices2) == 56, "offsetof NRadEngine::CGRenderPool::indices2");
static_assert(offsetof(::NRadEngine::CGRenderPool, renderorder) == 112, "offsetof NRadEngine::CGRenderPool::renderorder");
static_assert(offsetof(::NRadEngine::CGRenderPool, primkeys) == 120, "offsetof NRadEngine::CGRenderPool::primkeys");
static_assert(offsetof(::NRadEngine::CGRenderPool, pooldata) == 176, "offsetof NRadEngine::CGRenderPool::pooldata");

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
inline void CGRenderPool::Reset()
{
    primkeys.SetUsed(0);
    pooldata.SetUsed(0);
    indices1.SetUsed(0);
    indices2.SetUsed(0);
}
inline CGRenderPool::~CGRenderPool()
{
}
}

inline unsigned __int64 NRadEngine::CGRenderPool::RenderCount() const { return pooldata.Used(); }
inline const ::NRadEngine::CTable<unsigned int> & NRadEngine::CGRenderPool::RenderOrder() const { return *renderorder; }
inline const ::NRadEngine::CTable<::NRadEngine::CGDrawData const *> & NRadEngine::CGRenderPool::RenderPoolData() const { return pooldata; }
inline const ::NRadEngine::CTable<::NRadEngine::realuint32> & NRadEngine::CGRenderPool::RenderSortKeys() const { return primkeys; }
