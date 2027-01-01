#pragma once
#include "engine/libs/containers/cringbuffer.h"
#include "engine/libs/os/thread/csysthread_win_xb1.h"

namespace NRadEngine {

template <class T> class CRingItem {
public:
    T data;
    volatile RAD_LONG *barrier;
    T &Data() { return data; }
    const T &Data() const { return data; }
    void Release() { CSysThread::AtomicDecrementVariable32(barrier); }
};

template <class T> class CRingTransaction {
public:
    volatile RAD_LONG *barrier;
    CRingItem<T> *item;
    const T *data;
    unsigned int canceled;
    unsigned int pad;
    CRingTransaction(const T *d) : barrier(0), item(0), data(d), canceled(0) {}
    unsigned int Build(CRingBuffer &);
    void Cancel() {
        if (barrier)
            CSysThread::AtomicDecrementVariable32(barrier);
        barrier = 0;
        item = 0;
        canceled = 1;
    }
    unsigned int Success() const { return item != 0; }
    CRingItem<T> *Item() { return item; }
    const CRingItem<T> *Item() const { return item; }
};

template <class T> unsigned int CRingTransaction<T>::Build(CRingBuffer &rb) {
    if (canceled || item)
        return 1;
    if (!barrier)
        barrier = rb.AttemptBarrier(0);
    if (barrier && !item) {
        item = rb.AttemptAlloc<CRingItem<T> >(1, 16, 1, 0);
        if (item) {
            item->barrier = barrier;
            if (data)
                item->Data() = *data;
        } else if (barrier) {
            CSysThread::AtomicDecrementVariable32(barrier);
            barrier = 0;
        }
    }
    return item != 0;
}

}
