#pragma once
#include "presence/cpresence.h"
#include "containers/ctable.h"
#include "components/scomponentid.h"
#include "containers/ccompactpool.h"
#include "containers/cmap.h"
#include "components/sncacomponentdata.h"
#include "containers/ctablext.h"
#include "error/errormacros.h"
#include "essentials/cmemorycontext.h"
#include "game/cgamesavestream.h"
#include "game/cgamesavestreaminspector.h"
#include "game/cncagamespace.h"
#include "numerics/cirange.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

namespace NRadEngine {
enum EComponentEnableCategory : int { eEnableComponent = 1, eEnableActor = 2, eEnablePoolSlot = 4, eEnableTransfer = 8, eEnableLOD = 16, eEnableActorLOD = 32, eEnableCustom = 128 };
}
namespace NRadEngine {

class CGameSaveStream;
class CComponentSystemInit;
class CComponentSystemMT;
class CArchiveResource;
class CClock;
class C3Vector;
class CTransfQ;
struct SComponentGUID;
class CiRange;
struct TTaskGroup;
class CDeferredMethodMarker;
enum EComponentEnableCategory : int;
template <class T, class K> class CCompactPool;
template <class T> class CCompactPoolBuffer;
template <class T> class CTableXT;

struct SComponentGUID {
    CSymbol64 levelname;
    SComponentID componentid;
    SComponentGUID() : levelname(kEmptySymbol) {}
    SComponentGUID(CSymbol64 l, const SComponentID &c) {
        levelname = l;
        componentid = c;
    }
    unsigned int operator==(const SComponentGUID &) const;
    unsigned int operator!=(const SComponentGUID &) const;
    unsigned int operator>(const SComponentGUID &) const;
};
class CComponentSystemInit : public CPresenceInit {
public:
    CncaGameSpace *gamespace;
    CComponentSystemInit(CSymbol64, CSymbol64);
    virtual ~CComponentSystemInit();
};
static_assert(sizeof(::NRadEngine::CComponentSystemInit) == 32, "sizeof NRadEngine::CComponentSystemInit");

class CComponentSystem : public CPresence {
public:
    template <class CD, __int64 N> struct SDataFactory {
        static CTableXT<typename CD::SProperties> *CreateData();
        static void DestroyData(void *);
        static void *CloneData(void *);
        static int SaveLoadData(void *, CGameSaveStream);
    };
    template <class CD> struct SDataFactory<CD, 1> {
        static CTableXT<typename CD::SBuilt> *CreateData();
        static void DestroyData(void *);
        static void *CloneData(void *);
        static int SaveLoadData(void *, CGameSaveStream);
    };
    template <class CD> struct SDataFactory<CD, 2> {
        static SncaComponentData::SCombinedData<CD> *CreateData();
        static void DestroyData(void *);
        static void *CloneData(void *);
        static int SaveLoadData(void *, CGameSaveStream);
    };
    template <class CS, class CD, __int64 N> struct SDataSetter;
    template <class CS, class CD> struct SDataSetter<CS, CD, 2> {
        SDataSetter(CS *cs, const void *ptr) {
            const char *data = static_cast<const char *>(ptr);
            cs->SetData((const typename CD::SResource *)data);
            cs->SetProperties((const CTableXT<typename CD::SProperties> *)(data + sizeof(typename CD::SResource)));
        }
    };
protected:
    static void DestroyDataStub(void *) {}
    static void *CloneDataStub(void *) { return 0; }
    static __declspec(thread) const CComponentSystem *updatingcs;
public:
    struct STaskedUpdateContext {
        const CComponentSystem *prevupdatingcs = 0;
        const CSymbol64 *compsysaccess = 0;
        TTaskGroup *updategroup = 0;
        unsigned int updateglobal = 0;
        unsigned int runningtaskedupdate = 0;
    };
protected:
    static __declspec(thread) STaskedUpdateContext taskedupdatecontext;
public:
    volatile RAD_LONG taskedupdateidx;
    unsigned int saveall;
    CTable<CiRange> savecomponents;
    unsigned __int64 saveversion;
    CncaGameSpace::MT *gamespace;
    const CComponentSystem *prevupdatingcs;
    const CSymbol64 *compsysaccess;
    TTaskGroup *updategroup;
    unsigned int updateglobal;
    unsigned int disabled;
protected:
    virtual void ResetActorGenerations();
    virtual void SaveLoadEnabledComponents(CGameSaveStream &);
    virtual int SaveLoadInternal(CGameSaveStream &) { return 0; }
    virtual int SaveLoadComponentInternal(CGameSaveStream &, SComponentID);
    void SaveLoadWorldPosition(CGameSaveStream &, C3Vector &);
    virtual void OnComponentEnabled(SCompactPoolHandle);
    virtual void OnComponentDisabled(SCompactPoolHandle);
    virtual void OnComponentRecycled(SCompactPoolHandle);
    virtual void OnEnabledBeforeComponents();
    virtual void OnEnabledAfterComponents();
    virtual void OnDisabledBeforeComponents();
    virtual void OnDisabledAfterComponents();
    void TaskedUpdate(void (CComponentSystem::*)(unsigned int, unsigned int), unsigned int, unsigned int, const char *);
public:
    static CSymbol64 Category_() { return RAD_SYM("ncaComponent"); }
    static CSymbol64 Identity_() { return RAD_SYM("ncaComponent"); }
    static unsigned int StaticIsA(CSymbol64 category, CSymbol64 identity) {
        if (category == Category_() && identity == Identity_())
            return 1;
        return CPresence::StaticIsA(category, identity);
    }
    virtual unsigned int IsA(CSymbol64, CSymbol64) const;

    static void StaticParentInfo(CSymbol64 &, CSymbol64 &, unsigned __int64);
    virtual void ParentInfo(CSymbol64 &, CSymbol64 &, unsigned __int64) const;
    static const CComponentSystemInit &DefaultInit();
    CDeferredMethodQueue &__MethodQueue() { return reinterpret_cast<CncaGameSpace *>(gamespace)->MethodQueue(); }
    CDeferredMethodMarker DeferredMethodMarker() const;
    CComponentSystem();
    CComponentSystem(const CComponentSystemInit &);
    virtual ~CComponentSystem();
    virtual void SetDataOpaque(const void *);
    virtual void *CreateData() const;
    virtual void DestroyData(void *) const;
    virtual void (*GetDestroyDataFunction() const)(void *);
    virtual void *CloneData(void *) const;
    virtual void *(*GetCloneDataFunction() const)(void *);
    virtual int SaveLoadData(void *, CGameSaveStream &) const;
    virtual unsigned int CopyComponentData(void *, SActor, SComponentID) const;
    virtual unsigned int RemoveActorData(void *, SActor) const;
    virtual void FinalizeData(void *) const;
    virtual int Initialize();
    virtual int Finalize();
    virtual int RemoveReferences();
    virtual int Shutdown();
    virtual void OnArchiveUnload(CArchiveResource &);
    virtual void OnGamespaceUnload(CncaGameSpace *);
    virtual void OnGamespaceDisabled(CncaGameSpace *);
    virtual void OnGamespaceEnabled(CncaGameSpace *);
    unsigned __int64 SaveVersion() const { return saveversion; }
    int SaveLoad(CGameSaveStream &);
    virtual int SaveLoadComponent(CGameSaveStream &, SComponentID);
    virtual int PrepareForLoad();
    virtual int FinalizeLoad();
    virtual void RestoreCheckpoint(CSymbol64);
    virtual SCompactPoolHandle Component(SComponentID) const;
    virtual SCompactPoolHandle Component(SActor, CSymbol64) const;
    virtual SCompactPoolHandle AnyComponent(SActor) const;
    virtual SCompactPoolHandle AnyEnabledComponent(SActor) const;
    virtual unsigned int IsComponentValid(SCompactPoolHandle) const;
    virtual SComponentGUID ComponentGUID(SCompactPoolHandle) const;
    virtual SComponentID ComponentID(SCompactPoolHandle) const;
    virtual SActor ComponentOwner(SCompactPoolHandle) const;
    virtual void EnableComponent(SCompactPoolHandle, EComponentEnableCategory);
    virtual void DisableComponent(SCompactPoolHandle, EComponentEnableCategory);
    virtual unsigned int Enabled(SCompactPoolHandle) const;
    virtual unsigned int Enabled(SCompactPoolHandle, EComponentEnableCategory) const;
    virtual void Enable();
    virtual void Disable();
    unsigned int SystemEnabled() const;
    virtual void AllocatePooledComponents(SActor);
    virtual void FreePooledComponents(SActor);
    virtual unsigned int FirstActorComponent(SActor, SComponentID &) const;
    virtual unsigned int NextActorComponent(SComponentID &) const;
    virtual void Translate(const C3Vector &);
    virtual void Teleport(SCompactPoolHandle, const CTransfQ &);
    void BeginUpdate(TTaskGroup *, const CSymbol64 *, unsigned int);
    void EndUpdate();
    void BeginTaskedUpdate(TTaskGroup *, const CSymbol64 *, unsigned int);
    void EndTaskedUpdate();

    CComponentSystemMT *GetBaseMT();
    const CComponentSystemMT *GetBaseMT() const;
    const CClock *GlobalClock() const { return GameSpaceMT()->GlobalClock(); }
    const CClock *GameSpaceClock() const { return GameSpaceMT()->Clock(); }
    unsigned __int64 FrameNumber() const { return GameSpaceMT()->FrameNumber(); }
    CncaGameSpace::MT *GameSpaceMT() const { return gamespace; }
    const CSymbol64 *GetComponentSystemAccess() const { return compsysaccess; }
    void SetComponentSystemAccess(const CSymbol64 *a) { compsysaccess = a; }
    TTaskGroup *GetUpdateGroup() const { return updategroup; }
    void SetUpdateGroup(TTaskGroup *group) { updategroup = group; }
    CSymbol64 ActorName(SCompactPoolHandle hcomp) const { RAD_ASSERT(IsComponentValid(hcomp)); return gamespace->ActorName(ComponentOwner(hcomp)); }
    CSymbol64 ActorNodeID(SCompactPoolHandle hcomp) const { RAD_ASSERT(IsComponentValid(hcomp)); return gamespace->ActorNodeID(ComponentOwner(hcomp)); }
    const char *ActorDisplayName(SCompactPoolHandle hcomp) const { return gamespace->ActorDisplayName(ComponentOwner(hcomp)); }
    const char *ActorShortDisplayName(SCompactPoolHandle) const;
    void DeferredEnableComponent(SCompactPoolHandle, EComponentEnableCategory);
    void DeferredDisableComponent(SCompactPoolHandle, EComponentEnableCategory);
    void DeferredAllocatePooledComponents(SActor);
    void DeferredFreePooledComponents(SActor);
protected:
    template <class T> T *GetSTInternal() { return reinterpret_cast<T *>(this); }
    template <class T> const T *GetSTInternal() const { return reinterpret_cast<const T *>(this); }
    template <class T> unsigned int GlobalGetSTInternal(CTable<T *> &systems) { RAD_ASSERT(false); return GameSpaceMT()->GlobalFindComponentSystem(&systems); }
    template <class F> void TaskedUpdate(F method, unsigned int a0, unsigned int a1, const char *name) {
        TaskedUpdate(static_cast<void (CComponentSystem::*)(unsigned int, unsigned int)>(method), a0, a1, name);
    }
    template <class CS> void RegisterExclusiveUpdate(void (CS::*method)(), EExclusiveUpdatePriority priority) {
        gamespace->RegisterExclusiveUpdate(this, static_cast<void (CComponentSystem::*)()>(method), priority);
    }
    template <class CI> void EnableT(CCompactPool<CI, SComponentID> &);
    template <class CI> void DisableT(CCompactPool<CI, SComponentID> &);
    template <class CI> void ResetActorGenerationsT(CCompactPool<CI, SComponentID> &);
    template <class CI> void InitializeComponentSaveRanges(CCompactPool<CI, SComponentID> &);
    template <class CI> int SaveLoadComponentT(CGameSaveStream &, CCompactPool<CI, SComponentID> &, SComponentID);
    template <class CI> int SaveLoadComponentInstance(CGameSaveStream &, CCompactPool<CI, SComponentID> &, SComponentID);
    template <class CI> int SaveLoadComponentInstance(CGameSaveStream &, CCompactPoolBuffer<CI> &, SComponentID);
    template <class D> unsigned __int64 NumComponentInstancesFromData(const CTableXT<D> *) const;
    template <class D> unsigned __int64 NumComponentInstancesFromData(const D *) const;
    template <class CS, class D, class CI>
    int InitializeComponentsFromData(const CTableXT<D> *, CCompactPool<CI, SComponentID> &,
                                     int (CS::*)(CI &, const D &, SComponentID, SCompactPoolHandle, unsigned __int64, void *), void *);
    template <class CS, class D, class CI>
    int InitializeComponentsFromData(const D *, CCompactPool<CI, SComponentID> &,
                                     int (CS::*)(CI &, const D &, SComponentID, SCompactPoolHandle, unsigned __int64, void *), void *);
    template <class CS, class D, class CI, class BI>
    int InitializeBufferFromData(const D *, CCompactPool<CI, SComponentID> &, CCompactPoolBuffer<BI> &,
                                 int (CS::*)(BI &, const D &, SComponentID, SCompactPoolHandle, unsigned __int64, void *), void *);
    template <class CD> unsigned int GetComponentResourceDataT(SncaComponentData::SCombinedData<CD> &, SActor,
                                                               const CTableXT<typename CD::SProperties> &, SComponentID) const;
    template <class CD> unsigned int RemoveActorResourceDataT(SncaComponentData::SCombinedData<CD> &, SActor) const;
    template <class CD> unsigned int RemoveActorPropertiesDataT(CTableXT<typename CD::SProperties> &, SActor) const;
    template <class CD> unsigned int RemoveActorBuiltDataT(CTableXT<typename CD::SBuilt>, SActor) const;
    template <class CI> void EnableComponentT(CCompactPool<CI, SComponentID> &pool, SCompactPoolHandle h, EComponentEnableCategory cat) {
        unsigned int wasenabled = pool.Enabled(h);
        pool.Enable(h, (unsigned char)cat);
        if (!disabled && !wasenabled && pool.Enabled(h))
            OnComponentEnabled(h);
    }
    template <class CI> void DisableComponentT(CCompactPool<CI, SComponentID> &pool, SCompactPoolHandle h, EComponentEnableCategory cat) {
        unsigned int wasenabled = pool.Enabled(h);
        pool.Disable(h, (unsigned char)cat);
        if (wasenabled && !pool.Enabled(h))
            OnComponentDisabled(h);
    }
    template <class CI> void AllocatePooledComponentsT(CCompactPool<CI, SComponentID> &pool, SActor actor) {
        SComponentID id;
        id.componentname = kEmptySymbol;
        FirstActorComponentT<CI>(pool, actor, id);
        while (id.actor.idx != 0xffff) {
            SCompactPoolHandle h = pool.HandleFromOwner(id);
            EnableComponent(h, (EComponentEnableCategory)4);
            NextActorComponentT<CI>(pool, id);
        }
    }
    template <class CI> void FreePooledComponentsT(CCompactPool<CI, SComponentID> &pool, SActor actor) {
        SActor na = actor;
        na.genidx++;
        SComponentID id;
        id.componentname = kEmptySymbol;
        FirstActorComponentT<CI>(pool, actor, id);
        while (id.actor.idx != 0xffff) {
            SCompactPoolHandle h = pool.HandleFromOwner(id);
            DisableComponent(h, (EComponentEnableCategory)4);
            OnComponentRecycled(h);
            pool.Recreate(h, SComponentID(na, id.componentname));
            FirstActorComponentT<CI>(pool, actor, id);
        }
    }
    template <class CI> void SaveLoadEnabledComponentsT(CGameSaveStream &stream, CCompactPool<CI, SComponentID> &pool);
    template <class T0> int SaveLoadComponentInstances(CGameSaveStream &, CCompactPool<T0, SComponentID> &);
    template <class T0> int SaveLoadComponentInstances(CGameSaveStream &, CCompactPoolBuffer<T0> &);
public:
    template <class CD> unsigned int GetComponentPropertiesDataT(CTableXT<typename CD::SProperties> &data, SActor actor,
                                                                 const CTableXT<typename CD::SProperties> &props, SComponentID compid) const {
        unsigned int found = 0;
        for (unsigned __int64 i = 0; i < props.Count(); i++) {
            typename CD::SProperties &p = props[i];
            p.lookup.name = compid.componentname;
            if (p.lookup.name && p.lookup.actorid == compid.actor.idx) {
                found = 1;
                data.Grow(p);
                typename CD::SProperties &np = data.GetLast();
                np.lookup.actorid = actor.idx;
                np.lookup.numpooled = 0xffff;
                break;
            }
        }
        return found;
    }
    template <class CD> unsigned int GetComponentBuiltDataT(CTableXT<typename CD::SBuilt> &data, SActor actor,
                                                            const CTableXT<typename CD::SBuilt> &builts, SComponentID compid) const {
        unsigned int found = 0;
        for (unsigned __int64 i = 0; i < builts.Used(); i++) {
            typename CD::SBuilt &b = builts[i];
            b.lookup.name = compid.componentname;
            if (b.lookup.name && b.lookup.actorid == compid.actor.idx) {
                found = 1;
                data.Grow(b);
                typename CD::SBuilt &nb = data.GetLast();
                nb.lookup.actorid = actor.idx;
                nb.lookup.numpooled = 0xffff;
                break;
            }
        }
        return found;
    }
protected:
    template <class CI> unsigned int FirstActorComponentT(const CCompactPool<CI, SComponentID> &components, SActor actor, SComponentID &compid) const {
        unsigned __int64 idx;
        SComponentID mincompid(actor, kSymbolMin);
        components.lookup.FindKey(mincompid, idx);
        if (idx < components.lookup.Used() && components.lookup.GetKeyID(idx).actor == mincompid.actor) {
            compid = components.lookup.GetKeyID(idx);
            return 1;
        }
        compid.actor.idx = 0xffff;
        compid.componentname = kEmptySymbol;
        return 0;
    }
    template <class CI> unsigned int NextActorComponentT(const CCompactPool<CI, SComponentID> &pool, SComponentID &id) const {
        unsigned __int64 idx;
        if (pool.lookup.FindKey(id, idx)) {
            ++idx;
            if (idx < pool.lookup.Used()) {
                if (pool.lookup.GetKeyID(idx).actor == id.actor) {
                    id = pool.lookup.GetKeyID(idx);
                    return 1;
                }
            }
        }
        id.actor.idx = 0xffff;
        id.componentname = kEmptySymbol;
        return 0;
    }
};

inline void CComponentSystem::OnEnabledBeforeComponents() {}
inline void CComponentSystem::OnEnabledAfterComponents() {}
inline void CComponentSystem::OnDisabledBeforeComponents() {}
inline void CComponentSystem::OnDisabledAfterComponents() {}
inline void CComponentSystem::OnComponentEnabled(SCompactPoolHandle) {}
inline void CComponentSystem::OnComponentDisabled(SCompactPoolHandle) {}
inline void CComponentSystem::OnComponentRecycled(SCompactPoolHandle) {}
inline void CComponentSystem::ResetActorGenerations() {}
inline void CComponentSystem::SaveLoadEnabledComponents(CGameSaveStream &) {}
inline int CComponentSystem::SaveLoadComponentInternal(CGameSaveStream &, SComponentID) { return 0; }
static_assert(sizeof(CComponentSystem) == 0xa8, "CComponentSystem size");

template <class CD, __int64 N> CTableXT<typename CD::SProperties> *CComponentSystem::SDataFactory<CD, N>::CreateData() {
    CMemParmsT<unsigned __int64> parms(32, 32, CMemoryContext::CurrentPtr());
    CTableXT<typename CD::SProperties> *data =
        new (CMemoryContext::Current().Alloc(sizeof(CTableXT<typename CD::SProperties>))) CTableXT<typename CD::SProperties>;
    data->Setup(parms, 0);
    return data;
}
template <class CD> SncaComponentData::SCombinedData<CD> *CComponentSystem::SDataFactory<CD, 2>::CreateData() {
    CMemParmsT<unsigned __int64> parms(32, 32, CMemoryContext::CurrentPtr());
    SncaComponentData::SCombinedData<CD> *data =
        new (CMemoryContext::Current().Alloc(sizeof(SncaComponentData::SCombinedData<CD>))) SncaComponentData::SCombinedData<CD>();
    data->Setup(parms);
    return data;
}

template <class CD, __int64 N> void CComponentSystem::SDataFactory<CD, N>::DestroyData(void *ptr) {
    CTableXT<typename CD::SProperties> *data = (CTableXT<typename CD::SProperties> *)ptr;
    data->Reset();
    RAD_DELETE(data);
}
template <class CD> void CComponentSystem::SDataFactory<CD, 2>::DestroyData(void *ptr) {
    SncaComponentData::SCombinedData<CD> *data = (SncaComponentData::SCombinedData<CD> *)ptr;
    data->Reset();
    RAD_DELETE(data);
}

template <class CD, __int64 N> void *CComponentSystem::SDataFactory<CD, N>::CloneData(void *ptr) {
    CTableXT<typename CD::SProperties> *clone = CreateData();
    const CTableXT<typename CD::SProperties> *data = (const CTableXT<typename CD::SProperties> *)ptr;
    for (unsigned __int64 i = 0; i < data->Used(); ++i)
        clone->Grow((*data)[i]);
    return clone;
}
template <class CD> void *CComponentSystem::SDataFactory<CD, 2>::CloneData(void *ptr) {
    SncaComponentData::SCombinedData<CD> *clone = CreateData();
    const SncaComponentData::SCombinedData<CD> *data = (const SncaComponentData::SCombinedData<CD> *)ptr;
    for (unsigned __int64 i = 0; i < data->properties.Used(); ++i) {
        clone->properties.Grow(data->properties[i]);
        OutputError(clone->resource.Grow(data->properties[i]), NWriteLog::eError);
    }
    OutputError(clone->resource.Finalize(), NWriteLog::eError);
    return clone;
}

template <class CD, __int64 N> int CComponentSystem::SDataFactory<CD, N>::SaveLoadData(void *ptr, CGameSaveStream stream) {
    CTableXT<typename CD::SProperties> *data = (CTableXT<typename CD::SProperties> *)ptr;
    CGameSaveStreamInspector inspector(stream);
    inspector.SetAllowAllocation(1);
    const CSymbol64 blocklabel = RAD_SYM("SaveLoadData");
    stream.BeginBlock(blocklabel, 0);
    unsigned __int64 datacount = data->Used();
    stream.Copy(datacount);
    if (stream.Loading())
        data->RemoveAll();
    for (unsigned __int64 i = 0; i < datacount; ++i) {
        if (stream.Loading())
            data->Grow();
        typename CD::SProperties &entry = (*data)[i];
        RAD_RETURN_ON_ERROR(NRadEngine::Inspect(inspector, entry, SInspectNameOf<CGameSaveStreamInspector>::Get("entry", RAD_SYM("entry"))));
    }
    stream.EndBlock(blocklabel);
    return 0;
}
template <class CD> CTableXT<typename CD::SBuilt> *CComponentSystem::SDataFactory<CD, 1>::CreateData() {
    CMemParmsT<unsigned __int64> parms(32, 32, CMemoryContext::CurrentPtr());
    CTableXT<typename CD::SBuilt> *data =
        new (CMemoryContext::Current().Alloc(sizeof(CTableXT<typename CD::SBuilt>))) CTableXT<typename CD::SBuilt>;
    data->Setup(parms, 0);
    return data;
}
template <class CD> void CComponentSystem::SDataFactory<CD, 1>::DestroyData(void *ptr) {
    CTableXT<typename CD::SBuilt> *data = (CTableXT<typename CD::SBuilt> *)ptr;
    data->Reset();
    RAD_DELETE(data);
}
template <class CD> void *CComponentSystem::SDataFactory<CD, 1>::CloneData(void *ptr) {
    CTableXT<typename CD::SBuilt> *clone = CreateData();
    const CTableXT<typename CD::SBuilt> *data = (const CTableXT<typename CD::SBuilt> *)ptr;
    for (unsigned __int64 i = 0; i < data->Used(); ++i)
        clone->Grow((*data)[i]);
    return clone;
}
template <class CD> int CComponentSystem::SDataFactory<CD, 1>::SaveLoadData(void *ptr, CGameSaveStream stream) {
    CTableXT<typename CD::SBuilt> *data = (CTableXT<typename CD::SBuilt> *)ptr;
    CGameSaveStreamInspector inspector(stream);
    inspector.SetAllowAllocation(1);
    const CSymbol64 blocklabel = RAD_SYM("SaveLoadData");
    stream.BeginBlock(blocklabel, 0);
    unsigned __int64 datacount = data->Used();
    stream.Copy(datacount);
    if (stream.Loading())
        data->RemoveAll();
    for (unsigned __int64 i = 0; i < datacount; ++i) {
        if (stream.Loading())
            data->Grow();
        typename CD::SBuilt &entry = (*data)[i];
        RAD_RETURN_ON_ERROR(NRadEngine::Inspect(inspector, entry, SInspectNameOf<CGameSaveStreamInspector>::Get("entry", RAD_SYM("entry"))));
    }
    stream.EndBlock(blocklabel);
    return 0;
}
template <class CD> int CComponentSystem::SDataFactory<CD, 2>::SaveLoadData(void *ptr, CGameSaveStream stream) {
    SncaComponentData::SCombinedData<CD> *data = (SncaComponentData::SCombinedData<CD> *)ptr;
    CGameSaveStreamInspector inspector(stream);
    inspector.SetAllowAllocation(1);
    const CSymbol64 blocklabel = RAD_SYM("SaveLoadData");
    stream.BeginBlock(blocklabel, 0);
    unsigned __int64 datacount = data->properties.Used();
    stream.Copy(datacount);
    if (stream.Loading()) {
        CMemParmsT<unsigned __int64> defaultmp(32, 32, CMemoryContext::CurrentPtr());
        data->Reset();
        data->Setup(defaultmp);
    }
    for (unsigned __int64 i = 0; i < datacount; ++i) {
        if (stream.Loading())
            data->properties.Grow();
        typename CD::SProperties &entry = data->properties[i];
        RAD_RETURN_ON_ERROR(NRadEngine::Inspect(inspector, entry, SInspectNameOf<CGameSaveStreamInspector>::Get("entry", RAD_SYM("entry"))));
    }
    if (stream.Loading()) {
        for (unsigned __int64 i = 0; i < datacount; ++i)
            RAD_RETURN_ON_ERROR(data->resource.Grow(data->properties[i]));
        RAD_RETURN_ON_ERROR(data->resource.Finalize());
    }
    stream.EndBlock(blocklabel);
    return 0;
}

template <class CD>
unsigned int CComponentSystem::GetComponentResourceDataT(SncaComponentData::SCombinedData<CD> &data, SActor actor,
                                                         const CTableXT<typename CD::SProperties> &props, SComponentID compid) const {
    unsigned int found = 0;
    for (unsigned __int64 i = 0; i < props.Count(); i++) {
        typename CD::SProperties &p = props[i];
        p.lookup.name = compid.componentname;
        if (p.lookup.name && p.lookup.actorid == compid.actor.idx) {
            found = 1;
            OutputError(data.resource.Grow(p), NWriteLog::eError);
            data.properties.Grow(&p);
            SncaComponentData::SLookupData &lookup = data.resource.lookuptable.GetLast();
            lookup.actorid = actor.idx;
            lookup.numpooled = 0xffff;
            typename CD::SProperties &np = data.properties.GetLast();
            np.lookup.actorid = actor.idx;
            np.lookup.numpooled = 0xffff;
            break;
        }
    }
    return found;
}

template <class CD> unsigned int CComponentSystem::RemoveActorPropertiesDataT(CTableXT<typename CD::SProperties> &dest, SActor actor) const {
    for (unsigned __int64 i = 0; i < dest.Count(); i++) {
        typename CD::SProperties &entry = dest[i];
        if (entry.lookup.actorid == actor.idx) {
            dest.Remove(i, 1);
            i--;
        } else if (entry.lookup.actorid > actor.idx)
            entry.lookup.actorid--;
    }
    return 1;
}

template <class CD> unsigned int CComponentSystem::RemoveActorResourceDataT(SncaComponentData::SCombinedData<CD> &dest, SActor actor) const {
    int err = 0;
    unsigned int success = RemoveActorPropertiesDataT<CD>(dest.properties, actor);
    if (success) {
        const unsigned __int64 numproperties = dest.properties.Used();
        CAllocator *allocator = dest.resource.lookuptable.Allocator();
        const unsigned __int64 setupsize = numproperties + 1;
        dest.resource.Reset();
        dest.resource.Setup(CMemParmsT<unsigned __int64>(setupsize, setupsize, allocator));
        for (unsigned __int64 i = 0; i < numproperties; ++i) {
            err = dest.resource.Grow(dest.properties[i]);
            if (OutputError(err, NWriteLog::eError))
                success = 0;
        }
        err = dest.resource.Finalize();
        if (OutputError(err, NWriteLog::eError))
            success = 0;
    }
    return success;
}

template <class D> unsigned __int64 CComponentSystem::NumComponentInstancesFromData(const CTableXT<D> *data) const {
    if (!data)
        return 0;
    unsigned __int64 numinstances = 0;
    for (unsigned __int64 i = 0; i < data->Used(); ++i) {
        const unsigned short numpooled = (*data)[i].lookup.numpooled;
        if (numpooled == 0xffff)
            ++numinstances;
        else
            numinstances += numpooled;
    }
    return numinstances;
}
template <class D> unsigned __int64 CComponentSystem::NumComponentInstancesFromData(const D *data) const {
    if (!data)
        return 0;
    unsigned __int64 numinstances = 0;
    for (unsigned __int64 i = 0; i < data->lookuptable.Used(); ++i) {
        const unsigned short numpooled = data->lookuptable[i].numpooled;
        if (numpooled == 0xffff)
            ++numinstances;
        else
            numinstances += numpooled;
    }
    return numinstances;
}

template <class CS, class D, class CI>
int CComponentSystem::InitializeComponentsFromData(const CTableXT<D> *data, CCompactPool<CI, SComponentID> &components,
                                                   int (CS::*initmethod)(CI &, const D &, SComponentID, SCompactPoolHandle, unsigned __int64, void *),
                                                   void *context) {
    if (!data)
        return 0;
    components.Initialize(NumComponentInstancesFromData(data), *mspace);
    for (unsigned __int64 i = 0; i < data->Used(); ++i) {
        const D &dataentry = (*data)[i];
        SComponentID compid(dataentry.lookup.actorid, dataentry.lookup.name);
        const unsigned int pooled = dataentry.lookup.numpooled != 0xffff ? 1 : 0;
        unsigned __int64 numcopies;
        if (pooled) {
            numcopies = dataentry.lookup.numpooled;
            compid.actor.poolidx = 0;
            compid.actor.genidx = 0;
        } else {
            numcopies = 1;
        }
        for (unsigned __int64 j = 0; j < numcopies; ++j) {
            SCompactPoolHandle handle = components.Create(compid);
            CI &comp = components.Get(handle);
            if (dataentry.DisableOnInit())
                components.Disable(handle, eEnableComponent);
            if (pooled)
                components.Disable(handle, eEnablePoolSlot);
            if (gamespace->ActorDisabled(compid.actor))
                components.Disable(handle, eEnableActor);
            RAD_RETURN_ON_ERROR((prcast_<CS>(this)->*initmethod)(comp, dataentry, compid, handle, i, context));
            compid.actor.poolidx++;
        }
    }
    InitializeComponentSaveRanges(components);
    return 0;
}

template <class CS, class D, class CI>
int CComponentSystem::InitializeComponentsFromData(const D *data, CCompactPool<CI, SComponentID> &components,
                                                   int (CS::*initci)(CI &, const D &, SComponentID, SCompactPoolHandle, unsigned __int64, void *),
                                                   void *userdata) {
    if (!data)
        return 0;
    components.Initialize(NumComponentInstancesFromData(data), *mspace);
    for (unsigned __int64 i = 0; i < data->lookuptable.Used(); ++i) {
        const SncaComponentData::SLookupData &lookupdata = data->lookuptable[i];
        SComponentID compid(lookupdata.actorid, lookupdata.name);
        const unsigned int pooled = lookupdata.numpooled != 0xffff ? 1 : 0;
        unsigned __int64 numcopies;
        if (pooled) {
            numcopies = lookupdata.numpooled;
            compid.actor.poolidx = 0;
            compid.actor.genidx = 0;
        } else {
            numcopies = 1;
        }
        for (unsigned __int64 j = 0; j < numcopies; ++j) {
            SCompactPoolHandle handle = components.Create(compid);
            CI &comp = components.Get(handle);
            if (data->disableoninit.True(i))
                components.Disable(handle, eEnableComponent);
            if (pooled)
                components.Disable(handle, eEnablePoolSlot);
            if (gamespace->ActorDisabled(compid.actor))
                components.Disable(handle, eEnableActor);
            RAD_RETURN_ON_ERROR((prcast_<CS>(this)->*initci)(comp, *data, compid, handle, i, userdata));
            compid.actor.poolidx++;
        }
    }
    InitializeComponentSaveRanges(components);
    return 0;
}

template <class CI> int CComponentSystem::SaveLoadComponentInstances(CGameSaveStream &stream, CCompactPool<CI, SComponentID> &components) {
    CncaGameSpace *gs = gamespace->GetST();
    unsigned short numitems = components.numitems;
    if (!saveall) {
        numitems = 0;
        for (unsigned __int64 i = 0; i < savecomponents.Used(); ++i)
            numitems += savecomponents[i].Magnitude() + 1;
    }
    stream.Copy(numitems);

    unsigned __int64 rangeitr = 0;
    unsigned short compitr = 0;
    for (unsigned short i = 0; i < numitems; ++i) {
        unsigned short poolidx = 0xffff;
        CSymbol64 actornodeid = kEmptySymbol;
        CSymbol64 compname = kEmptySymbol;
        unsigned __int64 compsavelen = 0;
        unsigned short compidx = i;
        if (stream.Saving()) {
            if (!saveall) {
                if (compitr > savecomponents[rangeitr].h)
                    ++rangeitr;
                if (compitr < savecomponents[rangeitr].l)
                    compitr = (unsigned short)savecomponents[rangeitr].l;
                compidx = components.GetEntryIndex(components.HandleFromSparseIndex(compitr++));
            }
            const SComponentID compid = components.owners[compidx];
            poolidx = compid.actor.poolidx;
            actornodeid = gs->ActorNodeID(compid.actor);
            compname = compid.componentname;
        }
        stream.Copy(poolidx);
        stream.Copy(actornodeid);
        stream.Copy(compname);
        const unsigned __int64 compsavelenpos = stream.Stream()->GetPos();
        stream.Copy(compsavelen);
        if (stream.Saving()) {
            const unsigned __int64 compstartpos = stream.Stream()->GetPos();
            CI &ci = components.entries[compidx];
            RAD_RETURN_ON_ERROR(ci.SaveLoad(stream, *this, components.HandleFromCompactIndex(compidx)));
            const unsigned __int64 compendpos = stream.Stream()->GetPos();
            compsavelen = compendpos - compstartpos;
            RAD_RETURN_ON_ERROR(stream.Stream()->SetPos(CStream::eFromStart, compsavelenpos));
            stream.Copy(compsavelen);
            RAD_RETURN_ON_ERROR(stream.Stream()->SetPos(CStream::eFromStart, compendpos));
        } else {
            SActor actor;
            SCompactPoolHandle hcomp;
            if (poolidx == 0xffff) {
                if (gs->LocalActor(actornodeid, actor))
                    hcomp = Component(actor, compname);
            } else if (gs->LocalPooledActor(actornodeid, actor)) {
                actor.poolidx = poolidx;
                actor.genidx = 0;
                hcomp = Component(actor, compname);
            }
            if (components.IsValidHandle(hcomp))
                RAD_RETURN_ON_ERROR(components.Get(hcomp).SaveLoad(stream, *this, hcomp));
            else
                RAD_RETURN_ON_ERROR(stream.Stream()->SetPos(CStream::eFromCurrent, compsavelen));
        }
    }
    return 0;
}

template <class CI>
int CComponentSystem::SaveLoadComponentInstance(CGameSaveStream &stream, CCompactPool<CI, SComponentID> &components, SComponentID compid) {
    CncaGameSpace *gs = gamespace->GetST();
    unsigned short poolidx = 0xffff;
    CSymbol64 actornodeid = kEmptySymbol;
    CSymbol64 compname = kEmptySymbol;
    unsigned __int64 compsavelen = 0;
    if (stream.Saving()) {
        poolidx = compid.actor.poolidx;
        actornodeid = gs->ActorNodeID(compid.actor);
        compname = compid.componentname;
    }
    stream.Copy(poolidx);
    stream.Copy(actornodeid);
    stream.Copy(compname);
    const unsigned __int64 compsavelenpos = stream.Stream()->GetPos();
    stream.Copy(compsavelen);
    if (stream.Saving()) {
        const unsigned __int64 compstartpos = stream.Stream()->GetPos();
        SCompactPoolHandle hcomp = components.HandleFromOwner(compid);
        CI &ci = components.Get(hcomp);
        RAD_RETURN_ON_ERROR(ci.SaveLoad(stream, *this, hcomp));
        const unsigned __int64 compendpos = stream.Stream()->GetPos();
        compsavelen = compendpos - compstartpos;
        RAD_RETURN_ON_ERROR(stream.Stream()->SetPos(CStream::eFromStart, compsavelenpos));
        stream.Copy(compsavelen);
        RAD_RETURN_ON_ERROR(stream.Stream()->SetPos(CStream::eFromStart, compendpos));
    } else {
        SActor actor;
        SCompactPoolHandle hcomp;
        if (poolidx == 0xffff) {
            if (gs->LocalActor(actornodeid, actor))
                hcomp = Component(actor, compname);
        } else if (gs->LocalPooledActor(actornodeid, actor)) {
            actor.poolidx = poolidx;
            hcomp = Component(actor, compname);
        }
        if (components.IsValidHandle(hcomp))
            RAD_RETURN_ON_ERROR(components.Get(hcomp).SaveLoad(stream, *this, hcomp));
        else
            RAD_RETURN_ON_ERROR(stream.Stream()->SetPos(CStream::eFromCurrent, compsavelen));
    }
    return 0;
}

template <class CI> int CComponentSystem::SaveLoadComponentInstances(CGameSaveStream &stream, CCompactPoolBuffer<CI> &components) {
    CncaGameSpace *gs = gamespace->GetST();
    CCompactPool<unsigned char, SComponentID> &pool = static_cast<CCompactPool<unsigned char, SComponentID> &>(*components.pool);
    unsigned short numitems = pool.numitems;
    if (!saveall) {
        numitems = 0;
        for (unsigned __int64 i = 0; i < savecomponents.Used(); ++i)
            numitems += savecomponents[i].Magnitude() + 1;
    }
    stream.Copy(numitems);

    unsigned __int64 rangeitr = 0;
    unsigned short compitr = 0;
    for (unsigned short i = 0; i < numitems; ++i) {
        unsigned short poolidx = 0xffff;
        CSymbol64 actornodeid = kEmptySymbol;
        CSymbol64 compname = kEmptySymbol;
        unsigned __int64 compsavelen = 0;
        unsigned short compidx = i;
        if (stream.Saving()) {
            if (!saveall) {
                if (compitr > savecomponents[rangeitr].h)
                    ++rangeitr;
                if (compitr < savecomponents[rangeitr].l)
                    compitr = (unsigned short)savecomponents[rangeitr].l;
                compidx = pool.GetEntryIndex(pool.HandleFromSparseIndex(compitr++));
            }
            const SComponentID compid = pool.owners[compidx];
            poolidx = compid.actor.poolidx;
            actornodeid = gs->ActorNodeID(compid.actor);
            compname = compid.componentname;
        }
        stream.Copy(poolidx);
        stream.Copy(actornodeid);
        stream.Copy(compname);
        const unsigned __int64 compsavelenpos = stream.Stream()->GetPos();
        stream.Copy(compsavelen);
        if (stream.Saving()) {
            const unsigned __int64 compstartpos = stream.Stream()->GetPos();
            CI &ci = components.entries[compidx];
            const SCompactPoolHandle hcomp = components.HandleFromCompactIndex(compidx);
            RAD_RETURN_ON_ERROR(ci.SaveLoad(stream, *this, hcomp));
            const unsigned __int64 compendpos = stream.Stream()->GetPos();
            compsavelen = compendpos - compstartpos;
            RAD_RETURN_ON_ERROR(stream.Stream()->SetPos(CStream::eFromStart, compsavelenpos));
            stream.Copy(compsavelen);
            RAD_RETURN_ON_ERROR(stream.Stream()->SetPos(CStream::eFromStart, compendpos));
        } else {
            SActor actor;
            SCompactPoolHandle hcomp;
            if (poolidx == 0xffff) {
                if (gs->LocalActor(actornodeid, actor))
                    hcomp = Component(actor, compname);
            } else if (gs->LocalPooledActor(actornodeid, actor)) {
                actor.poolidx = poolidx;
                actor.genidx = 0;
                hcomp = Component(actor, compname);
            }
            if (components.IsValidHandle(hcomp))
                RAD_RETURN_ON_ERROR(components.Get(hcomp).SaveLoad(stream, *this, hcomp));
            else
                RAD_RETURN_ON_ERROR(stream.Stream()->SetPos(CStream::eFromCurrent, compsavelen));
        }
    }
    return 0;
}

template <class CI>
int CComponentSystem::SaveLoadComponentInstance(CGameSaveStream &stream, CCompactPoolBuffer<CI> &components, SComponentID compid) {
    CncaGameSpace *gs = gamespace->GetST();
    CCompactPool<unsigned char, SComponentID> &pool = static_cast<CCompactPool<unsigned char, SComponentID> &>(*components.pool);
    unsigned short poolidx = 0xffff;
    CSymbol64 actornodeid = kEmptySymbol;
    CSymbol64 compname = kEmptySymbol;
    unsigned __int64 compsavelen = 0;
    if (stream.Saving()) {
        poolidx = compid.actor.poolidx;
        actornodeid = gs->ActorNodeID(compid.actor);
        compname = compid.componentname;
    }
    stream.Copy(poolidx);
    stream.Copy(actornodeid);
    stream.Copy(compname);
    const unsigned __int64 compsavelenpos = stream.Stream()->GetPos();
    stream.Copy(compsavelen);
    if (stream.Saving()) {
        const unsigned __int64 compstartpos = stream.Stream()->GetPos();
        SCompactPoolHandle hcomp = pool.HandleFromOwner(compid);
        CI &ci = components.Get(hcomp);
        RAD_RETURN_ON_ERROR(ci.SaveLoad(stream, *this, hcomp));
        const unsigned __int64 compendpos = stream.Stream()->GetPos();
        compsavelen = compendpos - compstartpos;
        RAD_RETURN_ON_ERROR(stream.Stream()->SetPos(CStream::eFromStart, compsavelenpos));
        stream.Copy(compsavelen);
        RAD_RETURN_ON_ERROR(stream.Stream()->SetPos(CStream::eFromStart, compendpos));
    } else {
        SActor actor;
        SCompactPoolHandle hcomp;
        if (poolidx == 0xffff) {
            if (gs->LocalActor(actornodeid, actor))
                hcomp = Component(actor, compname);
        } else if (gs->LocalPooledActor(actornodeid, actor)) {
            actor.poolidx = poolidx;
            hcomp = Component(actor, compname);
        }
        if (components.IsValidHandle(hcomp))
            RAD_RETURN_ON_ERROR(components.Get(hcomp).SaveLoad(stream, *this, hcomp));
        else
            RAD_RETURN_ON_ERROR(stream.Stream()->SetPos(CStream::eFromCurrent, compsavelen));
    }
    return 0;
}

inline void CComponentSystem::DeferredEnableComponent(SCompactPoolHandle h, EComponentEnableCategory category) {
    CDeferredMethodQueue::SFunctor2<void, CComponentSystem, SCompactPoolHandle, EComponentEnableCategory>::QueueMethod(__MethodQueue(), this, &CComponentSystem::EnableComponent, h, category);
}
inline void CComponentSystem::DeferredDisableComponent(SCompactPoolHandle h, EComponentEnableCategory category) {
    CDeferredMethodQueue::SFunctor2<void, CComponentSystem, SCompactPoolHandle, EComponentEnableCategory>::QueueMethod(__MethodQueue(), this, &CComponentSystem::DisableComponent, h, category);
}
struct CComponentSystemMT : public CComponentSystem {
};
static_assert(sizeof(CComponentSystemMT) == 168, "sizeof CComponentSystemMT");

template <class CI> void CComponentSystem::EnableT(CCompactPool<CI, SComponentID> &components) {
    if (disabled) {
        disabled = 0;
        OnEnabledBeforeComponents();
        for (unsigned short i = 0; i < components.numenabled; ++i)
            OnComponentEnabled(components.HandleFromCompactIndex(i));
        OnEnabledAfterComponents();
    }
}
template <class CI> void CComponentSystem::DisableT(CCompactPool<CI, SComponentID> &components) {
    if (!disabled) {
        disabled = 1;
        OnDisabledBeforeComponents();
        for (unsigned short i = 0; i < components.numenabled; ++i)
            OnComponentDisabled(components.HandleFromCompactIndex(i));
        OnDisabledAfterComponents();
    }
}

template <class CI> void CComponentSystem::InitializeComponentSaveRanges(CCompactPool<CI, SComponentID> &components) {
    saveall = 1;
    savecomponents.RemoveAll();
    unsigned __int64 currange = 0;
    unsigned int inrange = 0;
    for (unsigned short i = 0; i < components.numitems; ++i) {
        const unsigned short entryidx = components.indirection[i].index;
        const SActor actor = components.owners[entryidx].actor;
        if (gamespace->ActorSaves(actor)) {
            if (!inrange) {
                savecomponents.Grow();
                savecomponents[currange].l = i;
            }
            savecomponents[currange].h = i;
            inrange = 1;
        } else {
            if (inrange)
                ++currange;
            inrange = 0;
            saveall = 0;
        }
    }
}

template <class CI>
int CComponentSystem::SaveLoadComponentT(CGameSaveStream &s, CCompactPool<CI, SComponentID> &components, SComponentID compid) {
    SCompactPoolHandle hcomp = components.HandleFromOwner(compid);
    const unsigned short entryidx = components.GetEntryIndex(hcomp);
    unsigned char disabledflags;
    if (s.Saving())
        disabledflags = components.disabled[entryidx].Field(0xff, 0);
    s.Copy(disabledflags);
    if (s.Loading() && components.IsValidHandle(hcomp)) {
        EnableComponent(hcomp, (EComponentEnableCategory)~disabledflags);
        DisableComponent(hcomp, (EComponentEnableCategory)disabledflags);
    }
    RAD_CHECK_RETURN(SaveLoadComponentInternal(s, compid));
    return 0;
}

template <class CS, class D, class CI, class BI>
int CComponentSystem::InitializeBufferFromData(const D *data, CCompactPool<CI, SComponentID> &components, CCompactPoolBuffer<BI> &buffer,
                                               int (CS::*initci)(BI &, const D &, SComponentID, SCompactPoolHandle, unsigned __int64, void *),
                                               void *context) {
    if (!data)
        return 0;
    buffer.Initialize(&components, *mspace);
    for (unsigned __int64 i = 0; i < data->lookuptable.Used(); ++i) {
        const SncaComponentData::SLookupData &lookupdata = data->lookuptable[i];
        SComponentID compid(lookupdata.actorid, lookupdata.name);
        unsigned __int64 numcopies;
        if (lookupdata.numpooled != 0xffff) {
            numcopies = lookupdata.numpooled;
            compid.actor.poolidx = 0;
            compid.actor.genidx = 0;
        } else {
            numcopies = 1;
        }
        for (unsigned __int64 j = 0; j < numcopies; ++j) {
            SCompactPoolHandle handle = components.HandleFromOwner(compid);
            BI &buffinst = buffer.Get(handle);
            RAD_RETURN_ON_ERROR((prcast_<CS>(this)->*initci)(buffinst, *data, compid, handle, i, context));
            compid.actor.poolidx++;
        }
    }
    return 0;
}

template <class CI> void CComponentSystem::ResetActorGenerationsT(CCompactPool<CI, SComponentID> &components) {
    for (unsigned short i = 0; i < components.numitems; ++i) {
        if (components.owners[i].actor.genidx != 0xffff) {
            components.lookup.RemoveKey(components.owners[i]);
            components.owners[i].actor.genidx = 0;
            components.lookup.AddKeySorted(components.owners[i], i);
        }
    }
}

template <class CD> unsigned int CComponentSystem::RemoveActorBuiltDataT(CTableXT<typename CD::SBuilt> data, SActor actor) const {
    for (unsigned __int64 i = 0; i < data.Used(); i++) {
        typename CD::SBuilt &entry = data[i];
        if (entry.lookup.actorid == actor.idx) {
            data.Remove(i, 1);
            i--;
        } else if (entry.lookup.actorid > actor.idx)
            entry.lookup.actorid--;
    }
    return 1;
}

template <class CI> void CComponentSystem::SaveLoadEnabledComponentsT(CGameSaveStream &s, CCompactPool<CI, SComponentID> &components) {
    CncaGameSpace *gs = gamespace->GetST();
    unsigned short count = components.numitems;
    if (!saveall) {
        count = 0;
        for (unsigned __int64 i = 0; i < savecomponents.Used(); ++i)
            count += savecomponents[i].Magnitude() + 1;
    }
    s.Copy(count);
    unsigned __int64 currange = 0;
    unsigned short sparseidx = 0;
    for (unsigned short i = 0; i < count; ++i) {
        unsigned short poolidx = 0xffff;
        CSymbol64 nodeid = kEmptySymbol;
        CSymbol64 name = kEmptySymbol;
        unsigned short entryidx = i;
        if (s.Saving()) {
            if (!saveall) {
                if (sparseidx > savecomponents[currange].h)
                    ++currange;
                if (sparseidx < savecomponents[currange].l)
                    sparseidx = savecomponents[currange].l;
                entryidx = components.GetEntryIndex(components.HandleFromSparseIndex(sparseidx));
                ++sparseidx;
            }
            SComponentID compid = components.owners[entryidx];
            poolidx = compid.actor.poolidx;
            nodeid = gs->ActorNodeID(compid.actor);
            name = compid.componentname;
        }
        s.Copy(poolidx);
        s.Copy(nodeid);
        s.Copy(name);
        unsigned char disabledflags;
        if (s.Saving())
            disabledflags = components.disabled[entryidx].Field(0xff, 0);
        s.Copy(disabledflags);
        if (s.Loading()) {
            SActor actor;
            SCompactPoolHandle hcomp;
            if (poolidx == 0xffff) {
                if (gs->LocalActor(nodeid, actor))
                    hcomp = Component(actor, name);
            } else if (gs->LocalPooledActor(nodeid, actor)) {
                actor.poolidx = poolidx;
                hcomp = Component(actor, name);
            }
            if (components.IsValidHandle(hcomp)) {
                EnableComponent(hcomp, (EComponentEnableCategory)~disabledflags);
                DisableComponent(hcomp, (EComponentEnableCategory)disabledflags);
            }
        }
    }
}

}

namespace NRadEngine {
inline void CComponentSystem::ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
}

namespace NRadEngine {
inline int CComponentSystem::SaveLoadComponent(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID) { return 0; }
inline CComponentSystemMT *CComponentSystem::GetBaseMT() { return (CComponentSystemMT *)this; }
}

namespace NRadEngine {
inline unsigned int CComponentSystem::IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
inline SComponentID CComponentSystem::ComponentID(SCompactPoolHandle h) const { return ComponentGUID(h).componentid; }
inline SActor CComponentSystem::ComponentOwner(SCompactPoolHandle h) const { return ComponentGUID(h).componentid.actor; }
}

#include "engine/libs/essentials/csymbol64.h"
inline void NRadEngine::CComponentSystem::StaticParentInfo(CSymbol64 &a0, CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CPresence::Category_(); a1 = ::NRadEngine::CPresence::Identity_(); } else ::NRadEngine::CPresence::StaticParentInfo(a0, a1, a2 - 1); }
