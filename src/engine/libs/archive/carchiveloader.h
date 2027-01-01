#pragma once

#include "engine/libs/containers/cmap.h"
#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { class CArchiveResource; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { struct TTaskGroup; }
namespace NRadEngine { class CArchiveLoader; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SArchiveLoadContext; }
namespace NRadEngine { class CTaskKernel; }
namespace NRadEngine { struct STask; }
namespace NRadEngine { class CArchive; }
namespace NRadEngine { struct SStreamingRequestData; }
namespace NRadEngine {
struct SArchiveLoadContext {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CArchiveResource * archive;
    __int64 loadcompleted;
    __int64 loadrefcount;
    __int64 errorcount;
    __int64 pendingfilecount;
    const char * resourcemem[2];
    unsigned __int64 resourcesizes[2];
    unsigned __int64 memoryprotalloc[2];
    unsigned __int64 memoryprotfree[2];
    ::NRadEngine::CAllocator * assetallocators[2];
    ::NRadEngine::CAllocator * resourceallocator;
    ::NRadEngine::TTaskGroup * completiontask;
    ::NRadEngine::CArchiveLoader * loader;
    SArchiveLoadContext();
};
}
static_assert(sizeof(::NRadEngine::SArchiveLoadContext) == 152, "sizeof NRadEngine::SArchiveLoadContext");
static_assert(offsetof(::NRadEngine::SArchiveLoadContext, name) == 0, "offsetof NRadEngine::SArchiveLoadContext::name");
static_assert(offsetof(::NRadEngine::SArchiveLoadContext, archive) == 8, "offsetof NRadEngine::SArchiveLoadContext::archive");
static_assert(offsetof(::NRadEngine::SArchiveLoadContext, loadcompleted) == 16, "offsetof NRadEngine::SArchiveLoadContext::loadcompleted");
static_assert(offsetof(::NRadEngine::SArchiveLoadContext, loadrefcount) == 24, "offsetof NRadEngine::SArchiveLoadContext::loadrefcount");
static_assert(offsetof(::NRadEngine::SArchiveLoadContext, errorcount) == 32, "offsetof NRadEngine::SArchiveLoadContext::errorcount");
static_assert(offsetof(::NRadEngine::SArchiveLoadContext, pendingfilecount) == 40, "offsetof NRadEngine::SArchiveLoadContext::pendingfilecount");
static_assert(offsetof(::NRadEngine::SArchiveLoadContext, resourcemem) == 48, "offsetof NRadEngine::SArchiveLoadContext::resourcemem");
static_assert(offsetof(::NRadEngine::SArchiveLoadContext, resourcesizes) == 64, "offsetof NRadEngine::SArchiveLoadContext::resourcesizes");
static_assert(offsetof(::NRadEngine::SArchiveLoadContext, memoryprotalloc) == 80, "offsetof NRadEngine::SArchiveLoadContext::memoryprotalloc");
static_assert(offsetof(::NRadEngine::SArchiveLoadContext, memoryprotfree) == 96, "offsetof NRadEngine::SArchiveLoadContext::memoryprotfree");
static_assert(offsetof(::NRadEngine::SArchiveLoadContext, assetallocators) == 112, "offsetof NRadEngine::SArchiveLoadContext::assetallocators");
static_assert(offsetof(::NRadEngine::SArchiveLoadContext, resourceallocator) == 128, "offsetof NRadEngine::SArchiveLoadContext::resourceallocator");
static_assert(offsetof(::NRadEngine::SArchiveLoadContext, completiontask) == 136, "offsetof NRadEngine::SArchiveLoadContext::completiontask");
static_assert(offsetof(::NRadEngine::SArchiveLoadContext, loader) == 144, "offsetof NRadEngine::SArchiveLoadContext::loader");
namespace NRadEngine {
class CArchiveLoader {
public:
    ::NRadEngine::CMap<::NRadEngine::CSymbol64,::NRadEngine::SArchiveLoadContext *> archives;
    unsigned __int64 pendingarchiveloads;
    unsigned int currentlanguage;
    RAD_LONG asyncunloadcount;
    ::NRadEngine::CAllocator * primaryallocator;
protected:
    static int CompleteArchiveLoad(::NRadEngine::SArchiveLoadContext &);
    static void CompleteArchiveLoadTask(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
    static void ArchiveUnloadTask(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
    static int SendCallbacks(::NRadEngine::CArchiveResource *, unsigned int);
    static void PatchResourcePointers(::NRadEngine::CArchive &);
    static int LoadAllResources(::NRadEngine::CArchive &);
    static int SetupAllResources(::NRadEngine::CArchive &);
    static int UnloadAllResources(::NRadEngine::CArchive &);
    unsigned int ArchiveLoaded(::NRadEngine::CSymbol64, ::NRadEngine::CArchiveResource * *);
public:
    unsigned int ArchiveLoaded(::NRadEngine::CSymbol64);
protected:
    unsigned int ArchiveLoadedByIndex(unsigned __int64, ::NRadEngine::CArchiveResource * *);
public:
    unsigned int ArchiveLoadedByIndex(unsigned __int64);
    static void AsyncCallback(::NRadEngine::SStreamingRequestData &);
    static void SyncCallback(::NRadEngine::SStreamingRequestData &);
    CArchiveLoader();
    ~CArchiveLoader();
    ::NRadEngine::CArchiveResource * ResolveArchive(::NRadEngine::CSymbol64);
    int LoadArchive(::NRadEngine::CSymbol64, ::NRadEngine::CAllocator *, ::NRadEngine::CArchiveResource * *);
    int LoadArchiveAsync(::NRadEngine::CSymbol64, ::NRadEngine::CAllocator *);
    int AsyncLoadComplete(::NRadEngine::CSymbol64, ::NRadEngine::CArchiveResource * *);
    int UnloadArchive(::NRadEngine::CSymbol64, unsigned int);
    int UnloadArchive(::NRadEngine::CArchiveResource &, unsigned int);
    int ArchiveAvailable(::NRadEngine::CSymbol64, unsigned int &);
    int SetCurrentLanguage(unsigned int);
    unsigned int CurrentLanguage() const;
    unsigned __int64 NumArchives() const;
    ::NRadEngine::CArchive * ArchiveByIndex(unsigned __int64);
    void DecrementAsyncUnloadCount();
    unsigned int AsyncUnloadCount();
};
}
static_assert(sizeof(::NRadEngine::CArchiveLoader) == 88, "sizeof NRadEngine::CArchiveLoader");
static_assert(offsetof(::NRadEngine::CArchiveLoader, archives) == 0, "offsetof NRadEngine::CArchiveLoader::archives");
static_assert(offsetof(::NRadEngine::CArchiveLoader, pendingarchiveloads) == 64, "offsetof NRadEngine::CArchiveLoader::pendingarchiveloads");
static_assert(offsetof(::NRadEngine::CArchiveLoader, currentlanguage) == 72, "offsetof NRadEngine::CArchiveLoader::currentlanguage");
static_assert(offsetof(::NRadEngine::CArchiveLoader, asyncunloadcount) == 76, "offsetof NRadEngine::CArchiveLoader::asyncunloadcount");
static_assert(offsetof(::NRadEngine::CArchiveLoader, primaryallocator) == 80, "offsetof NRadEngine::CArchiveLoader::primaryallocator");

inline unsigned int NRadEngine::CArchiveLoader::ArchiveLoaded(CSymbol64 name) {
    CArchiveResource *resource;
    return ArchiveLoaded(name, &resource);
}

inline void NRadEngine::CArchiveLoader::DecrementAsyncUnloadCount() { CSysThread::AtomicDecrementVariable32(&asyncunloadcount); }

inline unsigned int NRadEngine::CArchiveLoader::AsyncUnloadCount() { return asyncunloadcount; }
inline unsigned int NRadEngine::CArchiveLoader::CurrentLanguage() const { return currentlanguage; }
inline unsigned __int64 NRadEngine::CArchiveLoader::NumArchives() const { return archives.Used(); }
