#pragma once

#include "engine/libs/gs/gstypes_win7.h"
#include <stddef.h>
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { struct SGDescriptorHeap; }
namespace NRadEngine {
class CGDescriptorTableAlloc {
public:
    enum EType : int { eShaderResource = 0, eSampler = 1 };
    ::NRadEngine::SGDescriptorHeap heaps[2];
    volatile RAD_LONG curused;
    unsigned int maxdescriptors;
    ::NRadEngine::CGDescriptorTableAlloc::EType type;
    unsigned int curheap;
    unsigned int heapoffset;
    unsigned int attached;
    CGDescriptorTableAlloc();
    ~CGDescriptorTableAlloc();
    void Initialize(::NRadEngine::CGDescriptorTableAlloc::EType, unsigned int, ::NRadEngine::CAllocator &);
    void Initialize(const ::NRadEngine::SGDescriptorHeap *, unsigned int, ::NRadEngine::CGDescriptorTableAlloc::EType, unsigned int);
    void Shutdown();
    void Reset();
    unsigned int AllocTable(unsigned int);
    ::NRadEngine::CGDescriptorTableAlloc::EType Type() const;
    const ::NRadEngine::SGDescriptorHeap & CurrentHeap() const;
    unsigned __int64 CurrentHeapIdx() const;
    void *GPUHandle(unsigned int) const;
    void *CPUHandle(unsigned int) const;
    unsigned int Used() const;
    unsigned int MaxUsed() const;
    unsigned int DescriptorSize() const;
};
}
static_assert(sizeof(::NRadEngine::CGDescriptorTableAlloc) == 88, "sizeof NRadEngine::CGDescriptorTableAlloc");
static_assert(offsetof(::NRadEngine::CGDescriptorTableAlloc, heaps) == 0, "offsetof NRadEngine::CGDescriptorTableAlloc::heaps");
static_assert(offsetof(::NRadEngine::CGDescriptorTableAlloc, curused) == 64, "offsetof NRadEngine::CGDescriptorTableAlloc::curused");
static_assert(offsetof(::NRadEngine::CGDescriptorTableAlloc, maxdescriptors) == 68, "offsetof NRadEngine::CGDescriptorTableAlloc::maxdescriptors");
static_assert(offsetof(::NRadEngine::CGDescriptorTableAlloc, type) == 72, "offsetof NRadEngine::CGDescriptorTableAlloc::type");
static_assert(offsetof(::NRadEngine::CGDescriptorTableAlloc, curheap) == 76, "offsetof NRadEngine::CGDescriptorTableAlloc::curheap");
static_assert(offsetof(::NRadEngine::CGDescriptorTableAlloc, heapoffset) == 80, "offsetof NRadEngine::CGDescriptorTableAlloc::heapoffset");
static_assert(offsetof(::NRadEngine::CGDescriptorTableAlloc, attached) == 84, "offsetof NRadEngine::CGDescriptorTableAlloc::attached");
