#pragma once
#include "os/thread/csysthread.h"

#ifndef LEQ_ANDROID  // the Android names come from port/include/intrin.h
extern "C" {
RAD_LONG _InterlockedIncrement(RAD_LONG volatile *);
RAD_LONG _InterlockedDecrement(RAD_LONG volatile *);
RAD_LONG _InterlockedExchangeAdd(RAD_LONG volatile *, RAD_LONG);
RAD_LONG _InterlockedOr(RAD_LONG volatile *, RAD_LONG);
RAD_LONG _InterlockedAnd(RAD_LONG volatile *, RAD_LONG);
RAD_LONG _InterlockedCompareExchange(RAD_LONG volatile *, RAD_LONG, RAD_LONG);
__int64 _InterlockedIncrement64(__int64 volatile *);
__int64 _InterlockedDecrement64(__int64 volatile *);
__int64 _InterlockedExchangeAdd64(__int64 volatile *, __int64);
__int64 _InterlockedOr64(__int64 volatile *, __int64);
__int64 _InterlockedAnd64(__int64 volatile *, __int64);
__int64 _InterlockedCompareExchange64(__int64 volatile *, __int64, __int64);
void *_InterlockedCompareExchangePointer(void *volatile *, void *, void *);
}
#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement, _InterlockedExchangeAdd, _InterlockedOr, _InterlockedAnd)
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedIncrement64, _InterlockedDecrement64, _InterlockedExchangeAdd64)
#pragma intrinsic(_InterlockedOr64, _InterlockedAnd64, _InterlockedCompareExchange64, _InterlockedCompareExchangePointer)
#endif

namespace NRadEngine {

struct CSysThreadMutex {
    unsigned int _data[10];
};
static_assert(sizeof(::NRadEngine::CSysThreadMutex) == 40, "sizeof NRadEngine::CSysThreadMutex");

inline unsigned int CSysThread::AtomicUpdateVariable32(volatile RAD_LONG *var, int comparand, int value) {
    return _InterlockedCompareExchange(var, value, comparand) == comparand;
}
inline unsigned int CSysThread::AtomicUpdateVariable64(volatile __int64 *var, __int64 compare, __int64 newval) {
    return _InterlockedCompareExchange64(var, newval, compare) == compare;
}
inline unsigned int CSysThread::AtomicUpdatePointer(void *volatile *var, void *compare, void *newval) {
    return _InterlockedCompareExchangePointer(var, newval, compare) == compare;
}
inline RAD_LONG CSysThread::AtomicAddVariable32(volatile RAD_LONG *var, int value) { return _InterlockedExchangeAdd(var, value); }
inline __int64 CSysThread::AtomicAddVariable64(volatile __int64 *var, __int64 value) {
    return _InterlockedExchangeAdd64(var, value);
}
inline RAD_LONG CSysThread::AtomicOrVariable32(volatile RAD_LONG *var, int value) { return _InterlockedOr(var, value); }
inline __int64 CSysThread::AtomicOrVariable64(volatile __int64 *var, __int64 value) { return _InterlockedOr64(var, value); }
inline RAD_LONG CSysThread::AtomicAndVariable32(volatile RAD_LONG *var, int value) { return _InterlockedAnd(var, value); }
inline __int64 CSysThread::AtomicAndVariable64(volatile __int64 *var, __int64 value) { return _InterlockedAnd64(var, value); }
inline RAD_LONG CSysThread::AtomicIncrementVariable32(volatile RAD_LONG *var) { return _InterlockedIncrement(var) - 1; }
inline __int64 CSysThread::AtomicIncrementVariable64(volatile __int64 *var) { return _InterlockedIncrement64(var) - 1; }
inline RAD_LONG CSysThread::AtomicDecrementVariable32(volatile RAD_LONG *var) { return _InterlockedDecrement(var) + 1; }
inline __int64 CSysThread::AtomicDecrementVariable64(volatile __int64 *var) { return _InterlockedDecrement64(var) + 1; }

}
