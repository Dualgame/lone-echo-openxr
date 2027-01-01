#ifndef RAD_ASSERT_MSG
#define RAD_ASSERT_MSG(cond, msg) ((void)0)
#endif
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
const CSymbol64 CPhBody::type_ = RAD_SYM("physics|cphbody");
}

#include "engine/libs/physics/cphbody.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cplane.h"
#include <stddef.h>
#include "physics/cphbody.h"
#include "physics/cphparticle.h"
#include "numerics/cmath.h"
#include "numerics/c33matrix.h"
#include "numerics/c3vector.h"
#include "physics/cphid.h"
#include "numerics/c34matrix.h"
#include "numerics/c4vector.h"
#include "essentials/cmemory.h"
#include "physics/cphgeo.h"
#include "numerics/cbox.h"
#include "numerics/csphere.h"
#include "physics/data/cphdata.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/physics/cphparticle.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/physics/cphbroadphase.h"
#include "engine/libs/physics/cphskeleton.h"
#include "engine/libs/containers/cbitmap.h"
#include "engine/libs/containers/csparsegrid.h"
#include "engine/libs/essentials/callocator.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/numerics/cgeomath_impl.h"
#include "engine/libs/physics/phcollision.h"
#include "engine/libs/threading/cmutex.h"
#include "engine/libs/physics/cphsystem.h"
#include "engine/libs/multicore/ctaskscheduler.h"
#include <math.h>
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { struct SPhFieldContact; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { struct SPhParticleA; }
namespace NRadEngine { class CPhZone; }
namespace NRadEngine { class CBitMap; }
namespace NRadEngine { class CSparseGrid; }
namespace NRadEngine { class CVxAddress; }
namespace NRadEngine {
struct SPhFieldEvalTask {
public:
    ::NRadEngine::CPhBody * b;
    ::NRadEngine::CSimpleTable<::NRadEngine::SPhFieldContact> * contacts;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhFieldEvalTask) == 16, "sizeof NRadEngine::SPhFieldEvalTask");
static_assert(offsetof(::NRadEngine::SPhFieldEvalTask, b) == 0, "offsetof NRadEngine::SPhFieldEvalTask::b");
static_assert(offsetof(::NRadEngine::SPhFieldEvalTask, contacts) == 8, "offsetof NRadEngine::SPhFieldEvalTask::contacts");
namespace NRadEngine {
struct SPhFieldProjectTask {
public:
    ::NRadEngine::CPhBody * b;
    ::NRadEngine::CSimpleTable<::NRadEngine::SPhFieldContact> * contacts;
    float oversolve;
    unsigned int pad_;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhFieldProjectTask) == 24, "sizeof NRadEngine::SPhFieldProjectTask");
static_assert(offsetof(::NRadEngine::SPhFieldProjectTask, b) == 0, "offsetof NRadEngine::SPhFieldProjectTask::b");
static_assert(offsetof(::NRadEngine::SPhFieldProjectTask, contacts) == 8, "offsetof NRadEngine::SPhFieldProjectTask::contacts");
static_assert(offsetof(::NRadEngine::SPhFieldProjectTask, oversolve) == 16, "offsetof NRadEngine::SPhFieldProjectTask::oversolve");
static_assert(offsetof(::NRadEngine::SPhFieldProjectTask, pad_) == 20, "offsetof NRadEngine::SPhFieldProjectTask::pad_");
namespace NRadEngine {
struct SPhFieldEdgeTask {
public:
    ::NRadEngine::CPhBody * b;
    ::NRadEngine::CSimpleTable<::NRadEngine::C3Vector> * distinfo;
    unsigned __int64 start;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhFieldEdgeTask) == 24, "sizeof NRadEngine::SPhFieldEdgeTask");
static_assert(offsetof(::NRadEngine::SPhFieldEdgeTask, b) == 0, "offsetof NRadEngine::SPhFieldEdgeTask::b");
static_assert(offsetof(::NRadEngine::SPhFieldEdgeTask, distinfo) == 8, "offsetof NRadEngine::SPhFieldEdgeTask::distinfo");
static_assert(offsetof(::NRadEngine::SPhFieldEdgeTask, start) == 16, "offsetof NRadEngine::SPhFieldEdgeTask::start");
namespace NRadEngine {
struct SPhLongRangeTask {
public:
    ::NRadEngine::CPhBody * body;
    float kk;
    unsigned int start;
    unsigned int count;
    unsigned int pad_;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhLongRangeTask) == 24, "sizeof NRadEngine::SPhLongRangeTask");
static_assert(offsetof(::NRadEngine::SPhLongRangeTask, body) == 0, "offsetof NRadEngine::SPhLongRangeTask::body");
static_assert(offsetof(::NRadEngine::SPhLongRangeTask, kk) == 8, "offsetof NRadEngine::SPhLongRangeTask::kk");
static_assert(offsetof(::NRadEngine::SPhLongRangeTask, start) == 12, "offsetof NRadEngine::SPhLongRangeTask::start");
static_assert(offsetof(::NRadEngine::SPhLongRangeTask, count) == 16, "offsetof NRadEngine::SPhLongRangeTask::count");
static_assert(offsetof(::NRadEngine::SPhLongRangeTask, pad_) == 20, "offsetof NRadEngine::SPhLongRangeTask::pad_");
namespace NRadEngine {
struct SPhSelfCollRec {
public:
    unsigned short pidx;
    unsigned short next;
};
}
static_assert(sizeof(::NRadEngine::SPhSelfCollRec) == 4, "sizeof NRadEngine::SPhSelfCollRec");
static_assert(offsetof(::NRadEngine::SPhSelfCollRec, pidx) == 0, "offsetof NRadEngine::SPhSelfCollRec::pidx");
static_assert(offsetof(::NRadEngine::SPhSelfCollRec, next) == 2, "offsetof NRadEngine::SPhSelfCollRec::next");
namespace NRadEngine {
struct SPhSelfCollPair {
public:
    unsigned short p0;
    unsigned short p1;
    ::NRadEngine::C3Vector imp;
};
}
static_assert(sizeof(::NRadEngine::SPhSelfCollPair) == 16, "sizeof NRadEngine::SPhSelfCollPair");
static_assert(offsetof(::NRadEngine::SPhSelfCollPair, p0) == 0, "offsetof NRadEngine::SPhSelfCollPair::p0");
static_assert(offsetof(::NRadEngine::SPhSelfCollPair, p1) == 2, "offsetof NRadEngine::SPhSelfCollPair::p1");
static_assert(offsetof(::NRadEngine::SPhSelfCollPair, imp) == 4, "offsetof NRadEngine::SPhSelfCollPair::imp");
namespace NRadEngine {
struct SSkinConstraintTask {
public:
    ::NRadEngine::CPhBody * b;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SSkinConstraintTask) == 8, "sizeof NRadEngine::SSkinConstraintTask");
static_assert(offsetof(::NRadEngine::SSkinConstraintTask, b) == 0, "offsetof NRadEngine::SSkinConstraintTask::b");
namespace NRadEngine {
struct SPhSkinCollQuery {
public:
    ::NRadEngine::CPhBody * b;
    ::NRadEngine::C3Vector com;
    ::NRadEngine::SPad<4> pad_;
    void Triangle(const ::NRadEngine::CPhBody &, unsigned short);
};
}
static_assert(sizeof(::NRadEngine::SPhSkinCollQuery) == 24, "sizeof NRadEngine::SPhSkinCollQuery");
static_assert(offsetof(::NRadEngine::SPhSkinCollQuery, b) == 0, "offsetof NRadEngine::SPhSkinCollQuery::b");
static_assert(offsetof(::NRadEngine::SPhSkinCollQuery, com) == 8, "offsetof NRadEngine::SPhSkinCollQuery::com");
static_assert(offsetof(::NRadEngine::SPhSkinCollQuery, pad_) == 20, "offsetof NRadEngine::SPhSkinCollQuery::pad_");
namespace NRadEngine {
struct SPhBodyAccumTask {
public:
    unsigned __int64 mode;
    unsigned __int64 first;
    unsigned __int64 count;
    unsigned __int64 ncores;
    ::NRadEngine::CPhBody * b;
    ::NRadEngine::SPhParticleA * accum;
    float *max2;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhBodyAccumTask) == 56, "sizeof NRadEngine::SPhBodyAccumTask");
static_assert(offsetof(::NRadEngine::SPhBodyAccumTask, mode) == 0, "offsetof NRadEngine::SPhBodyAccumTask::mode");
static_assert(offsetof(::NRadEngine::SPhBodyAccumTask, first) == 8, "offsetof NRadEngine::SPhBodyAccumTask::first");
static_assert(offsetof(::NRadEngine::SPhBodyAccumTask, count) == 16, "offsetof NRadEngine::SPhBodyAccumTask::count");
static_assert(offsetof(::NRadEngine::SPhBodyAccumTask, ncores) == 24, "offsetof NRadEngine::SPhBodyAccumTask::ncores");
static_assert(offsetof(::NRadEngine::SPhBodyAccumTask, b) == 32, "offsetof NRadEngine::SPhBodyAccumTask::b");
static_assert(offsetof(::NRadEngine::SPhBodyAccumTask, accum) == 40, "offsetof NRadEngine::SPhBodyAccumTask::accum");
static_assert(offsetof(::NRadEngine::SPhBodyAccumTask, max2) == 48, "offsetof NRadEngine::SPhBodyAccumTask::max2");
namespace NRadEngine {
struct SPhFinalizeConstraintsAccumulatorsTask {
public:
    ::NRadEngine::CPhBody * body;
    unsigned int start;
    unsigned int count;
    float *max2;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhFinalizeConstraintsAccumulatorsTask) == 24, "sizeof NRadEngine::SPhFinalizeConstraintsAccumulatorsTask");
static_assert(offsetof(::NRadEngine::SPhFinalizeConstraintsAccumulatorsTask, body) == 0, "offsetof NRadEngine::SPhFinalizeConstraintsAccumulatorsTask::body");
static_assert(offsetof(::NRadEngine::SPhFinalizeConstraintsAccumulatorsTask, start) == 8, "offsetof NRadEngine::SPhFinalizeConstraintsAccumulatorsTask::start");
static_assert(offsetof(::NRadEngine::SPhFinalizeConstraintsAccumulatorsTask, count) == 12, "offsetof NRadEngine::SPhFinalizeConstraintsAccumulatorsTask::count");
static_assert(offsetof(::NRadEngine::SPhFinalizeConstraintsAccumulatorsTask, max2) == 16, "offsetof NRadEngine::SPhFinalizeConstraintsAccumulatorsTask::max2");
namespace NRadEngine {
struct SPhVxEffSphereBroad {
public:
    ::NRadEngine::CPhZone * zone;
    ::NRadEngine::CPhBody * body;
    ::NRadEngine::CBitMap * bitmap;
    void ProcessBody(unsigned short, unsigned short);
    void ProcessVoxel(::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress);
    unsigned int Voxel(::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress);
};
}
static_assert(sizeof(::NRadEngine::SPhVxEffSphereBroad) == 24, "sizeof NRadEngine::SPhVxEffSphereBroad");
static_assert(offsetof(::NRadEngine::SPhVxEffSphereBroad, zone) == 0, "offsetof NRadEngine::SPhVxEffSphereBroad::zone");
static_assert(offsetof(::NRadEngine::SPhVxEffSphereBroad, body) == 8, "offsetof NRadEngine::SPhVxEffSphereBroad::body");
static_assert(offsetof(::NRadEngine::SPhVxEffSphereBroad, bitmap) == 16, "offsetof NRadEngine::SPhVxEffSphereBroad::bitmap");
namespace NRadEngine {
struct SPhVxEffSphereDynamics {
public:
    ::NRadEngine::CPhZone * zone;
    ::NRadEngine::CPhBody * body;
    ::NRadEngine::CBitMap * bitmap;
    unsigned int ProcessBody(unsigned short, unsigned short);
    unsigned int Voxel(::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress);
};
}
static_assert(sizeof(::NRadEngine::SPhVxEffSphereDynamics) == 24, "sizeof NRadEngine::SPhVxEffSphereDynamics");
static_assert(offsetof(::NRadEngine::SPhVxEffSphereDynamics, zone) == 0, "offsetof NRadEngine::SPhVxEffSphereDynamics::zone");
static_assert(offsetof(::NRadEngine::SPhVxEffSphereDynamics, body) == 8, "offsetof NRadEngine::SPhVxEffSphereDynamics::body");
static_assert(offsetof(::NRadEngine::SPhVxEffSphereDynamics, bitmap) == 16, "offsetof NRadEngine::SPhVxEffSphereDynamics::bitmap");
namespace NRadEngine {
struct SPhTranslatePQTask {
public:
    ::NRadEngine::CPhBody * body;
    unsigned __int64 from;
    unsigned __int64 count;
    ::NRadEngine::C3Vector offset;
    ::NRadEngine::SPad<4> pad;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhTranslatePQTask) == 40, "sizeof NRadEngine::SPhTranslatePQTask");
static_assert(offsetof(::NRadEngine::SPhTranslatePQTask, body) == 0, "offsetof NRadEngine::SPhTranslatePQTask::body");
static_assert(offsetof(::NRadEngine::SPhTranslatePQTask, from) == 8, "offsetof NRadEngine::SPhTranslatePQTask::from");
static_assert(offsetof(::NRadEngine::SPhTranslatePQTask, count) == 16, "offsetof NRadEngine::SPhTranslatePQTask::count");
static_assert(offsetof(::NRadEngine::SPhTranslatePQTask, offset) == 24, "offsetof NRadEngine::SPhTranslatePQTask::offset");
static_assert(offsetof(::NRadEngine::SPhTranslatePQTask, pad) == 36, "offsetof NRadEngine::SPhTranslatePQTask::pad");
namespace NRadEngine {
struct SPhTranslatePTask {
public:
    ::NRadEngine::CPhBody * body;
    unsigned __int64 from;
    unsigned __int64 count;
    ::NRadEngine::C3Vector offset;
    ::NRadEngine::SPad<4> pad;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhTranslatePTask) == 40, "sizeof NRadEngine::SPhTranslatePTask");
static_assert(offsetof(::NRadEngine::SPhTranslatePTask, body) == 0, "offsetof NRadEngine::SPhTranslatePTask::body");
static_assert(offsetof(::NRadEngine::SPhTranslatePTask, from) == 8, "offsetof NRadEngine::SPhTranslatePTask::from");
static_assert(offsetof(::NRadEngine::SPhTranslatePTask, count) == 16, "offsetof NRadEngine::SPhTranslatePTask::count");
static_assert(offsetof(::NRadEngine::SPhTranslatePTask, offset) == 24, "offsetof NRadEngine::SPhTranslatePTask::offset");
static_assert(offsetof(::NRadEngine::SPhTranslatePTask, pad) == 36, "offsetof NRadEngine::SPhTranslatePTask::pad");
namespace NRadEngine {
struct SPhUpdateTriTask {
public:
    ::NRadEngine::CPhBody * body;
    unsigned __int64 gridn;
    unsigned __int64 from;
    unsigned __int64 count;
    unsigned int tag;
    ::NRadEngine::C3Vector zoffset;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhUpdateTriTask) == 48, "sizeof NRadEngine::SPhUpdateTriTask");
static_assert(offsetof(::NRadEngine::SPhUpdateTriTask, body) == 0, "offsetof NRadEngine::SPhUpdateTriTask::body");
static_assert(offsetof(::NRadEngine::SPhUpdateTriTask, gridn) == 8, "offsetof NRadEngine::SPhUpdateTriTask::gridn");
static_assert(offsetof(::NRadEngine::SPhUpdateTriTask, from) == 16, "offsetof NRadEngine::SPhUpdateTriTask::from");
static_assert(offsetof(::NRadEngine::SPhUpdateTriTask, count) == 24, "offsetof NRadEngine::SPhUpdateTriTask::count");
static_assert(offsetof(::NRadEngine::SPhUpdateTriTask, tag) == 32, "offsetof NRadEngine::SPhUpdateTriTask::tag");
static_assert(offsetof(::NRadEngine::SPhUpdateTriTask, zoffset) == 36, "offsetof NRadEngine::SPhUpdateTriTask::zoffset");
namespace NRadEngine {
struct SPhAirParticlesTask {
public:
    ::NRadEngine::CPhBody * body;
    unsigned __int64 from;
    unsigned __int64 count;
    ::NRadEngine::CPhZone * zone;
    ::NRadEngine::C3Vector wind;
    ::NRadEngine::CPlane waterp;
    float pad0;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhAirParticlesTask) == 64, "sizeof NRadEngine::SPhAirParticlesTask");
static_assert(offsetof(::NRadEngine::SPhAirParticlesTask, body) == 0, "offsetof NRadEngine::SPhAirParticlesTask::body");
static_assert(offsetof(::NRadEngine::SPhAirParticlesTask, from) == 8, "offsetof NRadEngine::SPhAirParticlesTask::from");
static_assert(offsetof(::NRadEngine::SPhAirParticlesTask, count) == 16, "offsetof NRadEngine::SPhAirParticlesTask::count");
static_assert(offsetof(::NRadEngine::SPhAirParticlesTask, zone) == 24, "offsetof NRadEngine::SPhAirParticlesTask::zone");
static_assert(offsetof(::NRadEngine::SPhAirParticlesTask, wind) == 32, "offsetof NRadEngine::SPhAirParticlesTask::wind");
static_assert(offsetof(::NRadEngine::SPhAirParticlesTask, waterp) == 44, "offsetof NRadEngine::SPhAirParticlesTask::waterp");
static_assert(offsetof(::NRadEngine::SPhAirParticlesTask, pad0) == 60, "offsetof NRadEngine::SPhAirParticlesTask::pad0");
namespace NRadEngine {
struct SPhAirTrianglesTask {
public:
    ::NRadEngine::CPhBody * body;
    unsigned __int64 from;
    unsigned __int64 count;
    ::NRadEngine::CPhZone * zone;
    ::NRadEngine::C3Vector wind;
    ::NRadEngine::CPlane waterp;
    float pad0;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhAirTrianglesTask) == 64, "sizeof NRadEngine::SPhAirTrianglesTask");
static_assert(offsetof(::NRadEngine::SPhAirTrianglesTask, body) == 0, "offsetof NRadEngine::SPhAirTrianglesTask::body");
static_assert(offsetof(::NRadEngine::SPhAirTrianglesTask, from) == 8, "offsetof NRadEngine::SPhAirTrianglesTask::from");
static_assert(offsetof(::NRadEngine::SPhAirTrianglesTask, count) == 16, "offsetof NRadEngine::SPhAirTrianglesTask::count");
static_assert(offsetof(::NRadEngine::SPhAirTrianglesTask, zone) == 24, "offsetof NRadEngine::SPhAirTrianglesTask::zone");
static_assert(offsetof(::NRadEngine::SPhAirTrianglesTask, wind) == 32, "offsetof NRadEngine::SPhAirTrianglesTask::wind");
static_assert(offsetof(::NRadEngine::SPhAirTrianglesTask, waterp) == 44, "offsetof NRadEngine::SPhAirTrianglesTask::waterp");
static_assert(offsetof(::NRadEngine::SPhAirTrianglesTask, pad0) == 60, "offsetof NRadEngine::SPhAirTrianglesTask::pad0");
namespace NRadEngine {
struct SPhMomentaTask {
public:
    ::NRadEngine::CPhBody * body;
    unsigned __int64 from;
    unsigned __int64 count;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhMomentaTask) == 24, "sizeof NRadEngine::SPhMomentaTask");
static_assert(offsetof(::NRadEngine::SPhMomentaTask, body) == 0, "offsetof NRadEngine::SPhMomentaTask::body");
static_assert(offsetof(::NRadEngine::SPhMomentaTask, from) == 8, "offsetof NRadEngine::SPhMomentaTask::from");
static_assert(offsetof(::NRadEngine::SPhMomentaTask, count) == 16, "offsetof NRadEngine::SPhMomentaTask::count");
namespace NRadEngine {
struct SPhBodyScriptQuery {
public:
    ::NRadEngine::CPhZone * zone;
    ::NRadEngine::CPhBody * body;
    float priority;
    unsigned int pad0;
    SPhBodyScriptQuery(::NRadEngine::CPhZone *, ::NRadEngine::CPhBody *);
    unsigned int Voxel(::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress, unsigned short, unsigned short);
};
}
static_assert(sizeof(::NRadEngine::SPhBodyScriptQuery) == 24, "sizeof NRadEngine::SPhBodyScriptQuery");
static_assert(offsetof(::NRadEngine::SPhBodyScriptQuery, zone) == 0, "offsetof NRadEngine::SPhBodyScriptQuery::zone");
static_assert(offsetof(::NRadEngine::SPhBodyScriptQuery, body) == 8, "offsetof NRadEngine::SPhBodyScriptQuery::body");
static_assert(offsetof(::NRadEngine::SPhBodyScriptQuery, priority) == 16, "offsetof NRadEngine::SPhBodyScriptQuery::priority");
static_assert(offsetof(::NRadEngine::SPhBodyScriptQuery, pad0) == 20, "offsetof NRadEngine::SPhBodyScriptQuery::pad0");
#include "engine/libs/numerics/c3lvector.h"
#include "engine/libs/physics/cphnarrowphase.h"
#include <new>
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/physics/cphcompound.h"
#include "engine/libs/physics/cphzonegrids.h"
#include "engine/libs/physics/cphzone_trianglequery.h"

namespace NRadEngine {
void CPhBody::UpdateClass(unsigned int clear)
{
    CPhZone &z = ItemZone();
    const EBodyClass newclass = clear                  ? eClassUninitialized
                                : StaticMultibody()    ? eClassStaticMultibody
                                : StaticMode()         ? (Compound() ? eClassStaticCompound : eClassStatic)
                                : PackedSphereEffect() ? eClassSphereEffect
                                : HitDetectionBody()   ? eClassHitDetection
                                : EffectBody()         ? eClassSoftEffect
                                : EarlyFailure()       ? eClassEarlyFailure
                                                       : eClassDynamic;
    if ((EBodyClass)bodyclass == newclass)
        return;
    CPhTable<CPhBody> &bodies = z.bodies;
    CPhId *prevnext = prev != 0xffffffff                     ? &bodies[prev].next
                      : bodyclass == eClassStatic          ? &z.bstatic
                      : bodyclass == eClassStaticMultibody ? &z.bstamul
                      : bodyclass == eClassStaticCompound  ? &z.stacmpd
                      : bodyclass == eClassDynamic         ? &z.dynamic
                      : bodyclass == eClassSphereEffect    ? &z.spheffe
                      : bodyclass == eClassEarlyFailure    ? &z.earfail
                      : bodyclass == eClassSoftEffect      ? &z.sofeffe
                      : bodyclass == eClassHitDetection    ? &z.hitdetc
                                                           : 0;
    if (prevnext)
        *prevnext = next;
    CPhId *nextprev = next != 0xffffffff                     ? &bodies[next].prev
                      : bodyclass == eClassStatic          ? &z.bstaticend
                      : bodyclass == eClassStaticMultibody ? &z.bstamulend
                      : bodyclass == eClassStaticCompound  ? &z.stacmpdend
                      : bodyclass == eClassDynamic         ? &z.dynamicend
                      : bodyclass == eClassSphereEffect    ? &z.spheffeend
                      : bodyclass == eClassEarlyFailure    ? &z.earfailend
                      : bodyclass == eClassSoftEffect      ? &z.sofeffeend
                      : bodyclass == eClassHitDetection    ? &z.hitdetcend
                                                           : 0;
    if (nextprev)
        *nextprev = prev;
    bodyclass = newclass;
    prev = next = CPhId(0xffffffff);
    CPhId *last = bodyclass == eClassStatic          ? &z.bstaticend
                  : bodyclass == eClassStaticMultibody ? &z.bstamulend
                  : bodyclass == eClassStaticCompound  ? &z.stacmpdend
                  : bodyclass == eClassDynamic         ? &z.dynamicend
                  : bodyclass == eClassSphereEffect    ? &z.spheffeend
                  : bodyclass == eClassEarlyFailure    ? &z.earfailend
                  : bodyclass == eClassSoftEffect      ? &z.sofeffeend
                  : bodyclass == eClassHitDetection    ? &z.hitdetcend
                                                       : 0;
    if (last) {
        if (*last == 0xffffffff) {
            CPhId *first = bodyclass == eClassStatic          ? &z.bstatic
                           : bodyclass == eClassStaticMultibody ? &z.bstamul
                           : bodyclass == eClassStaticCompound  ? &z.stacmpd
                           : bodyclass == eClassDynamic         ? &z.dynamic
                           : bodyclass == eClassSphereEffect    ? &z.spheffe
                           : bodyclass == eClassEarlyFailure    ? &z.earfail
                           : bodyclass == eClassSoftEffect      ? &z.sofeffe
                                                                : &z.hitdetc;
            *first = Id();
            *last = Id();
        } else {
            bodies[*last].next = Id();
            prev = *last;
            *last = Id();
        }
    }
}
}

namespace NRadEngine {
static float ProportionOfTriangleUnderwater(const C3Vector &p0, const C3Vector &p1, const C3Vector &p2, const CPlane &waterp, C3Vector &barw,
                                            C3Vector &bara)
{
    if (waterp.d == -INFINITY)
        return 0.0f;
    const float d0 = waterp.DistSigned(p0);
    const float d1 = waterp.DistSigned(p1);
    const float d2 = waterp.DistSigned(p2);
    const float mind = CMath::Min(d0, d1, d2);
    const float maxd = CMath::Max(d0, d1, d2);
    if (mind >= 0.0f)
        return 0.0f;
    if (maxd <= 0.0f)
        return 1.0f;
    const float area = C3Vector::Cross(p0, p1, p2).Mag();
    if (area < 2.38418579e-07f)
        return 0.0f;
    const float third = 1.0f / 3.0f;
    const float fourth = 0.25f;
    C3Vector t0(false);
    C3Vector t1(false);
    C3Vector t2(false);
    unsigned int under = 0;
    C3Vector b0(false);
    C3Vector b1(false);
    const unsigned int u0 = d0 < 0.0f;
    const unsigned int u1 = d1 < 0.0f;
    const unsigned int u2 = d2 < 0.0f;
    const unsigned __int64 odd = u0 == u1 ? 2 : u0 == u2 ? 1 : 0;
    switch (odd) {
    case 0:
        t0 = p0;
        under = u0;
        b0.y = d0 / (d0 - d1);
        b1.z = d0 / (d0 - d2);
        t1 = CMath::Lerp(b0.y, p0, p1);
        t2 = CMath::Lerp(b1.z, p0, p2);
        b0.x = 1.0f - b0.y;
        b0.z = 0.0f;
        b1.x = 1.0f - b1.z;
        b1.y = 0.0f;
        barw = (C3Vector(1.0f, 0.0f, 0.0f) + b0 + b1) * third;
        bara = (C3Vector(0.0f, 1.0f, 1.0f) + b0 + b1) * fourth;
        break;
    case 1:
        t0 = p1;
        under = u1;
        b0.z = d1 / (d1 - d2);
        b1.x = d1 / (d1 - d0);
        t1 = CMath::Lerp(b0.z, p1, p2);
        t2 = CMath::Lerp(b1.x, p1, p0);
        b0.y = 1.0f - b0.z;
        b0.x = 0.0f;
        b1.y = 1.0f - b1.x;
        b1.z = 0.0f;
        barw = (C3Vector(0.0f, 1.0f, 0.0f) + b0 + b1) * third;
        bara = (C3Vector(1.0f, 0.0f, 1.0f) + b0 + b1) * fourth;
        break;
    case 2:
        t0 = p2;
        under = u2;
        b0.x = d2 / (d2 - d0);
        b1.y = d2 / (d2 - d1);
        t1 = CMath::Lerp(b0.x, p2, p0);
        t2 = CMath::Lerp(b1.y, p2, p1);
        b0.z = 1.0f - b0.x;
        b0.y = 0.0f;
        b1.z = 1.0f - b1.y;
        b1.x = 0.0f;
        barw = (C3Vector(0.0f, 0.0f, 1.0f) + b0 + b1) * third;
        bara = (C3Vector(1.0f, 1.0f, 0.0f) + b0 + b1) * fourth;
        break;
    }
    const float tarea = C3Vector::Cross(t0, t1, t2).Mag();
    float percent = tarea / area;
    if (!under) {
        percent = 1.0f - percent;
        const C3Vector t = barw;
        barw = bara;
        bara = t;
    }
    return percent;
}
}

namespace NRadEngine {
unsigned int SPhDeltaParms::Collision(double t)
{
    RAD_ASSERT(t >= 0.0 && t <= 1.0);
    toc = (float)t;
    C3lVector ptq(pbody->particleqs[pid].q);
    C3lVector t0q(tbody->particleqs[tri->p0].q);
    C3lVector t1q(tbody->particleqs[tri->p1].q);
    C3lVector t2q(tbody->particleqs[tri->p2].q);
    C3lVector ptv_ = C3lVector(pbody->particles[pid].p) - ptq;
    C3lVector t0v_ = C3lVector(tbody->particles[tri->p0].p) - t0q;
    C3lVector t1v_ = C3lVector(tbody->particles[tri->p1].p) - t1q;
    C3lVector t2v_ = C3lVector(tbody->particles[tri->p2].p) - t2q;
    ptv = ptv_.To3Vector();
    t0v = t0v_.To3Vector();
    t1v = t1v_.To3Vector();
    t2v = t2v_.To3Vector();
    poc = (ptq + ptv_ * t).To3Vector();
    tt0 = (t0q + t0v_ * t).To3Vector();
    tt1 = (t1q + t1v_ * t).To3Vector();
    tt2 = (t2q + t2v_ * t).To3Vector();
    C3lVector planen_(0.0);
    planen_ = C3lVector::Cross(C3lVector(tt1 - tt0), C3lVector(tt2 - tt0));
    double mag2 = planen_.SquaredMag();
    if (CMath::FuzzyCmpEQ(mag2, 0.0, 2.2204460492503131e-16))
        return 0;
    planen_ *= CMath::InvSqrt(mag2);
    double planed_ = C3lVector::Dot(planen_, C3lVector(tt0));
    psoft = zone->opts1.softcoll || pbody->RigidCollision() == 0.0f || (pbody->RigidIters() && zone->iter_ >= pbody->RigidIters());
    tsoft = zone->opts1.softcoll || tbody->RigidCollision() == 0.0f || (tbody->RigidIters() && zone->iter_ >= tbody->RigidIters());
    cplane.n = planen_.To3Vector();
    cplane.d = (float)planed_;
    if (CMath::Abs(cplane.Dist(poc)) >= 0.0001f)
        return 0;
    ponp = cplane.Projection(poc);
    nrm = cplane.n;
    return CGeoMath::PointInTriangleL(ponp, tt0, tt1, tt2);
}
}

namespace NRadEngine {
void SPhDeltaParms::PrepareResolutionData()
{
    CGeoMath::Barycentrics(ponp, tt0, tt1, tt2, u, v, w);
    rvel = ClosingVelocity();
    if (C3Vector::Dot(nrm, rvel) > 0.0f)
        nrm = -nrm;
    mp = mp_;
    mt = mt_;
    if (!zone->opts1.unitmass) {
        if (psoft != tsoft) {
            if (psoft)
                mp *= pbody->particles.Used();
            else
                mt *= tbody->particles.Used();
        }
    } else {
        if (mp != 0.0f)
            mp = 1.0f;
        if (mt != 0.0f)
            mt = 1.0f;
    }
    sws = 0.0f;
    swr = 0.0f;
    if (mp != 0.0f) {
        const float wt = mp;
        sws += wt;
        if (psoft) {
            swr += wt;
        } else {
            swr += mp;
            swr += pbody->StepImpulseRotWeight(toc, poc, nrm, mp, piit);
        }
    }
    if (mt != 0.0f) {
        const float wt = (u * u + v * v + w * w) * mt;
        sws += wt;
        if (tsoft) {
            swr += wt;
        } else {
            swr += mt;
            swr += tbody->StepImpulseRotWeight(toc, poc, nrm, mt, tiit);
        }
    }
}
}

namespace NRadEngine {
void SPhDeltaParms::Resolve() {
    const unsigned int ptag = zone->PTag();
    float rvdotn;
    C3Vector tvel(false);
    float tvlen;
    Tangential(rvel, nrm, rvdotn, tvel, tvlen);
    const float ss = rvdotn / sws;
    const float sr = rvdotn / swr;
    float sf;
    float df;
    Friction(zone, pbody, tbody, -rvdotn, sf, df);
    if (tvlen < sf)
        df = tvlen;
    CPhBody *hackbody = 0;
    CPhBody *otherbody = 0;
    unsigned int flipdir = 0;
    if (pbody->FrictionHack()) {
        hackbody = pbody;
        otherbody = tbody;
    } else if (tbody->FrictionHack()) {
        hackbody = tbody;
        otherbody = pbody;
        flipdir = 1;
    }
    if (hackbody && hackbody->Integrates() && (otherbody->StaticMode() || otherbody->Priority() > hackbody->Priority())) {
        if (CMath::FuzzyCmpEQ(nrm.y, 0.0f, 0.01f)) {
            if (flipdir ? tvel.y < 0.0f : tvel.y > 0.0f) {
                C3Vector hackvel = rvel;
                hackvel.x = 0.0f;
                hackvel.z = 0.0f;
                Tangential(hackvel, nrm, rvdotn, tvel, tvlen);
                df = tvlen;
            }
        } else if (flipdir ? tvel.Dot(hackbody->qdpos) > 0.0f : tvel.Dot(hackbody->qdpos) < 0.0f) {
            df = tvlen;
        }
    }
    float fs = CMath::Min(df, tvlen) / sws;
    float fr = CMath::Min(df, tvlen) / swr;
    if (zone->opts1.emergency1)
        fs = fr = 0.0f;
    const int warped = (pbody->data.flags0.Flags() | tbody->data.flags0.Flags()) & 0x4000000;
    const float tratio = warped && !zone->InPostSolver() ? zone->TimeRatio() : 1.0f;
    const float tratio_ = warped && !zone->InPostSolver() ? zone->TimeRatioInv() : 1.0f;
    const float toc_ = tratio_ - toc;
    const C3Vector sbias = ResolutionBias(nrm);
    const C3Vector impulses = ss * nrm + fs * tvel;
    const C3Vector impulser = sr * nrm + fr * tvel;
    const float elapsedsinv = zone->SubstepCurrentElapsedsInv() / zone->TimeScale();
    const float impmag = -rvdotn * toc_ * elapsedsinv;
    avgpoc += poc * impmag;
    avgnrm += nrm * impmag;
    avgclv += InitialClosingVelocity() * impmag;
    avgsum += impmag;
    if (0.0f < mp) {
        pbody->data.flags0.Set(warped);
        const C3Vector imps = -impulses * mp;
        const C3Vector soft0 = poc + (ptv + imps) * toc_ + sbias;
        if (psoft) {
            pbody->particles[pid].p = CMath::Lerp(tratio, pbody->particleqs[pid].q, soft0);
            ptx->ptag = ptag;
        } else {
            const C3Vector impr = -impulser * mp;
            const unsigned __int64 nparts = pbody->particles.Used();
            CStackAllocator *alloc = CThreadData<CStackAllocator, 0>::Instance();
            C3Vector *softres = (C3Vector *)alloc->DirectAlloc(nparts * sizeof(C3Vector), 0);
            for (unsigned __int64 i = 0; i < nparts; ++i)
                softres[i] = pbody->particles[i].p;
            softres[pid] = soft0;
            pbody->ApplyStepImpulse(poc, impr, toc, toc_, ptag, piit, sbias);
            for (unsigned __int64 i = 0; i < nparts; ++i) {
                C3Vector &p = pbody->particles[i].p;
                const C3Vector &q = pbody->particleqs[i].q;
                p = CMath::Lerp(tratio, q, CMath::Lerp(pbody->RigidCollision(), softres[i], p));
            }
            pbody->UpdateCachedMassProperties(0, 1, 0);
            alloc->DirectFree((const char *)softres, 0);
        }
    }
    if (0.0f < mt) {
        tbody->data.flags0.Set(warped);
        const C3Vector imps = impulses * mt;
        const C3Vector vel0 = t0v + imps * u;
        const C3Vector vel1 = t1v + imps * v;
        const C3Vector vel2 = t2v + imps * w;
        const C3Vector soft0 = tt0 - sbias + vel0 * toc_;
        const C3Vector soft1 = tt1 - sbias + vel1 * toc_;
        const C3Vector soft2 = tt2 - sbias + vel2 * toc_;
        if (tsoft) {
            tbody->particles[tri->p0].p = CMath::Lerp(tratio, tbody->particleqs[tri->p0].q, soft0);
            tbody->particles[tri->p1].p = CMath::Lerp(tratio, tbody->particleqs[tri->p1].q, soft1);
            tbody->particles[tri->p2].p = CMath::Lerp(tratio, tbody->particleqs[tri->p2].q, soft2);
            t0x->ptag = t1x->ptag = t2x->ptag = ptag;
        } else {
            const C3Vector impr = impulser * mt;
            const unsigned __int64 nparts = tbody->particles.Used();
            CStackAllocator *alloc = CThreadData<CStackAllocator, 0>::Instance();
            C3Vector *softres = (C3Vector *)alloc->DirectAlloc(nparts * sizeof(C3Vector), 0);
            for (unsigned __int64 i = 0; i < nparts; ++i)
                softres[i] = tbody->particles[i].p;
            const CPhTriangle &tri = tbody->Geo().Full().triangles[tid];
            softres[tri.p0] = soft0;
            softres[tri.p1] = soft1;
            softres[tri.p2] = soft2;
            tbody->ApplyStepImpulse(poc, impr, toc, toc_, ptag, tiit, -sbias);
            for (unsigned __int64 i = 0; i < nparts; ++i) {
                C3Vector &p = tbody->particles[i].p;
                const C3Vector &q = tbody->particleqs[i].q;
                p = CMath::Lerp(tratio, q, CMath::Lerp(tbody->RigidCollision(), softres[i], p));
            }
            tbody->UpdateCachedMassProperties(0, 1, 0);
            alloc->DirectFree((const char *)softres, 0);
        }
    }
}
}

namespace NRadEngine {
unsigned int CPhBody::CollidedStatic(SPhDeltaParms &p)
{
    const CPlane plane(p.tbody->particles[p.tri->p0].p, p.tbody->particles[p.tri->p1].p, p.tbody->particles[p.tri->p2].p);
    const float dp = plane.DistSigned(p.pbody->particles[p.pid].p);
    const double de = p.dq - dp;
    const double t = CMath::Abs(de) > 2.2204460492503131e-16 ? p.dq / de : 1.0;
    const unsigned int warped = (p.pbody->data.flags0.Flags() | p.tbody->data.flags0.Flags()) & 0x4000000;
    const double end = warped && !p.zone->InPostSolver() ? p.zone->TimeRatioInv() : 1.0;
    if (t >= 0.0 && t < end && p.Collision(t))
        return 1;
    return p.Collision(end);
}
}

namespace NRadEngine {
unsigned int CPhBody::CollidedDynamic(SPhDeltaParms &p)
{
    SPhSearchParms s(p.pbody->particles[p.pid].p, p.tbody->particles[p.tri->p0].p, p.tbody->particles[p.tri->p1].p,
                     p.tbody->particles[p.tri->p2].p, p.pbody->particleqs[p.pid].q, p.tbody->particleqs[p.tri->p0].q,
                     p.tbody->particleqs[p.tri->p1].q, p.tbody->particleqs[p.tri->p2].q);
    s.TimesOfCoplanarity();
    const unsigned int warped = (p.pbody->data.flags0.Flags() | p.tbody->data.flags0.Flags()) & 0x4000000;
    const double end = warped && !p.zone->InPostSolver() ? p.zone->TimeRatioInv() : 1.0;
    for (unsigned __int64 i = 0; i < 3; ++i) {
        if (s.r[i] >= end)
            break;
        if (p.Collision(s.r[i]))
            return 1;
    }
    return p.Collision(end);
}
}

namespace NRadEngine {
unsigned int SPhEdgeDeltaParms::Collision(double t)
{
    toc = (float)t;
    const C3lVector ep0q(ebody->particleqs[eedge->p0].q);
    const C3lVector ep1q(ebody->particleqs[eedge->p1].q);
    const C3lVector fp0q(fbody->particleqs[fedge->p0].q);
    const C3lVector fp1q(fbody->particleqs[fedge->p1].q);
    const C3lVector e0v_ = C3lVector(ebody->particles[eedge->p0].p) - ep0q;
    const C3lVector e1v_ = C3lVector(ebody->particles[eedge->p1].p) - ep1q;
    const C3lVector f0v_ = C3lVector(fbody->particles[fedge->p0].p) - fp0q;
    const C3lVector f1v_ = C3lVector(fbody->particles[fedge->p1].p) - fp1q;
    e0v = e0v_.To3Vector();
    e1v = e1v_.To3Vector();
    f0v = f0v_.To3Vector();
    f1v = f1v_.To3Vector();
    ee0 = (ep0q + e0v_ * t).To3Vector();
    ee1 = (ep1q + e1v_ * t).To3Vector();
    ff0 = (fp0q + f0v_ * t).To3Vector();
    ff1 = (fp1q + f1v_ * t).To3Vector();
    esoft = zone->opts1.softcoll || ebody->RigidCollision() == 0.0f || (ebody->RigidIters() && zone->iter_ >= ebody->RigidIters());
    fsoft = zone->opts1.softcoll || fbody->RigidCollision() == 0.0f || (fbody->RigidIters() && zone->iter_ >= fbody->RigidIters());
    CGeoMath::ClosestPointsOnSegments(ee0, ee1, ff0, ff1, ep, fp, ew, fw);
    const float dist = (fp - ep).Mag();
    return dist < 0.0001f;
}
}

namespace NRadEngine {
void SPhEdgeDeltaParms::PrepareResolutionData()
{
    ComputeSeparationNormal();
    rvel = ClosingVelocity();
    poc = (fp + ep) * 0.5f;
    if (C3Vector::Dot(nrm, rvel) > 0.0f)
        nrm = -nrm;
    else if (nrm == C3Vector(0.0f) && rvel.Mag() > 1.1920929e-07f)
        nrm = -rvel.Normalized();
    me = me_;
    mf = mf_;
    if (!zone->opts1.unitmass) {
        if (esoft != fsoft) {
            if (esoft)
                me *= ebody->particles.Used();
            else
                mf *= fbody->particles.Used();
        }
    } else {
        if (me != 0.0f)
            me = 1.0f;
        if (mf != 0.0f)
            mf = 1.0f;
    }
    swr = 0.0f;
    sws = 0.0f;
    if (me != 0.0f) {
        const float ew_ = 1.0f - ew;
        const float wt = (ew_ * ew_ + ew * ew) * me;
        sws += wt;
        if (esoft) {
            swr += wt;
        } else {
            swr += me;
            swr += ebody->StepImpulseRotWeight(toc, poc, nrm, me, eiit);
        }
    }
    if (mf != 0.0f) {
        const float fw_ = 1.0f - fw;
        const float wt = (fw_ * fw_ + fw * fw) * mf;
        sws += wt;
        if (fsoft) {
            swr += wt;
        } else {
            swr += mf;
            swr += fbody->StepImpulseRotWeight(toc, poc, nrm, mf, fiit);
        }
    }
}
}

namespace NRadEngine {
void SPhEdgeDeltaParms::Resolve() {
    const unsigned int ptag = zone->PTag();
    float rvdotn;
    C3Vector tvel(false);
    float tvlen;
    Tangential(rvel, nrm, rvdotn, tvel, tvlen);
    const float ss = rvdotn / sws;
    const float sr = rvdotn / swr;
    float sf;
    float df;
    Friction(zone, ebody, fbody, -rvdotn, sf, df);
    if (tvlen < sf)
        df = tvlen;
    CPhBody *hackbody = 0;
    CPhBody *otherbody = 0;
    unsigned int flipdir = 0;
    if (ebody->FrictionHack()) {
        hackbody = ebody;
        otherbody = fbody;
    } else if (fbody->FrictionHack()) {
        hackbody = fbody;
        otherbody = ebody;
        flipdir = 1;
    }
    if (hackbody && hackbody->Integrates() && (otherbody->StaticMode() || otherbody->Priority() > hackbody->Priority())) {
        if (CMath::FuzzyCmpEQ(nrm.y, 0.0f, 0.01f)) {
            if (flipdir ? tvel.y < 0.0f : tvel.y > 0.0f) {
                C3Vector hackvel = rvel;
                hackvel.x = 0.0f;
                hackvel.z = 0.0f;
                Tangential(hackvel, nrm, rvdotn, tvel, tvlen);
                df = tvlen;
            }
        } else if (flipdir ? tvel.Dot(hackbody->qdpos) > 0.0f : tvel.Dot(hackbody->qdpos) < 0.0f) {
            df = tvlen;
        }
    }
    float fs = CMath::Min(df, tvlen) / sws;
    float fr = CMath::Min(df, tvlen) / swr;
    if (zone->opts1.emergency1)
        fs = fr = 0.0f;
    const int warped = (ebody->data.flags0.Flags() | fbody->data.flags0.Flags()) & 0x4000000;
    const float tratio = warped && !zone->InPostSolver() ? zone->TimeRatio() : 1.0f;
    const float tratio_ = warped && !zone->InPostSolver() ? zone->TimeRatioInv() : 1.0f;
    const float toc_ = tratio_ - toc;
    const C3Vector sbias = ResolutionBias(nrm);
    const C3Vector impulses = ss * nrm + fs * tvel;
    const C3Vector impulser = sr * nrm + fr * tvel;
    const float elapsedsinv = zone->SubstepCurrentElapsedsInv() / zone->TimeScale();
    const float impmag = -rvdotn * toc_ * elapsedsinv;
    avgpoc += poc * impmag;
    avgnrm += nrm * impmag;
    avgclv += InitialClosingVelocity() * impmag;
    avgsum += impmag;
    if (0.0f < me) {
        ebody->data.flags0.Set(warped);
        const C3Vector imps = -impulses * me;
        const float ew_ = 1.0f - ew;
        const C3Vector vel0 = e0v + imps * ew_;
        const C3Vector vel1 = e1v + imps * ew;
        const C3Vector soft0 = ee0 + sbias + vel0 * toc_;
        const C3Vector soft1 = ee1 + sbias + vel1 * toc_;
        if (esoft) {
            ebody->particles[eedge->p0].p = CMath::Lerp(tratio, ebody->particleqs[eedge->p0].q, soft0);
            ebody->particles[eedge->p1].p = CMath::Lerp(tratio, ebody->particleqs[eedge->p1].q, soft1);
            ep0x->ptag = ep1x->ptag = ptag;
        } else {
            const C3Vector impr = -impulser * me;
            const unsigned __int64 nparts = ebody->particles.Used();
            CStackAllocator *alloc = CThreadData<CStackAllocator, 0>::Instance();
            C3Vector *softres = (C3Vector *)alloc->DirectAlloc(nparts * sizeof(C3Vector), 0);
            for (unsigned __int64 i = 0; i < nparts; ++i)
                softres[i] = ebody->particles[i].p;
            const CPhEdge &edge = *eedge;
            softres[edge.p0] = soft0;
            softres[edge.p1] = soft1;
            ebody->ApplyStepImpulse(poc, impr, toc, toc_, ptag, eiit, sbias);
            for (unsigned __int64 i = 0; i < nparts; ++i) {
                C3Vector &p = ebody->particles[i].p;
                p = CMath::Lerp(tratio, ebody->particleqs[i].q, CMath::Lerp(ebody->RigidCollision(), softres[i], p));
            }
            ebody->UpdateCachedMassProperties(0, 1, 0);
            alloc->DirectFree((const char *)softres, 0);
        }
    }
    if (0.0f < mf) {
        fbody->data.flags0.Set(warped);
        const C3Vector imps = impulses * mf;
        const float fw_ = 1.0f - fw;
        const C3Vector vel0 = f0v + imps * fw_;
        const C3Vector vel1 = f1v + imps * fw;
        const C3Vector soft0 = ff0 - sbias + vel0 * toc_;
        const C3Vector soft1 = ff1 - sbias + vel1 * toc_;
        if (fsoft) {
            fbody->particles[fedge->p0].p = CMath::Lerp(tratio, fbody->particleqs[fedge->p0].q, soft0);
            fbody->particles[fedge->p1].p = CMath::Lerp(tratio, fbody->particleqs[fedge->p1].q, soft1);
            fp0x->ptag = fp1x->ptag = ptag;
        } else {
            const C3Vector impr = impulser * mf;
            const unsigned __int64 nparts = fbody->particles.Used();
            CStackAllocator *alloc = CThreadData<CStackAllocator, 0>::Instance();
            C3Vector *softres = (C3Vector *)alloc->DirectAlloc(nparts * sizeof(C3Vector), 0);
            for (unsigned __int64 i = 0; i < nparts; ++i)
                softres[i] = fbody->particles[i].p;
            const CPhEdge &edge = *fedge;
            softres[edge.p0] = soft0;
            softres[edge.p1] = soft1;
            fbody->ApplyStepImpulse(poc, impr, toc, toc_, ptag, fiit, -sbias);
            for (unsigned __int64 i = 0; i < nparts; ++i) {
                C3Vector &p = fbody->particles[i].p;
                p = CMath::Lerp(tratio, fbody->particleqs[i].q, CMath::Lerp(fbody->RigidCollision(), softres[i], p));
            }
            fbody->UpdateCachedMassProperties(0, 1, 0);
            alloc->DirectFree((const char *)softres, 0);
        }
    }
}
}
namespace NRadEngine {
void SPhEdgeDeltaParms::ComputeSeparationNormal() {
    nrm = C3Vector::Cross(ee1 - ee0, ff1 - ff0);
    const float mag = nrm.Mag();
    if (mag > 1e-5f)
        nrm /= mag;
    else
        nrm = C3Vector(0.0f);
}
}

namespace NRadEngine {
unsigned int CPhBody::Collided(SPhEdgeDeltaParms &p)
{
    SPhSearchParms s(p.ebody->particles[p.eedge->p0].p, p.ebody->particles[p.eedge->p1].p, p.fbody->particles[p.fedge->p0].p,
                     p.fbody->particles[p.fedge->p1].p, p.ebody->particleqs[p.eedge->p0].q, p.ebody->particleqs[p.eedge->p1].q,
                     p.fbody->particleqs[p.fedge->p0].q, p.fbody->particleqs[p.fedge->p1].q);
    s.TimesOfCoplanarity();
    const unsigned int warped = (p.ebody->data.flags0.Flags() | p.fbody->data.flags0.Flags()) & 0x4000000;
    const double end = warped && !p.zone->InPostSolver() ? p.zone->TimeRatioInv() : 1.0;
    for (unsigned __int64 i = 0; i < 3; ++i) {
        if (s.r[i] >= end)
            break;
        if (p.Collision(s.r[i]))
            return 1;
    }
    return p.Collision(end);
}
}

namespace NRadEngine {
unsigned int CPhBody::TestMotionThreshold(float mt)
{
    const unsigned __int64 count = particles.Used();
    const float elapseds = ItemZone().elapseds * TimeScale();
    for (unsigned __int64 i = 0; i < count; ++i) {
        const C3Vector move = particles[i].p - particleqs[i].q;
        const C3Vector prev = prevvelvects[i] * elapseds;
        if (move.Mag() > mt || (accths_ > 1.1920929e-07f && (move - prev).Mag() > accths_))
            return 0;
    }
    return 1;
}
}

namespace NRadEngine {
void CPhBody::StopMotion() {
    const unsigned __int64 count = particles.Used();
    comp = comq;
    compartp = compartq;
    for (unsigned __int64 i = 0; i < count; ++i)
        particles[i].p = particleqs[i].q;
}
}

namespace NRadEngine {
float CPhBody::StepImpulseRotWeight(float toc, const C3Vector &poc, const C3Vector &nrm, float invmass, C33Matrix &iit_)
{
    const C3Vector com = comq + (comp - comq) * toc;
    if (PolarizationK() < 1.0f) {
        C33lMatrix it, iit;
        CGeoMath::InertiaTensorParticle(it, com, LerpRange(toc));
        if (CGeoMath::InverseTensor(iit, it))
            iit_ = iit.To33Matrix();
        else
            iit_.Zero();
    } else {
        iit_.Zero();
    }
    const C3Vector c = C3Vector::Cross(poc - com, nrm);
    return c.Dot(c * iit_ * invmass);
}
}

namespace NRadEngine {
void CPhBody::ApplyStepImpulse(const C3Vector &pos, const C3Vector &dv, float t, float dt, unsigned int tag, const C33Matrix &tensor,
                               const C3Vector &offset)
{
    const unsigned __int64 used = particles.Used();
    const C3Vector vel = comp - comq;
    const C3Vector com = comq + vel * t;
    const float k = 1.0f - PolarizationK();
    const C3Vector avel = C3Vector::Cross(pos - com, dv) * tensor * k;
    for (unsigned __int64 i = 0; i < used; ++i) {
        C3Vector &p = particles[i].p;
        const C3Vector &q = particleqs[i].q;
        CPhParticleX &px = pclextras[i];
        const C3Vector pv = p - q;
        const C3Vector pp = q + pv * t;
        const C3Vector v = pv + dv + C3Vector::Cross(avel, pp - com);
        p = pp + offset + v * dt;
        px.ptag = tag;
    }
    comp = com + (vel + dv) * dt;
}
}

namespace NRadEngine {
void CPhBody::SetInfiniteMass()
{
    dmass_ = data.mass;
    dimass_ = data.imass;
    data.mass = INFINITY;
    data.imass = 0.0f;
    if (!StaticMultibody()) {
        comq = comp;
        compartq = compartp;
        const C3Vector zero(0.0f);
        comvq = comv = zero;
        for (unsigned __int64 i = 0; i < particles.Used(); ++i) {
            CPhParticleX &px = pclextras[i];
            particleqs[i].q = particles[i].p;
            pvelvects[i] = pvelcorrs[i] = C3Vector(0.0f);
            px.ptag = 0;
            px.rtag = 0;
        }
    }
    origqs_ = particleqs.Get();
    particleqs.Attach_(particles.Get());
}
}

namespace NRadEngine {
void CPhBody::RestoreMass() {
    data.mass = dmass_;
    data.imass = dimass_;
    if (origqs_) {
        particleqs.mem = (CPhParticleQ *)origqs_;
        origqs_ = 0;
        for (unsigned __int64 i = 0; i < particles.Used(); ++i) {
            particleqs[i].q = particles[i].p;
        }
    }
}
}

namespace NRadEngine {
void CPhBody::BeginContactDamping()
{
    comp = CGeoMath::CenterOfMassParticle(PRange());
    lvel_ = CGeoMath::LinearVelocity(VelRange());
}
}
void NRadEngine::CPhBody::EndContactDamping() { FinalizeConstraintsAccumulatorsIntoVelocity(); }

namespace NRadEngine {
void CPhBody::ApplyContactDamping(CPhBody &b0, CPhBody &b1)
{
    const unsigned int b0sta = b0.StaticMode() || (b0.EffectBody() && !b0.HasMotion());
    const unsigned int b1sta = b1.StaticMode() || (b1.EffectBody() && !b1.HasMotion());
    const float b0pri = b0sta ? INFINITY : b0.Priority();
    const float b1pri = b1sta ? INFINITY : b1.Priority();
    const float b0mas = b0pri < b1pri ? 0.0f : b0.DefMass();
    const float b1mas = b1pri < b0pri ? 0.0f : b1.DefMass();
    const float smmas = b0mas + b1mas;
    if (!(smmas > 0.0f))
        return;
    const float ismas = 1.0f / smmas;
    const C3Vector ccom = (b0.comp * b0mas + b1.comp * b1mas) * ismas;
    const C3Vector clin = (b0.lvel_ * b0mas + b1.lvel_ * b1mas) * ismas;
    C33lMatrix b0it(false), b1it(false);
    CGeoMath::InertiaTensorParticle(b0it, ccom, b0.PRange());
    CGeoMath::InertiaTensorParticle(b1it, ccom, b1.PRange());
    const C33lMatrix it = (b0it * b0mas + b1it * b1mas) * ismas;
    C33lMatrix iit(false);
    if (!CGeoMath::InverseTensor(iit, it))
        return;
    const C3Vector b0ang = CGeoMath::AngularVelocity(ccom, iit, b0.PRange(), b0.VelRange(), CGeoMath::SCluster()) / (float)b0.NumParticles();
    const C3Vector b1ang = CGeoMath::AngularVelocity(ccom, iit, b1.PRange(), b1.VelRange(), CGeoMath::SCluster()) / (float)b1.NumParticles();
    const C3Vector cang = (b0ang * b0mas + b1ang * b1mas) * ismas;
    const unsigned int dyn = b0.DynamicMode() && b1.DynamicMode();
    const float damp = dyn ? CMath::Max(b0.DynamicContactDamping(), b1.DynamicContactDamping()) : b0.StaticMode() ? b1.StaticContactDamping() : b0.StaticContactDamping();
    if (b0.DynamicMode()) {
        for (unsigned __int64 i = 0; i < b0.particles.Used(); ++i) {
            const C3Vector &v = b0.pvelvects[i];
            const CPhParticle &p = b0.particles[i];
            C3Vector locvel = v - clin;
            const C3Vector loc = locvel - C3Vector::Cross(cang, p.p - ccom);
            locvel -= damp * loc;
            b0.Accumulate(locvel + clin - v, i);
        }
    }
    if (b1.DynamicMode()) {
        for (unsigned __int64 i = 0; i < b1.particles.Used(); ++i) {
            const C3Vector &v = b1.pvelvects[i];
            const CPhParticle &p = b1.particles[i];
            C3Vector locvel = v - clin;
            const C3Vector loc = locvel - C3Vector::Cross(cang, p.p - ccom);
            locvel -= damp * loc;
            b1.Accumulate(locvel + clin - v, i);
        }
    }
}
}

namespace NRadEngine {
void CPhBody::AccumulateParticleUnderwater(const CPlane &waterp)
{
    unsigned int toucheswater = 0;
    if (PackedSphereEffect()) {
        const float range = Geo().Sphere().sphradius;
        for (unsigned __int64 i = 0; i < particles.Used(); ++i) {
            CPhParticleX &px = pclextras[i];
            const float dist = waterp.d == -INFINITY ? INFINITY : waterp.DistSigned(particles[i].p);
            if (dist < -range) {
                px.pa.x = 1.0f;
            } else if (dist > range) {
                px.pa.x = 0.0f;
            } else {
                float under;
                CMath::Unlerp<float, float>(dist, range, -range, under);
                px.pa.x = under;
            }
            if (px.pa.x > 0.0f)
                toucheswater = 1;
        }
    } else {
        const SPhGeoFull &geof = Geo().Full();
        const unsigned __int64 count = geof.triangles.Used();
        for (unsigned __int64 i = 0; i < count; ++i) {
            const CPhTriangle &tri = geof.triangles.mem.ptr[i];
            const C3Vector &p0 = particles[tri.p0].p;
            const C3Vector &p1 = particles[tri.p1].p;
            const C3Vector &p2 = particles[tri.p2].p;
            C3Vector barw(false);
            C3Vector bara(false);
            const float under = ProportionOfTriangleUnderwater(p0, p1, p2, waterp, barw, bara);
            const C3Vector acc(under, 0.0f, 0.0f);
            Accumulate(acc, tri.p0);
            Accumulate(acc, tri.p1);
            Accumulate(acc, tri.p2);
        }
        for (unsigned __int64 i = 0; i < particles.Used(); ++i) {
            CPhParticleX &px = pclextras[i];
            px.pa.x = px.pa.x / px.pan;
            if (px.pa.x > 0.0f)
                toucheswater = 1;
        }
    }
    if (toucheswater)
        ResetHysteresis(0);
}
}

namespace NRadEngine {
void CPhBody::CalculateAcceleration(const C3Vector &neta)
{
    const float density = Density();
    const float vol_ = density > 1.1920929e-07f ? Mass() / density : 0.0f;
    for (unsigned __int64 i = 0; i < pclextras.Used(); ++i) {
        CPhParticleX &px = pclextras[i];
        const CPhAtmosphere &atmos = Atmosphere();
        const float rhoair = atmos.Density();
        const float rhowtr = atmos.WaterDensity();
        const float airmass = rhoair * vol_ * (1.0f - px.pa.x);
        const float watmass = rhowtr * vol_ * px.pa.x;
        C3Vector accel = accels;
        if (FeelAccel())
            accel += (Mass() - airmass - watmass) * InverseMass() * neta;
        px.pa = accel;
    }
}
}

namespace NRadEngine {
void CPhBody::CalculateAccelerationInAir(const C3Vector &neta)
{
    const float density = Density();
    const float vol_ = density > 1.1920929e-07f ? Mass() / density : 0.0f;
    for (unsigned __int64 i = 0; i < pclextras.Used(); ++i) {
        CPhParticleX &px = pclextras[i];
        const CPhAtmosphere &atmos = Atmosphere();
        const float rhoair = atmos.Density();
        const float airmass = rhoair * vol_;
        C3Vector accel = accels;
        if (FeelAccel())
            accel += (Mass() - airmass) * InverseMass() * neta;
        px.pa = accel;
    }
}
}

namespace NRadEngine {
float CPhBody::ApplyParticleAccelerations(float elapseds, const C3Vector &f)
{
    float maxmag = -INFINITY;
    if (ReduceForces()) {
        const float fixed = CGlobal<CPhSystem>::Instance()->FixedTimeStep() * 1e-6f;
        elapseds = elapseds > fixed ? fixed * fixed / elapseds : elapseds;
        elapseds /= TimeScale();
    } else {
        elapseds *= TimeScale();
    }
    for (unsigned __int64 i = 0; i < particles.Used(); ++i) {
        CPhParticleX &px = pclextras[i];
        C3Vector &v = pvelvects[i];
        const C3Vector a = px.pa + f * InverseMass();
        v += a * elapseds;
        maxmag = CMath::Max(a.SquaredMag(), maxmag);
        px.pan = 0.0f;
        px.pa = C3Vector(0.0f);
    }
    return CMath::Sqrt(maxmag);
}
}

void NRadEngine::CPhBody::ApplyPendingDeformation() { Freeze(1); }

namespace NRadEngine {
void CPhBody::Integrate()
{
    const CPhZone &zone = ItemZone();
    const C3Vector f = FeelForces() ? netf_ + forces : forces;
    const float elapseds = zone.elapseds;
    if (data.flags2.True(0x10000)) {
        comp = compartp = replacecom;
        orient = replaceori;
        ShapeMatch(1.0f, 0);
        for (unsigned __int64 i = 0; i < particles.Used(); ++i)
            pvelvects[i] = replacelvel + C3Vector::Cross(replaceavel, particles[i].p - comp);
        data.flags2.Clear(0x10000);
    }
    stacont = dyncont = CPhContact::SData();
    stacont_ = dyncont_ = 0.0f;
    comv = C3Vector(0.0f);
    C3Vector goalcomv(0.0f);
    const float maxdv = 16.0f / elapseds;
    for (unsigned __int64 i = 0; i < NumParticles(); ++i) {
        C3Vector &v = pvelvects[i];
        goalcomv += v;
        const float mag = v.Mag();
        const float smag = mag * elapseds;
        if (smag > maxdv)
            v *= maxdv / smag;
        comv += v;
        predvelvects[i] = prevvelvects[i];
        prevvelvects[i] = v;
    }
    const float iparts = 1.0f / (float)NumParticles();
    comv *= iparts;
    goalcomv *= iparts;
    const float goalmag = goalcomv.Mag();
    if (goalmag > maxdv)
        goalcomv *= maxdv / goalmag;
    SetVelocity(goalcomv, 0);
    if (Integrates() && !Warped()) {
        const CPlane waterp = Atmosphere().MakeWaterPlane(neta_);
        if (waterp.d != -INFINITY) {
            AccumulateParticleUnderwater(waterp);
            CalculateAcceleration(neta_);
        } else {
            CalculateAccelerationInAir(neta_);
        }
        const float maxa = ApplyParticleAccelerations(elapseds, f);
        accths_ = maxa * 0.5f * elapseds * elapseds;
    } else {
        accths_ = 0.0f;
    }
    data.flags0.SetTo(0x4000000, Warped());
    forces = accels = C3Vector(0.0f);
}
}

namespace NRadEngine {
void CPhBody::DampAndPredict() {
    CPhZone &zone = ItemZone();
    const float elapsed = Warped() ? zone.dynelapseds : zone.elapseds;
    float dtimescale = Warped() ? 1.0f : zone.TimeRatio();
    float actvdmp = 1.0f - ActvPercent();
    const float ldamp = CMath::Max(actvdmp, zone.DampingDisabled() ? 0.0f : LinearDamping());
    const float rdamp = CMath::Max(actvdmp, zone.DampingDisabled() ? 0.0f : RotationDamping());
    const float ddamp = CMath::Max(actvdmp, zone.DampingDisabled() ? 0.0f : DeviationDamping());
    C3Vector livel = CGeoMath::LinearVelocity(VelRange());
    C3Vector anvel = CGeoMath::AngularVelocity(PRange(), VelRange());
    const unsigned __int64 count = particles.Used();
    if (Warped())
        qdop = CGeoMath::Bounds<3>(QRange(), 0.001f);
    else
        qdop = dop;
    if (!Warped()) {
        comq = comp;
        compartq = compartp;
    }
    qorient = orient;
    qgeotoworld = geotoworld;
    if (PackedSphereEffect() && Integrates()) {
        for (unsigned __int64 i = 0; i < count; ++i) {
            particleqs[i].q = particles[i].p;
            pclextras[i].ptag = 0;
            pclextras[i].rtag = 0;
        }
        float dt = elapsed * TimeScale();
        ivl_ = livel * (1.0f - ldamp);
        iva_ = anvel * (1.0f - rdamp);
        comp += ivl_ * dt + dpos * dtimescale;
        orient = drot * CQuaternion::QFromAngleAxis(iva_ * dt) * orient;
        ShapeMatch(1.0f, 0);
    } else {
        for (unsigned __int64 i = 0; i < count; ++i) {
            C3Vector &vel = pvelvects[i];
            C3Vector &p = particles[i].p;
            CPhParticleQ &q = particleqs[i];
            C3Vector locvel = vel - livel;
            const C3Vector rotvel = C3Vector::Cross(anvel, p - compartp);
            const C3Vector devvel = locvel - rotvel;
            locvel -= rdamp * rotvel + ddamp * devvel;
            vel = locvel + (1.0f - ldamp) * livel;
            if (!Warped())
                q.q = p;
            p += (comp + (p - comp) * drot - p) * dtimescale;
            if (zone.BodiesUseGoalPos() || !Integrates())
                p += dpos * dtimescale;
            if (Integrates())
                p += vel * elapsed * TimeScale();
            CPhParticleX &px = pclextras[i];
            px.ptag = 0;
            px.rtag = 0;
        }
    }
    qdpos = dpos;
    dpos = 0.0f;
    drot = CQuaternion();
    if (!Warped() && AngularVelocityRecovery() > 0.0f) {
        CThreadData<CStackAllocator, 0> alloc;
        CSimpleTable<C3Vector> nextv;
        CSimpleTable<C3Vector> nextp;
        nextv.AllocTemp(*alloc, count);
        nextp.AllocTemp(*alloc, count);
        nextv.SetUsed(count);
        nextp.SetUsed(count);
        UpdateCachedMassProperties(0, 1, 0);
        UpdateCachedOrientation();
        C3Vector nextcom(0.0f);
        const CStreamTable<C3Vector> &poffsets = Geo().ParticleOffsets();
        C33Matrix tdel = zone.trsdelta.As33Matrix();
        if (HasInertiaFreeMotion()) {
            C33Matrix ifm;
            ToRotation_(inertiafreemotion.R(), ifm);
            tdel = ifm * tdel;
        }
        for (unsigned __int64 i = 0; i < count; ++i) {
            nextp[i] = CMath::Lerp(zone.timeratio_, particleqs[i].q, compartp + poffsets[i] * orient * goalscale);
            nextv[i] = CMath::Lerp(zone.timeratio_, prevvelvects[i], (nextp[i] - particleqs[i].q) * zone.dynelapseds_ - pvelcorrs[i]) * tdel;
            nextcom += nextp[i];
        }
        nextcom *= 1.0f / count;
        CGeoMath::SVectors nextvv(&nextv[0].x, sizeof(C3Vector), count);
        CGeoMath::SVectors nextpv(&nextp[0].x, sizeof(C3Vector), count);
        C3Vector nextavel = CGeoMath::AngularVelocity(nextpv, nextvv);
        avelcor = (anvel * tdel - nextavel) * AngularVelocityRecovery();
        float avelcormag = avelcor.Mag();
        if (avelcormag > AngularVelocityRecoveryMax())
            avelcor *= AngularVelocityRecoveryMax() / avelcormag;
        nextp.FreeTemp(*alloc);
        nextv.FreeTemp(*alloc);
    }
    if ((Warped() || data.flags2.True(0x4000000)) && data.flags2.False(0x80000000)) {
        data.flags2.Clear(0x4000000);
        UpdateCachedMassProperties(0, 1, 0);
        UpdateCachedOrientation();
        if (pidx != -1 && !Integrates()) {
            const CStreamTable<C3Vector> &poffsets = Geo().ParticleOffsets();
            comp = particles[pidx].p - poffsets[pidx] * orient;
        }
        ShapeMatch(1.0f, 0);
    }
}
}

namespace NRadEngine {
void SPhFieldEvalTask::Main(unsigned int i)
{
    CPhZone &z = b->ItemZone();
    float timeratio_ = b->Warped() ? 1.0f : z.TimeRatioInv();
    if (timeratio_ > 0.4f)
        timeratio_ = 1.0f;
    const C3Vector qpos = b->particleqs[i].q;
    const C3Vector ppos = CMath::Lerp(timeratio_, qpos, b->particles[i].p);
    const C3Vector pvel = ppos - qpos;
    for (CPhPagedTableAccess<unsigned short> fiter(b->gsfield_); fiter.Next();) {
        const SPhFieldCand &field = z.gsfields.Get(fiter.Current());
        C3Vector p = ppos;
        if (field.RejectPoint(p)) {
            C3Vector dir = p - ppos;
            float mag = dir.Mag();
            if (mag > 1.1920929e-07f) {
                dir *= 1.0f / mag;
                mag = CMath::Max(0.0f, mag - 0.02f);
                p -= dir * 0.02f;
                const C3Vector pq = p * field.invframedelta;
                const C3Vector fvel = p - pq;
                const C3Vector rvel = pvel - fvel;
                const float s = C3Vector::Dot(rvel, dir);
                const C3Vector tvel = rvel - s * dir;
                const C3Vector pff = p - tvel;
                contacts->Grow();
                SPhFieldContact &cont = contacts->GetLast();
                cont.dir = dir;
                cont.dist = C3Vector::Dot(pff, dir);
                cont.pfric = pff;
                cont.imp = C3Vector(0.0f);
                cont.pidx = i;
            }
        }
    }
}
}

namespace NRadEngine {
void SPhFieldProjectTask::Main(unsigned int idx)
{
    CPhZone &z = b->ItemZone();
    float timeratio = b->Warped() ? 1.0f : z.TimeRatio();
    float timeratio_ = b->Warped() ? 1.0f : z.TimeRatioInv();
    if (timeratio_ > 0.4f)
        timeratio_ = timeratio = 1.0f;
    const float fricmag = z.FrictionDisabled() ? 0.0f : b->FieldFriction();
    SPhFieldContact &cont = (*contacts)[idx];
    const unsigned __int64 i = cont.pidx;
    C3Vector p = CMath::Lerp(timeratio_, b->particleqs[i].q, b->particles[i].p);
    p -= cont.imp;
    cont.imp = C3Vector(0.0f);
    const float d = oversolve + cont.dist - C3Vector::Dot(p, cont.dir);
    if (d > 0.0f) {
        const C3Vector fimp = d * cont.dir;
        cont.imp += fimp;
        if (fricmag > 0.0f) {
            C3Vector f = cont.pfric - (p + fimp);
            const float maxfric = d * fricmag;
            const float df = f.Mag();
            if (df > maxfric)
                f *= maxfric / df;
            cont.imp += f;
        }
        cont.imp *= b->data.kfieldcoll;
        p += cont.imp;
    }
    b->particles[i].p = CMath::Lerp(timeratio, b->particleqs[i].q, p);
}
}

namespace NRadEngine {
void SPhFieldEdgeTask::Main(unsigned int i)
{
    const SPhGeoFull &full = b->data.geo.Full();
    const CPhZone &z = b->ItemZone();
    float timeratio = b->Warped() ? 1.0f : z.TimeRatio();
    float timeratio_ = b->Warped() ? 1.0f : z.TimeRatioInv();
    if (timeratio_ > 0.4f)
        timeratio_ = timeratio = 1.0f;
    const unsigned __int64 eidx = full.indepidx[i + start];
    C3Vector &imp = (*distinfo)[eidx];
    const CPhEdge &edge = full.edges[eidx];
    C3Vector p0 = CMath::Lerp(timeratio_, b->particleqs[edge.p0].q, b->particles[edge.p0].p);
    C3Vector p1 = CMath::Lerp(timeratio_, b->particleqs[edge.p1].q, b->particles[edge.p1].p);
    p0 -= imp;
    p1 += imp;
    imp = C3Vector(0.0f);
    const C3Vector d = p0 - p1;
    const float mag = d.Mag();
    if (mag > edge.len) {
        const float resdist = (edge.len - mag) * 0.5f * b->data.kfieldedge;
        imp = d * (resdist / mag);
        p0 += imp;
        p1 -= imp;
    }
    b->particles[edge.p0].p = CMath::Lerp(timeratio, b->particleqs[edge.p0].q, p0);
    b->particles[edge.p1].p = CMath::Lerp(timeratio, b->particleqs[edge.p1].q, p1);
}
}

namespace NRadEngine {
void CPhBody::ProjectFieldConstraints()
{
    const unsigned __int64 contcount = particles.Used() * gsfield_.Used();
    const unsigned int hasfields = contcount && data.kfieldcoll != 0.0f;
    const unsigned int hasedges = data.flags2.True(0x800) && data.kfieldedge != 0.0f;
    if (!hasfields && !hasedges)
        return;
    const SPhGeoFull &full = data.geo.Full();
    CThreadData<CStackAllocator, 0> alloc;
    CSimpleTable<SPhFieldContact> contacts;
    if (hasfields)
        contacts.AllocTemp(*alloc, contcount);
    CSimpleTable<C3Vector> distinfo;
    const unsigned __int64 edgecount = full.edges.Used();
    if (hasedges) {
        distinfo.AllocTemp(*alloc, edgecount);
        distinfo.SetUsed(edgecount);
        CMemory::Fill(&distinfo[0], 0, distinfo.Size());
    }
    if (hasfields) {
        SPhFieldEvalTask task;
        task.b = this;
        task.contacts = &contacts;
        for (unsigned int i = 0; i < particles.Used(); ++i)
            task.Main(i);
    }
    for (unsigned __int64 iter = 0; iter < data.subiterfields; ++iter) {
        if (hasedges) {
            SPhFieldEdgeTask task;
            task.b = this;
            task.distinfo = &distinfo;
            for (unsigned __int64 i = 0; i < full.indedgepass.Used(); ++i) {
                const SPhRange &range = full.indedgepass[i];
                task.start = range.first;
                for (unsigned int j = 0; j < range.count; ++j)
                    task.Main(j);
            }
        }
        if (hasfields) {
            const CPhZone &z = ItemZone();
            SPhFieldProjectTask task;
            task.b = this;
            task.contacts = &contacts;
            task.oversolve = 0.02f * ((float)z.itercount_ - 1.0f - (float)z.iter_) / (float)z.itercount_;
            for (unsigned int i = 0; i < contacts.Used(); ++i)
                task.Main(i);
        }
    }
    if (hasedges)
        distinfo.FreeTemp(*alloc);
    if (hasfields)
        contacts.FreeTemp(*alloc);
}
}

namespace NRadEngine {
void CPhBody::ProjectLimitConstraints(float inviter) {
    ProjectSelfCollConstraints(inviter);
    if ((SoftEffect() || EarlyFailure()) && HasSkinConstraints())
        ProjectSkinConstraints(inviter);
    RestrictPinnedParticles(inviter);
    ProjectLongRangeDistConstraints();
}
}

namespace NRadEngine {
inline void SPhLongRangeTask::Main() { body->ProjectLongRangeDistConstraintsRange(kk, start, count); }
}

namespace NRadEngine {
void CPhBody::ProjectLongRangeDistConstraintsRange(float strength, unsigned __int64 start, unsigned __int64 count)
{
    CPhZone &z = ItemZone();
    float timescale = z.TimeRatio();
    float timescale_ = z.TimeRatioInv();
    if (!z.SubstepsDisabled() && data.flags2.True(0x100)) {
        timescale_ *= (float)z.itercount_ / ((float)z.iter_ + 1.0f);
        timescale *= ((float)z.iter_ + 1.0f) / (float)z.itercount_;
    }
    const CStreamTable<SPhCtDistanceData> &longrangect = Geo().Full().longrangect;
    for (unsigned __int64 i = start, end = i + count; i < end; ++i) {
        const SPhCtDistanceData &ct = longrangect.mem.ptr[i];
        const C3Vector p0 = CMath::Lerp(timescale_, particleqs[ct.p0].q, particles[ct.p0].p);
        const C3Vector &p1q = particleqs[ct.p1].q;
        C3Vector &p1 = particles[ct.p1].p;
        p1 = CMath::Lerp(timescale_, p1q, p1);
        C3Vector grad = p0 - p1;
        const float r = grad.Mag();
        const float goalmag = CMath::Max(ct.dist - longrangeretract, 0.0f) * goalscale;
        if (r > goalmag) {
            grad /= r;
            grad *= (r - goalmag) * strength * ct.k;
            p1 += grad;
        }
        p1 = CMath::Lerp(timescale, p1q, p1);
    }
}
}

namespace NRadEngine {
void CPhBody::ProjectLongRangeDistConstraints()
{
    if (!LongRangeConstraints() || LongRangeConstraintsK() == 0.0f)
        return;
    SPhLongRangeTask task = { this, LongRangeConstraintsK(), 0, 128 };
    const unsigned int used = (unsigned int)Geo().Full().longrangect.Used();
    while (task.start + task.count <= used) {
        PhRunTask(task, &group_, "ph|body|long_range", (ETaskPriority)1);
        task.start += task.count;
    }
    if (task.start < used) {
        task.count = used - task.start;
        PhRunTask(task, &group_, "ph|body|long_range", (ETaskPriority)1);
    }
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&group_, eTaskGroupSyncGroupOnly, "[CPhBody::ProjectLongRangeDistConstraints]");
}
}

namespace NRadEngine {
void CPhBody::ProjectSelfCollConstraints(float inviter)
{
    CPhZone &zone = ItemZone();
    if (!SelfCollConstraints() || SelfCollConstraintsK() == 0.0f)
        return;
    if (data.iterselfcoll && zone.iter_ < zone.itercount_ - data.iterselfcoll)
        return;
    if (Warped())
        return;
    const CPhGeo &g = data.geo;
    RAD_ASSERT(g.HasFull() && g.Full().particles.Used() == particles.Used());
    const unsigned __int64 hashbits = 12;
    const unsigned __int64 hashsize = 1 << hashbits;
    CThreadData<CStackAllocator, 0> alloc;
    CSimpleTable<unsigned short> hash;
    hash.AllocTemp(*alloc.operator->(), hashsize);
    hash.SetUsed(hashsize);
    CSimpleTable<SPhSelfCollRec> recs;
    recs.AllocTemp(*alloc.operator->(), particles.Used());
    recs.SetUsed(particles.Used());
    float geomindist = data.selfcollradius * 2.0f;
    float mindist = geomindist * goalscale;
    float invdiam = 1.0f / mindist;
    float strength = CGeoMath::LinearizeStrength(SelfCollConstraintsK(), inviter);
    CSimpleTable<SPhSelfCollPair> pairs;
    pairs.AllocTemp(*alloc.operator->(), particles.Used() * data.selfcollmax);
    const CStreamTable<CPhParticle> &geoparts = g.Full().particles;
    const float df = data.selfcollfric;
    float timeratio = Warped() ? 1.0f : zone.TimeRatio();
    float timeratio_ = Warped() ? 1.0f : zone.TimeRatioInv();
    if (timeratio_ <= 0.400000006f) {
        for (unsigned __int64 i = 0; i < particles.Used(); ++i)
            particles[i].p = CMath::Lerp(timeratio_, particleqs[i].q, particles[i].p);
    }
    CMemory::Fill(&hash[0], 0xff, hash.Size());
    for (unsigned __int64 i = 0; i < particles.Used(); ++i) {
        const C3Vector &p = particles[i].p;
        unsigned __int64 pcount = 0;
        unsigned short ix = (unsigned int)CMath::Floor(p.x * invdiam);
        unsigned short iy = (unsigned int)CMath::Floor(p.y * invdiam);
        unsigned short iz = (unsigned int)CMath::Floor(p.z * invdiam);
        for (unsigned short x = ix - 1; x != (unsigned short)(ix + 2); ++x) {
            for (unsigned short y = iy - 1; y != (unsigned short)(iy + 2); ++y) {
                for (unsigned short z = iz - 1; z != (unsigned short)(iz + 2); ++z) {
                    unsigned short key = CGeoMath::ComputeHash<unsigned short, hashbits>(x, y, z);
                    for (unsigned short idx = hash[key]; idx != 0xffff; idx = recs[idx].next) {
                        unsigned short k = recs[idx].pidx;
                        float geodist = (geoparts[i].p - geoparts[k].p).Mag();
                        if (geodist > geomindist) {
                            const C3Vector dp = particles[i].p - particles[k].p;
                            float d = dp.Mag();
                            if (d < mindist + 0.0500000007f) {
                                pairs.Grow();
                                SPhSelfCollPair &pair = pairs.GetLast();
                                pair.p0 = (unsigned short)i;
                                pair.p1 = k;
                                pair.imp = 0.0f;
                                ++pcount;
                                if (pcount == data.selfcollmax)
                                    goto done;
                            }
                        }
                    }
                }
            }
        }
    done:
        unsigned short key = CGeoMath::ComputeHash<unsigned short, hashbits>(ix, iy, iz);
        recs[i].pidx = (unsigned short)i;
        recs[i].next = hash[key];
        hash[key] = (unsigned short)i;
    }
    for (unsigned __int64 iter = 0; iter < data.iterselfcollsub; ++iter) {
        for (unsigned __int64 j = 0, used = pairs.Used(); j < used; ++j) {
            SPhSelfCollPair &pair = pairs[j];
            unsigned __int64 i = pair.p0;
            unsigned __int64 k = pair.p1;
            particles[i].p -= pair.imp;
            particles[k].p += pair.imp;
            pair.imp = 0.0f;
            C3Vector off = particles[i].p - particles[k].p;
            float d = off.Mag();
            if (d < mindist && d > 1.1920929e-07f) {
                C3Vector n = off / d;
                float dist = strength * (mindist - d);
                pair.imp = n * dist;
                C3Vector rvel = particles[k].p - particleqs[k].q;
                rvel -= particles[i].p - particleqs[i].q;
                float rdn = C3Vector::Dot(rvel, n);
                if (df > 1.1920929e-07f) {
                    C3Vector fimp = rvel - rdn * n;
                    float maxfric = dist * df;
                    float fricmag = fimp.Mag();
                    if (fricmag > maxfric)
                        fimp *= maxfric / fricmag;
                    pair.imp += fimp;
                }
                pair.imp *= 0.5f;
                particles[i].p += pair.imp;
                particles[k].p -= pair.imp;
            }
        }
    }
    if (timeratio_ <= 0.400000006f) {
        for (unsigned __int64 i = 0; i < particles.Used(); ++i)
            particles[i].p = CMath::Lerp(timeratio, particleqs[i].q, particles[i].p);
    }
    pairs.FreeTemp(*alloc.operator->());
    recs.FreeTemp(*alloc.operator->());
    hash.FreeTemp(*alloc.operator->());
}
}

namespace NRadEngine {
unsigned int CPhBody::HasSkinConstraints()
{
    CPhSkeleton *s = skel.ResolveSkeleton();
    return s && s->Active() && SkinConstraints() && SkinConstraintsK() != 0.0f;
}
}

namespace NRadEngine {
void CPhBody::ProjectSkinConstraints(float inviter) {
    RAD_ASSERT(HasSkinConstraints());
    RAD_ASSERT(Geo().Full().partj.Used() == Geo().BPartCount());
    if (data.flags2.True(0x80000000)) {
        ProjectSimpleSkinConstraints();
        qdop = CGeoMath::Bounds<3>(QRange(), 0.001f);
        data.flags2.Clear(0x80000000);
        return;
    }
    CPhSkeleton *skel_ = skel.ResolveSkeleton();
    CPhZone &zone = ItemZone();
    if (data.iterskin && zone.iter_ < zone.itercount_ - data.iterskin)
        return;
    float timescale = zone.TimeRatio();
    float timescale_ = zone.TimeRatioInv();
    if (!zone.SubstepsDisabled() && data.flags2.True(0x100) && (!zone.InPostSolver() || !zone.opts2.clothrecoveryscheduled)) {
        timescale_ *= (float)zone.itercount_ / ((float)zone.iter_ + 1.0f);
        timescale *= ((float)zone.iter_ + 1.0f) / (float)zone.itercount_;
    }
    const float weightscale = 1.0f / 255.0f;
    float ii = inviter;
    if (data.iterskin)
        ii *= (float)zone.SolverIterations() / data.iterskin;
    float kskinning = CGeoMath::LinearizeStrength(SkinConstraintsK(), ii);
    float max2 = 0.0f;
    const CTable<C34Matrix> &sforms = skel_->SkinMatrices();
    const SPhGeoFull &geof = Geo().Full();
    for (unsigned __int64 i = 0; i < geof.bpartsn; ++i) {
        const CPhParticle &gp = geof.particles[i];
        const CPhJointRef &ref = geof.partj[i];
        C3Vector &p = particles[i].p;
        const C3Vector &q = particleqs[i].q;
        const C34Matrix &c0 = sforms[ref.j0];
        const C34Matrix &c1 = sforms[ref.j1];
        const C34Matrix &c2 = sforms[ref.j2];
        const C34Matrix &c3 = sforms[ref.j3];
        C3Vector &sp = skinparts[i].p;
        sp = gp.p * c0 * (float)ref.w0;
        if (ref.w1) {
            sp += gp.p * c1 * (float)ref.w1;
            if (ref.w2) {
                sp += gp.p * c2 * (float)ref.w2;
                if (ref.w3)
                    sp += gp.p * c3 * (float)ref.w3;
            }
        }
        sp *= weightscale;
        C3Vector pastp = CMath::Lerp(timescale_, q, p);
        C3Vector relp = pastp - sp;
        float len = relp.Mag();
        if (len < 1.1920929e-07f)
            continue;
        float radius = skinattrs[i].radius;
        if (radius >= 1.1920929e-07f) {
            float backing = skinattrs[i].backing;
            float backingdist = radius * (backing - 1.0f);
            const unsigned int hasbacking = backing > 0.0f;
            float fronting = skinattrs[i].fronting;
            float frontingdist = radius * (1.0f - fronting);
            const unsigned int hasfronting = fronting > 0.0f;
            if (hasbacking || hasfronting) {
                C3Vector nrm = geof.pnormals[i];
                C3Vector n = nrm * c0.As33Matrix() * (float)ref.w0;
                if (ref.w1) {
                    n += nrm * c1.As33Matrix() * (float)ref.w1;
                    if (ref.w2) {
                        n += nrm * c2.As33Matrix() * (float)ref.w2;
                        if (ref.w3)
                            n += nrm * c3.As33Matrix() * (float)ref.w3;
                    }
                }
                nrm = n.Normalized();
                C3Vector sphereres = relp;
                sphereres.SetMag(CMath::Min(radius, len));
                float sphereproj = C3Vector::Dot(sphereres, nrm);
                if (sphereproj > frontingdist) {
                    float proj = C3Vector::Dot(relp, nrm);
                    const C3Vector npart = proj * nrm;
                    C3Vector tpart = relp - npart;
                    float tmag = tpart.Mag();
                    if (tmag > 1.1920929e-07f) {
                        float rad = CMath::Sqrt(radius * radius - frontingdist * frontingdist);
                        if (rad < tmag)
                            tpart.SetMag(rad);
                    }
                    relp = tpart + frontingdist * nrm;
                } else if (sphereproj < backingdist) {
                    float proj = C3Vector::Dot(relp, nrm);
                    const C3Vector npart = proj * nrm;
                    C3Vector tpart = relp - npart;
                    float tmag = tpart.Mag();
                    if (tmag > 1.1920929e-07f) {
                        float rad = CMath::Sqrt(radius * radius - backingdist * backingdist);
                        if (rad < tmag)
                            tpart.SetMag(rad);
                    }
                    relp = tpart + backingdist * nrm;
                } else {
                    relp = sphereres;
                }
            } else {
                relp.SetMag(CMath::Min(radius, len));
            }
        } else {
            relp = 0.0f;
        }
        const C3Vector corr = (relp + sp - pastp) * kskinning;
        max2 = CMath::Max(max2, corr.SquaredMag());
        p = CMath::Lerp(timescale, q, pastp + corr);
        RAD_ASSERT_MSG(p.SquaredMag() < 1e10f, "Physics Infinity or NaN!");
    }
    intmotion = CMath::Max(intmotion, CMath::Sqrt(max2));
}
}

namespace NRadEngine {
void SPhSkinCollQuery::Triangle(const CPhBody &s, unsigned short tidx)
{
    if (!b->ItemZone().EvaluateBodiesCanCollide(*b, s, 0xffff))
        return;
    const CPhTriangle &tri = s.Geo().Full().triangles.mem.ptr[tidx];
    CPlane pln(s.particles[tri.p0].p, s.particles[tri.p1].p, s.particles[tri.p2].p);
    float comdist = pln.DistSigned(com);
    if (comdist < 0.0f) {
        comdist *= -1.0f;
        pln.n *= -1.0f;
        pln.d *= -1.0f;
    }
    for (unsigned __int64 i = 0; i < b->particles.Used(); ++i) {
        C3Vector &q = b->particleqs[i].q;
        const float dist = pln.DistSigned(q);
        if (dist < 0.0003f)
            q += pln.n * (0.0003f - dist);
    }
}
}

namespace NRadEngine {
void CPhBody::ProjectSimpleSkinConstraints()
{
    const SPhGeoFull &geof = Geo().Full();
    CPhSkeleton *skel_ = skel.ResolveSkeleton();
    if (!skel_->HasSkinning())
        return;
    const CTable<C34Matrix> &matrices = skel_->SkinMatrices();
    for (unsigned __int64 i = 0; i < geof.bpartsn; ++i) {
        const C3Vector &pos = geof.particles.mem.ptr[i].p;
        const CPhJointRef &item = geof.partj.mem.ptr[i];
        C3Vector &p = particles[i].p;
        const C34Matrix &c0 = matrices[item.j0];
        const C34Matrix &c1 = matrices[item.j1];
        const C34Matrix &c2 = matrices[item.j2];
        const C34Matrix &c3 = matrices[item.j3];
        C3Vector &sp = skinparts[i].p;
        sp = pos * c0 * (float)item.w0;
        if (item.w1) {
            sp += pos * c1 * (float)item.w1;
            if (item.w2) {
                sp += pos * c2 * (float)item.w2;
                if (item.w3)
                    sp += pos * c3 * (float)item.w3;
            }
        }
        sp *= 0.00392156886f;
        p = sp;
        C3Vector &q = particleqs[i].q;
        q = p;
        comq += q;
        prevvelvects[i] = C3Vector(0.0f);
    }
    if (!HitDetectionBody()) {
        const CStreamTable<SPhCtDistanceData> &longrangect = Geo().Full().longrangect;
        for (unsigned __int64 i = 0; i < longrangect.used; ++i) {
            const SPhCtDistanceData &ct = longrangect.mem.ptr[i];
            particleqs[ct.p1].q = particles[ct.p0].p;
        }
        if (EarlyFailure()) {
            const C3Vector com = CGeoMath::CenterOfMassParticle(QRange());
            const CKDop<3> bounds = CGeoMath::Bounds<3>(QRange(), 0.0f);
            SPhSkinCollQuery query = { this, com };
            ItemZone().TriangleQuery(bounds, query, (CPhZone::EQueryGrids)1, 0, 0);
        }
    }
}
}

namespace NRadEngine {
SPhParticleA *CPhBody::AllocAccumulators()
{
    CStackAllocator *alloc = CThreadData<CStackAllocator, 0>::Instance();
    const unsigned __int64 ncores = CGlobal<CTaskScheduler>::Instance()->UsedKernels();
    const unsigned __int64 asize = particles.Used() * ncores * sizeof(SPhParticleA);
    SPhParticleA *accum = (SPhParticleA *)alloc->DirectAlloc(asize, 0);
    CMemory::Fill(accum, 0, asize);
    return accum;
}
}

namespace NRadEngine {
void CPhBody::FreeAccumulators(SPhParticleA *accum)
{
    CStackAllocator *alloc = CThreadData<CStackAllocator, 0>::Instance();
    alloc->DirectFree((const char *)accum, 0);
}
}

namespace NRadEngine {
void SPhBodyAccumTask::Main()
{
    float lmax = 0.0f;
    if (mode == CPhBody::eAccumPosition)
    {
        CTable<CPhParticle> &prts = b->particles;
        for (size_t i = first; i < first + count; ++i)
        {
            size_t a = i;
            SPhParticleA out = accum[a];
            for (size_t c = 1; c < ncores; ++c)
            {
                a += prts.Used();
                const SPhParticleA &in = accum[a];
                out.pa += in.pa;
                out.pan += in.pan;
            }
            if (out.pan > 0.0f)
            {
                C3Vector delta = out.pa * (1.0f / out.pan);
                prts[i].p += delta;
                lmax = CMath::Max(lmax, delta.SquaredMag());
            }
        }
    }
    else
    {
        CTable<C3Vector> &vels = b->pvelvects;
        for (size_t i = first; i < first + count; ++i)
        {
            size_t a = i;
            SPhParticleA out = accum[a];
            for (size_t c = 1; c < ncores; ++c)
            {
                a += vels.Used();
                const SPhParticleA &in = accum[a];
                out.pa += in.pa;
                out.pan += in.pan;
            }
            if (out.pan > 0.0f)
            {
                C3Vector delta = out.pa * (1.0f / out.pan);
                vels[i] += delta;
                lmax = CMath::Max(lmax, delta.SquaredMag());
            }
        }
    }
    *max2 = lmax;
}
}

namespace NRadEngine {
float CPhBody::FinalizeAccumulators(SPhParticleA *accum, CPhBody::EAccumMode mode)
{
    const unsigned __int64 ncores = CGlobal<CTaskScheduler>::Instance()->UsedKernels();
    const unsigned __int64 pcount = particles.Used();
    const unsigned __int64 pertask = 256;
    const unsigned __int64 taskcount = pcount / pertask;
    const unsigned __int64 rem = pcount - taskcount * pertask;
    float max2 = 0.0f;
    float *m2t = 0;
    CStackAllocator *alloc = CThreadData<CStackAllocator, 0>::Instance();
    if (taskcount) {
        m2t = (float *)alloc->DirectAlloc(taskcount * sizeof(float), 0);
        SPhBodyAccumTask task = { (unsigned __int64)mode, rem, pertask, ncores, this, accum, m2t };
        for (unsigned __int64 i = 0; i < taskcount; ++i) {
            PhRunTask(task, &group_, "ph|body|icc_finalize", (ETaskPriority)1);
            task.first += pertask;
            ++task.max2;
        }
    }
    SPhBodyAccumTask remtask = { (unsigned __int64)mode, 0, rem, ncores, this, accum, &max2 };
    remtask.Main();
    if (taskcount) {
        CThreadData<CTaskKernel, 0> kernel;
        kernel->SyncOnGroup(&group_, eTaskGroupSyncGroupOnly, "[CPhBody::FinalizeConstraintsAccumulators]");
        for (unsigned __int64 i = 0; i < taskcount; ++i)
            max2 = CMath::Max(max2, m2t[i]);
        alloc->DirectFree((const char *)m2t, 0);
    }
    return CMath::Sqrt(max2);
}
}

namespace NRadEngine {
void CPhBody::FinalizeConstraintsAccumulatorsIntoVelocity() {
    for (unsigned __int64 i = 0; i < particles.Used(); i++) {
        CPhParticleX &px = pclextras[i];
        if (px.pan > 0.0f) {
            const float mul = 1.0f / px.pan;
            pvelvects[i] += px.pa * mul;
        }
        px.pan = 0.0f;
        px.pa = C3Vector(0.0f);
    }
}
}

namespace NRadEngine {
unsigned int CPhBody::HasInternalConstraints()
{
    CPhCompound *comp = Compound();
    if (comp && comp->HasGlobalModeInTree())
        return 0;
    return 1;
}
}

namespace NRadEngine {
void CPhBody::RestrictPinnedParticles(float strength)
{
    const SPhGeoFull &geof = Geo().Full();
    CPhZone &z = ItemZone();
    float maxmove2 = 0.0f;
    float timescale = z.TimeRatio();
    float timescale_ = z.TimeRatioInv();
    if (!z.SubstepsDisabled() && data.flags2.True(0x100)) {
        timescale_ *= (float)z.itercount_ / ((float)z.iter_ + 1.0f);
        timescale *= ((float)z.iter_ + 1.0f) / (float)z.itercount_;
    }
    for (unsigned __int64 c = 0, used = geof.clusters.Used(); c < used; ++c) {
        const CPhGeoCluster &cluster = geof.clusters[c];
        if (cluster.flags.True(1)) {
            const C44Matrix xform(transform);
            for (unsigned __int64 i = 0; i < cluster.count; ++i) {
                const unsigned __int64 index = cluster.first + i;
                const unsigned int pi = geof.pindices[index];
                const float pweight = CGeoMath::LinearizeStrength(geof.pweights[index], strength);
                C3Vector &p = particles[pi].p;
                const C3Vector &q = particleqs[pi].q;
                p = CMath::Lerp(timescale_, q, p);
                const C3Vector prev = p;
                p = CMath::Lerp(pweight, p, geof.particles[pi].p * xform);
                maxmove2 = CMath::Max(maxmove2, (prev - p).SquaredMag());
                p = CMath::Lerp(timescale, q, p);
            }
        }
    }
    if (PinConstraints() && (!data.iterpin || z.iter_ >= z.itercount_ - data.iterpin)) {
        const C44Matrix xform(transform);
        for (unsigned __int64 i = 0; i < particles.Used(); ++i) {
            C3Vector &p = particles[i].p;
            const C3Vector &q = particleqs[i].q;
            p = CMath::Lerp(timescale_, q, p);
            const C3Vector prev = p;
            p = CMath::Lerp(PinConstraintsK(), p, geof.particles[i].p * xform);
            maxmove2 = CMath::Max(maxmove2, (prev - p).SquaredMag());
            p = CMath::Lerp(timescale, q, p);
        }
    }
    intmotion = CMath::Max(intmotion, CMath::Sqrt(maxmove2));
}
}

namespace NRadEngine {
void CPhBody::ProjectAttachmentPoints(float strength)
{
    C34Matrix xform;
    float maxmove2 = 0.0f;
    const SPhGeoFull &geof = Geo().Full();
    for (const SPhAttachHost &host : AttachHosts()) {
        const CPhBody *hostbody = host.hostbody.ResolveBody();
        if (!hostbody || !hostbody->ComputeAttachFrame(host.hostidx, xform))
            continue;
        const SPhAttachPoint &point = geof.attachpoints[host.localidx];
        xform = point.xforminv * xform;
        const CPhGeoCluster &cluster = geof.clusters[host.clusteridx];
        for (unsigned __int64 i = 0; i < cluster.count; ++i) {
            const unsigned __int64 index = cluster.first + i;
            const unsigned int pi = geof.pindices[index];
            const float pweight = CGeoMath::LinearizeStrength(geof.pweights[index], strength);
            C3Vector &p = particles[pi].p;
            const C3Vector prev = p;
            p = CMath::Lerp(pweight * attachctk, p, geof.particles[pi].p * xform);
            maxmove2 = CMath::Max(maxmove2, (prev - p).SquaredMag());
        }
    }
    intmotion = CMath::Max(intmotion, CMath::Sqrt(maxmove2));
}
}

namespace NRadEngine {
void CPhBody::RestrictSweptBounds(unsigned int warn)
{
    CPhZone &z = ItemZone();
    const unsigned __int64 count = particles.Used();
    if (!z.RestrictSweptBoundsDisabled()) {
        float vel = 0.0f;
        for (unsigned __int64 i = 0; i < count; ++i) {
            vel = CMath::Max(vel, (particles[i].p - particleqs[i].q).SquaredMag());
        }
        vel = CMath::Sqrt(vel) * z.dynelapseds * z.elapseds_;
        float maxvel = Warped() ? 16.0f : CMath::Min(MaxSweptMotion(), 16.0f);
        if (vel > maxvel) {
            float r = maxvel / vel;
            for (unsigned __int64 i = 0; i < count; ++i) {
                C3Vector &p = particles[i].p;
                const C3Vector &q = particleqs[i].q;
                p = q + (p - q) * r;
            }
        }
    }
    compartp = CGeoMath::CenterOfMassParticle(PRange());
    if (!Warped()) {
        C3Vector comoff(0.0f);
        float invparts = 1.0f / (float)count;
        const float maxexpfactor = CMath::Min(MaxExpansionFactor(), ItemZone().MaxExpansionFactor());
        const float maxdist = maxexpfactor * GoalScale() * Geo().FarthestParticle();
        for (unsigned __int64 i = 0; i < count; ++i) {
            C3Vector &p = particles[i].p;
            float dist = (p - compartp).Mag();
            if (dist > maxdist) {
                float r = maxdist / dist;
                C3Vector newp = compartp + (p - compartp) * r;
                comoff += newp - p;
                p = newp;
            }
        }
        comoff *= invparts;
        for (unsigned __int64 i = 0; i < count; ++i)
            particles[i].p -= comoff;
    }
}
}

namespace NRadEngine {
void CPhBody::ApplySkinnedFrameChange()
{
    CPhSkeleton *skel_ = skel.ResolveSkeleton();
    if (!skel_ || !skel_->Active() || !SkinConstraints() || SkinConstraintsK() == 0.0f || !skel_->HasSkinning() || !skel_->HasSkinDeltas() ||
        (data.flags2.False(0x10000000) && (Warped() || data.flags2.True(0x80000000))))
        return;
    const SPhGeoFull &geof = Geo().Full();
    const CTable<C34Matrix> &invprev = skel_->InvPrevMatrices();
    const CTable<C34Matrix> &matrices = skel_->JointMatrices();
    const float wone = 255.0f;
    const float wscale = 1.0f / wone;
    const float scale = wscale * ItemZone().dynelapseds_;
    if (scale == 0.0f)
        return;
    for (unsigned __int64 i = 0; i < geof.bpartsn; ++i) {
        const C3Vector &p = particles[i].p;
        const CPhJointRef &item = geof.partj[i];
        const float k = data.flags2.True(0x10000000) ? 1.0f : skinattrs[i].damping;
        if (skel_->HasSkinDeltas()) {
            const C34Matrix v0 = invprev[item.j0] * matrices[item.j0];
            C3Vector delta(0.0f);
            delta = p * v0 * (float)item.w0;
            if (item.w1) {
                const C34Matrix v1 = invprev[item.j1] * matrices[item.j1];
                delta += p * v1 * (float)item.w1;
                if (item.w2) {
                    const C34Matrix v2 = invprev[item.j2] * matrices[item.j2];
                    delta += p * v2 * (float)item.w2;
                    if (item.w3) {
                        const C34Matrix v3 = invprev[item.j3] * matrices[item.j3];
                        delta += p * v3 * (float)item.w3;
                    }
                }
            }
            C3Vector &corr = pvelcorrs[i];
            corr += (delta - p * wone) * scale * k;
        }
    }
}
}

namespace NRadEngine {
void CPhBody::BeginSubstep(float percent)
{
    CPhZone &z = ItemZone();
    const unsigned int substep = Warped() ? !z.InPostSolver() : (!z.SubstepsDisabled() && data.flags2.True(0x100));
    if (z.InFullSolver() && HasSkinConstraints()) {
        CPhSkeleton *s = skel.ResolveSkeleton();
        if (s && !(s->data.type == 1 && s->WillShapeMatch()))
            CMemory::Fill(&skinparts[0], 0, skinparts.Size());
    }
    if (z.iter_ == 0) {
        if (z.InPostSolver() && data.flags2.False(0x80000000))
            ApplySkinnedFrameChange();
        for (unsigned __int64 i = 0; i < particles.Used(); ++i) {
            const C3Vector &q = particleqs[i].q;
            C3Vector &p = particles[i].p;
            C3Vector &v = pvelvects[i];
            p += pvelcorrs[i] * z.elapseds;
            v = (p - q) * z.elapseds_;
            if (substep && !Warped())
                p = CMath::Lerp(percent, particleqs[i].q, p);
        }
    } else if (substep) {
        if (!Warped()) {
            const float scale = 1.0f / (float)z.iter_;
            const float sectosubstep = z.elapseds * percent;
            for (unsigned __int64 i = 0; i < particles.Used(); ++i) {
                C3Vector &p = particles[i].p;
                const C3Vector &q = particleqs[i].q;
                const C3Vector delta = (p - q) * scale;
                p += CMath::Lerp(data.ksubstep, pvelvects[i] * sectosubstep, delta);
            }
        } else if (!z.InPostSolver()) {
            const float scale = z.TimeRatioInv();
            for (unsigned __int64 i = 0; i < particles.Used(); ++i) {
                C3Vector &p = particles[i].p;
                const C3Vector &q = particleqs[i].q;
                p = CMath::Lerp(scale, q, p);
            }
        }
    }
}
}

namespace NRadEngine {
unsigned int CPhBody::EffectSphereAddCandidate(CPhBody &b, unsigned short ssb, unsigned int)
{
    CPhTarget t = b.Target();
    (unsigned short &)t.UserIndex() = 0xffff;
    if (b.PackedSphereEffect()) {
        const unsigned __int64 hashval = b.Id() & 0x3ff;
        if (!sefhash_.Used()) {
            sefhash_.Reset(0x400, 0);
            CMemory::Fill(&sefhash_[0], 0xff, sefhash_.Size());
        }
        unsigned short *index = &sefhash_[hashval];
        while (*index != 0xffff) {
            CPhTarget &item = sefcnd_[*index].t;
            if (item == t)
                return 0;
            index = (unsigned short *)&item.UserIndex();
        }
        *index = (unsigned short)sefcnd_.Used();
    }
    SPhSefCnd cnd;
    cnd.t = t;
    cnd.ssb = ssb;
    sefcnd_.Grow(cnd);
    return 1;
}
}

namespace NRadEngine {
inline void SPhVxEffSphereBroad::ProcessBody(unsigned short id, unsigned short ssb)
{
    CPhBody &cand = zone->Body(CPhId(id));
    if (zone->EvaluateEffectBodiesCanCollide(*body, cand, ssb))
        body->EffectSphereAddCandidate(cand, ssb, 0);
}
void SPhVxEffSphereBroad::ProcessVoxel(CSparseGrid &grid, CVxAddress addr)
{
    const unsigned int idx = grid.FindCell(addr);
    if (idx == 0xffffffff)
        return;
    const CVxCell &cell = grid.Cells()[idx];
    const unsigned __int64 bused = zone->Bodies().Used();
    unsigned int token = cell.token;
    while (token != 0xffffffff) {
        const CVxToken &tk = grid.Tokens()[token];
        unsigned __int64 bitidx = tk.owner;
        if (tk.feature != 0 && tk.feature != 0xffff)
            bitidx = zone->Body(CPhId(tk.owner)).StaticMultibodyBaseIndex() + bused + tk.feature - 1;
        if (tk.owner != (unsigned int)body->Id() && bitmap->False(bitidx)) {
            bitmap->Set(bitidx);
            ProcessBody(tk.owner, tk.feature);
        }
        token = tk.nextincell;
    }
}
}

namespace NRadEngine {
unsigned int SPhVxEffSphereBroad::Voxel(CSparseGrid &, CVxAddress addr)
{
    do {} while (0);
    if (body->StaticCollision())
        ProcessVoxel(zone->grids.BoundsStatic(), addr);
    if (body->EffectCollision())
        ProcessVoxel(zone->grids.BoundsEffect(), addr);
    return 1;
}
}

namespace NRadEngine {
void CPhBody::EffectSphereBroadSearch()
{
    CPhZone &zone = ItemZone();
    sphcands_.Reset(&zone.pages1);
    gsfield_.Reset(&zone.pages1);
    if (!Collides() || (!StaticCollision() && !DynamicCollision() && !EffectCollision())) {
        sefcnd_.RemoveAll();
        if (sefhash_.Used() > 0)
            CMemory::Fill(&sefhash_[0], 0xff, sefhash_.Size());
        seqt_ = seqf_ = CVxAddress();
        return;
    }
    CSparseGrid &grid = zone.Grids().BoundsEffect();
    const CBox bounds = dop.Bounds();
    const CVxAddress from = grid.GridToAddress(bounds.b);
    const CVxAddress to = grid.GridToAddress(bounds.t);
    if (SameCoord(from, seqf_) && SameCoord(to, seqt_))
        return;
    const unsigned __int64 count = zone.MultibodyCount();
    CBitMap bitmap(CThreadData<CStackAllocator, 0>::Instance(), count);
    SPhVxEffSphereBroad broad = { &zone, this, &bitmap };
    if (sefhash_.Used() == 0)
        sefhash_.Reset(1024, 0);
    CMemory::Fill(&sefhash_[0], 0xff, sefhash_.Size());
    sefcnd_.RemoveAll();
    grid.VoxelsX(bounds, broad);
    seqf_ = from;
    seqt_ = to;
}
}

namespace NRadEngine {
void CPhBody::EffectSphereGenerateCandidates()
{
    CPhZone &zone = ItemZone();
    for (unsigned __int64 i = 0; i < sefcnd_.Used(); ++i) {
        CPhBody *against = sefcnd_[i].t.ResolveBody();
        if (!against || (against->DynamicMode() && !against->PackedSphereEffect()))
            continue;
        const unsigned short ssb = sefcnd_[i].ssb;
        if (!zone.EvaluateEffectBodiesCanCollide(*this, *against, ssb))
            continue;
        CKDop<3> adop = against->dop;
        if (against->StaticMultibody())
            adop = against->StaticMultibodyHull_(ssb);
        if (dop.Intersects(adop)) {
            const SPhSefIdx idx = { (unsigned short)(unsigned int)against->Id(), ssb };
            sphcands_.Grow(idx);
        }
    }
}
}

namespace NRadEngine {
unsigned int SPhVxEffSphereDynamics::ProcessBody(unsigned short id, unsigned short ssb)
{
    CPhBody &cand = zone->Body(id);
    if (!cand.PackedSphereEffect())
        return 0;
    if (cand.actvt_ != zone->beats)
        return 0;
    if (!zone->EvaluateBodiesCanCollide(cand, *body, 0xffff))
        return 0;
    if (!body->dop.Intersects(cand.Hull(ssb)))
        return 0;
    while (!cand.gsmtx.Lock()) {}
    SPhSefIdx idx;
    idx.b = (unsigned short)(unsigned int)body->Id();
    idx.ssb = 0xffff;
    cand.sphcands_.Grow(idx);
    cand.gsmtx.Unlock();
    return 1;
}
}

namespace NRadEngine {
unsigned int SPhVxEffSphereDynamics::Voxel(CSparseGrid &grid, CVxAddress addr)
{
    unsigned int found = 0;
    const unsigned int cell = grid.FindCell(addr);
    if (cell != 0xffffffff) {
        const unsigned __int64 bused = zone->Bodies().Used();
        unsigned int token = grid.Cells()[cell].token;
        while (token != 0xffffffff) {
            const CVxToken &tk = grid.Tokens()[token];
            unsigned __int64 bitidx = tk.owner;
            if (tk.feature != 0 && tk.feature != 0xffff)
                bitidx = zone->Body(CPhId(tk.owner)).StaticMultibodyBaseIndex() + bused + tk.feature - 1;
            if (bitmap->False(bitidx)) {
                bitmap->Set(bitidx);
                found |= ProcessBody(tk.owner, tk.feature);
            }
            token = tk.nextincell;
        }
    }
    if (found) {
        CPhZone &zone = body->ItemZone();
        for (unsigned __int64 i = 0; i < body->NumSurfaceTriangles(); ++i)
            body->TriDOP(i, zone.broad->ftag);
    }
    return 1;
}
}

namespace NRadEngine {
void CPhBody::EffectSphereDynamicsSearch() {
    CPhZone &zone = ItemZone();
    CSparseGrid &grid = zone.Grids().BoundsEffect();
    const unsigned __int64 count = zone.MultibodyCount();
    CBitMap bitmap(CThreadData<CStackAllocator, 0>::Instance(), count);
    SPhVxEffSphereDynamics dynamics = { &zone, this, &bitmap };
    grid.VoxelsX(dop, dynamics);
}
}

namespace NRadEngine {
void CPhBody::EffectSphereUpdateTensors()
{
    C33Matrix rot(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    ToRotation_(orient, rot);
    C33Matrix rotinv = rot.Transpose();
    it = rotinv * data.it * rot;
    iit = rotinv * data.iit * rot;
}
}

namespace NRadEngine {
void CPhBody::EffectSphereUpdateDFTransform()
{
    ToRotationInv_(orient, dfmap_);
    const C3Vector pos = -PosImmediate() * dfmap_.As33Matrix();
    dfmap_.Row3() = pos - Geo().Sphere().sphoffset;
    dfinvmap_ = dfmap_.Transpose();
    dfinvmap_.Row3() = -dfmap_.Row3() * dfinvmap_.As33Matrix();
}
}

namespace NRadEngine {
void CPhBody::EffectSphereEnterCollisionState()
{
    UpdateCachedMassProperties(0, 1, 0);
    UpdateCachedOrientation();
    UpdateCachedWorldTransform();
    ShapeMatch(1.0f, 0);
    EffectSphereUpdateTensors();
    lvel_ = comp - comq;
    (orient * qorient.Conjugate()).ToAngleAxis(avel_);
    MaintainSweptHull();
    EffectSphereUpdateDFTransform();
}
}

namespace NRadEngine {
void CPhBody::EffectSphereLerpParticles(float value)
{
    unsigned __int64 used = particles.Used();
    for (unsigned __int64 i = 0; i < used; i++) {
        CPhParticle &particle = particles[i];
        particle.p = CMath::Lerp(value, particleqs[i].q, particle.p);
    }
}
}

namespace NRadEngine {
void CPhBody::EffectSphereSubstep()
{
    CPhZone &zone = ItemZone();
    if (data.flags2.True(0x100) && !zone.SubstepsDisabled()) {
        const CPhZone &z = ItemZone();
        const float t = z.iter_ == 0 ? 1.0f / (float)z.reiter : ((float)z.iter_ + 1.0f) / (float)z.iter_;
        EffectSphereLerpParticles(t);
    }
    EffectSphereEnterCollisionState();
}
}

namespace NRadEngine {
void CPhBody::EffectSphereStep()
{
    CPhZone &z = ItemZone();
    if (z.iter_ != 0) {
        compartp = comp += vlin_;
        orient = CQuaternion::QFromAngleAxis(vang_) * orient;
        UpdateCachedWorldTransform();
        ShapeMatch(1.0f, 0);
        vlin_ = vang_ = C3Vector(0.0f);
    }
    if (z.iter_ != z.itercount_)
        EffectSphereSubstep();
}
}

namespace NRadEngine {
void CPhBody::ProjectMotionConstraints()
{
    if (Warped())
        return;
    float mt = MotionThreshold() * ItemZone().elapseds;
    if (mt < 4.76837158e-07f)
        mt = 4.76837158e-07f;
    unsigned int passed = 0;
    if (!ItemZone().MotionThresholdDisabled()) {
        const unsigned int elapsedus = (unsigned int)(ItemZone().dynelapsedus * TimeScale());
        if (PositionalMotionConstraints()) {
            const float radius = MotionDelay() * 1e-6f * MotionThreshold();
            unsigned int vibelapsed = 0xffffffff;
            for (unsigned __int64 i = 0; i < particles.Used(); ++i) {
                const C3Vector p = particles[i].p;
                CPhParticleX &px = pclextras[i];
                if ((px.pvib - p).Mag() < radius) {
                    px.tvib += elapsedus;
                } else {
                    px.pvib = p;
                    px.tvib = 0;
                }
                if (px.tvib < vibelapsed)
                    vibelapsed = px.tvib;
            }
            passed = vibelapsed > 0;
        }
        if (passed || TestMotionThreshold(mt)) {
            motionready += elapsedus;
            if (!HasMotion())
                StopMotion();
            return;
        }
    }
    ResetMotion();
}
}

namespace NRadEngine {
void CPhBody::MaintainSweptHull()
{
    pdop = PackedSphereEffect() ? EffectSphereHull_() : Hull_(0xffff);
    dop = CKDop<3>::Union(qdop, pdop);
}
}

namespace NRadEngine {
void CPhBody::VoxelizeSweptHull() { VoxelizeBoundsInto(ItemZone().grids.BoundsDynamic(), 0); }
}
namespace NRadEngine {
float CPhBody::EvaluateCollision(SPhDeltaParms &p) {
    if (!Collided(p))
        return HUGE_VALF;
    p.foundatoc = 1;
    return p.toc;
}
}
namespace NRadEngine {
float CPhBody::EvaluateCollision(SPhEdgeDeltaParms &p) {
    if (!Collided(p))
        return HUGE_VALF;
    p.foundatoc = 1;
    return p.toc;
}
}
namespace NRadEngine {
void CPhBody::ProjectCollision(SPhDeltaParms &p, CPhCtCollision &) {
    p.PrepareResolutionData();
    p.Resolve();
    p.RecordCollision();
}
}
namespace NRadEngine {
void CPhBody::ProjectCollision(SPhEdgeDeltaParms &p, CPhCtEdgeCollision &) {
    p.PrepareResolutionData();
    p.Resolve();
    p.RecordCollision();
}
}

namespace NRadEngine {
void CPhBody::Finalize(unsigned int clearvels)
{
    RAD_ASSERT(Active() && DynamicMode() && Asleep() == false);
    RAD_ASSERT(particles.Used() == Geo().Particles().Used());
    RAD_ASSERT(particles.Used() == pvelvects.Used());
    RAD_ASSERT(qreci_ == (NRadEngine::unint(-1)) && qboi_ == false);
    CPhZone &zone = ItemZone();
    if (PackedSphereEffect()) {
        ProjectMotionConstraints();
        GoToTimeT_(zone.TimeRatioInv());
    }
    const float dynelapseds_ = zone.dynelapseds_;
    const unsigned __int64 count = particles.Used();
    float maxvsq = 0.0f;
    unsigned int sphereff = PackedSphereEffect();
    unsigned int warpedcontact = !sphereff && data.flags0.True(0x4000000);
    data.flags0.Clear(0x2000000);
    prevtimescale = TimeScale();
    float timeratio_ = zone.TimeRatioInv();
    float timescale_ = prevtimescale ? 1.0f / prevtimescale : 0.0f;
    if (zone.InPostSolver() && warpedcontact)
        timeratio_ = 1.0f;
    const C3Vector bounce = -Bounciness() * timescale_ * ContactImpactVel();
    velcorq = 0.0f;
    for (unsigned __int64 i = 0; i < count; ++i) {
        C3Vector &partv = pvelvects[i];
        const C3Vector &partp = particles[i].p;
        const C3Vector &partq = particleqs[i].q;
        if (clearvels || data.flags2.True(0x40000000)) {
            partv = prevvelvects[i] = 0.0f;
        } else if (warpedcontact) {
            partv = prevvelvects[i];
        } else {
            C3Vector newpartv = (partp - partq) * dynelapseds_ * timescale_ + bounce;
            if (Integrates())
                partv = CMath::Lerp(timeratio_, prevvelvects[i], newpartv);
            else
                partv = newpartv;
        }
        C3Vector &vcorr = pvelcorrs[i];
        const C3Vector dv = vcorr * timeratio_ * timescale_;
        velcorq += dv;
        partv -= dv;
        vcorr = 0.0f;
        if (partv.Mag() < 0.005f)
            partv = 0.0f;
        PH_VALIDATE(partq);
        PH_VALIDATE(partp);
        PH_VALIDATE(partv);
        PH_VALIDATE(vcorr);
        float newvsq = partv.SquaredMag();
        if (newvsq > maxvsq)
            maxvsq = newvsq;
    }
    if (count > 0)
        velcorq /= (float)count;
    data.flags2.Clear(0x50000000);
    UpdateCachedMassProperties(1, 1, 1);
    if (!warpedcontact) {
        comvq = comv;
        UpdateCachedVelocity();
        lastaccel = (comv - comvq) * dynelapseds_ * timescale_ * zone.Transf().R().Conjugate();
    }
    comq = comp;
    compartq = compartp;
    if (comv.Mag() < 0.005f)
        comv = 0.0f;
    C33Matrix tdel = zone.trsdelta.As33Matrix();
    if (HasInertiaFreeMotion()) {
        C33Matrix ifm;
        ToRotation_(inertiafreemotion.R(), ifm);
        tdel = ifm * tdel;
    }
    for (unsigned __int64 i = 0; i < count; ++i)
        pvelvects[i] *= tdel;
    if (AngularVelocityRecovery() != 0.0f)
        for (unsigned __int64 i = 0; i < count; ++i)
            pvelvects[i] += C3Vector::Cross(avelcor, particles[i].p - compartp);
    avelcor = 0.0f;
    if (maxvsq < data.sleept * data.sleept)
        sleepready += (unsigned int)(zone.dynelapsedus * TimeScale());
    else
        sleepready = 0;
    UpdateCachedOrientation();
    qdop = pdop = dop = sphereff ? EffectSphereHull_() : Hull_(0xffff);
    if (Deforms())
        Freeze(0);
    data.flags0.Clear(0x4000000);
    data.flags2.Clear(0x40000);
    inertiafreemotion = CTransfQ(C3Vector(0.0f), CQuaternion(), 1.0f);
    goalelapseds = HUGE_VALF;
}
}

namespace NRadEngine {
void CPhBody::ProcessConstraintEvent(SPhConstraintEventRecord &r)
{
    unsigned __int64 used = consevts.Used();
    unsigned __int64 i = used;
    r.body = Target();
    while (i--) {
        CPhConstraintEvent *evt = consevts[i].ResolveConstraintEvent();
        if (evt) {
            r.eventrg = consevts[i];
            evt->ExecuteEventResponse(r);
        } else {
            --used;
            consevts[i] = consevts[used];
        }
    }
    consevts.SetUsed(used, 0);
}
}

namespace NRadEngine {
void CPhBody::ProcessBody(unsigned short owner, unsigned short ssb)
{
    CPhBody &body = zone_->Body(owner);
    if (owner != Id() && body.Active() && (body.Asleep() || body.PackedSphereEffect())) {
        if (Hull(ssb).Intersects(body.Hull(ssb)) && ItemZone().EvaluateBodiesCanCollide(*this, body, ssb)) {
            if (fromsolver_)
                body.WakeUp_(0);
            else
                body.ResetHysteresis(0);
        }
    }
}
}

namespace NRadEngine {
void CPhBody::ProcessVoxel(CSparseGrid &grid, CVxAddress addr)
{
    const unsigned int cell = grid.FindCell(addr);
    if (cell != 0xffffffff) {
        const CVxCell &vxcell = grid.Cells()[cell];
        unsigned int token = vxcell.token;
        do {} while (0);
        while (token != 0xffffffff) {
            const CVxToken &vxtoken = grid.Tokens()[token];
            ProcessBody(vxtoken.owner, vxtoken.feature);
            token = vxtoken.nextincell;
        }
    }
}
}

namespace NRadEngine {
unsigned int CPhBody::Voxel(CSparseGrid &, CVxAddress addr)
{
    if (DynamicCollision())
        ProcessVoxel(zone_->grids.BoundsSleeping(), addr);
    if (EffectCollision())
        ProcessVoxel(zone_->grids.BoundsEffect(), addr);
    return 1;
}
}

namespace NRadEngine {
void CPhBody::WakeUpContacts()
{
    zone_ = &ItemZone();
    fromsolver_ = zone_->IsLocked();
    if (DynamicCollision() || EffectCollision())
        zone_->Grids().BoundsSleeping().Voxels(dop, *this);
    for (unsigned __int64 i = 0; i < extcons.Used(); ++i) {
        CPhSkeleton *skel = 0;
        if (extcons[i].Type() == CPhSkeleton::Type_())
            skel = extcons[i].ResolveSkeleton();
        if (!skel)
            continue;
        if (skel->data.type == 1 && (EffectBody() || EarlyFailure()))
            continue;
        skel->WakeUp();
    }
    for (unsigned __int64 i = 0, used = conbods.Used(); i < used; ++i) {
        CPhBody *body = conbods[i].ResolveBody();
        if (body && body->Asleep()) {
            if (fromsolver_)
                body->WakeUp_(0);
            else
                body->ResetHysteresis(0);
        }
    }
}
}
namespace NRadEngine {
static C3Vector Normal_(const C3Vector &a, const C3Vector &b, const C3Vector &c) { return C3Vector::Cross(b - a, c - a); }
}

namespace NRadEngine {
void CPhBody::SetAngularVelocity(const C3Vector &omega, const C3Vector &avcom, const C3Vector &avliv, float devpct)
{
    RAD_ASSERT(DynamicMode());
    const unsigned __int64 count = particles.Used();
    WakeUpDeferred();
    const C3Vector livel = CGeoMath::LinearVelocity(VelRange());
    const C3Vector anvel = CGeoMath::AngularVelocity(PRange(), VelRange());
    comv = avliv;
    for (unsigned __int64 i = 0; i < count; ++i) {
        const C3Vector &p = particles[i].p;
        C3Vector &vel = pvelvects[i];
        const C3Vector relvel = vel - livel;
        const C3Vector rotvel = C3Vector::Cross(anvel, p - compartp);
        const C3Vector devvel = relvel - rotvel;
        vel = devvel * devpct + avliv + C3Vector::Cross(omega, p - avcom);
    }
}
}

namespace NRadEngine {
void SPhTranslatePQTask::Main()
{
    for (unsigned __int64 i = from, to = from + count; i < to; ++i) {
        body->particleqs[i].q += offset;
        body->particles[i].p += offset;
    }
}
}

namespace NRadEngine {
void SPhTranslatePTask::Main()
{
    for (unsigned __int64 i = from, to = from + count; i < to; ++i)
        body->particles[i].p += offset;
}
}

namespace NRadEngine {
template <class T> void CPhBody::Translate_(T &task, const C3Vector &offset)
{
    const unsigned __int64 used = particles.Used();
    const unsigned __int64 pertask = 512;
    CPhZone &zone = ItemZone();
    task.body = this;
    task.from = 0;
    task.count = pertask;
    task.offset = offset;
    const unsigned __int64 tasks = used / pertask;
    const unsigned __int64 leftover = used - tasks * pertask;
    for (unsigned __int64 i = 0; i < tasks; ++i) {
        task.from = i * pertask;
        PhRunTask(task, &zone.othgroup, "ph|body|translate_", (ETaskPriority)1);
    }
    if (leftover) {
        task.from = tasks * pertask;
        task.count = leftover;
        task.Main();
    }
}
}

namespace NRadEngine {
void CPhBody::Translate_(const C3Vector &offset) {
    if (StaticMode()) {
        SPhTranslatePTask task;
        Translate_(task, offset);
    } else {
        SPhTranslatePQTask task;
        Translate_(task, offset);
    }
    comq += offset;
    comp += offset;
    compartq += offset;
    compartp += offset;
    transform.T() += offset;
    qdop.Translate(offset);
    pdop.Translate(offset);
    dop.Translate(offset);
    TranslateGrids(offset);
    if (StaticMode()) stag_ = ItemZone().STag_();
}
}

namespace NRadEngine {
void CPhBody::ApplySoftImpulse_(const CPhSamplePoint& at, const C3Vector& im)
{
    if (DynamicMode())
        WakeUpDeferred();

    C3Vector imp = im * DefInverseMass() * (float)particles.Used();

    switch (at.type) {
    case CPhSamplePoint::eParticle:
        ApplyParticleImpulse_(at.feature, imp);
        break;
    case CPhSamplePoint::eTriangle: {
        const CPhTriangle& tri = Geo().Full().triangles[at.feature];
        ApplyTriangleImpulse_(tri.p0, tri.p1, tri.p2, imp * (1.0f / 3.0f), at.u, at.v, at.w);
        break;
    }
    case CPhSamplePoint::eEdge: {
        const CPhEdge& edge = Geo().Full().edges[at.feature];
        ApplyEdgeImpulse_(edge.p0, edge.p1, imp * 0.5f, at.u, 1.0f - at.u);
        break;
    }
    }
}
}

namespace NRadEngine {
void CPhBody::ApplyRigidImpulse_(const C3Vector &pos, const C3Vector &impulse, float strength, const C3Vector &com, const C33Matrix &invtensor)
{
    if (DynamicMode())
        WakeUpDeferred();
    const unsigned __int64 used = particles.Used();
    const C3Vector lin = impulse * strength;
    const C3Vector ang = C3Vector::Cross(pos - com, impulse) * invtensor * strength;
    for (unsigned __int64 i = 0; i < used; ++i)
        pvelvects[i] += lin + C3Vector::Cross(ang, particles[i].p - com);
    comv += lin + C3Vector::Cross(ang, comp - com);
}
}

namespace NRadEngine {
void CPhBody::ApplyCompoundImpulse_(const C3Vector &at, const C3Vector &im) {
    if (DynamicMode())
        WakeUpDeferred();
    CPhCompound *root = Root();
    if (root)
        root->ApplyImpulse(at, im, Target());
}
}

namespace NRadEngine {
CKDop<3> CPhBody::EffectSphereHull_()
{
    RAD_ASSERT(PackedSphereEffect());
    const SPhGeoSphere &sphere = Geo().Sphere();
    const float radius = sphere.sphradius + sphere.sphpadding + 0.02f;
    return CGeoMath::Bounds<3>(PRange(), radius);
}
}

namespace NRadEngine {
CKDop<3> CPhBody::StaticMultibodyHull_(unsigned short ssb) const
{
    if (ssb == 0xffff)
        return CKDop<3>();
    CKDop<3> hull = Geo().Full().subbodies[ssb].dop;
    hull.Translate(transform.T());
    return hull;
}
}

namespace NRadEngine {
CKDop<3> CPhBody::Hull_(unsigned short ssb)
{
    if (StaticMultibody())
        return StaticMultibodyHull_(ssb);
    if (PackedSphereEffect()) {
        UpdateCachedMassProperties(0, 1, 0);
        UpdateCachedOrientation();
        EffectSphereUpdateDFTransform();
        return EffectSphereHull_();
    }
    if (Warped() && ItemZone().InSimulation()) {
        const CGeoMath::SLerpVectors svec(ItemZone().TimeRatioInv(), QRange(), PRange());
        return CGeoMath::Bounds<3>(svec, 0.001f);
    }
    return CGeoMath::Bounds<3>(PRange(), 0.001f);
}
}

namespace NRadEngine {
C3Vector CPhBody::SamplePointToLoc_(const CPhSamplePoint &sp, const CGeoMath::SVectors &parts) const
{
    if (Geo().HasFull()) {
        const SPhGeoFull &full = Geo().Full();
        if (sp.type == CPhSamplePoint::eParticle && sp.feature < full.particles.Used())
            return parts[sp.feature];
        if (sp.type == CPhSamplePoint::eEdge && sp.feature < full.edges.Used()) {
            const CPhEdge &e = full.edges.mem.ptr[sp.feature];
            const C3Vector loc = CMath::Lerp(sp.u, parts[e.p0], parts[e.p1]);
            return loc;
        }
        if (sp.type == CPhSamplePoint::eTriangle && sp.feature < full.triangles.Used()) {
            const CPhTriangle &t = full.triangles.mem.ptr[sp.feature];
            return sp.u * parts[t.p0] + sp.v * parts[t.p1] + sp.w * parts[t.p2];
        }
    }
    return COMImmediate();
}
}

namespace NRadEngine {
C3Vector CPhBody::SamplePointToLoc(const CPhSamplePoint &sp) const { return SamplePointToLoc_(sp, PRange()); }
}

namespace NRadEngine {
C3Vector CPhBody::SamplePointToGeoLoc(const CPhSamplePoint &point) const
{
    return SamplePointToLoc_(point, DefRange());
}
}

namespace NRadEngine {
C3Vector CPhBody::TriangleNormal(unsigned int triidx) const
{
    if (triidx == 0xffffffffu)
        return C3Vector::zero;

    const CPhTriangle &tri = data.geo.full->triangles[triidx];
    const C3Vector &p0 = particles[tri.p0].p;
    const C3Vector &p1 = particles[tri.p1].p;
    const C3Vector &p2 = particles[tri.p2].p;
    return C3Vector::Cross(p0, p1, p2);
}
}

namespace NRadEngine {
C3Vector CPhBody::SamplePointToNorm(const CPhSamplePoint &at) const
{
    if (PackedSphereEffect()) {
        const C3Vector &pnorm = Geo().Sphere().pnormals.mem.ptr[at.feature];
        return pnorm * OrientImmediate();
    }
    if (at.feature != 0xffffffff) {
        switch (at.type) {
        case CPhSamplePoint::eTriangle:
            return TriangleNormal(at.feature);
        case CPhSamplePoint::eEdge: {
            const CPhEdge &edge = Geo().Full().edges.mem.ptr[at.feature];
            return TriangleNormal(edge.t0) + TriangleNormal(edge.t1);
        }
        case CPhSamplePoint::eParticle: {
            const SPhGeoFull &geofull = Geo().Full();
            const SPhRange range = geofull.adjtri.mem.ptr[at.feature];
            C3Vector n(0.0f);
            for (unsigned int i = range.first; i < range.first + range.count; ++i)
                n += TriangleNormal(geofull.adjacency.mem.ptr[i]);
            return n;
        }
        }
        return C3Vector(0.0f);
    }
    return C3Vector(0.0f);
}
}

namespace NRadEngine {
}
namespace NRadEngine {
static unsigned int HasParTriConstraint(const CPhNarrowPhase &n, unsigned short bp, unsigned short bt, unsigned short p, unsigned short t)
{
    const CPhCtCollision c(bp, bt, p, t);
    unsigned int hashk;
    return n.InHash(c, hashk);
}
}
namespace NRadEngine {
static unsigned int HasEdgEdgConstraint(const CPhNarrowPhase &n, unsigned short be, unsigned short bf, unsigned short e, unsigned short f)
{
    const CPhCtEdgeCollision c(be, bf, e, f);
    unsigned int hashk;
    return n.InHash(c, hashk);
}
}
namespace NRadEngine {
static unsigned int TriangleCollisionTest(double t, C3Vector q, C3Vector p, C3Vector q0, C3Vector q1, C3Vector q2, C3Vector p0, C3Vector p1, C3Vector p2)
{
    const C3lVector v = C3lVector(p) - C3lVector(q);
    const C3lVector v0 = C3lVector(p0) - C3lVector(q0);
    const C3lVector v1 = C3lVector(p1) - C3lVector(q1);
    const C3lVector v2 = C3lVector(p2) - C3lVector(q2);
    const C3Vector x = (C3lVector(q) + v * t).To3Vector();
    const C3Vector x0 = (C3lVector(q0) + v0 * t).To3Vector();
    const C3Vector x1 = (C3lVector(q1) + v1 * t).To3Vector();
    const C3Vector x2 = (C3lVector(q2) + v2 * t).To3Vector();
    C3lVector nrm = C3lVector::Cross(C3lVector(x1 - x0), C3lVector(x2 - x0));
    const double magsq = nrm.SquaredMag();
    if (CMath::FuzzyCmpEQ(magsq, 0.0, 2.2204460492503131e-16))
        return 0;
    nrm *= CMath::InvSqrt(magsq);
    const double d = C3lVector::Dot(nrm, C3lVector(x0));
    CPlane plane(C3Vector(0.0f, 0.0f, 1.0f), 0.0f);
    plane.n = nrm.To3Vector();
    plane.d = (float)d;
    if (CMath::Abs(plane.Dist(x)) >= 9.99999975e-05f)
        return 0;
    const C3Vector proj = plane.Projection(x);
    return CGeoMath::PointInTriangleL(proj, x0, x1, x2);
}
}
namespace NRadEngine {
static unsigned int TestTriangle(C3Vector q, C3Vector p, C3Vector q0, C3Vector q1, C3Vector q2, C3Vector p0, C3Vector p1, C3Vector p2)
{
    if (q0 == p0 && q1 == p1 && q2 == p2) {
        const CPlane plane(p0, p1, p2);
        const double d0 = plane.DistSigned(q);
        const double d1 = plane.DistSigned(p);
        const double den = d0 - d1;
        const double t = CMath::Abs(den) > 2.2204460492503131e-16 ? d0 / den : 1.0;
        if (t >= 0.0 && t < 1.0) {
            if (TriangleCollisionTest(t, q, p, q0, q1, q2, p0, p1, p2))
                return 1;
        }
        return TriangleCollisionTest(1.0, q, p, q0, q1, q2, p0, p1, p2);
    } else {
        SPhSearchParms s(p, p0, p1, p2, q, q0, q1, q2);
        s.TimesOfCoplanarity();
        for (unsigned __int64 i = 0; i < 3 && s.r[i] < 1.0; ++i) {
            if (TriangleCollisionTest(s.r[i], q, p, q0, q1, q2, p0, p1, p2))
                return 1;
        }
        return TriangleCollisionTest(1.0, q, p, q0, q1, q2, p0, p1, p2);
    }
}
}
namespace NRadEngine {
static unsigned int EdgeCollisionTest(double t, C3Vector eq0, C3Vector eq1, C3Vector ep0, C3Vector ep1, C3Vector fq0, C3Vector fq1, C3Vector fp0, C3Vector fp1)
{
    const C3lVector ev0 = C3lVector(ep0) - C3lVector(eq0);
    const C3lVector ev1 = C3lVector(ep1) - C3lVector(eq1);
    const C3lVector fv0 = C3lVector(fp0) - C3lVector(fq0);
    const C3lVector fv1 = C3lVector(fp1) - C3lVector(fq1);
    const C3Vector e0 = (C3lVector(eq0) + ev0 * t).To3Vector();
    const C3Vector e1 = (C3lVector(eq1) + ev1 * t).To3Vector();
    const C3Vector f0 = (C3lVector(fq0) + fv0 * t).To3Vector();
    const C3Vector f1 = (C3lVector(fq1) + fv1 * t).To3Vector();
    const CRay e(e0, e1 - e0);
    const CRay f(f0, f1 - f0);
    const float emag = e.dir.Mag();
    const float fmag = f.dir.Mag();
    if (emag < 2.38418579e-07f || fmag < 2.38418579e-07f)
        return 0;
    C3Vector ep(0.0f);
    C3Vector fp(0.0f);
    float ew;
    float fw;
    CGeoMath::ClosestPointsOnSegments(e0, e1, f0, f1, ep, fp, ew, fw);
    const float dist = (fp - ep).Mag();
    return dist < 9.99999975e-05f;
}
}
namespace NRadEngine {

static unsigned int TestEdge(C3Vector eq0, C3Vector eq1, C3Vector ep0, C3Vector ep1, C3Vector fq0, C3Vector fq1, C3Vector fp0, C3Vector fp1)
{
    SPhSearchParms s(ep0, ep1, fp0, fp1, eq0, eq1, fq0, fq1);
    s.TimesOfCoplanarity();
    for (unsigned __int64 i = 0; i < 3 && s.r[i] < 1.0; ++i) {
        if (EdgeCollisionTest(s.r[i], eq0, eq1, ep0, ep1, fq0, fq1, fp0, fp1))
            return 1;
    }
    return EdgeCollisionTest(1.0, eq0, eq1, ep0, ep1, fq0, fq1, fp0, fp1);
}

unsigned int CPhBody::BodiesIntersect_(const CPhBody &b0, const CPhBody &b1, unsigned short sb, unsigned int edges)
{
    const SPhGeoFull &b0geof = b0.Geo().Full();
    const SPhGeoFull &b1geof = b1.Geo().Full();
    const CTable<CPhParticle> &b0parts = b0.particles;
    const CTable<CPhParticleQ> &b0partqs = b0.particleqs;
    const CStreamTable<CPhEdge> &b0edges = b0geof.edges;
    const CTable<CPhParticle> &b1parts = b1.particles;
    const CTable<CPhParticleQ> &b1partqs = b1.particleqs;
    const CStreamTable<CPhEdge> &b1edges = b1geof.edges;
    const CStreamTable<CPhTriangle> &b1tris = b1geof.triangles;
    C3Vector ponp(false);
    C3Vector nrm(false);
    C3Vector pone(false);
    C3Vector ponf(false);
    float toc;
    float ew;
    float fw;
    __int64 planeside;
    const unsigned int b0warp = b0.Warped();
    const unsigned int b1warp = b1.Warped();
    unsigned __int64 b0e0 = 0;
    unsigned __int64 b0ec = b0geof.bedgesn;
    if (b0.StaticMultibody()) {
        b0e0 = b0.Geo().Full().subbodies[sb].e0;
        b0ec = b0e0 + b0.Geo().Full().subbodies[sb].ec;
    }
    unsigned __int64 b1t0 = 0;
    unsigned __int64 b1tc = b1geof.btrisn;
    unsigned __int64 b1e0 = 0;
    unsigned __int64 b1ec = b1geof.bedgesn;
    if (b1.StaticMultibody()) {
        b1t0 = b1.Geo().Full().subbodies[sb].t0;
        b1tc = b1t0 + b1.Geo().Full().subbodies[sb].tc;
        b1e0 = b1.Geo().Full().subbodies[sb].e0;
        b1ec = b1e0 + b1.Geo().Full().subbodies[sb].ec;
    }
    for (unsigned __int64 i = b0e0; i < b0ec; ++i) {
        const CPhEdge &edge = b0edges[i];
        const C3Vector &eq0 = b0partqs[edge.p0].q;
        const C3Vector &eq1 = b0partqs[edge.p1].q;
        const C3Vector &ep0 = b0parts[edge.p0].p;
        const C3Vector &ep1 = b0parts[edge.p1].p;
        const C3Vector &e0 = b0warp ? eq0 : ep0;
        const C3Vector &e1 = b0warp ? eq1 : ep1;
        for (unsigned __int64 j = b1t0; j < b1tc; ++j) {
            const CPhTriangle &tri = b1tris[j];
            const C3Vector &fq0 = b1partqs[tri.p0].q;
            const C3Vector &fq1 = b1partqs[tri.p1].q;
            const C3Vector &fq2 = b1partqs[tri.p2].q;
            const C3Vector &fp0 = b1parts[tri.p0].p;
            const C3Vector &fp1 = b1parts[tri.p1].p;
            const C3Vector &fp2 = b1parts[tri.p2].p;
            const C3Vector &f0 = b1warp ? fq0 : fp0;
            const C3Vector &f1 = b1warp ? fq1 : fp1;
            const C3Vector &f2 = b1warp ? fq2 : fp2;
            if (CGeoMath::TriangleCollision(e0, e1, 9.99999975e-05f, f0, f1, f2, ponp, nrm, toc, planeside, 1)) {
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "TRIANGLE FAILURE"); } while (0);
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s (%f, %f, %f) (0x%x, 0x%x, 0x%x)", "eq0", eq0.x, eq0.y, eq0.z, *(const unsigned int *)&eq0.x,
                                    *(const unsigned int *)&eq0.y, *(const unsigned int *)&eq0.z); } while (0);
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s (%f, %f, %f) (0x%x, 0x%x, 0x%x)", "eq1", eq1.x, eq1.y, eq1.z, *(const unsigned int *)&eq1.x,
                                    *(const unsigned int *)&eq1.y, *(const unsigned int *)&eq1.z); } while (0);
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s (%f, %f, %f) (0x%x, 0x%x, 0x%x)", "ep0", ep0.x, ep0.y, ep0.z, *(const unsigned int *)&ep0.x,
                                    *(const unsigned int *)&ep0.y, *(const unsigned int *)&ep0.z); } while (0);
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s (%f, %f, %f) (0x%x, 0x%x, 0x%x)", "ep1", ep1.x, ep1.y, ep1.z, *(const unsigned int *)&ep1.x,
                                    *(const unsigned int *)&ep1.y, *(const unsigned int *)&ep1.z); } while (0);
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s (%f, %f, %f) (0x%x, 0x%x, 0x%x)", "fq0", fq0.x, fq0.y, fq0.z, *(const unsigned int *)&fq0.x,
                                    *(const unsigned int *)&fq0.y, *(const unsigned int *)&fq0.z); } while (0);
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s (%f, %f, %f) (0x%x, 0x%x, 0x%x)", "fq1", fq1.x, fq1.y, fq1.z, *(const unsigned int *)&fq1.x,
                                    *(const unsigned int *)&fq1.y, *(const unsigned int *)&fq1.z); } while (0);
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s (%f, %f, %f) (0x%x, 0x%x, 0x%x)", "fq2", fq2.x, fq2.y, fq2.z, *(const unsigned int *)&fq2.x,
                                    *(const unsigned int *)&fq2.y, *(const unsigned int *)&fq2.z); } while (0);
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s (%f, %f, %f) (0x%x, 0x%x, 0x%x)", "fp0", fp0.x, fp0.y, fp0.z, *(const unsigned int *)&fp0.x,
                                    *(const unsigned int *)&fp0.y, *(const unsigned int *)&fp0.z); } while (0);
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s (%f, %f, %f) (0x%x, 0x%x, 0x%x)", "fp1", fp1.x, fp1.y, fp1.z, *(const unsigned int *)&fp1.x,
                                    *(const unsigned int *)&fp1.y, *(const unsigned int *)&fp1.z); } while (0);
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s (%f, %f, %f) (0x%x, 0x%x, 0x%x)", "fp2", fp2.x, fp2.y, fp2.z, *(const unsigned int *)&fp2.x,
                                    *(const unsigned int *)&fp2.y, *(const unsigned int *)&fp2.z); } while (0);
                const CPhNarrowPhase &n = *b0.ItemZone().narrow;
                const unsigned int c0 = HasParTriConstraint(n, b0.Id(), b1.Id(), edge.p0, j);
                const unsigned int c1 = HasParTriConstraint(n, b0.Id(), b1.Id(), edge.p1, j);
                const unsigned int c2 = HasEdgEdgConstraint(n, b0.Id(), b1.Id(), i, tri.e0);
                const unsigned int c3 = HasEdgEdgConstraint(n, b0.Id(), b1.Id(), i, tri.e1);
                const unsigned int c4 = HasEdgEdgConstraint(n, b0.Id(), b1.Id(), i, tri.e2);
                const unsigned int t0_ = TestTriangle(eq0, ep0, fq0, fq1, fq2, fp0, fp1, fp2);
                const unsigned int t1_ = TestTriangle(eq1, ep1, fq0, fq1, fq2, fp0, fp1, fp2);
                const unsigned int t2_ = TestEdge(eq0, eq1, ep0, ep1, fq0, fq1, fp0, fp1);
                const unsigned int t3_ = TestEdge(eq0, eq1, ep0, ep1, fq1, fq2, fp1, fp2);
                const unsigned int t4_ = TestEdge(eq0, eq1, ep0, ep1, fq2, fq0, fp2, fp0);
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "c0 %s - t0 %s", c0 ? "Exists" : "______", t0_ ? "Collides" : "________"); } while (0);
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "c1 %s - t1 %s", c1 ? "Exists" : "______", t1_ ? "Collides" : "________"); } while (0);
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "c2 %s - t2 %s", c2 ? "Exists" : "______", t2_ ? "Collides" : "________"); } while (0);
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "c3 %s - t3 %s", c3 ? "Exists" : "______", t3_ ? "Collides" : "________"); } while (0);
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "c4 %s - t4 %s", c4 ? "Exists" : "______", t4_ ? "Collides" : "________"); } while (0);
                return 1;
            }
        }
        if (edges) {
            for (unsigned __int64 j = b1e0; j < b1ec; ++j) {
                const CPhEdge &edge1 = b1edges[j];
                const C3Vector &fq0 = b1partqs[edge1.p0].q;
                const C3Vector &fq1 = b1partqs[edge1.p1].q;
                const C3Vector &fp0 = b1parts[edge1.p0].p;
                const C3Vector &fp1 = b1parts[edge1.p1].p;
                const C3Vector &f0 = b1warp ? fq0 : fp0;
                const C3Vector &f1 = b1warp ? fq1 : fp1;
                if (CGeoMath::EdgeCollision(e0, e1, f0, f1, pone, ponf, ew, fw, 9.99999975e-05f)) {
                    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "EDGE FAILURE"); } while (0);
                    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s (%f, %f, %f) (0x%x, 0x%x, 0x%x)", "eq0", eq0.x, eq0.y, eq0.z, *(const unsigned int *)&eq0.x,
                                        *(const unsigned int *)&eq0.y, *(const unsigned int *)&eq0.z); } while (0);
                    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s (%f, %f, %f) (0x%x, 0x%x, 0x%x)", "eq1", eq1.x, eq1.y, eq1.z, *(const unsigned int *)&eq1.x,
                                        *(const unsigned int *)&eq1.y, *(const unsigned int *)&eq1.z); } while (0);
                    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s (%f, %f, %f) (0x%x, 0x%x, 0x%x)", "ep0", ep0.x, ep0.y, ep0.z, *(const unsigned int *)&ep0.x,
                                        *(const unsigned int *)&ep0.y, *(const unsigned int *)&ep0.z); } while (0);
                    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s (%f, %f, %f) (0x%x, 0x%x, 0x%x)", "ep1", ep1.x, ep1.y, ep1.z, *(const unsigned int *)&ep1.x,
                                        *(const unsigned int *)&ep1.y, *(const unsigned int *)&ep1.z); } while (0);
                    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s (%f, %f, %f) (0x%x, 0x%x, 0x%x)", "fq0", fq0.x, fq0.y, fq0.z, *(const unsigned int *)&fq0.x,
                                        *(const unsigned int *)&fq0.y, *(const unsigned int *)&fq0.z); } while (0);
                    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s (%f, %f, %f) (0x%x, 0x%x, 0x%x)", "fq1", fq1.x, fq1.y, fq1.z, *(const unsigned int *)&fq1.x,
                                        *(const unsigned int *)&fq1.y, *(const unsigned int *)&fq1.z); } while (0);
                    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s (%f, %f, %f) (0x%x, 0x%x, 0x%x)", "fp0", fp0.x, fp0.y, fp0.z, *(const unsigned int *)&fp0.x,
                                        *(const unsigned int *)&fp0.y, *(const unsigned int *)&fp0.z); } while (0);
                    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%s (%f, %f, %f) (0x%x, 0x%x, 0x%x)", "fp1", fp1.x, fp1.y, fp1.z, *(const unsigned int *)&fp1.x,
                                        *(const unsigned int *)&fp1.y, *(const unsigned int *)&fp1.z); } while (0);
                    return 1;
                }
            }
        }
    }
    return 0;
}
}

namespace NRadEngine {
void CPhBody::VoxelizeBoundsInto(CSparseGrid &grid, const CKDop<3> &tdop, unsigned int fulldop)
{
    RAD_ASSERT(recid != 0xffff);
    RAD_ASSERT(rec.owner == uint16(Id()));
    RAD_ASSERT(recid == 0xffff);
    RAD_ASSERT(grid.Record(rbounds).owner == uint16(Id()));
    if (StaticMultibody()) {
        const SPhGeoFull &geof = Geo().Full();
        const unsigned __int64 nsubs = geof.subbodies.Used();
        if (rbounds == 0xffff) {
            for (unsigned __int64 i = 0; i < nsubs; ++i)
                rbounds = grid.CreateRecord((unsigned short)(unsigned int)Id(), (unsigned short)i, rbounds);
        }
        grid.DeleteTokensOf(rbounds);
        unsigned short recid = rbounds;
        for (unsigned __int64 i = 0; i < nsubs; ++i) {
            const CVxRecord &rec = grid.Record(recid);
            if (fulldop)
                grid.Voxelize(StaticMultibodyHull_(rec.feature), recid);
            else
                grid.Voxelize(StaticMultibodyHull_(rec.feature).Bounds(), recid);
            recid = rec.next;
        }
    } else {
        if (rbounds == 0xffff)
            rbounds = grid.CreateRecord((unsigned short)(unsigned int)Id(), 0xffff, 0xffff);
        grid.DeleteTokensOf(rbounds);
        if (fulldop)
            grid.Voxelize(tdop, rbounds);
        else
            grid.Voxelize(tdop.Bounds(), rbounds);
    }
}
}

namespace NRadEngine {
void CPhBody::VoxelizeBounds()
{
    if (EffectBody())
        VoxelizeBoundsInto(ItemZone().grids.BoundsEffect(), 0);
    else if (StaticMode())
        VoxelizeBoundsInto(ItemZone().grids.BoundsStatic(), 1);
    else if (Asleep())
        VoxelizeBoundsInto(ItemZone().grids.BoundsSleeping(), 1);
    else
        VoxelizeBoundsInto(ItemZone().grids.BoundsDynamic(), 1);
}
}

namespace NRadEngine {
void CPhBody::ResetVoxelizedBounds()
{
    if (EffectBody())
        ResetVoxelizedBounds(ItemZone().grids.BoundsEffect());
    else if (StaticMode())
        ResetVoxelizedBounds(ItemZone().grids.BoundsStatic());
    else if (Asleep())
        ResetVoxelizedBounds(ItemZone().grids.BoundsSleeping());
    else
        ResetVoxelizedBounds(ItemZone().grids.BoundsDynamic());
}
}

namespace NRadEngine {
unsigned int CPhBody::VoxelizeBoundsHeartbeat(unsigned __int64 stepidx)
{
    if (!StaticMultibody()) {
        VoxelizeBounds();
        return 0;
    }
    CSparseGrid &grid = ItemZone().grids.BoundsStatic();
    const SPhGeoFull &geof = Geo().Full();
    const unsigned __int64 nsubs = geof.subbodies.Used();
    if (stepidx >= nsubs)
        return 0;
    if (stepidx == 0) {
        if (rbounds == 0xffff) {
            for (unsigned __int64 i = 0; i < nsubs; ++i)
                rbounds = grid.CreateRecord((unsigned short)(unsigned int)Id(), (unsigned short)i, rbounds);
        }
        grid.DeleteTokensOf(rbounds);
    }
    unsigned short recid = rbounds;
    for (unsigned __int64 i = 0; i < stepidx; ++i)
        recid = grid.Record(recid).next;
    const CVxRecord &rec = grid.Record(recid);
    grid.Voxelize(StaticMultibodyHull_(rec.feature), recid);
    return stepidx + 1 < nsubs;
}
}

namespace NRadEngine {
void CPhBody::ComputeTriDOP(unsigned __int64 i, unsigned int tag)
{
    SPhTriTaggedDOP tagged = ttridops[i];
    const CPhTriangle &tri = Geo().Full().triangles[i];
    const C3Vector &p0 = particles[tri.p0].p;
    const C3Vector &p1 = particles[tri.p1].p;
    const C3Vector &p2 = particles[tri.p2].p;
    const C3Vector &p0q = particleqs[tri.p0].q;
    const C3Vector &p1q = particleqs[tri.p1].q;
    const C3Vector &p2q = particleqs[tri.p2].q;
    C3Vector pp0 = p0;
    C3Vector pp1 = p1;
    C3Vector pp2 = p2;
    if (Warped() && DynamicMode()) {
        float timeratio_ = ItemZone().TimeRatioInv();
        pp0 = CMath::Lerp(timeratio_, p0q, p0);
        pp1 = CMath::Lerp(timeratio_, p1q, p1);
        pp2 = CMath::Lerp(timeratio_, p2q, p2);
    }
    tagged.dop = CKDop<3>(pp0);
    tagged.dop.Unite(pp1);
    tagged.dop.Unite(pp2);
    if ((tag & 0x80000000) && DynamicMode()) {
        tagged.dop.Unite(p0q);
        tagged.dop.Unite(p1q);
        tagged.dop.Unite(p2q);
        tagged.f.c = (p0q + p1q + p2q) * 0.333330005f;
        tagged.t.c = (pp0 + pp1 + pp2) * 0.333330005f;
        float d0 = (p0q - tagged.f.c).SquaredMag();
        float d1 = (p1q - tagged.f.c).SquaredMag();
        float d2 = (p2q - tagged.f.c).SquaredMag();
        tagged.f.r = CMath::Sqrt(CMath::Max(d0, d1, d2));
        d0 = (pp0 - tagged.t.c).SquaredMag();
        d1 = (pp1 - tagged.t.c).SquaredMag();
        d2 = (pp2 - tagged.t.c).SquaredMag();
        tagged.t.r = CMath::Sqrt(CMath::Max(d0, d1, d2));
    }
    tagged.dop.Stretch(9.99999975e-05f);
    tagged.tag = StaticMode() ? stag_ : tag;
    ttridops[i] = tagged;
}
}

namespace NRadEngine {
void CPhBody::ComputeParDOP(unsigned __int64 i, unsigned int tag)
{
    SPhFeaTaggedDOP &tagged = tpardops[i];
    const C3Vector &parp = particles[i].p;
    const C3Vector &parq = particleqs[i].q;
    C3Vector pp = parp;
    if (Warped() && DynamicMode()) {
        const float timeratio_ = ItemZone().TimeRatioInv();
        pp = CMath::Lerp(timeratio_, parq, parp);
    }
    tagged.dop = CKDop<3>(pp);
    if ((tag & 0x80000000) && DynamicMode())
        tagged.dop.Unite(parq);
    tagged.dop.Stretch(0.0001f);
    tagged.tag = StaticMode() ? stag_ : tag;
}
}

namespace NRadEngine {
void CPhBody::ComputeEdgDOP(unsigned __int64 i, unsigned int tag)
{
    SPhFeaTaggedDOP &tagged = tedgdops[i];
    const CPhEdge &edge = Geo().Full().edges.mem.ptr[i];
    const C3Vector &p0p = particles[edge.p0].p;
    const C3Vector &p1p = particles[edge.p1].p;
    const C3Vector &p0q = particleqs[edge.p0].q;
    const C3Vector &p1q = particleqs[edge.p1].q;
    C3Vector pp0 = p0p;
    C3Vector pp1 = p1p;
    if (Warped() && DynamicMode()) {
        const float ratio = ItemZone().TimeRatioInv();
        pp0 = CMath::Lerp(ratio, p0q, p0p);
        pp1 = CMath::Lerp(ratio, p1q, p1p);
    }
    tagged.dop = CKDop<3>(pp0);
    tagged.dop.Unite(pp1);
    if ((tag & 0x80000000) && DynamicMode()) {
        tagged.dop.Unite(p0q);
        tagged.dop.Unite(p1q);
    }
    tagged.dop.Stretch(1e-4f);
    tagged.tag = StaticMode() ? stag_ : tag;
}
}
namespace NRadEngine {
inline void SPhUpdateTriTask::Main()
{
    if (body->StaticMultibody()) {
        const SPhSubBody &sb = body->Geo().Full().subbodies.mem.ptr[gridn];
        from = sb.t0;
        count = sb.tc;
    }
    body->UpdateGridsData(gridn, from, count, tag, zoffset);
}
}

namespace NRadEngine {
void CPhBody::UpdateGridsData(unsigned __int64 gridn, unsigned __int64 from, unsigned __int64 count, unsigned int tag, const C3Vector &zoffset)
{
    CSparseGrid &grid = *fgrids[gridn];
    const unsigned short owner = (unsigned short)(unsigned int)Id();
    for (unsigned __int64 i = from, to = from + count; i < to; ++i) {
        grid.Voxelize(TriDOP(i, tag), owner, (unsigned short)i);
        const CPhTriangle &tri = Geo().Full().triangles.mem.ptr[i];
        CPhTriangleX &trix = trixt[i];
        trix.t0 = particles[tri.p0].p - zoffset;
        trix.t1 = particles[tri.p1].p - zoffset;
        trix.t2 = particles[tri.p2].p - zoffset;
        CGeoMath::ExpandTriangle(trix.t0, trix.t1, trix.t2, 8.99999926e-05f);
    }
}
}

namespace NRadEngine {
void CPhBody::UpdateGridsData(unsigned int tag)
{
    if (EffectBody() && !HitDetectionBody())
        return;
    CPhZone &zone = ItemZone();
    const unsigned __int64 threadsafe = zone.Allocator()->ThreadSafe();
    zone.Allocator()->SetThreadSafe(1);
    WipeGrids();
    unsigned __int64 ngrids, tpergrid, leftover;
    TrianglesPerGrid(ngrids, tpergrid, leftover);
    stag_ = zone.STag_();
    SPhUpdateTriTask tritask = { this, 0, 0, tpergrid, tag, zone.translated };
    gridsgroup_ = TTaskGroup(0);
    for (unsigned __int64 i = 0; i < ngrids; ++i) {
        tritask.gridn = i;
        tritask.from = tpergrid * i;
        PhRunTask(tritask, &gridsgroup_, "ph|body|update_grids", (ETaskPriority)1);
    }
    if (leftover || StaticMultibody()) {
        tritask.gridn = ngrids;
        tritask.from = tpergrid * ngrids;
        tritask.count = leftover;
        tritask.Main();
    }
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&gridsgroup_, eTaskGroupSyncGroupOnly, "[CPhBody::UpdateGridsData]");
    gridsgroup_ = TTaskGroup(0);
    zone.Allocator()->SetThreadSafe((unsigned int)threadsafe);
    if (StaticMode()) {
        for (unsigned __int64 i = 0; i < fgrids.Used(); ++i)
            fgrids[i]->Optimize();
    }
    fgready = 1;
}
}

namespace NRadEngine {
void CPhBody::PrepareGrids()
{
    ResetGrids();
    const unsigned __int64 nparts = particles.Used();
    const unsigned __int64 pgrids = (nparts + 199) / 200;
    RAD_ASSERT(pgrids * 200 >= nparts);
    const unsigned __int64 ntris = Geo().HasFull() ? Geo().Full().btrisn : 0;
    const unsigned __int64 tgrids = (ntris + 199) / 200;
    RAD_ASSERT(tgrids * 200 >= ntris);
    const unsigned __int64 count = StaticMultibody() ? Geo().Full().subbodies.Used() : CMath::Max<unsigned __int64>(pgrids, tgrids);
    RAD_ASSERT(count);
    fgrids.Reset(count, 0);
    CPhZone &zone = ItemZone();
    const float cellsize = zone.featcs;
    RAD_ASSERT(cellsize > 3.81469727e-06f);
    CAllocator *mspace = ItemZone().mspace;
    RAD_ASSERT(mspace);
    if (StaticMultibody()) {
        for (unsigned __int64 i = 0; i < count; ++i) {
            const SPhSubBody &sb = Geo().Full().subbodies[i];
            const C3Vector cells = sb.dop.Bounds().Diagonal() * (1.0f / cellsize);
            const float ncells = CMath::Ceil(cells.x) * CMath::Ceil(cells.y) * CMath::Ceil(cells.z);
            const unsigned __int64 cell2pow = CMath::Clamp(CMath::NextPowerOf2((unsigned __int64)ncells) + 1, 4, 16);
            fgrids[i] = RAD_NEW_IN_(*mspace, CSparseGrid)(cellsize, 0, cell2pow);
            fgrids[i]->SetGridOffset(zone.ContentsTranslation());
        }
    } else {
        const C3Vector cells = Geo().DOP().Bounds().Diagonal() * (1.0f / cellsize);
        const float ncells = CMath::Ceil(cells.x) * CMath::Ceil(cells.y) * CMath::Ceil(cells.z);
        const unsigned __int64 cell2pow = CMath::Clamp(CMath::NextPowerOf2((unsigned __int64)ncells) + 1, 4, 16);
        for (unsigned __int64 i = 0; i < count; ++i) {
            fgrids[i] = RAD_NEW_IN_(*mspace, CSparseGrid)(cellsize, 0, cell2pow);
            fgrids[i]->SetGridOffset(zone.ContentsTranslation());
        }
    }
}
}

namespace NRadEngine {
void CPhBody::ResetGrids()
{
    CAllocator *allocator = ItemZone().Allocator();
    for (unsigned __int64 i = 0; i < fgrids.Used(); ++i)
        RAD_DELETE_IN_(*allocator, fgrids[i]);
    fgrids.RemoveAll();
}
}

namespace NRadEngine {
void CPhBody::SwitchToSphereEffect() {
    if (!Geo().HasFull() || !Geo().HasSphere())
        return;
    CPhZone &zone = ItemZone();
    const C3Vector ttlvel = Velocity();
    const C3Vector anvel = AngularVelocity();
    const SPhGeoFull &geof = Geo().Full();
    const SPhGeoSphere &geos = Geo().Sphere();
    Geo_().SetSphereMode();
    PrepareFixedTables();
    ResetExpandingTables();
#ifdef LEQ_ANDROID
    ::NLeq::ZeroPages(itmem, itmemsize);  // up to 200 MB for a level: 90 ms in one frame, and most of it is never used
#else
    CMemory::Fill(itmem, 0, itmemsize);
#endif
    comp += (geos.com - geof.com) * orient;
    const unsigned __int64 count = geos.particles.Used();
    for (unsigned __int64 i = 0; i < count; ++i)
        particles[i].p = geos.poffsetp[i] * orient + comp;
    UpdateCachedMassProperties(1, 1, 1);
    comv = comvq = 0.0f;
    compartq = compartp = comq = comp;
    skel.Reset();
    const CStreamTable<C3Vector> &defoffsets = Geo().Sphere().poffsetp;
    CMemory::Copy(&offsets[0], &defoffsets[0], offsets.Used() * sizeof(C3Vector));
    DestroyInternalConstraints();
    UpdateCachedOrientation();
    EffectSphereUpdateDFTransform();
    qdop = pdop = dop = EffectSphereHull_();
    seqf_ = seqt_ = CVxAddress();
    sefcnd_.Reset(0, 0x40);
    sphcands_.Reset(0);
    gsfield_.Reset(0);
    SetVelocity(ttlvel, 0);
    SetAngularVelocity(anvel);
    if (zone.hlbody_.Id() == Id())
        zone.hlbody_.Reset();
}
}

namespace NRadEngine {
void CPhBody::AirToParticle(unsigned __int64 i, CPhZone &zone, C3Vector wind, const CPlane &waterp)
{
    const SPhGeoSphere &geos = Geo().Sphere();
    C3Vector &vel = pvelvects[i];
    C3Vector nrm = geos.pnormals[i] * orient;
    const float dist = waterp.d == -INFINITY ? INFINITY : waterp.DistSigned(particles[i].p);
    const CPhAtmosphere &atmos = Atmosphere();
    float density;
    if (dist < -geos.sphradius) {
        wind = C3Vector(0.0f);
        density = atmos.WaterDensity();
    } else if (dist > geos.sphradius) {
        density = atmos.Density();
    } else {
        float above;
        CMath::Unlerp<float, float>(dist, -geos.sphradius, geos.sphradius, above);
        density = CMath::Lerp(above, atmos.WaterDensity(), atmos.Density());
        wind *= above;
    }
    const C3Vector rvel = wind - vel;
    const C3Vector drag = rvel * AirResistance() * density;
    const float force = CMath::Abs(geos.sphradius * geos.sphradius * 3.14159274f * C3Vector::Dot(drag, nrm));
    if (force < 0.001f)
        return;
    if (C3Vector::Dot(nrm, rvel) > 0.0f)
        nrm *= -1.0f;
    const float imwnd = 1.0f / force;
    const float impar = (zone.opts1.unitmass ? 1.0f : InverseMass()) * (float)particles.Used();
    const float sw = imwnd + impar;
    float rvdotn, tvlen;
    C3Vector tvel(false);
    Tangential(rvel, nrm, rvdotn, tvel, tvlen);
    const float df = rvdotn / sw;
    const float fs = zone.FrictionDisabled() ? 0.0f : -rvdotn * AirFriction();
    const float ss = CMath::Min(fs, tvlen) / sw;
    vel += (df * nrm + ss * tvel) * impar;
}
}

namespace NRadEngine {
void CPhBody::AirToTriangle_(CPhZone &zone, const CPhTriangle &tri, const C3Vector &wind, float density, const C3Vector &bary, float area)
{
    const C3Vector &p0 = particles[tri.p0].p;
    const C3Vector &p1 = particles[tri.p1].p;
    const C3Vector &p2 = particles[tri.p2].p;
    const C3Vector &v0 = pvelvects[tri.p0];
    const C3Vector &v1 = pvelvects[tri.p1];
    const C3Vector &v2 = pvelvects[tri.p2];
    const C3Vector rvel = wind - (v0 * bary.x + v1 * bary.y + v2 * bary.z);
    const C3Vector drag = rvel * AirResistance() * 0.5f * area * density;
    const float force = CMath::Abs(C3Vector::Triple(p1 - p0, p2 - p0, drag));
    if (force < 0.001f)
        return;
    C3Vector nrm = C3Vector::Cross(p1 - p0, p2 - p0).Normalized();
    if (C3Vector::Dot(nrm, rvel) > 0.0f)
        nrm *= -1.0f;
    const float imwnd = 1.0f / force;
    const float impar = (zone.opts1.unitmass ? 1.0f : InverseMass()) * (float)particles.Used();
    const float imtri = impar * bary.SquaredMag();
    const float sw = imwnd + imtri;
    float rvdotn, tvlen;
    C3Vector tvel(false);
    Tangential(rvel, nrm, rvdotn, tvel, tvlen);
    const float df = rvdotn / sw;
    const float fs = zone.FrictionDisabled() ? 0.0f : -rvdotn * AirFriction();
    const float ss = CMath::Min(fs, tvlen) / sw;
    const C3Vector fimp = ss * tvel;
    const C3Vector imp = (df * nrm + fimp) * imtri;
    Accumulate(imp * bary.x, tri.p0);
    Accumulate(imp * bary.y, tri.p1);
    Accumulate(imp * bary.z, tri.p2);
}
}

namespace NRadEngine {
void CPhBody::AirToTriangle(unsigned __int64 i, CPhZone &zone, const C3Vector &wind, const CPlane &waterp)
{
    const float oneoverthree = 1.0f / 3.0f;
    const C3Vector oneoverthreev(oneoverthree);
    const CPhTriangle &tri = Geo().Full().triangles[i];
    const C3Vector &p0 = particles[tri.p0].p;
    const C3Vector &p1 = particles[tri.p1].p;
    const C3Vector &p2 = particles[tri.p2].p;
    C3Vector barw(false);
    C3Vector bara(false);
    const float under = ProportionOfTriangleUnderwater(p0, p1, p2, waterp, barw, bara);
    const CPhAtmosphere &atmos = Atmosphere();
    if (under == 0.0f) {
        AirToTriangle_(zone, tri, wind, atmos.Density(), oneoverthreev, 1.0f);
    } else if (under == 1.0f) {
        AirToTriangle_(zone, tri, 0.0f, atmos.WaterDensity(), oneoverthreev, 1.0f);
    } else {
        AirToTriangle_(zone, tri, wind, atmos.Density(), bara, 1.0f - under);
        AirToTriangle_(zone, tri, 0.0f, atmos.WaterDensity(), barw, under);
    }
}
}

namespace NRadEngine {
inline void SPhAirParticlesTask::Main()
{
    for (unsigned __int64 i = from, to = from + count; i < to; ++i)
        body->AirToParticle(i, *zone, wind, waterp);
}
void CPhBody::AirToParticles(const C3Vector &wind, const CPlane &waterp)
{
    const unsigned __int64 pertask = 32;
    CPhZone &zone = ItemZone();
    SPhAirParticlesTask airttask = { this, 0, pertask, &zone, wind, waterp };
    const unsigned __int64 used = particles.Used();
    const unsigned __int64 tasks = used / pertask;
    const unsigned __int64 leftover = used - tasks * pertask;
    for (unsigned __int64 i = 0; i < tasks; ++i) {
        airttask.from = i * pertask;
        airttask.Main();
    }
    if (leftover) {
        airttask.from = tasks * pertask;
        airttask.count = leftover;
        airttask.Main();
    }
}
}

namespace NRadEngine {
void SPhAirTrianglesTask::Main()
{
    for (unsigned __int64 i = from, to = from + count; i < to; ++i)
        body->AirToTriangle(i, *zone, wind, waterp);
}
}

namespace NRadEngine {
void CPhBody::AirToTriangles(const C3Vector &wind, const CPlane &waterp) {
    const unsigned __int64 grain = 256;
    CPhZone &zone = ItemZone();
    SPhAirTrianglesTask task = { this, 0, grain, &zone, wind, waterp };
    const unsigned __int64 count = Geo().Full().triangles.Used();
    const unsigned __int64 tasks = count / grain;
    const unsigned __int64 rest = count - tasks * grain;
    for (unsigned __int64 i = 0; i < tasks; ++i) {
        task.from = i * grain;
        task.Main();
    }
    if (rest) {
        task.from = tasks * grain;
        task.count = rest;
        task.Main();
    }
}
}

namespace NRadEngine {
void CPhBody::ApplyAirEffects()
{
    const CPhAtmosphere &atmos = Atmosphere();
    const C3Vector wind = atmos.Wind();
    const CPlane waterp = atmos.MakeWaterPlane(neta_);
    if (PackedSphereEffect()) {
        AirToParticles(wind, waterp);
    } else {
        AirToTriangles(wind, waterp);
        FinalizeConstraintsAccumulatorsIntoVelocity();
    }
}
}

namespace NRadEngine {
CPhAtmosphere &CPhBody::Atmosphere() const
{
    CPhScript *script = atmref.ResolveScript();
    if (script && script->CanSetAtmosphere())
        return script->Atmosphere();
    return ItemZone().atmos;
}
}

namespace NRadEngine {
inline void SPhMomentaTask::Main() { body->MomentaTransfersRange(this); }
}

namespace NRadEngine {
void CPhBody::MomentaTransfersRange(SPhMomentaTask *task)
{
    CPhZone &zone = ItemZone();
    CPhScript *script = scriptref.ResolveScript();
    const C3Vector scrdelta = script ? script->ShakerDelta() : C3Vector(0.0f);
    C34Matrix trsdelta = zone.trsdelta;
    if (script)
        trsdelta = script->ShakerFrameDelta() * trsdelta;
    if (HasInertiaFreeMotion())
        trsdelta = C34Matrix(inertiafreemotion) * trsdelta;
    if (trsdelta == C34Matrix() && scrdelta == C3Vector(0.0f))
        return;
    Touch();
    for (unsigned __int64 i = task->from, to = task->from + task->count; i < to; ++i) {
        C3Vector delta = scrdelta;
        if (zone.opts1.hasgoaltrs || HasInertiaFreeMotion()) {
            const C3Vector &p = particles[i].p;
            delta += p * trsdelta - p;
        }
        delta *= data.kmomentum;
        pvelcorrs[i] += delta * zone.dynelapseds_;
    }
}
}

namespace NRadEngine {
void CPhBody::MomentaTransfers()
{
    if (HasInertiaFreeMotion() && inertiafreemotion.R().w < 0.0f)
        inertiafreemotion.R() = CQuaternion(-inertiafreemotion.R());
    {
        const unsigned __int64 pertask = 32;
        SPhMomentaTask zofrtask = { this, 0, pertask };
        const unsigned __int64 tasks = particles.Used() / pertask;
        const unsigned __int64 leftover = particles.Used() - tasks * pertask;
        for (unsigned __int64 i = 0; i < tasks; ++i) {
            zofrtask.from = i * pertask;
            PhRunTask(zofrtask, &group_, "ph|body|zone_frame", (ETaskPriority)1);
        }
        if (leftover) {
            zofrtask.from = tasks * pertask;
            zofrtask.count = leftover;
            MomentaTransfersRange(&zofrtask);
        }
    }
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&group_, eTaskGroupSyncGroupOnly, "[CPhBody::MomentaTransfers]");
}
}

namespace NRadEngine {
void CPhBody::SetDynamicMode_() {
    if (!DynamicMode()) {
        ResetVoxelizedBounds();
        data.Touch();
        data.flags0.Clear(4);
        RestoreMass();
        ResetHysteresis(1);
        ClearAllFeatureDOPs();
        VoxelizeBounds();
        UpdateClass(0);
    }
}
}

namespace NRadEngine {
void CPhBody::SetStaticMode_() {
    BeAwake_(1, 1);
    if (!data.flags0.True(4)) {
        ResetVoxelizedBounds();
        data.flags0.Set(0x1000004);
        SetInfiniteMass();
        ClearAllFeatureDOPs();
        UpdateGridsData(0xffffffff);
        VoxelizeBounds();
        UpdateClass(0);
    }
}
}

namespace NRadEngine {
void CPhBody::SetEffectBody_()
{
    if (EffectBody())
        return;
    ResetVoxelizedBounds();
    ResetGrids();
    RestoreMass();
    ResetMotion();
    sleep = sleepready = 0;
    data.Touch();
    data.flags0.Clear(4);
    data.flags0.Set(8);
    if (PackedSphereEffect())
        SwitchToSphereEffect();
    PrepareGrids();
    VoxelizeBounds();
    UpdateClass(0);
}
}

namespace NRadEngine {
void CPhBody::BeAwake_(unsigned int restart, unsigned int contacts)
{
    if (!Active())
        return;
    if (DynamicMode() && !EffectBody()) {
        const unsigned int asleep = Asleep();
        if (asleep)
            ResetVoxelizedBounds();
        sleep = 0;
        if (restart)
            sleepready = 0;
        if (asleep)
            VoxelizeBounds();
        if (contacts)
            WakeUpContacts();
        CPhCompound *parent = Compound();
        if (parent && parent->Asleep()) {
            if (restart)
                parent->WakeUp();
            else
                parent->WakeUp_();
        }
        if (asleep) {
            CPhZone &zone = ItemZone();
            if (zone.IsLocked())
                zone.AddToClassifiedTable(*this, EarlyFailure() ? zone.earl : zone.actv);
        }
    } else if (EffectBody() && !HitDetectionBody() && !HasMotion()) {
        seqf_ = seqt_ = CVxAddress();
        motionready = MotionDelay() - 1;
        CPhZone &zone = ItemZone();
        if (zone.IsLocked())
            ItemZone().AddToClassifiedTable(*this, PackedSphereEffect() ? zone.effr : zone.effs);
    }
}
}

namespace NRadEngine {
void CPhBody::ResetFixedTables()
{
    if (!itmem)
        return;
    ItemZone().Allocator()->Free(itmem);
    itmem = 0;
    itmemsize = 0;
    if (origqs_) {
        particleqs.Attach_(origqs_);
        origqs_ = 0;
    }
    trilocks.Detach();
    ttridops.Detach();
    tpardops.Detach();
    tedgdops.Detach();
    ttridoplocks.Detach();
    skinparts.Detach();
    skinattrs.Detach();
}
}

namespace NRadEngine {
void CPhBody::ResetExpandingTables()
{
    conbods.Reset();
    extcons.Reset();
    consevts.Reset();
    locmodeidx.Reset();
    attachhosts.Reset();
}
}

namespace NRadEngine {
template <class T> void Attach_(char *mem, unsigned __int64 &offset, CTable<T> &table, unsigned __int64 count)
{
    table.SetExternalFixed(mem + offset, count);
    table.SetUsed(count, 0);
    offset += count * table.EntrySize();
}
void CPhBody::PrepareFixedTables()
{
    ResetFixedTables();
    const SPhGeoFull *geof = Geo().HasFull() ? &Geo().Full() : 0;
    const CStreamTable<CPhParticle> &defp = Geo().Particles();
    const unsigned __int64 pcount = defp.Used();
    itmemsize = 0;
    if (geof) {
        itmemsize += geof->btrisn * (ttridops.EntrySize() + trilocks.EntrySize() + ttridoplocks.EntrySize()) + geof->bpartsn * tpardops.EntrySize()
                     + geof->bedgesn * tedgdops.EntrySize();
    }
    if (IsSkinned())
        itmemsize += pcount * (skinparts.EntrySize() + skinattrs.EntrySize());
    CAllocator *alloc = ItemZone().Allocator();
    itmem = (char *)alloc->Alloc(itmemsize);
#ifdef LEQ_ANDROID
    ::NLeq::ZeroPages(itmem, itmemsize);  // up to 200 MB for a level: 90 ms in one frame, and most of it is never used
#else
    CMemory::Fill(itmem, 0, itmemsize);
#endif
    unsigned __int64 offset = 0;
    if (geof) {
        Attach_(itmem, offset, trilocks, geof->btrisn);
        Attach_(itmem, offset, ttridops, geof->btrisn);
        Attach_(itmem, offset, tpardops, geof->bpartsn);
        Attach_(itmem, offset, tedgdops, geof->bedgesn);
        Attach_(itmem, offset, ttridoplocks, geof->btrisn);
    }
    if (IsSkinned()) {
        Attach_(itmem, offset, skinparts, pcount);
        Attach_(itmem, offset, skinattrs, pcount);
    }
}
}

namespace NRadEngine {
void CPhBody::SetupBeforeSync(const SPhBodyData *rdata)
{
    settingup_ = 1;
    if (rdata) {
        Reset();
        data.CloneFrom(*rdata);
    }
    CPhZone &zone = ItemZone();
    const SPhGeoFull *geof = Geo().HasFull() ? &Geo().Full() : 0;
    if (PackedSphereEffect())
        return;
    if (data.flags1.True(1))
        ctedge = zone.CreateDistanceConstraints();
    if (data.flags1.True(2))
        ctopposite = zone.CreateDistanceConstraints();
    if (data.flags1.True(8) && Geo().IsClosed())
        ctpressure = zone.CreatePressureConstraints();
    if (data.flags1.True(0x10))
        ctshapematch = zone.CreateShapeConstraints();
    if (data.flags1.True(0x20))
        ctbend = zone.CreateShapeConstraints();
    if (data.flags1.True(0x80))
        ctfem = zone.CreateShapeConstraints();
    if (data.flags1.True(0x100))
        ctfemplus = zone.CreateShapeConstraints();
    for (unsigned __int64 i = 0; i < geof->clusters.Used(); ++i) {
        if (geof->clusters.mem.ptr[i].flags.True(2)) {
            ctclusters = zone.CreateShapeConstraints();
            break;
        }
    }
}
}

namespace NRadEngine {
void CPhBody::SetupAsync(const SPhBodyData *rdata, const SPhBodyInstData &inst, unsigned int forcestatic_)
{
    CPhZone &zone = ItemZone();
    const unsigned int warped = Warped();
    forcestatic = forcestatic_;
    transform = inst.transform;
    orient = transform.R();
    goalorient = transform.R();
    goalscale = transform.S();
    ctstrength = 1.0f;
    attachctk = 1.0f;
    xfric = 1.0f;
    sfric = data.sfric;
    dfric = data.dfric;
    ffric = data.ffric;
    dmass_ = data.mass;
    dimass_ = data.imass;
    inviters_ = 1.0f / (float)data.iters;
    const CStreamTable<CPhParticle> &defp = Geo().Particles();
    const unsigned __int64 pcount = defp.Used();
    unsigned __int64 fixedmemsize = pcount * (particles.EntrySize() + particleqs.EntrySize());
    unsigned __int64 tcount = 0;
    if (Geo().HasFull()) {
        tcount = Geo().Full().triangles.Used();
        fixedmemsize += tcount * trixt.EntrySize();
    }
    const SPhGeoFull *geof = Geo().HasFull() ? &Geo().Full() : 0;
    const unsigned int ismb = geof && geof->subbodies.Used();
    if (!ismb)
        fixedmemsize += pcount * (offsets.EntrySize() + pvelvects.EntrySize() + predvelvects.EntrySize() + prevvelvects.EntrySize() + pvelcorrs.EntrySize() + pclextras.EntrySize());
    itfixedmem.Resize(fixedmemsize, 0);
    itfixedmem.Zero();
    char *fixedmem = itfixedmem.GetString();
    unsigned __int64 offset = 0;
    Attach_(fixedmem, offset, particles, pcount);
    Attach_(fixedmem, offset, particleqs, pcount);
    if (tcount > 0)
        Attach_(fixedmem, offset, trixt, tcount);
    if (!ismb) {
        Attach_(fixedmem, offset, offsets, pcount);
        Attach_(fixedmem, offset, pvelvects, pcount);
        Attach_(fixedmem, offset, predvelvects, pcount);
        Attach_(fixedmem, offset, prevvelvects, pcount);
        Attach_(fixedmem, offset, pvelcorrs, pcount);
        Attach_(fixedmem, offset, pclextras, pcount);
    }
    const C44Matrix xform(transform);
    for (unsigned __int64 i = 0; i < pcount; ++i) {
        CPhParticle &p = particles[i];
        p.p = defp[i].p * xform;
        particleqs[i].q = p.p;
    }
    if (StaticMode())
        SetInfiniteMass();
    if (!forcestatic)
        PrepareFixedTables();
    if (!StaticMultibody()) {
        const CStreamTable<C3Vector> &poffsetp = Geo().ParticleOffsets();
        CMemory::Copy(&offsets[0], &poffsetp[0], offsets.UsedSize());
    }
    if (!StaticMultibody()) {
        settingup_ = 1;
        const unsigned int wasstatic = forcestatic || data.flags0.True(4);
        const unsigned int f12 = data.flags0.True(0x1000);
        data.flags0.Clear(0x1004);
        UpdateCachedMassProperties(1, 1, 1);
        comq = comp;
        compartq = compartp;
        qorient = orient;
        UpdateCachedWorldTransform();
        qgeotoworld = geotoworld;
        if (inst.velocity != C3Vector(0.0f))
            SetVelocity(inst.velocity, 0);
        if (inst.angularvelocity != 0.0f)
            SetAngularVelocity(inst.axis * inst.angularvelocity);
        if (!PackedSphereEffect()) {
            if (data.flags1.True(1)) {
                CPhDistanceConstraints &cons = zone.DistanceConstraints(ctedge);
                cons.SetupEdges(Target(), data.DistMode());
                cons.SetStrength(data.kextrigid);
            }
            if (data.flags1.True(2)) {
                CPhDistanceConstraints &cons = zone.DistanceConstraints(ctopposite);
                cons.SetupEdges(Target(), data.DistMode());
                cons.SetStrength(data.kintrigid);
            }
            if (data.flags1.True(8) && Geo().IsClosed()) {
                CPhPressureConstraints &cons = zone.PressureConstraints(ctpressure);
                cons.SetupFullBody(Target());
                SetPressure(data.pressvol);
                SetPressureConvergence(data.presscvg);
                cons.SetStrength(data.kpressure);
            }
            if (data.flags1.True(0x10)) {
                CPhShapeConstraints &cons = zone.ShapeConstraints(ctshapematch);
                cons.SetupFullBody(Target());
                cons.SetStrength(data.kshape);
            }
            if (data.flags1.True(0x20)) {
                CPhShapeConstraints &cons = zone.ShapeConstraints(ctbend);
                cons.SetupParticles(Target());
                cons.SetStrength(data.kbend);
            }
            if (data.flags1.True(0x80)) {
                CPhShapeConstraints &cons = zone.ShapeConstraints(ctfem);
                cons.SetupFEM(0, Target());
                cons.SetStrength(data.kfem);
            }
            if (data.flags1.True(0x100)) {
                CPhShapeConstraints &cons = zone.ShapeConstraints(ctfemplus);
                cons.SetupFEM(1, Target());
                cons.SetStrength(data.kfem);
            }
            if (ctclusters.id != -1)
                zone.ShapeConstraints(ctclusters).SetupClusters(Target());
        } else
            goalscale = 1.0f;
        settingup_ = 0;
        data.flags0.SetTo(0x1000, f12);
        if (!EffectBody())
            data.flags0.SetTo(4, wasstatic);
    }
    if (StaticMode())
        SetInfiniteMass();
    else if (StartsAsleep()) {
        if (!EffectBody())
            sleep = zone.ZoneClock();
        else
            motionready = MotionDelay() + 1;
    }
    if (!StaticMultibody())
        UpdateCachedOrientation();
    PrepareGrids();
    ClearAllFeatureDOPs();
    data.ClearTouched();
    if (warped && DynamicMode()) {
        for (unsigned __int64 i = 0; i < particles.Used(); ++i)
            particleqs[i].q = comp;
    } else
        data.flags0.Clear(0x2000000);
    if (PackedSphereEffect())
        EffectSphereUpdateDFTransform();
}
}

namespace NRadEngine {
void CPhBody::SetupAfterSync(unsigned int update)
{
    CPhZone &zone = ItemZone();
    CPhItem::SetLocallyActive(1);
    if (update) {
        UpdateCachedHull();
        if (StaticMode())
            UpdateGridsData(0xffffffff);
    } else {
        qdop = pdop = dop = StaticMultibody() ? CKDop<3>() : Hull_(0xffff);
    }
    if (zone.UseBodyMaterialEffects() && data.fx != kEmptySymbol)
        OutputError(fx.LoadAndInit(data.fx, 0), NWriteLog::eError);
    UpdateClass(0);
    if (StaticMultibody()) {
        zone.subbodies += (unsigned __int64)Geo().Full().subbodies.used - 1;
        zone.PrepareStaticMultibodies();
    }
    if ((EarlyFailure() || SoftEffect()) && Geo().Full().partj.used > 0) {
        SetSkinningRecovery();
        Touch();
    }
}
}

namespace NRadEngine {
void CPhBody::Destruct_()
{
    ForceExitEvents();
    CPhZone &zone = ItemZone();
    const unsigned int mbody = StaticMultibody();
    if (mbody)
        zone.subbodies -= Geo().Full().subbodies.Used() - 1;
    if (!nowakeup_ && !EffectBody() && !StaticMultibody()) {
        compound.Reset();
        if (DynamicCollision() || EffectCollision()) {
            zone_ = &zone;
            zone.Grids().BoundsSleeping().Voxels(dop, *this);
        }
    }
    Reset();
    if (mbody)
        zone.PrepareStaticMultibodies();
    gridslock.Destroy();
    CPhItem::Destruct_();
}
}

namespace NRadEngine {
void CPhBody::DestroyInternalConstraints()
{
    CPhZone &z = ItemZone();
    if ((unsigned int)ctedge != 0xffffffff) {
        z.DeleteDistanceConstraints(ctedge);
        ctedge = CPhId(0xffffffff);
    }
    if ((unsigned int)ctopposite != 0xffffffff) {
        z.DeleteDistanceConstraints(ctopposite);
        ctopposite = CPhId(0xffffffff);
    }
    if ((unsigned int)ctshapematch != 0xffffffff) {
        z.DeleteShapeConstraints(ctshapematch);
        ctshapematch = CPhId(0xffffffff);
    }
    if ((unsigned int)ctbend != 0xffffffff) {
        z.DeleteShapeConstraints(ctbend);
        ctbend = CPhId(0xffffffff);
    }
    if ((unsigned int)ctfem != 0xffffffff) {
        z.DeleteShapeConstraints(ctfem);
        ctfem = CPhId(0xffffffff);
    }
    if ((unsigned int)ctfemplus != 0xffffffff) {
        z.DeleteShapeConstraints(ctfemplus);
        ctfemplus = CPhId(0xffffffff);
    }
    if ((unsigned int)ctclusters != 0xffffffff) {
        z.DeleteShapeConstraints(ctclusters);
        ctclusters = CPhId(0xffffffff);
    }
    if ((unsigned int)ctpressure != 0xffffffff) {
        z.DeletePressureConstraints(ctpressure);
        ctpressure = CPhId(0xffffffff);
    }
}
}

namespace NRadEngine {
void CPhBody::Reset()
{
    OutputError(fx.UnloadAndShutdown(), NWriteLog::eError);
    ResetVoxelizedBounds();
    ResetGrids();
    data.Reset();
    compound.Reset();
    compoundi = 0xffff;
    skel.Reset();
    ResetFixedTables();
    ResetExpandingTables();
    trixt.Detach();
    particles.Detach();
    particleqs.Detach();
    offsets.Detach();
    pvelvects.Detach();
    predvelvects.Detach();
    prevvelvects.Detach();
    pvelcorrs.Detach();
    pclextras.Detach();
    itfixedmem.Resize(0, 0);
    fgrids.Reset();
    DestroyInternalConstraints();
    comp = comq = comv = comvq = C3Vector(0.0f);
    compartp = compartq = C3Vector(0.0f);
    it = iit = C33Matrix(0.0f);
    vol = 0.0f;
    qdop = pdop = dop = CKDop<3>();
    intmotion = 0.0f;
    volstrain = 0.0f;
    linstrain = 0.0f;
    bendstrain = 0.0f;
    goalscale = 1.0f;
    defrate = 0.0f;
    forces = C3Vector(0.0f);
    accels = C3Vector(0.0f);
    accelover = C3Vector(0.0f);
    lastaccel = C3Vector(0.0f);
    context = 0;
    pidx = 0xffffffffffffffff;
    goalorient = orient = CQuaternion();
    dpos = C3Vector(0.0f);
    drot = CQuaternion();
    perfenable = 1.0f;
    prevtimescale = 1.0f;
    scriptref = atmref = CPhTarget();
    visarea = 0.0f;
    lodpercent = 1.0f;
    motionready = 0;
    sleepready = 0;
    sleep = 0;
    seqf_ = seqt_ = CVxAddress();
    sefcnd_.Reset();
    sefhash_.Reset();
    sphcands_.Reset(0);
    gsfield_.Reset(0);
    vlin_ = vang_ = C3Vector(0.0f);
    lvel_ = avel_ = C3Vector(0.0f);
    dfmap_ = C34Matrix();
    dfinvmap_ = C34Matrix();
    dimass_ = 1.0f;
    dmass_ = 1.0f;
    inviters_ = 0.0f;
    rtag_ = 0;
    stag_ = 0;
    actvt_ = 0;
    actvi_ = 0xffffffffffffffff;
    scrref_ = 0;
    qreci_ = 0xffffffffffffffff;
    qboi_ = 0;
    nowakeup_ = 0;
    rctag_ = 0;
    proxy_ = master_ = CPhId(0xffffffff);
    settingup_ = 0;
    forcestatic = 0;
    UpdateClass(1);
}
}

namespace NRadEngine {
void CPhBody::Setup(const SPhBodyData *bodydata, const SPhBodyInstData &inst, unsigned int async) {
    SetupBeforeSync(bodydata);
    SetupAsync(bodydata, inst, async);
    SetupAfterSync(1);
}
}
namespace NRadEngine {
void CPhBody::Setup(CSymbol64 name) {
    Setup(0, SPhBodyInstData(), 0);
    SetName(name);
}
}
namespace NRadEngine {
void CPhBody::Setup(unsigned int edge, unsigned int opposite, CSymbol64 name) {
    Setup(name);
    SetEdgeConstraints(edge);
    SetOppositeConstraints(opposite);
}
}

namespace NRadEngine {
void CPhBody::SetupBox(C3Vector lo, C3Vector hi, CSymbol64 name, unsigned int dynamic)
{
    CAllocatorSelect select(ItemZone().Allocator());
    Reset();
    data.geo.PrepareDynamicFull();
    SPhGeoFull &geof = data.geo.Full();
    CTable<SPhVertex> verts(CMemParmsT<unsigned __int64>(0, 8));
    for (unsigned int i = 0; i < 8; ++i) {
        SPhVertex vert;
        vert.i = i;
        vert.p.x = (i & 1) ? lo.x : hi.x;
        vert.p.y = (i & 2) ? lo.y : hi.y;
        vert.p.z = (i & 4) ? lo.z : hi.z;
        verts.Grow(vert);
    }
    CPhTriangle tris[] = {CPhTriangle(1, 2, 0), CPhTriangle(3, 2, 1), CPhTriangle(5, 3, 1), CPhTriangle(7, 3, 5), CPhTriangle(4, 7, 5), CPhTriangle(6, 7, 4), CPhTriangle(0, 6, 4), CPhTriangle(2, 6, 0), CPhTriangle(5, 0, 4), CPhTriangle(1, 0, 5), CPhTriangle(3, 6, 2), CPhTriangle(7, 6, 3)};
    unsigned __int64 used = sizeof(tris) / sizeof(tris[0]);
    geof.triangles.Reset(used);
    for (unsigned __int64 i = 0; i < used; ++i)
        geof.triangles[i] = tris[i];
    data.geo.PrepareParticlesAndTriangles(verts);
    data.geo.PrepareEdges();
    data.geo.PrepareOthers();
    data.flags0.SetTo(4, dynamic ? 0 : 1);
    Setup(1, 1, name);
}
}

namespace NRadEngine {

void CPhBody::Setup(const CPhBody &src, const C3Vector &com, const CQuaternion &orient)
{
    Setup(&src.data, SPhBodyInstData(), 0);
    SetCOMImmediate(com, 1, 1, 1);
    SetOrientImmediate(orient, 1, 1, 1);
}

void CPhBody::SetupParticle(CSymbol64 name, unsigned int dynamic)
{
    CAllocatorSelect select(ItemZone().Allocator());
    Reset();
    data.geo.PrepareDynamicFull();
    SPhGeoFull &geof = data.geo.Full();
    geof.particles.Reset(1);
    geof.bpartsn = 1;
    data.geo.PrepareOthers();
    data.flags0.SetTo(4, dynamic ? 0 : 1);
    Setup(0, 0, name);
}
}
namespace NRadEngine {
void CPhBody::SetupQuad(C3Vector *vs, CSymbol64 bname, unsigned int dynamic)
{
    CAllocatorSelect memsel_(ItemZone().Allocator());
    Reset();
    data.geo.PrepareDynamicFull();
    SPhGeoFull &geof = data.geo.Full();
    CTable<SPhVertex> verts(CMemParmsT<unsigned __int64>(0, 4, CMemoryContext::CurrentPtr()));
    SPhVertex v;
    for (unsigned int i = 0; i < 4; ++i) {
        v.i = i;
        v.p = vs[i];
        verts.Grow(v);
    }
    CPhTriangle t[] = { CPhTriangle(0, 1, 2), CPhTriangle(0, 2, 3) };
    unsigned __int64 count = 2;
    geof.triangles.Reset((unsigned int)count);
    for (unsigned __int64 j = 0; j < count; ++j)
        geof.triangles[j] = t[j];
    data.geo.PrepareParticlesAndTriangles(verts);
    data.geo.PrepareEdges();
    data.geo.PrepareOthers();
    data.flags0.SetTo(4, !dynamic);
    Setup(1, 1, bname);
}
}

namespace NRadEngine {
void CPhBody::SetupTriangle(C3Vector *vs, CSymbol64 bname, unsigned int dynamic)
{
    CAllocatorSelect memsel_(ItemZone().Allocator());
    Reset();
    data.geo.PrepareDynamicFull();
    SPhGeoFull &geof = data.geo.Full();
    CTable<SPhVertex> verts(CMemParmsT<unsigned __int64>(0, 3, CMemoryContext::CurrentPtr()));
    SPhVertex v;
    for (unsigned int i = 0; i < 3; ++i) {
        v.i = i;
        v.p = vs[i];
        verts.Grow(v);
    }
    CPhTriangle t[] = { CPhTriangle(0, 1, 2) };
    unsigned __int64 count = 1;
    geof.triangles.Reset((unsigned int)count);
    for (unsigned __int64 j = 0; j < count; ++j)
        geof.triangles[j] = t[j];
    data.geo.PrepareParticlesAndTriangles(verts);
    data.geo.PrepareEdges();
    data.geo.PrepareOthers();
    data.flags0.SetTo(4, !dynamic);
    Setup(1, 1, bname);
}
}

namespace NRadEngine {
void CPhBody::Link(CPhTarget ext, CPhTarget b0, CPhTarget b1) {
    CPhBody *pb0 = b0.ResolveBody();
    CPhBody *pb1 = b1.ResolveBody();
    if (!pb0 || !pb1)
        return;
    pb0->IncrConstraints(ext);
    pb1->IncrConstraints(ext);
    pb0->conbods.Grow(b1);
    pb1->conbods.Grow(b0);
}
}

namespace NRadEngine {
void CPhBody::Unlink(CPhTarget ext, CPhTarget b0, CPhTarget b1)
{
    if (CPhBody *b = b0.ResolveBody()) {
        b->DecrConstraints(ext);
        for (unsigned __int64 i = 0; i < b->conbods.Used(); ++i) {
            if (b->conbods[i] == b1) {
                b->conbods[i] = b->conbods.GetLast();
                b->conbods.RemoveLast();
            }
        }
    }
    if (CPhBody *b = b1.ResolveBody()) {
        b->DecrConstraints(ext);
        for (unsigned __int64 i = 0; i < b->conbods.Used(); ++i) {
            if (b->conbods[i] == b0) {
                b->conbods[i] = b->conbods.GetLast();
                b->conbods.RemoveLast();
            }
        }
    }
}
}

namespace NRadEngine {
float CPhBody::ActvPercent() const
{
    if (data.flags2.True(0x4000))
        return 0.0f;
    float perfpct = !HitDetectionBody() && (SoftEffect() || EarlyFailure()) ? perfenable : 1.0f;
    if (perfpct <= -0.2f)
        perfpct = 0.0f;
    else if (perfpct < FLT_EPSILON)
        perfpct = FLT_EPSILON;
    if (!ItemZone().VisibilityDisabled()) {
        if (VisDeactivation() && !Visible())
            return 0.0f;
        if (LodEnabled())
            return perfpct * lodpercent;
    }
    return perfpct;
}
}

namespace NRadEngine {
void CPhBody::SetLocallyActive(unsigned int active, unsigned int bounds) {
    CPhItem::SetLocallyActive(active);
    if (active) {
        if (!itmem)
            PrepareFixedTables();
    } else if (itmem && forcestatic) {
        ResetFixedTables();
    }
    if (bounds) {
        if (active)
            UpdateCachedHull();
        else
            ResetVoxelizedBounds();
    }
}
}

namespace NRadEngine {
unsigned int CPhBody::Active() const {
    if (!Alive())
        return 0;
    const CPhZone &zone = ItemZone();
    if (data.flags2.True(0x200))
        return 0;
    if (zone.InSimulation() && DynamicMode() && !LodAllowSimulate())
        return 0;
    return CPhItem::Active();
}
}

namespace NRadEngine {
float CPhBody::TimeScale() const
{
    float result = LocalTimeScale() * ItemZone().TimeScale();
    if (ItemZone().InSimulation() && HUGE_VALF != goalelapseds) {
        float scale = goalelapseds * ItemZone().dynelapseds_;
        result *= scale;
    }
    return result;
}
}

namespace NRadEngine {
void CPhBody::SetWarped(unsigned int clearvel, const C3Vector *com)
{
    data.Touch();
    data.flags0.Set(0x2000000);
    data.flags2.Clear(0x40000);
    inertiafreemotion = CTransfQ(C3Vector(0.0f), CQuaternion(), 1.0f);
    if (clearvel)
        ClearVelocity();
    if (IsSkinned() && (EarlyFailure() || SoftEffect()))
        SetSkinningRecovery();
    else if (com)
        CollapseQs(*com);
    else
        CollapseQs((C3Vector *)0);
}
}

namespace NRadEngine {
void CPhBody::SetDynamicMode() {
    if (!EffectBody() && !Compound())
        SetDynamicMode_();
}
}

namespace NRadEngine {
void CPhBody::SetStaticMode() {
    if (!EffectBody() && !Compound())
        SetStaticMode_();
}
}

namespace NRadEngine {
void CPhBody::SetEffectBody() {
    if (!EffectBody() && !Compound())
        SetEffectBody_();
}
}

namespace NRadEngine {
unsigned int CPhBody::EncouragedToSleep() const {
    if ((data.visiblerange > 0.0f && !data.flags1.True(0x20000)) || (data.flags1.True(0x1000) && !data.flags1.True(0x80000000)))
        return 1;
    return 0;
}
}
namespace NRadEngine {
void CPhBody::SetEdgeConstraints(unsigned int on) {
    data.Touch();
    CPhZone &zone = ItemZone();
    if (on && ctedge.id == 0xffffffff) {
        ctedge = zone.CreateDistanceConstraints();
        CPhDistanceConstraints &cons = zone.DistanceConstraints(ctedge);
        cons.SetupEdges(Target(), data.DistMode());
    }
    if (ctedge.id != 0xffffffff) {
        CPhDistanceConstraints &cons = zone.DistanceConstraints(ctedge);
        cons.SetLocallyActive(on);
    }
}
}

namespace NRadEngine {
void CPhBody::SetOppositeConstraints(unsigned int on) {
    data.Touch();
    CPhZone &zone = ItemZone();
    if (on && ctopposite.id == 0xffffffff) {
        ctopposite = zone.CreateDistanceConstraints();
        CPhDistanceConstraints &cons = zone.DistanceConstraints(ctopposite);
        cons.SetupOpposites(Target(), data.DistMode());
    }
    if (ctopposite.id != 0xffffffff) {
        CPhDistanceConstraints &cons = zone.DistanceConstraints(ctopposite);
        cons.SetLocallyActive(on);
    }
}
}

namespace NRadEngine {
void CPhBody::SetShapeMatchingConstraints(unsigned int on)
{
    data.Touch();
    CPhZone &z = ItemZone();
    if (on && ctshapematch == -1) {
        ctshapematch = z.CreateShapeConstraints();
        CPhShapeConstraints &cons = z.ShapeConstraints(ctshapematch);
        cons.SetupFullBody(Target());
    }
    if (ctshapematch != -1)
        z.ShapeConstraints(ctshapematch).SetLocallyActive(on);
}
}
float NRadEngine::CPhBody::AttachmentConstraintStrength() const { return attachctk; }

namespace NRadEngine {
float CPhBody::PolarizationK() const { return data.kpolarize; }
}

namespace NRadEngine {
void CPhBody::SetPolarizationK(float k) {
    k = CMath::Saturate(k);
    if (k != data.kpolarize)
        data.kpolarize = k;
}
}

namespace NRadEngine {
void CPhBody::SetPressure(float pressure)
{
    if (Geo().IsOpen())
        return;
    pressure = CMath::Max(0.0f, pressure);
    CPhZone &z = ItemZone();
    if (ctpressure == 0xffffffff) {
        ctpressure = z.CreatePressureConstraints();
        CPhPressureConstraints &cons = z.PressureConstraints(ctpressure);
        cons.SetupFullBody(Target());
    }
    if (ctpressure != 0xffffffff) {
        CPhPressureConstraints &cons = z.PressureConstraints(ctpressure);
        cons.SetPressure(pressure);
    }
}
}

namespace NRadEngine {
void CPhBody::SetPressureConvergence(float convergence)
{
    if (Geo().IsOpen())
        return;
    convergence = CMath::Max(0.0f, convergence);
    CPhZone &z = ItemZone();
    if (ctpressure == 0xffffffff) {
        ctpressure = z.CreatePressureConstraints();
        CPhPressureConstraints &cons = z.PressureConstraints(ctpressure);
        cons.SetupFullBody(Target());
    }
    if (ctpressure != 0xffffffff) {
        CPhPressureConstraints &cons = z.PressureConstraints(ctpressure);
        cons.SetConvergence(convergence);
    }
}
}

namespace NRadEngine {
void CPhBody::SetLodEnabled(unsigned int value) {
    data.flags1.SetTo(0x80000, value);
    if (!value)
        lodpercent = 1.0f;
}
}

namespace NRadEngine {
unsigned int CPhBody::CanGoToSleep() const
{
    return DynamicMode() && !CannotSleep() && sleepready > SleepDelay() && !EffectBody() && !ItemZone().BodiesCannotSleep();
}
void CPhBody::GoToSleep(unsigned int natural)
{
    if (!natural || CanGoToSleep()) {
        const unsigned int asleep = Asleep();
        if (!asleep)
            ResetVoxelizedBounds();
        sleep = ItemZone().ZoneClock();
        if (!asleep)
            VoxelizeBounds();
    }
    if (!natural) {
        data.ClearTouched();
        sleepready = SleepDelay() + 1;
    }
}
}

namespace NRadEngine {
unsigned short CPhBody::StaticMultibodyParticle(unsigned __int64 idx) const {
    const CStreamTable<SPhSubBody> &subbodies = data.geo.full->subbodies;
    unsigned __int64 left = 0;
    unsigned __int64 right = subbodies.Used();
    unsigned __int64 cur = (left + right) / 2;
    for (;;) {
        const SPhSubBody &sb = subbodies[cur];
        if (sb.p0 <= idx && (unsigned __int64)sb.p0 + sb.pc > idx)
            return (unsigned short)cur;
        if (sb.p0 > idx)
            right = cur - 1;
        else
            left = cur + 1;
        cur = (left + right) / 2;
    }
}
}

namespace NRadEngine {
unsigned short CPhBody::StaticMultibodyEdge(unsigned __int64 idx) const {
    const CStreamTable<SPhSubBody> &subbodies = data.geo.full->subbodies;
    unsigned __int64 left = 0;
    unsigned __int64 right = subbodies.Used();
    unsigned __int64 cur = (left + right) / 2;
    for (;;) {
        const SPhSubBody &sb = subbodies[cur];
        if (sb.e0 <= idx && (unsigned __int64)sb.e0 + sb.ec > idx)
            return (unsigned short)cur;
        if (sb.e0 > idx)
            right = cur - 1;
        else
            left = cur + 1;
        cur = (left + right) / 2;
    }
}
}

namespace NRadEngine {
unsigned short CPhBody::StaticMultibodyTriangle(unsigned __int64 idx) const {
    const CStreamTable<SPhSubBody> &subbodies = data.geo.full->subbodies;
    unsigned __int64 left = 0;
    unsigned __int64 right = subbodies.Used();
    unsigned __int64 cur = (left + right) / 2;
    for (;;) {
        const SPhSubBody &sb = subbodies[cur];
        if (sb.t0 <= idx && (unsigned __int64)sb.t0 + sb.tc > idx)
            return (unsigned short)cur;
        if (sb.t0 > idx)
            right = cur - 1;
        else
            left = cur + 1;
        cur = (left + right) / 2;
    }
}
}

namespace NRadEngine {
void CPhBody::MoveImmediate(const C3Vector &offset, unsigned int wakeup, unsigned int warp, unsigned int freeze)
{
    if (offset == C3Vector(0.0f) && !warp)
        return;
    CPhZone &zone = ItemZone();
    while (!zone.rcmpmtx.Lock()) {}
    ResetMotion();
    if (wakeup)
        WakeUp(1);
    comq = comp += offset;
    compartq = compartp += offset;
    for (unsigned __int64 i = 0; i < particles.Used(); ++i) {
        C3Vector &partp = particles[i].p;
        C3Vector &partq = particleqs[i].q;
        partp = partp + offset;
        partq = warp ? comp : partp;
    }
    UpdateCachedHull();
    if (warp)
        SetWarped(freeze, 0);
    zone.rcmpmtx.Unlock();
}
}

namespace NRadEngine {
void CPhBody::OffsetParticles_(const C3Vector &offset, unsigned int momentumfree)
{
    if (offset == C3Vector(0.0f))
        return;
    if (Asleep()) {
        WakeUpDeferred();
        if (ItemZone().InSimulation())
            return;
    }
    for (unsigned __int64 i = 0; i < particles.Used(); ++i)
        particles[i].p += offset;
    if (momentumfree) {
        CPhZone &z = ItemZone();
        float s = z.elapseds_;
        if (!z.SubstepsDisabled() && data.flags2.True(0x100))
            s *= (float)z.itercount_ / ((float)z.iter_ + 1.0f);
        for (unsigned __int64 i = 0; i < particles.Used(); ++i)
            pvelcorrs[i] -= offset * s;
    }
    comp += offset;
}
}

namespace NRadEngine {
void CPhBody::ShapeMatch(float k, unsigned int init)
{
    C33Matrix rot;
    ToRotation_(orient, rot);
    rot *= goalscale;
    C3Vector linerr(0.0f);
    const unsigned __int64 used = particles.Used();
    const CStreamTable<C3Vector> &poffsets = Geo().ParticleOffsets();
    for (unsigned __int64 i = 0; i < used; ++i) {
        C3Vector &p = particles[i].p;
        const C3Vector off = poffsets.mem.ptr[i] * rot;
        linerr += off;
        p = CMath::Lerp(k, p, off + comp);
    }
    linerr *= k / (float)used;
    for (unsigned __int64 i = 0; i < used; ++i) {
        particles[i].p -= linerr;
        if (init)
            particleqs[i].q = particles[i].p;
    }
    if (k != 1.0f) {
        UpdateCachedMassProperties(0, 1, 0);
        UpdateCachedOrientation();
    }
    if (init) {
        compartq = comq = comp;
        qorient = orient;
    }
}
}

namespace NRadEngine {
void CPhBody::ReloadAt(const C3Vector &pos, const CQuaternion &ori)
{
    C34Matrix m(false);
    CTransfQ(pos, ori, goalscale).ToMatrix(m);
    const C3Vector com = Geo().CenterOfMass() * m;
    const unsigned int collapse = Warped() && DynamicMode() && !PackedSphereEffect();
    for (unsigned __int64 i = 0; i < particles.Used(); ++i) {
        particles[i].p = Geo().Particles().mem.ptr[i].p * m;
        particleqs[i].q = collapse ? com : particles[i].p;
    }
    if (LongRangeConstraints() && LongRangeConstraintsK() != 0.0f) {
        const CStreamTable<SPhCtDistanceData> &longrangect = Geo().Full().longrangect;
        for (unsigned __int64 i = 0, end = longrangect.used; i < end; ++i) {
            const SPhCtDistanceData &ct = longrangect.mem.ptr[i];
            const C3Vector p0 = particles[ct.p0].p;
            C3Vector &p1 = particles[ct.p1].p;
            C3Vector grad = p0 - p1;
            const float r = grad.Mag();
            const float goalmag = CMath::Max(ct.dist - longrangeretract, 0.0f) * goalscale;
            if (r > goalmag) {
                grad /= r;
                grad *= r - goalmag;
                particleqs[ct.p1].q = p1 += grad;
            }
        }
    }
    UpdateCachedMassProperties(0, 1, 0);
    comq = comp;
    compartq = compartp;
    UpdateCachedHull();
    if (StaticMode()) {
        ClearAllFeatureDOPs();
        UpdateGridsData(0xffffffff);
        goalorient = orient = ori;
    } else {
        UpdateCachedOrientation();
    }
    inertiafreemotion = CTransfQ(C3Vector(0.0f), CQuaternion(), 1.0f);
    data.flags2.Clear(0x40000);
}
}

namespace NRadEngine {
C3Vector CPhBody::AngularVelocity() const
{
    if (StaticMode() || !particles.Used())
        return C3Vector(0.0f);
    return CGeoMath::AngularVelocity(PRange(), VelRange());
}
}

namespace NRadEngine {
void CPhBody::OffsetVelocity(const C3Vector &offset, unsigned int setq) {
    if (StaticMode() || particles.Used() == 0) {
        return;
    }
    if (offset.SquaredMag() < 1.1920929e-07f) {
        return;
    }
    WakeUpDeferred();
    for (unsigned __int64 i = 0; i < pvelvects.Used(); ++i) {
        pvelvects[i] += offset;
    }
    comv += offset;
    if (setq) {
        comvq = comv;
        for (unsigned __int64 i = 0; i < prevvelvects.Used(); ++i) {
            prevvelvects[i] = pvelvects[i];
        }
    }
}
}

namespace NRadEngine {
void CPhBody::OffsetAngularVelocity(const C3Vector &offset)
{
    if (StaticMode() || !particles.Used())
        return;
    if (offset.SquaredMag() < FLT_EPSILON)
        return;
    WakeUpDeferred();
    comv = CGeoMath::LinearVelocity(VelRange(), CGeoMath::SCluster(0, 0, 0));
    const C3Vector anvel = CGeoMath::AngularVelocity(PRange(), VelRange(), CGeoMath::SCluster(0, 0, 0));
    const unsigned __int64 count = particles.Used();
    for (unsigned __int64 i = 0; i < count; ++i) {
        const CPhParticle &part = particles[i];
        C3Vector &vel = pvelvects[i];
        const C3Vector dv = vel - comv;
        const C3Vector av = C3Vector::Cross(anvel, part.p - compartp);
        const C3Vector rel = dv - av;
        vel = comv + C3Vector::Cross(anvel + offset, part.p - compartp) + rel;
    }
}
}

namespace NRadEngine {
void CPhBody::RotateImmediate(const CQuaternion &q, unsigned int wakeup, unsigned int warp, unsigned int freeze)
{
    if (q == CQuaternion())
        return;
    CPhZone &zone = ItemZone();
    while (!zone.rcmpmtx.Lock()) {}
    ResetMotion();
    if (wakeup)
        WakeUp(1);
    C33Matrix rot(false);
    q.ToRotationMatrix(rot);
    const unsigned __int64 count = particles.Used();
    for (unsigned __int64 i = 0; i < count; ++i) {
        C3Vector &partp = particles[i].p;
        C3Vector &partq = particleqs[i].q;
        partp = (partp - comp) * rot + comp;
        partq = warp ? comp : partp;
        pvelvects[i] *= rot;
    }
    compartp = (compartp - comp) * rot + comp;
    compartq = warp ? comp : compartp;
    orient = (q * orient).Normalized();
    qorient = orient;
    UpdateCachedHull();
    if (warp)
        SetWarped(freeze, 0);
    zone.rcmpmtx.Unlock();
}
}

namespace NRadEngine {
void CPhBody::SetOrientImmediate(const CQuaternion &orien, unsigned int wakeup, unsigned int warp, unsigned int freeze) {
    RotateImmediate(orien * orient.Conjugate(), wakeup, warp, freeze);
}
}

namespace NRadEngine {
void CPhBody::FreezeConstraints()
{
    if (PackedSphereEffect())
        return;
    CPhZone &z = ItemZone();
    if (!UseShapeOverride()) {
        if ((unsigned int)ctedge != 0xffffffff) {
            CPhDistanceConstraints &cons = z.DistanceConstraints(ctedge);
            if (cons.Active())
                cons.Freeze();
        }
        if ((unsigned int)ctopposite != 0xffffffff) {
            CPhDistanceConstraints &cons = z.DistanceConstraints(ctopposite);
            if (cons.Active())
                cons.Freeze();
        }
        if ((unsigned int)ctbend != 0xffffffff) {
            CPhShapeConstraints &cons = z.ShapeConstraints(ctbend);
            if (cons.Active())
                cons.Freeze();
        }
    }
    if ((unsigned int)ctshapematch != 0xffffffff) {
        CPhShapeConstraints &cons = z.ShapeConstraints(ctshapematch);
        if (cons.Active())
            cons.Freeze();
    }
    if (!UseShapeOverride()) {
        if ((unsigned int)ctfem != 0xffffffff) {
            CPhShapeConstraints &cons = z.ShapeConstraints(ctfem);
            if (cons.Active())
                cons.Freeze();
        }
        if ((unsigned int)ctfemplus != 0xffffffff) {
            CPhShapeConstraints &cons = z.ShapeConstraints(ctfemplus);
            if (cons.Active())
                cons.Freeze();
        }
        if ((unsigned int)ctclusters != 0xffffffff) {
            CPhShapeConstraints &cons = z.ShapeConstraints(ctclusters);
            if (cons.Active())
                cons.Freeze();
        }
        if ((unsigned int)ctpressure != 0xffffffff) {
            CPhPressureConstraints &cons = z.PressureConstraints(ctpressure);
            if (cons.Active())
                cons.Freeze();
        }
    }
}
}

namespace NRadEngine {
void CPhBody::Freeze(unsigned int addvels)
{
    if (PackedSphereEffect())
        return;
    CPhZone &z = ItemZone();
    C33Matrix xform;
    ToRotationInv_(orient, xform);
    xform *= 1.0f / GoalScale();
    unsigned __int64 used = offsets.Used();
    CStackAllocator *alloc = CThreadData<CStackAllocator, 0>::Instance();
    unsigned __int64 vsize = used * sizeof(C3Vector) * 2;
    unsigned __int64 rsize = used * sizeof(float);
    C3Vector *coff = (C3Vector *)alloc->DirectAlloc(vsize, 0);
    C3Vector *coffavg = coff + used;
    float *count = (float *)alloc->DirectAlloc(rsize, 0);
    for (unsigned __int64 i = 0; i < used; ++i) {
        C3Vector def = offsets[i];
        C3Vector cur = particles[i].p - compartp;
        if (addvels)
            cur += pvelvects[i] * z.elapseds;
        cur *= xform;
        coff[i] = cur - def;
        count[i] = 0.0f;
        coffavg[i] = C3Vector(0.0f);
    }
    const SPhGeoFull &geof = Geo().Full();
    for (unsigned __int64 k = 0; k < data.deformiters; ++k) {
        for (unsigned __int64 i = 0, ecount = geof.edges.Used(); i < ecount; ++i) {
            const CPhEdge &e = geof.edges[i];
            coffavg[e.p0] += coff[e.p1];
            coffavg[e.p1] += coff[e.p0];
            count[e.p0] += 1.0f;
            count[e.p1] += 1.0f;
        }
        for (unsigned __int64 i = 0; i < used; ++i) {
            coff[i] = CMath::Lerp(data.deformsmooth, coff[i], coffavg[i] * (1.0f / count[i]));
            count[i] = 0.0f;
            coffavg[i] = C3Vector(0.0f);
        }
    }
    defrate = 0.0f;
    for (unsigned __int64 i = 0; i < used; ++i) {
        C3Vector ori = geof.poffsetp[i];
        C3Vector &def = offsets[i];
        C3Vector cur = def + coff[i];
        float dmag = coff[i].Mag() * z.elapseds_;
        float t;
        if (data.deformhigh > data.deformlow + 1.1920929e-07f) {
            CMath::Unlerp(data.deformlow, data.deformhigh, dmag, t);
            t = CMath::Saturate(t);
        } else
            t = dmag > data.deformlow ? 1.0f : 0.0f;
        if (t > 0.0f) {
            C3Vector newp = CMath::Lerp(t, def, cur);
            C3Vector off = newp - ori;
            dmag = off.Mag();
            if (dmag > data.deformmax) {
                off *= data.deformmax / dmag;
                newp = ori + off;
            }
            defrate += (newp - def).Mag();
            def = newp;
        }
    }
    alloc->DirectFree((char *)count, 0);
    alloc->DirectFree((char *)coff, 0);
    if (defrate > 0.0f)
        FreezeConstraints();
}
}

namespace NRadEngine {
void CPhBody::RecoverSkinning()
{
    CPhSkeleton *skel_ = skel.ResolveSkeleton();
    if (!skel_ || !skel_->Active() || !SkinConstraints() || SkinConstraintsK() == 0.0f)
        return;
    const SPhGeoFull &geof = Geo().Full();
    const float wscale = 1.0f / 255.0f;
    const float elapsed = ItemZone().dynelapseds_;
    if (skel_->HasSkinning()) {
        for (unsigned __int64 i = 0; i < geof.bpartsn; ++i) {
            const C3Vector &p = geof.particles[i].p;
            const CPhJointRef &item = geof.partj[i];
            if (skel_->HasSkinDeltas()) {
                C3Vector &vel = pvelvects[i];
                vel = p * skel_->DeltaMatrices()[item.j0] * (float)item.w0;
                if (item.w1) {
                    vel += p * skel_->DeltaMatrices()[item.j1] * (float)item.w1;
                    if (item.w2) {
                        vel += p * skel_->DeltaMatrices()[item.j2] * (float)item.w2;
                        if (item.w3) {
                            vel += p * skel_->DeltaMatrices()[item.j3] * (float)item.w3;
                        }
                    }
                }
                vel *= elapsed * wscale;
            }
            C3Vector &skin = skinparts[i].p;
            skin = p * skel_->JointMatrices()[item.j0] * (float)item.w0;
            if (item.w1) {
                skin += p * skel_->JointMatrices()[item.j1] * (float)item.w1;
                if (item.w2) {
                    skin += p * skel_->JointMatrices()[item.j2] * (float)item.w2;
                    if (item.w3) {
                        skin += p * skel_->JointMatrices()[item.j3] * (float)item.w3;
                    }
                }
            }
            skin *= wscale;
            particleqs[i].q = particles[i].p = skin;
        }
        UpdateCachedMassProperties(0, 1, 0);
        comq = comp;
        comvq = comv = CGeoMath::LinearVelocity(VelRange());
    }
}
}

namespace NRadEngine {
unsigned int CPhBody::ComputeParticleFrame(unsigned __int64 idx, C34Matrix &xform) const
{
    if (!StaticMultibody() && !PackedSphereEffect() && idx < Geo().BPartCount()) {
        xform = C34Matrix(0.0f);
        PrepareParticleSkinning(idx, xform);
        xform = Geo().Full().qqinv.mem.ptr[idx] * xform;
        return 1;
    }
    PosFrame().ToMatrix(xform);
    return 0;
}
}

namespace NRadEngine {
unsigned int CPhBody::ComputeSampleFrame(const CPhSamplePoint &point, C34Matrix &mat) const
{
    if (!StaticMultibody() && !PackedSphereEffect()) {
        if (point.type == CPhSamplePoint::eParticle && ComputeParticleFrame(point.feature, mat))
            return 1;
        if (point.type == CPhSamplePoint::eEdge && point.feature < Geo().Full().edges.used) {
            C34Matrix m0;
            C34Matrix m1;
            const CPhEdge &e = Geo().Full().edges.mem.ptr[point.feature];
            if (ComputeParticleFrame(e.p0, m0) && ComputeParticleFrame(e.p1, m1)) {
                mat = CMath::Lerp(point.u, m0, m1);
                return 1;
            }
        }
        if (point.type == CPhSamplePoint::eTriangle && point.feature < Geo().Full().triangles.used) {
            C34Matrix m0;
            C34Matrix m1;
            C34Matrix m2;
            const CPhTriangle &t = Geo().Full().triangles.mem.ptr[point.feature];
            if (ComputeParticleFrame(t.p0, m0) && ComputeParticleFrame(t.p1, m1) && ComputeParticleFrame(t.p2, m2)) {
                mat = point.u * m0 + point.v * m1 + point.w * m2;
                return 1;
            }
        }
    }
    PosFrame().ToMatrix(mat);
    return 0;
}
}

namespace NRadEngine {
unsigned int CPhBody::ComputeAttachFrame(unsigned __int64 attidx, C34Matrix &xform) const
{
    if (!Geo().HasFull())
        return 0;
    const SPhAttachPoint &atp = Geo().Full().attachpoints.mem.ptr[attidx];
    const CPhSamplePoint &sp = atp.SamplePoint();
    ComputeSampleFrame(sp, xform);
    const C3Vector gsp = Geo().Sample(sp);
    const C3Vector off = atp.xform.Row3() - gsp;
    C3Vector move = off * xform.As33Matrix();
    move.SetMag(off.Mag() - move.Mag());
    xform.Row3() += move;
    xform = atp.xform * xform;
    return 1;
}
}

namespace NRadEngine {
void CPhBody::UpdateCachedMassProperties(unsigned int volume, unsigned int com, unsigned int tensors)
{
    if (volume)
        UpdateCachedVolume();
    CGeoMath::SVectors prange = PRange();
    if (com)
        compartp = CGeoMath::CenterOfMassParticle(prange);
    if (SoftEffect()) {
        if (com)
            comp = compartp;
        if (tensors)
            it = iit = C33Matrix();
        return;
    }
    C33lMatrix itl(false);
    C33lMatrix iitl(false);
    if (com)
        comp = compartp;
    if (!tensors)
        return;
    if (PackedSphereEffect()) {
        UpdateCachedOrientation();
        EffectSphereUpdateTensors();
        return;
    }
    CGeoMath::InertiaTensorParticle(itl, comp, prange);
    if (!CGeoMath::InverseTensor(iitl, itl))
        iitl.Zero();
    it = itl.To33Matrix();
    iit = iitl.To33Matrix();
}
}

namespace NRadEngine {
void CPhBody::UpdateCachedOrientation() { orient = CGeoMath::Orientation(compartp, PRange(), OffRange(), eigen); }
}

namespace NRadEngine {
void CPhBody::UpdateCachedVolume()
{
    float v;
    if (PackedSphereEffect())
        v = Geo().Sphere().volume;
    else if (Geo().IsClosed() && 0.0f == data.thickness)
        v = CGeoMath::Volume(PRange(), TriRange(), 0);
    else
        v = CGeoMath::Area(PRange(), TriRange()) * data.thickness;
    vol = v;
}
}

namespace NRadEngine {
void CPhBody::UpdateCachedVelocity() { comv = CGeoMath::LinearVelocity(VelRange()); }
}

namespace NRadEngine {
void CPhBody::UpdateCachedData(unsigned int setcomq) {
    UpdateCachedMassProperties(1, 1, 1);
    if (setcomq) {
        comq = comp;
        compartq = compartp;
    }
    UpdateCachedOrientation();
    UpdateCachedHull();
}
}

namespace NRadEngine {
unsigned int CPhBody::SetupGridsDataHeartbeat(unsigned __int64 stepidx)
{
    if (!StaticMultibody()) {
        UpdateGridsData(0xffffffff);
        return 0;
    }
    if (stepidx == 0)
        WipeGrids();
    unsigned __int64 ngrids, tpergrid, leftover;
    TrianglesPerGrid(ngrids, tpergrid, leftover);
    CPhZone &zone = ItemZone();
    stag_ = zone.STag_();
    SPhUpdateTriTask tritask = { this, 0, 0, tpergrid, 0xffffffff, zone.translated };
    tritask.gridn = stepidx;
    tritask.Main();
    if (stepidx == ngrids) {
        for (unsigned __int64 i = 0; i < fgrids.Used(); ++i)
            fgrids[i]->Optimize();
        fgready = 1;
        return 0;
    }
    return 1;
}
}

namespace NRadEngine {
unsigned int CPhBody::SetupCachedHullHeartbeat(unsigned __int64 stepidx)
{
    if (stepidx == 0)
        qdop = pdop = dop = StaticMultibody() ? CKDop<3>() : Hull_(0xffff);
    return VoxelizeBoundsHeartbeat(stepidx);
}
}

namespace NRadEngine {
inline SPhBodyScriptQuery::SPhBodyScriptQuery(CPhZone *z, CPhBody *b) : zone(z), body(b), priority(-INFINITY) {}
inline unsigned int SPhBodyScriptQuery::Voxel(CSparseGrid &, CVxAddress, unsigned short owner, unsigned short)
{
    CPhScript &script = zone->Script(CPhId(owner));
    if (script.Active() && script.BodyInterferes(*body)) {
        if (script.CanSetAtmosphere() && script.AtmospherePriority() > priority) {
            body->atmref = script.Target();
            priority = script.AtmospherePriority();
        }
        body->scriptref = script.Target();
    }
    return 1;
}
void CPhBody::RefreshScriptRef()
{
    CPhZone &zone = ItemZone();
    CSparseGrid &grid = zone.Grids().BoundsScript();
    scriptref = atmref = CPhTarget();
    SPhBodyScriptQuery query(&zone, this);
    grid.QueryX(Hull(0xffff), query);
}
}

namespace NRadEngine {
void CPhBody::StoreSkinningTransform(C4Vector *outcols, unsigned __int64 base, C34Matrix xform, const C34Matrix &basetransform)
{
    const C34Matrix identity;
    const float pct = ActvPercent();
    if (Hidden()) {
        outcols[base * 3 + 0] = C4Vector(0.0f);
        outcols[base * 3 + 1] = C4Vector(0.0f);
        outcols[base * 3 + 2] = C4Vector(0.0f);
    } else if (Active() && LodAllowSimulate()) {
        xform *= basetransform;
        if (pct < 1.0f) {
            outcols[base * 3 + 0] = CMath::Lerp(pct, identity.Col0(), xform.Col0());
            outcols[base * 3 + 1] = CMath::Lerp(pct, identity.Col1(), xform.Col1());
            outcols[base * 3 + 2] = CMath::Lerp(pct, identity.Col2(), xform.Col2());
        } else {
            outcols[base * 3 + 0] = xform.Col0();
            outcols[base * 3 + 1] = xform.Col1();
            outcols[base * 3 + 2] = xform.Col2();
        }
    } else {
        outcols[base * 3 + 0] = identity.Col0();
        outcols[base * 3 + 1] = identity.Col1();
        outcols[base * 3 + 2] = identity.Col2();
    }
}
}

namespace NRadEngine {
void CPhBody::AddSkinnedParticleJoint(C4Vector *outcols, unsigned __int64 iout, unsigned __int64 j, unsigned __int64 w) {
    if (!w)
        return;
    const float kscale = 1.0f / 255.0f;
    j *= 3;
    float k = (float)w * kscale;
    outcols[iout] += outcols[j] * k;
    outcols[iout + 1] += outcols[j + 1] * k;
    outcols[iout + 2] += outcols[j + 2] * k;
}
}

namespace NRadEngine {
void CPhBody::PrepareParticleSkinning(unsigned __int64 pidx, C34Matrix &mat) const
{
    const SPhGeoFull &geof = Geo().Full();
    const SPhRange &edges = geof.adjedg[pidx];
    const SPhRange &tris = geof.adjtri[pidx];
    C3Vector q0 = geof.particles[pidx].p;
    C3Vector p0 = particles[pidx].p;
    float igoalscale = 1.0f / GoalScale();
    float igoalscale2 = igoalscale * igoalscale;
    for (unsigned __int64 i = 0; i < edges.count; ++i) {
        const CPhEdge &e = geof.edges[geof.adjacency[edges.first + i]];
        unsigned __int64 index = e.p0 ^ e.p1 ^ pidx;
        C3Vector q1 = geof.particles[index].p;
        C3Vector p1 = particles[index].p;
        C3Vector q = q1 - q0;
        C3Vector p = (p1 - p0) * igoalscale;
        float iqmag = 1.0f / q.Mag();
        q *= iqmag;
        p *= iqmag;
        mat += C34Matrix(p * q.x, p * q.y, p * q.z, C3Vector(0.0f));
    }
    C3Vector qnorm = 0.0f;
    C3Vector pnorm = 0.0f;
    for (unsigned __int64 i = 0; i < tris.count; ++i) {
        const CPhTriangle &tri = geof.triangles[geof.adjacency[tris.first + i]];
        C3Vector q0_ = geof.particles[tri.p0].p;
        C3Vector q1_ = geof.particles[tri.p1].p;
        C3Vector q2_ = geof.particles[tri.p2].p;
        C3Vector p0_ = particles[tri.p0].p;
        C3Vector p1_ = particles[tri.p1].p;
        C3Vector p2_ = particles[tri.p2].p;
        C3Vector q = C3Vector::Cross(q0_, q1_, q2_);
        C3Vector p = C3Vector::Cross(p0_, p1_, p2_) * igoalscale2;
        qnorm += q;
        qnorm += q;
        qnorm += q;
        pnorm += p;
        pnorm += p;
        pnorm += p;
    }
    float qmag = qnorm.Mag();
    float pmag = pnorm.Mag();
    if (CMath::FuzzyCmpNE(qmag, 0.0f, 4.76837158e-07f) && CMath::FuzzyCmpNE(pmag, 0.0f, 4.76837158e-07f)) {
        C3Vector q = qnorm / qmag;
        C3Vector p = pnorm / pmag;
        mat += C34Matrix(p * q.x, p * q.y, p * q.z);
    }
    mat.As33Matrix_() *= GoalScale();
    mat.Row3() += p0;
}
}

namespace NRadEngine {
void CPhBody::PrepareParticleSkinningEdges(C34Matrix *bonexforms)
{
    const float igoalscale = 1.0f / GoalScale();
    const SPhGeoFull &geof = Geo().Full();
    for (unsigned __int64 i = 0; i < geof.bedgesn; ++i) {
        const CPhEdge &edge = geof.edges.mem.ptr[i];
        const C3Vector q0 = geof.particles.mem.ptr[edge.p0].p;
        const C3Vector q1 = geof.particles.mem.ptr[edge.p1].p;
        const C3Vector p0 = particles[edge.p0].p;
        const C3Vector p1 = particles[edge.p1].p;
        C3Vector q = q1 - q0;
        C3Vector p = (p1 - p0) * igoalscale;
        const float iqmag = 1.0f / edge.len;
        q *= iqmag;
        p *= iqmag;
        const C34Matrix outer(q.x * p, q.y * p, q.z * p, C3Vector(0.0f));
        bonexforms[edge.p0] += outer;
        bonexforms[edge.p1] += outer;
    }
}
}

namespace NRadEngine {
void CPhBody::PrepareParticleSkinningTriangles(C34Matrix *bonexforms) {
    const float igoalscale = 1.0f / GoalScale();
    const float igoalscale2 = igoalscale * igoalscale;
    CThreadData<CStackAllocator, 0> alloc;
    const SPhGeoFull &geof = Geo().Full();
    const unsigned __int64 size = geof.bpartsn * sizeof(C3Vector);
    C3Vector *qnorm = (C3Vector *)alloc->DirectAlloc(size, 0);
    C3Vector *pnorm = (C3Vector *)alloc->DirectAlloc(size, 0);
    CMemory::Fill(qnorm, 0, size);
    CMemory::Fill(pnorm, 0, size);
    for (unsigned __int64 i = 0; i < geof.btrisn; ++i) {
        const CPhTriangle &tri = geof.triangles[i];
        const C3Vector q0 = geof.particles[tri.p0].p;
        const C3Vector q1 = geof.particles[tri.p1].p;
        const C3Vector q2 = geof.particles[tri.p2].p;
        const C3Vector p0 = particles[tri.p0].p;
        const C3Vector p1 = particles[tri.p1].p;
        const C3Vector p2 = particles[tri.p2].p;
        const C3Vector qn = C3Vector::Cross(q0, q1, q2);
        const C3Vector pn = C3Vector::Cross(p0, p1, p2) * igoalscale2;
        qnorm[tri.p0] += qn;
        qnorm[tri.p1] += qn;
        qnorm[tri.p2] += qn;
        pnorm[tri.p0] += pn;
        pnorm[tri.p1] += pn;
        pnorm[tri.p2] += pn;
    }
    for (unsigned __int64 i = 0; i < geof.bpartsn; ++i) {
        C34Matrix &xform = bonexforms[i];
        const float qmag = qnorm[i].Mag();
        const float pmag = pnorm[i].Mag();
        if (CMath::FuzzyCmpNE(qmag, 0.0f, 4.76837158e-07f) && CMath::FuzzyCmpNE(pmag, 0.0f, 4.76837158e-07f)) {
            const C3Vector qn = qnorm[i] / qmag;
            const C3Vector pn = pnorm[i] / pmag;
            const C3Vector zero(0.0f);
            xform += C34Matrix(qn.x * pn, qn.y * pn, qn.z * pn, zero);
        }
        xform.As33Matrix_() *= GoalScale();
        xform.Row3() = particles[i].p;
        xform = geof.qqinv[i] * xform;
    }
    alloc->DirectFree((const char *)pnorm, 0);
    alloc->DirectFree((const char *)qnorm, 0);
}
}

namespace NRadEngine {
void CPhBody::ComputeActiveParticleSkinning(C4Vector *outcols, const C34Matrix &basetransform)
{
    const unsigned __int64 base = data.partxformidx;
    CThreadData<CStackAllocator, 0> alloc;
    const SPhGeoFull &geof = Geo().Full();
    const unsigned __int64 size = geof.bpartsn * sizeof(C34Matrix);
    C34Matrix *bonexforms = reinterpret_cast<C34Matrix *>(alloc->DirectAlloc(size, 0));
    CMemory::Fill(bonexforms, 0, size);
    PrepareParticleSkinningEdges(bonexforms);
    PrepareParticleSkinningTriangles(bonexforms);
    CPhCompound *comp = compound.ResolveCompound();
    if (comp && comp->LocalMode()) {
        for (unsigned __int64 i = 0; i < geof.bpartsn; ++i) {
            if (locmodeidx[i] != 0xffffffff)
                comp->PrepareParticleSkinning(locmodeidx[i], bonexforms[i]);
        }
    }
    const float pct = IsSkinned() ? ActvPercent() : 1.0f;
    for (unsigned __int64 i = 0; i < geof.bpartsn; ++i) {
        C34Matrix &xform = bonexforms[i];
        xform *= basetransform;
        const unsigned __int64 col = (base + i) * 3;
        if (pct < 1.0f) {
            outcols[col] = CMath::Lerp(pct, outcols[col], xform.Col0());
            outcols[col + 1] = CMath::Lerp(pct, outcols[col + 1], xform.Col1());
            outcols[col + 2] = CMath::Lerp(pct, outcols[col + 2], xform.Col2());
        } else {
            outcols[col] = xform.Col0();
            outcols[col + 1] = xform.Col1();
            outcols[col + 2] = xform.Col2();
        }
    }
    alloc->DirectFree(reinterpret_cast<const char *>(bonexforms), 0);
}
}

namespace NRadEngine {
void CPhBody::ComputeSkinnedParticleSkinning(C4Vector *outcols, const C34Matrix &basetransform)
{
    unsigned __int64 base = data.partxformidx;
    const SPhGeoFull &geof = *data.geo.full;
    CMemory::Fill(outcols + base * 3, 0, geof.bpartsn * sizeof(C4Vector) * 3);
    for (unsigned __int64 i = 0; i < geof.bpartsn; i++) {
        unsigned __int64 cols = (base + i) * 3;
        AddSkinnedParticleJoint(outcols, cols, geof.partj.mem.ptr[i].j0, geof.partj.mem.ptr[i].w0);
        AddSkinnedParticleJoint(outcols, cols, geof.partj.mem.ptr[i].j1, geof.partj.mem.ptr[i].w1);
        AddSkinnedParticleJoint(outcols, cols, geof.partj.mem.ptr[i].j2, geof.partj.mem.ptr[i].w2);
        AddSkinnedParticleJoint(outcols, cols, geof.partj.mem.ptr[i].j3, geof.partj.mem.ptr[i].w3);
    }
}
}

namespace NRadEngine {
void CPhBody::ComputeParticleSkinning(C4Vector *outcols, const C34Matrix &basetransform) {
    if (data.partxformidx == (unsigned int)-1) return;
    if (IsSkinned() && (!Active() || ActvPercent() < 1.0f)) ComputeSkinnedParticleSkinning(outcols, basetransform);
    if (!IsSkinned() || (Active() && LodAllowSimulate())) ComputeActiveParticleSkinning(outcols, basetransform);
}
}

namespace NRadEngine {
void CPhBody::ComputeAnchorSkinning(C4Vector *outcols, const C34Matrix &basetransform)
{
    if (data.partxformidx == -1)
        return;
    const unsigned __int64 base = data.partxformidx;
    const SPhGeoFull &geof = Geo().Full();
    for (unsigned __int64 i = 0, used = geof.anchors.Used(); i < used; ++i) {
        const SPhSkinAnchor &a = geof.anchors[i];
        if (a.jointidx == 0xffff)
            continue;
        const CPhTriangle &tri = geof.triangles[a.triangle];
        C3Vector skpos(0.0f);
        C3Vector v[3];
        {
            const unsigned __int64 pbase = (base + tri.p0) * 3;
            const C3Vector defp = geof.particles[tri.p0].p;
            v[0] = C3Vector(C4Vector::Dot(C4Vector(defp), outcols[pbase + 0]), C4Vector::Dot(C4Vector(defp), outcols[pbase + 1]), C4Vector::Dot(C4Vector(defp), outcols[pbase + 2]));
            if (a.u > 0.0f) {
                skpos.x += C4Vector::Dot(C4Vector(a.def), outcols[pbase + 0]) * a.u;
                skpos.y += C4Vector::Dot(C4Vector(a.def), outcols[pbase + 1]) * a.u;
                skpos.z += C4Vector::Dot(C4Vector(a.def), outcols[pbase + 2]) * a.u;
            }
        }
        {
            const unsigned __int64 pbase = (base + tri.p1) * 3;
            const C3Vector defp = geof.particles[tri.p1].p;
            v[1] = C3Vector(C4Vector::Dot(C4Vector(defp), outcols[pbase + 0]), C4Vector::Dot(C4Vector(defp), outcols[pbase + 1]), C4Vector::Dot(C4Vector(defp), outcols[pbase + 2]));
            if (a.v > 0.0f) {
                skpos.x += C4Vector::Dot(C4Vector(a.def), outcols[pbase + 0]) * a.v;
                skpos.y += C4Vector::Dot(C4Vector(a.def), outcols[pbase + 1]) * a.v;
                skpos.z += C4Vector::Dot(C4Vector(a.def), outcols[pbase + 2]) * a.v;
            }
        }
        {
            const unsigned __int64 pbase = (base + tri.p2) * 3;
            const C3Vector defp = geof.particles[tri.p2].p;
            v[2] = C3Vector(C4Vector::Dot(C4Vector(defp), outcols[pbase + 0]), C4Vector::Dot(C4Vector(defp), outcols[pbase + 1]), C4Vector::Dot(C4Vector(defp), outcols[pbase + 2]));
            if (a.w > 0.0f) {
                skpos.x += C4Vector::Dot(C4Vector(a.def), outcols[pbase + 0]) * a.w;
                skpos.y += C4Vector::Dot(C4Vector(a.def), outcols[pbase + 1]) * a.w;
                skpos.z += C4Vector::Dot(C4Vector(a.def), outcols[pbase + 2]) * a.w;
            }
        }
        const C3Vector cen = (v[0] + v[1] + v[2]) * 0.333333343f;
        v[0] -= cen;
        v[1] -= cen;
        v[2] -= cen;
        const CGeoMath::SVectors cur(&v[0].x, sizeof(C3Vector), 3);
        const CGeoMath::SVectors off(&a.off.a0, sizeof(C3Vector), 3);
        CGeoMath::SEigenBasis eigen;
        const CQuaternion orient = CGeoMath::Orientation(C3Vector(0.0f), cur, off, eigen);
        CTransfQ frame(skpos, orient);
        frame.Prepend(CTransfQ(-a.def, CQuaternion()));
        C34Matrix xform;
        frame.ToMatrix(xform);
        const unsigned __int64 obase = a.jointidx * 3;
        outcols[obase + 0] = xform.Col0();
        outcols[obase + 1] = xform.Col1();
        outcols[obase + 2] = xform.Col2();
    }
}
}

namespace NRadEngine {
void CPhBody::ComputeClusterSkinning(C4Vector *mat, const C34Matrix &inv)
{
    if (!Geo().HasFull())
        return;
    const SPhGeoFull &geof = Geo().Full();
    for (unsigned __int64 i = 0, used = geof.clusters.used; i < used; ++i) {
        const CPhGeoCluster &cluster = geof.clusters.mem.ptr[i];
        if (cluster.jointidx == 0xffffffff)
            continue;
        C34Matrix xform;
        if (Active()) {
            const CGeoMath::SCluster clust = Geo().Cluster(i);
            const C3Vector pos = CGeoMath::CenterOfMassParticle(PRange(), clust);
            CGeoMath::SEigenBasis eigen;
            const CQuaternion ori = CGeoMath::Orientation(pos, PRange(), Geo().ClusterOffsets(i), eigen, clust);
            CTransfQ frame(pos, ori, 1.0f);
            frame.Prepend(CTransfQ(-cluster.pos, CQuaternion(), 1.0f));
            frame.ToMatrix(xform);
        }
        StoreSkinningTransform(mat, cluster.jointidx, xform, inv);
    }
}
}

namespace NRadEngine {
void CPhBody::ComputeBodySkinning(C4Vector *outcols, const C34Matrix &basetransform)
{
    if (data.bodyxformidx == 0xffffffff)
        return;
    C34Matrix xform;
    if (Active()) {
        CPhCompound *root = Compound();
        CTransfQ frame(C3Vector(0.0f), CQuaternion(), 1.0f);
        if (!root || root->LocalMode()) {
            frame = PosFrame();
        } else {
            CPhCompound *parent = Compound();
            const C3Vector geooff_ = parent->Attachments()[CompoundAttachIndex()].geooff_;
            frame = CTransfQ(root->com_ + (geooff_ - COMOffset()) * GoalScale() * root->ori_, root->ori_, 1.0f);
        }
        frame.ToMatrix(xform);
    }
    StoreSkinningTransform(outcols, data.bodyxformidx, xform, basetransform);
}
}

namespace NRadEngine {
unsigned int CPhBody::UpdateSkinRadiusModifierByIndex(unsigned __int64 index, float value) {
    CPhGeoCluster &cluster = Geo_().Full().clusters[index];
    const unsigned int changed = CMath::FuzzyCmpNE(cluster.skinadd, value, 4.76837158e-07f);
    cluster.skinadd = value;
    return changed;
}
}

namespace NRadEngine {
void CPhBody::UpdateSkinningInfo(C4Vector *outcols, const C34Matrix &basetransform) {
    ComputeParticleSkinning(outcols, basetransform);
    ComputeAnchorSkinning(outcols, basetransform);
    ComputeClusterSkinning(outcols, basetransform);
    ComputeBodySkinning(outcols, basetransform);
}
}

namespace NRadEngine {
void CPhBody::UpdateSkinAttrs()
{
    const SPhGeoFull &geof = Geo().Full();
    CThreadData<CStackAllocator, 0> alloc;
    CSimpleTable<SPhSkinAttr> overattrs;
    overattrs.AllocTemp(*alloc, skinattrs.Used());
    overattrs.SetUsed(skinattrs.Used());
    unsigned __int64 radidx = -1;
    unsigned __int64 bacidx = -1;
    unsigned __int64 froidx = -1;
    unsigned __int64 dmpidx = -1;
    unsigned __int64 oradidx = -1;
    unsigned __int64 obacidx = -1;
    unsigned __int64 ofroidx = -1;
    unsigned __int64 numradiusclusters = 0;
    unsigned __int64 *radiusclusters = 0;
    if (geof.clusters.Used() > 0) {
        const unsigned __int64 radiusclustermemsize = geof.clusters.Used() * sizeof(unsigned __int64);
        radiusclusters = (unsigned __int64 *)alloc->DirectAlloc(radiusclustermemsize, 0);
    }
    for (unsigned __int64 i = 0, used = geof.clusters.Used(); i < used; ++i) {
        const CPhGeoCluster &cl = geof.clusters[i];
        if (data.skinradcl != kEmptySymbol && data.skinradcl == cl.name)
            radidx = i;
        if (data.skinbackcl != kEmptySymbol && data.skinbackcl == cl.name)
            bacidx = i;
        if (data.skinfrontcl != kEmptySymbol && data.skinfrontcl == cl.name)
            froidx = i;
        if (data.skindampcl != kEmptySymbol && data.skindampcl == cl.name)
            dmpidx = i;
        if (skinoverradcl != kEmptySymbol && skinoverradcl == cl.name)
            oradidx = i;
        if (skinoverbackcl != kEmptySymbol && skinoverbackcl == cl.name)
            obacidx = i;
        if (skinoverfrontcl != kEmptySymbol && skinoverfrontcl == cl.name)
            ofroidx = i;
        const unsigned int skinadd = cl.flags.True(8);
        if (skinadd && CMath::FuzzyCmpNE(cl.skinadd, 0.0f, 4.76837158e-07f)) {
            RAD_ASSERT(radiusclusters != 0);
            radiusclusters[numradiusclusters] = i;
            ++numradiusclusters;
        }
    }
    const unsigned int backing = data.flags1.True(0x8000);
    const unsigned int fronting = data.flags2.True(0x40);
    for (unsigned __int64 i = 0, used = skinattrs.Used(); i < used; ++i) {
        SPhSkinAttr &attr = skinattrs[i];
        SPhSkinAttr &oattr = overattrs[i];
        attr.radius = radidx == -1 ? data.skindist : 0.0f;
        attr.backing = backing && bacidx == -1 ? 1.0f : 0.0f;
        attr.fronting = fronting && froidx == -1 ? 1.0f : 0.0f;
        attr.damping = dmpidx == -1 ? data.skindamp : 0.0f;
        oattr.radius = oradidx == -1 ? data.skindist : 0.0f;
        oattr.backing = backing && obacidx == -1 ? 1.0f : 0.0f;
        oattr.fronting = fronting && ofroidx == -1 ? 1.0f : 0.0f;
    }
    if (dmpidx != -1) {
        const CPhGeoCluster &cl = geof.clusters[dmpidx];
        for (unsigned __int64 i = cl.first; i < cl.first + cl.count; ++i)
            skinattrs[geof.pindices[i]].damping = geof.pweights[i] * data.skindamp;
    }
    if (radidx != -1) {
        const CPhGeoCluster &cl = geof.clusters[radidx];
        for (unsigned __int64 i = cl.first; i < cl.first + cl.count; ++i)
            skinattrs[geof.pindices[i]].radius = geof.pweights[i] * data.skindist;
    }
    if (oradidx != -1) {
        const CPhGeoCluster &cl = geof.clusters[oradidx];
        for (unsigned __int64 i = cl.first; i < cl.first + cl.count; ++i)
            overattrs[geof.pindices[i]].radius = geof.pweights[i] * data.skindist;
    }
    if (data.flags1.True(0x8000)) {
        if (bacidx != -1) {
            const CPhGeoCluster &cl = geof.clusters[bacidx];
            for (unsigned __int64 i = cl.first; i < cl.first + cl.count; ++i)
                skinattrs[geof.pindices[i]].backing = geof.pweights[i];
        }
        if (obacidx != -1) {
            const CPhGeoCluster &cl = geof.clusters[obacidx];
            for (unsigned __int64 i = cl.first; i < cl.first + cl.count; ++i)
                overattrs[geof.pindices[i]].backing = geof.pweights[i];
        }
    }
    if (data.flags2.True(0x40)) {
        if (froidx != -1) {
            const CPhGeoCluster &cl = geof.clusters[froidx];
            for (unsigned __int64 i = cl.first; i < cl.first + cl.count; ++i)
                skinattrs[geof.pindices[i]].fronting = geof.pweights[i];
        }
        if (ofroidx != -1) {
            const CPhGeoCluster &cl = geof.clusters[ofroidx];
            for (unsigned __int64 i = cl.first; i < cl.first + cl.count; ++i)
                overattrs[geof.pindices[i]].fronting = geof.pweights[i];
        }
    }
    for (unsigned __int64 i = 0, used = skinattrs.Used(); i < used; ++i) {
        SPhSkinAttr &attr = skinattrs[i];
        const SPhSkinAttr &oattr = overattrs[i];
        attr.radius = CMath::Lerp(skinoverblend, attr.radius, oattr.radius);
        attr.backing = CMath::Lerp(skinoverblend, attr.backing, oattr.backing);
        attr.fronting = CMath::Lerp(skinoverblend, attr.fronting, oattr.fronting);
    }
    for (unsigned __int64 i = 0; i < numradiusclusters; ++i) {
        const CPhGeoCluster &cl = geof.clusters[radiusclusters[i]];
        for (unsigned __int64 j = cl.first; j < cl.first + cl.count; ++j) {
            skinattrs[geof.pindices[j]].radius += geof.pweights[j] * cl.skinadd;
        }
    }
    if (radiusclusters)
        alloc->DirectFree((const char *)radiusclusters, 0);
    overattrs.FreeTemp(*alloc);
    for (unsigned __int64 i = 0, used = skinattrs.Used(); i < used; ++i) {
        SPhSkinAttr &attr = skinattrs[i];
        attr.radius = CMath::Max(attr.radius, 0.0f);
    }
}
}

namespace NRadEngine {
unsigned int CPhBody::ApplyRigidImpulse(const C3Vector &at, const C3Vector &im)
{
    if (im.SquaredMag() < 9.53674316e-07f)
        return 0;
    CPhCompound *root = Root();
    if (root)
        root->SetLastAppliedImpulse(im);
    const float compmul = root ? CompoundImpulses() * ImpulseStrength() : 0.0f;
    const float selfmul = ImpulseStrength() - compmul;
    if (compmul > 0.0f)
        ApplyCompoundImpulse_(at, im * compmul);
    if (selfmul > 0.0f)
        ApplyRigidImpulse_(at, im * selfmul);
    return 1;
}
}

namespace NRadEngine {
unsigned int CPhBody::ApplyImpulse(const C3Vector &at, const CPhSamplePoint &pt, const C3Vector &im)
{
    if (im.SquaredMag() < 9.53674316e-07f)
        return 0;
    CPhCompound *root = Root();
    if (root)
        root->SetLastAppliedImpulse(im);
    const float compmul = root ? CompoundImpulses() * ImpulseStrength() : 0.0f;
    const float selfmul = ImpulseStrength() - compmul;
    const float selfrigid = selfmul * RigidImpulses();
    const float selfsoft = selfmul - selfrigid;
    if (compmul > 0.0f)
        ApplyCompoundImpulse_(at, im * compmul);
    if (selfrigid > 0.0f)
        ApplyRigidImpulse_(at, im * selfrigid);
    if (selfsoft > 0.0f)
        ApplySoftImpulse_(pt, im * selfsoft);
    return 1;
}
}

namespace NRadEngine {
unsigned int CPhBody::Interferes(const CSphere &s) const {
    switch (data.InterfereMode()) {
    case SPhBodyData::ePosition:
        return s.Intersects(COMImmediate());
    case SPhBodyData::eBoundingBox:
        return s.Intersects(CBox(C3Vector(dop.l[0], dop.l[1], dop.l[2]),
                                 C3Vector(dop.h[0], dop.h[1], dop.h[2])));
    case SPhBodyData::eBoundingSphere:
        return s.Intersects(BoundingSphere());
    default: {
        for (unsigned __int64 i = 0; i < particles.Used(); i++)
            if (s.Intersects(particles[i].p))
                return 1;
        return 0;
    }
    }
}
}

namespace NRadEngine {
unsigned int CPhBody::Interferes(const COBB &ob) const
{
    switch (InterfereMode()) {
    case SPhBodyData::ePosition:
        return ob.Encloses(COMImmediate());
    case SPhBodyData::eBoundingSphere:
        return ob.Intersects(BoundingSphere());
    case SPhBodyData::eBoundingBox:
        return ob.Intersects(Bounds());
    }
    for (unsigned __int64 i = 0; i < particles.Used(); ++i) {
        if (ob.Encloses(particles[i].p))
            return 1;
    }
    return 0;
}
}

namespace NRadEngine {
void CPhBody::ForceExitEvents()
{
    if (!VisibleToEvents())
        return;
    CPhZone &zone = ItemZone();
    zone.MTLock();
    for (unsigned __int64 i = 0; i < zone.RegionEvents().Used(); ++i) {
        CPhRegionEvent &evt = zone.RegionEvents()[i];
        if (evt.Alive())
            evt.ForceExitEvent(Target());
    }
    zone.MTUnlock();
}
}

namespace NRadEngine {
void CPhBody::ReplaceOrExitEvents(const CPhBody &b)
{
    CPhZone &zone = ItemZone();
    zone.MTLock();
    for (unsigned __int64 i = 0; i < zone.RegionEvents().Used(); ++i) {
        CPhRegionEvent &evt = zone.RegionEvents()[i];
        if (evt.Alive())
            evt.ReplaceOrExitEvent(Target(), b.Target());
    }
    zone.MTUnlock();
}
}

namespace NRadEngine {
void CPhBody::GoToTimeT_(float t) {
    for (unsigned __int64 i = 0; i < particles.Used(); ++i) {
        const CPhParticleQ &q = particleqs[i];
        CPhParticle &p = particles[i];
        p.p = CMath::Lerp(t, q.q, p.p);
    }
    comp = comq + (comp - comq) * t;
}
}

namespace NRadEngine {
unsigned int CPhBody::BodiesIntersect(const CPhBody &b0, const CPhBody &b1, unsigned int testhull, unsigned short ssb)
{
    if (!b0.ItemZone().EvaluateBodiesCanCollide(b0, b1, ssb))
        return 0;
    if (testhull) {
        const CKDop<3> b0h = const_cast<CPhBody &>(b0).Hull_(ssb);
        const CKDop<3> b1h = const_cast<CPhBody &>(b1).Hull_(ssb);
        if (!b0h.Intersects(b1h))
            return 0;
    }
    return BodiesIntersect_(b0, b1, ssb, 1) || BodiesIntersect_(b1, b0, ssb, 0);
}
}

namespace NRadEngine {

#define PH_PROJECT_CONSTRAINTS(type, table, id, iter, mul)                          \
    do {                                                                            \
        if ((unsigned int)(id) != 0xffffffff) {                                     \
            type &cons = z.table(id);                                               \
            if (cons.Active()) {                                                    \
                if ((iter) == 0 || z.iter_ >= z.itercount_ - (iter)) {              \
                    float ii = inviter;                                             \
                    if ((iter) != 0)                                                \
                        ii *= (float)(z.itercount_ / (iter));                       \
                    cons.Project(ii, accum, mul);                                   \
                }                                                                   \
            }                                                                       \
        }                                                                           \
    } while (0)

void CPhBody::ProjectInternalConstraints(float inviter)
{
    RAD_ASSERT(HasInternalConstraints());
    RAD_ASSERT(!PackedSphereEffect());

    CPhZone &z = ItemZone();
    UpdateCachedMassProperties(0, 1, 0);
    C3Vector comsave = comp;
    SPhParticleA *accum = AllocAccumulators();
    if (!UseShapeOverride()) {
        PH_PROJECT_CONSTRAINTS(CPhPressureConstraints, PressureConstraints, ctpressure, data.iterpress, pressuremul);
        PH_PROJECT_CONSTRAINTS(CPhShapeConstraints, ShapeConstraints, ctbend, data.itertetras, femmul);
    }
    PH_PROJECT_CONSTRAINTS(CPhShapeConstraints, ShapeConstraints, ctshapematch, data.itershape, shapemul);
    if (!UseShapeOverride()) {
        PH_PROJECT_CONSTRAINTS(CPhShapeConstraints, ShapeConstraints, ctfem, data.itertetras, femmul);
        PH_PROJECT_CONSTRAINTS(CPhShapeConstraints, ShapeConstraints, ctfemplus, data.itertetras, femmul);
        PH_PROJECT_CONSTRAINTS(CPhShapeConstraints, ShapeConstraints, ctclusters, data.itertetras, clustmul);
        PH_PROJECT_CONSTRAINTS(CPhDistanceConstraints, DistanceConstraints, ctedge, data.iterdist, distmul);
        PH_PROJECT_CONSTRAINTS(CPhDistanceConstraints, DistanceConstraints, ctopposite, data.iterdist, distmul);
    }

    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&group_, eTaskGroupSyncGroupOnly, "[CPhBody::ProjectInternalConstraints]");
    intmotion = FinalizeAccumulators(accum, eAccumPosition);
    FreeAccumulators(accum);
    UpdateCachedMassProperties(0, 1, 0);
    OffsetParticles_(comsave - comp, 0);
}
#undef PH_PROJECT_CONSTRAINTS
}

void NRadEngine::CPhBody::TakeGeoSnapshot(CTable<C3Vector> &positions, CTable<C3Vector> &velocities)
{
    if (PackedSphereEffect()) return;
    const SPhGeoFull &geof = Geo().Full();
    const unsigned __int64 trisn = geof.triangles.Used();
    positions.Reset(0, trisn * 3);
    velocities.Reset(0, trisn * 3);
    positions.GrowAll(C3Vector(0.0f));
    velocities.GrowAll(C3Vector(0.0f));
    for (unsigned __int64 i = 0; i < trisn; ++i) {
        const CPhTriangle &tri = geof.triangles[i];
        const unsigned __int64 base = i * 3;
        positions[base] = particles[tri.p0].p;
        velocities[base] = pvelvects[tri.p0];
        positions[base + 1] = particles[tri.p1].p;
        velocities[base + 1] = pvelvects[tri.p1];
        positions[base + 2] = particles[tri.p2].p;
        velocities[base + 2] = pvelvects[tri.p2];
    }
}

float NRadEngine::CPhBody::FinalizeConstraintsAccumulators(float rigid)
{
    RAD_ASSERT(DynamicMode());
    RAD_ASSERT(pclextras.Used() == particles.Used());
    C3Vector linimp(0.0f);
    C3Vector angimp(0.0f);
    float weight = 0.0f;
    const float flex = 1.0f - rigid;
    const unsigned __int64 used = particles.Used();
    if (rigid > 0.0f) {
        for (unsigned __int64 i = 0; i < used; ++i) {
            const CPhParticleX &ptx = pclextras[i];
            if (ptx.pan != 0.0f) {
                const CPhParticle &pt = particles[i];
                const C3Vector imp = CGeoMath::ClosingImpulse(pt.p, ptx.pa, comp, 1.0f, iit);
                linimp += imp;
                angimp += C3Vector::Cross(pt.p - comp, imp) * iit;
                weight += ptx.pan;
                RAD_ASSERT(PhValidateR((pt.p).SquaredMag()));
            }
        }
        if (weight > 0.0f) {
            const float invweight = 1.0f / weight;
            linimp *= invweight;
            angimp *= invweight;
        }
    }
    float max2 = 0.0f;
    for (unsigned __int64 i = 0; i < used; ++i) {
        CPhParticle &pt = particles[i];
        CPhParticleX &ptx = pclextras[i];
        C3Vector delta(0.0f);
        if (rigid > 0.0f)
            delta += (linimp + C3Vector::Cross(angimp, pt.p - comp)) * rigid;
        if (ptx.pan > 0.0f && flex > 0.0f) {
            const float scale = flex / ptx.pan;
            delta += ptx.pa * scale;
        }
        pt.p += delta;
        max2 = CMath::Max(max2, delta.SquaredMag());
        ptx.pan = 0.0f;
        ptx.pa = C3Vector(0.0f);
    }
    return CMath::Sqrt(max2);
}

NRadEngine::CPhId NRadEngine::CPhBody::CreateProxyBody(CPhZone &zone, CPhId id, unsigned int nolink)
{
    const CPhId proxy = zone.CreateBody();
    CPhBody &fbody = zone.Body(id);
    CPhBody &tbody = zone.Body(proxy);
    RAD_ASSERT(fbody.proxy_ == kInvalidIndex32);
    RAD_ASSERT(fbody.master_ == kInvalidIndex32);
    if (!nolink) fbody.proxy_ = proxy;
    tbody.data = fbody.data;
    tbody.skel = fbody.skel;
    tbody.conbods = fbody.conbods;
    tbody.extcons = fbody.extcons;
    tbody.numcons = fbody.numcons;
    tbody.particles = fbody.particles;
    tbody.particleqs = fbody.particleqs;
    tbody.pvelvects = fbody.pvelvects;
    tbody.predvelvects = fbody.predvelvects;
    tbody.prevvelvects = fbody.prevvelvects;
    tbody.pvelcorrs = fbody.pvelcorrs;
    tbody.pclextras = fbody.pclextras;
    tbody.trixt = fbody.trixt;
    const SPhGeoFull &geof = tbody.Geo().Full();
    tbody.ttridops.Reset(0, geof.btrisn);
    tbody.tpardops.Reset(0, geof.bpartsn);
    tbody.tedgdops.Reset(0, geof.bedgesn);
    tbody.ClearAllFeatureDOPs();
    tbody.PrepareGrids();
    tbody.comp = fbody.comp;
    tbody.comq = fbody.comq;
    tbody.comv = fbody.comv;
    tbody.comvq = fbody.comvq;
    tbody.compartp = fbody.compartp;
    tbody.compartq = fbody.compartq;
    tbody.iit = fbody.iit;
    tbody.vol = fbody.vol;
    tbody.dop = fbody.dop;
    tbody.pdop = fbody.pdop;
    tbody.qdop = fbody.qdop;
    tbody.volstrain = fbody.volstrain;
    tbody.linstrain = fbody.linstrain;
    tbody.bendstrain = fbody.bendstrain;
    tbody.goalscale = fbody.goalscale;
    tbody.forces = fbody.forces;
    tbody.accels = fbody.accels;
    tbody.goalorient = fbody.goalorient;
    tbody.qorient = fbody.qorient;
    tbody.orient = fbody.orient;
    tbody.dpos = fbody.dpos;
    tbody.drot = fbody.drot;
    tbody.data.flags0.Clear(4);
    tbody.SetRigidCollision(1.0f);
    RAD_ASSERT(tbody.proxy_ == kInvalidIndex32);
    tbody.master_ = id;
    return proxy;
}

namespace NRadEngine {

unsigned int CPhBody::PlaneCrossNPF(const C3Vector &a0, const C3Vector &b0, const C3Vector &c0, const C3Vector &p0, const C3Vector &a1, const C3Vector &b1,
                                    const C3Vector &c1, const C3Vector &p1) {
    C3Vector n1 = Normal_(a1, b1, c1);
    C3Vector n0 = Normal_(a0, b0, c0);
    C3Vector nd = Normal_(a0 - a1, b0 - b1, c0 - c1);
    C3Vector nm = ((n1 + n0) - nd) * 0.5f;
    C3Vector d1 = p1 - a1;
    C3Vector d0 = p0 - a0;
    float n1d1 = C3Vector::Dot(n1, d1);
    float n0d0 = C3Vector::Dot(n0, d0);
    float nmd1 = C3Vector::Dot(nm, d1);
    float nmd0 = C3Vector::Dot(nm, d0);
    float n0d1 = C3Vector::Dot(n0, d1);
    float n1d0 = C3Vector::Dot(n1, d0);
    if ((n1d1 > 3.8146973e-06f && n0d0 > 3.8146973e-06f && 2.0f * nmd1 + n1d0 > 3.8146973e-06f && 2.0f * nmd0 + n0d1 > 3.8146973e-06f) ||
        (n1d1 < -3.8146973e-06f && n0d0 < -3.8146973e-06f && 2.0f * nmd1 + n1d0 < -3.8146973e-06f && 2.0f * nmd0 + n0d1 < -3.8146973e-06f))
        return 1;
    return 0;
}
}
