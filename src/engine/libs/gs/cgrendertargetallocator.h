#pragma once

#include "engine/libs/containers/clinearallocator.h"
#include <stddef.h>
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { struct SGRTAllocator; }
namespace NRadEngine { enum ERenderTargetBucket : int; }
namespace NRadEngine {
enum ERenderTargetPool : int { eRTPoolNone = 0, eRTPoolVolatile = 1, eRTPoolTemp = 2, eRTPoolFastMemStart = 3, eRTPoolFastMem = 3, eRTPoolFastMemVolatile = 4, kNumRTPools = 5 };
}
namespace NRadEngine {
enum ERenderTargetBucket : int { eRTBucketNone = 0, eRTBucketVolatilePrepass = 1, eRTBucketVolatileMain = 2, eRTBucketVolatileOutline = 3, eRTBucketVolatilePost = 4, eRTBucketTempPrepass = 5, eRTBucketTempShadowMaps = 6, eRTBucketTempMain = 7, eRTBucketTempPost = 8, eRTBucketFastMem = 9, eRTBucketFastMemVolatileShadow = 10, eRTBucketFastMemVolatilePrepass = 11, eRTBucketFastMemVolatileCascade = 12, eRTBucketFastMemVolatileMain = 13, eRTBucketFastMemVolatilePost = 14, eRTBucketMax = 15, kNumRTBuckets = 15 };
}
namespace NRadEngine {
struct SGRTAllocator {
public:
    ::NRadEngine::CAllocator * allocator;
    SGRTAllocator();
    SGRTAllocator(::NRadEngine::CAllocator &);
};
}
static_assert(sizeof(::NRadEngine::SGRTAllocator) == 8, "sizeof NRadEngine::SGRTAllocator");
static_assert(offsetof(::NRadEngine::SGRTAllocator, allocator) == 0, "offsetof NRadEngine::SGRTAllocator::allocator");
namespace NRadEngine {
class CGRenderTargetAllocator {
public:
    struct SPool;
    struct SPool {
    public:
        void *base = nullptr;
        unsigned __int64 size = 0;
    };
    ::NRadEngine::CLinearAllocator bucketallocators[15];
    ::NRadEngine::CAllocator * baseallocator;
    ::NRadEngine::CAllocator * fastallocator;
    ::NRadEngine::CGRenderTargetAllocator::SPool pools[5];
protected:
    void CreatePool(::NRadEngine::CGRenderTargetAllocator::SPool &, ::NRadEngine::CAllocator &, unsigned __int64);
    void DestroyPool(::NRadEngine::CGRenderTargetAllocator::SPool &, ::NRadEngine::CAllocator &);
public:
    CGRenderTargetAllocator();
    ~CGRenderTargetAllocator();
    void Initialize(::NRadEngine::CAllocator *, ::NRadEngine::CAllocator *);
    void Shutdown();
    void WriteAllocations() const;
    ::NRadEngine::SGRTAllocator BucketAllocator(::NRadEngine::ERenderTargetBucket);
    void FreeAll();
#ifndef LEQ_ANDROID  // the Vulkan twins (leq_backend.h)
protected:
    void CreatePool_Vk(::NRadEngine::CGRenderTargetAllocator::SPool &, ::NRadEngine::CAllocator &, unsigned __int64);
    void DestroyPool_Vk(::NRadEngine::CGRenderTargetAllocator::SPool &, ::NRadEngine::CAllocator &);
#endif
};
}
static_assert(sizeof(::NRadEngine::CGRenderTargetAllocator) == 1416, "sizeof NRadEngine::CGRenderTargetAllocator");
static_assert(offsetof(::NRadEngine::CGRenderTargetAllocator, bucketallocators) == 0, "offsetof NRadEngine::CGRenderTargetAllocator::bucketallocators");
static_assert(offsetof(::NRadEngine::CGRenderTargetAllocator, baseallocator) == 1320, "offsetof NRadEngine::CGRenderTargetAllocator::baseallocator");
static_assert(offsetof(::NRadEngine::CGRenderTargetAllocator, fastallocator) == 1328, "offsetof NRadEngine::CGRenderTargetAllocator::fastallocator");
static_assert(offsetof(::NRadEngine::CGRenderTargetAllocator, pools) == 1336, "offsetof NRadEngine::CGRenderTargetAllocator::pools");
static_assert(sizeof(::NRadEngine::CGRenderTargetAllocator::SPool) == 16, "sizeof NRadEngine::CGRenderTargetAllocator::SPool");
static_assert(offsetof(::NRadEngine::CGRenderTargetAllocator::SPool, base) == 0, "offsetof NRadEngine::CGRenderTargetAllocator::SPool::base");
static_assert(offsetof(::NRadEngine::CGRenderTargetAllocator::SPool, size) == 8, "offsetof NRadEngine::CGRenderTargetAllocator::SPool::size");
namespace NRadEngine {
inline SGRTAllocator::SGRTAllocator() : allocator(0) {}
inline SGRTAllocator::SGRTAllocator(CAllocator &a) : allocator(&a) {}
}
