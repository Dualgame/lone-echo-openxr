// Force-included in front of every translation unit (CMakeLists.txt): MSVC spellings that clang does not know on Android.
// Started from the shim of echovr_quest_src; the rad15 forward declarations are left out, this tree is rad14.
#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include <wchar.h>
#include <float.h>
#include <limits.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#ifdef __cplusplus
#include <new>
#include <limits>
#include <type_traits>
#include <utility>
#endif
#include "intrin.h"
#define __PLACEMENT_NEW_INLINE  // cmemory.h: <new> above has the two functions
#ifdef __cplusplus
#include "leq_method.h"
#include "leq_sym.h"
#include "leq_prof.h"
#endif
#define __stdcall
#define __cdecl
#define __fastcall
#define __vectorcall
#define _stricmp strcasecmp
#define _strnicmp strncasecmp
#define _vsnprintf vsnprintf
#define _snprintf snprintf
#define LEQ_ANDROID 1
#define RAD_LONG int  // `long` of the PC source, 32 bits there (src/leq_pc.h)

#define _abs64 llabs

// MSVC structured exceptions: the Quest builds have no handler at these places (CTaskKernelThread::Main, ThreadMain)
#define __try if (1)
#define __except(...) else
#ifndef FALSE
#define FALSE 0
#define TRUE 1
#endif
#define _I64_MAX 0x7fffffffffffffffll

#ifdef __cplusplus
#define _TRUNCATE ((size_t)-1)
inline int leq_vsnprintf_s(char *dst, size_t size, size_t, const char *format, va_list args) {  // _TRUNCATE form: -1 when the text was cut
    const int length = vsnprintf(dst, size, format, args);
    return length < 0 || (size_t)length >= size ? -1 : length;
}
#define vsnprintf_s leq_vsnprintf_s
inline int _vscprintf(const char *format, va_list args) {
    va_list copy;
    va_copy(copy, args);
    const int length = vsnprintf(0, 0, format, copy);
    va_end(copy);
    return length;
}
#ifdef __cplusplus
// Adreno GPUs take a buffer view only from an offset that is a multiple of 64 bytes and round any other offset down: a view must
static inline unsigned long long LeqViewStep(unsigned long long stride) {
    unsigned long long step = 1;
    while (stride * step % 64)
        ++step;
    return step;
}
#endif
#endif
