#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14RadiationShieldsCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { class CSoundCS; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14RadiationShieldsCS; }}
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { namespace NRadGame { enum ER14DamageType : int; } }
namespace NRadEngine { namespace NRadGame {
struct SR14RadiationShieldsCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RadiationShieldsCD) == 1, "sizeof NRadEngine::NRadGame::SR14RadiationShieldsCD");
struct NRadEngine::NRadGame::SR14RadiationShieldsCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    ::NRadEngine::CSymbol64 eventdamagedbyspore;
    ::NRadEngine::CSymbol64 eventdamagedbyradiation;
    ::NRadEngine::CSymbol64 eventdamagedbycystblast;
    ::NRadEngine::CSymbol64 eventdamagedbyscripting;
    static const unsigned __int64 kDataVersion;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14RadiationShieldsCD::SProperties) == 64, "sizeof NRadEngine::NRadGame::SR14RadiationShieldsCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationShieldsCD::SProperties, eventdamagedbyspore) == 32, "offsetof NRadEngine::NRadGame::SR14RadiationShieldsCD::SProperties::eventdamagedbyspore");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationShieldsCD::SProperties, eventdamagedbyradiation) == 40, "offsetof NRadEngine::NRadGame::SR14RadiationShieldsCD::SProperties::eventdamagedbyradiation");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationShieldsCD::SProperties, eventdamagedbycystblast) == 48, "offsetof NRadEngine::NRadGame::SR14RadiationShieldsCD::SProperties::eventdamagedbycystblast");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationShieldsCD::SProperties, eventdamagedbyscripting) == 56, "offsetof NRadEngine::NRadGame::SR14RadiationShieldsCD::SProperties::eventdamagedbyscripting");
namespace NRadEngine { namespace NRadGame {
struct SR14RadiationShieldsCI {
public:
    unsigned __int64 dataidx;
    float sus;
    ::NRadEngine::NRadGame::ER14DamageType lastdamagetype;
    ::NRadEngine::CSymbol64 lastdamagegamespace;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> transform;
    unsigned int player;
    unsigned int invulnerablecount;
    ::NRadEngine::SCompactPoolHandle hcomp;
    float prevgyps;
    ::NRadEngine::SPad<4> padding;
    volatile RAD_LONG gypsthisupdate;
    SR14RadiationShieldsCI();
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14RadiationShieldsCI) == 64, "sizeof NRadEngine::NRadGame::SR14RadiationShieldsCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationShieldsCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14RadiationShieldsCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationShieldsCI, sus) == 8, "offsetof NRadEngine::NRadGame::SR14RadiationShieldsCI::sus");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationShieldsCI, lastdamagetype) == 12, "offsetof NRadEngine::NRadGame::SR14RadiationShieldsCI::lastdamagetype");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationShieldsCI, lastdamagegamespace) == 16, "offsetof NRadEngine::NRadGame::SR14RadiationShieldsCI::lastdamagegamespace");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationShieldsCI, transform) == 24, "offsetof NRadEngine::NRadGame::SR14RadiationShieldsCI::transform");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationShieldsCI, player) == 40, "offsetof NRadEngine::NRadGame::SR14RadiationShieldsCI::player");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationShieldsCI, invulnerablecount) == 44, "offsetof NRadEngine::NRadGame::SR14RadiationShieldsCI::invulnerablecount");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationShieldsCI, hcomp) == 48, "offsetof NRadEngine::NRadGame::SR14RadiationShieldsCI::hcomp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationShieldsCI, prevgyps) == 52, "offsetof NRadEngine::NRadGame::SR14RadiationShieldsCI::prevgyps");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationShieldsCI, padding) == 56, "offsetof NRadEngine::NRadGame::SR14RadiationShieldsCI::padding");
static_assert(offsetof(::NRadEngine::NRadGame::SR14RadiationShieldsCI, gypsthisupdate) == 60, "offsetof NRadEngine::NRadGame::SR14RadiationShieldsCI::gypsthisupdate");
namespace NRadEngine { namespace NRadGame {
class CR14RadiationShieldsCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14RadiationShieldsCI,::NRadEngine::SComponentID> cis;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14RadiationShieldsCD::SProperties> * datatable;
    ::NRadEngine::CComponentHandle<::NRadEngine::CSoundCS> hsound;
protected:
    int InitShieldCI(::NRadEngine::NRadGame::SR14RadiationShieldsCI &, const ::NRadEngine::NRadGame::SR14RadiationShieldsCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14RadiationShieldsCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14RadiationShieldsCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14RadiationShieldsCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14RadiationShieldsCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14RadiationShieldsCS::MT *> &);
    ::NRadEngine::NRadGame::CR14RadiationShieldsCS * GetST();
    const ::NRadEngine::NRadGame::CR14RadiationShieldsCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14RadiationShieldsCS *> &);
    ::NRadEngine::NRadGame::CR14RadiationShieldsCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14RadiationShieldsCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14RadiationShieldsCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14RadiationShieldsCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14RadiationShieldsCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SR14RadiationShieldsCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14RadiationShieldsCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14RadiationShieldsCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14RadiationShieldsCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14RadiationShieldsCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14RadiationShieldsCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14RadiationShieldsCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14RadiationShieldsCD, 0>::SaveLoadData(data, s); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp) const { return cis.Enabled(hcomp); }
    virtual unsigned int Enabled(SCompactPoolHandle hcomp, EComponentEnableCategory category) const { return cis.disabled[cis.GetEntryIndex(hcomp)].False(category); }
    virtual void EnableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { EnableComponentT(cis, hcomp, category); }
    virtual void DisableComponent(SCompactPoolHandle hcomp, EComponentEnableCategory category) { DisableComponentT(cis, hcomp, category); }
    virtual void Enable() { EnableT(cis); }
    virtual void Disable() { DisableT(cis); }
    virtual void AllocatePooledComponents(SActor actor) { AllocatePooledComponentsT(cis, actor); }
    virtual void FreePooledComponents(SActor actor) { FreePooledComponentsT(cis, actor); }
    virtual void ResetActorGenerations() { ResetActorGenerationsT(cis); }
    virtual void SaveLoadEnabledComponents(CGameSaveStream &s) { SaveLoadEnabledComponentsT(s, cis); }
    virtual int SaveLoadComponent(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentT(s, cis, compid); }
    virtual unsigned int FirstActorComponent(SActor actor, SComponentID &compid) const { return FirstActorComponentT(cis, actor, compid); }
    virtual unsigned int NextActorComponent(SComponentID &compid) const { return NextActorComponentT(cis, compid); }
    virtual SCompactPoolHandle Component(SComponentID id) const { if (id.componentname == kEmptySymbol) id.componentname = Identity(); return cis.HandleFromOwner(id); }
    virtual SCompactPoolHandle Component(SActor actor, CSymbol64 name) const { return Component(SComponentID(actor, name)); }
    virtual SCompactPoolHandle AnyComponent(SActor actor) const {
        SComponentID id(actor, kEmptySymbol);
        if (FirstActorComponentT(cis, actor, id))
            return cis.HandleFromOwner(id);
        return SCompactPoolHandle();
    }
    virtual SCompactPoolHandle AnyEnabledComponent(SActor actor) const {
        SComponentID compid(actor, kEmptySymbol);
        if (FirstActorComponentT(cis, actor, compid) && Enabled(Component(actor, compid.componentname)))
            return cis.HandleFromOwner(compid);
        while (NextActorComponentT(cis, compid)) {
            if (Enabled(Component(actor, compid.componentname)))
                return cis.HandleFromOwner(compid);
        }
        return SCompactPoolHandle();
    }
    virtual SComponentGUID ComponentGUID(SCompactPoolHandle cmpt) const {
        return SComponentGUID(gamespace->LevelName(), cis.Owner(cmpt));
    }
    virtual SComponentID ComponentID(SCompactPoolHandle hcomp) const { return cis.Owner(hcomp); }
    virtual SActor ComponentOwner(SCompactPoolHandle h) const { return cis.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { if (h.index < cis.maxitems) { const SCompactPoolHandle *e = &cis.indirection[h.index]; if (e->generation == h.generation && e->index < cis.numitems) return 1; } return 0; }
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SR14RadiationShieldsCD>(*(CTableXT<SR14RadiationShieldsCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14RadiationShieldsCD>(*(CTableXT<SR14RadiationShieldsCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14RadiationShieldsCD::SProperties> * p) { datatable = p; }
    CR14RadiationShieldsCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14RadiationShieldsCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
    void UpdateRadiationAtShields();
    void UpdateModifySUs();
    void SetRadiationShields(::NRadEngine::SCompactPoolHandle, float);
    void IrradiateSUs(::NRadEngine::NRadGame::SR14RadiationShieldsCI &, float, ::NRadEngine::CSymbol64, ::NRadEngine::NRadGame::ER14DamageType);
    void IrradiateSUs(::NRadEngine::SCompactPoolHandle, float, ::NRadEngine::CSymbol64, ::NRadEngine::NRadGame::ER14DamageType);
    void IrradiateGyPs(::NRadEngine::SCompactPoolHandle, int);
    void ResetRadiationShields(::NRadEngine::SCompactPoolHandle);
    void ResetAllRadiationShields();
    float RadiationShields(::NRadEngine::SCompactPoolHandle) const;
    float MaxRadiationShields() const;
    void SetInvulnerable(::NRadEngine::SCompactPoolHandle, unsigned int);
    unsigned int Invulnerable(::NRadEngine::SCompactPoolHandle) const;
    void DeferredSetRadiationShields(::NRadEngine::SCompactPoolHandle, float);
    void DeferredIrradiateSUs(SCompactPoolHandle a0, float a1, CSymbol64 a2, ER14DamageType a3) {
        CDeferredMethodQueue::SFunctor4<void, CR14RadiationShieldsCS, SCompactPoolHandle, float, CSymbol64, ER14DamageType>::QueueMethod(__MethodQueue(), this, &CR14RadiationShieldsCS::IrradiateSUs, a0, a1, a2, a3);
    }
    void DeferredResetRadiationShields(::NRadEngine::SCompactPoolHandle);
    void DeferredResetAllRadiationShields();
    void DeferredSetInvulnerable(::NRadEngine::SCompactPoolHandle, unsigned int);
    void EmitOnEnter(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnEnter"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnExit(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnExit"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    static void InitializeTweaks();
    static void OverrideTweaks(float);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationShieldsCS) == 336, "sizeof NRadEngine::NRadGame::CR14RadiationShieldsCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationShieldsCS, cis) == 168, "offsetof NRadEngine::NRadGame::CR14RadiationShieldsCS::cis");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationShieldsCS, datatable) == 280, "offsetof NRadEngine::NRadGame::CR14RadiationShieldsCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RadiationShieldsCS, hsound) == 288, "offsetof NRadEngine::NRadGame::CR14RadiationShieldsCS::hsound");
struct NRadEngine::NRadGame::CR14RadiationShieldsCS::MT : public ::NRadEngine::NRadGame::CR14RadiationShieldsCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14RadiationShieldsCS::MT) == 336, "sizeof NRadEngine::NRadGame::CR14RadiationShieldsCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14RadiationShieldsCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(eventdamagedbyspore);
    RAD_INSPECT(eventdamagedbyradiation);
    RAD_INSPECT(eventdamagedbycystblast);
    RAD_INSPECT(eventdamagedbyscripting);
    return 0;
}
}}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
namespace NRadGame {
}
}

#include "engine/libs/os/thread/csysthread.h"
namespace NRadEngine { namespace NRadGame {
inline void CR14RadiationShieldsCS::IrradiateGyPs(SCompactPoolHandle comphandle, int gyps) {
    SR14RadiationShieldsCI &ci = cis.Get(comphandle);
    CSysThread::AtomicAddVariable32(&ci.gypsthisupdate, gyps);
}
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline int CR14RadiationShieldsCS::Shutdown() { return 0; }
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline NRadEngine::NRadGame::SR14RadiationShieldsCI::SR14RadiationShieldsCI() : lastdamagegamespace(::NRadEngine::CSymbol64((__int64)-1)), player(0), invulnerablecount(0) {}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14RadiationShieldsCD::SProperties::ComponentType() { return RAD_SYM("R14RadiationShields"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
