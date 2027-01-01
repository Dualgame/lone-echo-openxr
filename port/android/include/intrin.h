// MSVC <intrin.h> names the shared engine code uses, on clang / ARM64.
#pragma once
#include "leq_sse.h"
#include <alloca.h>
#include <stdlib.h>
#include <strings.h>
#define EVQ_INL static inline __attribute__((always_inline))

#define __popcnt64(v) ((unsigned long long)__builtin_popcountll(v))
#define __popcnt(v) ((unsigned int)__builtin_popcount(v))
// _BitScan*, _rotl / _rotr / _InterlockedCompareExchangePointer are clang builtins under -fms-extensions.
#define _byteswap_ushort __builtin_bswap16
#define _byteswap_ulong __builtin_bswap32
#define _byteswap_uint64 __builtin_bswap64

// MSVC's 32-bit interlocked calls take long; on LP64 that is 64 bits, so the 32-bit forms are templates over the 4-byte types.
// An address that crosses a 16-byte block goes through the lock of port/src/leq_atomic.cpp (the CPU has no atomic operation for it, x86 has).
void LeqSplitLock();
void LeqSplitUnlock();
template <class T> EVQ_INL bool LeqSplit(volatile T *p) { return __builtin_expect(((unsigned long)p & 15) + sizeof(T) > 16, 0); }
template <class T, class F> __attribute__((noinline)) T LeqSplitUpdate(volatile T *p, F f) {
    T old, value;
    LeqSplitLock();
    __builtin_memcpy(&old, (void *)p, sizeof(T));
    value = f(old);
    __builtin_memcpy((void *)p, &value, sizeof(T));
    LeqSplitUnlock();
    return old;
}
template <class T, class U> EVQ_INL T _InterlockedExchangeAdd(volatile T *p, U v) {
    static_assert(sizeof(T) == 4 || sizeof(T) == 8, "");
    return LeqSplit(p) ? LeqSplitUpdate(p, [=](T o) { return (T)(o + (T)v); }) : __sync_fetch_and_add(p, (T)v);
}
template <class T> EVQ_INL T _InterlockedIncrement(volatile T *p) { return (T)(_InterlockedExchangeAdd(p, 1) + 1); }
template <class T> EVQ_INL T _InterlockedDecrement(volatile T *p) { return (T)(_InterlockedExchangeAdd(p, -1) - 1); }
template <class T, class U> EVQ_INL T _InterlockedOr(volatile T *p, U v) { return LeqSplit(p) ? LeqSplitUpdate(p, [=](T o) { return (T)(o | (T)v); }) : __sync_fetch_and_or(p, (T)v); }
template <class T, class U> EVQ_INL T _InterlockedAnd(volatile T *p, U v) { return LeqSplit(p) ? LeqSplitUpdate(p, [=](T o) { return (T)(o & (T)v); }) : __sync_fetch_and_and(p, (T)v); }
template <class T, class U> EVQ_INL T _InterlockedExchange(volatile T *p, U v) { return LeqSplit(p) ? LeqSplitUpdate(p, [=](T) { return (T)v; }) : __atomic_exchange_n(p, (T)v, __ATOMIC_SEQ_CST); }
template <class T, class U, class V> EVQ_INL T _InterlockedCompareExchange(volatile T *p, U v, V c) {
    return LeqSplit(p) ? LeqSplitUpdate(p, [=](T o) { return o == (T)c ? (T)v : o; }) : __sync_val_compare_and_swap(p, (T)c, (T)v);
}
#define _InterlockedExchangeAdd64 _InterlockedExchangeAdd
#define _InterlockedIncrement64 _InterlockedIncrement
#define _InterlockedDecrement64 _InterlockedDecrement
#define _InterlockedOr64 _InterlockedOr
#define _InterlockedAnd64 _InterlockedAnd
#define _InterlockedExchange64 _InterlockedExchange
#define _InterlockedCompareExchange64 _InterlockedCompareExchange
#define _ReadWriteBarrier() __asm__ __volatile__("" ::: "memory")
#define _alloca alloca
#ifndef __debugbreak
#define __debugbreak() __asm__ volatile("brk #1")  // the shipped code goes on after the instruction (CDeferredMethodQueue::QueueFunctor): not __builtin_trap()
#endif
