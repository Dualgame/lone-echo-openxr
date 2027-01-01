#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/physics/cphconstraintevent.h"
#include "engine/libs/threading/clockfreequeue.h"
#include "engine/libs/threading/cmutex.h"
#include <stddef.h>

namespace NRadEngine { template <class T0> class CRingItem; }
namespace NRadEngine {
class CPhEventDB {
public:
    template <class T> struct SEventTable {
        ::NRadEngine::CMutex mutex;
        ::NRadEngine::CLockFreeQueue<::NRadEngine::CRingItem<T> *> queue;
        TMethod<void (::NRadEngine::CPhEventDB::*)(T &)> store;
        SEventTable(void (::NRadEngine::CPhEventDB::*)(T &));
        void Destruct_();
        SEventTable & operator=(const SEventTable &);
        unsigned __int64 MemoryUsage() const;
    };
    ::NRadEngine::CPhEventDB::SEventTable<::NRadEngine::SPhConstraintEventRecord> constable;
    ::NRadEngine::CTable<::NRadEngine::SPhConstraintEventRecord> consevents;
protected:
    void RecordConstraintEventRecord(::NRadEngine::SPhConstraintEventRecord &);
public:
    CPhEventDB();
    void Destruct_();
    void RecordConstraintEvent(::NRadEngine::SPhConstraintEventRecord &);
    void FinalizeConstraintEvents();
    ::NRadEngine::CTable<::NRadEngine::SPhConstraintEventRecord> & ConstraintRecords();
    const ::NRadEngine::CTable<::NRadEngine::SPhConstraintEventRecord> & ConstraintRecords() const;
    unsigned int Empty() const;
    unsigned __int64 MemoryUsage() const;
protected:
    template <class T0> void ProcessQueue(T0 &table)
    {
        CRingItem<SPhConstraintEventRecord> *item;
        while (table.queue.Dequeue(item)) {
            (this->*table.store)(item->Data());
            item->Release();
        }
    }
    template <class T0> void RecordEvent(SPhConstraintEventRecord &record, T0 &table)
    {
        CRingTransaction<SPhConstraintEventRecord> transaction(&record);
        while (true) {
            if (table.mutex.Lock()) {
                (this->*table.store)(record);
                ProcessQueue(table);
                table.mutex.Unlock();
                transaction.Cancel();
                break;
            }
            if (transaction.Build(*CThreadData<CRingBuffer, 0>()) && table.queue.Enqueue(transaction.Item()))
                break;
        }
    }
};
}
static_assert(sizeof(::NRadEngine::CPhEventDB::SEventTable<::NRadEngine::SPhConstraintEventRecord>) == 360, "sizeof NRadEngine::CPhEventDB::SEventTable<NRadEngine::SPhConstraintEventRecord>");
static_assert(offsetof(::NRadEngine::CPhEventDB::SEventTable<::NRadEngine::SPhConstraintEventRecord>, mutex) == 0, "offsetof NRadEngine::CPhEventDB::SEventTable<NRadEngine::SPhConstraintEventRecord>::mutex");
static_assert(offsetof(::NRadEngine::CPhEventDB::SEventTable<::NRadEngine::SPhConstraintEventRecord>, queue) == 8, "offsetof NRadEngine::CPhEventDB::SEventTable<NRadEngine::SPhConstraintEventRecord>::queue");
static_assert(offsetof(::NRadEngine::CPhEventDB::SEventTable<::NRadEngine::SPhConstraintEventRecord>, store) == 352, "offsetof NRadEngine::CPhEventDB::SEventTable<NRadEngine::SPhConstraintEventRecord>::store");
static_assert(sizeof(::NRadEngine::CPhEventDB) == 416, "sizeof NRadEngine::CPhEventDB");
static_assert(offsetof(::NRadEngine::CPhEventDB, constable) == 0, "offsetof NRadEngine::CPhEventDB::constable");
static_assert(offsetof(::NRadEngine::CPhEventDB, consevents) == 360, "offsetof NRadEngine::CPhEventDB::consevents");

namespace NRadEngine {
inline CTable<SPhConstraintEventRecord> &CPhEventDB::ConstraintRecords() { return consevents; }
}

#include "engine/libs/containers/cringbuffer.h"
#include "engine/libs/multicore/cringtransaction.h"
namespace NRadEngine {
template <class T> inline CPhEventDB::SEventTable<T>::SEventTable(void (CPhEventDB::*fn)(T &)) : mutex(), queue(), store(fn) { queue.Initialize(16); }
}

namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
template <class T> inline void CPhEventDB::SEventTable<T>::Destruct_() { queue.Shutdown(); }
}
