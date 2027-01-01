#pragma once

#include <xmmintrin.h>
#include <stddef.h>
namespace NRadEngine { enum ENoInit : int; }
namespace NRadEngine {
class CUInt4 {
public:
    ::__m128 bits;
    CUInt4();
    CUInt4(::NRadEngine::ENoInit);
    CUInt4(const ::__m128);
    CUInt4(unsigned int);
    CUInt4(unsigned int, unsigned int, unsigned int, unsigned int);
    CUInt4(const unsigned int *);
    unsigned int operator[](unsigned __int64) const;
    unsigned int X() const;
    unsigned int Y() const;
    unsigned int Z() const;
    unsigned int W() const;
    unsigned int R() const;
    unsigned int G() const;
    unsigned int B() const;
    unsigned int A() const;
};
}
static_assert(sizeof(::NRadEngine::CUInt4) == 16, "sizeof NRadEngine::CUInt4");
static_assert(offsetof(::NRadEngine::CUInt4, bits) == 0, "offsetof NRadEngine::CUInt4::bits");
