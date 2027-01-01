#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include <stddef.h>
#include "containers/cflags.h"
#include "containers/cpair.h"
#include "essentials/csymbol64.h"
#include "presence/cpresence.h"
#include "os/thread/csysthread_win_xb1.h"

#include "engine/libs/io/cmemstream.h"
#include <stddef.h>
namespace NRadEngine {
struct SResourceLoadContext {
public:
    ::NRadEngine::CMemStream data[2];
};
}
static_assert(sizeof(::NRadEngine::SResourceLoadContext) == 96, "sizeof NRadEngine::SResourceLoadContext");
static_assert(offsetof(::NRadEngine::SResourceLoadContext, data) == 0, "offsetof NRadEngine::SResourceLoadContext::data");
namespace NRadEngine {

enum EAssetSubType : int { ePrimarySubType = 0, eGPUSubType = 1, kNumAssetSubTypes = 2, kMaxNumAssetSubTypes = 3 };
class CArchive;
class CResourceTable;
class CPresenceInit;
template <class T0, class T1> class CPair;
struct SResourceLoadContext;

class CResource : public CPresence {
public:
    CFlagsT<unsigned int, 1> flags;
    RAD_LONG refcount;
    CSymbol64 name;
    CArchive *archive;
    CResourceTable *resourcetable;
    static CSymbol64 Category_();
    static CSymbol64 Identity_();
    static unsigned int StaticIsA(CSymbol64, CSymbol64);
    virtual unsigned int IsA(CSymbol64, CSymbol64) const;
    static void StaticParentInfo(CSymbol64 &, CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(CSymbol64 &, CSymbol64 &, unsigned __int64) const;
    typedef CPresenceInit TInit;
    static const CPresenceInit &DefaultInit();
    static CSymbol64 ComputeAssetType(CSymbol64, EAssetSubType);
    static void RegisterProxyResourceType(CSymbol64, EAssetSubType, unsigned __int64);
    static void UnregisterProxyResourceType(CSymbol64, EAssetSubType);
    CResource(const CPresenceInit &);
    virtual ~CResource();
    virtual void Reset() = 0;
    virtual int Load(SResourceLoadContext &) = 0;
    virtual void AddDebugTweaks();
    CSymbol64 Name() const;
    const char *NameString() const;
    CPair<CSymbol64, CSymbol64> GetID() const { return CPair<CSymbol64, CSymbol64>(Identity(), name); }
    unsigned int PointersPatched() const;
    unsigned int Streamed() const;
    CArchive *Archive() const;
    CResourceTable *ResourceTable() const { return resourcetable; }
    virtual CSymbol64 AssetType(EAssetSubType) const;
    virtual unsigned __int64 Version() const;
    virtual void SetName(CSymbol64);
    __int64 AddReference();
    __int64 RemoveReference() {
        RAD_ASSERT(prevref > 0);
        __int64 count = CSysThread::AtomicDecrementVariable32(&refcount);
        return count - 1;
    }
    __int64 RefCount() const;
    void SetArchive(CArchive *);
    void SetResourceTable(CResourceTable *);
    void SetPointersPatched(unsigned int);
    static void RegisterAssetType(CSymbol64, CSymbol64, unsigned __int64, EAssetSubType);
};

}
static_assert(sizeof(::NRadEngine::CResource) == 88, "sizeof NRadEngine::CResource");
static_assert(offsetof(::NRadEngine::CResource, resourcetable) == 80, "offsetof NRadEngine::CResource::resourcetable");
namespace NRadEngine {
inline CSymbol64 CResource::Category_() { return RAD_SYM("CResource"); }
}
namespace NRadEngine {
inline __int64 CResource::AddReference() { return CSysThread::AtomicIncrementVariable32(&refcount) + 1; }
}

inline ::NRadEngine::CSymbol64 NRadEngine::CResource::Name() const { return name; }

namespace NRadEngine {
inline CResource::CResource(const CPresenceInit &init)
    : CPresence(init)
    , flags(0)
    , refcount(0)
    , name()
    , archive(nullptr)
    , resourcetable(nullptr)
{
}
}

inline ::NRadEngine::CArchive *NRadEngine::CResource::Archive() const { return archive; }

inline unsigned int NRadEngine::CResource::PointersPatched() const { return flags.True(1); }

inline void NRadEngine::CResource::SetResourceTable(CResourceTable *table) { resourcetable = table; }

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { inline const char *CResource::NameString() const { return name.String(); } }

inline void NRadEngine::CResource::SetArchive(CArchive *archive_) { archive = archive_; }
inline void NRadEngine::CResource::SetPointersPatched(unsigned int on) { flags.SetTo(1, on); }

namespace NRadEngine {
inline void CResource::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { CResource::StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
inline unsigned __int64 CResource::Version() const { return 0; }
inline void CResource::AddDebugTweaks() {}
}

namespace NRadEngine {
inline unsigned int CResource::IsA(CSymbol64 cat, CSymbol64 id) const { return (cat == RAD_SYM("CResource") && id == RAD_SYM("CResource")) || cat == RAD_SYM("CPresence") && id == RAD_SYM("CPresence"); }
inline CSymbol64 CResource::AssetType(EAssetSubType) const { return kEmptySymbol; }
inline void CResource::SetName(CSymbol64 name_) { name = name_; }
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CResource::Identity_() { return RAD_SYM("CResource"); }
inline unsigned int NRadEngine::CResource::StaticIsA(CSymbol64 a0, CSymbol64 a1) { if (a0 == ::NRadEngine::CResource::Category_() && a1 == ::NRadEngine::CResource::Identity_()) return 1; return ::NRadEngine::CPresence::StaticIsA(a0, a1); }
inline void NRadEngine::CResource::StaticParentInfo(CSymbol64 &a0, CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CPresence::Category_(); a1 = ::NRadEngine::CPresence::Identity_(); } else ::NRadEngine::CPresence::StaticParentInfo(a0, a1, a2 - 1); }
