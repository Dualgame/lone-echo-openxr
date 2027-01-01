#pragma once

#include <xmmintrin.h>
#include <stddef.h>
namespace NRadEngine { enum ENoInit : int; }
namespace NRadEngine {
class CInt4 {
public:
    ::__m128 bits;
    CInt4();
    CInt4(::NRadEngine::ENoInit);
    CInt4(const ::__m128);
    CInt4(int);
    CInt4(int, int, int, int);
    CInt4(const int *);
    int operator[](unsigned __int64) const;
    int X() const;
    int Y() const;
    int Z() const;
    int W() const;
    int R() const;
    int G() const;
    int B() const;
    int A() const;
};
}
static_assert(sizeof(::NRadEngine::CInt4) == 16, "sizeof NRadEngine::CInt4");
static_assert(offsetof(::NRadEngine::CInt4, bits) == 0, "offsetof NRadEngine::CInt4::bits");
