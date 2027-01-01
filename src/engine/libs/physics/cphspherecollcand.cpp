#include <stddef.h>
#ifdef LEQ_ANDROID
#include "leq_platform.h"
#endif
#include "numerics/c3vector.h"
#include "numerics/cgeomath.h"
#include "physics/cphbody.h"
#include "physics/cphspherecollcand.h"
#include "physics/cphforcefield.h"
#include "containers/cgrid3d.h"
#include "numerics/c33matrix.h"
#include "numerics/c34matrix.h"
#include "physics/cphzone.h"
#include <math.h>
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/cphforcefield.h"
#include "engine/libs/physics/cphparticle.h"
#include "engine/libs/numerics/cgeomath.h"
#include "numerics/c34matrix.h"
#include "numerics/cplane.h"
#include "numerics/csphere.h"
#include "physics/cphgeo.h"
#include "containers/cstreamtable.h"
#include "engine/libs/physics/phcollision.h"
#include "engine/libs/numerics/cgeomath_impl.h"
namespace NRadEngine { class CPhSphereCollCand; }
namespace NRadEngine {
struct SPhSphereCollCandProjectTask {
public:
    unsigned int recordcollision;
    unsigned int pad;
    ::NRadEngine::CPhSphereCollCand * cand;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhSphereCollCandProjectTask) == 16, "sizeof NRadEngine::SPhSphereCollCandProjectTask");
static_assert(offsetof(::NRadEngine::SPhSphereCollCandProjectTask, recordcollision) == 0, "offsetof NRadEngine::SPhSphereCollCandProjectTask::recordcollision");
static_assert(offsetof(::NRadEngine::SPhSphereCollCandProjectTask, pad) == 4, "offsetof NRadEngine::SPhSphereCollCandProjectTask::pad");
static_assert(offsetof(::NRadEngine::SPhSphereCollCandProjectTask, cand) == 8, "offsetof NRadEngine::SPhSphereCollCandProjectTask::cand");
#include "engine/libs/physics/cphbroadphase.h"
#include "engine/libs/os/thread/csysthread.h"
#include "engine/libs/numerics/ckdop.h"

namespace NRadEngine {
SPhEffUniContact::SPhEffUniContact(CPhBody *b, const C3Vector &p, const C3Vector &f, float u, const C3Vector &dir_, float dist_, float k, unsigned int tri)
    : b(b), local(0.0f), implin(0.0f), impang(0.0f), dir(0.0f), offset(0.0f), k(k), fricdist(0.0f), linfric(0.0f), angfric(0.0f), triangle(tri)
{
    dir = dir_;
    dist = dist_;
    local = p - b->COMImmediate();
    implin = dir;
    const C3Vector lxd = C3Vector::Cross(local, dir);
    impang = lxd * b->InverseInertiaTensor();
    offset = implin + C3Vector::Cross(impang, local);
    const float denom = C3Vector::Dot(offset, dir);
    imps = 1.0f / denom;
    implin *= imps;
    impang *= imps;
    offset *= imps;
    momlin = imps;
    momang = momlin * lxd.Mag();
    percent = 0.0f;
    df = u;
    fricdist = f;
    linfric = angfric = C3Vector(0.0f);
}
}

namespace NRadEngine {
void SPhEffUniContact::Project()
{
    b->vlin_ -= percent * implin;
    b->vang_ -= percent * impang;
    C3Vector rvel = b->vlin_ + C3Vector::Cross(b->vang_, local);
    percent = CMath::Max(dist - C3Vector::Dot(rvel, dir), 0.0f);
    percent *= k;
    b->vlin_ += percent * implin;
    b->vang_ += percent * impang;
    if (df > 0.0f) {
        b->vlin_ -= linfric;
        b->vang_ -= angfric;
        rvel = b->vlin_ + C3Vector::Cross(b->vang_, local);
        rvel -= C3Vector::Dot(rvel, dir) * dir;
        const C3Vector offfric = fricdist - rvel;
        const float offfricmag = offfric.Mag();
        if (offfricmag > FLT_EPSILON) {
            linfric = offfric * (1.0f / offfricmag);
            angfric = C3Vector::Cross(local, linfric) * b->InverseInertiaTensor();
            const C3Vector fd = linfric + C3Vector::Cross(angfric, local);
            const float fdmag = C3Vector::Dot(fd, linfric);
            const float maxfric = fdmag * percent * imps * df;
            const float scale = CMath::Min(offfricmag, maxfric) / fdmag;
            linfric *= scale;
            angfric *= scale;
            b->vlin_ += linfric;
            b->vang_ += angfric;
        } else {
            linfric = angfric = C3Vector(0.0f);
        }
    }
}
}

namespace NRadEngine {
SPhEffBdrContact::SPhEffBdrContact(CPhBody *b0, CPhBody *b1, const C3Vector &p0, const C3Vector &p1, const C3Vector &f, float u, const C3Vector &dir_,
                                   float dist_, float k)
    : b0(b0), b1(b1), local0(0.0f), local1(0.0f), implin0(0.0f), implin1(0.0f), impang0(0.0f), impang1(0.0f), dir(0.0f), offset(0.0f), k(k), fricdist(0.0f),
      linfric0(0.0f), linfric1(0.0f), angfric0(0.0f), angfric1(0.0f)
{
    dir = dir_;
    dist = dist_;
    local0 = p0 - b0->COMImmediate();
    local1 = p1 - b1->COMImmediate();
    const float imass0 = b0->InverseMass();
    const float imass1 = b1->InverseMass();
    implin0 = dir * imass0;
    implin1 = -dir * imass1;
    const C3Vector l0xi = C3Vector::Cross(local0, implin0);
    const C3Vector l1xi = C3Vector::Cross(local1, implin1);
    impang0 = l0xi * b0->InverseInertiaTensor();
    impang1 = l1xi * b1->InverseInertiaTensor();
    offset = implin0 + C3Vector::Cross(impang0, local0);
    offset -= implin1 + C3Vector::Cross(impang1, local1);
    const float denom = C3Vector::Dot(offset, dir);
    imps = 1.0f / denom;
    implin0 *= imps;
    impang0 *= imps;
    implin1 *= imps;
    impang1 *= imps;
    offset *= imps;
    momlin = imps;
    momang = (b0->Mass() * l0xi.Mag() + b1->Mass() * l1xi.Mag()) * imps;
    percent = 0.0f;
    df = u;
    fricdist = f;
    linfric0 = angfric0 = C3Vector(0.0f);
    linfric1 = angfric1 = C3Vector(0.0f);
}
}

namespace NRadEngine {
void SPhEffBdrContact::Project()
{
    b0->vlin_ -= percent * implin0;
    b0->vang_ -= percent * impang0;
    b1->vlin_ -= percent * implin1;
    b1->vang_ -= percent * impang1;
    C3Vector vel0 = b0->vlin_ + C3Vector::Cross(b0->vang_, local0);
    C3Vector vel1 = b1->vlin_ + C3Vector::Cross(b1->vang_, local1);
    C3Vector rvel = vel0 - vel1;
    percent = CMath::Max(dist - C3Vector::Dot(rvel, dir), 0.0f);
    percent *= k;
    b0->vlin_ += percent * implin0;
    b0->vang_ += percent * impang0;
    b1->vlin_ += percent * implin1;
    b1->vang_ += percent * impang1;
    if (df > 0.0f) {
        b0->vlin_ -= linfric0;
        b0->vang_ -= angfric0;
        b1->vlin_ -= linfric1;
        b1->vang_ -= angfric1;
        vel0 = b0->vlin_ + C3Vector::Cross(b0->vang_, local0);
        vel1 = b1->vlin_ + C3Vector::Cross(b1->vang_, local1);
        rvel = vel0 - vel1;
        rvel -= C3Vector::Dot(rvel, dir) * dir;
        const C3Vector offfric = fricdist - rvel;
        const float offfricmag = offfric.Mag();
        if (offfricmag > FLT_EPSILON) {
            const C3Vector fdir = offfric / offfricmag;
            linfric0 = fdir * b0->InverseMass();
            linfric1 = -fdir * b1->InverseMass();
            angfric0 = C3Vector::Cross(local0, linfric0) * b0->InverseInertiaTensor();
            angfric1 = C3Vector::Cross(local1, linfric1) * b1->InverseInertiaTensor();
            C3Vector fd = linfric0 + C3Vector::Cross(angfric0, local0);
            fd -= linfric1 + C3Vector::Cross(angfric1, local1);
            const float fdmag = C3Vector::Dot(fd, fdir);
            const float maxfric = fdmag * percent * imps * df;
            const float scale = CMath::Min(offfricmag, maxfric) / fdmag;
            linfric0 *= scale;
            angfric0 *= scale;
            linfric1 *= scale;
            angfric1 *= scale;
            b0->vlin_ += linfric0;
            b0->vang_ += angfric0;
            b1->vlin_ += linfric1;
            b1->vang_ += angfric1;
        } else {
            linfric0 = angfric0 = C3Vector(0.0f);
            linfric1 = angfric1 = C3Vector(0.0f);
        }
    }
}
}

namespace NRadEngine {
void CPhSphereCollCand::EvaluateFieldParticleStatic(CPhBody *owner, SPhFieldCand *against, unsigned __int64 i) {
    const C3Vector &p = owner->particles[i].p;
    C3Vector goal = p;
    if (CGeoMath::ResolvePointInSweptSphere(against->from, against->to, goal, owner->data.geo.sphere->sphradius)) {
        goal -= p;
        float mag = goal.Mag();
        if (mag > 1.1920929e-07f) {
            goal *= 1.0f / mag;
            uniconts.Grow(SPhEffUniContact(owner, p, C3Vector(0.0f), 0.0f, goal, mag, 0.5f, 0xffffffff));
        }
    }
}
}

namespace NRadEngine {
void CPhSphereCollCand::EvaluateEffectContact(CPhZone *zone, CPhBody *owner, CPhBody *against, const C3Vector &pq, const C3Vector &pp, const C3Vector &qn, float qd,
                                              float r)
{
    const C3Vector ownvel = pp - pq;
    const C3Vector agvel = C3Vector::Cross(against->avel_, pp - against->comp) + against->lvel_;
    const C3Vector vel = ownvel - agvel;
    C3Vector tvel(0.0f);
    float toc_, tvlen;
    Tangential(vel, qn, toc_, tvel, tvlen);
    toc_ = CMath::Abs(toc_);
    const float d = r - qd;
    const C3Vector off = d * qn;
    float s = toc_ > FLT_EPSILON ? d / toc_ : 0.0f;
    s = CMath::Saturate(s);
    const C3Vector ffp = pp + off;
    const C3Vector pfr = toc_ > FLT_EPSILON ? ffp - tvel * tvlen * s : ffp;
    float sf, df;
    Friction(zone, owner, against, 1.0f, sf, df);
    if (owner->HasMotion()) {
        if (against->HasMotion())
            bdrconts.Grow(SPhEffBdrContact(owner, against, pp, ffp, pfr - ffp, df, qn, d, 0.9f));
        else
            uniconts.Grow(SPhEffUniContact(owner, pp, pfr - ffp, df, qn, d, 0.9f, 0xffffffff));
    } else {
        RAD_ASSERT(against->HasMotion());
        uniconts.Grow(SPhEffUniContact(against, ffp, ffp - pfr, df, -qn, d, 0.9f, 0xffffffff));
    }
}
}

namespace NRadEngine {
unsigned int CPhSphereCollCand::EvaluateEffectParticle(CPhBody *owner, CPhBody *against, unsigned __int64 i)
{
    const C3Vector &pp = owner->particles[i].p;
    const C3Vector &pq = owner->particleqs[i].q;
    const CGrid3D &grid = against->Geo().Sphere().sphgrid;
    CPhZone &zone = owner->ItemZone();
    const C3Vector sp = pp * against->dfmap_;
    const SPhGeoSphere &geos = owner->Geo().Sphere();
    float ownradius = geos.sphradius + against->Geo().Sphere().sphpadding;
    const float biasradius = ownradius + 0.02f;
    C3Vector qn(0.0f);
    const float qd = grid.SampleAnywhere(sp, qn, 1.0f, 0);
    if (qd >= biasradius)
        return 1;
    if (qd == INFINITY)
        return 0;
    qn *= against->dfinvmap_.As33Matrix();
    qn.Normalize();
    if (owner->Geo().SphNonuniform()) {
        C33Matrix rotinv;
        ToRotationInv_(owner->orient * owner->Geo().Sphere().porient[i], rotinv);
        const C3Vector sn = qn * rotinv;
        const C3Vector &scale = owner->Geo().Sphere().sphscale;
        const float rad = CMath::InvSqrt((sn / scale).SquaredMag()) * owner->Geo().Sphere().sphradius;
        ownradius = rad + against->Geo().Sphere().sphpadding;
    }
    EvaluateEffectContact(&zone, owner, against, pq, pp, qn, qd, ownradius);
    return 1;
}
}

namespace NRadEngine {
unsigned int CPhSphereCollCand::EvaluateEffectTree(CPhBody *owner, CPhBody *against, const CSphere &s, unsigned __int64 nodeidx, unsigned __int64 depth)
{
    const SPhSphereTreeNode &node = owner->Geo().Sphere().sphnodes[nodeidx];
    CSphere bounds = node.bounds;
    bounds.c *= owner->geotoworld;
    unsigned int success = 1;
    if (s.Intersects(bounds)) {
        const unsigned int isleaf = node.IsLeaf();
        for (unsigned __int64 i = node.Begin(), end = i + node.Count(); i != end; ++i) {
            if (isleaf)
                success = EvaluateEffectParticle(owner, against, i);
            else
                success = EvaluateEffectTree(owner, against, s, i, depth + 1);
        }
    }
    return success;
}
}
namespace NRadEngine {

void CPhSphereCollCand::EvaluateStaticTriangle(unsigned __int64 pidx, unsigned __int64 tidx)
{
    C3Vector &partp = owner->particles[pidx].p;
    const C3Vector &partq = owner->particleqs[pidx].q;
    CPhZone &zone = owner->ItemZone();
    const CPhTriangle &tr = against.body->Geo().Full().triangles[tidx];
    const float sphrad = owner->Geo().Sphere().sphradius;
    float toc;
    C3Vector poc(false), nrm(false);
    C3Vector qpos = partq;
    const C3Vector v_ = partp - partq;
    C3Vector sweep = v_;
    const C3Vector &t0q = against.body->particleqs[tr.p0].q;
    const C3Vector &t1q = against.body->particleqs[tr.p1].q;
    const C3Vector &t2q = against.body->particleqs[tr.p2].q;
    C3Vector t0p = against.body->particles[tr.p0].p;
    C3Vector t1p = against.body->particles[tr.p1].p;
    C3Vector t2p = against.body->particles[tr.p2].p;
    if (against.body->DynamicMode() && against.body->motionready == 0) {
        const float t = (zone.iter_ + 1.0f) / zone.itercount_;
        t0p = CMath::Lerp(t, t0q, t0p);
        t1p = CMath::Lerp(t, t1q, t1p);
        t2p = CMath::Lerp(t, t2q, t2p);
        const C3Vector ofx = t1q - t0q;
        const C3Vector ofy = t2q - t0q;
        const C3Vector ofz = C3Vector::Cross(ofx, ofy);
        const C3Vector nfx = t1p - t0p;
        const C3Vector nfy = t2p - t0p;
        const C3Vector nfz = C3Vector::Cross(nfx, nfy);
        const C34Matrix oldframe(ofx.x, ofy.x, ofz.x, ofx.y, ofy.y, ofz.y, ofx.z, ofy.z, ofz.z, -C3Vector::Dot(t0q, ofx), -C3Vector::Dot(t0q, ofy),
                                 -C3Vector::Dot(t0q, ofz));
        const C34Matrix newframe(nfx.x, nfy.x, nfz.x, nfx.y, nfy.y, nfz.y, nfx.z, nfy.z, nfz.z, -C3Vector::Dot(t0p, nfx), -C3Vector::Dot(t0p, nfy),
                                 -C3Vector::Dot(t0p, nfz));
        const float det = newframe.Determinant();
        if (det > 4.0f * FLT_EPSILON)
            qpos = partq * oldframe * newframe.Inverse(det);
        sweep = partp - qpos;
    }
    if (owner->Geo().SphNonuniform()) {
        C33Matrix tosphere, fromsphere, nfromsphere;
        ToRotationInv_(owner->orient * owner->Geo().Sphere().porient[pidx], tosphere);
        fromsphere = tosphere.Transpose();
        const C3Vector &scale = owner->Geo().Sphere().sphscale;
        const C3Vector iscale(1.0f / scale.x, 1.0f / scale.y, 1.0f / scale.z);
        tosphere.Row0() *= iscale;
        tosphere.Row1() *= iscale;
        tosphere.Row2() *= iscale;
        fromsphere.Row0() *= scale.x;
        fromsphere.Row1() *= scale.y;
        fromsphere.Row2() *= scale.z;
        nfromsphere = tosphere.Transpose();
        if (!CGeoMath::SweptSphereTriangleCollision(t0p * tosphere, t1p * tosphere, t2p * tosphere, qpos * tosphere, sweep * tosphere, sphrad, toc, poc, nrm))
            return;
        poc *= fromsphere;
        nrm *= nfromsphere;
        nrm.Normalize();
    } else {
        if (!CGeoMath::SweptSphereTriangleCollision(t0p, t1p, t2p, qpos, sweep, sphrad, toc, poc, nrm))
            return;
    }
    const float startdepth = C3Vector::Dot(qpos, nrm);
    const float goaldepth = C3Vector::Dot(poc, nrm);
    toc = CMath::Saturate(toc);
    poc = C3Vector::Lerp(toc, partq, partp);
    float curdepth = C3Vector::Dot(poc, nrm);
    if (curdepth > goaldepth)
        curdepth = goaldepth;
    if (curdepth > startdepth)
        curdepth = startdepth;
    C3Vector rvel = v_;
    if (against.body->DynamicMode() && against.body->motionready == 0) {
        const C3Vector tp = poc - C3Vector::Dot(poc - t0p, nrm) * nrm;
        float tu, tv, tw;
        CGeoMath::Barycentrics(tp, t0p, t1p, t2p, tu, tv, tw);
        const C3Vector tq = t0q * tu + t1q * tv + t2q * tw;
        rvel = v_ + tq - tp;
    }
    if (C3Vector::Dot(rvel, C3Vector::Cross(t0p, t1p, t2p)) > 0.0f)
        return;
    float toc_, tvlen;
    C3Vector tvel(0.0f);
    Tangential(rvel, nrm, toc_, tvel, tvlen);
    toc_ = -CMath::Abs(toc_);
    const float s = 1.0f - toc;
    float sf, df;
    if (zone.opts1.emergency1) {
        Friction(&zone, owner, against.body, -toc_, sf, df);
        if (tvlen < sf)
            df = tvlen;
        const float f = CMath::Min(df, tvlen);
        RAD_ASSERT(f >= 0.0f);
        const C3Vector resid = toc_ * nrm + f * tvel;
        const C3Vector remain = v_ - resid;
        C3Vector off = poc + remain * s - partp;
        off += (goaldepth - curdepth) * nrm + ResolutionBias(nrm);
        partp += off;
    } else {
        Friction(&zone, owner, against.body, 1.0f, sf, df);
        uniconts.Grow(SPhEffUniContact(owner, partp, -tvel * tvlen * s, df, nrm, -toc_ * s, 1.0f, (unsigned int)tidx));
    }
}
}

namespace NRadEngine {
static NRadEngine::C3Vector Transform(const NRadEngine::C3Vector &v, const NRadEngine::C34Matrix &m) {
    return NRadEngine::C3Vector(
        v.y * m.b0 + v.x * m.a0 + v.z * m.c0 + m.d0,
        v.x * m.a1 + v.y * m.b1 + v.z * m.c1 + m.d1,
        v.x * m.a2 + v.y * m.b2 + v.z * m.c2 + m.d2);
}

void CPhSphereCollCand::EvaluateStaticTree(unsigned __int64 nodeidx, const C3Vector *parts, const CPlane &plane, unsigned __int64 tri) {
    const SPhSphereTreeNode &node = owner->Geo().Sphere().sphnodes[nodeidx];
    C3Vector qcenter = node.bounds.c * owner->qgeotoworld;
    C3Vector gcenter = node.bounds.c * owner->geotoworld;
    CSphere sphere((gcenter + qcenter) * 0.5f, (gcenter - qcenter).Mag() * 0.5f + node.bounds.r);
    if (plane.DistSigned(sphere.c) > sphere.r)
        return;
    unsigned int isleaf = node.IsLeaf();
    unsigned __int64 i = node.Begin();
    unsigned __int64 end = i + node.Count();
    for (; i != end; ++i) {
        if (isleaf)
            EvaluateStaticTriangle(i, tri);
        else
            EvaluateStaticTree(i, parts, plane, tri);
    }
}
}

namespace NRadEngine {
void CPhSphereCollCand::EvaluateField()
{
    if (!owner->pdop.Intersects(against.field->hull))
        return;
    for (unsigned __int64 i = 0, count = owner->particles.Used(); i < count; ++i)
        EvaluateFieldParticleStatic(owner, against.field, i);
}
}

namespace NRadEngine {
void CPhSphereCollCand::EvaluateEffect()
{
    if (EffectSphereConvexSeparation(*owner, *against.body))
        return;
    if (!owner->pdop.Intersects(against.body->pdop))
        return;
    CSphere abounds = against.body->Geo().Sphere().sphnodes[0].bounds;
    CSphere obounds = owner->Geo().Sphere().sphnodes[0].bounds;
    abounds.r += against.body->Geo().Sphere().sphpadding;
    obounds.r += owner->Geo().Sphere().sphpadding;
    abounds.c *= against.body->geotoworld;
    obounds.c *= owner->geotoworld;
    EvaluateEffectTree(owner, against.body, abounds, 0, 0);
    EvaluateEffectTree(against.body, owner, obounds, 0, 0);
}
}

namespace NRadEngine {
void CPhSphereCollCand::EvaluateStatic()
{
    const CKDop<3> adop = !against.body->StaticMultibody() ? against.body->dop : against.body->StaticMultibodyHull_(against.body->StaticMultibodyTriangle(t0));
    const CKDop<3> idop = CKDop<3>::Intersection(owner->dop, adop);
    if (!idop.Valid())
        return;
    const unsigned int emergency1 = owner->ItemZone().opts1.emergency1;
    CPhPagedTableAccess<unsigned short> titer(tris);
    while (titer.Next()) {
        const unsigned __int64 tri = titer.Current();
        const CPhTriangle &t = against.body->Geo().Full().triangles[tri];
        const C3Vector parts[3] = {against.body->particles[t.p0].p, against.body->particles[t.p1].p, against.body->particles[t.p2].p};
        if (emergency1) {
            for (unsigned __int64 i = 0; i < owner->particles.Used(); ++i)
                EvaluateStaticTriangle(i, tri);
        } else {
            const CPlane plane(parts[0], parts[1], parts[2]);
            EvaluateStaticTree(0, parts, plane, tri);
        }
    }
}
}

namespace NRadEngine {
CPhSphereCollCand::CPhSphereCollCand(CPhBody *owner, CPhBody *against, unsigned short t0_, unsigned short tc_)
    : owner(owner), depcount(0), waitcount(0), dependencies(0), flags(0), tris(0), uniconts(0), bdrconts(0), t0(t0_), tc(tc_)
{
    if (tc == 0xffff)
        tc = (unsigned short)against->NumSurfaceTriangles();
    this->against.body = against;
    dependents[0] = dependents[1] = 0;
    info.avgsum = 0.0f;
}
}

namespace NRadEngine {
CPhSphereCollCand::CPhSphereCollCand(CPhBody *owner, SPhFieldCand *against) : owner(owner), depcount(0), waitcount(0), dependencies(0), flags(4) {
    info.avgsum = 0.0f;
    this->against.field = against;
    dependents[0] = dependents[1] = nullptr;
}
}

namespace NRadEngine {
void CPhSphereCollCand::InitializeTriangles()
{
    RAD_ASSERT(against.body->PackedSphereEffect() == false);
    CPhZone &zone = owner->ItemZone();
    tris.Reset(&zone.pages1);
    flags.Set(2);
    for (unsigned __int64 i = t0; i < tc; ++i) {
        const SPhTriTaggedDOP &tagged = against.body->ttridops[i];
        volatile RAD_LONG &lock = against.body->ttridoplocks[i];
        if (!against.body->HasTriDOP(i, zone.broad->ftag)) {
#ifdef LEQ_ANDROID
            for (unsigned int tries = 0; !CSysThread::AtomicUpdateVariable32(&lock, 0, 1);)
                ::NLeq::WaitABit(tries);  // the thread that holds it may have lost its core
#else
            while (!CSysThread::AtomicUpdateVariable32(&lock, 0, 1)) {
            }
#endif
            against.body->ComputeTriDOP(i, zone.broad->ftag);
            lock = 0;
        } else {
#ifdef LEQ_ANDROID
            __atomic_thread_fence(__ATOMIC_ACQUIRE);  // the tag was read first: without this an arm64 core may use an older value of the lock
            for (unsigned int tries = 0; lock;)
                ::NLeq::WaitABit(tries);
#else
            while (lock) {
            }
#endif
        }
        if (owner->dop.Intersects(tagged.dop))
            tris.Grow((unsigned short)i);
    }
}
}

namespace NRadEngine {
void CPhSphereCollCand::AddDependent(CPhSphereCollCand *cand) {
    dependents[depcount] = cand;
    ++depcount;
    ++cand->waitcount;
    ++cand->dependencies;
}
}

namespace NRadEngine {
void CPhSphereCollCand::Evaluate()
{
    CPhZone &zone = owner->ItemZone();
    uniconts.Reset(&zone.pages0);
    bdrconts.Reset(&zone.pages0);
    if (flags.True(4))
        EvaluateField();
    else if (flags.True(2))
        EvaluateStatic();
    else if (!zone.opts1.emergency1)
        EvaluateEffect();
    flags.SetTo(1, bdrconts.Used() || uniconts.Used());
}
}

namespace NRadEngine {
void SPhSphereCollCandProjectTask::Main() { cand->Project(recordcollision); }

void CPhSphereCollCand::Project(unsigned int recordcollision)
{
    CPhZone *z = &owner->ItemZone();
    dependencies = waitcount;
    const float elapsed_ = z->SubstepCurrentElapsedsInv();
    if (recordcollision)
        info.tri = 0xffffffff;
    if (flags.True(1)) {
        CPhPagedTableAccess<SPhEffBdrContact> biter(bdrconts);
        while (biter.Next()) {
            SPhEffBdrContact &cont = biter.Current();
            cont.Project();
            if (recordcollision) {
                const float weight = cont.LinearMomentum() * elapsed_;
                const C3Vector p0 = cont.b0->comp + cont.local0;
                const C3Vector p1 = cont.b1->comp + cont.local1;
                const C3Vector p0vel = cont.b0->ivl_ + C3Vector::Cross(cont.b0->iva_, cont.local0);
                const C3Vector p1vel = cont.b1->ivl_ + C3Vector::Cross(cont.b1->iva_, cont.local1);
                info.avgpoc += (p0 + p1) * 0.5f * weight;
                info.avgnrm += cont.dir * weight;
                info.avgclv += (p0vel - p1vel) * weight;
                info.avgsum += weight;
            }
        }
        CPhPagedTableAccess<SPhEffUniContact> uiter(uniconts);
        while (uiter.Next()) {
            SPhEffUniContact &cont = uiter.Current();
            cont.Project();
            if (recordcollision) {
                const float weight = cont.LinearMomentum();
                const C3Vector p = cont.b->comp + cont.local;
                const C3Vector pvel = cont.b->ivl_ + C3Vector::Cross(cont.b->iva_, cont.local);
                info.avgpoc += p * weight;
                info.avgnrm += cont.dir * weight;
                info.avgclv += pvel * weight;
                info.avgsum += weight;
                info.tri = cont.triangle;
            }
        }
    }
    if (dependents[1] && CSysThread::AtomicDecrementVariable32(&dependents[1]->dependencies) == 1) {
        SPhSphereCollCandProjectTask task;
        task.recordcollision = recordcollision;
        task.cand = dependents[1];
        PhRunTask(task, &z->effgroup, "ph|zone|effr_project", (ETaskPriority)1);
    }
    if (dependents[0] && CSysThread::AtomicDecrementVariable32(&dependents[0]->dependencies) == 1)
        dependents[0]->Project(recordcollision);
}
}
