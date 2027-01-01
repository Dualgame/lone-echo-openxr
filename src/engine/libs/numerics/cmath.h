#pragma once
#include <math.h>
#include "engine/libs/essentials/utils.h"
#include <cmath>
#include <stdlib.h>
#include <xmmintrin.h>
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine {

class CMath {
public:
    template <class T> static T Square(T a) { return a * a; }
    template <class T> static T Cube(T a) { return a * a * a; }
    static int Min(int a, int b) { return a < b ? a : b; }
    static __int64 Min(__int64 a, __int64 b) { return a < b ? a : b; }
#ifdef LEQ_ANDROID  // the same as minss and maxss, also for NaN; through the SSE names it was 5 instructions in place of 2, in 311 functions
    static float Min(float a, float b) { return a < b ? a : b; }
    static float Max(float a, float b) { return a > b ? a : b; }
#else
    static float Min(float a, float b) { float r; _mm_store_ss(&r, _mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); return r; }
#endif
    static int Max(int a, int b) { return a > b ? a : b; }
    static __int64 Max(__int64 a, __int64 b) { return a > b ? a : b; }
#ifndef LEQ_ANDROID
    static float Max(float a, float b) { float r; _mm_store_ss(&r, _mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); return r; }
#endif
    template <class T> static T ShiftR(T a, unsigned __int64 n) { return a >> n; }
    template <class T> static T RotateL(T a, unsigned __int64 n) { const unsigned __int64 bits = sizeof(T) * 8; n &= bits - 1; return (a << n) | ShiftR<T>(a, bits - n); }
    template <class T> static T Min(T a, T b) { return a < b ? a : b; }
    template <class T> static T Max(T a, T b) { return a >= b ? a : b; }
    template <class T> static T Min(T a, T b, T c) { return Min<T>(Min<T>(a, b), c); }
    template <class T> static T Min(T a, T b, T c, T d) { return Min<T>(Min<T>(a, b, c), d); }
    template <class T> static T Min(T a, T b, T c, T d, T e) { return Min<T>(Min<T>(a, b, c, d), e); }
    template <class T> static T Min(T a, T b, T c, T d, T e, T f) { return Min<T>(Min<T>(a, b, c, d, e), f); }
    template <class T> static T Max(T a, T b, T c) { return Max<T>(Max<T>(a, b), c); }
    template <class T> static T Max(T a, T b, T c, T d) { return Max<T>(Max<T>(a, b, c), d); }
    template <class T> static T Max(T a, T b, T c, T d, T e) { return Max<T>(Max<T>(a, b, c, d), e); }
    template <class T> static T Max(T a, T b, T c, T d, T e, T f) { return Max<T>(Max<T>(a, b, c, d, e), f); }
    template <class T> static T &ModClamp(T &a, T m) {
        a %= m;
        if (a < 0)
            a += m;
        return a;
    }
    template <class T> static T Abs(T a) { return Max<T>(a, -a); }
    static __int64 Abs(__int64 a) { return _abs64(a); }
    template <class T> static T MaxMag(T a, T b) { return Abs<T>(a) > Abs<T>(b) ? a : b; }
    template <class T> static T ModAdd(T a, T b, T m) {
        T r = a + b;
        return ModClamp(r, m);
    }
    template <class T> static T ModSub(T a, T b, T m) {
        T d = m + ModClamp(a, m) - ModClamp(b, m);
        T pos = ModClamp(d, m);
        T neg = pos - m;
        return Abs(pos) < Abs(neg) ? pos : neg;
    }
    template <class T> static __int64 ModCmp(T a, T b, T m) {
        a = ModClamp(a, m);
        b = ModClamp(b, m);
        return a > b ? (a - b <= b + m - a ? 1 : -1) : b > a ? (b - a <= a + m - b ? -1 : 1) : 0;
    }
    template <class T> static unsigned int ModGE(T a, T b, T m) { return ModCmp(a, b, m) >= 0; }
    template <class T> static unsigned int ModLT(T a, T b, T m) { return ModCmp(a, b, m) < 0; }
    template <class T> static unsigned int ModGT(T a, T b, T m) { return ModCmp(a, b, m) > 0; }
    template <class T> static unsigned int ModLE(T a, T b, T m) { return ModCmp(a, b, m) <= 0; }
    template <class T> static unsigned int ModEQ(T a, T b, T m) { return ModCmp(a, b, m) == 0; }
    static float Abs(float a) { return fabs(a); }
    static double Abs(double a) { return fabs(a); }
    static unsigned short Abs(unsigned short a) { return a; }
    static float Clamp(float v, float lo, float hi) { return Min<float>(hi, Max<float>(v, lo)); }
    template <class T> static T Clamp(T v, T lo, T hi) { return Min<T>(hi, Max<T>(v, lo)); }
    static double Clamp(double v, double lo, double hi) { double r = v > lo ? v : lo; return r < hi ? r : hi; }
    template <class S, class T> static T Lerp(S t, T a, T b) { return T(a * (1.0f - t) + b * t); }
    static float Saturate(float a) { return Clamp(a, 0.0f, 1.0f); }
    template <class T> static T &AccumSaturate(T &a, T b) { return a = Saturate(a + b); }
    static float Floor(float a) { return floorf(a); }
    static float Sign(float a) { return (float)(a > 0.0f) - (float)(a < 0.0f); }
    template <class T> static T Sign(T a) { return (T)(a > T(0)) - (T)(a < T(0)); }
    static float Ceil(float a) { return ceilf(a); }
    static float Trunc(float a) { return (float)(int)a; }
    static float Round(float a) { return floorf(a + 0.5f); }
    static float Frac(float v) { return v - floorf(v); }
    static int RealToInt32_Floor(float a) { return (int)Floor(a); }
    static int RealToInt32_Trunc(float a) { return (int)Trunc(a); }
    static int RealToInt32_Round(float a) { return (int)Round(a); }
    static __int64 RealToInt64_Round(float a) { return (__int64)Round(a); }
    static float Int32ToReal(int a) { return (float)a; }
    static unsigned int RealToUInt32_Round(float a) { return (unsigned int)Round(a); }
    template <class T> static T ExpBlend_(T a, T b, T c) { return b < 1.1920929e-07f ? 0.0f : Pow(a, c) / Pow(b, c - 1.0f); }
    template <class T> static T ExpBlend(T a, T b, T c) {
        a = Saturate(a);
        b = Clamp(b, 0.0f, 0.9999f);
        c = Clamp(c, 0.0f, 0.9999f);
        T e = 2.0f / (1.0f - c) - 1.0f;
        T r = a < b ? ExpBlend_(a, b, e) : 1.0f - ExpBlend_(1.0f - a, 1.0f - b, e);
        return Saturate(r);
    }
    static unsigned int FuzzyCmpLT(float a, float b, float eps) { return a + eps < b; }
    static unsigned int FuzzyCmpLE(float a, float b, float eps) { return a - eps <= b; }
    static unsigned int FuzzyCmpGT(float a, float b, float eps) { return a > b + eps; }
    static unsigned int FuzzyCmpGE(float a, float b, float eps) { return a >= b - eps; }
    static unsigned int FuzzyCmpEQ(float a, float b, float eps) { return Abs(a - b) <= eps; }
    static unsigned int FuzzyCmpEQ(double a, double b, double eps) { return Abs(a - b) <= eps; }
    static unsigned int FuzzyCmpNE(float a, float b, float eps) { return Abs(a - b) > eps; }
    static float InvSqrtApprox(float z) { return 1.0f / sqrtf(z); }
    static float InvSqrt(float z) { return 1.0f / sqrtf(z); }
    static double InvSqrt(double z) { return 1.0 / sqrt(z); }
    static float Sqrt(float z) { return sqrtf(z); }
    static double Sqrt(double z) { return sqrt(z); }
    template <class T> static T Wrap(T v, T c0, T c1) {
        do { } while (0);
        T range = c1 - c0;
        while (v < c0)
            v += range;
        while (v > c1)
            v -= range;
        return v;
    }
    template <class T> static unsigned int SameSign(T a, T b) { return a * b >= T(0); }
    static float Unlerp(float a, float b, float v) { return (v - a) / (b - a); }
    template <class T> static T UnlerpSaturate(T v, T a, T b) { return Saturate((v - a) / (b - a)); }
    template <class S, class T> static unsigned int Unlerp(S v, T a, T b, S &t) {
        T range = b - a;
        t = (v - a) / range;
        return Abs(range) > 1.1920929e-07f;
    }
    static unsigned int Unlerp(float a, float b, float v, float &t) { float range = b - a; t = (v - a) / range; return 1; }
    static unsigned int Clamp(unsigned int v, unsigned int lo, unsigned int hi) { return Min(hi, Max(v, lo)); }
    static unsigned __int64 Clamp(unsigned __int64 v, unsigned __int64 lo, unsigned __int64 hi) { return Min(hi, Max(v, lo)); }
    static float Log(float a) { return logf(a); }
    static double Log(double a) { return log(a); }
    static float Log2(float a) { return logf(a) * 1.44269504f; }
    static float Exp(float a) { return expf(a); }
    static float Exp2(float v) { return expf(v * 0.693147182f); }
    static float Pow(float a, float b) { return powf(a, b); }
    static double Pow(double a, double b) { return pow(a, b); }
    static unsigned int RoundToPowerOf2(unsigned int v) {
        v--;
        v |= v >> 1;
        v |= v >> 2;
        v |= v >> 4;
        v |= v >> 8;
        v |= v >> 16;
        v++;
        return v;
    }
    static unsigned __int64 NextPowerOf2(unsigned __int64 v) {
        unsigned __int64 p = 1;
        unsigned __int64 e = 0;
        while (p < v) {
            p <<= 1;
            ++e;
        }
        return e;
    }
    static float Mod(float a, float b) { return fmodf(a, b); }
    static float Sin(float a) { return sinf(a); }
    static double Sin(double a) { return sin(a); }
    static float Cos(float a) { return cosf(a); }
    static double Cos(double a) { return cos(a); }
    static float Tan(float a) { return tanf(a); }
    static double Tan(double a) { return tan(a); }
    static void SinCos(float z, float &s, float &c) { s = Sin(z); c = Cos(z); }
    static float ArcSin(float a) { RAD_ASSERT(z >= -1.0f); RAD_ASSERT(z <= 1.0f); return asinf(a); }
    static float ArcCos(float a) { RAD_ASSERT(a >= -1.0f); RAD_ASSERT(a <= 1.0f); return acosf(a); }
    static double ArcCos(double a) { RAD_ASSERT(a >= -1.0); RAD_ASSERT(a <= 1.0); return acos(a); }
    static float ArcTan(float a) { return atanf(a); }
    static double ArcTan(double a) { return atan(a); }
    static float ArcTan2(float y, float x) { return atan2f(y, x); }
    static double ArcTan2(double y, double x) { return atan2(y, x); }
    static float Hypot(float x, float y) { return Sqrt(x * x + y * y); }
    static float NormalizeAngle(float angle, float minangle) {
        angle -= minangle;
        angle = Mod(angle, 6.28318548f);
        if (angle < 0.0f)
            angle += 6.28318548f;
        return angle + minangle;
    }
    static unsigned int IsPowerOf2(unsigned __int64 x) { return (x & (x - 1)) == 0; }
};

}
#include <stddef.h>
namespace NRadEngine {
class CSinCos {
public:
    float s;
    float c;
    CSinCos(float);
};
}
static_assert(sizeof(::NRadEngine::CSinCos) == 8, "sizeof NRadEngine::CSinCos");
static_assert(offsetof(::NRadEngine::CSinCos, s) == 0, "offsetof NRadEngine::CSinCos::s");
static_assert(offsetof(::NRadEngine::CSinCos, c) == 4, "offsetof NRadEngine::CSinCos::c");
