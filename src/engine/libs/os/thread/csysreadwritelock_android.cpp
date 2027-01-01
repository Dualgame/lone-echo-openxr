// Android twin of csysreadwritelock_win_xb1.cpp: a lock in the 8 bytes of an SRWLOCK (0 = free, > 0 readers, -1 writer)
#include "os/thread/csysreadwritelock.h"
#include "os/thread/csysthreadtypes.h"
#include <linux/futex.h>
#include <sys/syscall.h>
#include <unistd.h>

namespace NRadEngine {
static_assert(sizeof(TSysThreadSrwLock) == 8, "SRWLOCK");
struct SLock {
    int state;
    int waiters;
};
static SLock &L(TSysThreadSrwLock &lock) { return (SLock &)lock; }
static void Wait(SLock &l, int seen) {
    __atomic_add_fetch(&l.waiters, 1, __ATOMIC_SEQ_CST);
    ::syscall(SYS_futex, &l.state, FUTEX_WAIT_PRIVATE, seen, 0, 0, 0);
    __atomic_sub_fetch(&l.waiters, 1, __ATOMIC_SEQ_CST);
}
static void Wake(SLock &l) {
    if (__atomic_load_n(&l.waiters, __ATOMIC_SEQ_CST))
        ::syscall(SYS_futex, &l.state, FUTEX_WAKE_PRIVATE, 0x7fffffff, 0, 0, 0);
}
void CSysReadWriteLock::Create(TSysThreadSrwLock &lock) { L(lock).state = L(lock).waiters = 0; }
void CSysReadWriteLock::Destroy(TSysThreadSrwLock &) {}
void CSysReadWriteLock::ReadLock(TSysThreadSrwLock &lock) {
    SLock &l = L(lock);
    for (int spins = 0;;) {
        int s = __atomic_load_n(&l.state, __ATOMIC_RELAXED);
        if (s >= 0) {
            if (__atomic_compare_exchange_n(&l.state, &s, s + 1, false, __ATOMIC_ACQUIRE, __ATOMIC_RELAXED))
                return;
        } else if (++spins < 64)
            __asm__ volatile("yield");
        else
            Wait(l, s);
    }
}
void CSysReadWriteLock::WriteLock(TSysThreadSrwLock &lock) {
    SLock &l = L(lock);
    for (int spins = 0;;) {
        int s = __atomic_load_n(&l.state, __ATOMIC_RELAXED);
        if (s == 0) {
            if (__atomic_compare_exchange_n(&l.state, &s, -1, false, __ATOMIC_ACQUIRE, __ATOMIC_RELAXED))
                return;
        } else if (++spins < 64)
            __asm__ volatile("yield");
        else
            Wait(l, s);
    }
}
void CSysReadWriteLock::ReadUnlock(TSysThreadSrwLock &lock) {
    if (__atomic_sub_fetch(&L(lock).state, 1, __ATOMIC_SEQ_CST) == 0)
        Wake(L(lock));
}
void CSysReadWriteLock::WriteUnlock(TSysThreadSrwLock &lock) {
    __atomic_store_n(&L(lock).state, 0, __ATOMIC_SEQ_CST);
    Wake(L(lock));
}
}  // namespace NRadEngine
