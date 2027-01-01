#pragma once

#include "engine/libs/numerics/cobb.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/runtime/data/cncaconnection.h"
#include <stddef.h>
namespace NRadEngine { class COBB; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14BioSporeSpawnerCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14BioSporeSpawnerCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame {
struct SR14BioSporeSpawnerCD : public ::NRadEngine::SncaComponentData {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCD) == 1, "sizeof NRadEngine::NRadGame::SR14BioSporeSpawnerCD");
struct NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CncaConnection biosporeactor;
    ::NRadEngine::CncaConnection followactor;
    ::NRadEngine::CSymbol64 followjoint;
    unsigned int maxspawned;
    unsigned int maxactive;
    float minspawndelay;
    float maxspawndelay;
    float minangle;
    float maxangle;
    float minspeed;
    float maxspeed;
    float minangularspeed;
    float maxangularspeed;
    float timetolive;
    float splatterangle;
    float damage;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::CTable<::NRadEngine::COBB> spawnvolumes;
    SProperties()
        : biosporeactor(), followactor(), followjoint(), maxspawned(0), maxactive(0), minspawndelay(0.25f), maxspawndelay(0.25f), minangle(0.0f), maxangle(360.0f), minspeed(0.0f), maxspeed(1.0f),
          timetolive(60.0f), splatterangle(0.0f), damage(0.0f), pad_(0), spawnvolumes() {
        flags.Set(0x2);
    }
    unsigned int DefaultActive() const;
    unsigned int SpawnAllOnInit() const;
    unsigned int UseOutwardExplosion() const;
    unsigned int VolumeFollowsActor() const;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties) == 184, "sizeof NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties, biosporeactor) == 32, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties::biosporeactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties, followactor) == 48, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties::followactor");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties, followjoint) == 64, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties::followjoint");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties, maxspawned) == 72, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties::maxspawned");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties, maxactive) == 76, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties::maxactive");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties, minspawndelay) == 80, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties::minspawndelay");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties, maxspawndelay) == 84, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties::maxspawndelay");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties, minangle) == 88, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties::minangle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties, maxangle) == 92, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties::maxangle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties, minspeed) == 96, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties::minspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties, maxspeed) == 100, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties::maxspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties, minangularspeed) == 104, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties::minangularspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties, maxangularspeed) == 108, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties::maxangularspeed");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties, timetolive) == 112, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties::timetolive");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties, splatterangle) == 116, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties::splatterangle");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties, damage) == 120, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties::damage");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties, pad_) == 124, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties, spawnvolumes) == 128, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties::spawnvolumes");
namespace NRadEngine { namespace NRadGame {
struct SR14BioSporeSpawnerCI {
public:
    unsigned __int64 dataidx = 0xffffffffffffffff;
    ::NRadEngine::C3Vector localpos;
    ::NRadEngine::C3Vector localdir;
    unsigned int numspawned = 0;
    volatile RAD_LONG numactive = 0;
    unsigned int currentmax = 0;
    unsigned int numqueued = 0;
    float spawntimer = 0.0f;
    unsigned int followjointindex = 0xffffffff;
    ::NRadEngine::CComponentHandle<::NRadEngine::CModelCS> hfollowmodel;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> hfollowtransform;
    ::NRadEngine::CTransfQ parentleveltf;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCI) == 184, "sizeof NRadEngine::NRadGame::SR14BioSporeSpawnerCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCI, localpos) == 8, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCI::localpos");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCI, localdir) == 20, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCI::localdir");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCI, numspawned) == 32, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCI::numspawned");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCI, numactive) == 36, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCI::numactive");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCI, currentmax) == 40, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCI::currentmax");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCI, numqueued) == 44, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCI::numqueued");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCI, spawntimer) == 48, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCI::spawntimer");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCI, followjointindex) == 52, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCI::followjointindex");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCI, hfollowmodel) == 56, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCI::hfollowmodel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCI, hfollowtransform) == 104, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCI::hfollowtransform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14BioSporeSpawnerCI, parentleveltf) == 152, "offsetof NRadEngine::NRadGame::SR14BioSporeSpawnerCI::parentleveltf");
namespace NRadEngine { namespace NRadGame {
class CR14BioSporeSpawnerCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14BioSporeSpawnerCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CTable<::NRadEngine::SCompactPoolHandle> spawnqueue;
protected:
    int InitBioSporeSpawnerCI(::NRadEngine::NRadGame::SR14BioSporeSpawnerCI &, const ::NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    void QueueSpawn(::NRadEngine::SCompactPoolHandle, unsigned int);
    void Spawn(::NRadEngine::SCompactPoolHandle);
    void ExclusiveUpdateSpawning();
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14BioSporeSpawnerCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14BioSporeSpawnerCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14BioSporeSpawnerCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14BioSporeSpawnerCS::MT *> &);
    ::NRadEngine::NRadGame::CR14BioSporeSpawnerCS * GetST();
    const ::NRadEngine::NRadGame::CR14BioSporeSpawnerCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14BioSporeSpawnerCS *> &);
    ::NRadEngine::NRadGame::CR14BioSporeSpawnerCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14BioSporeSpawnerCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14BioSporeSpawnerCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14BioSporeSpawnerCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14BioSporeSpawnerCD, 0>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14BioSporeSpawnerCD, 0 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14BioSporeSpawnerCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14BioSporeSpawnerCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14BioSporeSpawnerCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14BioSporeSpawnerCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14BioSporeSpawnerCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14BioSporeSpawnerCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14BioSporeSpawnerCD, 0>::SaveLoadData(data, s); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp) const { return components.Enabled(hcomp); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp, EComponentEnableCategory category) const { return components.disabled[components.GetEntryIndex(hcomp)].False(category); }
    virtual void EnableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { EnableComponentT(components, hcomp, category); }
    virtual void DisableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { DisableComponentT(components, hcomp, category); }
    virtual void Enable() { EnableT(components); }
    virtual void Disable() { DisableT(components); }
    virtual void AllocatePooledComponents(SActor actor) { AllocatePooledComponentsT(components, actor); }
    virtual void FreePooledComponents(SActor actor) { FreePooledComponentsT(components, actor); }
    virtual void ResetActorGenerations() { ResetActorGenerationsT(components); }
    virtual void SaveLoadEnabledComponents(CGameSaveStream &s) { SaveLoadEnabledComponentsT(s, components); }
    virtual int SaveLoadComponent(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentT(s, components, compid); }
    virtual unsigned int FirstActorComponent(SActor actor, SComponentID &compid) const { return FirstActorComponentT(components, actor, compid); }
    virtual unsigned int NextActorComponent(SComponentID &compid) const { return NextActorComponentT(components, compid); }
    virtual SCompactPoolHandle Component(SComponentID id) const { if (id.componentname == kEmptySymbol) id.componentname = Identity(); return components.HandleFromOwner(id); }
    virtual SCompactPoolHandle Component(SActor actor, CSymbol64 name) const { return Component(SComponentID(actor, name)); }
    virtual SCompactPoolHandle AnyComponent(SActor actor) const { SComponentID id(actor, kEmptySymbol); if (FirstActorComponentT(components, actor, id)) return components.HandleFromOwner(id); return SCompactPoolHandle(); }
    virtual SCompactPoolHandle AnyEnabledComponent(SActor actor) const {
        SComponentID compid(actor, kEmptySymbol);
        if (FirstActorComponentT(components, actor, compid) && Enabled(Component(actor, compid.componentname)))
            return components.HandleFromOwner(compid);
        while (NextActorComponentT(components, compid)) {
            if (Enabled(Component(actor, compid.componentname)))
                return components.HandleFromOwner(compid);
        }
        return SCompactPoolHandle();
    }
    virtual SComponentGUID ComponentGUID(SCompactPoolHandle handle) const { return SComponentGUID(gamespace->LevelName(), components.Owner(handle)); }
    virtual SComponentID ComponentID(SCompactPoolHandle hcomp) const { return components.Owner(hcomp); }
    virtual SActor ComponentOwner(SCompactPoolHandle h) const { return components.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { return components.IsValidHandle(h); }
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SR14BioSporeSpawnerCD>(*(CTableXT<SR14BioSporeSpawnerCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const {
        return RemoveActorPropertiesDataT<SR14BioSporeSpawnerCD>(*(CTableXT<SR14BioSporeSpawnerCD::SProperties> *)dest, actor);
    }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties> *a0) { datatable = a0; }
    CR14BioSporeSpawnerCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14BioSporeSpawnerCS();
    virtual int Initialize();
    virtual int Finalize();
    virtual int Shutdown();
    void Update();
    const ::NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties & SpawnerData(::NRadEngine::SCompactPoolHandle) const;
    void OnBioSporeDestroyed(::NRadEngine::SCompactPoolHandle);
    void StartSpawner(::NRadEngine::SCompactPoolHandle);
    void DeferredStartSpawner(::NRadEngine::SCompactPoolHandle);
    void StopSpawner(::NRadEngine::SCompactPoolHandle);
    void DeferredStopSpawner(::NRadEngine::SCompactPoolHandle);
    void ResetSpawner(::NRadEngine::SCompactPoolHandle);
    void DeferredResetSpawner(::NRadEngine::SCompactPoolHandle h) {
        ::NRadEngine::CDeferredMethodQueue::SFunctor1<void, CR14BioSporeSpawnerCS, ::NRadEngine::SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CR14BioSporeSpawnerCS::ResetSpawner, h);
    }
    void RestartSpawner(::NRadEngine::SCompactPoolHandle);
    void DeferredRestartSpawner(SCompactPoolHandle a0) {
        CDeferredMethodQueue::SFunctor1<void, CR14BioSporeSpawnerCS, SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CR14BioSporeSpawnerCS::RestartSpawner, a0);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14BioSporeSpawnerCS) == 344, "sizeof NRadEngine::NRadGame::CR14BioSporeSpawnerCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BioSporeSpawnerCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14BioSporeSpawnerCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BioSporeSpawnerCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14BioSporeSpawnerCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14BioSporeSpawnerCS, spawnqueue) == 288, "offsetof NRadEngine::NRadGame::CR14BioSporeSpawnerCS::spawnqueue");
struct NRadEngine::NRadGame::CR14BioSporeSpawnerCS::MT : public ::NRadEngine::NRadGame::CR14BioSporeSpawnerCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14BioSporeSpawnerCS::MT) == 344, "sizeof NRadEngine::NRadGame::CR14BioSporeSpawnerCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline CR14BioSporeSpawnerCS::CR14BioSporeSpawnerCS(const CComponentSystemInit &init)
    : CComponentSystem(init),
      datatable(0),
      spawnqueue(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr())) {}
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14BioSporeSpawnerCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(biosporeactor);
    RAD_INSPECT(followactor);
    RAD_INSPECT(followjoint);
    RAD_INSPECT(maxspawned);
    RAD_INSPECT(maxactive);
    RAD_INSPECT(minspawndelay);
    RAD_INSPECT(maxspawndelay);
    RAD_INSPECT(minangle);
    RAD_INSPECT(maxangle);
    RAD_INSPECT(minspeed);
    RAD_INSPECT(maxspeed);
    RAD_INSPECT(minangularspeed);
    RAD_INSPECT(maxangularspeed);
    RAD_INSPECT(timetolive);
    RAD_INSPECT(splatterangle);
    RAD_INSPECT(damage);
    RAD_INSPECT_FLAG(flags, 0x2u, "DefaultActive");
    RAD_INSPECT_FLAG(flags, 0x4u, "SpawnAllOnInit");
    RAD_INSPECT_FLAG(flags, 0x8u, "UseOutwardExplosion");
    RAD_INSPECT_FLAG(flags, 0x10u, "VolumeFollowsActor");
    RAD_INSPECT(pad_);
    RAD_INSPECT_TABLE(spawnvolumes, "spawnvolumes");
    return 0;
}
}}

namespace NRadEngine {
inline unsigned int NRadGame::SR14BioSporeSpawnerCD::SProperties::UseOutwardExplosion() const { return flags.True(8); }
}

inline unsigned int NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties::DefaultActive() const { return flags.True(2); }
inline unsigned int NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties::VolumeFollowsActor() const { return flags.True(0x10); }

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/cmodelcs.h"
#include "components/ctransformcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline void NRadEngine::NRadGame::CR14BioSporeSpawnerCS::StopSpawner(::NRadEngine::SCompactPoolHandle a0) { components.Disable(a0, 1); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14BioSporeSpawnerCD::SProperties::ComponentType() { return RAD_SYM("R14BioSporeSpawner"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
inline CR14BioSporeSpawnerCS::~CR14BioSporeSpawnerCS() {}
}}
