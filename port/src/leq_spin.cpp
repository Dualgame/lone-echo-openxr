// See leq_spin.h.
#include "leq_spin.h"

#include "leq_prof.h"

#include <atomic>
#include <linux/futex.h>
#include <stdint.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>

namespace NLeq {
int gSpinWait = 1;
static std::atomic<unsigned long long> gSleeps, gNs;
static int *Plain(volatile int *p) { return (int *)((uintptr_t)p & 0x00ffffffffffffffull); }  // the kernel wants no tag
static uint64_t Now() {
    timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec * 1000000000ull + t.tv_nsec;
}
SSpinStats SpinStats() { return {gSleeps.load(), gNs.load()}; }
void SpinWake(volatile int *lock) { syscall(SYS_futex, Plain(lock), FUTEX_WAKE_PRIVATE, 1, nullptr, nullptr, 0); }
__attribute__((noinline)) void SpinLockSlow(volatile int *lock) {
    for (int i = 0; i < 200 || !gSpinWait; ++i) {  // a few microseconds: most locks are held for less than one
        int open = 0;
        if (!__atomic_load_n(lock, __ATOMIC_RELAXED) && __atomic_compare_exchange_n(lock, &open, 1, false, __ATOMIC_ACQUIRE, __ATOMIC_RELAXED))
            return;
        asm volatile("isb");  // a pause of some ten cycles; "yield" does nothing on these cores
    }
    LEQ_ZONE("wait for a spinlock");
    const uint64_t begin = Now();
    const timespec most = {0, 2000000};  // only a net: code that writes 0 without SpinUnlock would not wake anybody
    while (__atomic_exchange_n(lock, 2, __ATOMIC_ACQUIRE))
        syscall(SYS_futex, Plain(lock), FUTEX_WAIT_PRIVATE, 2, &most, nullptr, 0);
    gSleeps.fetch_add(1, std::memory_order_relaxed);
    gNs.fetch_add(Now() - begin, std::memory_order_relaxed);
}
}  // namespace NLeq
