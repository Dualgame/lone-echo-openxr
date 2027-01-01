#include "engine/libs/gs/cgvertexbuffer.h"
#include "gs/cgparticlerenderer.h"
#include "engine/libs/gs/tasks/cinterpolateparticlestatestask.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c44matrix.h"
#include <stddef.h>
namespace NRadEngine { class CGParticleSystemInstance; }
namespace NRadEngine { struct SPosNormTex0Tex1ColorTangent; }
namespace NRadEngine { class CGVertexFormat; }
namespace NRadEngine { class CGIndexBuffer; }
namespace NRadEngine { class CGRenderCollector; }
namespace NRadEngine { class CTaskKernel; }
namespace NRadEngine { struct STask; }
namespace NRadEngine {
struct SParticleRenderSetupTask {
public:
    ::NRadEngine::CGParticleSystemInstance * particlesystem;
    ::NRadEngine::C44Matrix transform;
    ::NRadEngine::SPosNormTex0Tex1ColorTangent * verts;
    unsigned int batchsize;
    unsigned int numverts;
    unsigned int numindices;
    unsigned int numparticles;
    ::NRadEngine::CGVertexFormat * vertexformat;
    ::NRadEngine::CGIndexBuffer * ib;
    ::NRadEngine::C44Matrix iview;
    ::NRadEngine::C44Matrix view;
    ::NRadEngine::CGVertexBuffer vertexbuffer;
    void *vbmem;
    ::NRadEngine::CGRenderCollector * rendercollector;
    volatile RAD_LONG * barrier;
    ::NRadEngine::C3Vector sortpos;
    ::NRadEngine::SInterpolatedState states[1];
    SParticleRenderSetupTask();
    void Main();
    void Submit();
    static void TaskEntry(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
};
}
static_assert(sizeof(::NRadEngine::SParticleRenderSetupTask) == 720, "sizeof NRadEngine::SParticleRenderSetupTask");
static_assert(offsetof(::NRadEngine::SParticleRenderSetupTask, particlesystem) == 0, "offsetof NRadEngine::SParticleRenderSetupTask::particlesystem");
static_assert(offsetof(::NRadEngine::SParticleRenderSetupTask, transform) == 8, "offsetof NRadEngine::SParticleRenderSetupTask::transform");
static_assert(offsetof(::NRadEngine::SParticleRenderSetupTask, verts) == 72, "offsetof NRadEngine::SParticleRenderSetupTask::verts");
static_assert(offsetof(::NRadEngine::SParticleRenderSetupTask, batchsize) == 80, "offsetof NRadEngine::SParticleRenderSetupTask::batchsize");
static_assert(offsetof(::NRadEngine::SParticleRenderSetupTask, numverts) == 84, "offsetof NRadEngine::SParticleRenderSetupTask::numverts");
static_assert(offsetof(::NRadEngine::SParticleRenderSetupTask, numindices) == 88, "offsetof NRadEngine::SParticleRenderSetupTask::numindices");
static_assert(offsetof(::NRadEngine::SParticleRenderSetupTask, numparticles) == 92, "offsetof NRadEngine::SParticleRenderSetupTask::numparticles");
static_assert(offsetof(::NRadEngine::SParticleRenderSetupTask, vertexformat) == 96, "offsetof NRadEngine::SParticleRenderSetupTask::vertexformat");
static_assert(offsetof(::NRadEngine::SParticleRenderSetupTask, ib) == 104, "offsetof NRadEngine::SParticleRenderSetupTask::ib");
static_assert(offsetof(::NRadEngine::SParticleRenderSetupTask, iview) == 112, "offsetof NRadEngine::SParticleRenderSetupTask::iview");
static_assert(offsetof(::NRadEngine::SParticleRenderSetupTask, view) == 176, "offsetof NRadEngine::SParticleRenderSetupTask::view");
static_assert(offsetof(::NRadEngine::SParticleRenderSetupTask, vertexbuffer) == 240, "offsetof NRadEngine::SParticleRenderSetupTask::vertexbuffer");
static_assert(offsetof(::NRadEngine::SParticleRenderSetupTask, vbmem) == 616, "offsetof NRadEngine::SParticleRenderSetupTask::vbmem");
static_assert(offsetof(::NRadEngine::SParticleRenderSetupTask, rendercollector) == 624, "offsetof NRadEngine::SParticleRenderSetupTask::rendercollector");
static_assert(offsetof(::NRadEngine::SParticleRenderSetupTask, barrier) == 632, "offsetof NRadEngine::SParticleRenderSetupTask::barrier");
static_assert(offsetof(::NRadEngine::SParticleRenderSetupTask, sortpos) == 640, "offsetof NRadEngine::SParticleRenderSetupTask::sortpos");
static_assert(offsetof(::NRadEngine::SParticleRenderSetupTask, states) == 652, "offsetof NRadEngine::SParticleRenderSetupTask::states");
#include "numerics/c3vector.h"
#include "numerics/c44matrix.h"
#include "gs/cgparticlesysteminstance.h"
#include "gs/tasks/cinterpolateparticlestatestask.h"
#include "gs/svertextypes.h"
#include "containers/cringbuffer.h"
#include "containers/cstackallocator.h"
#include "error/errormacros.h"
#include "essentials/cglobal.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "gs/cgdrawdata.h"
#include "gs/cgdynamicvb.h"
#include "gs/cgengineuniforms.h"
#include "gs/cgmaterial.h"
#include "gs/cgrendercollector.h"
#include "gs/cgrenderer.h"
#include "gs/gstypes.h"
#include "gs/tasks/ccalculateparticledistancetask.h"
#include "gs/tasks/csetupparticlerenderbuffertask.h"
#include "gs/tasks/csortparticlestatestask.h"
#include "multicore/ctaskkernel.h"
#include "multicore/ctaskscheduler.h"
#include "numerics/c34matrix.h"
#include "numerics/cmath.h"
#include "os/thread/csysthread.h"
#include "simulation/particles/cparticlesystem.h"
#include "simulation/particles/cparticlesystemcyclepool.h"
#include "threading/cthreaddata.h"

namespace NRadEngine {
static unsigned __int64 GetIBVerticesPerEdge(unsigned __int64 idx) { return idx + 2; }
}

namespace NRadEngine {
static unsigned __int64 CalculateIndicesPerParticle(unsigned __int64 vertsperedge) { return (vertsperedge - 1) * 6 * (vertsperedge - 1); }
}

namespace NRadEngine {
static const unsigned __int64 kMaxParticles = 5000;
static unsigned __int64 CalculateVertsPerParticle(unsigned __int64 vertsperedge) { return vertsperedge * vertsperedge; }
static unsigned __int64 GetIBIndex(unsigned __int64 vertsperedge) { return vertsperedge - 2; }

int CGParticleRenderer::Initialize()
{
    RAD_RETURN_ON_ERROR(Shutdown());
    vertexformat.AppendElement(CGVertexFormat::ePosition, CGVertexFormat::eF32, 3, 0, 0, 0);
    vertexformat.AppendElement(CGVertexFormat::eNormal, CGVertexFormat::eF32, 3, 0, 0, 0);
    vertexformat.AppendElement(CGVertexFormat::eTexCoord, CGVertexFormat::eF32, 2, 0, 0, 0);
    vertexformat.AppendElement(CGVertexFormat::eTexCoord, CGVertexFormat::eF32, 2, 5, 0, 0);
    vertexformat.AppendElement(CGVertexFormat::eColor, CGVertexFormat::eU8n, 4, 0, 0, 0);
    vertexformat.AppendElement(CGVertexFormat::eTangent, CGVertexFormat::eF32, 4, 0, 0, 0);
    CMemBlock ibmem(0, CMemoryContext::CurrentPtr());
    unsigned __int64 maxvertsperparticle = 0;
    for (unsigned __int64 i = 0; i < 3; ++i) {
        const unsigned short vertsperedge = (unsigned short)GetIBVerticesPerEdge(i);
        const unsigned __int64 indicesperparticle = CalculateIndicesPerParticle(vertsperedge);
        const unsigned __int64 numindices = indicesperparticle * kMaxParticles;
        ibmem.Resize(numindices * sizeof(unsigned short), 0);
        unsigned short *indices = (unsigned short *)ibmem.Get();
        const unsigned short vertsperparticle = vertsperedge * vertsperedge;
        unsigned short vertidx = 0;
        for (unsigned __int64 scan = 0; scan < kMaxParticles; ++scan) {
            for (unsigned short quady = 0; quady < vertsperedge - 1; ++quady) {
                for (unsigned short quadx = 0; quadx < vertsperedge - 1; ++quadx) {
                    const unsigned short v00 = quady * vertsperedge + quadx;
                    const unsigned short v01 = quady * vertsperedge + quadx + 1;
                    const unsigned short v10 = (quady + 1) * vertsperedge + quadx;
                    const unsigned short v11 = (quady + 1) * vertsperedge + quadx + 1;
                    indices[0] = vertidx + v00;
                    indices[1] = vertidx + v01;
                    indices[2] = vertidx + v11;
                    indices[3] = vertidx + v11;
                    indices[4] = vertidx + v10;
                    indices[5] = vertidx + v00;
                    indices += 6;
                }
            }
            vertidx += vertsperparticle;
        }
        maxvertsperparticle = CMath::Max<unsigned __int64>(maxvertsperparticle, vertsperparticle);
        ib[i].Initialize(CGIndexBuffer::eU16, indicesperparticle * kMaxParticles, 0, RAD_SYM("Procedural_Particle"), CMemoryContext::GpuStack(), ibmem.Get());
    }
    vbmem.Resize(maxvertsperparticle * kMaxParticles * sizeof(SPosNormTex0Tex1ColorTangent), 1);
    syncgroup = nullptr;
    CGlobal<CTaskScheduler> scheduler(nullptr);
    if (scheduler) {
        syncgroup = scheduler->AddGroup();
        RAD_ASSERT(syncgroup);
    }
    return 0;
}
}

namespace NRadEngine {
int CGParticleRenderer::Shutdown() {
    for (unsigned __int64 i = 0; i < 3; ++i)
        ib[i].Shutdown(RAD_SYM("Procedural_Particle"));
    if (syncgroup)
        CGlobal<CTaskScheduler>(NULL)->RemoveGroup(syncgroup);
    return 0;
}
}

namespace NRadEngine {
void CGParticleRenderer::Begin()
{
    particlesrendered = 0;
    offset = 0;
}
}

namespace NRadEngine {
static void Render_(CGParticleSystemInstance *psysinst, const C44Matrix *transform, const C3Vector *sortposition, SInterpolatedState *states,
                    SPosNormTex0Tex1ColorTangent *verts, const C44Matrix &iview, const C44Matrix &view, unsigned __int64 numparticles, void *vbmem,
                    unsigned __int64 batchsize)
{
    RAD_ASSERT(psysinst);
    RAD_ASSERT(transform);
    RAD_ASSERT(sortposition);
    RAD_ASSERT(states);
    RAD_ASSERT(verts);
    CParticleSystem &psys = psysinst->ParticleSystem();
    CParticleCycle *cycle = psys.AssociatedCycle();
    const CTable<CParticleState> &particles = cycle->ParticleStates();
    {
        CInterpolateParticleStatesTask idata(&particles);
        idata.interpolation = 1.0f;
        idata.states = states;
        CInterpolateParticleStatesTask::Execute(idata);
    }
    {
        CCalculateParticleDistanceTask cdata;
        cdata.states = states;
        cdata.count = numparticles;
        cdata.eyepos = iview.Row3AsVec3();
        CCalculateParticleDistanceTask::Execute(cdata);
    }
    {
        CSortParticleStatesTask sorttask;
        sorttask.states = states;
        sorttask.count = numparticles;
        CSortParticleStatesTask::Execute(sorttask);
    }
    C44Matrix insttransf(*transform);
    if (psys.Data().UseSceneCoordinates())
        insttransf.Identity();
    C44Matrix view_ = insttransf * view;
    C34Matrix viewmat(view_.Row0(), view_.Row1(), view_.Row2(), view_.Row3());
    CSetupParticleRenderBufferTask sdata(viewmat, C34Matrix(), iview.Row3AsVec3(),
                                             verts, (unsigned int)numparticles, (unsigned int)psysinst->VerticesPerEdge(), psys.Data(), states);
    CSetupParticleRenderBufferTask::Execute(sdata);
    CMemory::Copy(vbmem, verts, batchsize);
}
}

namespace NRadEngine {
void Submit_(CGParticleSystemInstance &psysinst, const C44Matrix &transform, const C3Vector &sortposition, SInterpolatedState *, const SPosNormTex0Tex1ColorTangent *,
             const unsigned __int64, const unsigned __int64, const unsigned __int64 numindices, CGVertexFormat &, CGIndexBuffer &ib, unsigned __int64, const C44Matrix &, const C44Matrix &,
             CGVertexBuffer &vertexbuffer, CGRenderCollector &rendercollector)
{
    C44Matrix insttransf(transform);
    CParticleSystem &psys = psysinst.ParticleSystem();
    if (psys.Data().UseSceneCoordinates())
        insttransf.Identity();
    CGIndexBuffer idxbuffer = ib;
    idxbuffer.SetCount(numindices);
    CGDynamicDrawData &drawdata = psysinst.DrawData();
    drawdata.UpdateDrawParams(vertexbuffer, idxbuffer, eTriangles);
    SGTransfUniforms ub;
    ub.k_transform = insttransf;
    drawdata.SetConstants(ub, 0);
    const unsigned int sortposidx = rendercollector.AddSortPositionMT(sortposition, 0.0f);
    if (psysinst.Material().MaterialType() == CGMaterial::eMTLowResTransparent)
        rendercollector.AddDrawDataMT(CGRenderPool::eLowResParticles, &drawdata, 0xffff, 0, sortposidx);
    else
        rendercollector.AddDrawDataMT(CGRenderPool::eParticles, &drawdata, 0xffff, 0, sortposidx);
}
}

namespace NRadEngine {
SParticleRenderSetupTask::SParticleRenderSetupTask()
    : particlesystem(0), verts(0), batchsize(0), numverts(0), numindices(0), numparticles(0), vertexformat(0), ib(0), vbmem(0),
      rendercollector(0), barrier(0), sortpos(0.0f)
{
}
}

namespace NRadEngine {
void SParticleRenderSetupTask::Main()
{
    RAD_ASSERT(particlesystem);
    RAD_ASSERT(verts);
    RAD_ASSERT(vertexformat);
    RAD_ASSERT(ib);
    RAD_ASSERT(numparticles);
    RAD_ASSERT(vbmem);
    RAD_ASSERT(rendercollector);
    Render_(particlesystem, &transform, &sortpos, states, verts, iview, view, numparticles, vbmem, batchsize);
}
}

namespace NRadEngine {
void SParticleRenderSetupTask::Submit()
{
    Submit_(*particlesystem, transform, sortpos, states, verts, batchsize, numverts, numindices, *vertexformat, *ib, numparticles, iview, view, vertexbuffer,
            *rendercollector);
    if (barrier)
        CSysThread::AtomicDecrementVariable32(barrier);
}
}

namespace NRadEngine {
void SParticleRenderSetupTask::TaskEntry(CTaskKernel &, const STask &task)
{
    ((SParticleRenderSetupTask *)task.mem)->Main();
}
}

namespace NRadEngine {
void CGParticleRenderer::Render(CGRenderCollector &rendercollector, CGParticleSystemInstance &psysinst, const C44Matrix &transform, const C3Vector &sortposition,
                                unsigned __int64 viewport)
{
    CParticleSystem &psys = psysinst.ParticleSystem();
    CParticleCycle *cycle = psys.AssociatedCycle();
    if (cycle == nullptr)
        return;
    const CTable<CParticleState> &particles = cycle->ParticleStates();
    unsigned __int64 numparticles = particles.Used() / 2;
    if (numparticles == 0)
        return;
    RAD_ASSERT(particlesrendered + numparticles < kMaxParticles);
    if (tasks.Used() >= 1024) {
        RAD_ASSERT(false);
        return;
    }
    CThreadData<CStackAllocator, 0> stack;
    unsigned __int64 size = sizeof(SParticleRenderSetupTask) + (numparticles - 1) * sizeof(SInterpolatedState);
    const unsigned __int64 align = 8;
    void *taskmem = nullptr;
    volatile RAD_LONG *barrier = nullptr;
    const unsigned int usetaskkernel = syncgroup && CThreadData<CTaskKernel, 0>::SlotValid() && CThreadData<CRingBuffer, 0>::SlotValid();
    if (usetaskkernel) {
        CThreadData<CTaskKernel, 0> kernel;
        CThreadData<CRingBuffer, 0> rb;
        while (true) {
            barrier = rb->AttemptBarrier(0);
            if (barrier) {
                taskmem = rb->AttemptAlloc<unsigned char>(size, align, 1, 0);
                if (taskmem)
                    break;
                CSysThread::AtomicDecrementVariable32(barrier);
                barrier = nullptr;
            }
            kernel->ExecuteTask(0);
        }
    } else {
        taskmem = stack->AllocAligned(align, size);
    }
    if (taskmem == nullptr) {
        RAD_ASSERT(false);
        return;
    }
    SParticleRenderSetupTask *task = CMemory::Construct<SParticleRenderSetupTask>(taskmem);
    task->barrier = barrier;
    unsigned __int64 verticesperedge = psysinst.VerticesPerEdge();
    const unsigned __int64 ibidx = GetIBIndex(verticesperedge);
    const unsigned __int64 numindices = numparticles * CalculateIndicesPerParticle(verticesperedge);
    CGIndexBuffer &indexbuffer = ib[ibidx].IB();
    const unsigned __int64 numverts = numparticles * CalculateVertsPerParticle(verticesperedge);
    const unsigned __int64 batchsize = numverts * sizeof(SPosNormTex0Tex1ColorTangent);
    RAD_ASSERT(batchsize <= vbmem.Size());
    RAD_ASSERT(kMaxParticles - particlesrendered >= numparticles);
    RAD_ASSERT(offset + batchsize < vbmem.Size());
    const CGlobal<CGRenderer> renderer(nullptr);
    RAD_ASSERT(renderer.Instance());
    void *mem = (char *)vbmem.Get() + offset;
    SPosNormTex0Tex1ColorTangent *verts = (SPosNormTex0Tex1ColorTangent *)mem;
    particlesrendered += numparticles;
    offset += batchsize;
    CGlobal<CGDynamicVBManager> vbmanager(nullptr);
    task->particlesystem = &psysinst;
    task->transform = transform;
    task->sortpos = sortposition;
    task->verts = verts;
    task->batchsize = (unsigned int)batchsize;
    task->numverts = (unsigned int)numverts;
    task->numindices = (unsigned int)numindices;
    task->vertexformat = &vertexformat;
    task->ib = &indexbuffer;
    task->numparticles = (unsigned int)numparticles;
    task->iview = renderer->GetViewInv(viewport, eRenderViewMono);
    task->view = renderer->GetView(viewport, eRenderViewMono);
    task->vbmem = vbmanager->RequestVB(vertexformat, numverts, task->vertexbuffer, 1);
    task->rendercollector = &rendercollector;
    if (usetaskkernel) {
        CThreadData<CTaskKernel, 0> kernel;
        tasks.Grow(task);
        while (!kernel->AddTask(&SParticleRenderSetupTask::TaskEntry, task, size, syncgroup, 0, 0xffffffff, 0xffffffff, eTaskPriorityNormal, "<task>", 0x800000ff))
            kernel->ExecuteTask(0);
    } else {
        task->Main();
        task->Submit();
        stack->FreeAligned(taskmem);
    }
}
}

namespace NRadEngine {
void CGParticleRenderer::SyncTasks()
{
    if (syncgroup) {
        CThreadData<CTaskKernel, 0> kernel;
        kernel->SyncOnGroup(syncgroup, eTaskGroupSyncGroupOnly, "<sync>");
        for (unsigned __int64 i = 0; i < tasks.Used(); ++i) {
            SParticleRenderSetupTask *task = tasks[i];
            task->Submit();
        }
        tasks.RemoveAll();
    }
}
}
