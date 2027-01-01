#include "essentials/memorytypes.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorymt.h"
#ifdef LEQ_ANDROID
#include "leq_mem.h"
#endif
#include <stdlib.h>
namespace NRadEngine {
inline void *CMemoryMT::Alloc(unsigned __int64 size)
{
    if (size)
#ifdef LEQ_ANDROID
        return ::NLeq::MemAdd(malloc(size), size);
#else
        return malloc(size);
#endif
    return 0;
}
inline void *CMemoryMT::ReAlloc(const void *memory, unsigned __int64 size)
{
#ifdef LEQ_ANDROID
    if (memory) {
        ::NLeq::MemDel(memory);
        return ::NLeq::MemAdd(realloc((void *)memory, size), size);
    }
#else
    if (memory) return realloc((void *)memory, size);
#endif
    return Alloc(size);
}
inline void *CMemoryMT::Calloc(unsigned __int64 num, unsigned __int64 size)
#ifdef LEQ_ANDROID
{ return ::NLeq::MemAdd(calloc(num, size), num * size); }
#else
{ return calloc(num, size); }
#endif
inline void *CMemoryMT::ReCalloc(const void *memory, unsigned __int64, unsigned __int64 size) { return realloc((void *)memory, size); }
inline void *CMemoryMT::AllocAligned(unsigned __int64 alignment, unsigned __int64 size)
{
    if (!size) return 0;
    void *p1 = Alloc(size + sizeof(void *) + alignment);
    if (!p1) return 0;
    unsigned __int64 addr = (unsigned __int64)p1 + alignment + sizeof(void *);
    if (alignment)
        addr -= addr % alignment;
    ((void **)addr)[-1] = p1;
    return (void *)addr;
}
#ifdef LEQ_ANDROID
inline void CMemoryMT::Free(const void *memory) { ::NLeq::MemDel(memory); if (memory) free((void *)memory); }
inline void CMemoryMT::FreeAligned(const void *memory) { if (memory) Free(((void **)memory)[-1]); }
#else
inline void CMemoryMT::Free(const void *memory) { if (memory) free((void *)memory); }
inline void CMemoryMT::FreeAligned(const void *memory) { if (memory) free(((void **)memory)[-1]); }
#endif

static __declspec(align(8)) char gAllocatorInterface[sizeof(SSharedAllocatorInterface)];

static void *_Alloc(void *, unsigned __int64 size) { return CMemoryMT::Alloc(size); }
static void *_ReAlloc(void *, const void *memory, unsigned __int64 size) { return CMemoryMT::ReAlloc(memory, size); }
static void *_Calloc(void *, unsigned __int64 num, unsigned __int64 size) { return CMemoryMT::Calloc(num, size); }
static void *_ReCalloc(void *, const void *memory, unsigned __int64 num, unsigned __int64 size) { return CMemoryMT::ReCalloc(memory, num, size); }
static void *_AllocAligned(void *, unsigned __int64 alignment, unsigned __int64 size) { return CMemoryMT::AllocAligned(alignment, size); }
static void _Free(void *, const void *memory) { CMemoryMT::Free(memory); }
static void _FreeAligned(void *, const void *memory) { CMemoryMT::FreeAligned(memory); }

SSharedAllocatorInterface *CMemoryMT::Interface()
{
    return (SSharedAllocatorInterface *)gAllocatorInterface;
}
}
namespace NRadEngine {
void CMemoryMT::Initialize()
{
    CMemory::Construct<SSharedAllocatorInterface>(gAllocatorInterface);
    SSharedAllocatorInterface *sharedallocator = (SSharedAllocatorInterface *)gAllocatorInterface;
    sharedallocator->alloc = _Alloc;
    sharedallocator->realloc = _ReAlloc;
    sharedallocator->calloc = _Calloc;
    sharedallocator->recalloc = _ReCalloc;
    sharedallocator->allocaligned = _AllocAligned;
    sharedallocator->free = _Free;
    sharedallocator->freealigned = _FreeAligned;
}
}
namespace NRadEngine {
void CMemoryMT::Shutdown()
{
}
}
