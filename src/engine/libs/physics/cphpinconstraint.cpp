#ifdef LEQ_ANDROID
#include "leq_platform.h"
#endif
#include "physics/cphpinconstraint.h"
#include "numerics/c3vector.h"
#include "numerics/cmath.h"
#include "physics/data/cphdata.h"
#include "physics/cphbody.h"
#include "physics/cphparticle.h"

#include "engine/libs/physics/cphzone.h"
#include "engine/libs/physics/cphconstraintevent.h"
#include "engine/libs/numerics/cgeomath_impl.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
const CSymbol64 CPhPinConstraint::type_ = RAD_SYM("physics|cphpinconstraint");
}
#include "physics/cphgeo.h"
#include "numerics/cquaternion.h"

namespace NRadEngine {
CPhPinConstraint::CPhPinConstraint(CSymbol64 type)
    : CPhItem(type), flags(2), strain(0.0f)
{
}
}

namespace NRadEngine {
void CPhPinConstraint::LinkBodies()
{
    CPhBody::Link(Target(), parent, child);
}
}

namespace NRadEngine {
void CPhPinConstraint::UnlinkBodies() {
    CPhBody::Unlink(self, parent, child);
}
}

namespace NRadEngine {
void CPhPinConstraint::Setup(const SPhPinConstraintData &resourcedata, const CTable<CPhTarget> &bodies, const CTransfQ &toworld)
{
    data = &resourcedata;
    flags = CFlagsT<unsigned int, 1>(0);
    SetBreakable(data->flags.True(4));
    RAD_ASSERT(data->child.idx < bodies.Used());
    child = bodies[data->child.idx];
    if (data->parent.idx != 0xffffffffu) {
        RAD_ASSERT(data->parent.idx < bodies.Used());
        parent = bodies[data->parent.idx];
        flags.Set(4);
    }
    inst.com = data->com * toworld;
    inst.breakingvel = data->breakingvel * toworld.R();
    inst.childoffsets.RemoveAll();
    for (unsigned __int64 i = 0, used = data->child.offsets.Used(); i < used; ++i)
        inst.childoffsets.Grow(data->child.offsets[i] * toworld.R());
    inst.stchildoffsets.RemoveAll();
    for (unsigned __int64 i = 0, used = data->child.stoffsets.Used(); i < used; ++i)
        inst.stchildoffsets.Grow(data->child.stoffsets[i] * toworld.R());
    inst.parentoffsets.RemoveAll();
    for (unsigned __int64 i = 0, used = data->parent.offsets.Used(); i < used; ++i)
        inst.parentoffsets.Grow(data->parent.offsets[i] * toworld.R());
    inst.stparentoffsets.RemoveAll();
    for (unsigned __int64 i = 0, used = data->parent.stoffsets.Used(); i < used; ++i)
        inst.stparentoffsets.Grow(data->parent.stoffsets[i] * toworld.R());
    LinkBodies();
}
}

namespace NRadEngine {
void CPhPinConstraint::Destruct_() {
    if (!Broken())
        UnlinkBodies();
    inst.childoffsets.Reset();
    inst.stchildoffsets.Reset();
    inst.parentoffsets.Reset();
    inst.stparentoffsets.Reset();
    CPhItem::Destruct_();
}
}

namespace NRadEngine {
C3Vector CPhPinConstraint::ComputeCOM(CPhBody *cbody, CPhBody *pbody, unsigned int cignore, unsigned int pignore)
{
    RAD_ASSERT(cbody);
    RAD_ASSERT(pbody || !cignore);
    const unsigned int ccluster = data->child.count != 0;
    const SPhGeoFull &cgeof = cbody->Geo().Full();
    const unsigned int ccompute = !pbody || !pignore;
    const unsigned int pcompute = pbody && !cignore;
    RAD_ASSERT(ccompute || pcompute);
    C3Vector ccom(0.0f);
    if (ccompute) {
        if (ccluster)
            ccom = CGeoMath::CenterOfMassParticle(cbody->PRange(), CGeoMath::SCluster(data->child.count, &cgeof.clindices[data->child.first], &cgeof.clweights[data->child.first]));
        else
            ccom = CGeoMath::CenterOfMassParticle(cbody->PRange(), CGeoMath::SCluster());
        if (!pcompute)
            return ccom;
    }
    if (pcompute) {
        const unsigned int pcluster = data->parent.count != 0;
        const SPhGeoFull &pgeof = pbody->Geo().Full();
        C3Vector pcom(0.0f);
        if (pcluster)
            pcom = CGeoMath::CenterOfMassParticle(pbody->PRange(), CGeoMath::SCluster(data->parent.count, &pgeof.clindices[data->parent.first], &pgeof.clweights[data->parent.first]));
        else
            pcom = CGeoMath::CenterOfMassParticle(pbody->PRange(), CGeoMath::SCluster());
        if (!ccompute) {
            return pcom;
        } else {
            const unsigned int unitmass = ItemZone().ForceUnitMass();
            const float cbodymass = unitmass ? 1.0f : cbody->Mass();
            const float pbodymass = unitmass ? 1.0f : pbody->Mass();
            const float childmass = ccluster ? (float)data->child.count * cbodymass / (float)cgeof.particles.Used() : cbodymass;
            const float parentmass = pcluster ? (float)data->parent.count * pbodymass / (float)pgeof.particles.Used() : pbodymass;
            const float mass = childmass + parentmass;
            C3Vector com = (childmass * ccom + parentmass * pcom) / mass;
            return com;
        }
    }
    RAD_ASSERT(false);
    return C3Vector::zero;
}
}

namespace NRadEngine {
void CPhPinConstraint::ShapeMatchCluster(CPhBody *body, const CTable<C3Vector> &offsets, unsigned __int64 first, unsigned __int64 count, const CQuaternion &ori, const C3Vector &com, float k) {
    const SPhGeoFull &geof = body->Geo().Full();
    for (unsigned __int64 i = 0; i < count; ++i) {
        const unsigned __int64 clidx = first + i;
        const unsigned __int64 pidx = geof.clindices[clidx];
        C3Vector delta = offsets[pidx] * ori + com - body->particles[pidx].p;
        delta *= geof.clweights[clidx];
        body->Accumulate(delta * k, pidx);
    }
}
}

namespace NRadEngine {
void CPhPinConstraint::ShapeMatchBody(CPhBody *body, const CTable<C3Vector> &offsets, const CQuaternion &q, const C3Vector &com, float k) {
    unsigned __int64 count = body->particles.Used();
    for (unsigned __int64 i = 0; i < count; ++i) {
        C3Vector offset = CQuaternion::Transform(offsets[i], q);
        C3Vector delta = (offset + com - body->particles[i].p) * k;
        CPhParticleX &px = body->pclextras[i];
#ifdef LEQ_ANDROID
        for (unsigned int tries = 0; !px.mutex.Lock();)
            ::NLeq::WaitABit(tries);
#else
        while (!px.mutex.Lock()) {
        }
#endif
        px.pan += 1.0f;
        px.pa += delta;
        px.mutex.Unlock();
    }
}
}

namespace NRadEngine {
void CPhPinConstraint::ShapeMatchCluster(CPhBody *body, const CTable<C3Vector> &offsets, unsigned __int64 first, unsigned __int64 count, const C3Vector &com, float k) {
    const SPhGeoFull &geof = body->Geo().Full();
    for (unsigned __int64 i = 0; i < count; ++i) {
        const unsigned __int64 clidx = first + i;
        const unsigned __int64 pidx = geof.clindices[clidx];
        C3Vector delta = com + offsets[pidx] - body->particles[pidx].p;
        delta *= geof.clweights[clidx];
        body->Accumulate(delta * k, pidx);
    }
}
}

namespace NRadEngine {
void CPhPinConstraint::ShapeMatchBody(CPhBody *body, const CTable<C3Vector> &offsets, const C3Vector &com, float k) {
    unsigned __int64 count = body->particles.Used();
    for (unsigned __int64 i = 0; i < count; ++i) {
        const C3Vector pos = offsets[i] + com;
        const C3Vector delta = pos - body->particles[i].p;
        body->Accumulate(delta * k, i);
    }
}
}

namespace NRadEngine {
C3Vector CPhPinConstraint::ComputeClusterAverageVelocity(CPhBody *body, unsigned __int64 first, unsigned __int64 count)
{
    C3Vector velaccum(0.0f);
    const SPhGeoFull &geof = body->Geo().Full();
    for (unsigned __int64 i = 0; i < count; ++i) {
        const unsigned __int64 pidx = geof.clindices[first + i];
        velaccum += body->particles[pidx].p - body->particleqs[pidx].q;
    }
    return velaccum * (1.0f / (float)count);
}
}

namespace NRadEngine {
NRadEngine::C3Vector NRadEngine::CPhPinConstraint::ComputeBodyAverageVelocity(NRadEngine::CPhBody *body)
{
    NRadEngine::C3Vector velaccum(0.0f);
    unsigned __int64 count = body->particles.Used();
    for (unsigned __int64 i = 0; i < count; i++)
        velaccum += body->particles[i].p - body->particleqs[i].q;
    return velaccum * (1.0f / (float)count);
}
}

namespace NRadEngine {
C3Vector CPhPinConstraint::ComputeSeparatingVelocity(CPhBody *cbody, CPhBody *pbody)
{
    C3Vector vel(0.0f);
    if (data->child.count)
        vel += ComputeClusterAverageVelocity(cbody, data->child.first, data->child.count);
    else
        vel += ComputeBodyAverageVelocity(cbody);
    if (pbody) {
        if (data->parent.count)
            vel -= ComputeClusterAverageVelocity(pbody, data->parent.first, data->parent.count);
        else
            vel -= ComputeBodyAverageVelocity(pbody);
    }
    return vel;
}
}

namespace NRadEngine {
unsigned int CPhPinConstraint::ProcessBreakability(C3Vector separatingvel, float inviter)
{
    bool breakable = C3Vector(data->strainthreshold).Compare(C3Vector::zero) != 0;
    if (data->flags.True(1)) {
        float sdotb = separatingvel.Dot(inst.breakingvel);
        float bmagsqr = inst.breakingvel.SquaredMag();
        if (sdotb * sdotb > bmagsqr * bmagsqr) {
            Break();
            return 1;
        }
        if (breakable) {
            C3Vector bvel = inst.breakingvel * data->strainstart;
            float smagsqr = bvel.SquaredMag();
            if (sdotb * sdotb > smagsqr * smagsqr) {
                strain += (CMath::Abs(sdotb) - smagsqr) / bvel.Mag() * inviter;
            }
        }
    } else {
        C3Vector sep = separatingvel / inst.breakingvel;
        if (sep.SquaredMag() > 1.0f) {
            Break();
            return 1;
        }
        if (breakable) {
            C3Vector bvel = inst.breakingvel * data->strainstart;
            float magsqr = (separatingvel / bvel).SquaredMag();
            if (magsqr > 1.0f) {
                strain += magsqr - 1.0f;
            }
        }
    }
    if (breakable && strain > data->strainthreshold) {
        Break();
        strain = 0.0f;
        return 1;
    }
    return 0;
}
}

namespace NRadEngine {
void CPhPinConstraint::PrepareOriMatrix(CPhBody *cbody, CPhBody *pbody, unsigned int cignore, unsigned int pignore, const C3Vector &com, C34Matrix &estmat)
{
    RAD_ASSERT(cbody);
    RAD_ASSERT(pbody);
    RAD_ASSERT(!pignore || !cignore);
    const SPhGeoFull &cgeof = cbody->Geo().Full();
    const SPhGeoFull &pgeof = pbody->Geo().Full();
    if (pignore) {
        if (data->parent.count)
            CGeoMath::PrepareOrientation(estmat, com, pbody->PRange(), pbody->OffRange(), C3Vector::zero, 1.0f,
                                         CGeoMath::SCluster(data->parent.count, &pgeof.clindices[data->parent.first], &pgeof.clweights[data->parent.first]), 1);
        else
            CGeoMath::PrepareOrientation(estmat, com, pbody->PRange(), pbody->OffRange(), C3Vector::zero, 1.0f, CGeoMath::SCluster(), 0);
    } else if (cignore) {
        if (data->child.count)
            CGeoMath::PrepareOrientation(estmat, com, cbody->PRange(), cbody->OffRange(), C3Vector::zero, 1.0f,
                                         CGeoMath::SCluster(data->child.count, &cgeof.clindices[data->child.first], &cgeof.clweights[data->child.first]), 1);
        else
            CGeoMath::PrepareOrientation(estmat, com, cbody->PRange(), cbody->OffRange(), C3Vector::zero, 1.0f, CGeoMath::SCluster(), 0);
    } else {
        CGeoMath::SVectors poffs(&inst.parentoffsets[0].x, sizeof(C3Vector), inst.parentoffsets.Used());
        const unsigned int unitmass = ItemZone().ForceUnitMass();
        const float cbodymass = unitmass ? 1.0f : cbody->Mass();
        const float pbodymass = unitmass ? 1.0f : pbody->Mass();
        if (data->parent.count) {
            const float k = (float)data->parent.count * pbodymass / (float)pbody->particles.Used();
            CGeoMath::PrepareOrientation(estmat, com, pbody->PRange(), poffs, C3Vector::zero, k,
                                         CGeoMath::SCluster(data->parent.count, &pgeof.clindices[data->parent.first], &pgeof.clweights[data->parent.first]), 1);
        } else {
            CGeoMath::PrepareOrientation(estmat, com, pbody->PRange(), poffs, C3Vector::zero, pbodymass, CGeoMath::SCluster(), 0);
        }
        CGeoMath::SVectors coffs(&inst.childoffsets[0].x, sizeof(C3Vector), inst.childoffsets.Used());
        if (data->child.count) {
            const float k = (float)data->child.count * cbodymass / (float)cbody->particles.Used();
            CGeoMath::PrepareOrientation(estmat, com, cbody->PRange(), coffs, C3Vector::zero, k,
                                         CGeoMath::SCluster(data->child.count, &cgeof.clindices[data->child.first], &cgeof.clweights[data->child.first]), 1);
        } else {
            CGeoMath::PrepareOrientation(estmat, com, cbody->PRange(), coffs, C3Vector::zero, cbodymass, CGeoMath::SCluster(), 0);
        }
    }
}
}

namespace NRadEngine {
void CPhPinConstraint::Apply(float inviter)
{
    if (Broken())
        return;
    CPhBody *cbody = child.ResolveBody();
    CPhBody *pbody = parent.ResolveBody();
    if (!cbody)
        return;
    if (!pbody && flags.True(4))
        return;
    if ((cbody->DynamicMode() && cbody->Asleep()) || (pbody && pbody->DynamicMode() && pbody->Asleep()))
        return;
    const unsigned int ccanmove = cbody->DynamicMode();
    const unsigned int pcanmove = pbody && pbody->DynamicMode();
    if (!ccanmove && !pcanmove)
        return;
    unsigned int cignore = !cbody->ExtConstraints() || cbody->ExtConstraintsK() == 0.0f || cbody->StaticMode();
    unsigned int pignore = 1;
    if (pbody) {
        pignore = !pbody->ExtConstraints() || pbody->ExtConstraintsK() == 0.0f || pbody->StaticMode();
        const float cpri = cbody->DynamicMode() ? cbody->Priority() : HUGE_VALF;
        const float ppri = pbody->DynamicMode() ? pbody->Priority() : HUGE_VALF;
        if (ppri > cpri)
            pignore = 1;
        else if (cpri > ppri)
            cignore = 1;
    }
    if (cignore && pignore)
        return;
    const unsigned int ccluster = data->child.count != 0;
    const unsigned __int64 ccount = ccluster ? data->child.count : cbody->particles.Used();
    const float ck = CGeoMath::LinearizeStrength(cbody->ExtConstraintsK() * data->k, inviter);
    if (Breakable()) {
        C3Vector separatingvel = ComputeSeparatingVelocity(cbody, pbody) * ItemZone().elapseds_;
        if (Breakable() && ProcessBreakability(separatingvel, inviter))
            return;
    }
    if (pbody) {
        const unsigned int pcluster = data->parent.count != 0;
        const unsigned __int64 pcount = pcluster ? data->parent.count : pbody->particles.Used();
        const float pk = CGeoMath::LinearizeStrength(pbody->ExtConstraintsK() * data->k, inviter);
        C3Vector com = ComputeCOM(cbody, pbody, cignore, pignore);
        C34Matrix oriaccum(0.0f);
        PrepareOriMatrix(cbody, pbody, cignore, pignore, com, oriaccum);
        CQuaternion ori = CGeoMath::FinalizeOrientation(oriaccum, eigen);
        if (!pignore) {
            const CTable<C3Vector> &offsets = cignore ? inst.stparentoffsets : inst.parentoffsets;
            if (pcluster)
                ShapeMatchCluster(pbody, offsets, data->parent.first, pcount, ori, com, pk);
            else
                ShapeMatchBody(pbody, offsets, ori, com, pk);
        }
        if (!cignore) {
            const CTable<C3Vector> &offsets = pignore ? inst.stchildoffsets : inst.childoffsets;
            if (ccluster)
                ShapeMatchCluster(cbody, offsets, data->child.first, ccount, ori, com, ck);
            else
                ShapeMatchBody(cbody, offsets, ori, com, ck);
        }
    } else {
        if (ccluster)
            ShapeMatchCluster(cbody, inst.childoffsets, data->child.first, ccount, inst.com, ck);
        else
            ShapeMatchBody(cbody, inst.childoffsets, inst.com, ck);
    }
}
}

namespace NRadEngine {
void CPhPinConstraint::Translate_(const C3Vector &offset) {
    if (parent.HasTarget())
        return;
    for (unsigned __int64 i = 0; i < inst.childoffsets.Used(); ++i)
        inst.childoffsets[i] += offset;
}
}

namespace NRadEngine {
void CPhPinConstraint::Break()
{
    if (flags.True(1))
        return;
    CPhBody *cbody = child.ResolveBody();
    CPhBody *pbody = parent.ResolveBody();
    if (!cbody)
        return;
    flags.Set(1);
    UnlinkBodies();
    SPhConstraintEventRecord crec;
    crec.jointidx = 0xffffffffu;
    crec.jointname = data->name;
    crec.skeleton = Target();
    crec.type = SPhConstraintEventRecord::ePinConstraintChildBreak;
    CPhZone &zone = ItemZone();
    if (zone.IsLocked()) {
        zone.RecordConstraintEventRecord(crec);
    } else {
        cbody->WakeUp(1);
        if (pbody)
            pbody->WakeUp(1);
        zone.ProcessConstraintEvent(crec);
    }
}
}
