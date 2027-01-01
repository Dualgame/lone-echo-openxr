#pragma once
#if defined(LEQ_ANDROID) && defined(__aarch64__)
#include <arm_neon.h>
#endif
#include "numerics/cmath.h"
#include "numerics/cobb.h"
#include "numerics/c3vector.h"
#include "numerics/cbox.h"
#include "numerics/csphere.h"

namespace NRadEngine {
enum EDopPlanes : int { eDopBoxPlanes = 1, eDopEdgePlanes = 2, eDopCornerPlanes = 4, eDopBoxEdgePlanes = 3, eDopBoxCornerPlanes = 5, eDopEdgeCornerPlanes = 6, eDopAllPlanes = 7 };
}
namespace NRadEngine {
enum EDopNumSlabs : int { eDopNumBoxSlabs = 3, eDopNumEdgeSlabs = 6, eDopNumCornerSlabs = 4 };
}
namespace NRadEngine {
template <int N> class CKDop {
public:
    float l[3 * N];
    float h[3 * N];
protected:
    void BoxSlabRanges(const C3Vector &v, float *__restrict r) const;
    void EdgeSlabRanges(const C3Vector &v, float *__restrict r) const;
    void BoxSlabAbs(const C3Vector &v, float *__restrict r) const;
    void EdgeSlabAbs(const C3Vector &v, float *__restrict r) const;
    void SlabRanges(const C3Vector &v, float *__restrict r) const;
    void SlabAbs(const C3Vector &v, float *__restrict r) const;
    float ScaleFactor(unsigned __int64 i) const;
public:
    CKDop();
    CKDop(unsigned int invalidate) { if (invalidate) Invalidate(); }
    CKDop(const C3Vector &v);
    CKDop(const CBox &box);
    CKDop(const CSphere &s);
    CKDop(const COBB &box);
    unsigned int Valid() const;
    CBox Bounds() const;
    void Invalidate();
    void Unite(const C3Vector &v);
    void Unite(const CKDop &o);
    void Intersect(const CKDop &o);
    void Stretch(float s);
    void Translate(const C3Vector &v);
    unsigned int Intersects(const CSphere &s) const;
    unsigned int Intersects(const CKDop &o) const;
    static CKDop Union(const CKDop &a, const CKDop &b) { CKDop r = a; r.Unite(b); return r; }
    static CKDop Intersection(const CKDop &a, const CKDop &b);
    static CKDop SweptIntersection(const CKDop &q0, const CKDop &q1, const CKDop &p0, const CKDop &p1, float &t0, float &t1);
    static CKDop Lerp(float t, const CKDop &a, const CKDop &b);
};
}

namespace NRadEngine {
template <int N> inline void CKDop<N>::BoxSlabRanges(const C3Vector &v, float *__restrict r) const {
    r[0] = v.x;
    r[1] = v.y;
    r[2] = v.z;
}
template <int N> inline void CKDop<N>::EdgeSlabRanges(const C3Vector &v, float *__restrict r) const {
    r[0] = v.x + v.y;
    r[1] = v.x + v.z;
    r[2] = v.y + v.z;
    r[3] = v.x - v.y;
    r[4] = v.x - v.z;
    r[5] = v.y - v.z;
}
template <> inline void CKDop<3>::SlabRanges(const C3Vector &v, float *__restrict r) const {
    BoxSlabRanges(v, r);
    EdgeSlabRanges(v, r + 3);
}
template <> inline float CKDop<3>::ScaleFactor(unsigned __int64 i) const { return i < 3 ? 1.0f : 1.41421354f; }
template <int N> inline void CKDop<N>::Invalidate() {
    for (unsigned __int64 i = 0; i < 3 * N; ++i) {
        l[i] = INFINITY;
        h[i] = -INFINITY;
    }
}
template <int N> inline CKDop<N>::CKDop() { Invalidate(); }
template <int N> inline CKDop<N>::CKDop(const C3Vector &v) {
    SlabRanges(v, l);
    for (unsigned __int64 i = 0; i < 3 * N; ++i)
        h[i] = l[i];
}
template <int N> inline CKDop<N>::CKDop(const CSphere &s) {
    float r[3 * N];
    SlabRanges(s.c, r);
    for (unsigned __int64 i = 0; i < 3 * N; ++i) {
        const float d = s.r * ScaleFactor(i);
        l[i] = r[i] - d;
        h[i] = r[i] + d;
    }
}
template <int N> inline void CKDop<N>::Unite(const C3Vector &v) {
    float r[3 * N];
    SlabRanges(v, r);
    for (unsigned __int64 i = 0; i < 3 * N; ++i) {
        l[i] = CMath::Min(l[i], r[i]);
        h[i] = CMath::Max(h[i], r[i]);
    }
}
template <int N> inline CKDop<N>::CKDop(const COBB &box) {
    Invalidate();
    C3Vector points[8];
    box.ComputePoints(points);
    for (unsigned __int64 i = 0; i < 8; ++i)
        Unite(points[i]);
}
template <int N> unsigned int CKDop<N>::Intersects(const CKDop &o) const {
    for (unsigned __int64 i = 0; i < 3 * N; ++i)
        if (l[i] > o.h[i] || o.l[i] > h[i])
            return 0;
    return 1;
}
#if defined(LEQ_ANDROID) && defined(__aarch64__)
template <> inline unsigned int CKDop<3>::Intersects(const CKDop &o) const {  // the same compares, without a branch for each
    const uint32x4_t a = vorrq_u32(vcgtq_f32(vld1q_f32(l), vld1q_f32(o.h)), vcgtq_f32(vld1q_f32(o.l), vld1q_f32(h)));
    const uint32x4_t b = vorrq_u32(vcgtq_f32(vld1q_f32(l + 4), vld1q_f32(o.h + 4)), vcgtq_f32(vld1q_f32(o.l + 4), vld1q_f32(h + 4)));
    const uint32x4_t c = vcgtq_f32(vld1q_f32(l + 5), vld1q_f32(o.h + 5)), d = vcgtq_f32(vld1q_f32(o.l + 5), vld1q_f32(h + 5));  // 5 to 8, twice in part
    return vmaxvq_u32(vorrq_u32(vorrq_u32(a, b), vorrq_u32(c, d))) == 0;
}
#endif
template <int N> inline unsigned int CKDop<N>::Intersects(const CSphere &s) const {
    float r[3 * N];
    SlabRanges(s.c, r);
    for (unsigned __int64 i = 0; i < 3 * N; ++i) {
        const float d = s.r * ScaleFactor(i);
        if (r[i] + d < l[i] || r[i] > h[i] + d)
            return 0;
    }
    return 1;
}
template <int N> void CKDop<N>::Unite(const CKDop &o) {
    for (unsigned __int64 i = 0; i < 3 * N; ++i) {
        l[i] = CMath::Min(l[i], o.l[i]);
        h[i] = CMath::Max(h[i], o.h[i]);
    }
}
template <int N> inline unsigned int CKDop<N>::Valid() const {
    for (unsigned __int64 i = 0; i < 3 * N; ++i) {
        if (l[i] > h[i])
            return 0;
    }
    return 1;
}
template <int N> inline void CKDop<N>::Intersect(const CKDop &o) {
    for (unsigned __int64 i = 0; i < 3 * N; ++i) {
        l[i] = CMath::Max(l[i], o.l[i]);
        h[i] = CMath::Min(h[i], o.h[i]);
    }
}
template <int N> inline CKDop<N> CKDop<N>::Intersection(const CKDop &a, const CKDop &b) {
    CKDop r = a;
    r.Intersect(b);
    return r;
}
template <int N> inline void CKDop<N>::Translate(const C3Vector &v) {
    float r[3 * N];
    SlabRanges(v, r);
    for (unsigned __int64 i = 0; i < 3 * N; ++i) {
        l[i] += r[i];
        h[i] += r[i];
    }
}
template <int N> inline void CKDop<N>::Stretch(float s) {
    for (unsigned __int64 i = 0; i < 3 * N; ++i) {
        const float d = s * ScaleFactor(i);
        l[i] -= d;
        h[i] += d;
    }
}
}

namespace NRadEngine {
template <int N> inline CBox CKDop<N>::Bounds() const { return CBox(C3Vector(l[0], l[1], l[2]), C3Vector(h[0], h[1], h[2])); }
}

namespace NRadEngine {
template <int N> inline void CKDop<N>::BoxSlabAbs(const C3Vector &v, float *__restrict r) const {
    r[0] = v.x;
    r[1] = v.y;
    r[2] = v.z;
}
template <int N> inline void CKDop<N>::EdgeSlabAbs(const C3Vector &v, float *__restrict r) const {
    r[0] = v.x + v.y;
    r[1] = v.x + v.z;
    r[2] = v.y + v.z;
    r[3] = v.x + v.y;
    r[4] = v.x + v.z;
    r[5] = v.y + v.z;
}
template <> inline void CKDop<3>::SlabAbs(const C3Vector &v, float *__restrict r) const {
    BoxSlabAbs(v, r);
    EdgeSlabAbs(v, r + 3);
}
template <int N> inline CKDop<N>::CKDop(const CBox &box) {
    float center[3 * N];
    SlabRanges(box.Center(), center);
    float extent[3 * N];
    SlabAbs((box.t - box.b) * 0.5f, extent);
    for (unsigned __int64 i = 0; i < 3 * N; ++i) {
        l[i] = center[i] - extent[i];
        h[i] = center[i] + extent[i];
    }
}
}

#include "engine/libs/numerics/cmath.h"
namespace NRadEngine {
template <int N> CKDop<N> CKDop<N>::Lerp(float t, const CKDop &a, const CKDop &b) {
    CKDop r(0u);
    for (unsigned __int64 i = 0; i < 3 * N; ++i) {
        r.l[i] = CMath::Lerp(t, a.l[i], b.l[i]);
        r.h[i] = CMath::Lerp(t, a.h[i], b.h[i]);
    }
    return r;
}
template <int N> CKDop<N> CKDop<N>::SweptIntersection(const CKDop &q0, const CKDop &q1, const CKDop &p0, const CKDop &p1, float &begin, float &end) {
    begin = 0.0f;
    end = 1.0f;
    for (unsigned __int64 i = 0; i < 3 * N; ++i) {
        if ((q1.l[i] > q0.h[i] && p1.l[i] > p0.h[i]) || (q0.l[i] > q1.h[i] && p0.l[i] > p1.h[i]))
            return CKDop();
        float t;
        if (CMath::Unlerp<float, float>(q1.l[i], q0.h[i], p0.h[i] + q1.l[i] - p1.l[i], t)) {
            if (q1.l[i] > q0.h[i])
                begin = CMath::Max(begin, t);
            else if (p1.l[i] > p0.h[i])
                end = CMath::Min(end, t);
        }
        if (CMath::Unlerp<float, float>(q1.h[i], q0.l[i], p0.l[i] + q1.h[i] - p1.h[i], t)) {
            if (q0.l[i] > q1.h[i])
                begin = CMath::Max(begin, t);
            else if (p0.l[i] > p1.h[i])
                end = CMath::Min(end, t);
        }
    }
    const float e = end, b = begin;
    if (!(e > b))
        return CKDop();
    return Intersection(Union(Lerp(b, q0, p0), Lerp(e, q0, p0)), Union(Lerp(b, q1, p1), Lerp(e, q1, p1)));
}
}
