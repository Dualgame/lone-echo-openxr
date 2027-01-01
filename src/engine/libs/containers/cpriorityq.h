#pragma once

#include "containers/ctable.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {
template <class T0, class T1> class CPriorityQ : public CTable<T0> {
public:
    CPriorityQ(const CMemParmsT<unsigned __int64> &);
    CPriorityQ(void *, unsigned __int64);
    void Destroy();
    void SetExternalFixed(void *, unsigned __int64);
    void Swap(CPriorityQ &);
    unsigned int HasEntries() const;
    unsigned __int64 EntriesInQueue() const;
    const T0 &QEntry(unsigned __int64) const;
    const T0 &Root() const;
    void Enqueue(const T0 &);
    T0 Dequeue();
    void DiscardAll();
};
}

namespace NRadEngine {
template <class T0, class T1> inline CPriorityQ<T0, T1>::CPriorityQ(const CMemParmsT<unsigned __int64> &parms) : CTable<T0>(parms) { RAD_ASSERT(CTable<T0>::IsValid()); this->Grow(); }
template <class T0, class T1> inline void CPriorityQ<T0, T1>::DiscardAll() {
    this->RemoveAll();
    this->Grow();
}
template <class T0, class T1> inline void CPriorityQ<T0, T1>::Destroy() { this->Reset(); }
template <class T0, class T1> inline unsigned int CPriorityQ<T0, T1>::HasEntries() const { RAD_ASSERT(CTable<T0>::Used() > 0); return this->Used() > 1; }
template <class T0, class T1> inline const T0 &CPriorityQ<T0, T1>::Root() const { return (*this)[1]; }
template <class T0, class T1> inline void CPriorityQ<T0, T1>::Enqueue(const T0 &item) {
    this->Grow();
    unsigned __int64 entry = this->Used() - 1;
    while (entry > 1 && T1::HasHigherPriority(item, (*this)[entry >> 1])) {
        (*this)[entry] = (*this)[entry >> 1];
        entry >>= 1;
    }
    (*this)[entry] = item;
}
template <class T0, class T1> inline T0 CPriorityQ<T0, T1>::Dequeue() {
    const T0 root = Root();
    const T0 entry = (*this)[this->Used() - 1];
    this->RemoveLast();
    if (this->Used() < 2)
        return root;
    unsigned __int64 k = 1;
    const unsigned __int64 hbound = this->Used() - 1;
    const unsigned __int64 lbound = hbound >> 1;
    while (k <= lbound) {
        unsigned __int64 child = k << 1;
        if (child < hbound && T1::HasHigherPriority((*this)[child + 1], (*this)[child]))
            ++child;
        if (T1::HasHigherPriority(entry, (*this)[child]))
            break;
        (*this)[k] = (*this)[child];
        k = child;
    }
    (*this)[k] = entry;
    return root;
}
}
