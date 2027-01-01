#ifdef LEQ_ANDROID
#include "leq_draws.h"
#include "leq_simplify.h"
#endif

#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/numerics/c3vector.h"
#include <stddef.h>
#include "gs/cgstaticinstance.h"
#include "gs/cgrenderconfig.h"
#include "gs/cgmesh.h"
#include "gs/cginstancedmesh.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/cgshadowmappool.h"
namespace NRadEngine { struct SGStaticInstanceLODData; }
namespace NRadEngine { class CReal4; }
namespace NRadEngine {
struct SComputeCamDistTask {
public:
    ::NRadEngine::CSimpleTable<float> * camdistances;
    const ::NRadEngine::SGStaticInstanceLODData * lod;
    unsigned int startidx;
    unsigned int endidx;
    ::NRadEngine::C3Vector campos;
    unsigned int padding;
};
}
static_assert(sizeof(::NRadEngine::SComputeCamDistTask) == 40, "sizeof NRadEngine::SComputeCamDistTask");
static_assert(offsetof(::NRadEngine::SComputeCamDistTask, camdistances) == 0, "offsetof NRadEngine::SComputeCamDistTask::camdistances");
static_assert(offsetof(::NRadEngine::SComputeCamDistTask, lod) == 8, "offsetof NRadEngine::SComputeCamDistTask::lod");
static_assert(offsetof(::NRadEngine::SComputeCamDistTask, startidx) == 16, "offsetof NRadEngine::SComputeCamDistTask::startidx");
static_assert(offsetof(::NRadEngine::SComputeCamDistTask, endidx) == 20, "offsetof NRadEngine::SComputeCamDistTask::endidx");
static_assert(offsetof(::NRadEngine::SComputeCamDistTask, campos) == 24, "offsetof NRadEngine::SComputeCamDistTask::campos");
static_assert(offsetof(::NRadEngine::SComputeCamDistTask, padding) == 36, "offsetof NRadEngine::SComputeCamDistTask::padding");
namespace NRadEngine {
struct SComputeCamFadeTask {
public:
    ::NRadEngine::CReal4 * fadeoutput;
    const ::NRadEngine::CSimpleTable<float> * camdistances;
    const ::NRadEngine::SGStaticInstanceLODData * lod;
    unsigned int startidx;
    unsigned int endidx;
};
}
static_assert(sizeof(::NRadEngine::SComputeCamFadeTask) == 32, "sizeof NRadEngine::SComputeCamFadeTask");
static_assert(offsetof(::NRadEngine::SComputeCamFadeTask, fadeoutput) == 0, "offsetof NRadEngine::SComputeCamFadeTask::fadeoutput");
static_assert(offsetof(::NRadEngine::SComputeCamFadeTask, camdistances) == 8, "offsetof NRadEngine::SComputeCamFadeTask::camdistances");
static_assert(offsetof(::NRadEngine::SComputeCamFadeTask, lod) == 16, "offsetof NRadEngine::SComputeCamFadeTask::lod");
static_assert(offsetof(::NRadEngine::SComputeCamFadeTask, startidx) == 24, "offsetof NRadEngine::SComputeCamFadeTask::startidx");
static_assert(offsetof(::NRadEngine::SComputeCamFadeTask, endidx) == 28, "offsetof NRadEngine::SComputeCamFadeTask::endidx");

#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/essentials/utils.h"
#include "engine/libs/gs/cgstaticinstanceresource.h"
#include "engine/libs/gs/gstypes.h"
#include "engine/libs/gs/lighttypes.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/multicore/ctaskscheduler.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/os/thread/csysthread.h"
#include "engine/libs/simd/creal4.h"
#include "engine/libs/simd/creal4impl.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/gs/cgrenderer.h"
namespace NRadEngine {
unsigned int GetNumInstanceVisBuffers();
unsigned int GetInstanceVisIndexMain(unsigned __int64);
unsigned int GetInstanceVisIndexCascade(unsigned __int64, unsigned __int64, unsigned __int64);
}

namespace NRadEngine {
inline void AtomicSetFlag(volatile CFlagsT<unsigned int, 1> &flags, unsigned int bit) {
    CSysThread::AtomicOrVariable32(reinterpret_cast<volatile RAD_LONG *>(&flags), 1 << bit);
}
}

namespace NRadEngine {
int CGStaticInstances::PrivInitialize(CGStaticInstanceResource *resource, CGStaticInstanceResourceInit &init) {
    const unsigned __int64 meshesperinit = 32;
    init.instances = &meshes;
    init.globaldatabuffer = &resource->GlobalDataBuffer();
    init.visbuffer = &visbuffer;
    init.lodfadeamtbuffer = &lodfadeamtbuffer;
    init.lodfadeoffsbuffer = &lodfadeoffsbuffer;
    init.gpulinearallocator = &gpulinearallocator;
    switch (initstate) {
    case eNone:
        currmeshinit = 0;
        initstate = eInitPre;
    case eInitPre: {
        instancedata = &resource->InstancesData();
        totalinstmeshes = uint32_(instancedata->instancescount.Used());
        totalinstances = instancedata->totalinstances;
        totalnumlods = uint32_(instancedata->lod.totalnumlods);
        numvisentries = instancedata->numvisentries;
        const unsigned int numvisbuffers = GetNumInstanceVisBuffers();
        SGTypedBufferInit visinit;
        visinit.dynamic = 1;
        visinit.gpuwritable = 0;
        visinit.format = eR16eUINT;
        visinit.numelements = totalinstances * numvisbuffers;
        visbuffer.Initialize(visinit, CMemoryContext::Gpu());
        const unsigned __int64 maxviewports = CGRenderConfig::MaxViewports();
        const unsigned __int64 numlodfades = totalnumlods * maxviewports;
        SGTypedBufferInit fadeamtinit;
        fadeamtinit.dynamic = 1;
        fadeamtinit.gpuwritable = 0;
        fadeamtinit.format = eR16eUNORM;
        fadeamtinit.numelements = numlodfades;
        lodfadeamtbuffer.Initialize(fadeamtinit, CMemoryContext::Gpu());
        SGTypedBufferInit fadeoffsinit;
        fadeoffsinit.dynamic = 1;
        fadeoffsinit.gpuwritable = 0;
        fadeoffsinit.format = eR16eUINT;
        fadeoffsinit.numelements = totalinstmeshes * maxviewports;
        lodfadeoffsbuffer.Initialize(fadeoffsinit, CMemoryContext::Gpu());
        initstate = eInitStaticMeshes;
    }
    case eInitStaticMeshes:
        RAD_RETURN_ON_ERROR(resource->InitInstanceRange(init, currmeshinit, meshesperinit, instancedata->irrsamplelocs));
        currmeshinit += meshesperinit;
        if (currmeshinit >= resource->NumMeshes())
            initstate = eInitPost;
        else
            return 0;
    case eInitPost: {
        const unsigned __int64 maxviewports = CGRenderConfig::MaxViewports();
        const unsigned int numvisbuffers = GetNumInstanceVisBuffers();
        instviscount.Grow(0u, totalinstmeshes * numvisbuffers);
        instdithercount.Grow(0u, totalinstmeshes * maxviewports);
        RAD_ASSERT(meshes.Used() == totalinstmeshes);
        for (unsigned __int64 i = 0; i < meshes.Used(); ++i)
            meshes[i].SetInstanceCounts(&instviscount[i * numvisbuffers], &instdithercount[i * maxviewports]);
        const unsigned __int64 numflags = (totalinstmeshes + 31) / 32;
        activemeshstr.Init(numflags, 0, CMemoryContext::CurrentPtr());
        activemeshstr.SetUsed(numflags);
        if (totalinstances > 0) {
            CGlobal<CTaskScheduler> scheduler(0);
            taskgroup = scheduler->AddGroup();
        }
        initstate = eDone;
        return 0;
    }
    default:
        break;
    }
    return 0;
}
}

namespace NRadEngine {
int CGStaticInstances::AsyncInitialize(CGStaticInstanceResource *resource, CGStaticInstanceResourceInit &init)
{
    return PrivInitialize(resource, init);
}
}

namespace NRadEngine {
int CGStaticInstances::Shutdown() {
    for (unsigned __int64 i = 0, count = meshes.Used(); i < count; ++i)
        RAD_RETURN_ON_ERROR(meshes[i].Shutdown());
    meshes.Reset();
    visbuffer.Shutdown();
    lodfadeamtbuffer.Shutdown();
    lodfadeoffsbuffer.Shutdown();
    activemeshstr.Reset(0);
    instancedata = nullptr;
    if (taskgroup) {
        CGlobal<CTaskScheduler> scheduler(0);
        scheduler->RemoveGroup(taskgroup);
        taskgroup = nullptr;
    }
    initstate = eNone;
    return 0;
}
}

namespace NRadEngine {
static void ComputeCamDistances(CSimpleTable<float> &camdistances, unsigned __int64 startidx, unsigned __int64 endidx, const C3Vector &campos,
                                const SGStaticInstanceLODData &lod) {
    const float invscale = 1.0f / CGRenderConfig::GlobalLODDistanceScale();
    const CReal4 pos(campos.x, campos.y, campos.z, 0.0f);
    for (unsigned __int64 i = startidx; i < endidx; ++i) {
        const CReal4 delta = pos - lod.nodes[i];
        const float distance = Sqrt(Dot(delta, delta)).X() * invscale;
        camdistances[i] = distance;
    }
}
}

namespace NRadEngine {
static void ComputeCamDistanceTask(CTaskKernel &, const STask &task) {
    RAD_ASSERT(task.size == sizeof(SComputeCamDistTask));
    const SComputeCamDistTask &params = *static_cast<const SComputeCamDistTask *>(task.mem);
    ComputeCamDistances(*params.camdistances, params.startidx, params.endidx, params.campos, *params.lod);
}
}

namespace NRadEngine {
static void ComputeCamFades(CReal4 *fadeoutput, unsigned __int64 startidx, unsigned __int64 endidx, const CSimpleTable<float> &camdistances,
                            const SGStaticInstanceLODData &lod) {
    for (unsigned __int64 i = startidx; i < endidx; ++i) {
        const CReal4 distances(camdistances[lod.nodelookup[i * 4]], camdistances[lod.nodelookup[i * 4 + 1]], camdistances[lod.nodelookup[i * 4 + 2]],
                               camdistances[lod.nodelookup[i * 4 + 3]]);
        const CReal4 slopein = lod.lodfadeslopeoffs[i * 4];
        const CReal4 offsin = lod.lodfadeslopeoffs[i * 4 + 1];
        const CReal4 slopeout = lod.lodfadeslopeoffs[i * 4 + 2];
        const CReal4 offsout = lod.lodfadeslopeoffs[i * 4 + 3];
        fadeoutput[i] = Saturate(Min(MulAdd(distances, slopein, offsin), MulAdd(distances, slopeout, offsout)));
    }
}
}

namespace NRadEngine {
static void ComputeCamFadeTask(CTaskKernel &, const STask &task) {
    RAD_ASSERT(task.size == sizeof(SComputeCamFadeTask));
    const SComputeCamFadeTask &params = *static_cast<const SComputeCamFadeTask *>(task.mem);
    ComputeCamFades(params.fadeoutput, params.startidx, params.endidx, *params.camdistances, *params.lod);
}
}

namespace NRadEngine {
void CGStaticInstances::CalcLODFadeAmounts(CSimpleTable<float> &fadeamounts, const C3Vector &campos) {
#ifdef LEQ_ANDROID
    ::NLeq::LevelsView(::NLeq::LevelsOf(instancedata), &campos.x);
#endif
    const SGStaticInstanceLODData &lod = instancedata->lod;
    CThreadData<CStackAllocator, 0> stackalloc;
    CGlobal<CTaskScheduler> scheduler(0);
    CThreadData<CTaskKernel, 0> kernel;
    CSimpleTable<float> camdistances;
    const unsigned __int64 numnodes = lod.nodes.Used();
    camdistances.Init(lod.nodes.Used(), 0, CThreadData<CStackAllocator, 0>::Instance());
    camdistances.SetUsed(lod.nodes.Used());
    const unsigned __int64 numdisttasks = (numnodes + 1023) / 1024;
    if (numdisttasks > 1) {
        RAD_ASSERT(taskgroup != nullptr);
        unsigned __int64 sz = numdisttasks * sizeof(SComputeCamDistTask);
        SComputeCamDistTask *tasks = reinterpret_cast<SComputeCamDistTask *>(stackalloc->DirectAlloc(sz, 0));
        for (unsigned __int64 taskidx = 0; taskidx < numdisttasks; ++taskidx) {
            SComputeCamDistTask &params = tasks[taskidx];
            params.camdistances = &camdistances;
            params.startidx = (unsigned int)(taskidx * 1024);
            params.endidx = (unsigned int)CMath::Min<unsigned __int64>(params.startidx + 1024ull, numnodes);
            params.lod = &lod;
            params.campos = campos;
            params.padding = 0;
            scheduler->AddTask(&ComputeCamDistanceTask, &params, sizeof(params), taskgroup, nullptr, 0xffffffff, 0xffffffff, eTaskPriorityNormal,
                               "Instance Compute Cam Distance Task", 0x800000ff);
        }
        kernel->SyncOnGroup(taskgroup, eTaskGroupSyncGroupOnly, "<sync>");
        stackalloc->DirectFree(reinterpret_cast<const char *>(tasks), 0);
    } else {
        ComputeCamDistances(camdistances, 0, numnodes, campos, lod);
    }
    CReal4 *fadeoutput = reinterpret_cast<CReal4 *>(fadeamounts.Get());
    const unsigned __int64 numwaves = (lod.totalnumlods + 3) / 4;
    const unsigned __int64 numfadetasks = (numwaves + 1023) / 1024;
    if (numfadetasks > 1) {
        RAD_ASSERT(taskgroup != nullptr);
        unsigned __int64 sz = numfadetasks * sizeof(SComputeCamFadeTask);
        SComputeCamFadeTask *tasks = reinterpret_cast<SComputeCamFadeTask *>(stackalloc->DirectAlloc(sz, 0));
        for (unsigned __int64 taskidx = 0; taskidx < numfadetasks; ++taskidx) {
            SComputeCamFadeTask &params = tasks[taskidx];
            params.fadeoutput = fadeoutput;
            params.camdistances = &camdistances;
            params.lod = &lod;
            params.startidx = (unsigned int)(taskidx * 1024);
            params.endidx = (unsigned int)CMath::Min<unsigned __int64>(params.startidx + 1024ull, numwaves);
            scheduler->AddTask(&ComputeCamFadeTask, &params, sizeof(params), taskgroup, nullptr, 0xffffffff, 0xffffffff, eTaskPriorityNormal,
                               "Instance Compute Cam Fade Task", 0x800000ff);
        }
        kernel->SyncOnGroup(taskgroup, eTaskGroupSyncGroupOnly, "<sync>");
        stackalloc->DirectFree(reinterpret_cast<const char *>(tasks), 0);
    } else {
        ComputeCamFades(fadeoutput, 0, numwaves, camdistances, lod);
    }
    for (const SGStaticInstanceLODData::SHierLOD &hierlod : lod.hierlods) {
        unsigned int cur = hierlod.firstchild;
        unsigned int end = cur + hierlod.numchildren;
        float parentfade = fadeamounts[hierlod.parent];
        CReal4 parentfade4(parentfade);
        for (; cur < end && !isaligned(&fadeamounts[cur], 16); ++cur)
            fadeamounts[cur] *= parentfade;
        for (; end - cur >= 4; cur += 4)
            reinterpret_cast<CReal4 &>(fadeamounts[cur]) *= parentfade4;
        for (; cur < end; ++cur)
            fadeamounts[cur] *= parentfade;
    }
}
}

namespace NRadEngine {
void CGStaticInstances::BeginUpdateBuffers() {
    for (CFlagsT<unsigned int, 1> &str : activemeshstr)
        str = CFlagsT<unsigned int, 1>(0);
    mappedvisindices = static_cast<unsigned short *>(visbuffer.Map());
    mappedlodfadeamts = static_cast<unsigned short *>(lodfadeamtbuffer.Map());
    mappedlodfadeoffs = static_cast<unsigned short *>(lodfadeoffsbuffer.Map());
}
}

namespace NRadEngine {
void CGStaticInstances::UpdateLODFadeBuffer(unsigned __int64 vpidx, const CSimpleTable<float> &fadeamts) {
    RAD_ASSERT(vpidx < CGRenderConfig::NumActiveViewports());
    RAD_ASSERT(mappedlodfadeamts != nullptr);
    unsigned short *dest = &mappedlodfadeamts[vpidx * totalnumlods];
    for (unsigned int fadeidx = 0; fadeidx < totalnumlods; ++fadeidx)
        dest[fadeidx] = (unsigned short)(fadeamts[fadeidx] * 65535.0f);
}
}

namespace NRadEngine {
void CGStaticInstances::UpdateVisBuffer(unsigned __int64 vpidx, unsigned __int64 meshidx, const CSimpleTable<CFlagsT<unsigned int, 1> > &visflags,
                                        const CSimpleTable<CFlagsT<unsigned int, 1> > &strflags, const CSimpleTable<float> &lodfadeamts,
                                        const unsigned int visoffset) {
    RAD_ASSERT(instancedata != nullptr);
    RAD_ASSERT(mappedvisindices && mappedlodfadeoffs);
    const unsigned __int64 maxviewports = CGRenderConfig::MaxViewports();
    const unsigned int numvisbuffers = GetNumInstanceVisBuffers();
    const unsigned int numinstances = instancedata->instancescount[meshidx];
    const unsigned int instanceoffset = instancedata->instanceoffsets[meshidx];
    CSimpleTable<unsigned short> tempvisbuff;
    tempvisbuff.Init(numinstances, 0, CThreadData<CStackAllocator, 0>::Instance());
    tempvisbuff.SetUsed(numinstances);
    unsigned int instidx = instanceoffset;
#ifdef LEQ_ANDROID
    unsigned inView = 0, passed = 0;
    ::NLeq::SLevelSet *const levels = vpidx ? nullptr : ::NLeq::LevelsOf(instancedata);
    ::NLeq::LevelsBegin(levels, meshidx);
#endif
    unsigned int numvisible = 0;
    unsigned int ditherfadeoffset = 0;
    unsigned int ditherfadecount = 0;
    for (unsigned __int64 i = 0; i < numinstances; ++i, ++instidx) {
        const unsigned int stridx = instancedata->visstrlookup[instidx];
        const unsigned int strvisible = strflags[stridx / 32].True_(stridx % 32);
        if (!strvisible)
            continue;
#ifdef LEQ_ANDROID
        ++inView;
#endif
        const unsigned int visidx = stridx + visoffset;
        const unsigned int visible = visflags[visidx / 32].True_(visidx % 32);
        if (!visible)
            continue;
#ifdef LEQ_ANDROID
        ++passed;
#endif
        const unsigned int fadeidx = instancedata->lodfadelookup[instidx];
        const float fade = lodfadeamts[fadeidx];
        if (CMath::FuzzyCmpEQ(fade, 0.0f, 4.76837158e-07f))
            continue;
#ifdef LEQ_ANDROID
        ::NLeq::LevelsInstance(levels, meshidx, instidx);
#endif
        unsigned __int64 visbuffidx;
        if (CMath::FuzzyCmpEQ(fade, 1.0f, 4.76837158e-07f)) {
            visbuffidx = ditherfadeoffset;
            for (unsigned __int64 j = numvisible; j > visbuffidx; --j)
                tempvisbuff[j] = tempvisbuff[j - 1];
            ++ditherfadeoffset;
        } else {
            visbuffidx = numvisible;
            ++ditherfadecount;
        }
        tempvisbuff[visbuffidx] = (unsigned short)i;
        ++numvisible;
    }
#ifdef LEQ_ANDROID
    if (::NLeq::Inventory() && !vpidx)
        ::NLeq::DrawVisibility(numinstances, inView, passed, numvisible);
#endif
    if (numvisible)
        AtomicSetFlag(activemeshstr[meshidx / 32], (unsigned int)(meshidx % 32));
    const unsigned int visbufferidx = GetInstanceVisIndexMain(vpidx);
    unsigned short *visdest = &mappedvisindices[visbufferidx * totalinstances + instanceoffset];
    CMemory::Copy(visdest, tempvisbuff.Get(), numvisible * sizeof(unsigned short));
    instviscount[meshidx * numvisbuffers + visbufferidx] = numvisible;
    const unsigned __int64 dithercountidx = meshidx * maxviewports + vpidx;
    instdithercount[dithercountidx] = ditherfadecount;
    mappedlodfadeoffs[dithercountidx] = uint16_(ditherfadeoffset);
}
}

namespace NRadEngine {
void CGStaticInstances::UpdateVisBufferShadow(unsigned __int64 meshidx, const CFlagsT<unsigned int, 1> *visflags,
                                              const CSimpleTable<CSimpleTable<float> > &lodfadeamts, const unsigned int visoffset,
                                              const unsigned int bufferidx) {
    RAD_ASSERT(instancedata != nullptr);
    RAD_ASSERT(mappedvisindices && mappedlodfadeoffs);
    const unsigned int numviewports = CGRenderConfig::NumActiveViewports();
    const unsigned int numvisbuffers = GetNumInstanceVisBuffers();
    const unsigned int numinstances = instancedata->instancescount[meshidx];
    const unsigned int instanceoffset = instancedata->instanceoffsets[meshidx];
    const unsigned int bufferoffset = bufferidx * totalinstances + instanceoffset;
    unsigned int instidx = instanceoffset;
    unsigned short numvisible = 0;
    for (unsigned __int64 i = 0; i < numinstances; ++i, ++instidx) {
        const unsigned int visidx = instancedata->visstrlookup[instidx] + visoffset;
        const unsigned int fadeidx = instancedata->lodfadelookup[instidx];
        unsigned int allfaded = 1;
        for (unsigned __int64 vpidx = 0; allfaded && vpidx < numviewports; ++vpidx)
            allfaded &= CMath::FuzzyCmpLT(lodfadeamts[vpidx][fadeidx], 1.0f, 4.76837158e-07f);
        if (allfaded || visflags[visidx / 32].False_(visidx % 32))
            continue;
        mappedvisindices[bufferoffset + numvisible] = (unsigned short)i;
        ++numvisible;
    }
    if (numvisible)
        AtomicSetFlag(activemeshstr[meshidx / 32], (unsigned int)(meshidx % 32));
    instviscount[meshidx * numvisbuffers + bufferidx] = numvisible;
}
}

namespace NRadEngine {
void CGStaticInstances::UpdateVisBufferShadowDyn(unsigned __int64 meshidx, const CSimpleTable<CFlagsT<unsigned int, 1> > &visflags,
                                                 const CSimpleTable<CSimpleTable<float> > &lodfadeamts, const unsigned int bufferidx) {
    RAD_ASSERT(instancedata != nullptr);
    RAD_ASSERT(mappedvisindices && mappedlodfadeoffs);
    const unsigned int numviewports = CGRenderConfig::NumActiveViewports();
    const unsigned int numvisbuffers = GetNumInstanceVisBuffers();
    const unsigned int numinstances = instancedata->instancescount[meshidx];
    const unsigned int instanceoffset = instancedata->instanceoffsets[meshidx];
    const unsigned int bufferoffset = bufferidx * totalinstances + instanceoffset;
    unsigned int instidx = instanceoffset;
    unsigned short numvisible = 0;
    for (unsigned __int64 i = 0; i < numinstances; ++i, ++instidx) {
        const unsigned int visidx = instancedata->visstrlookup[instidx];
        const unsigned int fadeidx = instancedata->lodfadelookup[instidx];
        unsigned int allfaded = 1;
        for (unsigned __int64 vpidx = 0; allfaded && vpidx < numviewports; ++vpidx)
            allfaded &= CMath::FuzzyCmpLT(lodfadeamts[vpidx][fadeidx], 1.0f, 4.76837158e-07f);
        if (allfaded || visflags[visidx / 32].False_(visidx % 32))
            continue;
        mappedvisindices[bufferoffset + numvisible] = (unsigned short)i;
        ++numvisible;
    }
    if (numvisible)
        AtomicSetFlag(activemeshstr[meshidx / 32], (unsigned int)(meshidx % 32));
    instviscount[meshidx * numvisbuffers + bufferidx] = numvisible;
}
}

namespace NRadEngine {
void CGStaticInstances::UpdateVisBufferCascade(unsigned __int64 vpidx, unsigned __int64 meshidx, const CSimpleTable<CFlagsT<unsigned int, 1> > &visflags,
                                               const CSimpleTable<float> &lodfadeamts, unsigned int, unsigned int dirlightidx,
                                               unsigned __int64 cascadeidx) {
    RAD_ASSERT(instancedata != nullptr);
    RAD_ASSERT(mappedvisindices && mappedlodfadeoffs);
    const unsigned int numvisbuffers = GetNumInstanceVisBuffers();
    const unsigned int bufferidx = GetInstanceVisIndexCascade(vpidx, 0, cascadeidx);
    const unsigned int numinstances = instancedata->instancescount[meshidx];
    const unsigned int instanceoffset = instancedata->instanceoffsets[meshidx];
    const unsigned int bufferoffset = bufferidx * totalinstances + instanceoffset;
    const CTable<unsigned char> &dirlightmasks = instancedata->dirlightmasks;
    unsigned int instidx = instanceoffset;
    unsigned int numvisible = 0;
    for (unsigned __int64 i = 0; i < numinstances; ++i, ++instidx) {
        const unsigned int lightmask = dirlightmasks[instidx];
        const unsigned int lit = (1 << dirlightidx) & GetShadowDirLightMask(lightmask);
        if (!lit)
            continue;
        const unsigned int visidx = instancedata->visstrlookup[instidx];
        const unsigned int visible = visflags[visidx / 32].True_(visidx % 32);
        if (!visible)
            continue;
        const unsigned int fadeidx = instancedata->lodfadelookup[instidx];
        if (CMath::FuzzyCmpLT(lodfadeamts[fadeidx], 1.0f, 4.76837158e-07f))
            continue;
        mappedvisindices[bufferoffset + numvisible] = (unsigned short)i;
        ++numvisible;
    }
    if (numvisible)
        AtomicSetFlag(activemeshstr[meshidx / 32], (unsigned int)(meshidx % 32));
    instviscount[meshidx * numvisbuffers + bufferidx] = numvisible;
}
}

namespace NRadEngine {
void CGStaticInstances::UpdateVisBufferCascadeVis(unsigned __int64 vpidx, unsigned __int64 meshidx, const CFlagsT<unsigned int, 1> *visflags,
                                                  const CSimpleTable<CFlagsT<unsigned int, 1> > &strflags, const CSimpleTable<float> &lodfadeamts,
                                                  unsigned int visoffset, unsigned int dirlightidx, unsigned __int64 cascadeidx) {
    RAD_ASSERT(instancedata != nullptr);
    RAD_ASSERT(mappedvisindices && mappedlodfadeoffs);
    const unsigned int numvisbuffers = GetNumInstanceVisBuffers();
    const unsigned int bufferidx = GetInstanceVisIndexCascade(vpidx, 0, cascadeidx);
    const unsigned int numinstances = instancedata->instancescount[meshidx];
    const unsigned int instanceoffset = instancedata->instanceoffsets[meshidx];
    const unsigned int bufferoffset = bufferidx * totalinstances + instanceoffset;
    const CTable<unsigned char> &dirlightmasks = instancedata->dirlightmasks;
    unsigned int instidx = instanceoffset;
    unsigned int numvisible = 0;
    for (unsigned __int64 i = 0; i < numinstances; ++i, ++instidx) {
        const unsigned int lightmask = dirlightmasks[instidx];
        const unsigned int lit = (1 << dirlightidx) & GetShadowDirLightMask(lightmask);
        if (!lit)
            continue;
        const unsigned int stridx = instancedata->visstrlookup[instidx];
        const unsigned int strvisible = strflags[stridx / 32].True_(stridx % 32);
        if (!strvisible)
            continue;
        const unsigned int visidx = stridx + visoffset;
        const unsigned int visible = visflags[visidx / 32].True_(visidx % 32);
        if (!visible)
            continue;
        const unsigned int fadeidx = instancedata->lodfadelookup[instidx];
        if (CMath::FuzzyCmpLT(lodfadeamts[fadeidx], 1.0f, 4.76837158e-07f))
            continue;
        mappedvisindices[bufferoffset + numvisible] = (unsigned short)i;
        ++numvisible;
    }
    if (numvisible)
        AtomicSetFlag(activemeshstr[meshidx / 32], (unsigned int)(meshidx % 32));
    instviscount[meshidx * numvisbuffers + bufferidx] = numvisible;
}
}

namespace NRadEngine {
void CGStaticInstances::EndUpdateBuffers()
{
    if (mappedvisindices) {
        visbuffer.Unmap();
        mappedvisindices = 0;
    }
    if (mappedlodfadeamts) {
        lodfadeamtbuffer.Unmap();
        mappedlodfadeamts = 0;
    }
    if (mappedlodfadeoffs) {
        lodfadeoffsbuffer.Unmap();
        mappedlodfadeoffs = 0;
    }
}
}

namespace NRadEngine {
unsigned int CGStaticInstances::Render(SGMeshRenderContext &context) {
#ifdef LEQ_ANDROID
    ::NLeq::SLevelSet *const levels = ::NLeq::LevelsOf(instancedata);
#endif
    unsigned int anyvisible = 0;
    const unsigned int numvisbuffers = GetNumInstanceVisBuffers();
    const unsigned int numviewports = CGRenderConfig::NumActiveViewports();
    const unsigned __int64 maxviewports = CGRenderConfig::MaxViewports();
    for (unsigned __int64 meshidx = 0; meshidx < meshes.Used(); ++meshidx) {
        unsigned short vpmask = 0;
        unsigned short dithermask = 0;
        for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx) {
            const unsigned int visidx = GetInstanceVisIndexMain(vpidx);
            if (instviscount[meshidx * numvisbuffers + visidx] > 0)
                vpmask |= 1 << vpidx;
            if (instdithercount[meshidx * maxviewports + vpidx] > 0)
                dithermask |= 1 << vpidx;
        }
        if (vpmask) {
#ifdef LEQ_ANDROID
            ::NLeq::LevelsApply(levels, meshidx, meshes[meshidx]);
#endif
            meshes[meshidx].Render(context, vpmask, dithermask);
            anyvisible = 1;
        }
    }
    return anyvisible;
}
}
namespace NRadEngine {
unsigned int GetNumInstanceVisBuffers();
}

namespace NRadEngine {
unsigned int CGStaticInstances::RenderShadow(SGMeshShadowRenderContext &context)
{
    unsigned int drawn = 0;
    const unsigned int numvisbuffers = GetNumInstanceVisBuffers();
    for (unsigned __int64 i = 0; i < meshes.Used(); ++i) {
        const unsigned int visidx = GetInstanceVisIndexShadow(context.shadowmapidx);
        if (instviscount[i * numvisbuffers + visidx] > 0) {
            meshes[i].RenderShadow(context);
            drawn = 1;
        }
    }
    return drawn;
}
}

namespace NRadEngine {
unsigned int GetInstanceVisIndexCascade(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int CGStaticInstances::RenderShadowCascade(SGMeshCascadeRenderContext &context, unsigned int vpmask_)
{
    unsigned int anyvisible = 0;
    const unsigned int numvisbuffers = GetNumInstanceVisBuffers();
    const unsigned int numviewports = CGRenderConfig::NumActiveViewports();
    for (unsigned __int64 meshidx = 0; meshidx < meshes.Used(); ++meshidx) {
        unsigned short vpmask = 0;
        for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx) {
            for (unsigned __int64 cascadeidx = 0; cascadeidx < 4; ++cascadeidx) {
                const unsigned int visidx = GetInstanceVisIndexCascade(vpidx, context.shadowmapidx, cascadeidx);
                if (instviscount[meshidx * numvisbuffers + visidx] > 0) {
                    vpmask |= 1 << vpidx;
                    break;
                }
            }
        }
        vpmask &= vpmask_;
        if (vpmask) {
            meshes[meshidx].RenderShadowCascade(context, vpmask);
            anyvisible = 1;
        }
    }
    return anyvisible;
}
}
