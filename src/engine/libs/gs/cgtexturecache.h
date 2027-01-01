#pragma once

#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmap.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgtexture.h"
#include "engine/libs/gs/cgtextureresource.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/threading/clockfreepool.h"
#include "engine/libs/threading/cspinlockptr.h"
#include <stddef.h>
namespace NRadEngine { class CGTextureStreamingData; }
namespace NRadEngine { struct SStreamingSystemTexture; }
namespace NRadEngine { struct SStreamingSample; }
namespace NRadEngine { class CGTextureResource; }
namespace NRadEngine { struct SUniqueTextureKey; }
namespace NRadEngine { struct STextureStreamingSystemData; }
namespace NRadEngine { struct SStreamingTextureMapInfo; }
namespace NRadEngine { struct SGlobalTextureRequirement; }
namespace NRadEngine { class CGSComputeContext; }
namespace NRadEngine { struct SStreamingTextureData; }
namespace NRadEngine { template <class T0, __int64 N1> class CFixedLockFreePool; }
namespace NRadEngine { class CTaskKernel; }
namespace NRadEngine { struct STask; }
namespace NRadEngine { struct SFileRequestData; }
namespace NRadEngine { class CGTextureStreamingResource; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine {
struct SStreamingSystemTexture {
public:
    ::NRadEngine::CGTexture texture;
    unsigned __int64 slot = 0xffffffffffffffff;
};
}
static_assert(sizeof(::NRadEngine::SStreamingSystemTexture) == 32, "sizeof NRadEngine::SStreamingSystemTexture");
static_assert(offsetof(::NRadEngine::SStreamingSystemTexture, texture) == 0, "offsetof NRadEngine::SStreamingSystemTexture::texture");
static_assert(offsetof(::NRadEngine::SStreamingSystemTexture, slot) == 24, "offsetof NRadEngine::SStreamingSystemTexture::slot");
namespace NRadEngine {
struct SStreamingSample {
public:
    ::NRadEngine::CSphere boundingsphere;
    ::NRadEngine::C3Vector position;
    float objpreloaddist = 0.0f;
};
}
static_assert(sizeof(::NRadEngine::SStreamingSample) == 32, "sizeof NRadEngine::SStreamingSample");
static_assert(offsetof(::NRadEngine::SStreamingSample, boundingsphere) == 0, "offsetof NRadEngine::SStreamingSample::boundingsphere");
static_assert(offsetof(::NRadEngine::SStreamingSample, position) == 16, "offsetof NRadEngine::SStreamingSample::position");
static_assert(offsetof(::NRadEngine::SStreamingSample, objpreloaddist) == 28, "offsetof NRadEngine::SStreamingSample::objpreloaddist");
namespace NRadEngine {
struct STextureStreamingSystemData {
public:
    const ::NRadEngine::CGTextureStreamingData * tsdata = nullptr;
    ::NRadEngine::CSimpleTable<::NRadEngine::SStreamingSystemTexture> textures;
    ::NRadEngine::CSimpleTable<::NRadEngine::SStreamingSample> samples;
    unsigned int active = 0;
    unsigned int priority = 0;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(tsdata);
        RAD_INSPECT(textures);
        RAD_INSPECT(samples);
        RAD_INSPECT(active);
        RAD_INSPECT(priority);
        return 0;
    }
};
}
static_assert(sizeof(::NRadEngine::STextureStreamingSystemData) == 80, "sizeof NRadEngine::STextureStreamingSystemData");
static_assert(offsetof(::NRadEngine::STextureStreamingSystemData, tsdata) == 0, "offsetof NRadEngine::STextureStreamingSystemData::tsdata");
static_assert(offsetof(::NRadEngine::STextureStreamingSystemData, textures) == 8, "offsetof NRadEngine::STextureStreamingSystemData::textures");
static_assert(offsetof(::NRadEngine::STextureStreamingSystemData, samples) == 40, "offsetof NRadEngine::STextureStreamingSystemData::samples");
static_assert(offsetof(::NRadEngine::STextureStreamingSystemData, active) == 72, "offsetof NRadEngine::STextureStreamingSystemData::active");
static_assert(offsetof(::NRadEngine::STextureStreamingSystemData, priority) == 76, "offsetof NRadEngine::STextureStreamingSystemData::priority");
namespace NRadEngine {
struct SGlobalTextureRequirement {
public:
    ::NRadEngine::CGTextureResource *resource = nullptr;
    __int64 packedidx = 0;
};
}
static_assert(sizeof(::NRadEngine::SGlobalTextureRequirement) == 16, "sizeof NRadEngine::SGlobalTextureRequirement");
static_assert(offsetof(::NRadEngine::SGlobalTextureRequirement, resource) == 0, "offsetof NRadEngine::SGlobalTextureRequirement::resource");
static_assert(offsetof(::NRadEngine::SGlobalTextureRequirement, packedidx) == 8, "offsetof NRadEngine::SGlobalTextureRequirement::packedidx");
namespace NRadEngine {
struct SUniqueTextureKey {
public:
    ::NRadEngine::CGTextureResource * resource;
    unsigned __int64 assetid;
    unsigned int operator>(const ::NRadEngine::SUniqueTextureKey &) const;
    unsigned int operator<(const ::NRadEngine::SUniqueTextureKey &) const;
};
}
static_assert(sizeof(::NRadEngine::SUniqueTextureKey) == 16, "sizeof NRadEngine::SUniqueTextureKey");
static_assert(offsetof(::NRadEngine::SUniqueTextureKey, resource) == 0, "offsetof NRadEngine::SUniqueTextureKey::resource");
static_assert(offsetof(::NRadEngine::SUniqueTextureKey, assetid) == 8, "offsetof NRadEngine::SUniqueTextureKey::assetid");
namespace NRadEngine {
struct SStreamingTextureMapInfo {
public:
    unsigned int refcount;
    unsigned int slot;
};
}
static_assert(sizeof(::NRadEngine::SStreamingTextureMapInfo) == 8, "sizeof NRadEngine::SStreamingTextureMapInfo");
static_assert(offsetof(::NRadEngine::SStreamingTextureMapInfo, refcount) == 0, "offsetof NRadEngine::SStreamingTextureMapInfo::refcount");
static_assert(offsetof(::NRadEngine::SStreamingTextureMapInfo, slot) == 4, "offsetof NRadEngine::SStreamingTextureMapInfo::slot");
namespace NRadEngine {
struct SStreamingTextureData {
public:
    ::NRadEngine::CGTextureResource * resource;
    ::NRadEngine::SDeviceTextureReplaceDesc replacedesc;
    RAD_LONG streamingmipcount;
    ::NRadEngine::SPad<4> padding;
    __int64 file;
    volatile unsigned __int64 * dmalabel;
};
}
static_assert(sizeof(::NRadEngine::SStreamingTextureData) == 224, "sizeof NRadEngine::SStreamingTextureData");
static_assert(offsetof(::NRadEngine::SStreamingTextureData, resource) == 0, "offsetof NRadEngine::SStreamingTextureData::resource");
static_assert(offsetof(::NRadEngine::SStreamingTextureData, replacedesc) == 8, "offsetof NRadEngine::SStreamingTextureData::replacedesc");
static_assert(offsetof(::NRadEngine::SStreamingTextureData, streamingmipcount) == 200, "offsetof NRadEngine::SStreamingTextureData::streamingmipcount");
static_assert(offsetof(::NRadEngine::SStreamingTextureData, padding) == 204, "offsetof NRadEngine::SStreamingTextureData::padding");
static_assert(offsetof(::NRadEngine::SStreamingTextureData, file) == 208, "offsetof NRadEngine::SStreamingTextureData::file");
static_assert(offsetof(::NRadEngine::SStreamingTextureData, dmalabel) == 216, "offsetof NRadEngine::SStreamingTextureData::dmalabel");
namespace NRadEngine {
class CGTextureCache {
protected:
    static unsigned int texturestreamingenabled;
    static unsigned int texturestreamingcritical;
public:
    ::NRadEngine::CCompactPool<::NRadEngine::STextureStreamingSystemData,unsigned __int64> levelsystems;
    ::NRadEngine::CCompactPool<::NRadEngine::STextureStreamingSystemData,unsigned __int64> objectsystems;
    unsigned int currlvloffset = 0;
    unsigned int currobjoffset = 0;
    ::NRadEngine::CMap<::NRadEngine::SUniqueTextureKey,::NRadEngine::SStreamingTextureMapInfo> texturestreamingmap;
    ::NRadEngine::CTable<unsigned int> texslotfreelist;
    unsigned __int64 numtextureslots = 0;
    ::NRadEngine::CTable<::NRadEngine::SGlobalTextureRequirement> frametexrequirements;
    ::NRadEngine::TTaskGroup calcmipgroup;
    void *labelmem = nullptr;
    unsigned int blockuntilstable = 0;
    unsigned int processing = 0;
    unsigned int requestpaused = 0;
    ::NRadEngine::CFlagsT<unsigned int,1> pausedflags;
    ::NRadEngine::CGSComputeContext *computecontext = nullptr;
    unsigned int pendingcount = 0;
    unsigned int maxblocktimems = 0xffffffff;
    unsigned __int64 lastmemfailtime = 0;
    unsigned int maxmiplevel = 0xffffffff;
    unsigned int maxhiprioritymiplevel = 0xffffffff;
    unsigned int evictallmips = 0;
    unsigned int padding = 0;
    unsigned __int64 textureheapcapacity = 0xffffffffffffffff;
    ::NRadEngine::CSpinLockPtr maplock{(void *)0};
protected:
    static void CalcLevelMipRequirementsTask(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
    static void CalcObjectMipRequirementsTask(::NRadEngine::CTaskKernel &, const ::NRadEngine::STask &);
    void ForceEvictTexture(::NRadEngine::CGTextureResource *, unsigned __int64, ::NRadEngine::CGSComputeContext &);
    void CompletePendingStreamingRequests();
    void KickOffAsyncProcessing();
    void WaitForAsyncProcessing();
    void UpdateTextureSizes();
    int EvictTextureMipmaps(const ::NRadEngine::SGlobalTextureRequirement &);
    int RequestNewMipmaps(const ::NRadEngine::SGlobalTextureRequirement &);
    int IssueIORequest(::NRadEngine::SStreamingTextureData *, ::NRadEngine::SFileRequestData &, unsigned __int64, unsigned __int64, char *);
    unsigned int ProcessPauseRequest();
public:
    static ::NRadEngine::CTable<::NRadEngine::SStreamingTextureData *> * completelist;
    static ::NRadEngine::CFixedLockFreePool<::NRadEngine::SStreamingTextureData,64> requestpool;
    static unsigned __int64 streamedtexturememoryusage;
    static unsigned int TextureStreamingEnabled();
    static unsigned int TextureStreamingCritical();
    static void EnableTextureStreaming(unsigned int, unsigned int);
    int Initialize();
    void Shutdown();
    ::NRadEngine::CGSComputeContext * ComputeContext();
    int RegisterStreamingSystem(const ::NRadEngine::CGTextureStreamingResource *, unsigned __int64, unsigned int &);
    int UnregisterStreamingSystem(unsigned int, unsigned int);
    void ProcessTextureStreaming();
    void AddSamplePosition(unsigned int, unsigned int, const ::NRadEngine::C3Vector &, const ::NRadEngine::CSphere &, float);
    void ResetSamplePositions(unsigned int, unsigned int);
    void SyncAllStreamingRequests();
    void BlockUntilStable(unsigned __int64);
    unsigned int PendingTextureCount();
    void PauseStreaming(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CGTextureCache) == 512, "sizeof NRadEngine::CGTextureCache");
static_assert(offsetof(::NRadEngine::CGTextureCache, levelsystems) == 0, "offsetof NRadEngine::CGTextureCache::levelsystems");
static_assert(offsetof(::NRadEngine::CGTextureCache, objectsystems) == 112, "offsetof NRadEngine::CGTextureCache::objectsystems");
static_assert(offsetof(::NRadEngine::CGTextureCache, currlvloffset) == 224, "offsetof NRadEngine::CGTextureCache::currlvloffset");
static_assert(offsetof(::NRadEngine::CGTextureCache, currobjoffset) == 228, "offsetof NRadEngine::CGTextureCache::currobjoffset");
static_assert(offsetof(::NRadEngine::CGTextureCache, texturestreamingmap) == 232, "offsetof NRadEngine::CGTextureCache::texturestreamingmap");
static_assert(offsetof(::NRadEngine::CGTextureCache, texslotfreelist) == 296, "offsetof NRadEngine::CGTextureCache::texslotfreelist");
static_assert(offsetof(::NRadEngine::CGTextureCache, numtextureslots) == 352, "offsetof NRadEngine::CGTextureCache::numtextureslots");
static_assert(offsetof(::NRadEngine::CGTextureCache, frametexrequirements) == 360, "offsetof NRadEngine::CGTextureCache::frametexrequirements");
static_assert(offsetof(::NRadEngine::CGTextureCache, calcmipgroup) == 416, "offsetof NRadEngine::CGTextureCache::calcmipgroup");
static_assert(offsetof(::NRadEngine::CGTextureCache, labelmem) == 424, "offsetof NRadEngine::CGTextureCache::labelmem");
static_assert(offsetof(::NRadEngine::CGTextureCache, blockuntilstable) == 432, "offsetof NRadEngine::CGTextureCache::blockuntilstable");
static_assert(offsetof(::NRadEngine::CGTextureCache, processing) == 436, "offsetof NRadEngine::CGTextureCache::processing");
static_assert(offsetof(::NRadEngine::CGTextureCache, requestpaused) == 440, "offsetof NRadEngine::CGTextureCache::requestpaused");
static_assert(offsetof(::NRadEngine::CGTextureCache, pausedflags) == 444, "offsetof NRadEngine::CGTextureCache::pausedflags");
static_assert(offsetof(::NRadEngine::CGTextureCache, computecontext) == 448, "offsetof NRadEngine::CGTextureCache::computecontext");
static_assert(offsetof(::NRadEngine::CGTextureCache, pendingcount) == 456, "offsetof NRadEngine::CGTextureCache::pendingcount");
static_assert(offsetof(::NRadEngine::CGTextureCache, maxblocktimems) == 460, "offsetof NRadEngine::CGTextureCache::maxblocktimems");
static_assert(offsetof(::NRadEngine::CGTextureCache, lastmemfailtime) == 464, "offsetof NRadEngine::CGTextureCache::lastmemfailtime");
static_assert(offsetof(::NRadEngine::CGTextureCache, maxmiplevel) == 472, "offsetof NRadEngine::CGTextureCache::maxmiplevel");
static_assert(offsetof(::NRadEngine::CGTextureCache, maxhiprioritymiplevel) == 476, "offsetof NRadEngine::CGTextureCache::maxhiprioritymiplevel");
static_assert(offsetof(::NRadEngine::CGTextureCache, evictallmips) == 480, "offsetof NRadEngine::CGTextureCache::evictallmips");
static_assert(offsetof(::NRadEngine::CGTextureCache, padding) == 484, "offsetof NRadEngine::CGTextureCache::padding");
static_assert(offsetof(::NRadEngine::CGTextureCache, textureheapcapacity) == 488, "offsetof NRadEngine::CGTextureCache::textureheapcapacity");
static_assert(offsetof(::NRadEngine::CGTextureCache, maplock) == 496, "offsetof NRadEngine::CGTextureCache::maplock");

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline unsigned int SUniqueTextureKey::operator>(const SUniqueTextureKey &k) const {
    if (assetid == k.assetid) {
        if (resource == k.resource)
            return 0;
        return resource > k.resource;
    }
    return assetid > k.assetid;
}
inline unsigned int SUniqueTextureKey::operator<(const SUniqueTextureKey &k) const {
    if (assetid == k.assetid) {
        if (resource == k.resource)
            return 0;
        return resource < k.resource;
    }
    return assetid < k.assetid;
}
}
