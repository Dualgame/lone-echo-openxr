#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/threading/cmutex.h"
#include <stddef.h>
namespace NRadEngine { struct SPhPairRecord; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine {
struct SPhPairRecord {
public:
    ::NRadEngine::CPhTarget a;
    ::NRadEngine::CPhTarget b;
    float dist;
    unsigned short next;
    unsigned short count;
    unsigned short ssb;
    ::NRadEngine::SPad<6> pad0;
};
}
static_assert(sizeof(::NRadEngine::SPhPairRecord) == 64, "sizeof NRadEngine::SPhPairRecord");
static_assert(offsetof(::NRadEngine::SPhPairRecord, a) == 0, "offsetof NRadEngine::SPhPairRecord::a");
static_assert(offsetof(::NRadEngine::SPhPairRecord, b) == 24, "offsetof NRadEngine::SPhPairRecord::b");
static_assert(offsetof(::NRadEngine::SPhPairRecord, dist) == 48, "offsetof NRadEngine::SPhPairRecord::dist");
static_assert(offsetof(::NRadEngine::SPhPairRecord, next) == 52, "offsetof NRadEngine::SPhPairRecord::next");
static_assert(offsetof(::NRadEngine::SPhPairRecord, count) == 54, "offsetof NRadEngine::SPhPairRecord::count");
static_assert(offsetof(::NRadEngine::SPhPairRecord, ssb) == 56, "offsetof NRadEngine::SPhPairRecord::ssb");
static_assert(offsetof(::NRadEngine::SPhPairRecord, pad0) == 58, "offsetof NRadEngine::SPhPairRecord::pad0");
namespace NRadEngine {
#ifdef LEQ_ANDROID
class CPhPairs;
inline volatile int &PairReaders(const CPhPairs &p);
#endif
class CPhPairs {
public:
    unsigned short dead;
    unsigned short deadc;
    unsigned int pad;
    ::NRadEngine::CTable<::NRadEngine::SPhPairRecord> records;
    ::NRadEngine::CTable<unsigned short> htable;
    ::NRadEngine::CMutex mutex;
protected:
    static unsigned short Hash(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &, unsigned short);
    unsigned short FindRecord(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &, unsigned short) const;
public:
    CPhPairs();
    void Setup();
    void Reset();
    void Destruct_();
    void AddPair(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &, unsigned short, float);
    void RemovePair(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &, unsigned short);
    unsigned __int64 Used() const;
    unsigned __int64 LiveCount() const;
    unsigned __int64 DeadCount() const;
    unsigned int HasPair(const CPhTarget &a, const CPhTarget &b, unsigned short ssb) const {
        if (a.Id().id > b.Id().id)
            return HasPair(b, a, ssb);
#ifdef LEQ_ANDROID
    // Every pair of the broad phase asks here, on five threads at once. They may read together: the second word of the mutex counts them
    if (!records.Used())
        return 0;
    volatile int &readers = PairReaders(*this);
    for (;;) {
        __atomic_fetch_add(&readers, 1, __ATOMIC_SEQ_CST);
        if (!__atomic_load_n(&mutex.lock, __ATOMIC_SEQ_CST))
            break;
        __atomic_fetch_sub(&readers, 1, __ATOMIC_SEQ_CST);
        while (mutex.lock)
            __builtin_arm_yield();
    }
    const unsigned int found = FindRecord(a, b, ssb) != 0xffff;
    __atomic_fetch_sub(&readers, 1, __ATOMIC_RELEASE);
    return found;
#endif
        while (!const_cast<CMutex &>(mutex).Lock()) {
        }
        unsigned int val = FindRecord(a, b, ssb) != 0xffff;
        const_cast<CMutex &>(mutex).Unlock();
        return val;
    }
    unsigned int GetPair(unsigned __int64, ::NRadEngine::CPhTarget &, ::NRadEngine::CPhTarget &, unsigned short &, float &) const;
};
}
static_assert(sizeof(::NRadEngine::CPhPairs) == 128, "sizeof NRadEngine::CPhPairs");
static_assert(offsetof(::NRadEngine::CPhPairs, dead) == 0, "offsetof NRadEngine::CPhPairs::dead");
static_assert(offsetof(::NRadEngine::CPhPairs, deadc) == 2, "offsetof NRadEngine::CPhPairs::deadc");
static_assert(offsetof(::NRadEngine::CPhPairs, pad) == 4, "offsetof NRadEngine::CPhPairs::pad");
static_assert(offsetof(::NRadEngine::CPhPairs, records) == 8, "offsetof NRadEngine::CPhPairs::records");
static_assert(offsetof(::NRadEngine::CPhPairs, htable) == 64, "offsetof NRadEngine::CPhPairs::htable");
static_assert(offsetof(::NRadEngine::CPhPairs, mutex) == 120, "offsetof NRadEngine::CPhPairs::mutex");
namespace NRadEngine {
inline void CPhPairs::Setup() { Reset(); }
#ifdef LEQ_ANDROID
inline volatile int &PairReaders(const CPhPairs &p) { return const_cast<volatile int *>(&p.mutex.lock)[1]; }
inline void WaitForPairReaders(CPhPairs &p) {  // the lock is held: no new ones come
    __atomic_thread_fence(__ATOMIC_SEQ_CST);
    while (__atomic_load_n(&PairReaders(p), __ATOMIC_ACQUIRE))
        __builtin_arm_yield();
}
#endif
}
namespace NRadEngine {
inline unsigned int CPhPairs::GetPair(unsigned __int64 i, CPhTarget &a, CPhTarget &b, unsigned short &ssb, float &dist) const {
    while (!const_cast<CMutex &>(mutex).Lock()) {
    }
    RAD_ASSERT(i < records.Used());
    const SPhPairRecord &rec = records[i];
    if (rec.count > 0) {
        a = rec.a;
        b = rec.b;
        ssb = rec.ssb;
        dist = rec.dist;
        const_cast<CMutex &>(mutex).Unlock();
        return 1;
    } else {
        a = CPhTarget();
        b = CPhTarget();
        ssb = 0xffff;
        dist = 0.0f;
        const_cast<CMutex &>(mutex).Unlock();
        return 0;
    }
}
}

inline unsigned __int64 NRadEngine::CPhPairs::Used() const { return records.Used(); }
