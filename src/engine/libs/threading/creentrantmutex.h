#pragma once

#include <stddef.h>
namespace NRadEngine {
class CReentrantMutex {
public:
    volatile unsigned __int64 threadid;
    unsigned __int64 lockscount;
    CReentrantMutex();
    unsigned __int64 ThreadId() const;
    unsigned int AttemptLock();
    void Lock();
    void Unlock();
    unsigned int Locked() const;
};
}
static_assert(sizeof(::NRadEngine::CReentrantMutex) == 16, "sizeof NRadEngine::CReentrantMutex");
static_assert(offsetof(::NRadEngine::CReentrantMutex, threadid) == 0, "offsetof NRadEngine::CReentrantMutex::threadid");
static_assert(offsetof(::NRadEngine::CReentrantMutex, lockscount) == 8, "offsetof NRadEngine::CReentrantMutex::lockscount");

#ifdef LEQ_ANDROID
#include "leq_platform.h"
#endif
#include "engine/libs/os/thread/csysthread.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {
inline CReentrantMutex::CReentrantMutex() : threadid(0xffffffffffffffff), lockscount(0) {}
inline unsigned int CReentrantMutex::AttemptLock() {
    unsigned __int64 id;
    CSysThread::GetCurThreadId(id);
    if (id == threadid) {
        ++lockscount;
        return 1;
    }
    if (CSysThread::AtomicUpdateVariable64((volatile __int64 *)&threadid, -1, (__int64)id)) {
        lockscount = 1;
        return 1;
    }
    return 0;
}
inline void CReentrantMutex::Lock() {
#ifdef LEQ_ANDROID
    for (unsigned int tries = 0; !AttemptLock();)
        ::NLeq::WaitABit(tries);
#else
    while (!AttemptLock()) {
    }
#endif
}
inline void CReentrantMutex::Unlock() {
    unsigned __int64 id;
    CSysThread::GetCurThreadId(id);
    if (threadid != id) {
        RAD_ASSERT(false);
        return;
    }
    if (--lockscount == 0)
        CSysThread::AtomicUpdateVariable64((volatile __int64 *)&threadid, (__int64)id, -1);
}
}
