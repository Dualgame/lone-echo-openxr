#pragma once

#include <xmmintrin.h>
#include <stddef.h>
namespace NRadEngine { enum ENoInit : int; }
namespace NRadEngine { class CReal4; }
namespace NRadEngine { class CQuat; }
namespace NRadEngine {
class CQuat {
public:
    ::__m128 bits;
    CQuat();
    CQuat(::NRadEngine::ENoInit);
    CQuat(const ::__m128);
    CQuat(const ::NRadEngine::CReal4 &);
    CQuat(const ::NRadEngine::CReal4 &, const ::NRadEngine::CReal4 &);
    CQuat(const ::NRadEngine::CQuat &, const ::NRadEngine::CQuat &);
    CQuat(float, float, float, float);
    CQuat(const float *);
    float operator[](unsigned __int64) const;
    float X() const;
    float Y() const;
    float Z() const;
    float W() const;
};
}
static_assert(sizeof(::NRadEngine::CQuat) == 16, "sizeof NRadEngine::CQuat");
static_assert(offsetof(::NRadEngine::CQuat, bits) == 0, "offsetof NRadEngine::CQuat::bits");
