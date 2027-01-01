#pragma once

namespace NRadEngine {
enum ECPUExtensions : int { eSSE = 1, eSSE2 = 2, eSSE3 = 4, eSSE4_1 = 8, eSSE4_2 = 16, eAVX = 32, eAVX2 = 64 };
}

#include <intrin.h>
namespace NRadEngine {
__forceinline int LastBitSet(unsigned int v) {
    unsigned RAD_LONG index;
    if (!_BitScanReverse(&index, v))
        return -1;
    return (int)index;
}
}

namespace NRadEngine {
__forceinline int FirstBitSet(unsigned int v) {
    unsigned RAD_LONG index;
    if (!_BitScanForward(&index, v))
        return -1;
    return (int)index;
}
}

namespace NRadEngine {
inline unsigned int QueryCPUExtensions() {
#ifdef LEQ_ANDROID
    return eSSE | eSSE2 | eSSE3 | eSSE4_1 | eSSE4_2;  // sse2neon covers these; no AVX path on arm64
#else
    unsigned ret=0;
    int cpuinfo[4];
    __cpuid(cpuinfo,0);
    int numids=cpuinfo[0];
    if(numids>=1) {
        __cpuid(cpuinfo,1);
        if(cpuinfo[3]&(1<<25)) ret|=1;
        if(cpuinfo[3]&(1<<26)) ret|=2;
        if(cpuinfo[2]&1) ret|=4;
        if(cpuinfo[2]&(1<<19)) ret|=8;
        if(cpuinfo[2]&(1<<20)) ret|=16;
        if((cpuinfo[2]&(1<<27)) && (cpuinfo[2]&(1<<28)) && (_xgetbv(0)&6)) {
            ret|=32;
            if(numids>=7) {
                __cpuid(cpuinfo,7);
                if(cpuinfo[1]&32) ret|=64;
            }
        }
    }
    return ret;
#endif
}
}
