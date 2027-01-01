#pragma once

#include <xmmintrin.h>
#include <stddef.h>
namespace NRadEngine { enum ENoInit : int; }
namespace NRadEngine { class CInt4; }
namespace NRadEngine { class CUInt4; }
namespace NRadEngine {
class CReal4 {
public:
    ::__m128 bits;
    CReal4();
    CReal4(::NRadEngine::ENoInit);
    CReal4(const ::__m128);
    CReal4(float);
    CReal4(float, float, float, float);
    CReal4(const float *);
    CReal4(const ::NRadEngine::CInt4 &);
    CReal4(const ::NRadEngine::CUInt4 &);
    float operator[](unsigned __int64) const;
    float X() const;
    float Y() const;
    float Z() const;
    float W() const;
    float R() const;
    float G() const;
    float B() const;
    float A() const;
    template <unsigned int X, unsigned int Y, unsigned int Z, unsigned int W> CReal4 Swz10() const;
    template <unsigned int X, unsigned int Y, unsigned int Z, unsigned int W> CReal4 Negate() const;
};
}
static_assert(sizeof(::NRadEngine::CReal4) == 16, "sizeof NRadEngine::CReal4");
static_assert(offsetof(::NRadEngine::CReal4, bits) == 0, "offsetof NRadEngine::CReal4::bits");

namespace NRadEngine {
__forceinline CReal4::CReal4() : bits(_mm_setzero_ps()) {}
__forceinline CReal4::CReal4(ENoInit) {}
}

#include "engine/libs/simd/intrin_x86.h"
namespace NRadEngine {
__forceinline CReal4::CReal4(const __m128 v) : bits(v) {}
__forceinline CReal4::CReal4(float splat) : bits(NRadSimd::o32_load(splat)) {}
__forceinline float CReal4::X() const { return _mm_cvtss_f32(bits); }
__forceinline CReal4 Min(const CReal4 &a, const CReal4 &b) { return CReal4(NRadSimd::r32_min(a.bits, b.bits)); }
__forceinline CReal4 Max(const CReal4 &a, const CReal4 &b) { return CReal4(NRadSimd::r32_max(a.bits, b.bits)); }
}
