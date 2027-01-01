#include "engine/libs/containers/cstring.h"
#include "engine/libs/archive/carchive.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/ctemptable.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/essentials/celephantallocator.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/essentials/utils.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/gs/cgs.h"
#include "engine/libs/gs/cgtexturecache.h"
#include "engine/libs/numerics/srbftypes.h"
#include "engine/libs/gs/cgtextureresource.h"
#include "engine/libs/gs/cgtexturestreamingresource.h"
#include "engine/libs/gs/gstypes_win7.h"
#include "engine/libs/io/cstreamingioprocessor.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/multicore/ctaskscheduler.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/intersections.h"
#include "engine/libs/os/csystime.h"
#include "engine/libs/os/utilities/csyssavedata.h"
#include "engine/libs/profile/ctimer.h"
#include "engine/libs/threading/cspinlocker.h"
#include "engine/libs/threading/cspinlockptr.h"
#include "engine/libs/os/thread/csysthread.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/containers/ctemparray.h"
#include <float.h>
#include "engine/libs/threading/clockfreepool.h"
#include "engine/libs/io/cfiletypes.h"
#include "engine/libs/io/cstreamingioprocessordata.h"
#include "engine/libs/resource/cresource.h"
#include "engine/libs/logging/writelog.h"
#ifdef LEQ_ANDROID
#include "leq_platform.h"
#endif

namespace NRadEngine {
extern const unsigned __int64 kMaxLevelStreamingSystems;
extern const unsigned __int64 kMaxObjectStreamingSystems;
unsigned int CalculateTextureSizeRequirement(float, float);

static unsigned __int64 stallaftermemfail = 5000;
static unsigned __int64 tickfrequency;

static unsigned __int64 GetTicks() { return CSysTime::GetTick(); }

static unsigned __int64 GetElaspedNs(unsigned __int64 start) {
    const unsigned __int64 elapsed = GetTicks() - start;
    return elapsed * 1000000 / tickfrequency;
}

static unsigned __int64 UnpackReqPriority(unsigned __int64 packedidx) { return (packedidx >> 32) & 0xffffffff; }

static unsigned __int64 UnpackReqMip(unsigned __int64 packedidx) { return packedidx & 0xffffffff; }
}

namespace NRadEngine {
CFixedLockFreePool<SStreamingTextureData, 64> CGTextureCache::requestpool;
}

namespace NRadEngine {
static unsigned __int64 FindSectorIndex(const CTable<COBB> &obbs, const C3Vector &pos) {
    for (unsigned __int64 i = 0, count = obbs.Used(); i < count; ++i) {
        const COBB &obb = obbs[i];
        const C3Vector &halfdims = obb.HalfDims();
        if (halfdims.x == INFINITY && halfdims.y == INFINITY && halfdims.z == INFINITY)
            return i;
        if (IntersectsOBBPoint(obb, pos))
            return i;
    }
    return (unsigned __int64)-1;
}
}

namespace NRadEngine {
static unsigned int IsResourceStreaming(const CGTextureResource *resource) {
    RAD_ASSERT(resource != nullptr);
    for (unsigned __int64 scan = 0; scan < 64; ++scan) {
        if (CGTextureCache::requestpool.Entry(scan).resource == resource)
            return 1;
    }
    return 0;
}

static void InvalidateResource(const CGTextureResource *resource) {
    for (unsigned __int64 scan = 0; scan < 64; ++scan) {
        if (CGTextureCache::requestpool.Entry(scan).resource == resource)
            CGTextureCache::requestpool.Entry(scan).resource = nullptr;
    }
}
}

namespace NRadEngine {
static unsigned int FinishStreamingRequest(SStreamingTextureData *request) {
    if (*request->dmalabel == 0)
        return 0;
    if (request->resource) {
        const unsigned __int64 sizebefore = request->resource->Size();
        CGTextureCache::streamedtexturememoryusage += request->replacedesc.memsize;
        CGTextureCache::streamedtexturememoryusage -= sizebefore;
        request->resource->ReplaceDeviceTexture(&request->replacedesc);
    } else {
        CGTextureResource::CleanupCanceledLoad(&request->replacedesc);
    }
    request->resource = nullptr;
    CGTextureCache::requestpool.Free(request);
    return 1;
}
}

namespace NRadEngine {
static void AsyncCallback(SStreamingRequestData &requestdata)
{
    RAD_ASSERT(requestdata.status == SStreamingRequestData::eSuccess);
    SStreamingTextureData *request = static_cast<SStreamingTextureData *>(requestdata.userdata);
    const RAD_LONG prevcount = CSysThread::AtomicDecrementVariable32(&request->streamingmipcount);
    if (prevcount == 1 && requestdata.status == 2) {
        const int erval = CGTextureResource::FinalizeMipLoad(&request->replacedesc);
        OutputError(erval, NWriteLog::eError);
        if (erval)
            requestdata.status = 9;
    }
    requestdata.userindex = prevcount;
}
}

namespace NRadEngine {
static void SyncCallback(SStreamingRequestData &requestdata)
{
    RAD_ASSERT(requestdata.status == SStreamingRequestData::eSuccess);
    RAD_ASSERT(CGTextureCache::completelist != nullptr);
    if (requestdata.userindex == 1) {
        SStreamingTextureData *request = static_cast<SStreamingTextureData *>(requestdata.userdata);
        if (request->resource == nullptr) {
            CGTextureResource::CleanupCanceledLoad(&request->replacedesc);
            CGTextureCache::requestpool.Free(request);
        } else if (requestdata.status == 2) {
            if (!FinishStreamingRequest(request))
                CGTextureCache::completelist->Grow(request);
        } else {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Failure occured while streaming texture (%s)", request->resource->NameString()); } while (0);
            CGTextureResource::CleanupCanceledLoad(&request->replacedesc);
            request->resource->DisableStreaming();
            request->resource = nullptr;
            CGTextureCache::requestpool.Free(request);
        }
    }
}
}

namespace NRadEngine {
static void UpdateTextureMipRequirements(STextureStreamingSystemData &system, unsigned __int64 systemidx, unsigned __int64 texidx, unsigned __int64 mipidx,
                                         unsigned __int64 priority, unsigned int objectsystem, CTable<SGlobalTextureRequirement> &requirements) {
    SStreamingSystemTexture &texture = system.textures[texidx];
    const unsigned __int64 texslot = system.textures[texidx].slot;
    CGTextureResource *resource = texture.texture.Resource();
    if (resource->StreamingDisabled())
        return;
    const unsigned __int64 mipcount = resource->MipCount();
    if (mipcount < 8)
        return;
    unsigned __int64 maxmip = priority > 0 ? CGRenderConfig::MaxHiPriorityStreamedTextureMips() : CGRenderConfig::MaxStreamedTextureMips();
    maxmip += resource->MipClampOffset();
    maxmip = CMath::Min(resource->MaxMipCount(), maxmip);
    const unsigned __int64 reqmip = CMath::Clamp<unsigned __int64>(mipidx, 8, maxmip);
    requirements[texslot].resource = resource;
    const unsigned __int64 packedidx = (reqmip & 0xffffffff) | ((priority & 0xffffffff) << 32);
    unsigned __int64 currpackedidx = 0;
    do {
        currpackedidx = requirements[texslot].packedidx;
        if (packedidx <= currpackedidx)
            break;
    } while (!CSysThread::AtomicUpdateVariable64(&requirements[texslot].packedidx, currpackedidx, packedidx));
}

static void CalculateObjectMipRequirements(STextureStreamingSystemData &system, unsigned __int64 systemidx, unsigned int evictallmips,
                                           CTable<SGlobalTextureRequirement> &requirements) {
    const CGTextureStreamingData *tsdata = system.tsdata;
    const unsigned __int64 numtextures = system.textures.Used();
    CTempArray<unsigned char, 0> miplevels(numtextures);
    for (unsigned __int64 i = 0; i < numtextures; ++i)
        miplevels[i] = 8;
    if (!evictallmips) {
        float mindist = FLT_MAX;
        for (unsigned __int64 i = 0, numsamples = system.samples.Used(); i < numsamples; ++i) {
            const SStreamingSample &sample = system.samples[i];
            const float distsqd = sample.boundingsphere.SquaredD(sample.position);
            const float dist = CMath::Sqrt(distsqd) - sample.boundingsphere.r;
            const float sampledist = CMath::Max(0.0f, dist - sample.objpreloaddist);
            mindist = CMath::Min(sampledist, mindist);
        }
        const CTable<SObjectTSData> &objectreqs = tsdata->ObjectTexRequirements();
        for (unsigned __int64 i = 0, numreqs = objectreqs.Used(); i < numreqs; ++i) {
            const SObjectTSData &req = objectreqs[i];
            const unsigned __int64 texidx = req.texture;
            const SStreamingSystemTexture &texture = system.textures[texidx];
            const CGTextureResource *resource = texture.texture.Resource();
            const unsigned __int64 mipcount = resource->MipCount();
            unsigned int mip = 16;
            if (req.maxtexelratio >= 0.0f)
                mip = CalculateTextureSizeRequirement(req.maxtexelratio, mindist);
            if (mip < mipcount) {
                const float neardist = CMath::Max(0.0f, mindist - 3.0f);
                mip = CMath::Max(mip, CalculateTextureSizeRequirement(req.maxtexelratio, neardist));
            }
            miplevels[texidx] = (unsigned char)mip;
        }
    } else {
        for (unsigned __int64 i = 0; i < numtextures; ++i)
            miplevels[i] = 8;
    }
    for (unsigned __int64 i = 0; i < numtextures; ++i)
        UpdateTextureMipRequirements(system, systemidx, i, miplevels[i], system.priority, 1, requirements);
}

static unsigned __int64 CountPendingTextures(const CTable<SGlobalTextureRequirement> &requirements, unsigned int stopatfirst) {
    unsigned __int64 pendingcount = 0;
    for (unsigned __int64 reqidx = 0, count = requirements.Used(); reqidx < count; ++reqidx) {
        const SGlobalTextureRequirement &req = requirements[reqidx];
        if (req.packedidx == 0)
            continue;
        const CGTextureResource *resource = req.resource;
        if (resource->StreamingDisabled())
            continue;
        const unsigned __int64 mipcount = resource->MipCount();
        if (mipcount < 8)
            continue;
        const unsigned __int64 reqmip = UnpackReqMip(req.packedidx);
        const unsigned __int64 mipidx = CMath::Clamp<unsigned __int64>(reqmip, 8, resource->MaxMipCount());
        if (resource->MipCount() == mipidx)
            continue;
        ++pendingcount;
        if (stopatfirst)
            break;
    }
    return pendingcount;
}
}

namespace NRadEngine {
void CGTextureCache::ForceEvictTexture(CGTextureResource *resource, unsigned __int64, CGSComputeContext &computecontext) {
    const STextureStreamData &streamdata = resource->PackfileLayout();
    const unsigned __int64 mipsfromtop = resource->MaxMipCount() - 8;
    unsigned __int64 width = CMath::Max<unsigned __int64>(resource->MaxWidth() >> mipsfromtop, 1);
    unsigned __int64 height = CMath::Max<unsigned __int64>(resource->MaxHeight() >> mipsfromtop, 1);
    const unsigned __int64 remainingsize = CGTextureResource::CalculateSizeAtMipCount(streamdata, 8);
    const unsigned __int64 linearsize = streamdata.reversedmipsizes[7];
    if (resource->BlockCompressed()) {
        width = align<4>(width);
        height = align<4>(height);
    }
    SDeviceTextureReplaceDesc replacedesc;
    const unsigned __int64 sizebefore = resource->Size();
    streamedtexturememoryusage += remainingsize;
    streamedtexturememoryusage -= sizebefore;
    const unsigned int res = CGTextureResource::EvictMipmaps(computecontext, resource, 8, remainingsize, width, height, linearsize, &replacedesc, nullptr);
    resource->ReplaceDeviceTexture(&replacedesc);
    RAD_ASSERT(res);
}
}

namespace NRadEngine {
void CGTextureCache::CalcLevelMipRequirementsTask(CTaskKernel &, const STask &task) {
    CGTextureCache &cache = *static_cast<CGTextureCache *>(task.mem);
    const unsigned __int64 systemidx = task.size;
    STextureStreamingSystemData &system = cache.levelsystems.entries[systemidx];
    const CGTextureStreamingData *tsdata = system.tsdata;
    const unsigned __int64 numtextures = system.textures.Used();
    if (!tsdata)
        return;
    CTempArray<unsigned char, 0> miplevels(numtextures);
    for (unsigned __int64 i = 0; i < numtextures; ++i)
        miplevels[i] = 8;
    if (!cache.evictallmips) {
        for (unsigned __int64 i = 0, numsamples = system.samples.Used(); i < numsamples; ++i) {
            const SStreamingSample &sample = system.samples[i];
            const unsigned __int64 sectoridx = FindSectorIndex(tsdata->OBBs(), sample.position);
            if (sectoridx == (unsigned __int64)-1)
                continue;
            const SSectorTSData &sectorreqs = tsdata->SectorTexRequirements(sectoridx);
            for (unsigned __int64 reqidx = 0, numreqs = sectorreqs.requirements.Used(); reqidx < numreqs; ++reqidx) {
                const SSectorTextureRequirement &req = sectorreqs.requirements[reqidx];
                miplevels[req.texture] = CMath::Max<unsigned char>(miplevels[req.texture], (unsigned char)req.mip);
            }
        }
    } else {
        for (unsigned __int64 i = 0; i < numtextures; ++i)
            miplevels[i] = 8;
    }
    for (unsigned __int64 texidx = 0; texidx < numtextures; ++texidx)
        UpdateTextureMipRequirements(system, systemidx, texidx, miplevels[texidx], 0, 0, cache.frametexrequirements);
}
}

namespace NRadEngine {
void CGTextureCache::CalcObjectMipRequirementsTask(CTaskKernel &, const STask &task) {
    CGTextureCache &cache = *static_cast<CGTextureCache *>(task.mem);
    const unsigned __int64 objoffset = task.size & 0xffffffff;
    const unsigned __int64 numobjects = task.size >> 32;
    for (unsigned __int64 i = 0; i < numobjects; ++i) {
        const unsigned __int64 systemidx = objoffset + i;
        STextureStreamingSystemData &system = cache.objectsystems.entries[systemidx];
        RAD_ASSERT(system.tsdata != nullptr);
        CalculateObjectMipRequirements(system, systemidx, cache.evictallmips, cache.frametexrequirements);
    }
}
}

namespace NRadEngine {
void CGTextureCache::CompletePendingStreamingRequests() {
    for (int i = (int)completelist->Used() - 1; i >= 0; --i) {
        if (FinishStreamingRequest((*completelist)[i]))
            completelist->Remove(i, 1);
    }
}
}

namespace NRadEngine {
void CGTextureCache::KickOffAsyncProcessing() {
    RAD_ASSERT(!processing);
    processing = 1;
    maplock->Lock();
    const unsigned __int64 numobjsystems = objectsystems.numitems;
    const unsigned __int64 numlvlsystems = levelsystems.numitems;
    currlvloffset = 0;
    currobjoffset = 0;
    SGlobalTextureRequirement dummy;
    const unsigned __int64 numframereqs = texslotfreelist.Used() + numtextureslots;
    frametexrequirements.RemoveAll();
    frametexrequirements.Grow(dummy, numframereqs);
    if (levelsystems.numitems == 0 && objectsystems.numitems == 0)
        return;
    CGlobal<CTaskScheduler> sched(0);
    CThreadData<CTaskKernel, 0> kernel;
    RAD_ASSERT(sched.Valid());
    RAD_ASSERT(kernel.Valid());
    const unsigned __int64 numcores = sched->UsedKernels() + 1;
    const unsigned __int64 numobjcores = numcores > 1 ? numcores - 1 : 1;
    if (numobjsystems > 0) {
        unsigned __int64 systemspertask = (numobjsystems + numobjcores) / numobjcores;
        systemspertask = CMath::Max<unsigned __int64>(systemspertask, 5);
        for (unsigned __int64 taskoffs = 0; taskoffs < numobjsystems; taskoffs += systemspertask) {
            const unsigned __int64 numsystems = CMath::Min(systemspertask, numobjsystems - taskoffs);
            const unsigned __int64 objoffset = taskoffs + currobjoffset;
            RAD_ASSERT(numsystems <= 0xffffffff);
            RAD_ASSERT(objoffset <= 0xffffffff);
            const unsigned __int64 packedidx = (numsystems << 32) | objoffset;
            sched->AddTask(&CalcObjectMipRequirementsTask, this, packedidx, &calcmipgroup, nullptr, 0xffffffff, 0xffffffff, eTaskPriorityNormal,
                           "CalcObjectMipRequirementsTask", 0x800000ff);
        }
    }
    for (unsigned __int64 lvlidx = 0; lvlidx < numlvlsystems; ++lvlidx) {
        const unsigned __int64 lvlsystemidx = lvlidx + currlvloffset;
        sched->AddTask(&CalcLevelMipRequirementsTask, this, lvlsystemidx, &calcmipgroup, nullptr, 0xffffffff, 0xffffffff, eTaskPriorityNormal,
                       "CalcLevelMipRequirementsTask", 0x800000ff);
    }
    currlvloffset += (unsigned int)numlvlsystems;
    currobjoffset += (unsigned int)numobjsystems;
    RAD_ASSERT(currlvloffset <= numlvlsystems);
    RAD_ASSERT(currobjoffset <= numobjsystems);
}
}

namespace NRadEngine {
void CGTextureCache::WaitForAsyncProcessing() {
    if (!processing)
        return;
    CThreadData<CTaskKernel, 0> kernel;
    RAD_ASSERT(kernel.Instance());
    kernel->SyncOnGroup(&calcmipgroup, eTaskGroupSyncGroupOnly, "<sync>");
    RAD_ASSERT(calcmipgroup.value == 0);
    const unsigned __int64 numobjsystems = objectsystems.numitems;
    const unsigned __int64 numlvlsystems = levelsystems.numitems;
    if (currlvloffset >= numlvlsystems && currobjoffset >= numobjsystems) {
        UpdateTextureSizes();
        currlvloffset = 0;
        currobjoffset = 0;
    }
    if (blockuntilstable)
        pendingcount = CountPendingTextures(frametexrequirements, 1);
    processing = 0;
    maplock->Unlock();
}
}

namespace NRadEngine {
void CGTextureCache::UpdateTextureSizes() {
    CFixedTable<SGlobalTextureRequirement, 4> lowprorityloads;
    CFixedTable<SGlobalTextureRequirement, 4> hipriorityloads;
    CFixedTable<SGlobalTextureRequirement, 16> evicts;
    for (SGlobalTextureRequirement &texreq : frametexrequirements) {
        if (texreq.packedidx == 0)
            continue;
        const CGTextureResource *resource = texreq.resource;
        const unsigned __int64 curmip = resource->MipCount();
        const unsigned __int64 priority = UnpackReqPriority(texreq.packedidx);
        const unsigned __int64 reqmip = UnpackReqMip(texreq.packedidx);
        if (curmip == reqmip)
            continue;
        if (curmip < reqmip && GetElaspedNs(lastmemfailtime) / 1000 < stallaftermemfail)
            continue;
        if (curmip < reqmip) {
            CFixedTable<SGlobalTextureRequirement, 4> &loads = priority > 0 ? hipriorityloads : lowprorityloads;
            if (loads.Used() < loads.Max())
                loads.Grow(texreq);
        } else {
            if (evicts.Used() < 16)
                evicts.Grow(texreq);
        }
    }
    for (const SGlobalTextureRequirement &texreq : hipriorityloads)
        OutputError(RequestNewMipmaps(texreq), NWriteLog::eError);
    const unsigned __int64 loadsleft = 4 - hipriorityloads.Used();
    lowprorityloads.SetUsed(CMath::Min(lowprorityloads.Used(), loadsleft));
    for (const SGlobalTextureRequirement &texreq : lowprorityloads)
        OutputError(RequestNewMipmaps(texreq), NWriteLog::eError);
    for (const SGlobalTextureRequirement &texreq : evicts) {
        if (UnpackReqMip(texreq.packedidx) == 8)
            OutputError(EvictTextureMipmaps(texreq), NWriteLog::eError);
        else
            OutputError(RequestNewMipmaps(texreq), NWriteLog::eError);
    }
}
}

namespace NRadEngine {
int CGTextureCache::EvictTextureMipmaps(const SGlobalTextureRequirement &texreq) {
    CGTextureResource *resource = texreq.resource;
    const unsigned __int64 reqmip = UnpackReqMip(texreq.packedidx);
    if (IsResourceStreaming(resource))
        return 0;
    SStreamingTextureData *request = requestpool.Alloc();
    if (!request)
        return 0;
    RAD_ASSERT(CGTextureCache::completelist != nullptr);
    const STextureStreamData &streamdata = resource->PackfileLayout();
    const unsigned __int64 mipsfromtop = resource->MaxMipCount() - reqmip;
    unsigned __int64 width = CMath::Max<unsigned __int64>(resource->MaxWidth() >> mipsfromtop, 1);
    unsigned __int64 height = CMath::Max<unsigned __int64>(resource->MaxHeight() >> mipsfromtop, 1);
    const unsigned __int64 remainingsize = CGTextureResource::CalculateSizeAtMipCount(streamdata, reqmip);
    const unsigned __int64 linearsize = streamdata.reversedmipsizes[reqmip - 1];
    if (resource->BlockCompressed()) {
        width = align<4>(width);
        height = align<4>(height);
    }
    request->resource = resource;
    request->streamingmipcount = 0;
    const unsigned int res = CGTextureResource::EvictMipmaps(*computecontext, resource, reqmip, remainingsize, width, height, linearsize,
                                                             &request->replacedesc, request->dmalabel);
    if (!res) {
        requestpool.Free(request);
        return 0;
    }
    completelist->Grow(request);
    return 0;
}
}

namespace NRadEngine {

int CGTextureCache::RequestNewMipmaps(const SGlobalTextureRequirement &texreq)
{
    CGTextureResource *resource = texreq.resource;
    const unsigned __int64 reqmip = UnpackReqMip(texreq.packedidx);
    if (IsResourceStreaming(resource))
        return 0;
    SStreamingTextureData *request = requestpool.Alloc();
    if (!request)
        return 0;

    CSystemAllocatorSelect s_;
    const STextureStreamData &streamdata = resource->PackfileLayout();
    const CSymbol64 rawtype = CResource::ComputeAssetType(RAD_SYM("RawTexturePackfile"), (EAssetSubType)0);
    unsigned __int64 version = 0;
    CGlobal<CFileTypes> filetypes(nullptr);
    filetypes->GetVersion(rawtype, version);
    CFixedStringT<512> packfilepath;
    RAD_RETURN_ON_ERROR(CGTextureResource::CreatePackfilePath(rawtype, resource->Name(), packfilepath));

    const unsigned __int64 mipsfromtop = resource->MaxMipCount() - reqmip;
    const unsigned __int64 totalsz = CGTextureResource::CalculateSizeAtMipCount(streamdata, reqmip);
    request->resource = resource;
    request->streamingmipcount = (RAD_LONG)(reqmip - 8);
    unsigned __int64 width = CMath::Max<unsigned __int64>(resource->MaxWidth() >> mipsfromtop, 1);
    unsigned __int64 height = CMath::Max<unsigned __int64>(resource->MaxHeight() >> mipsfromtop, 1);
    const unsigned __int64 pitchorlinearsize = streamdata.reversedmipsizes[reqmip - 1];
    if (resource->BlockCompressed()) {
        width = align<4>(width);
        height = align<4>(height);
    }
    const unsigned int res = CGTextureResource::BeginMipLoad(*computecontext, resource, totalsz, width, height, reqmip, pitchorlinearsize, &request->replacedesc, request->dmalabel);
    if (!res) {
        lastmemfailtime = CSysTime::GetInstructionCounter();
        requestpool.Free(request);
        return 0;
    }

    unsigned __int64 startoffset = 0;
    for (unsigned __int64 i = reqmip - 1; i >= 8; --i) {
        const unsigned __int64 offset = (unsigned __int64)streamdata.reversedmipoffsets[i] + 4;
        const unsigned __int64 compressedsize = streamdata.reversedcmpmipsizes[i];
        const unsigned __int64 decompressedsize = streamdata.reversedmipsizes[i];
        SFileRequestData filedata(packfilepath, -1, 1, offset, compressedsize);
        filedata.name = resource->Name();
        filedata.type = rawtype;
        filedata.version = version;
        RAD_RETURN_ON_ERROR(IssueIORequest(request, filedata, i, decompressedsize, request->replacedesc.gpuaddr + startoffset));
        startoffset += decompressedsize;
    }
    return 0;
}
}

namespace NRadEngine {
inline int CGTextureCache::IssueIORequest(SStreamingTextureData *request, SFileRequestData &filedata, unsigned __int64 mipidx, unsigned __int64 size, char *dest)
{
    SStreamingRequestData streamdata(request, mipidx, nullptr, dest, size, 16, 0);
    RAD_RETURN_ON_ERROR(CGlobal<CStreamingIOProcessor>::Instance()->ReadFileAsync((EStreamingSystem)2, filedata, streamdata, &SyncCallback, &AsyncCallback));
    return 0;
}
}

namespace NRadEngine {
unsigned int CGTextureCache::ProcessPauseRequest() {
    if (pausedflags.True(1)) {
        pausedflags.SetTo(1, 0);
        pausedflags.SetTo(4, 1);
        return 1;
    } else if (pausedflags.True(2)) {
        pausedflags.SetTo(2, 0);
        pausedflags.SetTo(4, 0);
        return 0;
    }
    if (pausedflags.True(4))
        return 1;
    return 0;
}
}

namespace NRadEngine {
unsigned int CGTextureCache::TextureStreamingEnabled() { return texturestreamingenabled; }
}

namespace NRadEngine {
unsigned int CGTextureCache::TextureStreamingCritical() { return texturestreamingcritical; }
}

namespace NRadEngine {
void CGTextureCache::EnableTextureStreaming(unsigned int enabled, unsigned int critical) {
    texturestreamingenabled = enabled;
    texturestreamingcritical = critical;
}
}

namespace NRadEngine {
int CGTextureCache::Initialize() {
    maplock.Create(CMemoryContext::System());
    tickfrequency = CSysTime::GetTicksPerSecond();
    lastmemfailtime = 0;
    labelmem = CMemoryContext::Shared().AllocAligned(8, 64 * sizeof(unsigned __int64));
    for (unsigned __int64 i = 0; i < 64; ++i)
        requestpool.Entry(i).dmalabel = static_cast<volatile unsigned __int64 *>(labelmem) + i;
    computecontext = RAD_NEW(CGSComputeContext)();
    CGS::InitializeComputeContext(*computecontext, 0x2000, "Texture cache compute context", nullptr, 1);
    completelist = RAD_NEW(CTable<SStreamingTextureData *>);
    completelist->Reserve(64);
    levelsystems.Initialize(kMaxLevelStreamingSystems, CMemoryContext::System());
    objectsystems.Initialize(kMaxObjectStreamingSystems, CMemoryContext::System());
    maxmiplevel = CGRenderConfig::MaxStreamedTextureMips();
    maxhiprioritymiplevel = CGRenderConfig::MaxHiPriorityStreamedTextureMips();
    textureheapcapacity = CGRenderConfig::TextureHeapSize();
    return 0;
}
}

namespace NRadEngine {
void CGTextureCache::Shutdown() {
    WaitForAsyncProcessing();
    SyncAllStreamingRequests();
    CompletePendingStreamingRequests();
    RAD_ASSERT(levelsystems.numitems == 0);
    RAD_ASSERT(objectsystems.numitems == 0);
    RAD_ASSERT(numtextureslots == 0);
    CGS::ShutdownComputeContext(*computecontext);
    RAD_DELETE(computecontext);
    RAD_DELETE(completelist);
    CMemoryContext::Shared().FreeAligned(labelmem);
    labelmem = nullptr;
    maplock.Destroy();
}
}

namespace NRadEngine {
CGSComputeContext *CGTextureCache::ComputeContext() { return computecontext; }
}

namespace NRadEngine {
int CGTextureCache::RegisterStreamingSystem(const CGTextureStreamingResource *__restrict resource, unsigned __int64 maxsamples, unsigned int &handle) {
    handle = 0xffffffff;
    if (!TextureStreamingEnabled())
        return 0;
    RAD_ASSERT(maxsamples > 0);
    RAD_ASSERT(resource != nullptr);
    CArchiveSelect sel(resource->Archive());
    const CGTextureStreamingData *tsdata = &resource->TSData();
    CSpinLocker lock_(maplock, 0, 1);
    CSystemAllocatorSelect s_;
    if ((__int64)tsdata->packfilename != (__int64)kEmptySymbol)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgtexturecache.cpp", 1130, RAD_SYM("RAD:CODE ERROR"),
                                          "Texture streaming pack files are not supported");
    const unsigned __int64 texcount = tsdata->Textures().Used();
    const unsigned int objectsystem = tsdata->ObjectSystem();
    CCompactPool<STextureStreamingSystemData, unsigned __int64> &streamingsystems = objectsystem ? objectsystems : levelsystems;
    if (streamingsystems.numitems >= streamingsystems.maxitems) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, nullptr, "Ran out of %s texture streaming systems!", objectsystem ? "object" : "level"); } while (0);
        return 0;
    }
    static unsigned __int64 owner;
    SCompactPoolHandle poolhandle = streamingsystems.Create(owner++);
    handle = poolhandle.AsUint32();
    STextureStreamingSystemData &system = streamingsystems.Get(poolhandle);
    system.textures.InitConstruct(texcount, 0, CMemoryContext::CurrentPtr());
    system.tsdata = tsdata;
    system.active = 1;
    system.samples.InitConstruct(maxsamples * CGRenderConfig::MaxViewports(), 0, &CMemoryContext::System());
    system.priority = 0;
    if (tsdata->objecttsdata.Used() && tsdata->objecttsdata[0].maxtexelratio == -1.0f)
        system.priority = 1;
    unsigned __int64 unsortedidx = texturestreamingmap.Used();
    const unsigned __int64 total = texturestreamingmap.Used() + texcount;
    texturestreamingmap.Reserve(total);
    for (unsigned __int64 i = 0; i < texcount; ++i) {
        RAD_RETURN_ON_ERROR(system.textures[i].texture.Load(tsdata->Textures()[i], 0));
        CGTextureResource *texresource = system.textures[i].texture.Resource();
        SUniqueTextureKey key;
        key.resource = texresource;
        key.assetid = (__int64)texresource->Name();
        unsigned __int64 index = (unsigned __int64)-1;
        const unsigned int found = texturestreamingmap.FindKey(key, index);
        if (found) {
            SStreamingTextureMapInfo &info = texturestreamingmap.GetValue(index);
            ++info.refcount;
            system.textures[i].slot = info.slot;
        } else {
            if (!texresource->StreamingDisabled())
                streamedtexturememoryusage += texresource->Size();
            CSimpleKey<SStreamingTextureMapInfo, SUniqueTextureKey> *keyvalues = nullptr;
            keyvalues = texturestreamingmap.Get();
            keyvalues[unsortedidx].identifier = key;
            keyvalues[unsortedidx].value.refcount = 1;
            if (texslotfreelist.Used() > 0) {
                system.textures[i].slot = texslotfreelist.GetLast();
                texslotfreelist.RemoveLast();
            } else {
                system.textures[i].slot = numtextureslots;
            }
            ++numtextureslots;
            keyvalues[unsortedidx].value.slot = (unsigned int)system.textures[i].slot;
            ++unsortedidx;
        }
    }
    if (unsortedidx > texturestreamingmap.Used()) {
        texturestreamingmap.SetUsed(unsortedidx, 0);
        texturestreamingmap.SetUnsorted();
        texturestreamingmap.Prepare();
    }
    return 0;
}
}

namespace NRadEngine {
int CGTextureCache::UnregisterStreamingSystem(unsigned int handle, unsigned int objectsystem) {
    if (!TextureStreamingEnabled())
        return 0;
    CSpinLocker lock_(maplock, 0, 1);
    CCompactPool<STextureStreamingSystemData, unsigned __int64> &streamingsystems = objectsystem ? objectsystems : levelsystems;
    STextureStreamingSystemData &system = streamingsystems.Get(SCompactPoolHandle(handle));
    for (unsigned __int64 i = 0, count = system.textures.Used(); i < count; ++i) {
        SUniqueTextureKey key;
        key.resource = system.textures[i].texture.Resource();
        key.assetid = (__int64)key.resource->Name();
        unsigned __int64 index;
        const unsigned int found = texturestreamingmap.FindKey(key, index);
        RAD_ASSERT(found);
        (void)found;
        SStreamingTextureMapInfo &info = texturestreamingmap.GetValue(index);
        const unsigned int slot = info.slot;
        RAD_ASSERT(slot == system.textures[i].slot);
        if (--info.refcount == 0) {
            InvalidateResource(system.textures[i].texture.Resource());
            if (frametexrequirements.Used() > slot)
                frametexrequirements[slot] = SGlobalTextureRequirement();
            texturestreamingmap.RemoveKeyAt(index);
            RAD_ASSERT(numtextureslots > 0);
            texslotfreelist.Grow(slot);
            --numtextureslots;
            CGTextureResource *resource = system.textures[i].texture.Resource();
            const unsigned __int64 mipcount = resource->MipCount();
            if (!resource->StreamingDisabled() && mipcount > 8)
                ForceEvictTexture(resource, i, *computecontext);
        }
        RAD_RETURN_ON_ERROR(system.textures[i].texture.Unload(1));
    }
    streamingsystems.Remove(SCompactPoolHandle(handle));
    return 0;
}
}

namespace NRadEngine {
void CGTextureCache::ProcessTextureStreaming() {
    RAD_ASSERT(CGTextureCache::completelist != nullptr);
    RAD_ASSERT(!processing);
    if (!TextureStreamingEnabled())
        return;
    if (ProcessPauseRequest())
        return;
    static CTimer writelogtimer;
    unsigned int resizableheap = 1;
    if (CMemoryContext::Texture().IsElephantAllocator())
        resizableheap = static_cast<CElephantAllocator &>(CMemoryContext::Texture()).Resizable();
    unsigned __int64 heapavailable = 0;
    if (textureheapcapacity > streamedtexturememoryusage)
        heapavailable = textureheapcapacity - streamedtexturememoryusage;
    if (!resizableheap && heapavailable <= 0x1000000) {
        if (writelogtimer.SavedMilliSeconds() == 0 || writelogtimer.DeltaMilliSeconds() > 5000)
            writelogtimer.RememberMilliSeconds();
        lastmemfailtime = GetTicks();
    }
    const unsigned int newmaxmips = CGRenderConfig::MaxStreamedTextureMips();
    const unsigned int newmaxhiprioritymips = CGRenderConfig::MaxHiPriorityStreamedTextureMips();
    const unsigned __int64 newtexheapsize = CGRenderConfig::TextureHeapSize();
    evictallmips = 0;
    if (newmaxmips != maxmiplevel || newmaxhiprioritymips != maxhiprioritymiplevel)
        evictallmips = 1;
    if (!resizableheap && newtexheapsize != textureheapcapacity) {
        evictallmips = 1;
        CGS::FlushGPU();
    }
    if (evictallmips) {
        BlockUntilStable(0xffffffff);
        lastmemfailtime = 5000;
    }
    maxmiplevel = newmaxmips;
    maxhiprioritymiplevel = newmaxhiprioritymips;
    textureheapcapacity = newtexheapsize;
#ifdef LEQ_ANDROID
    // Every frame each texture of each object is asked which level it needs: 0.7 to 1.4 ms of CPU. As long as nothing is loading, every fourth frame is enough
    // (a new texture then starts to load 0.1 s later). Both halves together: the first takes a lock that the second gives back
    static unsigned int frames;
    if (::NLeq::gMipEvery > 1 && !blockuntilstable && !evictallmips && !pendingcount && pausedflags.False(4) && ++frames % ::NLeq::gMipEvery) {
        CompletePendingStreamingRequests();
        return;
    }
#endif
    CTimer blocktime;
    blocktime.RememberMilliSeconds();
    do {
        CompletePendingStreamingRequests();
        KickOffAsyncProcessing();
        if (blockuntilstable) {
            WaitForAsyncProcessing();
            SyncAllStreamingRequests();
        }
    } while (blockuntilstable && pendingcount > 0 && blocktime.DeltaMilliSeconds() < maxblocktimems);
    blockuntilstable = 0;
    maxblocktimems = 0xffffffff;
    if (pausedflags.False(4))
        WaitForAsyncProcessing();
    evictallmips = 0;
}
}

namespace NRadEngine {
void CGTextureCache::AddSamplePosition(unsigned int handle, unsigned int objectsystem, const C3Vector &position, const CSphere &boundingsphere, float objpreloaddist) {
    if (!TextureStreamingEnabled()) return;
    CCompactPool<STextureStreamingSystemData, unsigned __int64> &systems = objectsystem ? objectsystems : levelsystems;
    STextureStreamingSystemData &system = systems.Get(SCompactPoolHandle(handle));
    if (system.samples.Full()) return;
    SStreamingSample sample;
    sample.boundingsphere = boundingsphere;
    sample.position = position;
    sample.objpreloaddist = objpreloaddist;
    system.samples.Grow(sample);
}
void CGTextureCache::ResetSamplePositions(unsigned int handle, unsigned int objectsystem) {
    if (!TextureStreamingEnabled()) return;
    CCompactPool<STextureStreamingSystemData, unsigned __int64> &systems = objectsystem ? objectsystems : levelsystems;
    systems.Get(SCompactPoolHandle(handle)).samples.RemoveAll();
}
}

namespace NRadEngine {
void CGTextureCache::SyncAllStreamingRequests() {
    CGlobal<CStreamingIOProcessor> ioprocessor(0);
    if (ioprocessor.Valid())
        ioprocessor->WaitBarrier(eStreamingTexture);
}
}

namespace NRadEngine {
void CGTextureCache::BlockUntilStable(unsigned __int64 maxblocktime) {
    blockuntilstable = 1;
    maxblocktimems = (unsigned int)maxblocktime;
}
}

namespace NRadEngine {
unsigned __int64 CGTextureCache::streamedtexturememoryusage = 0;
unsigned int CGTextureCache::texturestreamingenabled;
CTable<SStreamingTextureData *> *CGTextureCache::completelist = nullptr;
unsigned int CGTextureCache::texturestreamingcritical = 1;
}
