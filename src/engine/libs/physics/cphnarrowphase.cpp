#ifdef LEQ_ANDROID
#include "leq_platform.h"
#endif
#include "engine/libs/physics/cphpagedpool.h"
#include <stddef.h>
#include "physics/cphbody.h"
#include "multicore/ctaskkernel.h"
#include "physics/cphnarrowphase.h"
namespace NRadEngine { class CPhBroadPhase; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { class CPhSmallFeaturePair; }
namespace NRadEngine { class CPhNarrowPhase; }
namespace NRadEngine {
struct SPhNarrowUpdateDOPsTask {
public:
    ::NRadEngine::CPhBroadPhase * broad;
    unsigned __int64 from;
    unsigned __int64 count;
    ::NRadEngine::CPhBody * b0;
    ::NRadEngine::CPhBody * b1;
    ::NRadEngine::CPhPagedTable<::NRadEngine::CPhSmallFeaturePair> * input;
    void UpdateDOPs(::NRadEngine::CPhBody &, unsigned short);
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhNarrowUpdateDOPsTask) == 48, "sizeof NRadEngine::SPhNarrowUpdateDOPsTask");
static_assert(offsetof(::NRadEngine::SPhNarrowUpdateDOPsTask, broad) == 0, "offsetof NRadEngine::SPhNarrowUpdateDOPsTask::broad");
static_assert(offsetof(::NRadEngine::SPhNarrowUpdateDOPsTask, from) == 8, "offsetof NRadEngine::SPhNarrowUpdateDOPsTask::from");
static_assert(offsetof(::NRadEngine::SPhNarrowUpdateDOPsTask, count) == 16, "offsetof NRadEngine::SPhNarrowUpdateDOPsTask::count");
static_assert(offsetof(::NRadEngine::SPhNarrowUpdateDOPsTask, b0) == 24, "offsetof NRadEngine::SPhNarrowUpdateDOPsTask::b0");
static_assert(offsetof(::NRadEngine::SPhNarrowUpdateDOPsTask, b1) == 32, "offsetof NRadEngine::SPhNarrowUpdateDOPsTask::b1");
static_assert(offsetof(::NRadEngine::SPhNarrowUpdateDOPsTask, input) == 40, "offsetof NRadEngine::SPhNarrowUpdateDOPsTask::input");
namespace NRadEngine {
struct SPhNarrowCandidatesTask {
public:
    ::NRadEngine::CPhNarrowPhase * narrow;
    ::NRadEngine::CPhBody * b0;
    ::NRadEngine::CPhBody * b1;
    unsigned short b0id;
    unsigned short b1id;
    unsigned int pad;
    ::NRadEngine::CPhPagedTable<::NRadEngine::CPhSmallFeaturePair> * input;
    ::NRadEngine::CPhPagedTable<::NRadEngine::CPhSmallFeaturePair> * output;
    unsigned __int64 type;
    void Part0Tri1(unsigned short, unsigned short);
    void Part0Tri1();
    void Part1Tri0(unsigned short, unsigned short);
    void Part1Tri0();
    void EdgeEdge(unsigned short, unsigned short);
    void EdgeEdge();
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhNarrowCandidatesTask) == 56, "sizeof NRadEngine::SPhNarrowCandidatesTask");
static_assert(offsetof(::NRadEngine::SPhNarrowCandidatesTask, narrow) == 0, "offsetof NRadEngine::SPhNarrowCandidatesTask::narrow");
static_assert(offsetof(::NRadEngine::SPhNarrowCandidatesTask, b0) == 8, "offsetof NRadEngine::SPhNarrowCandidatesTask::b0");
static_assert(offsetof(::NRadEngine::SPhNarrowCandidatesTask, b1) == 16, "offsetof NRadEngine::SPhNarrowCandidatesTask::b1");
static_assert(offsetof(::NRadEngine::SPhNarrowCandidatesTask, b0id) == 24, "offsetof NRadEngine::SPhNarrowCandidatesTask::b0id");
static_assert(offsetof(::NRadEngine::SPhNarrowCandidatesTask, b1id) == 26, "offsetof NRadEngine::SPhNarrowCandidatesTask::b1id");
static_assert(offsetof(::NRadEngine::SPhNarrowCandidatesTask, pad) == 28, "offsetof NRadEngine::SPhNarrowCandidatesTask::pad");
static_assert(offsetof(::NRadEngine::SPhNarrowCandidatesTask, input) == 32, "offsetof NRadEngine::SPhNarrowCandidatesTask::input");
static_assert(offsetof(::NRadEngine::SPhNarrowCandidatesTask, output) == 40, "offsetof NRadEngine::SPhNarrowCandidatesTask::output");
static_assert(offsetof(::NRadEngine::SPhNarrowCandidatesTask, type) == 48, "offsetof NRadEngine::SPhNarrowCandidatesTask::type");
namespace NRadEngine {
struct SPhSaveCachePTask {
public:
    ::NRadEngine::CPhNarrowPhase * narrow;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhSaveCachePTask) == 8, "sizeof NRadEngine::SPhSaveCachePTask");
static_assert(offsetof(::NRadEngine::SPhSaveCachePTask, narrow) == 0, "offsetof NRadEngine::SPhSaveCachePTask::narrow");
namespace NRadEngine {
struct SPhSaveCacheETask {
public:
    ::NRadEngine::CPhNarrowPhase * narrow;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhSaveCacheETask) == 8, "sizeof NRadEngine::SPhSaveCacheETask");
static_assert(offsetof(::NRadEngine::SPhSaveCacheETask, narrow) == 0, "offsetof NRadEngine::SPhSaveCacheETask::narrow");
namespace NRadEngine {
struct SPhRestoreCacheCollTask {
public:
    ::NRadEngine::CPhNarrowPhase * narrow;
    unsigned __int64 from;
    unsigned __int64 count;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhRestoreCacheCollTask) == 24, "sizeof NRadEngine::SPhRestoreCacheCollTask");
static_assert(offsetof(::NRadEngine::SPhRestoreCacheCollTask, narrow) == 0, "offsetof NRadEngine::SPhRestoreCacheCollTask::narrow");
static_assert(offsetof(::NRadEngine::SPhRestoreCacheCollTask, from) == 8, "offsetof NRadEngine::SPhRestoreCacheCollTask::from");
static_assert(offsetof(::NRadEngine::SPhRestoreCacheCollTask, count) == 16, "offsetof NRadEngine::SPhRestoreCacheCollTask::count");
namespace NRadEngine {
struct SPhRestoreCacheEcllTask {
public:
    ::NRadEngine::CPhNarrowPhase * narrow;
    unsigned __int64 from;
    unsigned __int64 count;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhRestoreCacheEcllTask) == 24, "sizeof NRadEngine::SPhRestoreCacheEcllTask");
static_assert(offsetof(::NRadEngine::SPhRestoreCacheEcllTask, narrow) == 0, "offsetof NRadEngine::SPhRestoreCacheEcllTask::narrow");
static_assert(offsetof(::NRadEngine::SPhRestoreCacheEcllTask, from) == 8, "offsetof NRadEngine::SPhRestoreCacheEcllTask::from");
static_assert(offsetof(::NRadEngine::SPhRestoreCacheEcllTask, count) == 16, "offsetof NRadEngine::SPhRestoreCacheEcllTask::count");
namespace NRadEngine {
struct SPhRestoreCachePHashTask {
public:
    ::NRadEngine::CPhNarrowPhase * narrow;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhRestoreCachePHashTask) == 8, "sizeof NRadEngine::SPhRestoreCachePHashTask");
static_assert(offsetof(::NRadEngine::SPhRestoreCachePHashTask, narrow) == 0, "offsetof NRadEngine::SPhRestoreCachePHashTask::narrow");
namespace NRadEngine {
struct SPhRestoreCacheEHashTask {
public:
    ::NRadEngine::CPhNarrowPhase * narrow;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhRestoreCacheEHashTask) == 8, "sizeof NRadEngine::SPhRestoreCacheEHashTask");
static_assert(offsetof(::NRadEngine::SPhRestoreCacheEHashTask, narrow) == 0, "offsetof NRadEngine::SPhRestoreCacheEHashTask::narrow");
namespace NRadEngine {
struct SPhRestoreCollCacheTask {
public:
    ::NRadEngine::CPhNarrowPhase * narrow;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhRestoreCollCacheTask) == 8, "sizeof NRadEngine::SPhRestoreCollCacheTask");
static_assert(offsetof(::NRadEngine::SPhRestoreCollCacheTask, narrow) == 0, "offsetof NRadEngine::SPhRestoreCollCacheTask::narrow");
namespace NRadEngine {
struct SPhRestoreEcllCacheTask {
public:
    ::NRadEngine::CPhNarrowPhase * narrow;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhRestoreEcllCacheTask) == 8, "sizeof NRadEngine::SPhRestoreEcllCacheTask");
static_assert(offsetof(::NRadEngine::SPhRestoreEcllCacheTask, narrow) == 0, "offsetof NRadEngine::SPhRestoreEcllCacheTask::narrow");
#include "engine/libs/physics/cphbroadphase.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/physics/cphbody_additional.h"

namespace NRadEngine {
void SPhNarrowUpdateDOPsTask::UpdateDOPs(CPhBody &body, unsigned short t) {
    const SPhGeoFull &geof = body.Geo().Full();
    const CPhTriangle &tri = geof.triangles[t];
    volatile RAD_LONG *lock = &body.trilocks[t];
    unsigned int ftag = broad->ftag;
#ifdef LEQ_ANDROID
    for (unsigned int tries = 0; !CSysThread::AtomicUpdateVariable32(lock, 0, 1);)
        ::NLeq::WaitABit(tries);  // the thread that holds it may have lost its core
#else
    while (!CSysThread::AtomicUpdateVariable32(lock, 0, 1)) {
    }
#endif
    if (geof.partown[tri.p0] == t && !body.HasParDOP(tri.p0, ftag))
        body.ComputeParDOP(tri.p0, ftag);
    if (geof.partown[tri.p1] == t && !body.HasParDOP(tri.p1, ftag))
        body.ComputeParDOP(tri.p1, ftag);
    if (geof.partown[tri.p2] == t && !body.HasParDOP(tri.p2, ftag))
        body.ComputeParDOP(tri.p2, ftag);
    if (geof.edgeown[tri.e0] == t && !body.HasEdgDOP(tri.e0, ftag))
        body.ComputeEdgDOP(tri.e0, ftag);
    if (geof.edgeown[tri.e1] == t && !body.HasEdgDOP(tri.e1, ftag))
        body.ComputeEdgDOP(tri.e1, ftag);
    if (geof.edgeown[tri.e2] == t && !body.HasEdgDOP(tri.e2, ftag))
        body.ComputeEdgDOP(tri.e2, ftag);
    *lock = 0;
}
}

namespace NRadEngine {
void SPhNarrowUpdateDOPsTask::Main() {
    CPhPagedTableAccess<CPhSmallFeaturePair> ti_(*input);
    ti_.SetBefore(from);
    for (unsigned __int64 i = 0; i < count; ++i) {
        ti_.Next();
        const CPhSmallFeaturePair &ti = ti_.Current();
        UpdateDOPs(*b0, ti.f0);
        UpdateDOPs(*b1, ti.f1);
    }
}
}

namespace NRadEngine {
void CPhNarrowPhase::UpdateDOPs() {
    SPhNarrowUpdateDOPsTask task = {broad};
    const CTable<CPhIntersectingPair> &pairs = broad->output;
    CTable<CPhPairOutput> &pouts = broad->pairout;
    for (unsigned __int64 i = 0; i < pairs.Used(); ++i) {
        const CPhIntersectingPair &pair = pairs[i];
        CPhPairOutput &pout = pouts[i];
        task.b0 = &zone.Bodies()[pair.b0];
        task.b1 = &zone.Bodies()[pair.b1];
        task.from = 0;
        task.count = 32;
        task.input = &pout.triout;
        const unsigned __int64 used = task.input->Used();
        unsigned __int64 tasks = used / 32;
        unsigned __int64 leftover = used - tasks * 32;
        for (unsigned __int64 taskidx = 0; taskidx < tasks; ++taskidx) {
            task.from = taskidx * 32;
            PhRunTask(task, &tgroup, "ph|narrow|tridops", eTaskPriorityNormal);
        }
        if (leftover) {
            task.from = tasks * 32;
            task.count = leftover;
            PhRunTask(task, &tgroup, "ph|narrow|tridops", eTaskPriorityNormal);
        }
    }
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&tgroup, eTaskGroupSyncGroupOnly, "[CPhNarrowPhase::UpdateDOPs]");
}
}

namespace NRadEngine {
void CPhNarrowPhase::AddCandidate(CPhCtCollision &cand) {
    RAD_ASSERT(colls.Used() == cpprm.Used());
    RAD_ASSERT(colls.Used() == colls_.Used());
    unsigned int hashk = HashKey(cand.bp, cand.bt, cand.p, cand.t);
    RAD_ASSERT(InHash(cand, hashk) == false);
    AddToHash(cand, hashk);
    cpprm.Grow((const SPhDeltaParms *)0);
    cpprm[cpprm.Last()].Construct(&zone, cand);
}
}

namespace NRadEngine {
void NRadEngine::CPhNarrowPhase::AddCandidate(NRadEngine::CPhCtEdgeCollision &cand) {
    RAD_ASSERT(eclls.Used() == ceprm.Used());
    RAD_ASSERT(eclls.Used() == eclls_.Used());
    unsigned int hashk = NRadEngine::CPhNarrowPhase::HashKey(cand.be, cand.bf, cand.e, cand.f);
    RAD_ASSERT(InHash(cand, hashk) == false);
    cand.next = cehash[hashk];
    cehash[hashk] = eclls.Used();
    eclls.Grow(cand);
    ceprm.Grow((const NRadEngine::SPhEdgeDeltaParms *)0);
    ceprm[ceprm.Last()].Construct(&zone, cand);
}
}

namespace NRadEngine {
void CPhNarrowPhase::GeneratePart0Tri1(unsigned short b0id, unsigned short b1id, const CPhPagedTable<CPhSmallFeaturePair> &output) {
    CPhPagedTableAccess<CPhSmallFeaturePair> to_(output);
    while (to_.Next()) {
        const CPhSmallFeaturePair &to = to_.Current();
        CPhCtCollision coll(b0id, b1id, to.f0, to.f1);
        AddCandidate(coll);
    }
}
}

namespace NRadEngine {
void CPhNarrowPhase::GeneratePart1Tri0(unsigned short b0id, unsigned short b1id, const CPhPagedTable<CPhSmallFeaturePair> &output) {
    CPhPagedTableAccess<CPhSmallFeaturePair> to_(output);
    while (to_.Next()) {
        const CPhSmallFeaturePair &to = to_.Current();
        CPhCtCollision coll(b1id, b0id, to.f0, to.f1);
        AddCandidate(coll);
    }
}
}

namespace NRadEngine {
void CPhNarrowPhase::GenerateEdgeEdge(unsigned short b0id, unsigned short b1id, const CPhPagedTable<CPhSmallFeaturePair> &output) {
    CPhPagedTableAccess<CPhSmallFeaturePair> to_(output);
    while (to_.Next()) {
        const CPhSmallFeaturePair &to = to_.Current();
        CPhCtEdgeCollision coll(b0id, b1id, to.f0, to.f1);
        AddCandidate(coll);
    }
}
}

namespace NRadEngine {
void SPhNarrowCandidatesTask::Part0Tri1(unsigned short p, unsigned short t) {
#ifdef LEQ_ANDROID  // the cheap test first: most of these pairs are apart, and the hash is a read somewhere in a megabyte
    if (!b0->tpardops[p].dop.Intersects(b1->ttridops[t].dop))
        return;
#endif
    unsigned int hashk;
    if (narrow->colls.Used()) {
        CPhCtCollision cand(b0id, b1id, p, t);
        if (narrow->InHash(cand, hashk))
            return;
    }
    if (b0->tpardops[p].dop.Intersects(b1->ttridops[t].dop))
        output->Grow(CPhSmallFeaturePair(p, t));
}
}

namespace NRadEngine {
void SPhNarrowCandidatesTask::Part0Tri1() {
    CPhPagedTableAccess<CPhSmallFeaturePair> ti_(*input);
    while (ti_.Next()) {
        const CPhSmallFeaturePair &ti = ti_.Current();
        const SPhGeoFull &b0geof = b0->Geo().Full();
        const CPhTriangle &tri = b0geof.triangles[ti.f0];
        if (b0geof.partown[tri.p0] == ti.f0)
            Part0Tri1(tri.p0, ti.f1);
        if (b0geof.partown[tri.p1] == ti.f0)
            Part0Tri1(tri.p1, ti.f1);
        if (b0geof.partown[tri.p2] == ti.f0)
            Part0Tri1(tri.p2, ti.f1);
    }
}
}

namespace NRadEngine {
void SPhNarrowCandidatesTask::Part1Tri0(unsigned short p, unsigned short t) {
#ifdef LEQ_ANDROID  // the cheap test first: most of these pairs are apart, and the hash is a read somewhere in a megabyte
    if (!b1->tpardops[p].dop.Intersects(b0->ttridops[t].dop))
        return;
#endif
    unsigned int hashk;
    if (narrow->colls.Used()) {
        CPhCtCollision cand(b1id, b0id, p, t);
        if (narrow->InHash(cand, hashk))
            return;
    }
    if (b1->tpardops[p].dop.Intersects(b0->ttridops[t].dop))
        output->Grow(CPhSmallFeaturePair(p, t));
}
}

namespace NRadEngine {
void SPhNarrowCandidatesTask::Part1Tri0() {
    CPhPagedTableAccess<CPhSmallFeaturePair> ti_(*input);
    while (ti_.Next()) {
        const CPhSmallFeaturePair &ti = ti_.Current();
        const SPhGeoFull &b1geof = b1->Geo().Full();
        const CPhTriangle &tri = b1geof.triangles[ti.f1];
        if (b1geof.partown[tri.p0] == ti.f1)
            Part1Tri0(tri.p0, ti.f0);
        if (b1geof.partown[tri.p1] == ti.f1)
            Part1Tri0(tri.p1, ti.f0);
        if (b1geof.partown[tri.p2] == ti.f1)
            Part1Tri0(tri.p2, ti.f0);
    }
}
}

namespace NRadEngine {
void SPhNarrowCandidatesTask::EdgeEdge(unsigned short e, unsigned short f) {
#ifdef LEQ_ANDROID  // the cheap test first: most of these pairs are apart, and the hash is a read somewhere in a megabyte
    if (!b0->tedgdops[e].dop.Intersects(b1->tedgdops[f].dop))
        return;
#endif
    unsigned int hashk;
    if (narrow->eclls.Used()) {
        CPhCtEdgeCollision cand(b0id, b1id, e, f);
        if (narrow->InHash(cand, hashk))
            return;
    }
    if (b0->tedgdops[e].dop.Intersects(b1->tedgdops[f].dop))
        output->Grow(CPhSmallFeaturePair(e, f));
}
}

namespace NRadEngine {
void SPhNarrowCandidatesTask::EdgeEdge() {
    CPhPagedTableAccess<CPhSmallFeaturePair> ti_(*input);
    while (ti_.Next()) {
        const CPhSmallFeaturePair &ti = ti_.Current();
        const SPhGeoFull &b0geof = b0->Geo().Full();
        const SPhGeoFull &b1geof = b1->Geo().Full();
        const CPhTriangle &tri0 = b0geof.triangles[ti.f0];
        const CPhTriangle &tri1 = b1geof.triangles[ti.f1];
        const unsigned int own00 = b0geof.edgeown[tri0.e0] == ti.f0;
        const unsigned int own01 = b0geof.edgeown[tri0.e1] == ti.f0;
        const unsigned int own02 = b0geof.edgeown[tri0.e2] == ti.f0;
        const unsigned int own10 = b1geof.edgeown[tri1.e0] == ti.f1;
        const unsigned int own11 = b1geof.edgeown[tri1.e1] == ti.f1;
        const unsigned int own12 = b1geof.edgeown[tri1.e2] == ti.f1;
        if (own00) {
            if (own10)
                EdgeEdge(tri0.e0, tri1.e0);
            if (own11)
                EdgeEdge(tri0.e0, tri1.e1);
            if (own12)
                EdgeEdge(tri0.e0, tri1.e2);
        }
        if (own01) {
            if (own10)
                EdgeEdge(tri0.e1, tri1.e0);
            if (own11)
                EdgeEdge(tri0.e1, tri1.e1);
            if (own12)
                EdgeEdge(tri0.e1, tri1.e2);
        }
        if (own02) {
            if (own10)
                EdgeEdge(tri0.e2, tri1.e0);
            if (own11)
                EdgeEdge(tri0.e2, tri1.e1);
            if (own12)
                EdgeEdge(tri0.e2, tri1.e2);
        }
    }
}
}

namespace NRadEngine {
inline void SPhNarrowCandidatesTask::Main() {
    RAD_ASSERT(input->Used() > 0);
    RAD_ASSERT(output->Used() == 0);
    switch (type) {
    case 0:
        Part0Tri1();
        break;
    case 1:
        Part1Tri0();
        break;
    case 2:
        EdgeEdge();
        break;
    }
}
}

namespace NRadEngine {
void CPhNarrowPhase::ProcessTrianglePairs() {
    SPhNarrowCandidatesTask task = {this};
    const CTable<CPhIntersectingPair> &pairs = broad->output;
    CTable<CPhPairOutput> &pouts = broad->pairout;
    for (unsigned __int64 i = 0; i < pairs.Used(); ++i) {
        const CPhIntersectingPair &pair = pairs[i];
        CPhPairOutput &pout = pouts[i];
        task.b0 = &zone.Bodies()[pair.b0];
        task.b1 = &zone.Bodies()[pair.b1];
        task.b0id = task.b0->Id();
        task.b1id = task.b1->Id();
        task.input = &pout.triout;
        if (!task.input->Used())
            continue;
        if (task.b0->ParticleCollision() && task.b1->TriangleCollision()) {
            task.type = 0;
            task.output = &pout.ptrout;
            PhRunTask(task, &tgroup, "ph|narrow|par-tri", eTaskPriorityNormal);
        }
        if (task.b0->TriangleCollision() && task.b1->ParticleCollision()) {
            task.type = 1;
            task.output = &pout.tprout;
            PhRunTask(task, &tgroup, "ph|narrow|tri-par", eTaskPriorityNormal);
        }
        if (task.b0->EdgeCollision() && task.b1->EdgeCollision()) {
            task.type = 2;
            task.output = &pout.edgout;
            PhRunTask(task, &tgroup, "ph|narrow|edg-edg", eTaskPriorityNormal);
        }
    }
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&tgroup, eTaskGroupSyncGroupOnly, "[CPhNarrowPhase::ProcessTrianglePairs]");
}
}

namespace NRadEngine {
void CPhNarrowPhase::GenerateCandidates() {
    const CTable<CPhIntersectingPair> &pairs = broad->output;
    const CTable<CPhPairOutput> &pouts = broad->pairout;
    for (unsigned __int64 i = 0; i < pairs.Used(); ++i) {
        const CPhIntersectingPair &pair = pairs[i];
        const CPhPairOutput &pout = pouts[i];
        const CPhBody &b0 = zone.Bodies()[pair.b0];
        const CPhBody &b1 = zone.Bodies()[pair.b1];
        unsigned short b0id = b0.Id();
        unsigned short b1id = b1.Id();
        if (pout.ptrout.Used())
            GeneratePart0Tri1(b0id, b1id, pout.ptrout);
        if (pout.tprout.Used())
            GeneratePart1Tri0(b0id, b1id, pout.tprout);
        if (pout.edgout.Used())
            GenerateEdgeEdge(b0id, b1id, pout.edgout);
    }
}
}

namespace NRadEngine {
CPhNarrowPhase::CPhNarrowPhase(CPhZone &zone_, CPhBroadPhase *broad_, CPhMidPhase *mid_)
    : zone(zone_)
    , broad(broad_)
    , mid(mid_)
    , searchn(0)
    , cphash(0x40000, CMemoryContext::CurrentPtr())
    , cehash(0x40000, CMemoryContext::CurrentPtr())
    , colls(CMemParmsT<unsigned __int64>(0, 0x2000))
    , eclls(CMemParmsT<unsigned __int64>(0, 0x2000))
    , cpprm(CMemParmsT<unsigned __int64>(0, 0x2000))
    , ceprm(CMemParmsT<unsigned __int64>(0, 0x2000))
    , pcache(CMemParmsT<unsigned __int64>(0, 0x2000))
    , ecache(CMemParmsT<unsigned __int64>(0, 0x2000)) {
    CMemory::Fill(cphash.Get(), 0xff, 0x100000);
    CMemory::Fill(cehash.Get(), 0xff, 0x100000);
    cphash.SetUsed(0x40000);
    cehash.SetUsed(0x40000);
}
}

namespace NRadEngine {
void CPhNarrowPhase::FrameReset() {
    searchn = 0;
    const unsigned __int64 numcolls = colls.Used();
    for (unsigned __int64 i = 0; i < numcolls; ++i) {
        const CPhCtCollision &c = colls[i];
        cphash[HashKey(c.bp, c.bt, c.p, c.t)] = 0xffffffff;
    }
    const unsigned __int64 numeclls = eclls.Used();
    for (unsigned __int64 i = 0; i < numeclls; ++i) {
        const CPhCtEdgeCollision &c = eclls[i];
        cehash[HashKey(c.be, c.bf, c.e, c.f)] = 0xffffffff;
    }
    colls.RemoveAll();
    eclls.RemoveAll();
    cpprm.RemoveAll();
    ceprm.RemoveAll();
}
}

namespace NRadEngine {
void CPhNarrowPhase::Search() {
    Reset();
    UpdateDOPs();
    ProcessTrianglePairs();
    GenerateCandidates();
}
}

namespace NRadEngine {
void CPhNarrowPhase::ResetCache() {
    pcache.RemoveAll();
    ecache.RemoveAll();
}
}

namespace NRadEngine {
void SPhSaveCachePTask::Main() {
    SPhCtCachedCollision cc;
    for (unsigned __int64 i = 0; i < narrow->colls.Used(); ++i) {
        const CPhCtCollision &c = narrow->colls[i];
        const SPhDeltaParms &parms = narrow->cpprm[i];
        if (parms.foundatoc) {
            cc.ba = parms.pbody->Target();
            cc.bb = parms.tbody->Target();
            cc.fa = c.p;
            cc.fb = c.t;
            narrow->pcache.Grow(cc);
        }
    }
}
}

namespace NRadEngine {
void SPhSaveCacheETask::Main() {
    SPhCtCachedCollision cc;
    for (unsigned __int64 i = 0; i < narrow->eclls.Used(); ++i) {
        const CPhCtEdgeCollision &c = narrow->eclls[i];
        const SPhEdgeDeltaParms &parms = narrow->ceprm[i];
        if (parms.foundatoc) {
            cc.ba = parms.ebody->Target();
            cc.bb = parms.fbody->Target();
            cc.fa = c.e;
            cc.fb = c.f;
            narrow->ecache.Grow(cc);
        }
    }
}
}

namespace NRadEngine {
template <class T>
void PhRunTask(const T &, TTaskGroup *, const char *, ETaskPriority);

void CPhNarrowPhase::SaveCache() {
    pcache.RemoveAll();
    ecache.RemoveAll();
    SPhSaveCachePTask ptask;
    ptask.narrow = this;
    SPhSaveCacheETask etask;
    etask.narrow = this;
    if (pcache.Allocated() < colls.Allocated())
        pcache.Reserve(colls.Allocated() - pcache.Allocated());
    if (ecache.Allocated() < eclls.Allocated())
        ecache.Reserve(eclls.Allocated() - ecache.Allocated());
    PhRunTask(ptask, &tgroup, "ph|narrow|save-coll", eTaskPriorityNormal);
    PhRunTask(etask, &tgroup, "ph|narrow|save-ecll", eTaskPriorityNormal);
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&tgroup, eTaskGroupSyncGroupOnly, "[CPhNarrowPhase::SaveCache]");
}
}

namespace NRadEngine {
void SPhRestoreCacheCollTask::Main() {
    for (unsigned __int64 i = from, to = from + count; i < to; ++i) {
        SPhCtCachedCollision &cc = narrow->pcache[i];
        CPhCtCollision cn(cc.ba.Id(), cc.bb.Id(), cc.fa, cc.fb);
        narrow->colls[i] = cn;
        narrow->cpprm[i].Construct(&narrow->zone, cn);
    }
}
}

namespace NRadEngine {
void SPhRestoreCacheEcllTask::Main() {
    for (unsigned __int64 i = from, to = from + count; i < to; ++i) {
        SPhCtCachedCollision &cc = narrow->ecache[i];
        CPhCtEdgeCollision cn(cc.ba.Id(), cc.bb.Id(), cc.fa, cc.fb);
        narrow->eclls[i] = cn;
        narrow->ceprm[i].Construct(&narrow->zone, cn);
    }
}
}

namespace NRadEngine {
void SPhRestoreCachePHashTask::Main() {
    for (unsigned int i = 0; i < narrow->colls.Used(); ++i) {
        CPhCtCollision &c = narrow->colls[i];
        unsigned int hashk = CPhNarrowPhase::HashKey(c.bp, c.bt, c.p, c.t);
        c.next = narrow->cphash[hashk];
        narrow->cphash[hashk] = i;
    }
}
}

namespace NRadEngine {
void NRadEngine::SPhRestoreCacheEHashTask::Main() {
    for (unsigned int i = 0; i < narrow->eclls.Used(); i++) {
        NRadEngine::CPhCtEdgeCollision &c = narrow->eclls[i];
        unsigned int hashk = NRadEngine::CPhNarrowPhase::HashKey(c.be, c.bf, c.e, c.f);
        c.next = narrow->cehash[hashk];
        narrow->cehash[hashk] = i;
    }
}
}

namespace NRadEngine {
void CPhNarrowPhase::RestoreCollCache() {
    unsigned __int64 used = pcache.Used();
    unsigned __int64 i = used;
    while (i--) {
        SPhCtCachedCollision &cc = pcache[i];
        CPhBody *ba = cc.ba.ResolveBody();
        CPhBody *bb = cc.bb.ResolveBody();
        unsigned short ssb = 0xffff;
        if (ba && ba->StaticMultibody())
            ssb = ba->StaticMultibodyParticle(cc.fa);
        else if (bb && bb->StaticMultibody())
            ssb = bb->StaticMultibodyTriangle(cc.fb);
        if (!ba || !bb || ba->EffectBody() || bb->EffectBody() || (ba->DynamicMode() && ba->actvt_ != zone.beats) || (bb->DynamicMode() && bb->actvt_ != zone.beats) ||
            (ba->StaticMode() && bb->StaticMode()) || !zone.EvaluateBodiesCanCollide(*ba, *bb, ssb))
            pcache[i] = pcache[--used];
    }
    pcache.SetUsed(used, 0);
    colls.RemoveAll();
    cpprm.RemoveAll();
    colls.Grow((const CPhCtCollision *)0, used);
    cpprm.Grow((const SPhDeltaParms *)0, used);
    SPhRestoreCacheCollTask ctask = {this, 0, 64};
    unsigned __int64 ctasks = used / 64;
    unsigned __int64 cleftover = used - ctasks * 64;
    for (unsigned __int64 taskidx = 0; taskidx < ctasks; ++taskidx) {
        ctask.from = taskidx * 64;
        PhRunTask(ctask, &tgroup, "ph|narrow|restore-coll", eTaskPriorityNormal);
    }
    if (cleftover) {
        ctask.from = ctasks * 64;
        ctask.count = cleftover;
        PhRunTask(ctask, &tgroup, "ph|narrow|restore-coll", eTaskPriorityNormal);
    }
}
}

namespace NRadEngine {
void CPhNarrowPhase::RestoreEcllCache() {
    unsigned __int64 used = ecache.Used();
    unsigned __int64 i = used;
    while (i--) {
        SPhCtCachedCollision &cc = ecache[i];
        CPhBody *ba = cc.ba.ResolveBody();
        CPhBody *bb = cc.bb.ResolveBody();
        unsigned short ssb = 0xffff;
        if (ba && ba->StaticMultibody())
            ssb = ba->StaticMultibodyEdge(cc.fa);
        else if (bb && bb->StaticMultibody())
            ssb = bb->StaticMultibodyEdge(cc.fb);
        if (!ba || !bb || ba->EffectBody() || bb->EffectBody() || (ba->DynamicMode() && ba->actvt_ != zone.beats) || (bb->DynamicMode() && bb->actvt_ != zone.beats) ||
            (ba->StaticMode() && bb->StaticMode()) || !zone.EvaluateBodiesCanCollide(*ba, *bb, ssb))
            ecache[i] = ecache[--used];
    }
    ecache.SetUsed(used, 0);
    eclls.RemoveAll();
    ceprm.RemoveAll();
    eclls.Grow((const CPhCtEdgeCollision *)0, used);
    ceprm.Grow((const SPhEdgeDeltaParms *)0, used);
    SPhRestoreCacheEcllTask ctask = {this, 0, 64};
    unsigned __int64 ctasks = used / 64;
    unsigned __int64 cleftover = used - ctasks * 64;
    for (unsigned __int64 taskidx = 0; taskidx < ctasks; ++taskidx) {
        ctask.from = taskidx * 64;
        PhRunTask(ctask, &tgroup, "ph|narrow|restore-ecll", eTaskPriorityNormal);
    }
    if (cleftover) {
        ctask.from = ctasks * 64;
        ctask.count = cleftover;
        PhRunTask(ctask, &tgroup, "ph|narrow|restore-ecll", eTaskPriorityNormal);
    }
}
}
namespace NRadEngine {
inline void SPhRestoreCollCacheTask::Main() { narrow->RestoreCollCache(); }
}
namespace NRadEngine {
inline void SPhRestoreEcllCacheTask::Main() { narrow->RestoreEcllCache(); }
}

namespace NRadEngine {

template <class T>
void PhRunTask(const T &, TTaskGroup *, const char *, ETaskPriority);

void CPhNarrowPhase::RestoreCache()
{
    SPhRestoreCollCacheTask ptask;
    ptask.narrow = this;
    SPhRestoreEcllCacheTask etask;
    etask.narrow = this;
    PhRunTask(ptask, &tgroup, "ph|narrow|restore-coll", eTaskPriorityNormal);
    PhRunTask(etask, &tgroup, "ph|narrow|restore-ecll", eTaskPriorityNormal);
    {
        CThreadData<CTaskKernel, 0> kernel;
        kernel->SyncOnGroup(&tgroup, eTaskGroupSyncGroupOnly, "[CPhNarrowPhase::RestoreCache] caches");
    }
    SPhRestoreCachePHashTask phash;
    phash.narrow = this;
    SPhRestoreCacheEHashTask ehash;
    ehash.narrow = this;
    PhRunTask(phash, &tgroup, "ph|narrow|restore-hash-coll", eTaskPriorityNormal);
    PhRunTask(ehash, &tgroup, "ph|narrow|restore-hash-ecll", eTaskPriorityNormal);
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&tgroup, eTaskGroupSyncGroupOnly, "[CPhNarrowPhase::RestoreCache] hash tables");
}

}
