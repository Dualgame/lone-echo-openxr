#ifdef LEQ_ANDROID
#include "leq_platform.h"
#endif
#include "engine/libs/physics/cphpagedpool.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14FuryPhBroadPhase; }}
namespace NRadEngine { namespace NRadGame { class CR14FuryPhBody; }}
namespace NRadEngine { namespace NRadGame { class CR14FuryPhSmallFeaturePair; }}
namespace NRadEngine { namespace NRadGame { class CR14FuryPhNarrowPhase; }}
namespace NRadEngine { namespace NRadGame {
struct SR14FuryPhNarrowUpdateDOPsTask {
public:
    ::NRadEngine::NRadGame::CR14FuryPhBroadPhase * broad;
    unsigned __int64 from;
    unsigned __int64 count;
    ::NRadEngine::NRadGame::CR14FuryPhBody * b0;
    ::NRadEngine::NRadGame::CR14FuryPhBody * b1;
    ::NRadEngine::CPhPagedTable<::NRadEngine::NRadGame::CR14FuryPhSmallFeaturePair> * input;
    void UpdateDOPs(::NRadEngine::NRadGame::CR14FuryPhBody &, unsigned short);
    void Main();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14FuryPhNarrowUpdateDOPsTask) == 48, "sizeof NRadEngine::NRadGame::SR14FuryPhNarrowUpdateDOPsTask");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhNarrowUpdateDOPsTask, broad) == 0, "offsetof NRadEngine::NRadGame::SR14FuryPhNarrowUpdateDOPsTask::broad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhNarrowUpdateDOPsTask, from) == 8, "offsetof NRadEngine::NRadGame::SR14FuryPhNarrowUpdateDOPsTask::from");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhNarrowUpdateDOPsTask, count) == 16, "offsetof NRadEngine::NRadGame::SR14FuryPhNarrowUpdateDOPsTask::count");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhNarrowUpdateDOPsTask, b0) == 24, "offsetof NRadEngine::NRadGame::SR14FuryPhNarrowUpdateDOPsTask::b0");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhNarrowUpdateDOPsTask, b1) == 32, "offsetof NRadEngine::NRadGame::SR14FuryPhNarrowUpdateDOPsTask::b1");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhNarrowUpdateDOPsTask, input) == 40, "offsetof NRadEngine::NRadGame::SR14FuryPhNarrowUpdateDOPsTask::input");
namespace NRadEngine { namespace NRadGame {
struct SR14FuryPhNarrowCandidatesTask {
public:
    ::NRadEngine::NRadGame::CR14FuryPhNarrowPhase * narrow;
    ::NRadEngine::NRadGame::CR14FuryPhBody * b0;
    ::NRadEngine::NRadGame::CR14FuryPhBody * b1;
    unsigned short b0id;
    unsigned short b1id;
    unsigned int pad;
    ::NRadEngine::CPhPagedTable<::NRadEngine::NRadGame::CR14FuryPhSmallFeaturePair> * input;
    ::NRadEngine::CPhPagedTable<::NRadEngine::NRadGame::CR14FuryPhSmallFeaturePair> * output;
    unsigned __int64 type;
    void Part0Tri1(unsigned short, unsigned short);
    void Part0Tri1();
    void Part1Tri0(unsigned short, unsigned short);
    void Part1Tri0();
    void EdgeEdge(unsigned short, unsigned short);
    void EdgeEdge();
    void Main();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14FuryPhNarrowCandidatesTask) == 56, "sizeof NRadEngine::NRadGame::SR14FuryPhNarrowCandidatesTask");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhNarrowCandidatesTask, narrow) == 0, "offsetof NRadEngine::NRadGame::SR14FuryPhNarrowCandidatesTask::narrow");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhNarrowCandidatesTask, b0) == 8, "offsetof NRadEngine::NRadGame::SR14FuryPhNarrowCandidatesTask::b0");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhNarrowCandidatesTask, b1) == 16, "offsetof NRadEngine::NRadGame::SR14FuryPhNarrowCandidatesTask::b1");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhNarrowCandidatesTask, b0id) == 24, "offsetof NRadEngine::NRadGame::SR14FuryPhNarrowCandidatesTask::b0id");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhNarrowCandidatesTask, b1id) == 26, "offsetof NRadEngine::NRadGame::SR14FuryPhNarrowCandidatesTask::b1id");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhNarrowCandidatesTask, pad) == 28, "offsetof NRadEngine::NRadGame::SR14FuryPhNarrowCandidatesTask::pad");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhNarrowCandidatesTask, input) == 32, "offsetof NRadEngine::NRadGame::SR14FuryPhNarrowCandidatesTask::input");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhNarrowCandidatesTask, output) == 40, "offsetof NRadEngine::NRadGame::SR14FuryPhNarrowCandidatesTask::output");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhNarrowCandidatesTask, type) == 48, "offsetof NRadEngine::NRadGame::SR14FuryPhNarrowCandidatesTask::type");
#include "game/r14/r14game/cr14furyphnarrowphase.h"
#include "game/r14/r14game/cr14furyphbody.h"
#include "engine/libs/physics/cphgeo.h"
namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14FuryPhNarrowPhase::HashKey(unsigned int a, unsigned int b, unsigned int c, unsigned int d) {
    return (a ^ (b << 4) ^ (b >> 14) ^ (c << 8) ^ (c >> 10) ^ (d << 12) ^ (c >> 6)) & 0x3ffff;
}
inline void CR14FuryPhCtCollision::Set(unsigned short bodyp, unsigned short bodyt, unsigned short par, unsigned short tri) {
    bp = bodyp;
    bt = bodyt;
    p = par;
    t = tri;
}
inline CR14FuryPhCtCollision::CR14FuryPhCtCollision(unsigned short bodyp, unsigned short bodyt, unsigned short par, unsigned short tri) : next(0xffffffff) {
    Set(bodyp, bodyt, par, tri);
}
inline void CR14FuryPhCtEdgeCollision::Set(unsigned short bodye, unsigned short bodyf, unsigned short edge0, unsigned short edge1) {
    RAD_ASSERT(bodye > bodyf);
    if (bodye < bodyf) {
        be = bodye;
        bf = bodyf;
        e = edge0;
        f = edge1;
    } else {
        be = bodyf;
        bf = bodye;
        e = edge1;
        f = edge0;
    }
}
inline CR14FuryPhCtEdgeCollision::CR14FuryPhCtEdgeCollision(unsigned short bodye, unsigned short bodyf, unsigned short edge0, unsigned short edge1) : next(0xffffffff) {
    Set(bodye, bodyf, edge0, edge1);
}
inline void CR14FuryPhNarrowPhase::AddToHash(CR14FuryPhCtCollision &c, unsigned int hashk) {
    c.next = cphash[hashk];
    cphash[hashk] = colls.Used();
    colls.Grow(c);
}
inline void CR14FuryPhNarrowPhase::AddToHash(CR14FuryPhCtEdgeCollision &c, unsigned int hashk) {
    c.next = cehash[hashk];
    cehash[hashk] = eclls.Used();
    eclls.Grow(c);
}
inline unsigned int CR14FuryPhNarrowPhase::InHash(const CR14FuryPhCtCollision &c, unsigned int &hashk) const {
    hashk = HashKey(c.bp, c.bt, c.p, c.t);
    unsigned int i = cphash[hashk];
    while (i != 0xffffffff) {
        const CR14FuryPhCtCollision &o = colls[i];
        if (o.bp == c.bp && o.bt == c.bt && o.p == c.p && o.t == c.t)
            return 1;
        i = o.next;
    }
    return 0;
}
inline unsigned int CR14FuryPhNarrowPhase::InHash(const CR14FuryPhCtEdgeCollision &c, unsigned int &hashk) const {
    hashk = HashKey(c.be, c.bf, c.e, c.f);
    unsigned int i = cehash[hashk];
    while (i != 0xffffffff) {
        const CR14FuryPhCtEdgeCollision &o = eclls[i];
        if (o.be == c.be && o.bf == c.bf && o.e == c.e && o.f == c.f)
            return 1;
        i = o.next;
    }
    return 0;
}
}}
#include "game/r14/r14game/cr14furyphnarrowphase.h"
#include "game/r14/r14game/cr14furyphbroadphase.h"
#include "game/r14/r14game/cr14furyphbody.h"
#include "game/r14/r14game/cr14furyphzone.h"
#include "engine/libs/physics/cphpagedpool.h"
#include "engine/libs/physics/cphsystem.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/essentials/cmemorycontext.h"
namespace NRadEngine { namespace NRadGame {
void SR14FuryPhNarrowUpdateDOPsTask::UpdateDOPs(CR14FuryPhBody &body, unsigned short t) {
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
}}
namespace NRadEngine { namespace NRadGame {
void SR14FuryPhNarrowUpdateDOPsTask::Main() {
    CPhPagedTableAccess<CR14FuryPhSmallFeaturePair> ti_(*input);
    ti_.SetBefore(from);
    for (unsigned __int64 i = 0; i < count; ++i) {
        ti_.Next();
        const CR14FuryPhSmallFeaturePair &ti = ti_.Current();
        UpdateDOPs(*b0, ti.f0);
        UpdateDOPs(*b1, ti.f1);
    }
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14FuryPhNarrowPhase::UpdateDOPs() {
    SR14FuryPhNarrowUpdateDOPsTask task = {broad};
    const CTable<CR14FuryPhIntersectingPair> &pairs = broad->output;
    CTable<CR14FuryPhPairOutput> &pouts = broad->pairout;
    for (unsigned __int64 i = 0; i < pairs.Used(); ++i) {
        const CR14FuryPhIntersectingPair &pair = pairs[i];
        CR14FuryPhPairOutput &pout = pouts[i];
        task.b0 = &zone.Body(pair.b0);
        task.b1 = &zone.Body(pair.b1);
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
    kernel->SyncOnGroup(&tgroup, eTaskGroupSyncGroupOnly, "[CR14FuryPhNarrowPhase::UpdateDOPs]");
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14FuryPhNarrowPhase::AddCandidate(CR14FuryPhCtCollision &cand) {
    RAD_ASSERT(colls.Used() == cpprm.Used());
    unsigned int hashk = HashKey(cand.bp, cand.bt, cand.p, cand.t);
    RAD_ASSERT(InHash(cand, hashk) == false);
    AddToHash(cand, hashk);
    cpprm.Grow((const SR14FuryPhDeltaParms *)0);
    cpprm[cpprm.Last()].Construct(&zone, cand);
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14FuryPhNarrowPhase::AddCandidate(CR14FuryPhCtEdgeCollision &cand) {
    RAD_ASSERT(eclls.Used() == ceprm.Used());
    unsigned int hashk = CR14FuryPhNarrowPhase::HashKey(cand.be, cand.bf, cand.e, cand.f);
    RAD_ASSERT(InHash(cand, hashk) == false);
    cand.next = cehash[hashk];
    cehash[hashk] = eclls.Used();
    eclls.Grow(cand);
    ceprm.Grow((const SR14FuryPhEdgeDeltaParms *)0);
    ceprm[ceprm.Last()].Construct(&zone, cand);
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14FuryPhNarrowPhase::GeneratePart0Tri1(unsigned short b0id, unsigned short b1id, const CPhPagedTable<CR14FuryPhSmallFeaturePair> &output) {
    CPhPagedTableAccess<CR14FuryPhSmallFeaturePair> to_(output);
    while (to_.Next()) {
        const CR14FuryPhSmallFeaturePair &to = to_.Current();
        CR14FuryPhCtCollision coll(b0id, b1id, to.f0, to.f1);
        AddCandidate(coll);
    }
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14FuryPhNarrowPhase::GeneratePart1Tri0(unsigned short b0id, unsigned short b1id, const CPhPagedTable<CR14FuryPhSmallFeaturePair> &output) {
    CPhPagedTableAccess<CR14FuryPhSmallFeaturePair> to_(output);
    while (to_.Next()) {
        const CR14FuryPhSmallFeaturePair &to = to_.Current();
        CR14FuryPhCtCollision coll(b1id, b0id, to.f0, to.f1);
        AddCandidate(coll);
    }
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14FuryPhNarrowPhase::GenerateEdgeEdge(unsigned short b0id, unsigned short b1id, const CPhPagedTable<CR14FuryPhSmallFeaturePair> &output) {
    CPhPagedTableAccess<CR14FuryPhSmallFeaturePair> to_(output);
    while (to_.Next()) {
        const CR14FuryPhSmallFeaturePair &to = to_.Current();
        CR14FuryPhCtEdgeCollision coll(b0id, b1id, to.f0, to.f1);
        AddCandidate(coll);
    }
}
}}
namespace NRadEngine { namespace NRadGame {
void SR14FuryPhNarrowCandidatesTask::Part0Tri1(unsigned short p, unsigned short t) {
    unsigned int hashk;
    if (narrow->colls.Used()) {
        CR14FuryPhCtCollision cand(b0id, b1id, p, t);
        if (narrow->InHash(cand, hashk))
            return;
    }
    if (b0->tpardops[p].dop.Intersects(b1->ttridops[t].dop))
        output->Grow(CR14FuryPhSmallFeaturePair(p, t));
}
}}
namespace NRadEngine { namespace NRadGame {
void SR14FuryPhNarrowCandidatesTask::Part0Tri1() {
    CPhPagedTableAccess<CR14FuryPhSmallFeaturePair> ti_(*input);
    while (ti_.Next()) {
        const CR14FuryPhSmallFeaturePair &ti = ti_.Current();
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
}}
namespace NRadEngine { namespace NRadGame {
void SR14FuryPhNarrowCandidatesTask::Part1Tri0(unsigned short p, unsigned short t) {
    unsigned int hashk;
    if (narrow->colls.Used()) {
        CR14FuryPhCtCollision cand(b1id, b0id, p, t);
        if (narrow->InHash(cand, hashk))
            return;
    }
    if (b1->tpardops[p].dop.Intersects(b0->ttridops[t].dop))
        output->Grow(CR14FuryPhSmallFeaturePair(p, t));
}
}}
namespace NRadEngine { namespace NRadGame {
void SR14FuryPhNarrowCandidatesTask::Part1Tri0() {
    CPhPagedTableAccess<CR14FuryPhSmallFeaturePair> ti_(*input);
    while (ti_.Next()) {
        const CR14FuryPhSmallFeaturePair &ti = ti_.Current();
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
}}
namespace NRadEngine { namespace NRadGame {
void SR14FuryPhNarrowCandidatesTask::EdgeEdge(unsigned short b0edge, unsigned short b1edge) {
    if (narrow->eclls.Used()) {
        CR14FuryPhCtEdgeCollision cand(b0id, b1id, b0edge, b1edge);
        unsigned int hashk;
        if (narrow->InHash(cand, hashk))
            return;
    }
    RAD_ASSERT(b0->HasEdgDOP(b0edge, narrow->broad->ftag));
    RAD_ASSERT(b1->HasEdgDOP(b1edge, narrow->broad->ftag));
    if (b0->tedgdops[b0edge].dop.Intersects(b1->tedgdops[b1edge].dop))
        output->Grow(CR14FuryPhSmallFeaturePair(b0edge, b1edge));
}
}}

namespace NRadEngine { namespace NRadGame {
void SR14FuryPhNarrowCandidatesTask::EdgeEdge() {
    CPhPagedTableAccess<CR14FuryPhSmallFeaturePair> ti_(*input);
    while (ti_.Next()) {
        const CR14FuryPhSmallFeaturePair &ti = ti_.Current();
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
}}

namespace NRadEngine { namespace NRadGame {
inline void SR14FuryPhNarrowCandidatesTask::Main() {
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
}}
namespace NRadEngine { namespace NRadGame {
void CR14FuryPhNarrowPhase::ProcessTrianglePairs() {
    SR14FuryPhNarrowCandidatesTask task = {this};
    const CTable<CR14FuryPhIntersectingPair> &pairs = broad->output;
    CTable<CR14FuryPhPairOutput> &pouts = broad->pairout;
    for (unsigned __int64 i = 0; i < pairs.Used(); ++i) {
        const CR14FuryPhIntersectingPair &pair = pairs[i];
        CR14FuryPhPairOutput &pout = pouts[i];
        task.b0 = &zone.Body(pair.b0);
        task.b1 = &zone.Body(pair.b1);
        task.b0id = task.b0->Id();
        task.b1id = task.b1->Id();
        task.input = &pout.triout;
        if (!task.input->Used())
            continue;
        task.type = 0;
        task.output = &pout.ptrout;
        PhRunTask(task, &tgroup, "ph|narrow|par-tri", eTaskPriorityNormal);
        task.type = 1;
        task.output = &pout.tprout;
        PhRunTask(task, &tgroup, "ph|narrow|tri-par", eTaskPriorityNormal);
        task.type = 2;
        task.output = &pout.edgout;
        PhRunTask(task, &tgroup, "ph|narrow|edg-edg", eTaskPriorityNormal);
    }
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&tgroup, eTaskGroupSyncGroupOnly, "[CR14FuryPhNarrowPhase::ProcessTrianglePairs]");
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14FuryPhNarrowPhase::GenerateCandidates() {
    const CTable<CR14FuryPhIntersectingPair> &pairs = broad->output;
    const CTable<CR14FuryPhPairOutput> &pouts = broad->pairout;
    for (unsigned __int64 i = 0; i < pairs.Used(); ++i) {
        const CR14FuryPhIntersectingPair &pair = pairs[i];
        const CR14FuryPhPairOutput &pout = pouts[i];
        CR14FuryPhBody &b0 = zone.Body(pair.b0);
        CR14FuryPhBody &b1 = zone.Body(pair.b1);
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
}}

namespace NRadEngine { namespace NRadGame {
CR14FuryPhNarrowPhase::CR14FuryPhNarrowPhase(CR14FuryPhZone &zone, CR14FuryPhBroadPhase *broad, CR14FuryPhMidPhase *mid)
    : zone(zone),
      broad(broad),
      mid(mid),
      searchn(0),
      tgroup(0),
      cphash(0x40000, CMemoryContext::CurrentPtr()),
      cehash(0x40000, CMemoryContext::CurrentPtr()),
      colls(CMemParmsT<unsigned __int64>(0, 0x2000, CMemoryContext::CurrentPtr())),
      eclls(CMemParmsT<unsigned __int64>(0, 0x2000, CMemoryContext::CurrentPtr())),
      cpprm(CMemParmsT<unsigned __int64>(0, 0x2000, CMemoryContext::CurrentPtr())),
      ceprm(CMemParmsT<unsigned __int64>(0, 0x2000, CMemoryContext::CurrentPtr())),
      pcache(CMemParmsT<unsigned __int64>(0, 0x2000, CMemoryContext::CurrentPtr())),
      ecache(CMemParmsT<unsigned __int64>(0, 0x2000, CMemoryContext::CurrentPtr())) {
    CMemory::Fill(cphash.Get(), 0xff, 0x100000);
    CMemory::Fill(cehash.Get(), 0xff, 0x100000);
    cphash.SetUsed(0x40000);
    cehash.SetUsed(0x40000);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14FuryPhNarrowPhase::FrameReset() {
    searchn = 0;
    const unsigned __int64 numcolls = colls.Used();
    for (unsigned __int64 i = 0; i < numcolls; ++i) {
        const CR14FuryPhCtCollision &c = colls[i];
        cphash[HashKey(c.bp, c.bt, c.p, c.t)] = 0xffffffff;
    }
    const unsigned __int64 numeclls = eclls.Used();
    for (unsigned __int64 i = 0; i < numeclls; ++i) {
        const CR14FuryPhCtEdgeCollision &c = eclls[i];
        cehash[HashKey(c.be, c.bf, c.e, c.f)] = 0xffffffff;
    }
    colls.RemoveAll();
    eclls.RemoveAll();
    cpprm.RemoveAll();
    ceprm.RemoveAll();
}
}}

#include "game/r14/r14game/cr14furyphnarrowphase.h"
namespace NRadEngine { namespace NRadGame {
void CR14FuryPhNarrowPhase::Search() {
    Reset();
    UpdateDOPs();
    ProcessTrianglePairs();
    GenerateCandidates();
}
}}
