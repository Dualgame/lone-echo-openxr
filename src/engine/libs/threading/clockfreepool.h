#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include "essentials/callocator.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "os/thread/csysthread_win_xb1.h"

namespace NRadEngine {

template <class T> class CLockFreePool {
public:
    union __declspec(align(8)) UIndex {
        __int64 bits;
        struct {
            unsigned int index;
            unsigned int count;
        } data;
    };
    struct SNode {
        volatile UIndex next;
        RAD_LONG count;
        unsigned int padding;
        T value;
    };
    SNode *data;
    unsigned __int64 datacount;
    volatile UIndex free;
    volatile RAD_LONG allocations;
    unsigned int padding;

protected:
    void Setup() {
        RAD_ASSERT(allocations == 0);
        free.data.index = 0;
        free.data.count = 0;
        for (unsigned int i = 0; i < datacount; ++i) {
            CMemory::Construct<SNode>(&data[i]);
            data[i].next.data.index = i + 1;
            data[i].next.data.count = 0;
        }
        data[datacount - 1].next.data.index = 0xffffffff;
    }
    unsigned int AllocIndex() {
        if (!data)
            return 0xffffffff;
        volatile UIndex oldfree;
        do {
            oldfree.bits = free.bits;
            if (oldfree.data.index == 0xffffffff)
                return 0xffffffff;
        } while (!CSysThread::AtomicUpdateVariable64(&free.bits, oldfree.bits, data[oldfree.data.index].next.bits));
        CSysThread::AtomicIncrementVariable32(&allocations);
        unsigned int index = oldfree.data.index;
        SNode &node = data[index];
        node.next.data.index = 0xffffffff;
        node.count++;
        return index;
    }
    void FreeIndex(unsigned int index) {
        RAD_ASSERT(index < datacount);
        SNode &node = data[index];
        volatile UIndex newfree;
        newfree.data.index = index;
        newfree.data.count = node.count;
        node.next.bits = free.bits;
        while (!CSysThread::AtomicUpdateVariable64(&free.bits, node.next.bits, newfree.bits))
            node.next.bits = free.bits;
        CSysThread::AtomicDecrementVariable32(&allocations);
    }

public:
    CLockFreePool() : data(0), datacount(0), allocations(0), padding(0) {}
    ~CLockFreePool() {}
    void Initialize(unsigned __int64 count) {
        RAD_ASSERT(allocations == 0 && data == 0);
        const unsigned __int64 size = count * sizeof(SNode);
        Attach(CMemoryContext::Current().AllocAligned(8, size), size);
    }
    void Initialize(unsigned __int64, CAllocator &, unsigned __int64);
    void Shutdown();
    void Shutdown(CAllocator &);
    void Attach(void *memory, unsigned __int64 size) {
        RAD_ASSERT(data == 0);
        RAD_ASSERT(allocations == 0);
        RAD_ASSERT(isaligned<8>(memory));
        RAD_ASSERT(datacount > 0);
        datacount = size / sizeof(SNode);
        data = (SNode *)memory;
        Setup();
    }
    void Detach() {
        RAD_ASSERT(allocations == 0);
        data = 0;
        datacount = 0;
    }
    T *Alloc() {
        unsigned int index = AllocIndex();
        return index == 0xffffffff ? 0 : &data[index].value;
    }
    void Free(const T *entry) {
        if (entry)
            FreeIndex((unsigned int)(((const char *)entry - (const char *)&data->value) / sizeof(SNode)));
    }
    const T &Entry(unsigned __int64) const;
    T &Entry(unsigned __int64 i) { return data[i].value; }
    unsigned __int64 Count() const;
    unsigned int Allocations() const { return allocations; }
};

}

namespace NRadEngine {
template <class T, __int64 N> class CFixedLockFreePool : public CLockFreePool<T> {
public:
    typename CLockFreePool<T>::SNode nodes[N];
    CFixedLockFreePool() { this->Attach(nodes, sizeof(nodes)); }
    ~CFixedLockFreePool() { this->Detach(); }
};
}

namespace NRadEngine {
template <class T>
void CLockFreePool<T>::Shutdown()
{
    RAD_ASSERT(allocations == 0);
    if (data)
    {
        for (unsigned int i = 0; i < datacount; ++i)
            CMemory::Destruct(&data[i]);
        CMemoryContext::CurrentPtr()->FreeAligned(data);
        Detach();
    }
}
}
