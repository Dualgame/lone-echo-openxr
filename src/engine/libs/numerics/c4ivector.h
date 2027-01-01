#pragma once

#include <stddef.h>
namespace NRadEngine { class C2iVector; }
namespace NRadEngine { class C3iVector; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { class C4iVector; }
namespace NRadEngine {
class C4iVector {
public:
    int x;
    int y;
    int z;
    int w;
    C4iVector(bool);
    C4iVector(int = 0);
    C4iVector(int, int, int, int);
    C4iVector(const ::NRadEngine::C2iVector &);
    C4iVector(const ::NRadEngine::C3iVector &);
    C4iVector(const ::NRadEngine::C4Vector &);
    void Get(int &, int &, int &, int &) const;
    void Set(int, int, int, int);
    operator ::NRadEngine::C2iVector() const;
    operator ::NRadEngine::C3iVector() const;
    ::NRadEngine::C4iVector & operator+=(const ::NRadEngine::C4iVector &);
    ::NRadEngine::C4iVector & operator+=(int);
    ::NRadEngine::C4iVector & operator-=(const ::NRadEngine::C4iVector &);
    ::NRadEngine::C4iVector & operator-=(int);
    ::NRadEngine::C4iVector & operator*=(const ::NRadEngine::C4iVector &);
    ::NRadEngine::C4iVector & operator*=(int);
    ::NRadEngine::C4iVector & operator/=(const ::NRadEngine::C4iVector &);
    ::NRadEngine::C4iVector & operator/=(int);
    ::NRadEngine::C4iVector operator-() const;
    int SquaredMag() const;
    int Mag() const;
    int SumC() const;
    unsigned int IsUnit() const;
    void Normalize();
    void SetMag(const int);
    static ::NRadEngine::C4iVector Min(const ::NRadEngine::C4iVector &, const ::NRadEngine::C4iVector &);
    static ::NRadEngine::C4iVector Max(const ::NRadEngine::C4iVector &, const ::NRadEngine::C4iVector &);
    void Minimize(const ::NRadEngine::C4iVector &);
    void Maximize(const ::NRadEngine::C4iVector &);
    static int Dot(const ::NRadEngine::C4iVector &, const ::NRadEngine::C4iVector &);
};
}
static_assert(sizeof(::NRadEngine::C4iVector) == 16, "sizeof NRadEngine::C4iVector");
static_assert(offsetof(::NRadEngine::C4iVector, x) == 0, "offsetof NRadEngine::C4iVector::x");
static_assert(offsetof(::NRadEngine::C4iVector, y) == 4, "offsetof NRadEngine::C4iVector::y");
static_assert(offsetof(::NRadEngine::C4iVector, z) == 8, "offsetof NRadEngine::C4iVector::z");
static_assert(offsetof(::NRadEngine::C4iVector, w) == 12, "offsetof NRadEngine::C4iVector::w");

namespace NRadEngine {
inline C4iVector::C4iVector(int v) : x(v), y(v), z(v), w(v) {}
inline C4iVector::C4iVector(int ax, int ay, int az, int aw) : x(ax), y(ay), z(az), w(aw) {}
}

#include "engine/libs/numerics/c4vector.h"
inline NRadEngine::C4Vector::C4Vector(const C4iVector &v) : x((float)v.x), y((float)v.y), z((float)v.z), w((float)v.w) {}
