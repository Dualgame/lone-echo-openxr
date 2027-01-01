// The lock of the engine (CSpinLock) for a machine with fewer cores than busy threads. The original only spins. When the thread that holds the lock loses its core,
// the others keep theirs busy with waiting, and the holder does not get one back: seen on the headset, the game thread and three task threads spun for 19 ms.
// Here a thread spins for some microseconds and then sleeps until the lock is free. 0 = free, 1 = held, 2 = held and somebody may sleep.
#pragma once
namespace NLeq {
void SpinLockSlow(volatile int *lock);
void SpinWake(volatile int *lock);
inline void SpinLock(volatile int *lock) {
    int open = 0;
    if (!__atomic_compare_exchange_n(lock, &open, 1, false, __ATOMIC_ACQUIRE, __ATOMIC_RELAXED))
        SpinLockSlow(lock);
}
inline void SpinUnlock(volatile int *lock) {
    if (__atomic_exchange_n(lock, 0, __ATOMIC_RELEASE) == 2)
        SpinWake(lock);
}
extern int gSpinWait;  // 0: spin for ever, as the original (test command "set spinwait 0")
struct SSpinStats { unsigned long long sleeps, ns; };
SSpinStats SpinStats();
}  // namespace NLeq
