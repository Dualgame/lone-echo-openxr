#ifdef LEQ_ANDROID
#include "leq_platform.h"
#endif
#include "engine/libs/containers/cbitmap.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include <stddef.h>
namespace NRadEngine { class CPhMidPhase; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { struct SOutput; }
namespace NRadEngine { class CPhIntersectingPair; }
namespace NRadEngine { class CSparseGrid; }
namespace NRadEngine { class CVxAddress; }
namespace NRadEngine { class CPhPairOutput; }
namespace NRadEngine { class CStackAllocator; }
namespace NRadEngine { struct TTaskGroup; }
namespace NRadEngine {
struct SOutput {
public:
    ::NRadEngine::CSimpleTable<unsigned short> tris;
    ::NRadEngine::CBitMap map;
};
}
static_assert(sizeof(::NRadEngine::SOutput) == 72, "sizeof NRadEngine::SOutput");
static_assert(offsetof(::NRadEngine::SOutput, tris) == 0, "offsetof NRadEngine::SOutput::tris");
static_assert(offsetof(::NRadEngine::SOutput, map) == 32, "offsetof NRadEngine::SOutput::map");
namespace NRadEngine {
struct SPhMidFindTrianglesTask {
public:
    ::NRadEngine::CPhMidPhase * mid;
    ::NRadEngine::CPhBody * body;
    ::NRadEngine::SOutput * outp;
    ::NRadEngine::CPhIntersectingPair * pair;
    unsigned __int64 from;
    unsigned __int64 count;
    ::NRadEngine::CSparseGrid * grid;
    unsigned int Voxel(::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress);
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhMidFindTrianglesTask) == 56, "sizeof NRadEngine::SPhMidFindTrianglesTask");
static_assert(offsetof(::NRadEngine::SPhMidFindTrianglesTask, mid) == 0, "offsetof NRadEngine::SPhMidFindTrianglesTask::mid");
static_assert(offsetof(::NRadEngine::SPhMidFindTrianglesTask, body) == 8, "offsetof NRadEngine::SPhMidFindTrianglesTask::body");
static_assert(offsetof(::NRadEngine::SPhMidFindTrianglesTask, outp) == 16, "offsetof NRadEngine::SPhMidFindTrianglesTask::outp");
static_assert(offsetof(::NRadEngine::SPhMidFindTrianglesTask, pair) == 24, "offsetof NRadEngine::SPhMidFindTrianglesTask::pair");
static_assert(offsetof(::NRadEngine::SPhMidFindTrianglesTask, from) == 32, "offsetof NRadEngine::SPhMidFindTrianglesTask::from");
static_assert(offsetof(::NRadEngine::SPhMidFindTrianglesTask, count) == 40, "offsetof NRadEngine::SPhMidFindTrianglesTask::count");
static_assert(offsetof(::NRadEngine::SPhMidFindTrianglesTask, grid) == 48, "offsetof NRadEngine::SPhMidFindTrianglesTask::grid");
namespace NRadEngine {
struct SPhMidGenerateOutputTask {
public:
    ::NRadEngine::CPhMidPhase * mid;
    const ::NRadEngine::CTable<::NRadEngine::CPhIntersectingPair> * bpairs;
    const ::NRadEngine::CTable<::NRadEngine::CPhPairOutput> * bouts;
    ::NRadEngine::CPhIntersectingPair * pair;
    ::NRadEngine::CPhPairOutput * pout;
    void GetOutputSizes(::NRadEngine::CPhBody &, unsigned __int64 &, unsigned __int64 &, unsigned __int64 &, unsigned int &);
    void SetupOutputTables(::NRadEngine::CStackAllocator *, ::NRadEngine::CSimpleTable<::NRadEngine::SOutput> &, unsigned __int64, unsigned __int64);
    void ReleaseOutputTables(::NRadEngine::CStackAllocator *, ::NRadEngine::CSimpleTable<::NRadEngine::SOutput> &);
    void FindInterferingTriangles(::NRadEngine::CPhBody &, ::NRadEngine::CSimpleTable<::NRadEngine::SOutput> &, ::NRadEngine::TTaskGroup &, unsigned __int64, unsigned __int64, unsigned int);
    void GenerateOutput(::NRadEngine::CPhBody &, ::NRadEngine::CPhBody &, ::NRadEngine::CSimpleTable<::NRadEngine::SOutput> &, ::NRadEngine::CSimpleTable<::NRadEngine::SOutput> &);
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhMidGenerateOutputTask) == 40, "sizeof NRadEngine::SPhMidGenerateOutputTask");
static_assert(offsetof(::NRadEngine::SPhMidGenerateOutputTask, mid) == 0, "offsetof NRadEngine::SPhMidGenerateOutputTask::mid");
static_assert(offsetof(::NRadEngine::SPhMidGenerateOutputTask, bpairs) == 8, "offsetof NRadEngine::SPhMidGenerateOutputTask::bpairs");
static_assert(offsetof(::NRadEngine::SPhMidGenerateOutputTask, bouts) == 16, "offsetof NRadEngine::SPhMidGenerateOutputTask::bouts");
static_assert(offsetof(::NRadEngine::SPhMidGenerateOutputTask, pair) == 24, "offsetof NRadEngine::SPhMidGenerateOutputTask::pair");
static_assert(offsetof(::NRadEngine::SPhMidGenerateOutputTask, pout) == 32, "offsetof NRadEngine::SPhMidGenerateOutputTask::pout");
#include "physics/cphmidphase.h"
#include "physics/cphbroadphase.h"
#include "physics/cphbody.h"
#include "physics/cphgeo.h"
#include "threading/cthreaddata.h"
#include "multicore/ctaskkernel.h"
#include "containers/csparsegrid.h"
#include "containers/csparsegrid_internal2.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/numerics/cgeomath_impl.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/physics/cphid.h"

namespace NRadEngine {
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
}

namespace NRadEngine {
unsigned int CPhMidPhase::TestTriangleParticipation(const CPhIntersectingPair &pair, CPhBody &body, unsigned __int64 idx, CSimpleTable<unsigned short> *tris) {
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
}

namespace NRadEngine {
unsigned int SPhMidFindTrianglesTask::Voxel(CSparseGrid &, CVxAddress addr) {
    unsigned int cellidx = grid->FindCell(addr);
    if (cellidx == 0xffffffff)
        return 1;
    const CVxCell &cell = grid->Cells()[cellidx];
    unsigned int token = cell.token;
    unsigned __int64 base = body->StaticMultibody() ? body->Geo().Full().subbodies[pair->ssb].t0 : 0;
    while (token != 0xffffffff) {
        const CVxToken &t = grid->Tokens()[token];
        if (outp->map.False(t.feature - base)) {
            if (mid->TestTriangleParticipation(*pair, *body, t.feature, &outp->tris))
                outp->map.Set(t.feature - base);
        }
        token = t.nextincell;
    }
    return 1;
}
}

namespace NRadEngine {
void SPhMidFindTrianglesTask::Main() {
    if (grid == 0) {
        for (unsigned __int64 i = from, to = from + count; i < to; ++i)
            mid->TestTriangleParticipation(*pair, *body, i, &outp->tris);
    } else {
        RAD_ASSERT(body->StaticMode());
        grid->VoxelsX(pair->idop, *this);
    }
}
}

namespace NRadEngine {
inline void SPhMidGenerateOutputTask::GetOutputSizes(CPhBody &body, unsigned __int64 &tasks, unsigned __int64 &items, unsigned __int64 &left, unsigned int &query)
{
    items = body.StaticMultibody() ? body.Geo().Full().subbodies[pair->ssb].tc : body.NumSurfaceTriangles();
    RAD_ASSERT(items > 0);
    if (items < 0x60 || body.DynamicMode()) {
        tasks = items / 0x60;
        left = items - tasks * 0x60;
        items = 0x60;
        query = 0;
    } else {
        RAD_ASSERT(body.StaticMode(0));
        RAD_ASSERT(body.Grids().Used() > 0);
        tasks = body.StaticMultibody() ? 0 : body.Grids().Used() - 1;
        left = 0;
        query = 1;
    }
    RAD_ASSERT(left < items);
}
}

namespace NRadEngine {
void SPhMidGenerateOutputTask::SetupOutputTables(CStackAllocator *alloc, CSimpleTable<SOutput> &outputs, unsigned __int64 tasks,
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
}

namespace NRadEngine {
void SPhMidGenerateOutputTask::ReleaseOutputTables(CStackAllocator *alloc, CSimpleTable<SOutput> &outputs)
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
}

namespace NRadEngine {
void SPhMidGenerateOutputTask::FindInterferingTriangles(CPhBody &body, CSimpleTable<SOutput> &outs, TTaskGroup &group, unsigned __int64 nfull, unsigned __int64 rem, unsigned int query) {
    SPhMidFindTrianglesTask task = {mid, &body, 0, pair, 0, 0x60, 0};
    unsigned __int64 base = body.StaticMultibody() ? body.Geo().Full().subbodies[pair->ssb].t0 : 0;
    if (!query) {
        for (unsigned __int64 i = 0; i < nfull; ++i) {
            task.from = base + i * 0x60;
            task.outp = &outs[i];
            PhRunTask(task, &group, "ph|mid|gentris", eTaskPriorityNormal);
        }
        if (rem) {
            task.from = base + nfull * 0x60;
            task.count = rem;
            task.outp = &outs[nfull];
            task.Main();
        }
    } else if (body.StaticMultibody()) {
        task.grid = body.fgrids[pair->ssb];
        task.outp = &outs[0];
        task.Main();
    } else {
        for (unsigned __int64 i = 0; i < nfull; ++i) {
            task.grid = body.fgrids[i];
            task.outp = &outs[i];
            PhRunTask(task, &group, "ph|mid|gentris_q", eTaskPriorityNormal);
        }
        task.grid = body.fgrids[nfull];
        task.outp = &outs[nfull];
        task.Main();
    }
}
}

namespace NRadEngine {
void SPhMidGenerateOutputTask::GenerateOutput(CPhBody &b0, CPhBody &b1, CSimpleTable<SOutput> &b0out, CSimpleTable<SOutput> &b1out)
{
    RAD_ASSERT(b0.Active() || b1.Active());
    RAD_ASSERT(b0.DynamicMode() || b1.DynamicMode());
    const CTable<CPhParticleQ> &b0qs = b0.particleqs;
    const CTable<CPhParticle> &b0ps = b0.particles;
    const CTable<CPhParticleQ> &b1qs = b1.particleqs;
    const CTable<CPhParticle> &b1ps = b1.particles;
    const unsigned int dyndyn = b0.DynamicMode() && b1.DynamicMode();
    CPhSmallFeaturePair fpair(0xffff, 0xffff);
    for (unsigned __int64 x = 0; x < b0out.Used(); ++x) {
        CSimpleTable<unsigned short> &tris0 = b0out[x].tris;
        for (unsigned __int64 i = 0; i < tris0.Used(); ++i) {
            fpair.f0 = tris0[i];
            RAD_ASSERT(mid->inquery || b0.HasTriDOP(fpair.f0, mid->broad->ftag));
            const SPhTriTaggedDOP &td0 = b0.ttridops[fpair.f0];
            const CPhTriangle &tri0 = b0.Geo().Full().triangles[fpair.f0];
            for (unsigned __int64 y = 0; y < b1out.Used(); ++y) {
                CSimpleTable<unsigned short> &tris1 = b1out[y].tris;
                for (unsigned __int64 j = 0; j < tris1.Used(); ++j) {
                    fpair.f1 = tris1[j];
                    RAD_ASSERT(mid->inquery || b1.HasTriDOP(fpair.f1, mid->broad->ftag));
                    const SPhTriTaggedDOP &td1 = b1.ttridops[fpair.f1];
                    if (!td0.dop.Intersects(td1.dop))
                        continue;
                    const CPhTriangle &tri1 = b1.Geo().Full().triangles[fpair.f1];
                    if (!NoSeparation(b0qs[tri0.p0].q, b0qs[tri0.p1].q, b0qs[tri0.p2].q, b1qs[tri1.p0].q, b1qs[tri1.p1].q, b1qs[tri1.p2].q, b0ps[tri0.p0].p,
                                      b0ps[tri0.p1].p, b0ps[tri0.p2].p, b1ps[tri1.p0].p, b1ps[tri1.p1].p, b1ps[tri1.p2].p))
                        continue;
                    if (dyndyn != 0 && mid->inquery == 0) {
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
}

namespace NRadEngine {

void SPhMidGenerateOutputTask::Main(unsigned int i)
{
    pair = &(*bpairs)[i];
    pout = &(*bouts)[i];
    CStackAllocator *alloc = CThreadData<CStackAllocator, 0>::Instance();
    CPhBody &b0 = mid->zone.Bodies()[pair->b0];
    CPhBody &b1 = mid->zone.Bodies()[pair->b1];
    RAD_ASSERT(b0.DynamicMode() || b1.DynamicMode());

    unsigned __int64 b0n = b0.NumSurfaceTriangles();
    unsigned __int64 b1n = b1.NumSurfaceTriangles();
    if (b0.StaticMultibody())
        b0n = b0.Geo().Full().subbodies[pair->ssb].tc;
    if (b1.StaticMultibody())
        b1n = b1.Geo().Full().subbodies[pair->ssb].tc;
    if (b0n == 0 || b1n == 0)
        return;

    CSimpleTable<SOutput> b0out;
    CSimpleTable<SOutput> b1out;
    unsigned __int64 b0tasks, b0items, b0left;
    unsigned __int64 b1tasks, b1items, b1left;
    unsigned int b0query, b1query;
    GetOutputSizes(b0, b0tasks, b0items, b0left, b0query);
    GetOutputSizes(b1, b1tasks, b1items, b1left, b1query);
    SetupOutputTables(alloc, b0out, b0tasks, b0items);
    SetupOutputTables(alloc, b1out, b1tasks, b1items);

    TTaskGroup group(0);
    FindInterferingTriangles(b0, b0out, group, b0tasks, b0left, b0query);
    FindInterferingTriangles(b1, b1out, group, b1tasks, b1left, b1query);
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&group, eTaskGroupSyncGroupOnly, "[SPhMidGenerateOutputTask]");

    GenerateOutput(b0, b1, b0out, b1out);
    ReleaseOutputTables(alloc, b1out);
    ReleaseOutputTables(alloc, b0out);
}
}

namespace NRadEngine {
inline void CPhMidPhase::GenerateOutput() {
    const CTable<CPhIntersectingPair> &bpairs = broad->output;
    const CTable<CPhPairOutput> &bouts = broad->pairout;
    SPhMidGenerateOutputTask task = {this, &bpairs, &bouts};
#ifdef LEQ_ANDROID
    PhMap(task, bpairs.Used(), ::NLeq::gPairSpan, "ph|mid|gen_output_pairs");  // with 4 the game thread was done and waited 0.2 ms a frame for a helper with a big piece
#else
    PhMap(task, bpairs.Used(), 4, "ph|mid|gen_output_pairs");
#endif
}
}

namespace NRadEngine {
CPhMidPhase::CPhMidPhase(CPhZone &zone, CPhBroadPhase *broad) : zone(zone), broad(broad), inquery(0) {}
}

namespace NRadEngine {
void CPhMidPhase::FrameReset() {}
}

namespace NRadEngine {
void CPhMidPhase::Search() {
    inquery = 0;
    GenerateOutput();
}
}
