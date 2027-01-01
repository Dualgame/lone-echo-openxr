#pragma once
#include <stddef.h>
#include "containers/cmap.h"
#include "containers/cflags.h"
#include "threading/cdeferredmethodqueue.h"
#include "components/sactor.h"
#include "components/sactordata.h"
#include "containers/cbitmap.h"
#include "containers/ctablext.h"
#include "containers/cfixedstring.h"
#include "containers/csimplepool.h"
#include "containers/cset.h"
#include "engine/libs/components/cactordataresource.h"
#include "events/ceventdb.h"
#include "numerics/ctransf.h"
#include "physics/cphid.h"
#include "resource/cfileresourcetable.h"
#include "threading/clockfreequeue.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine { class CActorDataInstance; class CResourceInstance; class CParticleEffectNodeHandle; }

namespace NRadEngine {

class CAllocator;
class CncaGame;
class CClock;
class CLevel;
class CArchiveResource;
class CGameLevelInstance;
class CComponentSystem;
struct TTaskGroup;
class CArchive; class CBVHHitUserData; class CGFullScreenEffectSettings; class CGMaterial; class CGMaterialFX; class CGameSaveStream;
class CLevelLoadOptions; class CLevelLoadSet; class CMemBlock; class CNode3D; class CPhBody; class CPhId; class CPhTarget; class CPhZone;
class CRay; class CResourceTable; class CTransfQ; class CTransfQS; class CUI2; class C3Vector;
struct CComponentSystemMT; struct CncaGameMT; struct SBVHHit; struct SComponentEvent; struct SComponentSpaceData; struct SDynRayQueryResults;
struct SNodeGraph; struct SPhQueryCollisionRequest; struct SPhRegionEventRecord; struct SShapeLists;
enum EExclusiveUpdatePriority : int;

class CncaGameSpace {
public:
    struct MT;
    struct SComponentSystemInitMethod {
        TMethod<int (CComponentSystem::*)(), 24> method;
        CComponentSystem *compsys;
    };
    struct SComponentSystemUpdate {
        CComponentSystem *compsys;
        const CSymbol64 *compsysaccess;
        TMethod<void (CComponentSystem::*)(), 24> method;
        TTaskGroup *taskgroup;
        unsigned short startpriority;
        unsigned short endpriority;
        unsigned int isglobal;
        static __int64 Compare(const SComponentSystemUpdate &, const SComponentSystemUpdate &);
    };
    struct SComponentSystemExclusiveUpdate {
        CComponentSystem *compsys;
        TMethod<void (CComponentSystem::*)(), 24> method;
    };
    CAllocator *allocator;
    CncaGame *game;
    const CClock *clock;
    CncaGameSpace *parent;
    CTable<CncaGameSpace *> children;
    CFixedStringT<128> levelnamestr;
    CSymbol64 levelname;
    CLevel *level;
    CArchiveResource *levelarchive;
    CGameLevelInstance *levelinstance;
    CTable<const SNodeGraph *> nodegraphs;
    CTransfQ cachedleveltoworld;
    CTransfQ cachedworldtolevel;
    CFileResourceTable rtable;
    CSymbol64 activecheckpoint;
    __int64 nextactivecheckpoint;
    CTable<CActorDataInstance *> actordatainstances;
    CTable<CResourceInstance *> componentinstances;
    CDeferredMethodQueue methodqueue;
    const SActorData::SResource *actordata;
    CBitMap actordisabled;
    CTableXT<CBitMap> pooldisabled;
    CTableXT<CSimplePool<unsigned short, unsigned short> > actorpools;
    CMap<CSymbol64, CComponentSystem *> compsysmap;
    CMapXT<CSymbol64, CTable<CComponentSystem *> > compsysbytype;
    CTable<SComponentSystemInitMethod> initmethods;
    CTable<unsigned short> initpriorities;
    CTable<SComponentSystemUpdate> updates;
    CLockFreeQueue<SComponentSystemExclusiveUpdate> exclusiveupdatequeues[2];
    CTableXT<CParticleEffectNodeHandle> physeffects;
    unsigned int archiveloaded;
    float levelvolume;
    CPhTarget volumeevt;
    CPhTarget portalenterevt;
    CPhTarget portalexitevt;
    unsigned __int64 volumecb;
    unsigned __int64 portalentercb;
    unsigned __int64 portalexitcb;
    CEventDB eventdb;
    unsigned __int64 firstupdatebeforeidx;
    unsigned __int64 firstupdateidx;
    unsigned __int64 firstupdateafteridx;
    unsigned __int64 firstupdaterenderidx;
    unsigned __int64 updateidx;
    unsigned short updatepri;
    unsigned short updateendpri;
    CFlagsT<unsigned int, 1> flags;
    unsigned __int64 invisiblecount;
    const CTable<CComponentSystem *> *FindComponentSystemsOfTypeMT(CSymbol64 type) { return FindComponentSystemsOfType(type); }
#ifdef _MSC_VER
    template <class T> const CTable<typename T::MT *> *FindComponentSystemsOfTypeMT() { return (const CTable<typename T::MT *> *)FindComponentSystemsOfType(T::Identity_()); }
#else  // clang finds the constructor of that name with typename
    template <class T> const CTable<struct T::MT *> *FindComponentSystemsOfTypeMT() { return (const CTable<struct T::MT *> *)FindComponentSystemsOfType(T::Identity_()); }
#endif
    template <class T> T *FindComponentSystem() { return prcast_<T>(FindComponentSystem(T::Identity_())); }
    template <class T> typename T::MT *FindComponentSystemMT() {
        T *compsys = FindComponentSystem<T>();
        return compsys ? compsys->GetMT() : 0;
    }
    template <class T> const typename T::MT *FindComponentSystemMT() const {
        const T *compsys = static_cast<const T *>(FindComponentSystem(T::Identity_()));
        return compsys ? compsys->GetMT() : 0;
    }
    template <class T> void RegisterInit(int (T::*method)(), unsigned short priority) {
        T *system = FindComponentSystem<T>();
        if (system)
            RegisterInit(system, static_cast<int (CComponentSystem::*)()>(method), priority);
    }
    template <class T> void SetInitPriority(int (T::*method)(), unsigned short priority) {
        T *system = FindComponentSystem<T>();
        if (system)
            SetInitPriority(system, static_cast<int (CComponentSystem::*)()>(method), priority);
    }
    template <class T> void RegisterUpdate(void (T::*method)(), unsigned short priority, unsigned short endpriority,
                                           unsigned int flags, const CSymbol64 *name) {
        T *system = FindComponentSystem<T>();
        if (system)
            RegisterUpdate(system, static_cast<void (CComponentSystem::*)()>(method), priority, endpriority, flags, name);
    }
protected:
    int ValidateComponentSystemUpdates();
    void InitializeCsTypesTable();
    void ShutdownCsTypesTable();
    void AddUpdateTask(CncaGameSpace::SComponentSystemUpdate &);
    int SaveLoad(CGameSaveStream &);
    int SaveLoadModel(CGameSaveStream &);
    void FinalizeSaveLoad();
    void ReportArchiveUnload(CArchiveResource &);
    void OnArchiveUnload(CArchiveResource &);
    void ReportGamespaceUnload();
    void ReportGamespaceEnabled();
    void ReportGamespaceDisabled();
    void SetAsLoader(CLevelLoadSet &) const;
    static unsigned int VolumeCB(const SPhRegionEventRecord &);
    static unsigned int PortalEnterCB(const SPhRegionEventRecord &);
    static unsigned int PortalExitCB(const SPhRegionEventRecord &);
public:
    MT *GetMT() { return (MT *)this; }
    const MT *GetMT() const { return (const MT *)this; }
    CncaGameSpace * GetST();
    const CncaGameSpace * GetST() const;
    CncaGameSpace * UnsafeGetST() { return this; }
    unsigned int CanAccessST() const;
    unsigned int InvokingDeferredMethods() const { return flags.True(0x40); }
    unsigned int RunningDeferredEvents() const;

    CncaGameSpace();
    ~CncaGameSpace();
    CAllocator * Allocator() const { return allocator; }
    void Initialize(CAllocator *, CncaGame *);
    void Shutdown();
    unsigned int Initializing() const { return flags.True(0x1); }
    unsigned int Initialized() const { return flags.False(0x1); }
    unsigned int Aborted() const { return flags.True(0x2); }
    unsigned int ShuttingDown() const { return flags.True(0xc); }
    unsigned int Enabled() const { return flags.False(0x100); }
    unsigned int Disabled() const { return flags.True(0x100); }
    unsigned int Enabling() const { return flags.True(0x200); }
    CncaGameSpace * Parent() { return parent; }
    const CncaGameSpace * Parent() const { return parent; }
    CncaGameSpace * Child(unsigned __int64 i) { return i < children.Used() ? children[i] : 0; }
    MT * ParentMT();
    MT * ChildMT(unsigned __int64);
    void LinkToParent(CncaGameSpace *);
    int LoadLevel(CSymbol64, CLevelLoadOptions &);
    int LoadDynamicLevel(CSymbol64, const CTable<SNodeGraph const *> *, const SActorData::SResource &, const CTable<CSymbol64> &, const CTable<void *> &, CArchiveResource *);
    int RemoveLevelReferences();
    int UnloadLevel();
    void AbortInitialization();
    int Enable();
    int Disable();
    CSymbol64 ActiveCheckpoint() const;
    void SetActiveCheckpoint(CSymbol64);
    unsigned int Dynamic() const { return flags.True(0x400); }
    unsigned int NoSave() const { return flags.True(0x800); }
    void SetNoSave(unsigned int on) { flags.SetTo(0x800, on); }
    int SaveGame(CMemBlock &);
    int LoadGame(CMemBlock &);
    int PrepareForLoad();
    void DestroyTransferableActorEvents();
    float CalculateShapeVolume(const CSet<CSymbol64, CTable> &) const;
    int CreateComponentSystems(const SComponentSpaceData &);
    int DeleteComponentSystems();
    int InstallComponentSystem(CComponentSystem * &, CSymbol64);
    int InitializeComponentSystems();
    SActorGUID AllocatePooledActor(CSymbol64);
    void FreePooledActor(SActor);
    unsigned __int64 NumPooledActors(CSymbol64);
    unsigned __int64 AvailablePooledActors(CSymbol64);
    unsigned int Actor(CSymbol64, CncaGameSpace *&, SActor &);
    unsigned int ActorMT(CSymbol64, MT *&, SActor &);
    unsigned int LocalActor(CSymbol64, SActor &) const;
    unsigned int PooledActor(CSymbol64, CncaGameSpace *&, SActor &);
    unsigned int PooledActorMT(CSymbol64, MT *&, SActor &);
    unsigned int LocalPooledActor(CSymbol64, SActor &) const;
    const SActorData::SResource &ActorData() const;
    CSymbol64 ActorName(SActor) const;
    CSymbol64 ActorNodeID(SActor) const;
    CSymbol64 ActorPrefabID(SActor) const;
    CSymbol64 ActorArchive(SActor) const;
    const char *ActorDisplayName(SActor actor) const {
        RAD_ASSERT(actordata != 0);
        RAD_ASSERT(actor.idx < actordata->ActorCount());
        return actordata->DisplayName(actor.idx);
    }
    const char *ActorShortDisplayName(SActor) const;
    unsigned int ActorSaves(SActor) const;
    unsigned int ActorTransferable(SActor) const;
    unsigned __int64 NumComponentSystems() const;
    CComponentSystem * ComponentSystemByIndex(unsigned __int64);
    const CComponentSystem * ComponentSystemByIndex(unsigned __int64) const;
    const CComponentSystem *FindComponentSystem(CSymbol64 name) const {
        unsigned __int64 index = (unsigned __int64)-1;
        if (compsysmap.FindKey(name, index))
            return compsysmap.GetValue(index);
        return 0;
    }
    CComponentSystem *FindComponentSystem(CSymbol64 name) {
        unsigned __int64 index = (unsigned __int64)-1;
        if (compsysmap.FindKey(name, index))
            return compsysmap.GetValue(index);
        return 0;
    }
    CComponentSystemMT * FindComponentSystemMT(CSymbol64);
    const CComponentSystemMT * FindComponentSystemMT(CSymbol64) const;
    const CTable<CComponentSystem *> *FindComponentSystemsOfType(CSymbol64);
    unsigned int GlobalFindComponentSystem(CSymbol64, CTable<CComponentSystem *> *);
    template <class T> unsigned int GlobalFindComponentSystem(CTable<T *> *systems) {
        return GlobalFindComponentSystem(T::Identity_(), (CTable<CComponentSystem *> *)systems);
    }
    unsigned int GlobalFindComponentSystem(CSymbol64, CTable<CComponentSystem const *> *) const;
    template <class T> unsigned int GlobalFindComponentSystemMT(CTable<typename T::MT *> *systems) {
        return GlobalFindComponentSystem(T::Identity_(), (CTable<CComponentSystem *> *)systems);
    }
    template <class T> unsigned int GlobalFindComponentSystemMT(CTable<typename T::MT const *> *systems) const {
        return GlobalFindComponentSystem(T::Identity_(), (CTable<CComponentSystem const *> *)systems);
    }
    unsigned __int64 NumGameSpaces() const;

    void RegisterInit(CComponentSystem *, int (CComponentSystem::*)(), unsigned short);
    void SetInitPriority(CComponentSystem *, int (CComponentSystem::*)(), unsigned short);
    void UnregisterInit(CComponentSystem *, int (CComponentSystem::*)());
    void RegisterUpdate(CComponentSystem *, void (CComponentSystem::*)(), unsigned short, unsigned short, unsigned int,
                        const CSymbol64 *);
    void UnregisterUpdate(CComponentSystem *, void (CComponentSystem::*)());
    void RegisterExclusiveUpdate(CComponentSystem *, void (CComponentSystem::*)(), EExclusiveUpdatePriority);
    void UnregisterEventListeners(void *p);
    void BeginUpdate(unsigned __int64);
    unsigned int QueueTasksToNextSync(unsigned short &);
    void AdvanceToNextSync(unsigned short);
    void EndUpdate(unsigned __int64);
    void DisabledUpdate(unsigned __int64);
    void UpdateEffects();
    void ExclusiveUpdate(EExclusiveUpdatePriority);
    CDeferredMethodQueue &MethodQueue() { return methodqueue; }
    const CDeferredMethodQueue & MethodQueue() const { return methodqueue; }
    CDeferredMethodQueue &__MethodQueue() { return MethodQueue(); }
    CDeferredMethodMarker DeferredMethodMarker() const;
    unsigned int StaticRaycast(const CRay &, SBVHHit &, MT * &) const;
    unsigned int StaticRaycastOccluded(const C3Vector &, const C3Vector &) const;
    unsigned int LocalStaticRaycast(const CRay &, SBVHHit &) const;
    unsigned int LocalStaticRaycastOccluded(const C3Vector &, const C3Vector &) const;
    const CGMaterialFX * GetMaterialFX(const SBVHHit &) const;
    const CGMaterialFX * GetMaterialFX(const CBVHHitUserData &) const;
    const CGMaterialFX * GetMaterialFX(CSymbol64) const;
    const CGMaterial * GetMaterial(const SBVHHit &) const;
    unsigned int IntersectDynamicBody(const CRay &, SDynRayQueryResults &, CFlagsT<unsigned int,1>, CPhId, unsigned int) const;
    unsigned int QueryCollision(SPhQueryCollisionRequest &, CPhId) const;
    CPhBody * ResolveBody(CPhId) const;
    CPhTarget PhTarget(CPhId) const;
    CPhZone * ResolveZone() const;
    CncaGame * Game() { return game; }
    CLevel * Level() { return level; }
    const CLevel * LevelMT() const { return level; }
    const CGFullScreenEffectSettings & LevelFSEffectsSettings() const;
    unsigned __int64 NumNodeGraphs() const;
    void NodeGraphs(CTable<SNodeGraph const *> &) const;
    unsigned int IsSubActor(SActor, SActor) const;
    const char * LevelNameStr() const { return ""; }
    CSymbol64 LevelName() const { return levelname; }
    CArchive & LevelArchive();
    CResourceTable & ResourceTable();
    unsigned int LevelArchiveLoaded();
    float LevelVolume() const;
    unsigned int LevelHasVolumes() const;
    unsigned int LevelHasPortals() const;
    CEventDB & EventDB();
    CUI2 * UI2();
    unsigned int LoadingSaveData() const;
    unsigned int SavingSaveData() const;
    void ComputeLevelToWorld(CTransfQ &) const;
    void ComputeWorldToLevel(CTransfQ &) const;
    void ComputeLocalToLevel(CTransfQ &, const CNode3D &) const;
    void ComputeLevelToLocal(CTransfQ &, const CNode3D &) const;
    void ComputeParentToLevel(CTransfQ &, const CNode3D &) const;
    void ComputeLevelToParent(CTransfQ &, const CNode3D &) const;
    CncaGameMT * GameMT() const;
    MT *GameSpaceMT(CSymbol64) const;

    void SendComponentEvent(CSymbol64, SActor, CSymbol64);
    void SendComponentEvent(const SComponentEvent &);
    void SendComponentEventGlobal(CSymbol64, SActor, CSymbol64);
    void SendComponentEventGlobal(const SComponentEvent &);
    void SendEventGlobal(CSymbol64, const void *, unsigned __int64, CSymbol64);
    const CClock *GlobalClock() const;
    const CClock * Clock() const { return clock ? clock : GlobalClock(); }
    void SetClock(const CClock *c) { clock = c; }
    unsigned __int64 FrameNumber() const;
    void LoadLevelSet(const CLevelLoadSet &);
    void PushLevelSet(const CLevelLoadSet &);
    void PopLevelSet();
    unsigned int LoadingLevels() const;
    unsigned int LoadingActiveLevels() const;
    unsigned int LookupSceneSetSet(CSymbol64) const;
    unsigned int LookupSceneSetGroup(CSymbol64) const;
    unsigned int GetSceneSetActiveMaskBit(unsigned __int64) const;
    unsigned int GetSceneSetActiveViewportMask(unsigned __int64) const;
    void LockSceneSet(unsigned int);
    void UnlockSceneSet(unsigned int);
    unsigned int IsSceneSetLocked(unsigned int) const;
    void ForceActivateSceneSetGroup(unsigned int, unsigned int);
    void ForceActivateSceneSet(unsigned int, unsigned int, unsigned int);
    void ForceDeactivateSceneSetGroup(unsigned int, unsigned int);
    void ForceDeactivateSceneSet(unsigned int, unsigned int, unsigned int);
    void ActivateSceneSetGroup(unsigned int, unsigned int);
    void ActivateSceneSet(unsigned int, unsigned int, unsigned int);
    void DeactivateSceneSetGroup(unsigned int, unsigned int);
    void DeactivateSceneSet(unsigned int, unsigned int, unsigned int);
    void SetLightEnabled(CSymbol64, unsigned int, unsigned int);
    void SetLightColor(CSymbol64, C3Vector, unsigned int);
    void SetLightIntensity(CSymbol64, float, unsigned int);
    void SetLightAttenuation(CSymbol64, float, unsigned int);
    void FadeLights(CSymbol64, unsigned int, float);
    void ApplyLevelFullScreenEffects();
    void RemoveLevelFullScreenEffects();
    void SetFullScreenExposure(float);
    void SetFullScreenBloom(float);
    void SetFullScreenTint(C3Vector, float);
    void SetFullScreenGrading(C3Vector, C3Vector, C3Vector, float);
    void SetFullScreenFoliageAnimationIntensity(float);
    void SetVisible(unsigned int);
    void DeferredSetVisible(unsigned int);
    unsigned int Visible() const { return invisiblecount == 0; }
    const SShapeLists & ShapeLists() const;
    unsigned int ActorEnabled(SActor);
    unsigned int ActorDisabled(SActor);
    void EnableActor(SActor);
    void DisableActor(SActor);
    void LODEnableActor(::NRadEngine::SActor);
    void LODDisableActor(::NRadEngine::SActor);
    void Translate(const C3Vector &);
    void LocalTeleport(SActor, CTransfQ);
    void WorldTeleport(SActor, CTransfQ);
    void CreateParticleEffect(CSymbol64, CTransfQS);
    void DeferredLockSceneSet(unsigned int);
    void DeferredUnlockSceneSet(unsigned int);
    void DeferredForceActivateSceneSetGroup(unsigned int, unsigned int);
    void DeferredForceActivateSceneSet(unsigned int, unsigned int, unsigned int);
    void DeferredForceDeactivateSceneSetGroup(unsigned int, unsigned int);
    void DeferredForceDeactivateSceneSet(unsigned int, unsigned int, unsigned int);
    void DeferredActivateSceneSetGroup(unsigned int, unsigned int);
    void DeferredActivateSceneSet(unsigned int, unsigned int, unsigned int);
    void DeferredDeactivateSceneSetGroup(unsigned int, unsigned int);
    void DeferredDeactivateSceneSet(unsigned int, unsigned int, unsigned int);
    void DeferredSetLightEnabled(CSymbol64, unsigned int, unsigned int);
    void DeferredSetLightColor(CSymbol64, C3Vector, unsigned int);
    void DeferredSetLightIntensity(CSymbol64, float, unsigned int);
    void DeferredSetLightAttenuation(CSymbol64, float, unsigned int);
    void DeferredFadeLights(CSymbol64, unsigned int, float);
    void DeferredApplyLevelFullScreenEffects();
    void DeferredRemoveLevelFullScreenEffects();
    void DeferredSetFullScreenExposure(float);
    void DeferredSetFullScreenBloom(float);
    void DeferredSetFullScreenTint(C3Vector, float);
    void DeferredSetFullScreenGrading(C3Vector, C3Vector, C3Vector, float);
    void DeferredSetFullScreenFoliageAnimationIntensity(float);
    void DeferredEnableActor(SActor);
    void DeferredDisableActor(SActor);
    void DeferredLODEnableActor(::NRadEngine::SActor);
    void DeferredLODDisableActor(::NRadEngine::SActor);
    void DeferredLocalTeleport(SActor, CTransfQ);
    void DeferredWorldTeleport(SActor, CTransfQ);
    void DeferredCreateParticleEffect(CSymbol64, CTransfQS);
    template <unsigned int (*CB)(const SPhRegionEventRecord &)> void CreateTransferableActorEvent(const CSet<CSymbol64, CTable> &, CPhTarget &, unsigned __int64 &);
    template <class T> typename T::MT *GameMT() const { return static_cast<T *>(game)->GetMT(); }
    template <class E> void UnregisterEventListener(unsigned __int64 id);
    template <class E, class CS, unsigned int (CS::*M)(const E &)> unsigned __int64 RegisterEventListener(CS *, CSymbol64);
    template <class E> void SendEvent(const E &, CSymbol64);
};
struct CncaGameSpace::MT : public CncaGameSpace {};
inline unsigned int CncaGameSpace::ActorDisabled(SActor actor) {
    RAD_ASSERT(actor.idx < actordata->ActorCount());
    const unsigned int pooled = actor.poolidx != 0xffff;
    RAD_ASSERT(!pooled || actor.poolidx < actordata->numpooled[actor.idx]);
    if (pooled)
        return pooldisabled[actor.idx].True(actor.poolidx);
    else
        return actordisabled.True(actor.idx);
}
inline const SActorData::SResource &CncaGameSpace::ActorData() const {
    RAD_ASSERT(actordata != 0);
    return *actordata;
}
inline unsigned int CncaGameSpace::ActorTransferable(SActor actor) const { RAD_ASSERT(actordata != 0); RAD_ASSERT(actor.idx < actordata->ActorCount()); return actordata->transferable.True(actor.idx); }
inline CSymbol64 CncaGameSpace::ActorNodeID(SActor actor) const { RAD_ASSERT(actordata != 0); RAD_ASSERT(actor.idx < actordata->ActorCount()); return actordata->nodeids[actor.idx]; }
inline CncaGameSpace::MT *CncaGameSpace::ParentMT() { return parent->GetMT(); }

static_assert(sizeof(CncaGameSpace) == 0x9d8, "CncaGameSpace size");
static_assert(sizeof(CncaGameSpace::SComponentSystemUpdate) == 56, "SComponentSystemUpdate size");
static_assert(sizeof(CncaGameSpace::SComponentSystemInitMethod) == 32, "SComponentSystemInitMethod size");
static_assert(offsetof(CncaGameSpace, methodqueue) == 0x250, "methodqueue");
static_assert(offsetof(CncaGameSpace, compsysmap) == 0x4e8, "compsysmap");
static_assert(offsetof(CncaGameSpace, flags) == 0x9cc, "flags");
static_assert(offsetof(CncaGameSpace, eventdb) == 0x960, "eventdb");
static_assert(offsetof(CncaGameSpace, actordata) == 0x448, "actordata");

}
#include "engine/libs/presence/cpresence.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/physics/cphparticle.h"
#include "engine/libs/resource/cresourceinstance.h"
#include <stddef.h>
namespace NRadEngine {
class CActorDataInstance : public ::NRadEngine::CResourceInstanceT<::NRadEngine::CActorDataResource> {
public:
};
}
static_assert(sizeof(::NRadEngine::CActorDataInstance) == 24, "sizeof NRadEngine::CActorDataInstance");
namespace NRadEngine {
struct SDynRayQueryResults {
    SDynRayQueryResults();
    ::NRadEngine::C3Vector colpt;
    ::NRadEngine::C3Vector colnml;
    ::NRadEngine::CPhSamplePoint smplept;
    float toc;
    ::NRadEngine::CPhTarget phtarget;
    unsigned int hit;
    ::NRadEngine::SPad<4> pad;
};
}
static_assert(sizeof(::NRadEngine::SDynRayQueryResults) == 80, "sizeof NRadEngine::SDynRayQueryResults");
static_assert(offsetof(::NRadEngine::SDynRayQueryResults, colpt) == 0, "offsetof NRadEngine::SDynRayQueryResults::colpt");
static_assert(offsetof(::NRadEngine::SDynRayQueryResults, colnml) == 12, "offsetof NRadEngine::SDynRayQueryResults::colnml");
static_assert(offsetof(::NRadEngine::SDynRayQueryResults, smplept) == 24, "offsetof NRadEngine::SDynRayQueryResults::smplept");
static_assert(offsetof(::NRadEngine::SDynRayQueryResults, toc) == 44, "offsetof NRadEngine::SDynRayQueryResults::toc");
static_assert(offsetof(::NRadEngine::SDynRayQueryResults, phtarget) == 48, "offsetof NRadEngine::SDynRayQueryResults::phtarget");
static_assert(offsetof(::NRadEngine::SDynRayQueryResults, hit) == 72, "offsetof NRadEngine::SDynRayQueryResults::hit");
static_assert(offsetof(::NRadEngine::SDynRayQueryResults, pad) == 76, "offsetof NRadEngine::SDynRayQueryResults::pad");
namespace NRadEngine {
enum EExclusiveUpdatePriority : int { eExclusiveUpdatePriorityNormal = 0, eExclusiveUpdatePriorityLevelLoad = 1, eNumExclusiveUpdatePriorities = 2 };
}
#include <limits>
#include <math.h>
namespace NRadEngine {
inline SDynRayQueryResults::SDynRayQueryResults()
    : colpt(0.0f), colnml(0.0f), smplept(0xffffffff, CPhSamplePoint::eInvalid, 0.0f, 0.0f, 0.0f), toc(HUGE_VALF),
      phtarget(), hit(0), pad(0) {}
}

#include "engine/libs/numerics/ctransf.h"
inline void NRadEngine::CncaGameSpace::DeferredWorldTeleport(::NRadEngine::SActor actor, ::NRadEngine::CTransfQ transf)
{
    CDeferredMethodQueue::SFunctor2<void, CncaGameSpace, SActor, CTransfQ>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::WorldTeleport, actor, transf);
}

#include "engine/libs/archive/carchiveresource.h"
inline NRadEngine::CArchive &NRadEngine::CncaGameSpace::LevelArchive() { RAD_ASSERT(levelarchive); return levelarchive->Archive(); }
inline NRadEngine::CResourceTable &NRadEngine::CncaGameSpace::ResourceTable() { return rtable; }

namespace NRadEngine {
template <class E> inline void CncaGameSpace::UnregisterEventListener(unsigned __int64 id) { eventdb.UnregisterListener<E>(id); }
inline CSymbol64 CncaGameSpace::ActorName(SActor actor) const { RAD_ASSERT(actordata != 0); RAD_ASSERT(actor.idx < actordata->ActorCount()); return actordata->names[actor.idx]; }
template <class E> inline void CncaGameSpace::SendEvent(const E &evt, CSymbol64 name) { eventdb.FireEvent<E>(name, evt, 1); }
template <class E, class CS, unsigned int (CS::*M)(const E &)> inline unsigned __int64 CncaGameSpace::RegisterEventListener(CS *obj, CSymbol64 name) {
    return eventdb.RegisterListener<E>(name, CCallback<const E &, unsigned int>::template Create<CS, M>(obj));
}
inline void CncaGameSpace::DeferredDisableActor(SActor actor) {
    CDeferredMethodQueue::SFunctor1<void, CncaGameSpace, SActor>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::DisableActor, actor);
}
}

#include "engine/libs/essentials/utils.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/gs/cgfseffectsresource.h"
namespace NRadEngine {
inline __int64 CncaGameSpace::SComponentSystemUpdate::Compare(const SComponentSystemUpdate &a, const SComponentSystemUpdate &b) {
    __int64 result = CompareSimpleTypes<unsigned short, unsigned short>::Compare(a.startpriority, b.startpriority);
    if (result == 0)
        result = CompareSimpleTypes<unsigned short, unsigned short>::Compare(a.endpriority, b.endpriority);
    return result;
}
inline const char *CncaGameSpace::ActorShortDisplayName(SActor actor) const {
    RAD_ASSERT(actordata != 0);
    RAD_ASSERT(actor.idx < actordata->ActorCount());
    return actordata->ShortDisplayName(actor.idx);
}
inline unsigned int CncaGameSpace::ActorSaves(SActor actor) const { RAD_ASSERT(actordata != 0); RAD_ASSERT(actor.idx < actordata->ActorCount()); return actordata->save.True(actor.idx); }
inline CEventDB &CncaGameSpace::EventDB() { return eventdb; }
inline void CncaGameSpace::UnregisterEventListeners(void *owner) { eventdb.UnregisterListeners(owner); }
inline unsigned int CncaGameSpace::ActorEnabled(SActor actor) {
    RAD_ASSERT(actor.idx < actordata->ActorCount());
    const unsigned int pooled = actor.poolidx != 0xffff;
    RAD_ASSERT(!pooled || actor.poolidx < actordata->numpooled[actor.idx]);
    if (pooled)
        return pooldisabled[actor.idx].False(actor.poolidx);
    return actordisabled.False(actor.idx);
}
inline const CGFullScreenEffectSettings &CncaGameSpace::LevelFSEffectsSettings() const { RAD_ASSERT(level); return level->FSEffects()->Settings(); }
inline void CncaGameSpace::SetVisible(unsigned int visible) {
    RAD_ASSERT(invisiblecount <= 2);
    RAD_ASSERT(level != nullptr);
    if (visible)
        --invisiblecount;
    else
        ++invisiblecount;
    if (level) {
        if (invisiblecount == 0)
            level->SetVisible(1);
        else if (invisiblecount == 1)
            level->SetVisible(0);
    }
}
inline void CncaGameSpace::DeferredEnableActor(SActor actor) {
    CDeferredMethodQueue::SFunctor1<void, CncaGameSpace, SActor>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::EnableActor, actor);
}
inline void CncaGameSpace::DeferredSetFullScreenFoliageAnimationIntensity(float intensity) {
    CDeferredMethodQueue::SFunctor1<void, CncaGameSpace, float>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::SetFullScreenFoliageAnimationIntensity, intensity);
}
inline void CncaGameSpace::DeferredCreateParticleEffect(CSymbol64 effect, CTransfQS transf) {
    CDeferredMethodQueue::SFunctor2<void, CncaGameSpace, CSymbol64, CTransfQS>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::CreateParticleEffect, effect, transf);
}
inline void CncaGameSpace::DeferredSetVisible(unsigned int visible) {
    CDeferredMethodQueue::SFunctor1<void, CncaGameSpace, unsigned int>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::SetVisible, visible);
}
}

namespace NRadEngine {
inline void CncaGameSpace::DeferredLockSceneSet(unsigned int a0) {
    CDeferredMethodQueue::SFunctor1<void, CncaGameSpace, unsigned int>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::LockSceneSet, a0);
}
inline void CncaGameSpace::DeferredUnlockSceneSet(unsigned int a0) {
    CDeferredMethodQueue::SFunctor1<void, CncaGameSpace, unsigned int>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::UnlockSceneSet, a0);
}
inline void CncaGameSpace::DeferredForceActivateSceneSetGroup(unsigned int a0, unsigned int a1) {
    CDeferredMethodQueue::SFunctor2<void, CncaGameSpace, unsigned int, unsigned int>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::ForceActivateSceneSetGroup, a0, a1);
}
inline void CncaGameSpace::DeferredForceActivateSceneSet(unsigned int a0, unsigned int a1, unsigned int a2) {
    CDeferredMethodQueue::SFunctor3<void, CncaGameSpace, unsigned int, unsigned int, unsigned int>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::ForceActivateSceneSet, a0, a1, a2);
}
inline void CncaGameSpace::DeferredForceDeactivateSceneSetGroup(unsigned int a0, unsigned int a1) {
    CDeferredMethodQueue::SFunctor2<void, CncaGameSpace, unsigned int, unsigned int>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::ForceDeactivateSceneSetGroup, a0, a1);
}
inline void CncaGameSpace::DeferredForceDeactivateSceneSet(unsigned int a0, unsigned int a1, unsigned int a2) {
    CDeferredMethodQueue::SFunctor3<void, CncaGameSpace, unsigned int, unsigned int, unsigned int>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::ForceDeactivateSceneSet, a0, a1, a2);
}
inline void CncaGameSpace::DeferredActivateSceneSetGroup(unsigned int a0, unsigned int a1) {
    CDeferredMethodQueue::SFunctor2<void, CncaGameSpace, unsigned int, unsigned int>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::ActivateSceneSetGroup, a0, a1);
}
inline void CncaGameSpace::DeferredActivateSceneSet(unsigned int a0, unsigned int a1, unsigned int a2) {
    CDeferredMethodQueue::SFunctor3<void, CncaGameSpace, unsigned int, unsigned int, unsigned int>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::ActivateSceneSet, a0, a1, a2);
}
inline void CncaGameSpace::DeferredDeactivateSceneSetGroup(unsigned int a0, unsigned int a1) {
    CDeferredMethodQueue::SFunctor2<void, CncaGameSpace, unsigned int, unsigned int>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::DeactivateSceneSetGroup, a0, a1);
}
inline void CncaGameSpace::DeferredDeactivateSceneSet(unsigned int a0, unsigned int a1, unsigned int a2) {
    CDeferredMethodQueue::SFunctor3<void, CncaGameSpace, unsigned int, unsigned int, unsigned int>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::DeactivateSceneSet, a0, a1, a2);
}
inline void CncaGameSpace::DeferredSetLightEnabled(CSymbol64 a0, unsigned int a1, unsigned int a2) {
    CDeferredMethodQueue::SFunctor3<void, CncaGameSpace, CSymbol64, unsigned int, unsigned int>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::SetLightEnabled, a0, a1, a2);
}
inline void CncaGameSpace::DeferredSetLightColor(CSymbol64 a0, C3Vector a1, unsigned int a2) {
    CDeferredMethodQueue::SFunctor3<void, CncaGameSpace, CSymbol64, C3Vector, unsigned int>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::SetLightColor, a0, a1, a2);
}
inline void CncaGameSpace::DeferredSetLightIntensity(CSymbol64 a0, float a1, unsigned int a2) {
    CDeferredMethodQueue::SFunctor3<void, CncaGameSpace, CSymbol64, float, unsigned int>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::SetLightIntensity, a0, a1, a2);
}
inline void CncaGameSpace::DeferredSetLightAttenuation(CSymbol64 a0, float a1, unsigned int a2) {
    CDeferredMethodQueue::SFunctor3<void, CncaGameSpace, CSymbol64, float, unsigned int>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::SetLightAttenuation, a0, a1, a2);
}
inline void CncaGameSpace::DeferredFadeLights(CSymbol64 a0, unsigned int a1, float a2) {
    CDeferredMethodQueue::SFunctor3<void, CncaGameSpace, CSymbol64, unsigned int, float>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::FadeLights, a0, a1, a2);
}
inline void CncaGameSpace::DeferredApplyLevelFullScreenEffects() {
    CDeferredMethodQueue::SFunctor0<void, CncaGameSpace>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::ApplyLevelFullScreenEffects);
}
inline void CncaGameSpace::DeferredRemoveLevelFullScreenEffects() {
    CDeferredMethodQueue::SFunctor0<void, CncaGameSpace>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::RemoveLevelFullScreenEffects);
}
inline void CncaGameSpace::DeferredSetFullScreenExposure(float a0) {
    CDeferredMethodQueue::SFunctor1<void, CncaGameSpace, float>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::SetFullScreenExposure, a0);
}
inline void CncaGameSpace::DeferredSetFullScreenBloom(float a0) {
    CDeferredMethodQueue::SFunctor1<void, CncaGameSpace, float>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::SetFullScreenBloom, a0);
}
inline void CncaGameSpace::DeferredSetFullScreenTint(C3Vector a0, float a1) {
    CDeferredMethodQueue::SFunctor2<void, CncaGameSpace, C3Vector, float>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::SetFullScreenTint, a0, a1);
}
inline void CncaGameSpace::DeferredSetFullScreenGrading(C3Vector a0, C3Vector a1, C3Vector a2, float a3) {
    CDeferredMethodQueue::SFunctor4<void, CncaGameSpace, C3Vector, C3Vector, C3Vector, float>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::SetFullScreenGrading, a0, a1, a2, a3);
}
inline void CncaGameSpace::DeferredLocalTeleport(SActor a0, CTransfQ a1) {
    CDeferredMethodQueue::SFunctor2<void, CncaGameSpace, SActor, CTransfQ>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::LocalTeleport, a0, a1);
}
}

inline void NRadEngine::CncaGameSpace::ShutdownCsTypesTable() { compsysbytype.Reset(); }

namespace NRadEngine { extern const unsigned __int64 kOutputLevelLoadsToConsole; }
namespace NRadEngine {
extern const unsigned __int64 kOutputLevelFSFXToConsole;
extern const unsigned __int64 kCalculateGameSpaceSaveBufferLen;
extern const unsigned __int64 kEstimateGameSpaceSaveBufferLen;
}
inline void NRadEngine::CncaGameSpace::UnregisterUpdate(CComponentSystem *compsys, void (CComponentSystem::*method)()) {
    for (unsigned __int64 i = updates.Used() - 1; i != (unsigned __int64)-1; --i) {
        SComponentSystemUpdate &update = updates[i];
        if (update.compsys == compsys && update.method == method) {
            updates.Remove(i, 1);
            flags.Set(0x10);
        }
    }
}

#include "engine/libs/threading/cdeferredmethodqueue.h"

namespace NRadEngine {
inline const CTable<CComponentSystem *> *CncaGameSpace::FindComponentSystemsOfType(CSymbol64 type)
{
    unsigned __int64 idx = (unsigned __int64)-1;
    if (compsysbytype.FindKey(type, idx))
        return &compsysbytype.GetValue(idx);
    return nullptr;
}
}

namespace NRadEngine {
inline unsigned __int64 CncaGameSpace::NumComponentSystems() const { return compsysmap.Used(); }
inline CComponentSystem *CncaGameSpace::ComponentSystemByIndex(unsigned __int64 i) { RAD_ASSERT(i < compsysbytype.Used()); return compsysmap[i].value; }
inline float CncaGameSpace::LevelVolume() const { return levelvolume; }
inline CSymbol64 CncaGameSpace::ActorPrefabID(SActor actor) const { RAD_ASSERT(actordata != 0); RAD_ASSERT(actor.idx < actordata->ActorCount()); return actordata->prefabids[actor.idx]; }
inline CSymbol64 CncaGameSpace::ActorArchive(SActor actor) const { RAD_ASSERT(actordata != 0); RAD_ASSERT(actor.idx < actordata->ActorCount()); return actordata->actorarchives[actor.idx]; }
}

namespace NRadEngine {
inline void CncaGameSpace::DeferredLODEnableActor(SActor actor) {
    CDeferredMethodQueue::SFunctor1<void, CncaGameSpace, SActor>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::LODEnableActor, actor);
}
inline void CncaGameSpace::DeferredLODDisableActor(SActor actor) {
    CDeferredMethodQueue::SFunctor1<void, CncaGameSpace, SActor>::QueueMethod(__MethodQueue(), this, &CncaGameSpace::LODDisableActor, actor);
}
}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::CncaGameSpace::ActiveCheckpoint() const { return activecheckpoint; }
