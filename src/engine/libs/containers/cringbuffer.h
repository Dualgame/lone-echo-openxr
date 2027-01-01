#pragma once
#include "essentials/csymbol64.h"
#include "essentials/padding.h"

namespace NRadEngine {

struct SAllocationBarrier;
enum EAllocationResult : int { eAllocationSuccess = 0, eAllocationHitMemorySeam = 1, eAllocationQueueIsFull = 2, eAllocationRequestTooLarge = 3, eAllocationBlocked = 4 };

class CRingBuffer {
public:
    unsigned __int64 dmatag;
    unsigned __int64 size;
    char *mem;
    char *end;
    char *front;
    char *back;
    SAllocationBarrier *firstbarrier;
    SAllocationBarrier *lastbarrier;
    unsigned int tag;
    unsigned int locked : 1;
    unsigned int unused : 31;
    SPad<8> pad0;

protected:
    void Free();
    unsigned int AttemptAllocToSeam();
    char *AttemptAllocContig(unsigned __int64, unsigned __int64, EAllocationResult *);
    char *AttemptAlloc(unsigned __int64, unsigned __int64, EAllocationResult *);
    char *AllocContig(unsigned __int64, unsigned __int64, EAllocationResult *);
    char *Alloc(unsigned __int64, unsigned __int64, EAllocationResult *);

public:
    CRingBuffer();
    ~CRingBuffer();
    static CSymbol64 ID();
    void Attach(void *, unsigned __int64, unsigned int);
    void Detach();
    void Initialize(unsigned __int64, unsigned int);
    void Shutdown();
    void DiscardAll();
    volatile RAD_LONG *AttemptBarrier(EAllocationResult *);
    volatile RAD_LONG *Barrier();
    unsigned __int64 SizeAllocatedSince(const void *) const;
    template <class T> T *AttemptAlloc(unsigned __int64 size, unsigned __int64 align, EAllocationResult *result) {
        if (locked)
            return 0;
        return (T *)AttemptAlloc(size, align, result);
    }
    template <class T> T *AttemptAlloc(unsigned __int64 count, unsigned __int64 align, unsigned int seam, EAllocationResult *result) {
        if (locked) {
            if (result)
                *result = eAllocationBlocked;
            return 0;
        }
        return seam ? (T *)AttemptAlloc(sizeof(T) * count, align, result) : (T *)AttemptAllocContig(sizeof(T) * count, align, result);
    }
};
static_assert(sizeof(::NRadEngine::CRingBuffer) == 80, "sizeof NRadEngine::CRingBuffer");
static_assert(sizeof(CRingBuffer) == 80, "sizeof CRingBuffer");

}
namespace NRadEngine {
struct SAllocationBarrier {
    volatile RAD_LONG count;
    unsigned int tag;
    unsigned char pad[48];
    SAllocationBarrier *next;
};
static_assert(sizeof(::NRadEngine::SAllocationBarrier) == 64, "sizeof NRadEngine::SAllocationBarrier");
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CRingBuffer::ID() { return RAD_SYM("CRingBuffer"); }
