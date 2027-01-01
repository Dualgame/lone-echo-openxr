#include "essentials/padding.h"
#include "essentials/cmemorycontext.h"
#include "essentials/callocator.h"
#include "containers/cringbuffer.h"

namespace NRadEngine {

static inline unsigned __int64 align(unsigned __int64 x) { return x + ((0 - x) & 63); }

void CRingBuffer::Free()
{
    while (firstbarrier && firstbarrier->count == 0)
        firstbarrier = firstbarrier->next;

    if (!firstbarrier) {
        front = back = mem;
        lastbarrier = 0;
    } else {
        front = (char *)firstbarrier;
    }
}

void CRingBuffer::Initialize(unsigned __int64 sz, unsigned int dmatag_)
{
    sz = align(sz);
    Attach(CMemoryContext::System().AllocAligned(64, sz), sz, dmatag_);
}

void CRingBuffer::Shutdown()
{
    if (mem && size > 0) {
        CMemoryContext::System().FreeAligned(mem);
        Detach();
    }
}

#if RAD_RINGBUFFER_BARRIER_INT
volatile int *CRingBuffer::AttemptBarrier(EAllocationResult *res)
#else
volatile RAD_LONG *CRingBuffer::AttemptBarrier(EAllocationResult *res)
#endif
{
    if (locked) {
        if (res)
            *res = eAllocationBlocked;
    } else {
        SAllocationBarrier *barrier = AttemptAlloc<SAllocationBarrier>(sizeof(SAllocationBarrier), 64, res);
        if (barrier) {
            barrier->count = 1;
            barrier->tag = tag;
            barrier->next = 0;
            *(lastbarrier ? &lastbarrier->next : &firstbarrier) = barrier;
            ++tag;
            lastbarrier = barrier;
            return &barrier->count;
        }
    }
    return 0;
}

}
