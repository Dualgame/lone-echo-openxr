#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include "essentials/csymbol64.h"
#include "numerics/c3vector.h"
#include "containers/cmemblock.h"
#include "containers/ctable.h"
#include "physics/cphbody.h"
#include "numerics/ckdop.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14FuryPhZone; }}
namespace NRadEngine { namespace NRadGame {
struct SR14FuryPhEvalCollisionsTask {
public:
    ::NRadEngine::NRadGame::CR14FuryPhZone * zone;
    void Main(unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14FuryPhEvalCollisionsTask) == 8, "sizeof NRadEngine::NRadGame::SR14FuryPhEvalCollisionsTask");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEvalCollisionsTask, zone) == 0, "offsetof NRadEngine::NRadGame::SR14FuryPhEvalCollisionsTask::zone");
namespace NRadEngine { namespace NRadGame {
struct SR14FuryPhResCollisionsTask {
public:
    ::NRadEngine::NRadGame::CR14FuryPhZone * zone;
    void Main(unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14FuryPhResCollisionsTask) == 8, "sizeof NRadEngine::NRadGame::SR14FuryPhResCollisionsTask");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhResCollisionsTask, zone) == 0, "offsetof NRadEngine::NRadGame::SR14FuryPhResCollisionsTask::zone");
#include "multicore/ctaskscheduler.h"
#include "game/r14/r14game/cr14furyphbody.h"
#include "game/r14/r14game/cr14furyphzone.h"
#include "game/r14/r14game/cr14furyphnarrowphase.h"
#include <math.h>
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/numerics/cgeomath.h"
#include "engine/libs/numerics/cgeomath_impl.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/containers/cstackallocator.h"
#include "game/r14/r14game/cr14furyphbroadphase.h"
#include "game/r14/r14game/cr14furyphmidphase.h"
namespace NRadEngine {
NRadGame::CR14FuryPhBody &NRadGame::CR14FuryPhZone::Body(CPhId id)
{
    unsigned __int64 index = 0xffffffffffffffff;
    bodies.FindKey(id, index);
    return bodies.GetValue(index);
}
}

namespace NRadEngine { namespace NRadGame {
CR14FuryPhBody &CR14FuryPhZone::PlayerBody() { return Body(originalplayerid); }
inline void CR14FuryPhZone::NextPTag() { ptag_ = (ptag_ & 0x7fffffff) + 1; }
inline void CR14FuryPhZone::NextRTag() {
    if (++rtag_ == 0)
        rtag_ = 1;
}
inline void CR14FuryPhZone::SetPTagReset() { ptag_ |= 0x80000000; }
}}

namespace NRadEngine {
NRadGame::CR14FuryPhBody &NRadGame::CR14FuryPhZone::SetupFuryPhBody(CPhId id)
{
    CPhBody &originalbody = originalzone->Body(id);
    bodies.AddKey(id);
    CR14FuryPhBody &body = Body(id);
    body.Initialize(this, &originalbody);
    const unsigned __int64 nparts = originalbody.ParticleQs().Used();
    body.particleqs.Setup(CMemParmsT<unsigned __int64>(nparts, 0));
    body.particleps.Setup(CMemParmsT<unsigned __int64>(nparts, 0));
    body.tpardops.Setup(CMemParmsT<unsigned __int64>(nparts, 0));
    body.tpardops.GrowAll();
    body.pclextras.Setup(CMemParmsT<unsigned __int64>(nparts, 0));
    body.pclextras.GrowAll();
    body.pvelvects.Setup(CMemParmsT<unsigned __int64>(nparts, 0));
    body.pvelvects.GrowAll();
    const unsigned __int64 nedges = originalbody.Geo().Full().bedgesn;
    body.tedgdops.Setup(CMemParmsT<unsigned __int64>(nedges, 0));
    body.tedgdops.GrowAll();
    const unsigned __int64 ntris = originalbody.Geo().Full().triangles.Used();
    body.ttridops.Setup(CMemParmsT<unsigned __int64>(ntris, 0));
    body.ttridoplocks.Setup(CMemParmsT<unsigned __int64>(ntris, 0));
    body.trilocks.Setup(CMemParmsT<unsigned __int64>(ntris, 0));
    body.ttridops.GrowAll();
    const RAD_LONG deflock = 0;
    body.ttridoplocks.Grow(&deflock, body.ttridoplocks.Allocated());
    body.trilocks.Grow(&deflock, body.ttridoplocks.Allocated());
    return body;
}
}

namespace NRadEngine {
void NRadGame::CR14FuryPhZone::Initialize(CPhId playerid_, CPhTarget closestfurytgt_)
{
    grid.Construct(originalzone->BoundsCellSize(), 0, 16);
    pages0.Construct_(0x1000000, 0x1000, &CMemoryContext::System());
    {
        CR14FuryPhBody &body = SetupFuryPhBody(playerid_);
        CPhBody &originalplayerbody = originalzone->Body(playerid_);
        for (unsigned __int64 i = 0, iused = originalplayerbody.ParticleQs().Used(); i < iused; ++i)
            body.particleqs.Grow(originalplayerbody.ParticleQs()[i].q);
        for (unsigned __int64 i = 0, iused = originalplayerbody.Particles().Used(); i < iused; ++i)
            body.particleps.Grow(originalplayerbody.Particles()[i].p);
    }
    originalplayerid = playerid_;
    {
        CR14FuryPhBody &body = SetupFuryPhBody(closestfurytgt_.Id());
        CPhBody *originalfurybody = closestfurytgt_.ResolveBody();
        if (originalfurybody) {
            for (unsigned __int64 i = 0, iused = originalfurybody->ParticleQs().Used(); i < iused; ++i)
                body.particleqs.Grow(originalfurybody->Geo().Full().particles[i].p);
            for (unsigned __int64 i = 0, iused = originalfurybody->Particles().Used(); i < iused; ++i)
                body.particleps.Grow(originalfurybody->Geo().Full().particles[i].p);
            body.comq = originalfurybody->Geo().Full().com;
            body.comp = body.comq;
            body.dop = originalfurybody->Geo().DOP();
        } else {
            do { } while (0);
        }
        body.pdop = body.dop;
        body.qdop = body.pdop;
        body.MaintainSweptHull();
        body.VoxelizeSweptHull();
    }
    originalfuryid = closestfurytgt_.Id();
    initialized = 1;
}
}

namespace NRadEngine {
void NRadGame::CR14FuryPhZone::UpdatePlayer(CPhId playerid_, CPhTarget closestfurytgt_)
{
    {
        CR14FuryPhBody &body = Body(originalplayerid);
        body.originalzoneid = playerid_;
    }
    if (closestfurytgt.Id() != 0xffffffff) {
        CR14FuryPhBody &body = Body(originalfuryid);
        body.originalzoneid = closestfurytgt_.Id();
    }
    closestfurytgt = closestfurytgt_;
    CR14FuryPhBody &body = PlayerBody();
    CPhBody &originalbody = originalzone->Body(body.originalzoneid);
    CPhBody *originalfurybody = closestfurytgt.ResolveBody();
    if (originalfurybody == 0) {
        closestfurytgt = CPhTarget();
        return;
    }
    originalfurybody->UpdateCachedMassProperties(0, 1, 0);
    originalfurybody->UpdateCachedOrientation();
    const C3Vector furyposq = originalfurybody->COMPrevious() - originalfurybody->COMOffset() * originalfurybody->GoalScale() * originalfurybody->OrientPrevious();
    furyqframe = CTransfQ(furyposq, originalfurybody->OrientPrevious(), 1.0f);
    furypframe = CTransfQ(originalfurybody->PosImmediate(), originalfurybody->OrientImmediate(), 1.0f);
    const CTransfQ worldtofuryq = furyqframe.Inverse();
    const CTransfQ worldtofuryp = furypframe.Inverse();
    for (unsigned __int64 i = 0, iused = originalbody.ParticleQs().Used(); i < iused; ++i)
        body.particleqs[i] = originalbody.ParticleQs()[i].q * worldtofuryq;
    for (unsigned __int64 i = 0, iused = originalbody.Particles().Used(); i < iused; ++i)
        body.particleps[i] = originalbody.Particles()[i].p * worldtofuryp;
    body.comq = originalbody.COMPrevious() * worldtofuryq;
    const C3Vector comp = originalbody.COMImmediate() * worldtofuryp;
    body.comp = comp;
    body.qdop = CGeoMath::Bounds<3>(body.QRange(), 0.001f);
}
}

namespace NRadEngine {
void NRadGame::CR14FuryPhZone::ProjectPlayer(CPhId)
{
    CR14FuryPhBody &body = PlayerBody();
    CPhBody &originalbody = originalzone->Body(body.originalzoneid);
    for (unsigned __int64 i = 0, iused = originalbody.Particles().Used(); i < iused; ++i)
        originalbody.Particles()[i].p = body.particleps[i] * furypframe;
    originalbody.UpdateCachedMassProperties(0, 1, 0);
}
}

namespace NRadEngine { namespace NRadGame {
inline void CR14FuryPhZone::MaintainSweptHulls() {
    CR14FuryPhBody &body = PlayerBody();
    body.MaintainSweptHull();
}
}}

namespace NRadEngine { namespace NRadGame {
inline void CR14FuryPhZone::VoxelizeSweptHulls() {
    CR14FuryPhBody &body = PlayerBody();
    body.VoxelizeSweptHull();
}
}}

namespace NRadEngine {
void NRadGame::CR14FuryPhZone::PrepareCollisionSet()
{
    const unsigned __int64 used = narrow->colls.Used() + narrow->eclls.Used();
    if (used == 0)
        return;
    CStackAllocator &stackalloc = *CThreadData<CStackAllocator, 0>::Instance();
    ccref_.AllocTemp(stackalloc, used);
    cctoc_.AllocTemp(stackalloc, used);
    ccsub_.AllocTemp(stackalloc, used);
    ccrbi_.AllocTemp(stackalloc, used);
    ccref_.SetUsed(used);
    cctoc_.SetUsed(used);
    for (unsigned __int64 i = 0; i < narrow->colls.Used(); ++i)
        ccref_[i] = (unsigned int)i;
    const unsigned __int64 ebase = narrow->colls.Used();
    for (unsigned __int64 i = ebase; i < used; ++i) {
        const unsigned int iref = (unsigned int)(i - ebase) | 0x80000000;
        ccref_[i] = iref;
    }
}
}

namespace NRadEngine {
void NRadGame::CR14FuryPhZone::ReleaseCollisionSet()
{
    CStackAllocator &stackalloc = *CThreadData<CStackAllocator, 0>::Instance();
    const unsigned __int64 used = narrow->colls.Used() + narrow->eclls.Used();
    if (used != 0) {
        ccrbi_.FreeTemp(stackalloc);
        ccsub_.FreeTemp(stackalloc);
        cctoc_.FreeTemp(stackalloc);
        ccref_.FreeTemp(stackalloc);
    }
}
}

namespace NRadEngine {
unsigned int NRadGame::CR14FuryPhZone::DiscoverConstraints(unsigned int preliminary)
{
    MaintainSweptHulls();
    VoxelizeSweptHulls();
    const unsigned __int64 cbefore = narrow->colls.Used() + narrow->eclls.Used();
    broad->SetSearchSwept(1);
    broad->SetSearchPreliminary(preliminary);
    broad->Search();
    mid->Search();
    narrow->Search();
    return narrow->colls.Used() + narrow->eclls.Used() > cbefore;
}
}

namespace NRadEngine {
unsigned int NRadGame::CR14FuryPhZone::CollisionIterations(unsigned __int64 iters, unsigned int rigidonly, unsigned int reset)
{
    unsigned int done = 0;
    for (unsigned __int64 i = 0; i < iters && !done; ++i) {
        PrepareCollisionSet();
        NextPTag();
        unsigned int resolved = 0;
        do {
            EvaluateCollisionSet(i > 0, reset && i == 0);
            GenerateIndependentSet();
            if (ccsub_.Used() > 0) {
                ResolveIndependentSet();
                resolved = 1;
            }
        } while (ccsub_.Used());
        done = !resolved;
        ReleaseCollisionSet();
    }
    return done;
}
}

namespace NRadEngine { namespace NRadGame {
void CR14FuryPhZone::SecondaryCollisionResolution(unsigned int &collisions, unsigned int minimize, unsigned int unused) {
    unsigned __int64 iterations = originalzone->MaxOuterIterations();
    do {
        unsigned int constraints = 0;
        do {
            collisions = CollisionIterations(originalzone->MaxOuterCollisionIterations(), 0, minimize);
            if (collisions)
                constraints = DiscoverConstraints(0);
        } while (collisions && constraints);
        if (collisions)
            break;
    } while (--iterations);
}
}}

namespace NRadEngine { namespace NRadGame {
void SR14FuryPhEvalCollisionsTask::Main(unsigned int i) {
    const unsigned int iref = zone->ccref_[i];
    if (iref & 0x80000000) {
        SR14FuryPhEdgeDeltaParms &e = zone->narrow->ceprm[iref & ~0x80000000];
        if (zone->MustEval(e))
            zone->cctoc_[i] = CR14FuryPhBody::EvaluateCollision(e);
        else
            zone->cctoc_[i] = HUGE_VALF;
    } else {
        SR14FuryPhDeltaParms &p = zone->narrow->cpprm[iref];
        if (zone->MustEval(p))
            zone->cctoc_[i] = CR14FuryPhBody::EvaluateCollision(p);
        else
            zone->cctoc_[i] = HUGE_VALF;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
inline void CR14FuryPhZone::EvaluateCollisionSet(unsigned int warn, unsigned int reset) {
    RAD_ASSERT(ccref_.Used() == cctoc_.Used());
    (void)warn;
    const unsigned __int64 used = ccref_.Used();
    if (used == 0)
        return;
    if (reset)
        SetPTagReset();
    SR14FuryPhEvalCollisionsTask task = { this };
    PhMap(task, used, 4, "ph|zone|eval_coll_set");
}
}}
namespace NRadEngine {
void NRadGame::CR14FuryPhZone::GenerateIndependentSet()
{
    ccsub_.RemoveAll();
    ccrbi_.RemoveAll();
    const unsigned __int64 used = ccref_.Used();
    if (used == 0)
        return;
    NextRTag();
    for (unsigned __int64 i = 0; i < used; ++i) {
        const float toc = cctoc_[i];
        if (toc == HUGE_VALF) {
            ccref_[i] = 0xffffffff;
        } else {
            const unsigned int iref = ccref_[i];
            float bound;
            if (iref & 0x80000000) {
                const NRadGame::SR14FuryPhEdgeDeltaParms &e = narrow->ceprm[iref & 0x7fffffff];
                bound = e.LowestTimeBound(rtag_);
            } else {
                const NRadGame::SR14FuryPhDeltaParms &p = narrow->cpprm[iref];
                bound = p.LowestTimeBound(rtag_);
            }
            if (toc < bound)
                AddToIndependentSubset((unsigned int)i, iref, toc);
        }
    }
    for (unsigned __int64 i = 0; i < ccrbi_.Used(); ++i)
        ccref_[ccrbi_[i]] = 0xffffffff;
    unsigned __int64 i = ccref_.Used();
    while (i > 0) {
        --i;
        if (ccref_[i] == 0xffffffff) {
            const unsigned __int64 last = ccref_.Used() - 1;
            if (i < last)
                ccref_[i] = ccref_[last];
            ccref_.RemoveLast();
            cctoc_.RemoveLast();
        }
    }
    ccrbi_.RemoveAll();
}
}

namespace NRadEngine { namespace NRadGame {
inline void SR14FuryPhResCollisionsTask::Main(unsigned int i) {
    const unsigned int iref = zone->ccsub_[i];
    if (iref & 0x80000000) {
        CR14FuryPhCtEdgeCollision &c = zone->narrow->eclls[iref & ~0x80000000];
        SR14FuryPhEdgeDeltaParms &e = zone->narrow->ceprm[iref & ~0x80000000];
        CR14FuryPhBody::ProjectCollision(e, c);
    } else {
        CR14FuryPhCtCollision &c = zone->narrow->colls[iref];
        SR14FuryPhDeltaParms &p = zone->narrow->cpprm[iref];
        CR14FuryPhBody::ProjectCollision(p, c);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
inline void CR14FuryPhZone::ResolveIndependentSet() {
    const unsigned __int64 used = ccsub_.Used();
    if (used == 0)
        return;
    SR14FuryPhResCollisionsTask task = { this };
    PhMap(task, used, 1, "ph|zone|res_indep_set");
}
}}

namespace NRadEngine {
void NRadGame::CR14FuryPhZone::AddToIndependentSubset(unsigned int irbi, unsigned int iref, float toc)
{
    if (iref & 0x80000000) {
        NRadGame::SR14FuryPhEdgeDeltaParms &e = narrow->ceprm[iref & 0x7fffffff];
        if (CanBeDependent(*e.ebody)) {
            if (e.esoft) {
                if (e.ep0x->rtag == rtag_)
                    RemoveFromIndependentSubset(e.ep0x->crfi);
                if (e.ep1x->rtag == rtag_)
                    RemoveFromIndependentSubset(e.ep1x->crfi);
            } else if (e.ebody->rctag_ == rtag_) {
                RemoveFromIndependentSubset(e.ebody->rcrfi_);
            }
        }
        if (CanBeDependent(*e.fbody)) {
            if (e.fsoft) {
                if (e.fp0x->rtag == rtag_)
                    RemoveFromIndependentSubset(e.fp0x->crfi);
                if (e.fp1x->rtag == rtag_)
                    RemoveFromIndependentSubset(e.fp1x->crfi);
            } else if (e.fbody->rctag_ == rtag_) {
                RemoveFromIndependentSubset(e.fbody->rcrfi_);
            }
        }
        if (CanBeDependent(*e.ebody)) {
            if (e.esoft) {
                e.ep0x->rtag = e.ep1x->rtag = rtag_;
                e.ep0x->crfi = e.ep1x->crfi = (unsigned int)ccsub_.Used();
                e.ep0x->crft = e.ep1x->crft = toc;
            } else {
                e.ebody->rctag_ = rtag_;
                e.ebody->rcrfi_ = (unsigned int)ccsub_.Used();
                e.ebody->rcrft_ = toc;
            }
        }
        if (CanBeDependent(*e.fbody)) {
            if (e.fsoft) {
                e.fp0x->rtag = e.fp1x->rtag = rtag_;
                e.fp0x->crfi = e.fp1x->crfi = (unsigned int)ccsub_.Used();
                e.fp0x->crft = e.fp1x->crft = toc;
            } else {
                e.fbody->rctag_ = rtag_;
                e.fbody->rcrfi_ = (unsigned int)ccsub_.Used();
                e.fbody->rcrft_ = toc;
            }
        }
    } else {
        NRadGame::SR14FuryPhDeltaParms &p = narrow->cpprm[iref];
        if (CanBeDependent(*p.pbody)) {
            if (p.psoft) {
                if (p.ptx->rtag == rtag_)
                    RemoveFromIndependentSubset(p.ptx->crfi);
            } else if (p.pbody->rctag_ == rtag_) {
                RemoveFromIndependentSubset(p.pbody->rcrfi_);
            }
        }
        if (CanBeDependent(*p.tbody)) {
            if (p.tsoft) {
                if (p.t0x->rtag == rtag_)
                    RemoveFromIndependentSubset(p.t0x->crfi);
                if (p.t1x->rtag == rtag_)
                    RemoveFromIndependentSubset(p.t1x->crfi);
                if (p.t2x->rtag == rtag_)
                    RemoveFromIndependentSubset(p.t2x->crfi);
            } else if (p.tbody->rctag_ == rtag_) {
                RemoveFromIndependentSubset(p.tbody->rcrfi_);
            }
        }
        if (CanBeDependent(*p.pbody)) {
            if (p.psoft) {
                p.ptx->rtag = rtag_;
                p.ptx->crfi = (unsigned int)ccsub_.Used();
                p.ptx->crft = toc;
            } else {
                p.pbody->rctag_ = rtag_;
                p.pbody->rcrfi_ = (unsigned int)ccsub_.Used();
                p.pbody->rcrft_ = toc;
            }
        }
        if (CanBeDependent(*p.tbody)) {
            if (p.tsoft) {
                p.t0x->rtag = p.t1x->rtag = p.t2x->rtag = rtag_;
                p.t0x->crfi = p.t1x->crfi = p.t2x->crfi = (unsigned int)ccsub_.Used();
                p.t0x->crft = p.t1x->crft = p.t2x->crft = toc;
            } else {
                p.tbody->rctag_ = rtag_;
                p.tbody->rcrfi_ = (unsigned int)ccsub_.Used();
                p.tbody->rcrft_ = toc;
            }
        }
    }
    ccrbi_.Grow(irbi);
    ccsub_.Grow(iref);
}
}

namespace NRadEngine {
void NRadGame::CR14FuryPhZone::RemoveFromIndependentSubset(unsigned int ci)
{
    unsigned int iref = ccsub_[ci];
    unsigned int irbi = ccrbi_[ci];
    if (iref & 0x80000000) {
        NRadGame::SR14FuryPhEdgeDeltaParms &e = narrow->ceprm[iref & 0x7fffffff];
        if (e.ep0x)
            e.ep0x->rtag = 0;
        if (e.ep1x)
            e.ep1x->rtag = 0;
        if (e.fp0x)
            e.fp0x->rtag = 0;
        if (e.fp1x)
            e.fp1x->rtag = 0;
        e.ebody->rctag_ = e.fbody->rctag_ = 0;
    } else {
        NRadGame::SR14FuryPhDeltaParms &p = narrow->cpprm[iref];
        if (p.ptx)
            p.ptx->rtag = 0;
        if (p.t0x)
            p.t0x->rtag = 0;
        if (p.t1x)
            p.t1x->rtag = 0;
        if (p.t2x)
            p.t2x->rtag = 0;
        p.pbody->rctag_ = p.tbody->rctag_ = 0;
    }
    const unsigned int lasti = (unsigned int)ccsub_.Used() - 1;
    if (ci < lasti) {
        iref = ccsub_[lasti];
        irbi = ccrbi_[lasti];
        if (iref & 0x80000000) {
            NRadGame::SR14FuryPhEdgeDeltaParms &e = narrow->ceprm[iref & 0x7fffffff];
            if (CanBeDependent(*e.ebody)) {
                if (!e.esoft) {
                    if (e.ebody->rcrfi_ == lasti)
                        e.ebody->rcrfi_ = ci;
                } else {
                    e.ep0x->crfi = e.ep1x->crfi = ci;
                }
            }
            if (CanBeDependent(*e.fbody)) {
                if (!e.fsoft) {
                    if (e.fbody->rcrfi_ == lasti)
                        e.fbody->rcrfi_ = ci;
                } else {
                    e.fp0x->crfi = e.fp1x->crfi = ci;
                }
            }
        } else {
            NRadGame::SR14FuryPhDeltaParms &p = narrow->cpprm[iref];
            if (CanBeDependent(*p.pbody)) {
                if (!p.psoft) {
                    if (p.pbody->rcrfi_ == lasti)
                        p.pbody->rcrfi_ = ci;
                } else {
                    p.ptx->crfi = ci;
                }
            }
            if (CanBeDependent(*p.tbody)) {
                if (!p.tsoft) {
                    if (p.tbody->rcrfi_ == lasti)
                        p.tbody->rcrfi_ = ci;
                } else {
                    p.t0x->crfi = p.t1x->crfi = p.t2x->crfi = ci;
                }
            }
        }
        ccsub_[ci] = iref;
        ccrbi_[ci] = irbi;
    }
    ccsub_.RemoveLast();
    ccrbi_.RemoveLast();
}
}
