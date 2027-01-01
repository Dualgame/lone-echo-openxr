#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/cbitmap.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/ccylinder.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/runtime/data/cncaconnection.h"
#include "game/r14/r14components/sr14powerruntimedata.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14PowerField; }}
namespace NRadEngine { struct SActorComponentPair; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame { class CR14PowerCS; }}
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { namespace NRadGame { struct SR14PowerCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { namespace NRadGame { struct SR14OBBPowerField; }}
namespace NRadEngine { namespace NRadGame { struct SR14SpherePowerField; }}
namespace NRadEngine { namespace NRadGame { struct SR14CylinderPowerField; }}
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class COBB; }
namespace NRadEngine { class CCylinder; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { namespace NRadGame { struct SR14PowerRuntimeData; }}
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { namespace NRadGame {
struct SR14PowerField {
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CncaConnection volume;
    ::NRadEngine::C3Vector pivot;
    float cylinderradius;
    float minscale;
    float maxscale;
    ::NRadEngine::C3Vector offset;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    SR14PowerField();
    unsigned int Binary() const;
    void SetBinary(unsigned int);
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PowerField) == 56, "sizeof NRadEngine::NRadGame::SR14PowerField");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerField, volume) == 0, "offsetof NRadEngine::NRadGame::SR14PowerField::volume");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerField, pivot) == 16, "offsetof NRadEngine::NRadGame::SR14PowerField::pivot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerField, cylinderradius) == 28, "offsetof NRadEngine::NRadGame::SR14PowerField::cylinderradius");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerField, minscale) == 32, "offsetof NRadEngine::NRadGame::SR14PowerField::minscale");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerField, maxscale) == 36, "offsetof NRadEngine::NRadGame::SR14PowerField::maxscale");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerField, offset) == 40, "offsetof NRadEngine::NRadGame::SR14PowerField::offset");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerField, flags) == 52, "offsetof NRadEngine::NRadGame::SR14PowerField::flags");
namespace NRadEngine { namespace NRadGame {
struct SR14SpherePowerField : public ::NRadEngine::NRadGame::SR14PowerField {
public:
    ::NRadEngine::CSphere originalshape;
    ::NRadEngine::CSphere currentshape;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SpherePowerField) == 88, "sizeof NRadEngine::NRadGame::SR14SpherePowerField");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpherePowerField, originalshape) == 56, "offsetof NRadEngine::NRadGame::SR14SpherePowerField::originalshape");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SpherePowerField, currentshape) == 72, "offsetof NRadEngine::NRadGame::SR14SpherePowerField::currentshape");
namespace NRadEngine { namespace NRadGame {
struct SR14OBBPowerField : public ::NRadEngine::NRadGame::SR14PowerField {
public:
    ::NRadEngine::COBB originalshape;
    ::NRadEngine::COBB currentshape;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14OBBPowerField) == 136, "sizeof NRadEngine::NRadGame::SR14OBBPowerField");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OBBPowerField, originalshape) == 56, "offsetof NRadEngine::NRadGame::SR14OBBPowerField::originalshape");
static_assert(offsetof(::NRadEngine::NRadGame::SR14OBBPowerField, currentshape) == 96, "offsetof NRadEngine::NRadGame::SR14OBBPowerField::currentshape");
namespace NRadEngine { namespace NRadGame {
struct SR14CylinderPowerField : public ::NRadEngine::NRadGame::SR14PowerField {
public:
    ::NRadEngine::CCylinder originalshape;
    ::NRadEngine::CCylinder currentshape;
    ::NRadEngine::CTransfQ transform;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14CylinderPowerField) == 144, "sizeof NRadEngine::NRadGame::SR14CylinderPowerField");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CylinderPowerField, originalshape) == 56, "offsetof NRadEngine::NRadGame::SR14CylinderPowerField::originalshape");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CylinderPowerField, currentshape) == 84, "offsetof NRadEngine::NRadGame::SR14CylinderPowerField::currentshape");
static_assert(offsetof(::NRadEngine::NRadGame::SR14CylinderPowerField, transform) == 112, "offsetof NRadEngine::NRadGame::SR14CylinderPowerField::transform");
namespace NRadEngine { namespace NRadGame {
struct SR14PowerCD {
public:
    enum EPowerTargetGroup : unsigned int { ePowerTargetA = 0, ePowerTargetB = 1, ePowerTargetC = 2, ePowerTargetCount = 3, ePowerTargetNone = 3, ePowerTargetNext = 4, ePowerTargetPrev = 5 };
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PowerCD) == 1, "sizeof NRadEngine::NRadGame::SR14PowerCD");
struct NRadEngine::NRadGame::SR14PowerCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CSymbol64 onfullevent;
    ::NRadEngine::CSymbol64 onactiveevent;
    ::NRadEngine::CSymbol64 oninactiveevent;
    ::NRadEngine::CSymbol64 onemptyevent;
    float maxpower = 0.0f;
    float initialpower = 0.0f;
    float activepower = 3.402823466e+38f;
    float continuousdrain = 0.0f;
    float discretedrain = 0.0f;
    unsigned int type = 0;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14PowerField> shapes;
    ::NRadEngine::CTableXT<::NRadEngine::SActorComponentPair> targets[3];
    unsigned __int64 defaulttargetindex = 3;
    unsigned int InfinitePower() const;
    unsigned int Dynamic() const;
    void SetDynamic(unsigned int);
    unsigned int CanTrigger() const;
    void SetCanTrigger(unsigned int);
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::NRadGame::SR14PowerCD::SProperties) == 320, "sizeof NRadEngine::NRadGame::SR14PowerCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerCD::SProperties, onfullevent) == 32, "offsetof NRadEngine::NRadGame::SR14PowerCD::SProperties::onfullevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerCD::SProperties, onactiveevent) == 40, "offsetof NRadEngine::NRadGame::SR14PowerCD::SProperties::onactiveevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerCD::SProperties, oninactiveevent) == 48, "offsetof NRadEngine::NRadGame::SR14PowerCD::SProperties::oninactiveevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerCD::SProperties, onemptyevent) == 56, "offsetof NRadEngine::NRadGame::SR14PowerCD::SProperties::onemptyevent");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerCD::SProperties, maxpower) == 64, "offsetof NRadEngine::NRadGame::SR14PowerCD::SProperties::maxpower");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerCD::SProperties, initialpower) == 68, "offsetof NRadEngine::NRadGame::SR14PowerCD::SProperties::initialpower");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerCD::SProperties, activepower) == 72, "offsetof NRadEngine::NRadGame::SR14PowerCD::SProperties::activepower");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerCD::SProperties, continuousdrain) == 76, "offsetof NRadEngine::NRadGame::SR14PowerCD::SProperties::continuousdrain");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerCD::SProperties, discretedrain) == 80, "offsetof NRadEngine::NRadGame::SR14PowerCD::SProperties::discretedrain");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerCD::SProperties, type) == 84, "offsetof NRadEngine::NRadGame::SR14PowerCD::SProperties::type");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerCD::SProperties, shapes) == 88, "offsetof NRadEngine::NRadGame::SR14PowerCD::SProperties::shapes");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerCD::SProperties, targets) == 144, "offsetof NRadEngine::NRadGame::SR14PowerCD::SProperties::targets");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerCD::SProperties, defaulttargetindex) == 312, "offsetof NRadEngine::NRadGame::SR14PowerCD::SProperties::defaulttargetindex");
namespace NRadEngine { namespace NRadGame {
struct SR14PowerCI {
public:
    unsigned int dataidx = 0xffffffff;
    unsigned int dirty = 1;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float power = 0.0f;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::NRadGame::SR14PowerCD::EPowerTargetGroup currenttargets = ::NRadEngine::NRadGame::SR14PowerCD::ePowerTargetNone;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerCS> hsource;
    ::NRadEngine::CLocalComponentHandle<::NRadEngine::CTransformCS> htransform;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
    unsigned int ContinuousDrainActive() const;
    void SetContinuousDrainActive(unsigned int);
    unsigned int AbledThisFrame() const;
    void SetAbledThisFrame(unsigned int);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14PowerCI) == 88, "sizeof NRadEngine::NRadGame::SR14PowerCI");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SR14PowerCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerCI, dirty) == 4, "offsetof NRadEngine::NRadGame::SR14PowerCI::dirty");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerCI, flags) == 8, "offsetof NRadEngine::NRadGame::SR14PowerCI::flags");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerCI, power) == 12, "offsetof NRadEngine::NRadGame::SR14PowerCI::power");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerCI, pad_) == 16, "offsetof NRadEngine::NRadGame::SR14PowerCI::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerCI, currenttargets) == 20, "offsetof NRadEngine::NRadGame::SR14PowerCI::currenttargets");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerCI, hsource) == 24, "offsetof NRadEngine::NRadGame::SR14PowerCI::hsource");
static_assert(offsetof(::NRadEngine::NRadGame::SR14PowerCI, htransform) == 72, "offsetof NRadEngine::NRadGame::SR14PowerCI::htransform");
namespace NRadEngine { namespace NRadGame {
class CR14PowerCS : public ::NRadEngine::CComponentSystem {
public:
    enum EPowerEvent : int { ePowerEventFull = 0, ePowerEventActive = 1, ePowerEventInactive = 2, ePowerEventEmpty = 3, ePowerEventCount = 4 };
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14PowerCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SR14PowerCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CTable<::NRadEngine::SCompactPoolHandle> dynamicsources;
    unsigned __int64 uimeterid;
    ::NRadEngine::SCompactPoolHandle uicurrentsource;
    float uitimer;
    ::NRadEngine::CTableXT<::NRadEngine::CTable<::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerCS> > > citargets[3];
    ::NRadEngine::CTableXT<::NRadEngine::CTable<::NRadEngine::NRadGame::SR14OBBPowerField> > ciobbpowerfields;
    ::NRadEngine::CTableXT<::NRadEngine::CTable<::NRadEngine::NRadGame::SR14SpherePowerField> > cispherepowerfields;
    ::NRadEngine::CTableXT<::NRadEngine::CTable<::NRadEngine::NRadGame::SR14CylinderPowerField> > cicylinderpowerfields;
    ::NRadEngine::CTable<unsigned int> staticupdatequeue;
    ::NRadEngine::CTable<unsigned int> dynamicupdatequeue;
    ::NRadEngine::CTable<float> powers;
    ::NRadEngine::CTable<float> activepowers;
    ::NRadEngine::CTableXT<::NRadEngine::CTable<::NRadEngine::CSphere> > worldspheres;
    ::NRadEngine::CTableXT<::NRadEngine::CTable<::NRadEngine::COBB> > worldboxes;
    ::NRadEngine::CTableXT<::NRadEngine::CTable<::NRadEngine::CCylinder> > worldcylinders;
    ::NRadEngine::CTableXT<::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerCS> > handles;
    ::NRadEngine::CBitMap cantrigger;
    ::NRadEngine::NRadGame::SR14PowerUpdate powerupdate;
protected:
    void AdjustPower(::NRadEngine::NRadGame::SR14PowerCI &, float);
    void SetPower(::NRadEngine::NRadGame::SR14PowerCI &, float);
public:
    void SetPower(::NRadEngine::SCompactPoolHandle, float);
protected:
    int InitPowerCI(::NRadEngine::NRadGame::SR14PowerCI &, const ::NRadEngine::NRadGame::SR14PowerCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    void UpdatePowerFields();
    void SetSource(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerCS>);
    void ClearSource(::NRadEngine::SCompactPoolHandle);
    void AddTarget(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerCS>, ::NRadEngine::NRadGame::SR14PowerCD::EPowerTargetGroup);
    void RemoveTarget(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerCS>, ::NRadEngine::NRadGame::SR14PowerCD::EPowerTargetGroup);
    virtual void OnComponentEnabled(::NRadEngine::SCompactPoolHandle);
    virtual void OnComponentDisabled(::NRadEngine::SCompactPoolHandle);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    ::NRadEngine::CTable<::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerCS> > & Targets(unsigned __int64, ::NRadEngine::NRadGame::SR14PowerCD::EPowerTargetGroup) const;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14OBBPowerField> & OBBPowerFields(unsigned __int64) const;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14SpherePowerField> & SpherePowerFields(unsigned __int64) const;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14CylinderPowerField> & CylinderPowerFields(unsigned __int64) const;
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SR14PowerCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CR14PowerCS::Category_() && a1 == ::NRadEngine::NRadGame::CR14PowerCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 category, CSymbol64 identity) const { return StaticIsA(category, identity); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const MT *GetMT() const { return (const MT *)this; }
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14PowerCS::MT *> &);
    ::NRadEngine::NRadGame::CR14PowerCS * GetST();
    const ::NRadEngine::NRadGame::CR14PowerCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CR14PowerCS *> &);
    ::NRadEngine::NRadGame::CR14PowerCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14PowerCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SR14PowerCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SR14PowerCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SR14PowerCD, 0>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14PowerCD, 0 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SR14PowerCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14PowerCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14PowerCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SR14PowerCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SR14PowerCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SR14PowerCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SR14PowerCD, 0>::SaveLoadData(data, s); }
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
    virtual ::NRadEngine::SActor ComponentOwner(::NRadEngine::SCompactPoolHandle h) const { return components.Owner(h).actor; }
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { return components.IsValidHandle(h); }
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const {
        return GetComponentPropertiesDataT<SR14PowerCD>(*(CTableXT<SR14PowerCD::SProperties> *)data, actor, *datatable, compid);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SR14PowerCD>(*(CTableXT<SR14PowerCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14PowerCD::SProperties> *a0) { datatable = a0; }
    CR14PowerCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CR14PowerCS();
    virtual int Initialize();
    virtual int Shutdown();
    int InitializeTargets();
    virtual void Translate(const ::NRadEngine::C3Vector &);
    void Update();
    ::NRadEngine::CSymbol64 ActorName(::NRadEngine::SCompactPoolHandle) const;
    const char * ActorDisplayName(::NRadEngine::SCompactPoolHandle) const;
    unsigned int CanDrain(::NRadEngine::SCompactPoolHandle) const;
    unsigned int CanCharge(::NRadEngine::SCompactPoolHandle) const;
    unsigned int Dynamic(::NRadEngine::SCompactPoolHandle) const;
    void EnableContinuousDrain(::NRadEngine::SCompactPoolHandle, unsigned int);
    unsigned int DiscreteDrain(::NRadEngine::SCompactPoolHandle);
    float DiscreteDrainAmount(::NRadEngine::SCompactPoolHandle) const;
    float Drain(::NRadEngine::SCompactPoolHandle, float);
    float Charge(::NRadEngine::SCompactPoolHandle, float);
    float Power(::NRadEngine::SCompactPoolHandle, unsigned int) const;
    float ActivePower(::NRadEngine::SCompactPoolHandle) const;
    float MaxPower(::NRadEngine::SCompactPoolHandle) const;
    float ScriptPower(::NRadEngine::SCompactPoolHandle) const;
    float ScriptMaxPower(::NRadEngine::SCompactPoolHandle) const;
    unsigned int IsActive(::NRadEngine::SCompactPoolHandle) const;
    float PowerNeeded(::NRadEngine::SCompactPoolHandle) const;
    unsigned int PoweredBy(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::C3Vector &, unsigned int) const;
    unsigned int HasPower(const ::NRadEngine::C3Vector &) const;
    float SystemPower(const ::NRadEngine::C3Vector &) const;
    float SystemDynamicPower(const ::NRadEngine::C3Vector &, ::NRadEngine::NRadGame::SR14PowerRuntimeData &) const;
    unsigned int IsActiveTarget(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerCS>) const;
    unsigned int IsTargetGroupActive(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::SR14PowerCD::EPowerTargetGroup) const;
    void Closest(const ::NRadEngine::CTransfQ &, ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerCS> &, float &) const;
    static void Link(::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerCS>, ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerCS>, ::NRadEngine::NRadGame::SR14PowerCD::EPowerTargetGroup, unsigned int);
    static void Unlink(::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerCS>, ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PowerCS>, ::NRadEngine::NRadGame::SR14PowerCD::EPowerTargetGroup, unsigned int);
    void SwitchTargetGroup(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::SR14PowerCD::EPowerTargetGroup);
    void FireEvent(::NRadEngine::SCompactPoolHandle, ::NRadEngine::NRadGame::CR14PowerCS::EPowerEvent);
    void PowerChanged(::NRadEngine::SCompactPoolHandle, float, float);
    void DeferredSetPower(SCompactPoolHandle hcomponent, float power) {
        CDeferredMethodQueue::SFunctor2<void, CR14PowerCS, SCompactPoolHandle, float>::QueueMethod(__MethodQueue(), this, &CR14PowerCS::SetPower, hcomponent, power);
    }
    void DeferredSwitchTargetGroup(SCompactPoolHandle a1, SR14PowerCD::EPowerTargetGroup a2) { CDeferredMethodQueue::SFunctor2<void, CR14PowerCS, SCompactPoolHandle, SR14PowerCD::EPowerTargetGroup>::QueueMethod(__MethodQueue(), this, &CR14PowerCS::SwitchTargetGroup, a1, a2); }
    void DeferredAddTarget(SCompactPoolHandle hcomponent, CComponentHandle<CR14PowerCS> htarget, SR14PowerCD::EPowerTargetGroup group) {
        CDeferredMethodQueue::SFunctor3<void, CR14PowerCS, SCompactPoolHandle, CComponentHandle<CR14PowerCS>, SR14PowerCD::EPowerTargetGroup>::QueueMethod(__MethodQueue(), this, &CR14PowerCS::AddTarget, hcomponent, htarget, group);
    }
    void DeferredRemoveTarget(SCompactPoolHandle hcomponent, CComponentHandle<CR14PowerCS> htarget, SR14PowerCD::EPowerTargetGroup group) {
        CDeferredMethodQueue::SFunctor3<void, CR14PowerCS, SCompactPoolHandle, CComponentHandle<CR14PowerCS>, SR14PowerCD::EPowerTargetGroup>::QueueMethod(__MethodQueue(), this, &CR14PowerCS::RemoveTarget, hcomponent, htarget, group);
    }
    void DeferredSetSource(SCompactPoolHandle hcomponent, CComponentHandle<CR14PowerCS> hsource) {
        CDeferredMethodQueue::SFunctor2<void, CR14PowerCS, SCompactPoolHandle, CComponentHandle<CR14PowerCS> >::QueueMethod(__MethodQueue(), this, &CR14PowerCS::SetSource, hcomponent, hsource);
    }
    void DeferredClearSource(SCompactPoolHandle hcomponent) {
        CDeferredMethodQueue::SFunctor1<void, CR14PowerCS, SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CR14PowerCS::ClearSource, hcomponent);
    }
    void DeferredEnableContinuousDrain(SCompactPoolHandle h, unsigned int on) {
        CDeferredMethodQueue::SFunctor2<void, CR14PowerCS, SCompactPoolHandle, unsigned int>::QueueMethod(__MethodQueue(), this, &CR14PowerCS::EnableContinuousDrain, h, on);
    }
    void DeferredPowerChanged(SCompactPoolHandle hcomponent, float oldpower, float newpower) {
        CDeferredMethodQueue::SFunctor3<void, CR14PowerCS, SCompactPoolHandle, float, float>::QueueMethod(__MethodQueue(), this, &CR14PowerCS::PowerChanged, hcomponent, oldpower, newpower);
    }
    void EmitOnFull(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnFull"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnEmpty(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnEmpty"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnActivate(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnActivate"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnInactive(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnInactive"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    void EmitOnPowerChanged(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnPowerChanged"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
    friend struct SR14PowerCI;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14PowerCS) == 1256, "sizeof NRadEngine::NRadGame::CR14PowerCS");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CR14PowerCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerCS, components) == 176, "offsetof NRadEngine::NRadGame::CR14PowerCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerCS, dynamicsources) == 288, "offsetof NRadEngine::NRadGame::CR14PowerCS::dynamicsources");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerCS, uimeterid) == 344, "offsetof NRadEngine::NRadGame::CR14PowerCS::uimeterid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerCS, uicurrentsource) == 352, "offsetof NRadEngine::NRadGame::CR14PowerCS::uicurrentsource");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerCS, uitimer) == 356, "offsetof NRadEngine::NRadGame::CR14PowerCS::uitimer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerCS, citargets) == 360, "offsetof NRadEngine::NRadGame::CR14PowerCS::citargets");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerCS, ciobbpowerfields) == 528, "offsetof NRadEngine::NRadGame::CR14PowerCS::ciobbpowerfields");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerCS, cispherepowerfields) == 584, "offsetof NRadEngine::NRadGame::CR14PowerCS::cispherepowerfields");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerCS, cicylinderpowerfields) == 640, "offsetof NRadEngine::NRadGame::CR14PowerCS::cicylinderpowerfields");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerCS, staticupdatequeue) == 696, "offsetof NRadEngine::NRadGame::CR14PowerCS::staticupdatequeue");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerCS, dynamicupdatequeue) == 752, "offsetof NRadEngine::NRadGame::CR14PowerCS::dynamicupdatequeue");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerCS, powers) == 808, "offsetof NRadEngine::NRadGame::CR14PowerCS::powers");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerCS, activepowers) == 864, "offsetof NRadEngine::NRadGame::CR14PowerCS::activepowers");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerCS, worldspheres) == 920, "offsetof NRadEngine::NRadGame::CR14PowerCS::worldspheres");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerCS, worldboxes) == 976, "offsetof NRadEngine::NRadGame::CR14PowerCS::worldboxes");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerCS, worldcylinders) == 1032, "offsetof NRadEngine::NRadGame::CR14PowerCS::worldcylinders");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerCS, handles) == 1088, "offsetof NRadEngine::NRadGame::CR14PowerCS::handles");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerCS, cantrigger) == 1144, "offsetof NRadEngine::NRadGame::CR14PowerCS::cantrigger");
static_assert(offsetof(::NRadEngine::NRadGame::CR14PowerCS, powerupdate) == 1184, "offsetof NRadEngine::NRadGame::CR14PowerCS::powerupdate");
struct NRadEngine::NRadGame::CR14PowerCS::MT : public ::NRadEngine::NRadGame::CR14PowerCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14PowerCS::MT) == 1256, "sizeof NRadEngine::NRadGame::CR14PowerCS::MT");
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline void CR14PowerCS::ClearSource(SCompactPoolHandle hcomponent) {
    RAD_ASSERT(IsComponentValid(hcomponent));
    SR14PowerCI &ci = components.Get(hcomponent);
    float oldpower = Power(hcomponent, 1);
    ci.hsource.Invalidate();
    ci.power = 0.0f;
    PowerChanged(hcomponent, oldpower, 0.0f);
}
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14PowerCS::IsActive(SCompactPoolHandle hcomp) const {
    float activepower = (*datatable)[components.Get(hcomp).dataidx].activepower;
    return Power(hcomp, 1) >= activepower;
}
}}

namespace NRadEngine { namespace NRadGame {
inline void SR14PowerCI::SetAbledThisFrame(unsigned int on) { flags.SetTo(2, on); }
}}
#include "engine/libs/runtime/data/sactorcomponentpair.h"

namespace NRadEngine { namespace NRadGame {
inline CSymbol64 SR14PowerCD::SProperties::ComponentType() { return RAD_SYM("R14PowerComponent"); }
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14PowerCD::SProperties::Inspect(I &inspector) {
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(onfullevent);
    RAD_INSPECT(onactiveevent);
    RAD_INSPECT(oninactiveevent);
    RAD_INSPECT(onemptyevent);
    RAD_INSPECT(maxpower);
    RAD_INSPECT(initialpower);
    RAD_INSPECT(activepower);
    RAD_INSPECT(continuousdrain);
    RAD_INSPECT(discretedrain);
    RAD_INSPECT_AS(type, "PowerType");
    RAD_INSPECT_TABLE(shapes, "powerfields");
    RAD_INSPECT_AS(targets[0], "targetsa");
    RAD_INSPECT_AS(targets[1], "targetsb");
    RAD_INSPECT_AS(targets[2], "targetsc");
    RAD_INSPECT(defaulttargetindex);
    RAD_INSPECT_FLAG(flags.flags[0], 0x2u, "InfinitePower");
    RAD_INSPECT_FLAG(flags.flags[0], 0x4u, "Dynamic");
    RAD_INSPECT_FLAG(flags.flags[0], 0x8u, "CanTrigger");
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
template <class I> int SR14PowerField::Inspect(I &inspector) {
    RAD_INSPECT(volume);
    RAD_INSPECT_AS(pivot.x, "pivotx");
    RAD_INSPECT_AS(pivot.y, "pivoty");
    RAD_INSPECT_AS(pivot.z, "pivotz");
    RAD_INSPECT(cylinderradius);
    RAD_INSPECT(minscale);
    RAD_INSPECT(maxscale);
    RAD_INSPECT(offset);
    RAD_INSPECT(flags);
    RAD_INSPECT_FLAG(flags.flags[0], 0x1u, "Binary");
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
inline SR14PowerField::SR14PowerField() : pivot(C3Vector::zero), cylinderradius(0.0f), minscale(0.0f), maxscale(1.0f), offset(0.0f), flags(0) {}
}}

#include "engine/libs/game/cncagamespace.h"
namespace NRadEngine { namespace NRadGame {
inline unsigned int SR14PowerCD::SProperties::InfinitePower() const { return flags.True(2); }
inline unsigned int SR14PowerCD::SProperties::Dynamic() const { return flags.True(4); }
inline unsigned int SR14PowerCD::SProperties::CanTrigger() const { return flags.True(8); }
inline CTable<CComponentHandle<CR14PowerCS> > &CR14PowerCS::Targets(unsigned __int64 dataidx, SR14PowerCD::EPowerTargetGroup group) const {
    RAD_ASSERT(dataidx < datatable->Used());
    RAD_ASSERT(group < SR14PowerCD::ePowerTargetCount);
    return citargets[group][dataidx];
}
inline CTable<SR14OBBPowerField> &CR14PowerCS::OBBPowerFields(unsigned __int64 dataidx) const {
    RAD_ASSERT(dataidx < datatable->Used());
    return ciobbpowerfields[dataidx];
}
inline CTable<SR14SpherePowerField> &CR14PowerCS::SpherePowerFields(unsigned __int64 dataidx) const {
    RAD_ASSERT(dataidx < datatable->Used());
    return cispherepowerfields[dataidx];
}
inline CTable<SR14CylinderPowerField> &CR14PowerCS::CylinderPowerFields(unsigned __int64 dataidx) const {
    RAD_ASSERT(dataidx < datatable->Used());
    return cicylinderpowerfields[dataidx];
}
inline const char *CR14PowerCS::ActorDisplayName(SCompactPoolHandle component) const {
    RAD_ASSERT(IsComponentValid(component));
    const SR14PowerCI &ci = components.Get(component);
    const SR14PowerCD::SProperties &cd = (*datatable)[ci.dataidx];
    return gamespace->ActorDisplayName(cd.lookup.actorid);
}
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/os/thread/csysthread.h"
#include "engine/libs/os/thread/csysthread_win_xb1.h"
namespace NRadEngine { namespace NRadGame {
inline CR14PowerCS *CR14PowerCS::GetST() { return GetSTInternal<CR14PowerCS>(); }

inline void CR14PowerCS::AdjustPower(SR14PowerCI &ci, float amount) {
    CSysThread::AtomicAddReal(&ci.power, amount);
}

inline void CR14PowerCS::SetPower(SR14PowerCI &ci, float amount) {
    RAD_LONG newint = bitcast_<RAD_LONG>(amount);
    volatile RAD_LONG *intvar = (volatile RAD_LONG *)&ci.power;
    RAD_LONG oldint;
    do {
        oldint = bitcast_<RAD_LONG>(ci.power);
    } while (!CSysThread::AtomicUpdateVariable32(intvar, oldint, newint));
}

inline void CR14PowerCS::SetSource(SCompactPoolHandle hcomponent, CComponentHandle<CR14PowerCS> hsource) {
    RAD_ASSERT(IsComponentValid(hcomponent));
    SR14PowerCI &ci = components.Get(hcomponent);
    SR14PowerCD::SProperties &data = (*datatable)[ci.dataidx];
    float prevpower = Power(hcomponent, 1);
    const char *newsource = hsource.Valid() ? hsource.ComponentSystem<CR14PowerCS>()->ActorDisplayName(hsource.Component()) : "";
    if (data.type == 0 && hsource.Valid())
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Trying to assign '%s' as a source for power source '%s' but a power source cannot have a source.", newsource, ActorDisplayName(hcomponent)); } while (0);
    if (ci.hsource.Valid() && ci.hsource != hsource) {
        const char *currentsource = ci.hsource.ComponentSystem<CR14PowerCS>()->ActorDisplayName(ci.hsource.Component());
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Trying to reassign '%s's' powersource from '%s' to '%s'", ActorDisplayName(hcomponent), currentsource, newsource); } while (0);
    } else {
        ci.hsource = hsource;
        PowerChanged(hcomponent, prevpower, Power(hcomponent, 1));
    }
}

inline void CR14PowerCS::AddTarget(SCompactPoolHandle hcomponent, CComponentHandle<CR14PowerCS> htarget, SR14PowerCD::EPowerTargetGroup group) {
    RAD_ASSERT(IsComponentValid(hcomponent));
    RAD_ASSERT(group < SR14PowerCD::ePowerTargetCount);
    SR14PowerCI &ci = components.Get(hcomponent);
    CTable<CComponentHandle<CR14PowerCS> > &targets = Targets(ci.dataidx, group);
    unsigned __int64 index = (unsigned __int64)-1;
    unsigned int found = targets.BinarySearch<CComponentHandle<CR14PowerCS>, CComponentHandle<CR14PowerCS> >(htarget, index);
    if (found) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Trying to add target '%s' to power source '%s' but it already exists", htarget.ComponentSystem<CR14PowerCS>()->ActorDisplayName(htarget.Component()), ActorDisplayName(hcomponent)); } while (0);
    } else {
        targets.Insert(index, htarget);
        CSysThread::AtomicOrVariable32((volatile RAD_LONG *)&ci.dirty, 1);
    }
}

inline void CR14PowerCS::RemoveTarget(SCompactPoolHandle hcomponent, CComponentHandle<CR14PowerCS> htarget, SR14PowerCD::EPowerTargetGroup group) {
    RAD_ASSERT(IsComponentValid(hcomponent));
    RAD_ASSERT(group < SR14PowerCD::ePowerTargetCount);
    SR14PowerCI &ci = components.Get(hcomponent);
    CTable<CComponentHandle<CR14PowerCS> > &targets = Targets(ci.dataidx, group);
    unsigned __int64 index = (unsigned __int64)-1;
    unsigned int found = targets.BinarySearch<CComponentHandle<CR14PowerCS>, CComponentHandle<CR14PowerCS> >(htarget, index);
    if (!found) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Trying to remove target '%s' from power source '%s' but it doesn't exist", htarget.ComponentSystem<CR14PowerCS>()->ActorDisplayName(htarget.Component()), ActorDisplayName(hcomponent)); } while (0);
    } else {
        targets.Remove(index, 1);
        CSysThread::AtomicOrVariable32((volatile RAD_LONG *)&ci.dirty, 1);
    }
}

inline CR14PowerCS::CR14PowerCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(0), uimeterid((unsigned __int64)-1), uitimer(0.0f) {}
inline CR14PowerCS::~CR14PowerCS() {}

inline unsigned int CR14PowerCS::CanDrain(SCompactPoolHandle hcomponent) const {
    RAD_ASSERT(IsComponentValid(hcomponent));
    SR14PowerCI &ci = components.Get(hcomponent);
    const SR14PowerCD::SProperties &data = (*datatable)[ci.dataidx];
    if (!Enabled(hcomponent))
        return 0;
    if (!ci.hsource.Valid()) {
        return data.InfinitePower() || Power(hcomponent, 1) > 0.0f;
    } else {
        unsigned int activetarget = ci.hsource.ComponentSystem<CR14PowerCS>()->IsActiveTarget(ci.hsource.Component(), handles[ci.dataidx]);
        return activetarget && ci.hsource.ComponentSystem<CR14PowerCS>()->CanDrain(ci.hsource.Component());
    }
}

inline unsigned int CR14PowerCS::CanCharge(SCompactPoolHandle hcomponent) const {
    RAD_ASSERT(IsComponentValid(hcomponent));
    SR14PowerCI &ci = components.Get(hcomponent);
    const SR14PowerCD::SProperties &data = (*datatable)[ci.dataidx];
    if (!Enabled(hcomponent))
        return 0;
    if (!ci.hsource.Valid()) {
        return !data.InfinitePower() && Power(hcomponent, 1) < data.maxpower;
    } else {
        unsigned int activetarget = ci.hsource.ComponentSystem<CR14PowerCS>()->IsActiveTarget(ci.hsource.Component(), handles[ci.dataidx]);
        return activetarget && ci.hsource.ComponentSystem<CR14PowerCS>()->CanCharge(ci.hsource.Component());
    }
}

inline float CR14PowerCS::Power(SCompactPoolHandle hcomponent, unsigned int checkenabled) const {
    RAD_ASSERT(IsComponentValid(hcomponent));
    SR14PowerCI &ci = components.Get(hcomponent);
    if (checkenabled && !Enabled(hcomponent))
        return 0.0f;
    if (!ci.hsource.Valid()) {
        return ci.power;
    } else {
        unsigned int activetarget = ci.hsource.ComponentSystem<CR14PowerCS>()->IsActiveTarget(ci.hsource.Component(), handles[ci.dataidx]);
        return activetarget ? ci.hsource.ComponentSystem<CR14PowerCS>()->Power(ci.hsource.Component(), 1) : 0.0f;
    }
}

inline float CR14PowerCS::MaxPower(SCompactPoolHandle hcomponent) const {
    RAD_ASSERT(IsComponentValid(hcomponent));
    SR14PowerCI &ci = components.Get(hcomponent);
    SR14PowerCD::SProperties &data = (*datatable)[ci.dataidx];
    if (!ci.hsource.Valid())
        return data.maxpower;
    else
        return ci.hsource.ComponentSystem<CR14PowerCS>()->MaxPower(ci.hsource.Component());
}

inline float CR14PowerCS::PowerNeeded(SCompactPoolHandle hcomponent) const {
    RAD_ASSERT(IsComponentValid(hcomponent));
    SR14PowerCI &ci = components.Get(hcomponent);
    if (!Enabled(hcomponent))
        return 0.0f;
    if (!ci.hsource.Valid()) {
        if (CanCharge(hcomponent))
            return (*datatable)[ci.dataidx].maxpower - Power(hcomponent, 1);
        else
            return 0.0f;
    } else {
        unsigned int activetarget = ci.hsource.ComponentSystem<CR14PowerCS>()->IsActiveTarget(ci.hsource.Component(), handles[ci.dataidx]);
        return activetarget ? ci.hsource.ComponentSystem<CR14PowerCS>()->PowerNeeded(ci.hsource.Component()) : 0.0f;
    }
}
}}

namespace NRadEngine {
inline void NRadGame::CR14PowerCS::OnComponentEnabled(SCompactPoolHandle hcomp)
{
    components.Get(hcomp).SetAbledThisFrame(1);
    PowerChanged(hcomp, 0.0f, Power(hcomp, 1));
}
}

namespace NRadEngine {
inline void NRadGame::CR14PowerCS::OnComponentDisabled(SCompactPoolHandle hcomp)
{
    components.Get(hcomp).SetAbledThisFrame(1);
    PowerChanged(hcomp, Power(hcomp, 0), 0.0f);
}
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SR14PowerCD::SProperties::DefaultName() { return ::NRadEngine::NRadGame::SR14PowerCD::SProperties::ComponentType(); }
inline unsigned int NRadEngine::NRadGame::SR14PowerCI::AbledThisFrame() const { return flags.True(2); }
inline unsigned int NRadEngine::NRadGame::SR14PowerCI::ContinuousDrainActive() const { return flags.True(1); }
inline void NRadEngine::NRadGame::SR14PowerCI::SetContinuousDrainActive(unsigned int a0) { flags.SetTo(1, a0); }
inline unsigned int NRadEngine::NRadGame::SR14PowerField::Binary() const { return flags.True(1); }

namespace NRadEngine {
inline float NRadGame::CR14PowerCS::ActivePower(SCompactPoolHandle component) const
{
    return (*datatable)[components.Get(component).dataidx].activepower;
}
}
inline float NRadEngine::NRadGame::CR14PowerCS::ScriptPower(::NRadEngine::SCompactPoolHandle a0) const { return this->::NRadEngine::NRadGame::CR14PowerCS::Power(a0, 1); }
inline float NRadEngine::NRadGame::CR14PowerCS::ScriptMaxPower(::NRadEngine::SCompactPoolHandle a0) const { return this->::NRadEngine::NRadGame::CR14PowerCS::MaxPower(a0); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
