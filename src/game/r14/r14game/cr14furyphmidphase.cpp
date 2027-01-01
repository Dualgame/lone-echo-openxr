#ifdef LEQ_ANDROID
#include "leq_platform.h"
#endif
#include "engine/libs/containers/cbitmap.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include <stddef.h>
#include "game/r14/r14game/cr14furyphbody.h"
#include "multicore/ctaskkernel.h"
#include "components/scriptnodes/cactivecheckpointexpression.h"
#include "multicore/ctaskscheduler.h"
#include "containers/cstackallocator.h"
#include "threading/cthreaddata.h"
#include "physics/cphbody.h"
#include "game/r14/r14game/cr14furyphbroadphase.h"
#include "game/r14/r14game/cr14furyphmidphase.h"
#include "game/r14/r14game/cr14furyphzone.h"
namespace NRadEngine { namespace NRadGame { class CR14FuryPhMidPhase; }}
namespace NRadEngine { namespace NRadGame { class CR14FuryPhBody; }}
namespace NRadEngine { namespace NRadGame { struct SOutput; }}
namespace NRadEngine { namespace NRadGame { class CR14FuryPhIntersectingPair; }}
namespace NRadEngine { class CSparseGrid; }
namespace NRadEngine { class CVxAddress; }
namespace NRadEngine { namespace NRadGame { class CR14FuryPhPairOutput; }}
namespace NRadEngine { class CStackAllocator; }
namespace NRadEngine { struct TTaskGroup; }
namespace NRadEngine { namespace NRadGame {
struct SOutput {
public:
    ::NRadEngine::CSimpleTable<unsigned short> tris;
    ::NRadEngine::CBitMap map;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SOutput) == 72, "sizeof NRadEngine::NRadGame::SOutput");
static_assert(offsetof(::NRadEngine::NRadGame::SOutput, tris) == 0, "offsetof NRadEngine::NRadGame::SOutput::tris");
static_assert(offsetof(::NRadEngine::NRadGame::SOutput, map) == 32, "offsetof NRadEngine::NRadGame::SOutput::map");
namespace NRadEngine { namespace NRadGame {
struct SR14FuryPhMidFindTrianglesTask {
public:
    ::NRadEngine::NRadGame::CR14FuryPhMidPhase * mid;
    ::NRadEngine::NRadGame::CR14FuryPhBody * body;
    ::NRadEngine::NRadGame::SOutput * outp;
    ::NRadEngine::NRadGame::CR14FuryPhIntersectingPair * pair;
    unsigned __int64 from;
    unsigned __int64 count;
    ::NRadEngine::CSparseGrid * grid;
    unsigned int Voxel(::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress);
    void Main();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14FuryPhMidFindTrianglesTask) == 56, "sizeof NRadEngine::NRadGame::SR14FuryPhMidFindTrianglesTask");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhMidFindTrianglesTask, mid) == 0, "offsetof NRadEngine::NRadGame::SR14FuryPhMidFindTrianglesTask::mid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhMidFindTrianglesTask, body) == 8, "offsetof NRadEngine::NRadGame::SR14FuryPhMidFindTrianglesTask::body");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhMidFindTrianglesTask, outp) == 16, "offsetof NRadEngine::NRadGame::SR14FuryPhMidFindTrianglesTask::outp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhMidFindTrianglesTask, pair) == 24, "offsetof NRadEngine::NRadGame::SR14FuryPhMidFindTrianglesTask::pair");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhMidFindTrianglesTask, from) == 32, "offsetof NRadEngine::NRadGame::SR14FuryPhMidFindTrianglesTask::from");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhMidFindTrianglesTask, count) == 40, "offsetof NRadEngine::NRadGame::SR14FuryPhMidFindTrianglesTask::count");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhMidFindTrianglesTask, grid) == 48, "offsetof NRadEngine::NRadGame::SR14FuryPhMidFindTrianglesTask::grid");
namespace NRadEngine { namespace NRadGame {
struct SR14FuryPhMidGenerateOutputTask {
public:
    ::NRadEngine::NRadGame::CR14FuryPhMidPhase * mid;
    const ::NRadEngine::CTable<::NRadEngine::NRadGame::CR14FuryPhIntersectingPair> * bpairs;
    const ::NRadEngine::CTable<::NRadEngine::NRadGame::CR14FuryPhPairOutput> * bouts;
    ::NRadEngine::NRadGame::CR14FuryPhIntersectingPair * pair;
    ::NRadEngine::NRadGame::CR14FuryPhPairOutput * pout;
    void GetOutputSizes(::NRadEngine::NRadGame::CR14FuryPhBody &, unsigned __int64 &, unsigned __int64 &, unsigned __int64 &, unsigned int &);
    void SetupOutputTables(::NRadEngine::CStackAllocator *, ::NRadEngine::CSimpleTable<::NRadEngine::NRadGame::SOutput> &, unsigned __int64, unsigned __int64);
    void ReleaseOutputTables(::NRadEngine::CStackAllocator *, ::NRadEngine::CSimpleTable<::NRadEngine::NRadGame::SOutput> &);
    void FindInterferingTriangles(::NRadEngine::NRadGame::CR14FuryPhBody &, ::NRadEngine::CSimpleTable<::NRadEngine::NRadGame::SOutput> &, ::NRadEngine::TTaskGroup &, unsigned __int64, unsigned __int64, unsigned int);
    void GenerateOutput(::NRadEngine::NRadGame::CR14FuryPhBody &, ::NRadEngine::NRadGame::CR14FuryPhBody &, ::NRadEngine::CSimpleTable<::NRadEngine::NRadGame::SOutput> &, ::NRadEngine::CSimpleTable<::NRadEngine::NRadGame::SOutput> &);
    void Main(unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14FuryPhMidGenerateOutputTask) == 40, "sizeof NRadEngine::NRadGame::SR14FuryPhMidGenerateOutputTask");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhMidGenerateOutputTask, mid) == 0, "offsetof NRadEngine::NRadGame::SR14FuryPhMidGenerateOutputTask::mid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhMidGenerateOutputTask, bpairs) == 8, "offsetof NRadEngine::NRadGame::SR14FuryPhMidGenerateOutputTask::bpairs");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhMidGenerateOutputTask, bouts) == 16, "offsetof NRadEngine::NRadGame::SR14FuryPhMidGenerateOutputTask::bouts");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhMidGenerateOutputTask, pair) == 24, "offsetof NRadEngine::NRadGame::SR14FuryPhMidGenerateOutputTask::pair");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhMidGenerateOutputTask, pout) == 32, "offsetof NRadEngine::NRadGame::SR14FuryPhMidGenerateOutputTask::pout");
#include "essentials/cmemory.h"
#include "numerics/cgeomath_impl.h"

namespace NRadEngine { namespace NRadGame {
static unsigned int NoSeparationInDir(const C3Vector &dir, const C3Vector &a0, const C3Vector &a1, const C3Vector &a2, const C3Vector &b0,
                                      const C3Vector &b1, const C3Vector &b2, C3Vector a3, C3Vector a4, C3Vector a5, C3Vector b3, C3Vector b4,
                                      C3Vector b5)
{
    float a[6];
    a[0] = C3Vector::Dot(a0, dir);
    a[1] = C3Vector::Dot(a1, dir);
    a[2] = C3Vector::Dot(a2, dir);
    a[3] = C3Vector::Dot(a3, dir);
    a[4] = C3Vector::Dot(a4, dir);
    a[5] = C3Vector::Dot(a5, dir);
    float b[6];
    b[0] = C3Vector::Dot(b0, dir);
    b[1] = C3Vector::Dot(b1, dir);
    b[2] = C3Vector::Dot(b2, dir);
    b[3] = C3Vector::Dot(b3, dir);
    b[4] = C3Vector::Dot(b4, dir);
    b[5] = C3Vector::Dot(b5, dir);
    float amin = a[0];
    float bmin = b[0];
    float amax = a[0];
    float bmax = b[0];
    for (unsigned __int64 i = 1; i < 6; ++i) {
        amin = CMath::Min(amin, a[i]);
        bmin = CMath::Min(bmin, b[i]);
        amax = CMath::Max(amax, a[i]);
        bmax = CMath::Max(bmax, b[i]);
    }
    float tolerance = 0.0003f * dir.Mag();
    return amin <= bmax + tolerance && bmin <= amax + tolerance;
}
}}

namespace NRadEngine { namespace NRadGame {
static unsigned int NoSeparation(const C3Vector &a0, const C3Vector &a1, const C3Vector &a2, const C3Vector &b0, const C3Vector &b1,
                                 const C3Vector &b2, C3Vector a3, C3Vector a4, C3Vector a5, C3Vector b3, C3Vector b4, C3Vector b5)
{
    const float sixth = 1.0f / 6.0f;
    C3Vector c0 = (a0 + a1 + a2 + b0 + b1 + b2) * sixth;
    C3Vector c1 = (a3 + a4 + a5 + b3 + b4 + b5) * sixth;
    C3Vector offset = c1 - c0;
    C3Vector an0 = C3Vector::Cross(a0, a1, a2);
    C3Vector an1 = C3Vector::Cross(a3, a4, a5);
    C3Vector bn0 = C3Vector::Cross(b0, b1, a2);
    C3Vector bn1 = C3Vector::Cross(b3, b4, a5);
    a3 -= offset;
    a4 -= offset;
    a5 -= offset;
    b3 -= offset;
    b4 -= offset;
    b5 -= offset;
    return NoSeparationInDir(an0 + an1, a0, a1, a2, b0, b1, b2, a3, a4, a5, b3, b4, b5) &&
           NoSeparationInDir(bn0 + bn1, a0, a1, a2, b0, b1, b2, a3, a4, a5, b3, b4, b5);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14FuryPhMidPhase::TestTriangleParticipation(const CR14FuryPhIntersectingPair &pair, CR14FuryPhBody &body, unsigned __int64 idx,
                                                           CSimpleTable<unsigned short> *tris)
{
    SPhTriTaggedDOP &tridop = body.ttridops[idx];
    volatile RAD_LONG &lock = body.ttridoplocks[idx];
    if (!body.HasTriDOP(idx, broad->ftag)) {
#ifdef LEQ_ANDROID
        for (unsigned int tries = 0; !CSysThread::AtomicUpdateVariable32(&lock, 0, 1);)
            ::NLeq::WaitABit(tries);  // the thread that holds it may have lost its core
#else
        while (!CSysThread::AtomicUpdateVariable32(&lock, 0, 1)) {
        }
#endif
        body.ComputeTriDOP(idx, broad->ftag);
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
    if (tridop.dop.Intersects(pair.idop)) {
        tris->Grow(static_cast<unsigned short>(idx));
        return 1;
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void SR14FuryPhMidFindTrianglesTask::Main()
{
    for (unsigned __int64 i = from, to = from + count; i < to; ++i)
        mid->TestTriangleParticipation(*pair, *body, i, &outp->tris);
}
}}

namespace NRadEngine { namespace NRadGame {
inline void SR14FuryPhMidGenerateOutputTask::GetOutputSizes(CR14FuryPhBody &body, unsigned __int64 &tasks, unsigned __int64 &count, unsigned __int64 &left,
                                                            unsigned int &query) {
    RAD_ASSERT(items > 0);
    RAD_ASSERT(left < items);
    count = body.NumSurfaceTriangles();
    tasks = count / 0x60;
    left = count - tasks * 0x60;
    count = 0x60;
    query = 0;
}
}
}

namespace NRadEngine { namespace NRadGame {
void SR14FuryPhMidGenerateOutputTask::SetupOutputTables(CStackAllocator *alloc, CSimpleTable<SOutput> &outputs, unsigned __int64 tasks,
                                                        unsigned __int64 items)
{
    ++tasks;
    RAD_ASSERT(tasks > 0 && items > 0);
    outputs.AllocTemp(*alloc, tasks);
    for (unsigned __int64 i = 0; i < tasks; ++i) {
        outputs.Grow();
        SOutput &out = outputs.GetLast();
        CMemory::Construct<SOutput>(&out);
        out.tris.AllocTemp(*alloc, items);
        out.map.Setup(alloc, items);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void SR14FuryPhMidGenerateOutputTask::ReleaseOutputTables(CStackAllocator *alloc, CSimpleTable<SOutput> &outputs)
{
    unsigned __int64 i = outputs.Used();
    while (i > 0) {
        --i;
        SOutput &out = outputs[i];
        out.map.Reset();
        out.tris.FreeTemp(*alloc);
        CMemory::Destruct(&out);
    }
    outputs.FreeTemp(*alloc);
}
}}

namespace NRadEngine {
template <class T> void PhRunTask(const T &task, TTaskGroup *group, const char *name, ETaskPriority priority);
}

void NRadEngine::NRadGame::SR14FuryPhMidGenerateOutputTask::FindInterferingTriangles(
    NRadEngine::NRadGame::CR14FuryPhBody &body,
    NRadEngine::CSimpleTable<NRadEngine::NRadGame::SOutput> &outputs,
    NRadEngine::TTaskGroup &group,
    unsigned __int64 tasks, unsigned __int64 leftover, unsigned int query)
{
    NRadEngine::NRadGame::SR14FuryPhMidFindTrianglesTask task;
    task.mid = mid;
    task.body = &body;
    task.outp = 0;
    task.pair = pair;
    task.from = 0;
    task.count = 0x60;
    task.grid = 0;
    for (unsigned __int64 i = 0; i < tasks; ++i) {
        task.from = i * 0x60;
        task.outp = &outputs[i];
        PhRunTask(task, &group, "ph|mid|gentris", eTaskPriorityNormal);
    }
    if (leftover) {
        task.from = tasks * 0x60;
        task.count = leftover;
        task.outp = &outputs[tasks];
        task.Main();
    }
}

namespace NRadEngine { namespace NRadGame {
void SR14FuryPhMidGenerateOutputTask::GenerateOutput(CR14FuryPhBody &b0, CR14FuryPhBody &b1, CSimpleTable<SOutput> &b0out, CSimpleTable<SOutput> &b1out)
{
    RAD_ASSERT(b0.Active() || b1.Active());
    const CTable<C3Vector> &b0qs = b0.particleqs;
    const CTable<C3Vector> &b0ps = b0.particleps;
    const CTable<C3Vector> &b1qs = b1.particleqs;
    const CTable<C3Vector> &b1ps = b1.particleps;
    const unsigned int swept = 1;
    CR14FuryPhSmallFeaturePair fpair(0xffff, 0xffff);
    for (unsigned __int64 x = 0; x < b0out.Used(); ++x) {
        CSimpleTable<unsigned short> &tris0 = b0out[x].tris;
        for (unsigned __int64 i = 0; i < tris0.Used(); ++i) {
            fpair.f0 = tris0[i];
            RAD_ASSERT(b0.HasTriDOP(fpair.f0, 0));
            const SPhTriTaggedDOP &td0 = b0.ttridops[fpair.f0];
            const CPhTriangle &tri0 = b0.Geo().Full().triangles[fpair.f0];
            for (unsigned __int64 y = 0; y < b1out.Used(); ++y) {
                CSimpleTable<unsigned short> &tris1 = b1out[y].tris;
                for (unsigned __int64 j = 0; j < tris1.Used(); ++j) {
                    fpair.f1 = tris1[j];
                    RAD_ASSERT(b1.HasTriDOP(fpair.f1, 0));
                    const SPhTriTaggedDOP &td1 = b1.ttridops[fpair.f1];
                    if (!td0.dop.Intersects(td1.dop))
                        continue;
                    const CPhTriangle &tri1 = b1.Geo().Full().triangles[fpair.f1];
                    if (!NoSeparation(b0qs[tri0.p0], b0qs[tri0.p1], b0qs[tri0.p2], b1qs[tri1.p0], b1qs[tri1.p1], b1qs[tri1.p2], b0ps[tri0.p0],
                                      b0ps[tri0.p1], b0ps[tri0.p2], b1ps[tri1.p0], b1ps[tri1.p1], b1ps[tri1.p2]))
                        continue;
                    if (swept) {
                        const float rad = CMath::Max(td0.f.r, td0.t.r);
                        CSphere b1f = td1.f;
                        CSphere b1t = td1.t;
                        b1t.c -= td0.t.c - td0.f.c;
                        b1f.r += rad;
                        b1t.r += rad;
                        RAD_ASSERT(b1f.r > 0.0f);
                        RAD_ASSERT(b1t.r > 0.0f);
                        if (!CGeoMath::PointInSweptSphere(b1f, b1t, td0.f.c))
                            continue;
                    }
                    pout->triout.Grow(fpair);
                }
            }
        }
    }
}
}}
namespace NRadEngine {
namespace NRadGame {
void SR14FuryPhMidGenerateOutputTask::Main(unsigned int i) {
    pair = &(*bpairs)[i];
    pout = &(*bouts)[i];
    CStackAllocator *alloc = CThreadData<CStackAllocator, 0>::Instance();
    CR14FuryPhBody &b0 = mid->zone.Body(pair->b0);
    CR14FuryPhBody &b1 = mid->zone.Body(pair->b1);
    const unsigned __int64 b0tris = b0.NumSurfaceTriangles();
    const unsigned __int64 b1tris = b1.NumSurfaceTriangles();
    if (b0tris == 0 || b1tris == 0)
        return;
    CSimpleTable<SOutput> b0out;
    CSimpleTable<SOutput> b1out;
    unsigned __int64 b0tasks, b1tasks, b0count, b1count, b0left, b1left;
    unsigned int b0query, b1query;
    GetOutputSizes(b0, b0tasks, b0count, b0left, b0query);
    GetOutputSizes(b1, b1tasks, b1count, b1left, b1query);
    SetupOutputTables(alloc, b0out, b0tasks, b0count);
    SetupOutputTables(alloc, b1out, b1tasks, b1count);
    TTaskGroup group(0);
    FindInterferingTriangles(b0, b0out, group, b0tasks, b0left, b0query);
    FindInterferingTriangles(b1, b1out, group, b1tasks, b1left, b1query);
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&group, eTaskGroupSyncGroupOnly, "[SR14FuryPhMidGenerateOutputTask]");
    GenerateOutput(b0, b1, b0out, b1out);
    ReleaseOutputTables(alloc, b1out);
    ReleaseOutputTables(alloc, b0out);
}
}
}

namespace NRadEngine { namespace NRadGame {
inline void CR14FuryPhMidPhase::GenerateOutput() {
    const CTable<CR14FuryPhIntersectingPair> &pairs = broad->output;
    CTable<CR14FuryPhPairOutput> &pairout = broad->pairout;
    SR14FuryPhMidGenerateOutputTask task = { this, &pairs, &pairout };
    CGlobal<CTaskScheduler>::Instance()->Map(task, (unsigned int)pairs.Used(), 4, "ph|mid|gen_output_pairs", 0x8000ffff);
}
}}

namespace NRadEngine { namespace NRadGame {
CR14FuryPhMidPhase::CR14FuryPhMidPhase(CR14FuryPhZone &furyzone, CR14FuryPhBroadPhase *broadphase) : zone(furyzone), broad(broadphase) {}
}}

#include "game/r14/r14game/cr14furyphmidphase.h"
void NRadEngine::NRadGame::CR14FuryPhMidPhase::FrameReset() {}
namespace NRadEngine { namespace NRadGame {
void CR14FuryPhMidPhase::Search() {
    Reset();
    GenerateOutput();
}
}}

namespace NRadEngine {
#pragma inline_depth(0)
void StandIn_cr14furyphmidphase(void *p) { new (p) CBitMap; }
#pragma inline_depth()
}
