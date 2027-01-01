#ifdef LEQ_ANDROID
#include <map>
#include "leq_mem.h"
#include "leq_package.h"
#include "leq_platform.h"
#endif
#ifdef LEQ_ANDROID  // the load of a level is one task: a game thread that waits for something else took it and stood still for 330 ms
#define LEQ_NOT_GAME_THREAD(S) ~(1u << ((S)->UsedKernels() - 1))
#else
#define LEQ_NOT_GAME_THREAD(S) (unsigned int)-1
#endif
#include "archive/carchiveloader.h"
#include "engine/libs/archive/carchiveresource.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/essentials/cmemory.h"
#include "engine/libs/events/cevent.h"
#include "engine/libs/events/ceventreg.h"
#include "engine/libs/events/data/carchiveunloadingeventdata.h"
#include "engine/libs/gs/cgrawinterface.h"
#include "engine/libs/multicore/ctaskscheduler.h"
#include "engine/libs/resource/cresourcetable.h"
#include "engine/libs/threading/cfiber.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/threading/cthreadselect.h"
#include "archive/carchiveloader.h"
#include "os/utilities/csyssavedata.h"
#include "engine/libs/environment/cenvdata.h"
#include "engine/libs/gs/cgs.h"
#include "engine/libs/io/cfiletypes.h"
#include "engine/libs/io/cstreamingioprocessor.h"
#include "engine/libs/resource/cresourceloader.h"
#include "engine/libs/essentials/cdeleter.h"
#include "engine/libs/presence/cpresencefactory.h"
#include "engine/libs/resource/cresource.h"
namespace NRadEngine {
static const CSymbol64 kErrorCode = RAD_SYM("Archive Loader Error:");
}
namespace NRadEngine {
inline SArchiveLoadContext::SArchiveLoadContext()
    : name(kEmptySymbol), archive(nullptr), loadcompleted(0), loadrefcount(0), errorcount(0), pendingfilecount(0), resourceallocator(nullptr),
      completiontask(nullptr), loader(nullptr)
{
    for (unsigned __int64 i = 0; i < kNumAssetSubTypes; ++i) {
        resourcemem[i] = nullptr;
        resourcesizes[i] = 0;
        assetallocators[i] = nullptr;
        memoryprotalloc[i] = 0;
        memoryprotfree[i] = 0;
    }
}
}

namespace NRadEngine {
void CArchiveLoader::PatchResourcePointers(CArchive &archive)
{
    CTable<CArchiveResource *> &parents = archive.Parents();
    const unsigned __int64 numparents = parents.Used();
    for (unsigned __int64 i = 0; i < kNumAssetSubTypes; ++i) {
        const CTable<SArchivePtrPatch> &ptrpatches = archive.header[i].ptrpatches;
        const unsigned __int64 numpatches = ptrpatches.Used();
        for (unsigned __int64 j = 0; j < numpatches; ++j) {
            const SArchivePtrPatch &patch = ptrpatches[j];
            CArchiveKey srcassetkey = patch.srcassetkey;
            unsigned __int64 srcresourceidx = (unsigned __int64)-1;
            unsigned __int64 srccontentidx = archive.GetHeaderResourceIdx(srcassetkey.category, srcassetkey.name, (EAssetSubType)patch.subtype, srcresourceidx);
            CArchive *srcarchive = srccontentidx != (unsigned __int64)-1 ? &archive : nullptr;
            for (unsigned __int64 parentidx = 0; parentidx < numparents && !srcarchive; ++parentidx) {
                CArchive &parent = parents[parentidx]->Archive();
                srccontentidx = parent.GetHeaderResourceIdx(srcassetkey.category, srcassetkey.name, (EAssetSubType)patch.subtype, srcresourceidx);
                srcarchive = srccontentidx != (unsigned __int64)-1 ? &parent : nullptr;
            }
            const CArchiveHeaderData &srcheader = srcarchive->header[patch.subtype];
            char *dst = archive.data[i] + patch.dstoffset;
            char *src = srcarchive->data[patch.subtype] + srcheader.entries[srccontentidx].position;
            *(char **)dst = src + patch.srcoffset;
        }
    }
}
}

namespace NRadEngine {

int CArchiveLoader::LoadAllResources(CArchive &archive)
{
#ifdef LEQ_ANDROID
    LEQ_ZONE("load all resources");
#endif
    CArchiveSelect as_(&archive);
    PatchResourcePointers(archive);
#ifdef LEQ_ANDROID
    if (::NLeq::gMemTrack) {  // what the package keeps in memory, by asset type
        const CMap<CArchiveKey, unsigned __int64> &assets = archive.Contents(ePrimarySubType);
        std::map<unsigned __int64, std::pair<unsigned __int64, unsigned>> types;
        for (unsigned __int64 i = 0; i < assets.Used(); ++i) {
            auto &type = types[assets.GetKey(i)->identifier.category.value];
            type.first += archive.header[ePrimarySubType].entries[assets.GetValue(i)].size;
            ++type.second;
        }
        for (const auto &type : types)
            if (type.second.first >= 65536)
                ::NLeq::Log("PACKAGE %s type 0x%016llx %llu bytes %u assets", archive.Name().String(), (unsigned long long)type.first, (unsigned long long)type.second.first, type.second.second);
    }
#endif
    const CMap<CArchiveKey, unsigned __int64> &contents = archive.Contents(ePrimarySubType);
    const unsigned __int64 numcontents = contents.Used();
    CGlobal<CFileTypes> filetypes(0);
    for (unsigned __int64 i = 0; i < numcontents; ++i) {
        const CArchiveKey &key = contents.GetKey(i)->identifier;
        const unsigned __int64 primaryresourceidx = contents.GetValue(i);
        if (archive.resources[primaryresourceidx])
            continue;
        CSymbol64 resourcetype;
        if (!filetypes->FindResourceType(key.category, resourcetype)) {
            if (!CArchive::IsAssetTypeIgnored(key.category))
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "No resource type registered for asset type %s", key.category.String()); } while (0);
            continue;
        }
        const CSymbol64 resourcename = key.name;
        const CPair<CSymbol64, CSymbol64> id(resourcetype, key.name);
        CResource *resource = CreatePresence<CResource>(id.first, nullptr);
        CDeleter<CResource *, CDeleterPolicyDelete> deleter_(resource, CMemoryContext::Current());
        if (!resource) {
            RAD_ASSERT(false);
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Presence factory not found for resource type: '%s'", id.first.String()); } while (0);
            return 0;
        }
        RAD_ASSERT(resource->AssetType(ePrimarySubType) == key.category);
        unsigned int missing = 0;
        CSymbol64 assettypes[kNumAssetSubTypes] = {key.category};
        unsigned __int64 contentindices[kNumAssetSubTypes] = {i};
        unsigned __int64 resourceindices[kNumAssetSubTypes] = {primaryresourceidx};
        for (unsigned __int64 subtype = 1; subtype < kNumAssetSubTypes; ++subtype) {
            assettypes[subtype] = resource->AssetType((EAssetSubType)subtype);
            if (assettypes[subtype] == kEmptySymbol) {
                contentindices[subtype] = (unsigned __int64)-1;
                resourceindices[subtype] = (unsigned __int64)-1;
                continue;
            }
            if (archive.data[subtype] == 0) {
                missing = 1;
                break;
            }
            unsigned __int64 contentidx = (unsigned __int64)-1;
            const unsigned __int64 residx = archive.GetHeaderResourceIdx(assettypes[subtype], resourcename, (EAssetSubType)subtype, contentidx);
            if (residx == (unsigned __int64)-1)
                return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/archive/carchiveloader.cpp", 0x121, kErrorCode, "No asset matching '%s' with type '%s'", resourcename.String(), assettypes[subtype].String());
            resourceindices[subtype] = residx;
            contentindices[subtype] = contentidx;
        }
        if (missing)
            continue;
        const char *assetdata[kNumAssetSubTypes] = {0};
        unsigned __int64 assetsizes[kNumAssetSubTypes] = {0};
        for (unsigned __int64 subtype = 0; subtype < kNumAssetSubTypes; ++subtype) {
            const CSymbol64 assettype = assettypes[subtype];
            const unsigned __int64 resourceidx = resourceindices[subtype];
            if (assettype == kEmptySymbol)
                continue;
            const CArchiveEntry &entry = archive.header[subtype].entries[resourceidx];
            RAD_ASSERT(entry.position < archive.datasizes[subtype]);
            assetdata[subtype] = archive.data[subtype] + entry.position;
            assetsizes[subtype] = entry.size;
        }
        SResourceLoadContext context;
        for (unsigned __int64 subtype = 0; subtype < kNumAssetSubTypes; ++subtype) {
            RAD_ASSERT(assetdata[subtype] != 0 || subtype > ePrimarySubType);
            if (assetdata[subtype]) {
                context.data[subtype].SetReadOnlyMemory(assetdata[subtype], assetsizes[subtype]);
                context.data[subtype].SetPersistent();
            }
        }
        if (!CResourceTable::CreateResource(id, context, resource, &archive))
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/archive/carchiveloader.cpp", 0x14a, RAD_SYM("RAD:CODE ERROR"), "Unable to create resource for %s asset '%s'", key.category.String(), key.name.String());
        resource->SetArchive(&archive);
        archive.resources[primaryresourceidx] = resource;
        resource->SetPointersPatched(1);
        RAD_ASSERT(resource->refcount == 0);
        resource->refcount = 1;
        deleter_.Disable();
        CFiber::Suspend(0);
    }
    return 0;
}
}

namespace NRadEngine {
int CArchiveLoader::SetupAllResources(CArchive &archive)
{
    const unsigned __int64 archiveresourcecount = archive.resources.Used();
    const unsigned __int64 numparents = archive.parents.Used();

    unsigned __int64 totalresourcecount = archiveresourcecount;
    for (unsigned __int64 parentidx = 0; parentidx < numparents; ++parentidx) {
        const CArchive &parent = archive.parents[parentidx]->Archive();
        totalresourcecount += parent.resources.Used();
    }
    archive.allresources.Reserve(totalresourcecount);
    for (unsigned __int64 scan = 0; scan < archiveresourcecount; ++scan)
        archive.allresources.Grow(archive.resources[scan]);
    CFiber::Suspend(0);
    for (unsigned __int64 parentidx = 0; parentidx < numparents; ++parentidx) {
        CArchive &parent = archive.parents[parentidx]->Archive();
        const unsigned __int64 parentresourcecount = parent.resources.Used();
        for (unsigned __int64 scan = 0; scan < parentresourcecount; ++scan)
            archive.allresources.Grow(parent.allresources[scan]);
        CFiber::Suspend(0);
    }

    for (unsigned __int64 subtype = 0; subtype < kNumAssetSubTypes; ++subtype) {
        const CMap<CArchiveKey, unsigned __int64> &archivecontents = archive.Contents((EAssetSubType)subtype);
        const unsigned __int64 archivecontentcount = archivecontents.Used();
        unsigned __int64 totalcontentcount = archivecontentcount;
        for (unsigned __int64 parentidx = 0; parentidx < numparents; ++parentidx) {
            const CArchive &parent = archive.parents[parentidx]->Archive();
            totalcontentcount += parent.Contents((EAssetSubType)subtype).Used();
        }
        archive.allcontents[subtype].Reserve(totalcontentcount);
        for (unsigned __int64 scan = 0; scan < archivecontentcount; ++scan) {
            const unsigned __int64 index = archivecontents.GetValue(scan);
            archive.allcontents[subtype].AddKey(archivecontents.GetKey(scan)->identifier, index);
        }
        CFiber::Suspend(0);

        unsigned __int64 resourceoffset = archiveresourcecount;
        for (unsigned __int64 parentidx = 0; parentidx < numparents; ++parentidx) {
            CArchive &parent = archive.parents[parentidx]->Archive();
            const CMap<CArchiveKey, unsigned __int64> &parentcontents = parent.Contents((EAssetSubType)subtype);
            const unsigned __int64 parentcontentcount = parentcontents.Used();
            for (unsigned __int64 scan = 0; scan < parentcontentcount; ++scan) {
                const unsigned __int64 index = parentcontents.GetValue(scan) + resourceoffset;
                archive.allcontents[subtype].AddKey(parentcontents[scan].identifier, index);
            }
            resourceoffset += parent.resources.Used();
            CFiber::Suspend(0);
        }
        archive.allcontents[subtype].Prepare();
        CFiber::Suspend(0);
    }
    return 0;
}
}

namespace NRadEngine {
int CArchiveLoader::UnloadAllResources(CArchive &archive)
{
    CAllocatorSelect s_(archive.memspace);
    const CMap<CArchiveKey, unsigned __int64> &contents = archive.Contents(ePrimarySubType);
    unsigned __int64 count = contents.Used();
    for (unsigned __int64 i = 0; i < count; ++i) {
        const unsigned __int64 primaryresourceindex = contents.GetValue(i);
        CResource *resource = archive.resources[primaryresourceindex];
        if (!resource)
            continue;
        resource->refcount = 0;
    }
    unsigned __int64 numresources = archive.resources.Used();
    for (unsigned __int64 i = 0; i < numresources; ++i) {
        if (archive.resources[i]) {
            archive.ReleaseResource(i);
            archive.resources[i] = nullptr;
            CFiber::Suspend(0);
        }
    }
    return 0;
}
}

namespace NRadEngine {
int CArchiveLoader::CompleteArchiveLoad(SArchiveLoadContext &context)
{
    CAllocatorSelect s_(context.resourceallocator);
    RAD_RETURN_ON_ERROR(LoadAllResources(context.archive->Archive()));
    RAD_RETURN_ON_ERROR(SetupAllResources(context.archive->Archive()));
    if (context.resourcemem[eGPUSubType]) {
        context.assetallocators[eGPUSubType]->FreeAligned(context.resourcemem[eGPUSubType]);
        context.resourcemem[eGPUSubType] = nullptr;
    }
    return 0;
}
}

namespace NRadEngine {
void CArchiveLoader::CompleteArchiveLoadTask(CTaskKernel&, const STask& task) { auto context = static_cast<SArchiveLoadContext*>(task.mem); if (OutputError(CompleteArchiveLoad(*context), (NWriteLog::ELogLevel)8)) ++context->errorcount; }
}

namespace NRadEngine {
int CArchiveLoader::SendCallbacks(CArchiveResource *resource, unsigned int load)
{
    if (resource->loadcbsent == load)
        return 0;
    resource->loadcbsent = load;
    CArchiveSelect as_(&resource->Archive());
    CGlobal<CArchiveCallbackRegistry> registry(0);
    if (!CGlobal<CArchiveCallbackRegistry>::Instance())
        return 0;
    const CMap<CArchiveKey, unsigned __int64> &archivecontents = resource->ArchiveContents();
    const unsigned __int64 archivecontentscount = archivecontents.Used();
    CTable<CSymbol64> assetnames;
    assetnames.Setup(CMemParmsT<unsigned __int64>(archivecontentscount, 0, CThreadData<CStackAllocator, 0>::Instance()));
    for (unsigned __int64 i = 0, count = registry->NumCallbacks(); i < count; ++i) {
        assetnames.RemoveAll();
        CSymbol64 currenttype = registry->AssetType(i);
        SArchiveCb callbacks = registry->Callback(i);
        int (*callback)(const CTable<CSymbol64> &, CSymbol64, void *) = load ? callbacks.load : callbacks.unload;
        if (!callback)
            continue;
        CArchiveKey startkey(kEmptySymbol, kEmptySymbol);
        startkey.category = currenttype;
        startkey.name = CSymbol64((__int64)0);
        unsigned __int64 startidx;
        archivecontents.FindKey(startkey, startidx);
        while (startidx > 0 && archivecontents.GetKeyID(startidx - 1).category == currenttype)
            --startidx;
        while (startidx < archivecontentscount) {
            const CArchiveKey &key = archivecontents.GetKeyID(startidx++);
            if (key.category != currenttype)
                break;
            assetnames.Grow(key.name);
        }
        if (assetnames.Used() > 0)
            RAD_RETURN_ON_ERROR(callback(assetnames, resource->Name(), callbacks.cookie));
    }
    return 0;
}
}

namespace NRadEngine {
static int IssueIORequests(CSymbol64 resourcename, const CSymbol64 *assettypes, SArchiveLoadContext *context)
{
    RAD_ASSERT(CGlobal<CStreamingIOProcessor>::Valid());
    CStreamingIOProcessor *ioprocessor = CGlobal<CStreamingIOProcessor>::Instance();
    RAD_ASSERT(assettypes[ePrimarySubType] != kEmptySymbol);
    CGlobal<CResourceLoader> loader(0);
    for (unsigned __int64 i = 0; i < kNumAssetSubTypes; ++i) {
        if (assettypes[i] == kEmptySymbol)
            continue;
        CFixedStringT<512> filepath;
        RAD_RETURN_ON_ERROR(loader->GetPathForResource(assettypes[i], resourcename, filepath));
        unsigned __int64 version = 0;
        CGlobal<CFileTypes> filetypes(0);
        filetypes->GetVersion(assettypes[i], version);
        SFileRequestData filedata(filepath, -1, 0, 0, 0);
        filedata.subtype = (unsigned int)i;
        filedata.name = resourcename;
        filedata.type = assettypes[i];
        filedata.version = version;
        RAD_ASSERT(context->assetallocators[i] != 0);
        SStreamingRequestData streamdata(context, i, context->assetallocators[i], nullptr, 0, 16, 0);
        streamdata.alignment = 2048;
        streamdata.suppressbreakonerr = !CEnvData<CErrorDb, 0>::Instance_().BreakOnError();
#ifdef LEQ_ANDROID
        if (i == ePrimarySubType) {
            streamdata.alignment = ::NLeq::kPackageAlignment;
            if (const size_t size = ::NLeq::PackageReady(filepath.Ascii())) {  // unpacked before: no read, both callbacks at once
                void *memory = context->assetallocators[i]->AllocAligned(::NLeq::kPackageAlignment, size);
                if (memory && ::NLeq::PackageMap(filepath.Ascii(), memory, size)) {
                    streamdata.resultaddr = (char *)memory;
                    streamdata.resultdatasize = size;
                    streamdata.status = 2;
                    CArchiveLoader::AsyncCallback(streamdata);
                    CArchiveLoader::SyncCallback(streamdata);
                    continue;
                }
                if (memory)
                    context->assetallocators[i]->FreeAligned(memory);
            } else {
                ::NLeq::PackageExpect(context, filepath.Ascii());
            }
        }
#endif
        RAD_RETURN_ON_ERROR(ioprocessor->ReadFileAsync(eStreamingArchive, filedata, streamdata, CArchiveLoader::SyncCallback, CArchiveLoader::AsyncCallback));
    }
    return 0;
}
}

namespace NRadEngine {
static void DeleteArchiveLoadContext(SArchiveLoadContext *context)
{
    for (unsigned __int64 i = 0; i < kNumAssetSubTypes; ++i) {
        if (context->resourcemem[i]) {
            CMemory::SetProtection(context->resourcemem[i], context->resourcesizes[i], context->memoryprotfree[i]);
            if (i == eGPUSubType)
                CGRawInterface::DeferredGpuFree(*context->assetallocators[eGPUSubType], context->resourcemem[eGPUSubType]);
            else {
#ifdef LEQ_ANDROID
                ::NLeq::PackageRelease(context->resourcemem[i]);
#endif
                context->assetallocators[i]->FreeAligned(context->resourcemem[i]);
            }
        }
    }
    CAllocator &alloc = *context->resourceallocator;
    RAD_DELETE_IN_(alloc, context);
}
}

namespace NRadEngine {

static SArchiveLoadContext *CreateArchiveLoadContext(CSymbol64 name, __int64 filecount, CAllocator *resourceallocator, CAllocator *primaryallocator)
{
    RAD_ASSERT(resourceallocator != 0);
    SArchiveLoadContext *context = RAD_NEW_IN_(*resourceallocator, SArchiveLoadContext)();
    context->name = name;
    context->pendingfilecount = filecount;
    context->loadrefcount = 1;
    context->loader = CGlobal<CArchiveLoader>::Instance();
    context->assetallocators[ePrimarySubType] = primaryallocator;
    context->assetallocators[eGPUSubType] = &CMemoryContext::GpuPaged();
    context->memoryprotalloc[ePrimarySubType] = 3;
    context->memoryprotfree[ePrimarySubType] = 3;
    context->memoryprotalloc[eGPUSubType] = 0xe;
    context->memoryprotfree[eGPUSubType] = 0xe;
    context->resourceallocator = resourceallocator;
    return context;
}
}

namespace NRadEngine {
void CArchiveLoader::ArchiveUnloadTask(CTaskKernel &kernel, const STask &task)
{
    RAD_ASSERT(task.size == sizeof(SArchiveLoadContext));
    SArchiveLoadContext *context = static_cast<SArchiveLoadContext *>(task.mem);
    CArchiveResource &resource = *context->archive;
    OutputError(UnloadAllResources(resource.Archive()), (NWriteLog::ELogLevel)8);
    CArchiveLoader *loader = context->loader;
    CAllocator *allocator = context->resourceallocator;
    DeleteArchiveLoadContext(context);
    if (&resource.Archive() == CThreadSelect<CArchive, 1>::Instance()) {
        do { NWriteLog::WriteLog((NWriteLog::ELogLevel)4, 0, "Destroying the currently selected archive. Clearing currently selected."); } while (0);
        CThreadSelect<CArchive, 1>::SelectInstance(nullptr);
    }
    {
        CAllocatorSelect _select(allocator);
        CResourceTable::DestroyResource(resource);
    }
    loader->DecrementAsyncUnloadCount();
}
}

namespace NRadEngine {
void CArchiveLoader::AsyncCallback(SStreamingRequestData &requestdata) {
    if (requestdata.status == 2) {
        SArchiveLoadContext *__restrict context = (SArchiveLoadContext *)requestdata.userdata;
        unsigned __int64 subtype = requestdata.userindex;
        context->resourcemem[subtype] = requestdata.resultaddr;
        context->resourcesizes[subtype] = requestdata.resultdatasize;
#ifdef LEQ_ANDROID
        if (subtype == ePrimarySubType)
            ::NLeq::PackageKeep(context, requestdata.resultaddr, requestdata.resultdatasize);
#endif
    }
}
}

namespace NRadEngine {
void CArchiveLoader::SyncCallback(SStreamingRequestData &requestdata)
{
    SArchiveLoadContext *__restrict context = (SArchiveLoadContext *__restrict)requestdata.userdata;
    __int64 pendingfilecount = CSysThread::AtomicDecrementVariable64(&context->pendingfilecount);
    if (requestdata.status != 2) {
        ++context->errorcount;
    } else if (pendingfilecount == 1) {
        CAllocatorSelect s_(context->resourceallocator);
        CPair<CSymbol64, CSymbol64> id(CArchiveResource::Identity_(), context->name);
        CResource *resource = CResourceTable::CreateResource(id, context->resourcemem, context->resourcesizes, nullptr, nullptr);
        if (!resource) {
            ++context->errorcount;
        } else {
            resource->SetResourceTable(nullptr);
            context->archive = static_cast<CArchiveResource *>(resource);
        }
    }
}
}

namespace NRadEngine {

unsigned int CArchiveLoader::ArchiveLoaded(CSymbol64 name, CArchiveResource **archive)
{
    unsigned __int64 index;
    if (archives.FindKey(name, index))
        return ArchiveLoadedByIndex(index, archive);
    return 0;
}
}

namespace NRadEngine {
inline unsigned int CArchiveLoader::ArchiveLoadedByIndex(unsigned __int64 index, CArchiveResource **archive)
{
    SArchiveLoadContext *context = archives.GetValue(index);
    CArchiveResource *resource = context->archive;
    if (!resource)
        return 0;
    CTable<CArchiveResource *> &parents = resource->Archive().Parents();
    for (unsigned __int64 i = 0; i < parents.Used(); ++i) {
        if (!parents[i])
            return 0;
    }
    if (resource->archive.LanguageArchiveName(currentlanguage) != kEmptySymbol && !resource->archive.languagearchive)
        return 0;
    *archive = resource;
    return 1;
}
}

namespace NRadEngine {
CArchiveLoader::CArchiveLoader() : archives(CMemParmsT<unsigned __int64>(0, 32, &CMemoryContext::Current())) , pendingarchiveloads(0) , currentlanguage(0) , asyncunloadcount(0) , primaryallocator(0) {
    primaryallocator = &CMemoryContext::SystemPaged();
}
}

namespace NRadEngine {
CArchiveLoader::~CArchiveLoader()
{
    primaryallocator = 0;
}
}

namespace NRadEngine {
int CArchiveLoader::LoadArchive(CSymbol64 name, CAllocator *allocator, CArchiveResource **archive)
{
    if (ArchiveLoaded(name, archive)) {
        (*archive)->AddReference();
        return 0;
    }
    SArchiveLoadContext *context = nullptr;
    unsigned __int64 index;
    if (archives.FindKey(name, index)) {
        context = archives.GetValue(index);
        CSysThread::AtomicIncrementVariable64(&context->loadrefcount);
    } else {
        CSymbol64 assettypes[kNumAssetSubTypes];
        RAD_RETURN_ON_ERROR(CResourceLoader::AssetTypes<CArchiveResource>(assettypes));
        if (!CGS::Initialized())
            assettypes[eGPUSubType] = kEmptySymbol;
        unsigned __int64 filecount = 0;
        for (unsigned __int64 i = 0; i < kNumAssetSubTypes; ++i) {
            if (assettypes[i] != kEmptySymbol)
                ++filecount;
        }
        context = CreateArchiveLoadContext(name, filecount, allocator, primaryallocator);
        archives.AddKeySorted(name, context);
        RAD_RETURN_ON_ERROR(IssueIORequests(name, assettypes, context));
        ++pendingarchiveloads;
    }
    *archive = nullptr;
    CStreamingIOProcessor *ioprocessor = CGlobal<CStreamingIOProcessor>::Instance();
    while (!*archive) {
        CGS::GpuYield();
        ioprocessor->Update();
        RAD_RETURN_ON_ERROR(AsyncLoadComplete(name, archive));
    }
    return 0;
}
}

namespace NRadEngine {
int CArchiveLoader::LoadArchiveAsync(CSymbol64 name, CAllocator *allocator)
{
    CArchiveResource *resource;
    if (ArchiveLoaded(name, &resource)) {
        resource->AddReference();
        return 0;
    }
    SArchiveLoadContext *context = nullptr;
    unsigned __int64 index;
    if (archives.FindKey(name, index)) {
        context = archives.GetValue(index);
        CSysThread::AtomicIncrementVariable64(&context->loadrefcount);
        return 0;
    }
    CSymbol64 assettypes[kNumAssetSubTypes];
    RAD_RETURN_ON_ERROR(CResourceLoader::AssetTypes<CArchiveResource>(assettypes));
    if (!CGS::Initialized())
        assettypes[eGPUSubType] = kEmptySymbol;
    unsigned __int64 filecount = 0;
    for (unsigned __int64 i = 0; i < kNumAssetSubTypes; ++i) {
        if (assettypes[i] != kEmptySymbol)
            ++filecount;
    }
    context = CreateArchiveLoadContext(name, filecount, allocator, primaryallocator);
    archives.AddKeySorted(name, context);
    RAD_RETURN_ON_ERROR(IssueIORequests(name, assettypes, context));
    ++pendingarchiveloads;
    return 0;
}
}

namespace NRadEngine {
int CArchiveLoader::AsyncLoadComplete(CSymbol64 name, CArchiveResource **archive)
{
    *archive = nullptr;
    unsigned __int64 index;
    if (archives.FindKey(name, index)) {
        SArchiveLoadContext *context = archives.GetValue(index);
        if (context->errorcount > 0 && context->pendingfilecount == 0) {
            DeleteArchiveLoadContext(context);
            archives.RemoveKeyAt(name, index);
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/archive/carchiveloader.cpp", 1136, RAD_SYM("RAD:DATA ERROR"), "Error occured while streaming archive %s", name.String());
        }
        if (context->archive) {
            CArchive &loaded = context->archive->Archive();
            CTable<CArchiveResource *> &parents = loaded.Parents();
            const CArchiveHeaderData &header = loaded.Data(ePrimarySubType);
            for (unsigned __int64 i = 0; i < parents.Used(); ++i) {
                if (!parents[i]) {
                    RAD_RETURN_ON_ERROR(AsyncLoadComplete(header.parents[i], &parents[i]));
                    if (!parents[i])
                        return 0;
                }
            }
            CSymbol64 langarchname = loaded.LanguageArchiveName(currentlanguage);
            if (langarchname != kEmptySymbol && !loaded.languagearchive) {
                RAD_RETURN_ON_ERROR(AsyncLoadComplete(langarchname, &loaded.languagearchive));
                if (!loaded.languagearchive)
                    return 0;
            }
            CGlobal<CTaskScheduler> scheduler(0);
            if (context->completiontask) {
                if (!scheduler->IsGroupFinished(context->completiontask))
                    return 0;
                scheduler->RemoveGroup(context->completiontask);
                context->completiontask = nullptr;
                if (context->errorcount > 0)
                    return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/archive/carchiveloader.cpp", 1172, RAD_SYM("RAD:DATA ERROR"), "Error occurred while completing archive load for %s", name.String());
            } else if (CSysThread::AtomicUpdateVariable64(&context->loadcompleted, 0, 1)) {
                if (CGlobal<CTaskScheduler>::Instance()) {
                    context->completiontask = scheduler->AddGroup();
                    scheduler->AddTask(CompleteArchiveLoadTask, context, sizeof(*context), context->completiontask, nullptr, (unsigned int)-1, LEQ_NOT_GAME_THREAD(scheduler),
                                       eTaskPriorityNormal, "CArchiveLoader::CompleteArchiveLoad", 0x800000ff);
                    return 0;
                } else {
                    int err = CompleteArchiveLoad(*context);
                    if (OutputError(err, (NWriteLog::ELogLevel)8)) {
                        ++context->errorcount;
                        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/archive/carchiveloader.cpp", 1190, RAD_SYM("RAD:DATA ERROR"), "Error occured while streaming archive %s", name.String());
                    }
                }
            }
        } else {
            return 0;
        }
        {
            CAllocatorSelect s_(context->resourceallocator);
            RAD_RETURN_ON_ERROR(SendCallbacks(context->archive, 1));
            for (unsigned __int64 i = 0; i < kNumAssetSubTypes; ++i) {
                RAD_ASSERT(context->memoryprotalloc[i] != 0);
                CMemory::SetProtection(context->resourcemem[i], context->resourcesizes[i], context->memoryprotalloc[i]);
            }
        }
        for (__int64 i = 0; i < context->loadrefcount; ++i)
            context->archive->AddReference();
        context->loadrefcount = 0;
        --pendingarchiveloads;
        *archive = context->archive;
        return 0;
    }
    return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/archive/carchiveloader.cpp", 1243, RAD_SYM("RAD:CODE ERROR"), "Attempting to get archive %s that has not yet issued a load request.", name.String());
}
}

namespace NRadEngine {
int CArchiveLoader::UnloadArchive(CArchiveResource &resource, unsigned int async)
{
    __int64 refcount = resource.RemoveReference();
    if (refcount > 0)
        return 0;
    unsigned __int64 index;
    archives.FindKey(resource.Name(), index);
    SArchiveLoadContext *context = archives.GetValue(index);
    RAD_ASSERT(context->archive == &resource);
    RAD_RETURN_ON_ERROR(SendCallbacks(&resource, 0));
    CGlobal<CEventReg> eventreg(0);
    if (CGlobal<CEventReg>::Valid()) {
        CArchiveUnloadingEventData archiveunloading;
        archiveunloading.archivename = resource.Name();
        eventreg->SendEvent(archiveunloading);
    }
    CGlobal<CTaskScheduler> scheduler(0);
    if (CGlobal<CTaskScheduler>::Instance() && async) {
        archives.RemoveKeyAt(resource.Name(), index);
        CSysThread::AtomicIncrementVariable32(&asyncunloadcount);
        scheduler->AddTask(ArchiveUnloadTask, context, sizeof(*context), nullptr, nullptr, (unsigned int)-1, LEQ_NOT_GAME_THREAD(scheduler), eTaskPriorityNormal,
                                            "CArchiveLoader::ArchiveUnload", 0x800000ff);
        return 0;
    }
    RAD_RETURN_ON_ERROR(UnloadAllResources(resource.Archive()));
    CAllocator *allocator = context->resourceallocator;
    DeleteArchiveLoadContext(context);
    archives.RemoveKeyAt(resource.Name(), index);
    if (&resource.Archive() == CThreadSelect<CArchive, 1>::Instance()) {
        do { NWriteLog::WriteLog((NWriteLog::ELogLevel)4, 0, "Destroying the currently selected archive. Clearing currently selected."); } while (0);
        CThreadSelect<CArchive, 1>::SelectInstance(nullptr);
    }
    {
        CAllocatorSelect _select(allocator);
        CResourceTable::DestroyResource(resource);
    }
    return 0;
}
}

namespace NRadEngine {
int CArchiveLoader::SetCurrentLanguage(unsigned int languageid)
{
    if (languageid == currentlanguage)
        return 0;
    for (unsigned __int64 i = 0; i < archives.Used(); ++i) {
        CArchive *archive = &archives.GetValue(i)->archive->Archive();
        CSymbol64 languagearchive = archive->LanguageArchiveName(currentlanguage);
        CAllocator *originalmemspace = nullptr;
        if (languagearchive != kEmptySymbol) {
            originalmemspace = &archive->languagearchive->Allocator();
            CAllocatorSelect s_(originalmemspace);
            int err = UnloadArchive(*archive->languagearchive, 0);
            if (OutputError(err, (NWriteLog::ELogLevel)8))
                return 0;
        }
        CSymbol64 newlanguagearchive = archive->LanguageArchiveName(languageid);
        if (newlanguagearchive != kEmptySymbol) {
            if (!originalmemspace)
                originalmemspace = archive->memspace;
            int err = LoadArchive(newlanguagearchive, originalmemspace, &archive->languagearchive);
            if (OutputError(err, (NWriteLog::ELogLevel)8))
                return 0;
        } else {
            archive->languagearchive = nullptr;
        }
    }
    currentlanguage = languageid;
    return 0;
}
}

namespace NRadEngine {
CArchive *CArchiveLoader::ArchiveByIndex(unsigned __int64 idx)
{
    SArchiveLoadContext *context = archives.GetValue(idx);
    if (context && context->archive)
        return &context->archive->Archive();
    return 0;
}
}
