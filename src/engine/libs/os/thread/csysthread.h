#pragma once

namespace NRadEngine {

struct CSysThreadMutex;

class CSysThread {
public:
    static void Sleep(unsigned __int64);
    static void PrecisionSleep(unsigned __int64);
    static void SpinSleep(unsigned __int64);
    static void SpinSleep(unsigned __int64, unsigned __int64, unsigned __int64);
    static void YieldThread();
    static void SetHighPriority();
    static void SetHighPriority(const unsigned __int64 &);
    static void SetNormalPriority();
    static void SetNormalPriority(const unsigned __int64 &);
    static void SetLowPriority();
    static void SetLowPriority(const unsigned __int64 &);
    static void SetAffinityMask(const unsigned __int64 &, unsigned __int64);
    static void CreateMutex(CSysThreadMutex &);
    static void DestroyMutex(CSysThreadMutex &);
    static void LockMutex(CSysThreadMutex &);
    static unsigned int TryLockMutex(CSysThreadMutex &);
    static void UnlockMutex(CSysThreadMutex &);
    static unsigned int CreateNamedMutex(unsigned __int64 &, const char *, unsigned int);
    static unsigned int OpenNamedMutex(unsigned __int64 &, const char *, unsigned int);
    static void CloseNamedMutex(unsigned __int64 &);
    static void LockNamedMutex(unsigned __int64 &);
    static unsigned int LockNamedMutex(const char *, unsigned __int64 &, unsigned __int64, unsigned int *);
    static void UnlockNamedMutex(unsigned __int64 &);
    static unsigned int NamedMutexExists(const char *);
    static unsigned int NamedMutexAbandoned(const char *);
    static void CreateCondition(unsigned __int64 &);
    static void DestroyCondition(unsigned __int64 &);
    static unsigned int WaitCondition(unsigned __int64 &, CSysThreadMutex &, unsigned __int64);
    static void SignalCondition(unsigned __int64 &);
    static void SignalConditionAll(unsigned __int64 &);
    static void CreateWaitEvent(unsigned __int64 &, unsigned int, unsigned int);
    static void DestroyWaitEvent(unsigned __int64);
    static unsigned int WaitOnEvent(unsigned __int64, unsigned __int64);
    static void SignalWaitEvent(unsigned __int64);
    static void ResetWaitEvent(unsigned __int64);
    static void CreateSemaphore(unsigned __int64 &, unsigned int, unsigned int);
    static void DestroySemaphore(unsigned __int64 &);
    static void WaitOnSemaphore(unsigned __int64 &);
    static void SignalSemaphore(unsigned __int64 &);
    static unsigned int AtomicUpdateVariable32(volatile RAD_LONG *, int, int);
    static unsigned int AtomicUpdateVariable64(volatile __int64 *var, __int64 compare, __int64 newval);
    static unsigned int AtomicUpdatePointer(void *volatile *, void *, void *);
    static RAD_LONG AtomicAddVariable32(volatile RAD_LONG *, int);
    static __int64 AtomicAddVariable64(volatile __int64 *, __int64);
    static RAD_LONG AtomicOrVariable32(volatile RAD_LONG *, int);
    static __int64 AtomicOrVariable64(volatile __int64 *, __int64);
    static RAD_LONG AtomicAndVariable32(volatile RAD_LONG *, int);
    static __int64 AtomicAndVariable64(volatile __int64 *, __int64);
    static RAD_LONG AtomicIncrementVariable32(volatile RAD_LONG *);
    static __int64 AtomicIncrementVariable64(volatile __int64 *);
    static RAD_LONG AtomicDecrementVariable32(volatile RAD_LONG *);
    static __int64 AtomicDecrementVariable64(volatile __int64 *);
    static void AtomicAddReal(volatile float *, float);
    static void GenerateThread(unsigned __int64 &, unsigned __int64 &, __int64 (*)(void *), void *, const char *, unsigned __int64);
    static __int64 WaitForThreadToEnd(const unsigned __int64 &);
    static void CloseThread(const unsigned __int64 &);
    static void GetCurThreadId(unsigned __int64 &);
    static void GetCurThreadHandle(unsigned __int64 &);
    static void GetCurrentProcessId(unsigned __int64 &);
    static void GetThreadId(const unsigned __int64 &, unsigned __int64 &);
    static unsigned int IsMainThread();
    static int CreateTLS();
    static void DestroyTLS(int);
    static void SetTLS(int, void *);
    static void *GetTLS(int);
};
static_assert(sizeof(::NRadEngine::CSysThread) == 1, "sizeof NRadEngine::CSysThread");

}

#include "os/thread/csysthread_win_xb1.h"

#include "essentials/utils.h"
namespace NRadEngine {
inline void CSysThread::AtomicAddReal(volatile float *var, float value) {
    volatile RAD_LONG *intvar = (volatile RAD_LONG *)var;
    RAD_LONG oldint, newint;
    do {
        float curvar = *var;
        oldint = bitcast_<RAD_LONG>(curvar);
        newint = bitcast_<RAD_LONG>(curvar + value);
    } while (!AtomicUpdateVariable32(intvar, oldint, newint));
}
}
