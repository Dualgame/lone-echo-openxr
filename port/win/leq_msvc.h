#pragma once
// The few builtins of clang that the shared headers of the port use, for cl on x64. There a plain load is an acquire and a plain store a release; the compiler must only keep the order
#include <intrin.h>
#include <string.h>
enum { __ATOMIC_RELAXED = 0, __ATOMIC_ACQUIRE = 2, __ATOMIC_RELEASE = 3 };
template <class T> inline T __atomic_load_n(const T *p, int) {
    const T v = *const_cast<const volatile T *>(p);
    _ReadWriteBarrier();
    return v;
}
template <class T, class V> inline void __atomic_store_n(T *p, V v, int) {
    _ReadWriteBarrier();
    *const_cast<volatile T *>(p) = (T)v;
}
inline unsigned __int64 __atomic_fetch_add(unsigned __int64 *p, unsigned __int64 n, int) { return (unsigned __int64)_InterlockedExchangeAdd64((volatile __int64 *)p, (__int64)n); }
#define __builtin_expect(value, likely) (value)
#define strncasecmp _strnicmp
#define strcasecmp _stricmp
