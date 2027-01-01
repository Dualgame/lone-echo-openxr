#ifdef LEQ_ANDROID
#include "leq_platform.h"
#endif
#include "engine/libs/physics/cphjoint.h"
#include "physics/cphjoint.h"
#include "numerics/c3vector.h"
#include "numerics/cmath.h"
#include "numerics/cquaternion.h"
#include "numerics/c33matrix.h"
#include "physics/cphbody.h"
#include "physics/cphskeleton.h"
#include "physics/cphzone.h"
#include "physics/cphgeo.h"
#include "physics/data/cphdata.h"
#include "numerics/cgeomath_impl.h"
#include <math.h>
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine {
void CPhJoint::SResolutionJoint::TransformAtCOM(const CQuaternion &rot, const C3Vector &off)
{
    do {} while (0);
    C33Matrix rotmat;
    ToRotation_(rot, rotmat);
    world.T() = (world.T() - com) * rotmat + com + off;
    world.R() = rot * world.R();
    com += off;
    it = C33lMatrix(rotmat.Transpose()) * it * C33lMatrix(rotmat);
    iit = C33lMatrix(rotmat.Transpose()) * iit * C33lMatrix(rotmat);
}
}

namespace NRadEngine {
void CPhJoint::SResolutionJoint::RotateAt(const CQuaternion &rot, const C3Vector &pos)
{
    C33Matrix rotmat;
    ToRotation_(rot, rotmat);
    com = (com - pos) * rotmat + pos;
    world.T() = (world.T() - pos) * rotmat + pos;
    world.R() = rot * world.R();
    it = C33lMatrix(rotmat.Transpose()) * it * C33lMatrix(rotmat);
    iit = C33lMatrix(rotmat.Transpose()) * iit * C33lMatrix(rotmat);
}
}

namespace NRadEngine {
void CPhJoint::SResolutionJoint::RotateJoint(const CQuaternion &rot)
{
    do {} while (0);
    C33Matrix rotmat;
    ToRotation_(rot, rotmat);
    com = (com - world.T()) * rotmat + world.T();
    world.R() = rot * world.R();
    it = C33lMatrix(rotmat.Transpose()) * it * C33lMatrix(rotmat);
    iit = C33lMatrix(rotmat.Transpose()) * iit * C33lMatrix(rotmat);
}
}

namespace NRadEngine {
void CPhJoint::SResolutionJoint::RotateAtCOM(const CQuaternion &rot)
{
    do {} while (0);
    C33Matrix rotmat;
    ToRotation_(rot, rotmat);
    world.T() = (world.T() - com) * rotmat + com;
    world.R() = rot * world.R();
    it = C33lMatrix(rotmat.Transpose()) * it * C33lMatrix(rotmat);
    iit = C33lMatrix(rotmat.Transpose()) * iit * C33lMatrix(rotmat);
}
}

namespace NRadEngine {
void CPhJoint::SResolutionJoint::Translate(const C3Vector &offset)
{
    RAD_ASSERT(canmove);
    com += offset;
    world.T() += offset;
}
}

namespace NRadEngine {
void CPhJoint::SResolutionJoint::ApplyImpulse(const C3Vector &pos, const C3Vector &imp) {
    C3Vector w = C3Vector::Cross(pos - com, imp);
    C3Vector av(w.x * iit.a0 + w.y * iit.b0 + w.z * iit.c0,
                w.x * iit.a1 + w.y * iit.b1 + w.z * iit.c1,
                w.x * iit.a2 + w.y * iit.b2 + w.z * iit.c2);
    float mag = av.Mag();
    if (mag > 1.1920929e-07f) {
        av *= CMath::ArcTan(mag) / mag;
    }
    CQuaternion rot(0.0f, 0.0f, 0.0f, 0.0f);
    rot.FromAngleAxis(av);
    TransformAtCOM(rot, imp * imass);
}
}

namespace NRadEngine {

void CPhJoint::SResolutionState::ConstrainTranslation()
{
    C3Vector act = c.world.T();
    C3Vector exp = localtranslate * p.world.R() + p.world.T();
    C3Vector delta = exp - act;
    if (p.canmove) {
        if (c.canmove) {
            const C3Vector imp = CGeoMath::ClosingImpulse(act, exp, c.com, p.com, c.imass, p.imass, c.iit, p.iit);
            c.ApplyImpulse(act, imp);
            p.ApplyImpulse(exp, -imp);
        } else {
            const C3Vector imp = CGeoMath::ClosingImpulse(exp, -delta, p.com, p.imass, p.iit);
            p.ApplyImpulse(exp, imp);
        }
    } else {
        const C3Vector imp = CGeoMath::ClosingImpulse(act, delta, c.com, c.imass, c.iit);
        c.ApplyImpulse(act, imp);
    }
    act = c.world.T();
    delta = localtranslate * p.world.R() + p.world.T() - act;
    if (p.canmove) {
        if (c.canmove) {
            const float totmass = 1.0f / (p.imass + c.imass);
            c.Translate(delta * c.imass * totmass);
            p.Translate(-delta * p.imass * totmass);
        } else {
            p.Translate(-delta);
        }
    } else {
        c.Translate(delta);
    }
    localorient = p.world.R().Conjugate() * c.world.R();
}
}

namespace NRadEngine {
void CPhJoint::SResolutionState::ConstrainOrientationAtJoint(const CQuaternion &newlocal, unsigned int rigid)
{
    CQuaternion act = c.world.R();
    CQuaternion exp = p.world.R() * newlocal;
    CQuaternion delta = exp * act.Conjugate();
    if (delta.w < 0.0f)
        delta = -delta;
    C3Vector torque(0.0f);
    delta.ToAngleAxis(torque);
    C3Vector jpos = c.world.T();
    if (p.canmove) {
        if (c.canmove) {
            float cmass_ = 1.0f / c.mass;
            float cmass = 1.0f;
            float pmass = p.mass * cmass_;
            float totmass = cmass + pmass;
            float itotmass = 1.0f / totmass;
            C3Vector totcom = (c.com * cmass + p.com * pmass) * itotmass;
            C33lMatrix cit = c.it * cmass_;
            C33lMatrix pit = p.it * cmass_;
            CGeoMath::OffsetInertiaTensor(cit, jpos - c.com, cmass);
            CGeoMath::OffsetInertiaTensor(pit, jpos - p.com, pmass);
            C33lMatrix ciit;
            C33lMatrix piit;
            CGeoMath::InverseTensor(ciit, cit);
            CGeoMath::InverseTensor(piit, pit);
            C3Vector avc = torque * ciit;
            C3Vector avp = (C3Vector)(torque * piit);
            float total = (avc + avp).Mag();
            if (total < 1.1920929e-07f)
                return;
            float scale = torque.Mag() / total;
            c.RotateJoint(CQuaternion::QFromAngleAxis(avc * scale));
            p.RotateAt(CQuaternion::QFromAngleAxis(-avp * scale), jpos);
            C3Vector newcom = (C3Vector)((c.com * cmass + p.com * pmass) * itotmass);
            C3Vector offset = totcom - newcom;
            c.Translate(offset);
            p.Translate(offset);
        } else if (rigid) {
            p.RotateAt(delta.Conjugate(), jpos);
        } else {
            C33lMatrix pit = p.it;
            CGeoMath::OffsetInertiaTensor(pit, jpos - p.com, p.mass);
            C33lMatrix piit;
            CGeoMath::InverseTensor(piit, pit);
            C3Vector av = -torque * piit;
            float total = av.Mag();
            if (total < 1.1920929e-07f) {
                p.RotateAt(-delta, jpos);
                return;
            }
            float scale = torque.Mag() / total;
            p.RotateAt(CQuaternion::QFromAngleAxis(av * scale), jpos);
        }
    } else {
        RAD_ASSERT(c.canmove);
        if (rigid) {
            c.RotateJoint(delta);
        } else {
            C33lMatrix cit = c.it;
            CGeoMath::OffsetInertiaTensor(cit, jpos - c.com, c.mass);
            C33lMatrix ciit;
            CGeoMath::InverseTensor(ciit, cit);
            C3Vector av = torque * ciit;
            float total = av.Mag();
            if (total < 1.1920929e-07f) {
                c.RotateJoint(delta);
                return;
            }
            float scale = torque.Mag() / total;
            c.RotateJoint(CQuaternion::QFromAngleAxis(av * scale));
        }
    }
    localorient = p.world.R().Conjugate() * c.world.R();
}
}

namespace NRadEngine {
void CPhJoint::SResolutionState::ConstrainOrientationAtCOM(const CQuaternion &rot)
{
    const CQuaternion act = c.world.R();
    const CQuaternion exp = p.world.R() * rot;
    CQuaternion delta = exp * act.Conjugate();
    if (delta.w < 0.0f)
        delta = CQuaternion(-delta);
    C3Vector omega(0.0f);
    delta.ToAngleAxis(omega);
    if (p.canmove) {
        if (c.canmove) {
            const C3Vector avc = omega * c.iit;
            const C3Vector avp = omega * p.iit;
            const float mag = (avc + avp).Mag();
            if (mag < 1.1920929e-07f)
                return;
            const float k = omega.Mag() / mag;
            c.RotateAtCOM(CQuaternion::QFromAngleAxis(avc * k));
            p.RotateAtCOM(CQuaternion::QFromAngleAxis(-avp * k));
        } else {
            const C3Vector av = -omega * p.iit;
            const float mag = av.Mag();
            if (mag < 1.1920929e-07f)
                return;
            const float k = omega.Mag() / mag;
            p.RotateAtCOM(CQuaternion::QFromAngleAxis(av * k));
        }
    } else {
        const C3Vector av = omega * c.iit;
        const float mag = av.Mag();
        if (mag < 1.1920929e-07f)
            return;
        const float k = omega.Mag() / mag;
        c.RotateAtCOM(CQuaternion::QFromAngleAxis(av * k));
    }
    localorient = p.world.R().Conjugate() * c.world.R();
}
}

namespace NRadEngine {
void CPhJoint::Translate_(const C3Vector &offset) {
    defworld.T() += offset;
    world.T() += offset;
}
}

namespace NRadEngine {
float CPhJoint::BodyToJointK(const CPhBody *body) const {
    if (!body || !body->Active() || !body->ConstraintsEnabled() || body->EffectBody() || body->EarlyFailure())
        return 0.0f;
    if (skeleton->data.type == 1)
        return body->JointConstraints() ? body->JointConstraintsK() : 0.0f;
    return body->ExtConstraints() ? body->ExtConstraintsK() : 0.0f;
}
}

namespace NRadEngine {
inline float CPhJoint::JointToBodyK(const CPhBody *b) const
{
    if (!b || !b->Active() || !b->ConstraintsEnabled())
        return 0.0f;
    if (skeleton->data.type == 1)
        return b->SkinConstraints() ? b->SkinConstraintsK() : 0.0f;
    return b->ExtConstraints() ? b->ExtConstraintsK() : 0.0f;
}
}

namespace NRadEngine {
CTransfQ CPhJoint::ParentFrame() const
{
    const CPhJoint *parent = Parent();
    CPhBody *drive = driver.ResolveBody();
    if (parent) {
        return parent->world;
    } else if (drive) {
        if (drive->PolarizationK() == 1.0f)
            return CTransfQ(drive->ParticleImmediate(drive->pidx), drive->Polarization(), 1.0f);
        else
            return CTransfQ(drive->ParticleImmediate(drive->pidx), drive->OrientImmediate(), 1.0f);
    } else if (data->parentidx == SPhJointData::kWorld) {
        CTransfQ result = data->world;
        result.Append(defworld);
        return result;
    } else {
        return defworld;
    }
}
}

namespace NRadEngine {

void CPhJoint::FindParticipatingClusters()
{
    priority = -INFINITY;
    clustidx.SetUsed(0, 0);
    flags.Clear(0xfbc);
    for (unsigned int i = 0; i < data->clustercount; ++i) {
        const unsigned int index = i + data->firstcluster;
        const CPhBody *b = skeleton->bodies[skeleton->data.clusters[index].bodyidx].ResolveBody();
        if (!b)
            continue;
        do {} while (0);
        if (b->EffectBody() || b->EarlyFailure())
            flags.Set(0x20);
        else
            flags.Set(0x10);
        if (!b->Active() || !b->ConstraintsEnabled())
            continue;
        const float jk = JointToBodyK(b);
        if (jk != 0.0f) {
            if (b->Asleep())
                flags.Set(0x200);
            if (b->EffectBody() || b->EarlyFailure())
                flags.Set(8);
            else
                flags.Set(4);
        }
        if (skeleton->Simulates() && BodyToJointK(b) != 0.0f) {
            const float bodypriority = b->StaticMode() ? INFINITY : b->Priority();
            if (bodypriority > priority) {
                priority = bodypriority;
                clustidx.SetUsed(0, 0);
            }
            if (bodypriority == priority)
                clustidx.Grow(index);
        }
    }
}
}

namespace NRadEngine {
void CPhJoint::UpdateFlags() {
    const CPhBody *pdriver = driver.ResolveBody();
    flags.SetTo(2, pdriver && pdriver->Active(), 0);
    unsigned int simulates = skeleton->flags.True(1);
    if (skeleton->flags.True(2) && ks == 1.0f && kt == 1.0f && kr == 1.0f) {
        flags.Set(0x80);
        priority = INFINITY;
    } else if (clustidx.Used() == 0) {
        simulates = 0;
        priority = -INFINITY;
    }
    flags.SetTo(1, simulates, 0);
    flags.Clear(0x1000);
}
}

namespace NRadEngine {
void CPhJoint::UpdateDefinition()
{
    const CPhZone &z = skeleton->ItemZone();
    const unsigned int unitmass = z.ForceUnitMass();
    const unsigned __int64 used = clustidx.Used();
    clustmass.RemoveAll();
    float defmass = 0.0f;
    comdef = C3Vector(0.0f);
    const CPhBody *pdriver = driver.ResolveBody();
    if (pdriver && pdriver->Warped())
        flags.Set(0x800);
    for (unsigned __int64 i = 0; i < used; ++i) {
        const unsigned __int64 index = clustidx[i];
        const SPhClusterData &c = skeleton->data.clusters[index];
        CPhBody *b = skeleton->bodies[c.bodyidx].ResolveBody();
        RAD_ASSERT(b);
        if (b->Warped() || b->data.flags2.True(0x80000000u))
            flags.Set(0x800);
        if (b->StaticMode()) {
            priority = INFINITY;
            flags.Set(0x400);
        }
        const float bk = BodyToJointK(b);
        RAD_ASSERT(bk != 0.0f);
        float geomass = (unitmass ? 1.0f : b->StaticMode() ? b->DefMass() : b->Mass()) * bk;
        const C3Vector clustcom = (c.com - defjoint.T()) * b->GoalScale() + defjoint.T();
        if (c.bindcount) {
            const float *weights = &b->Geo().Full().clweights[c.firstbind];
            float sum = 0.0f;
            for (unsigned __int64 weightidx = 0; weightidx < c.bindcount; ++weightidx) {
                const float weight = weights[weightidx];
                sum += weight;
                if (weight != 1.0f)
                    flags.Set(0x100);
            }
            geomass *= sum / b->particles.Used();
        }
        clustmass.Grow(geomass);
        defmass += geomass;
        comdef += geomass * clustcom;
    }
    if (defmass > 1.1920929e-07f) {
        const float imass = 1.0f / defmass;
        comdef *= imass;
        offset = defjoint.T() - comdef;
        if (skeleton->WillShapeMatch()) {
            comrig = C3Vector(0.0f);
            for (unsigned __int64 i = 0, clustcount = clustidx.Used(); i < clustcount; ++i) {
                const SPhClusterData &c = skeleton->data.clusters[clustidx[i]];
                const CPhBody *b = skeleton->bodies[c.bodyidx].ResolveBody();
                const SPhGeoFull &geof = b->Geo().Full();
                const unsigned short *indices = c.bindcount ? &geof.clindices[c.firstbind] : 0;
                const float *weights = c.bindcount ? &geof.clweights[c.firstbind] : 0;
                const CGeoMath::SCluster cluster(c.bindcount, indices, weights);
                comrig += CGeoMath::CenterOfMassParticle(b->SkinRange(), cluster) * clustmass[i];
            }
            comrig *= imass;
        } else {
            itdef = C33lMatrix(0.0);
            iitdef = C33lMatrix(0.0);
            for (unsigned __int64 i = 0, clustcount = clustidx.Used(); i < clustcount; ++i) {
                const SPhClusterData &c = skeleton->data.clusters[clustidx[i]];
                const CPhBody *b = skeleton->bodies[c.bodyidx].ResolveBody();
                const SPhGeoFull &geof = b->Geo().Full();
                const unsigned short *indices = c.bindcount ? &geof.clindices[c.firstbind] : 0;
                const float *weights = c.bindcount ? &geof.clweights[c.firstbind] : 0;
                const CGeoMath::SCluster cluster(c.bindcount, indices, weights);
                C33lMatrix m;
                CGeoMath::InertiaTensorParticle(m, comdef, b->DefRange(), cluster);
                itdef += m * clustmass[i] * b->GoalScale() * b->GoalScale();
            }
            CGeoMath::InverseTensor(iitdef, itdef);
        }
    } else {
        flags.Clear(1);
    }
}
}

namespace NRadEngine {
CPhJoint::CPhJoint()
    : clustidx(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())), clustmass(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr())),
      mass(1.0f), imass(1.0f), priority(0.0f), com(0.0f), comdef(0.0f), comrig(0.0f), offset(0.0f), flags(0), jointidx(0xffffffff),
      kt(0.0f), kr(0.0f), ks(0.0f), sfric(0.0f), dfric(0.0f), angles(0.0f), skeltarg(kEmptySymbol), skeleton(0), driver(kEmptySymbol),
      parent(0), sibling(0), child(0), lin(0.0f), ang(0.0f)
{
}
}

namespace NRadEngine {
void CPhJoint::Setup(const SPhJointData *data_, const CPhTarget &skeleton_, unsigned int jointidx_, const CPhTarget &driver_, CPhJoint *parent_, const CTransfQ &xform)
{
    data = data_;
    flags = 0;
    clustidx.Reserve(data->clustercount);
    clustmass.Reserve(data->clustercount);
    skeltarg = skeleton_;
    skeleton = skeltarg.ResolveSkeleton();
    driver = driver_;
    parent = parent_;
    sibling = 0;
    child = 0;
    jointidx = jointidx_;
    depth = parent ? parent->depth + 1 : 0;
    kt = data->kt;
    kr = data->kr;
    ks = data->ks;
    sfric = data->sfric;
    dfric = data->dfric;
    angles = data->angles;
    defworld = xform;
    defjoint = data->world;
    deflocal = driver.ResolveBody() ? data->local
        : parent ? CTransfQ::CalcLocal(parent->defjoint, defjoint)
        : data->parentidx == SPhJointData::kWorld ? CTransfQ() : defjoint;
    if (0.0f > deflocal.R().w)
        deflocal.R() = CQuaternion(-deflocal.R());
    local = deflocal;
    desired = local;
    orient = local.R();
    world = data->world;
    world.Append(defworld);
    sum = 0.0f;
    lin = ang = C3Vector(0.0f);
    skeleton = skeltarg.ResolveSkeleton();
    FindParticipatingClusters();
    UpdateFlags();
    UpdateDefinition();
}
}

namespace NRadEngine {
void CPhJoint::Reset() {
    clustidx.Reset();
    clustmass.Reset();
}
}

namespace NRadEngine {
inline unsigned int CPhJoint::HasParent() const { return data->parentidx == SPhJointData::kWorld || parent || driver.ResolveBody(); }

unsigned int CPhJoint::CanResolveWithParent() const
{
    if (!HasParent())
        return 0;
    if (driver.ResolveBody() && skeleton->DetachDrivers())
        return 0;
    if (-INFINITY == priority || (parent && -INFINITY == parent->priority))
        return 0;
    const unsigned int parentcanmove = parent && parent->Simulates() && INFINITY != parent->priority;
    const unsigned int childcanmove = Simulates() && INFINITY != priority;
    return parentcanmove || childcanmove;
}
}

namespace NRadEngine {
void CPhJoint::StartFrame() {
    RAD_ASSERT(skeleton != 0);
    skeleton = skeltarg.ResolveSkeleton();
    FindParticipatingClusters();
    UpdateFlags();
    UpdateDefinition();
}
}

namespace NRadEngine {
void CPhJoint::EndFrame() { orient = local.R(); }
}

namespace NRadEngine {
void CPhJoint::PrepareOrientation(C34Matrix &accumulator, C3Vector comdef, C3Vector com, EComputeFrameMode mode)
{
    for (unsigned __int64 i = 0, clustcount = clustidx.Used(); i < clustcount; ++i) {
        const SPhClusterData &c = skeleton->data.clusters[clustidx[i]];
        const CPhBody *b = skeleton->Bodies()[c.bodyidx].ResolveBody();
        const SPhGeoFull &geof = b->Geo().Full();
        const unsigned short *indices = c.bindcount ? &geof.clindices[c.firstbind] : 0;
        const float *weights = c.bindcount ? &geof.clweights[c.firstbind] : 0;
        const C3Vector *offs = c.bindcount ? &geof.cloffsets[c.firstbind] : &geof.poffsetp[0];
        C34Matrix offt;
        offt.Translate(defjoint.T() - comdef);
        offt.Scale(b->GoalScale());
        offt.Translate(c.com - defjoint.T());
        CGeoMath::PrepareOrientation(accumulator, com, mode == ePrepareConstraint ? b->PRange() : b->SkinRange(),
                                     CGeoMath::SVectors(&offs->x, sizeof(C3Vector), c.bindcount ? c.bindcount : b->NumParticles()), offt,
                                     clustmass[i] * mass, CGeoMath::SCluster(c.bindcount, indices, weights), 0);
    }
}
}

namespace NRadEngine {
void CPhJoint::ComputeCOM(EComputeFrameMode mode)
{
    do {} while (0);
    mass = 0.0f;
    com = C3Vector(0.0f);
    for (unsigned __int64 i = 0, clustcount = clustidx.Used(); i < clustcount; ++i) {
        const SPhClusterData &c = skeleton->data.clusters[clustidx[i]];
        CPhBody *b = skeleton->bodies[c.bodyidx].ResolveBody();
        const SPhGeoFull &geof = b->Geo().Full();
        const unsigned short *indices = c.bindcount ? &geof.clindices[c.firstbind] : 0;
        const float *weights = c.bindcount ? &geof.clweights[c.firstbind] : 0;
        const CGeoMath::SCluster cluster(c.bindcount, indices, weights);
        const C3Vector localcom = CGeoMath::CenterOfMassParticle(mode == ePrepareConstraint ? b->PRange() : b->SkinRange(), cluster);
        const float localmass = clustmass[i];
        mass += localmass;
        com += localcom * localmass;
    }
    do {} while (0);
    imass = 1.0f / mass;
    com *= imass;
}
}

namespace NRadEngine {
void CPhJoint::ComputeFrame(EComputeFrameMode mode)
{
    RAD_ASSERT(Simulates());
    ComputeCOM(mode);
    C34Matrix accumulator(0.0f);
    PrepareOrientation(accumulator, comdef, com, mode);
    const CQuaternion ori = CGeoMath::FinalizeOrientation(accumulator, eigen);
    const CTransfQ bodyframe(com, ori, 1.0f);
    if (mode == ePrepareConstraint) {
        CTransfQ local = defjoint;
        local.T() -= comdef;
        world = CTransfQ::CalcChild(bodyframe, local);
        if (!Static()) {
            if (SoftSkinned()) {
                UpdateInertiaTensor();
            } else {
                C33Matrix rotmat;
                ToRotation_(ori, rotmat);
                C33Matrix rotmatt = rotmat.Transpose();
                it = C33lMatrix(rotmatt) * itdef * C33lMatrix(rotmat);
                iit = C33lMatrix(rotmatt) * iitdef * C33lMatrix(rotmat);
            }
        }
    } else {
        RAD_ASSERT(mode == eComputeDefJoint);
        RAD_ASSERT(!SoftSkinned());
        defjoint = CTransfQ::CalcLocal(bodyframe, world);
        defjoint.T() += comdef;
        defjoint.R().Normalize();
    }
}
}

namespace NRadEngine {
void CPhJoint::ComputePose() {
    if (!skeleton->FullAnim() && !FullAnim() && Simulates()) {
        if (HasParent())
            local = CTransfQ::CalcLocal(ParentFrame(), world);
        else
            local = world;
    } else {
        local = desired;
        if (HasParent())
            world = CTransfQ::CalcChild(ParentFrame(), desired);
        else
            world = local;
    }
    if (local.R().w < 0.0f)
        local.R() = CQuaternion(-local.R());
}
}

namespace NRadEngine {
void CPhJoint::UpdateInertiaTensor()
{
    it = C33lMatrix(0.0);
    iit = C33lMatrix(0.0);
    for (unsigned __int64 i = 0, clustcount = clustidx.Used(); i < clustcount; ++i) {
        const SPhClusterData &c = skeleton->data.clusters[clustidx[i]];
        const CPhBody *b = skeleton->bodies[c.bodyidx].ResolveBody();
        const SPhGeoFull &geof = b->Geo().Full();
        const unsigned short *indices = c.bindcount ? &geof.clindices[c.firstbind] : 0;
        const float *weights = c.bindcount ? &geof.clweights[c.firstbind] : 0;
        const CGeoMath::SCluster cluster(c.bindcount, indices, weights);
        C33lMatrix m;
        CGeoMath::InertiaTensorParticle(m, com, b->PRange(), cluster);
        it += m * clustmass[i];
    }
    CGeoMath::InverseTensor(iit, it);
}
}

namespace NRadEngine {
void CPhJoint::ApplyFriction(CQuaternion &lr)
{
    if (sfric != 0.0f || dfric != 0.0f) {
        float angle;
        C3Vector axis(0.0f);
        CQuaternion delta = lr * orient.Conjugate();
        if (delta.w < 0.0f)
            delta = CQuaternion(-delta);
        delta.ToAngleAxis(angle, axis);
        do {} while (0);
        if (dfric != 1.0f && CMath::Abs(angle) >= sfric * skeleton->ItemZone().elapseds) {
            delta.FromAngleAxis(angle * (1.0f - dfric), axis);
            lr = delta * orient;
        } else {
            lr = orient;
        }
    }
}
}

namespace NRadEngine {
void CPhJoint::ResolveAngles(CQuaternion &q, float x, float y, float z) {
    for (unsigned __int64 i = 0; i < 8; i++) {
        C33Matrix m(1.0f, 0.0f, 0.0f,
                    0.0f, 1.0f, 0.0f,
                    0.0f, 0.0f, 1.0f);
        ToRotation_(q, m);
        C3Vector ang(0.0f);
        float accum = 0.0f;
        float angx = CMath::ArcCos(CMath::Clamp(m.a0, -1.0f, 1.0f));
        float angy = CMath::ArcCos(CMath::Clamp(m.b1, -1.0f, 1.0f));
        float angz = CMath::ArcCos(CMath::Clamp(m.c2, -1.0f, 1.0f));
        float xaxismag = CMath::Sqrt(m.a1 * m.a1 + m.a2 * m.a2);
        float yaxismag = CMath::Sqrt(m.b2 * m.b2 + m.b0 * m.b0);
        float zaxismag = CMath::Sqrt(m.c0 * m.c0 + m.c1 * m.c1);
        if (angx > x && xaxismag > 1.1920929e-07f) {
            ang += C3Vector(0.0f, m.a2, -m.a1) * ((angx - x) / xaxismag);
            accum += 1.0f;
        }
        if (angy > y && yaxismag > 1.1920929e-07f) {
            ang += C3Vector(-m.b2, 0.0f, m.b0) * ((angy - y) / yaxismag);
            accum += 1.0f;
        }
        if (angz > z && zaxismag > 1.1920929e-07f) {
            ang += C3Vector(m.c1, -m.c0, 0.0f) * ((angz - z) / zaxismag);
            accum += 1.0f;
        }
        if (accum == 0.0f)
            break;
        ang *= 1.0f / accum;
        CQuaternion qaa(0.0f, 0.0f, 0.0f, 0.0f);
        qaa.FromAngleAxis(ang);
        q = qaa * q;
    }
}
}
namespace NRadEngine {
void CPhJoint::ConstrainOrientation(CQuaternion &lr)
{
    ApplyFriction(lr);
    const CQuaternion circles = deflocal.R() * data->circles;
    CQuaternion local = lr * data->pegs;
    CQuaternion pegs = circles.Conjugate() * local;
    ResolveAngles(pegs, angles.x, angles.y, angles.z);
    local = circles * pegs;
    lr = local * data->pegs.Conjugate();
    if (skeleton->Masked())
        lr = CQuaternion::Slerp(kr, lr, desired.R());
}
}

namespace NRadEngine {
void CPhJoint::Accumulate(const CTransfQ &frame, float weight)
{
    CQuaternion rot = frame.R() * world.R().Conjugate();
    if (rot.w < 0.0f)
        rot = CQuaternion(-rot);
    const C3Vector lin_ = (com - world.T()) * rot + frame.T() - com;
    C3Vector ang_(0.0f);
    rot.ToAngleAxis(ang_);
#ifdef LEQ_ANDROID
    for (unsigned int tries = 0; !mutex.Lock();)
        ::NLeq::WaitABit(tries);
#else
    while (!mutex.Lock()) {}
#endif
    lin += lin_ * weight;
    ang += ang_ * weight;
    sum += weight;
    mutex.Unlock();
}
}

namespace NRadEngine {
void CPhJoint::SetJoint(const CTransfQ &frame)
{
    const CQuaternion rot = frame.R() * world.R().Conjugate();
    world = frame;
    world.R().Normalize();
    C33Matrix rotmat;
    ToRotation_(rot, rotmat);
    it = C33lMatrix(rotmat.Transpose()) * it * C33lMatrix(rotmat);
    iit = C33lMatrix(rotmat.Transpose()) * iit * C33lMatrix(rotmat);
}
}

namespace NRadEngine {
void CPhJoint::Finalize()
{
    if (sum > 0.0f) {
        const float isum = 1.0f / sum;
        lin *= isum;
        ang *= isum;
        const CQuaternion rot = CQuaternion::QFromAngleAxis(ang);
        world.R() = rot * world.R();
        world.T() = (world.T() - com) * rot + com + lin;
        C33Matrix rotmat;
        ToRotation_(rot, rotmat);
        it = C33lMatrix(rotmat.Transpose()) * it * C33lMatrix(rotmat);
        iit = C33lMatrix(rotmat.Transpose()) * iit * C33lMatrix(rotmat);
        sum = 0.0f;
        lin = ang = C3Vector(0.0f);
    }
}
}

namespace NRadEngine {
void CPhJoint::RigidShapeMatch()
{
    const C34Matrix &xform = skeleton->xform;
    for (unsigned int i = 0; i < data->clustercount; ++i) {
        const unsigned int index = i + data->firstcluster;
        const SPhClusterData &c = skeleton->data.clusters[index];
        CPhBody *b = skeleton->Bodies()[c.bodyidx].ResolveBody();
        if (!b || b->EffectBody() || b->StaticMode() || b->EarlyFailure())
            continue;
        do {} while (0);
        const SPhGeoFull &geof = b->Geo().Full();
        const unsigned __int64 bindcount = c.bindcount ? c.bindcount : geof.particles.Used();
        const unsigned short *indices = c.bindcount ? &geof.clindices[c.firstbind] : 0;
        for (unsigned __int64 j = 0; j < bindcount; ++j) {
            const unsigned __int64 idx = indices ? indices[j] : j;
            b->Accumulate(b->skinparts[idx].p * xform - b->particles[idx].p, idx);
        }
    }
}
}

namespace NRadEngine {
void CPhJoint::ShapeMatch(const CTransfQ &frame, float)
{
    C34Matrix mat;
    CTransfQ::CalcDelta(data->world, frame).ToMatrix(mat);
    const unsigned int skinned = skeleton->data.type == 1;
    for (unsigned int i = 0; i < data->clustercount; ++i) {
        const unsigned int index = i + data->firstcluster;
        const SPhClusterData &c = skeleton->data.clusters[index];
        CPhBody *b = skeleton->Bodies()[c.bodyidx].ResolveBody();
        if (!b || b->EffectBody() || b->StaticMode() || b->EarlyFailure())
            continue;
        const unsigned int skinnedprimary = skinned && b->skel == skeleton->self;
        RAD_ASSERT(!b->Asleep());
        const SPhGeoFull &geof = b->Geo().Full();
        const unsigned __int64 bindcount = c.bindcount ? c.bindcount : geof.particles.Used();
        const unsigned short *indices = c.bindcount ? &geof.clindices[c.firstbind] : 0;
        const float *weights = c.bindcount ? &geof.clweights[c.firstbind] : 0;
        C3Vector comexp(0.0f);
        C3Vector newcom(0.0f);
        float sum = 0.0f;
        for (unsigned __int64 j = 0; j < bindcount; ++j) {
            const unsigned __int64 idx = indices ? indices[j] : j;
            const float wgt = weights ? weights[j] : 1.0f;
            C3Vector oldpos = geof.particles[idx].p;
            oldpos = (oldpos - defjoint.T()) * b->GoalScale() + defjoint.T();
            const C3Vector newpos = oldpos * mat;
            comexp += oldpos * wgt;
            newcom += newpos * wgt;
            sum += wgt;
        }
        const float isum = 1.0f / sum;
        comexp = comexp * isum * mat;
        newcom = newcom * isum;
        C34Matrix newmat = mat;
        newmat.Row3() += comexp - newcom;
        const float k = BodyToJointK(b);
        float maxsqdelta = 0.0f;
        for (unsigned __int64 j = 0; j < bindcount; ++j) {
            const unsigned __int64 idx = indices ? indices[j] : j;
            const float wgt = weights ? weights[j] : 1.0f;
            const C3Vector curpos = b->particles[idx].p;
            C3Vector oldpos = geof.particles[idx].p;
            oldpos = (oldpos - defjoint.T()) * b->GoalScale() + defjoint.T();
            const C3Vector newpos = oldpos * newmat;
            const C3Vector off = (newpos - curpos) * k;
            maxsqdelta = CMath::Max(maxsqdelta, off.SquaredMag());
            if (skinnedprimary)
                b->AccumulateWithSkin(off, newpos, idx, wgt);
            else
                b->Accumulate(off, idx, wgt);
        }
        if (maxsqdelta > CMath::Square(b->MotionThreshold()))
            b->Touch();
    }
}
}

namespace NRadEngine {
void CPhJoint::ProjectConstraint(EProjectConstraintMode mode)
{
    if (skeleton->FullAnim() || FullAnim())
        return;
    const float ppri = parent ? parent->priority : HUGE_VALF;
    SResolutionState state;
    state.p.canmove = priority >= ppri && parent && !parent->Static();
    state.c.canmove = priority <= ppri && !Static();
    state.p.world = ParentFrame();
    state.c.world = world;
    if (state.c.canmove || state.p.canmove) {
        state.localtranslate = desired.T();
        state.localorient = state.p.world.R().Conjugate() * state.c.world.R();
        if (state.p.canmove) {
            state.p.mass = parent->mass;
            state.p.imass = parent->imass;
            state.p.com = parent->com;
            state.p.it = parent->it;
            state.p.iit = parent->iit;
        }
        if (state.c.canmove) {
            state.c.mass = mass;
            state.c.imass = imass;
            state.c.com = com;
            state.c.it = it;
            state.c.iit = iit;
        }
        if (skeleton->ResolveSoft()) {
            CQuaternion ori = state.localorient;
            ConstrainOrientation(ori);
            state.ConstrainOrientationAtCOM(ori);
            state.ConstrainTranslation();
        } else {
            state.ConstrainTranslation();
            CQuaternion ori = state.localorient;
            ConstrainOrientation(ori);
            state.ConstrainOrientationAtJoint(ori, angles.x < 1.1920929e-07f || angles.y < 1.1920929e-07f || angles.z < 1.1920929e-07f);
        }
    }
    if (!Static() && state.c.canmove) {
        if (mode == eProjectAveraged)
            Accumulate(state.c.world, 1.0f);
        else if (mode == eProjectImmediate || mode == eProjectMixed)
            SetJoint(state.c.world);
        flags.Set(0x1000);
    }
    if (parent && !parent->Static() && state.p.canmove && parent->SkinnedFull() && !parent->FullAnim()) {
        if (mode == eProjectAveraged || mode == eProjectMixed)
            parent->Accumulate(state.p.world, 1.0f);
        else if (mode == eProjectImmediate)
            parent->SetJoint(state.p.world);
        parent->flags.Set(0x1000);
    }
}
}

namespace NRadEngine {
void CPhJoint::ApplySoftSkinCorrection() { ComputeFrame((EComputeFrameMode)1); }
}

void NRadEngine::CPhJoint::SetOrigin(const ::NRadEngine::CTransfQ &a0) { defworld = a0; }
