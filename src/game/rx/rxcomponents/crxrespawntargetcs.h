#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/runtime/data/sactorcomponentpair.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { struct SRxRespawnTargetCI; }}
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CRxRespawnTargetCS; }}
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { namespace NRadGame {
struct SRxRespawnTargetCD {
public:
    struct SProperties;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SRxRespawnTargetCD) == 1, "sizeof NRadEngine::NRadGame::SRxRespawnTargetCD");
struct NRadEngine::NRadGame::SRxRespawnTargetCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    float timeoffscreen;
    float distance;
    ::NRadEngine::SActorComponentPair transform;
    ::NRadEngine::COBB volume;
    SProperties();
    unsigned int OffScreenRequired() const;
    unsigned int DistanceRequired() const;
    unsigned int ConflictCheckRequired() const;
    template <class I> int Inspect(I &inspector) {
        RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
        RAD_INSPECT(timeoffscreen);
        RAD_INSPECT(distance);
        RAD_INSPECT(transform);
        RAD_INSPECT(volume);
        RAD_INSPECT_FLAG(flags.flags[0], 0x2u, "OffScreenRequired");
        RAD_INSPECT_FLAG(flags.flags[0], 0x4u, "DistanceRequired");
        RAD_INSPECT_FLAG(flags.flags[0], 0x8u, "ConflictCheckRequired");
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::NRadGame::SRxRespawnTargetCD::SProperties) == 104, "sizeof NRadEngine::NRadGame::SRxRespawnTargetCD::SProperties");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnTargetCD::SProperties, timeoffscreen) == 32, "offsetof NRadEngine::NRadGame::SRxRespawnTargetCD::SProperties::timeoffscreen");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnTargetCD::SProperties, distance) == 36, "offsetof NRadEngine::NRadGame::SRxRespawnTargetCD::SProperties::distance");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnTargetCD::SProperties, transform) == 40, "offsetof NRadEngine::NRadGame::SRxRespawnTargetCD::SProperties::transform");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnTargetCD::SProperties, volume) == 64, "offsetof NRadEngine::NRadGame::SRxRespawnTargetCD::SProperties::volume");
namespace NRadEngine { namespace NRadGame {
struct SRxRespawnTargetCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::COBB volume;
    float timeoffscreen = 0.0f;
    float distancetoplayer = 0.0f;
    volatile unsigned int reserved = 0;
    unsigned int available = 0;
    ::NRadEngine::CPhTarget target;
    ::NRadEngine::CTransfQ offset;
    ::NRadEngine::CComponentHandle<::NRadEngine::CTransformCS> htransform;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SRxRespawnTargetCI) == 168, "sizeof NRadEngine::NRadGame::SRxRespawnTargetCI");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnTargetCI, dataidx) == 0, "offsetof NRadEngine::NRadGame::SRxRespawnTargetCI::dataidx");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnTargetCI, volume) == 8, "offsetof NRadEngine::NRadGame::SRxRespawnTargetCI::volume");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnTargetCI, timeoffscreen) == 48, "offsetof NRadEngine::NRadGame::SRxRespawnTargetCI::timeoffscreen");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnTargetCI, distancetoplayer) == 52, "offsetof NRadEngine::NRadGame::SRxRespawnTargetCI::distancetoplayer");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnTargetCI, reserved) == 56, "offsetof NRadEngine::NRadGame::SRxRespawnTargetCI::reserved");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnTargetCI, available) == 60, "offsetof NRadEngine::NRadGame::SRxRespawnTargetCI::available");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnTargetCI, target) == 64, "offsetof NRadEngine::NRadGame::SRxRespawnTargetCI::target");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnTargetCI, offset) == 88, "offsetof NRadEngine::NRadGame::SRxRespawnTargetCI::offset");
static_assert(offsetof(::NRadEngine::NRadGame::SRxRespawnTargetCI, htransform) == 120, "offsetof NRadEngine::NRadGame::SRxRespawnTargetCI::htransform");
namespace NRadEngine { namespace NRadGame {
class CRxRespawnTargetCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    struct SRespawnBodyQuery {
    public:
        unsigned int bodyfound = 0;
        ::NRadEngine::SPad<4> pad_;
        ::NRadEngine::CPhTarget target;
        void ProcessBody(const ::NRadEngine::CPhBody &, unsigned short);
    };
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SRxRespawnTargetCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::NRadGame::SRxRespawnTargetCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CTransfQ cameratrans;
protected:
    int InitRespawnTargetCI(::NRadEngine::NRadGame::SRxRespawnTargetCI &, const ::NRadEngine::NRadGame::SRxRespawnTargetCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::NRadGame::SRxRespawnTargetCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::NRadGame::CRxRespawnTargetCS::Category_() && a1 == ::NRadEngine::NRadGame::CRxRespawnTargetCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CRxRespawnTargetCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::NRadGame::CRxRespawnTargetCS::MT *> &);
    ::NRadEngine::NRadGame::CRxRespawnTargetCS * GetST();
    const ::NRadEngine::NRadGame::CRxRespawnTargetCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::NRadGame::CRxRespawnTargetCS *> &);
    ::NRadEngine::NRadGame::CRxRespawnTargetCS * UnsafeGetST();
    const ::NRadEngine::NRadGame::CRxRespawnTargetCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SRxRespawnTargetCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SRxRespawnTargetCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SRxRespawnTargetCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SRxRespawnTargetCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SRxRespawnTargetCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SRxRespawnTargetCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SRxRespawnTargetCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SRxRespawnTargetCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SRxRespawnTargetCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::NRadGame::SRxRespawnTargetCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SRxRespawnTargetCD, 0>::SaveLoadData(data, s); }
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
    virtual SCompactPoolHandle AnyComponent(SActor a) const {
        SComponentID id(a, kEmptySymbol);
        if (FirstActorComponentT<SRxRespawnTargetCI>(components, a, id)) return components.HandleFromOwner(id);
        return SCompactPoolHandle();
    }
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
    virtual unsigned int IsComponentValid(SCompactPoolHandle h) const { if (h.index < components.maxitems) { const SCompactPoolHandle *e = &components.indirection[h.index]; if (e->generation == h.generation && e->index < components.numitems) return 1; } return 0; }
    virtual unsigned int CopyComponentData(void * data, SActor actor, SComponentID id) const {
        return GetComponentPropertiesDataT<SRxRespawnTargetCD>(*(CTableXT<SRxRespawnTargetCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SRxRespawnTargetCD>(*(CTableXT<SRxRespawnTargetCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SRxRespawnTargetCD::SProperties> *a0) { datatable = a0; }
    CRxRespawnTargetCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CRxRespawnTargetCS();
    virtual int Initialize();
    virtual int Shutdown();
    void Update();
    ::NRadEngine::CTransfQ Transform(::NRadEngine::SCompactPoolHandle) const;
    ::NRadEngine::CTransfQ WorldTransform(::NRadEngine::SCompactPoolHandle) const;
    unsigned int Available(::NRadEngine::SCompactPoolHandle);
    unsigned int Reserve(::NRadEngine::SCompactPoolHandle);
    unsigned int Release(::NRadEngine::SCompactPoolHandle);
    void SetCameraTransform(::NRadEngine::CTransfQ);
    void DeferredSetCameraTransform(CTransfQ xf) { CDeferredMethodQueue::SFunctor1<void, CRxRespawnTargetCS, CTransfQ>::QueueMethod(__MethodQueue(), this, &CRxRespawnTargetCS::SetCameraTransform, xf); }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CRxRespawnTargetCS) == 320, "sizeof NRadEngine::NRadGame::CRxRespawnTargetCS");
static_assert(offsetof(::NRadEngine::NRadGame::CRxRespawnTargetCS, datatable) == 168, "offsetof NRadEngine::NRadGame::CRxRespawnTargetCS::datatable");
static_assert(offsetof(::NRadEngine::NRadGame::CRxRespawnTargetCS, components) == 176, "offsetof NRadEngine::NRadGame::CRxRespawnTargetCS::components");
static_assert(offsetof(::NRadEngine::NRadGame::CRxRespawnTargetCS, cameratrans) == 288, "offsetof NRadEngine::NRadGame::CRxRespawnTargetCS::cameratrans");
static_assert(sizeof(::NRadEngine::NRadGame::CRxRespawnTargetCS::SRespawnBodyQuery) == 32, "sizeof NRadEngine::NRadGame::CRxRespawnTargetCS::SRespawnBodyQuery");
static_assert(offsetof(::NRadEngine::NRadGame::CRxRespawnTargetCS::SRespawnBodyQuery, bodyfound) == 0, "offsetof NRadEngine::NRadGame::CRxRespawnTargetCS::SRespawnBodyQuery::bodyfound");
static_assert(offsetof(::NRadEngine::NRadGame::CRxRespawnTargetCS::SRespawnBodyQuery, pad_) == 4, "offsetof NRadEngine::NRadGame::CRxRespawnTargetCS::SRespawnBodyQuery::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CRxRespawnTargetCS::SRespawnBodyQuery, target) == 8, "offsetof NRadEngine::NRadGame::CRxRespawnTargetCS::SRespawnBodyQuery::target");
struct NRadEngine::NRadGame::CRxRespawnTargetCS::MT : public ::NRadEngine::NRadGame::CRxRespawnTargetCS {
public:
};
static_assert(sizeof(::NRadEngine::NRadGame::CRxRespawnTargetCS::MT) == 320, "sizeof NRadEngine::NRadGame::CRxRespawnTargetCS::MT");
#include "threading/cdeferredmethodqueue.h"
#include "game/cncagamespace.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
inline SRxRespawnTargetCD::SProperties::SProperties() {}
}}
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
namespace NRadGame {
}
}

#include "engine/libs/os/thread/csysthread.h"
namespace NRadEngine { namespace NRadGame {
inline unsigned int CRxRespawnTargetCS::Release(SCompactPoolHandle hcomp) {
    SRxRespawnTargetCI &ci = components.Get(hcomp);
    return CSysThread::AtomicUpdateVariable32((volatile RAD_LONG *)&ci.reserved, 1, 0);
}
inline unsigned int CRxRespawnTargetCS::Reserve(SCompactPoolHandle hcomp) {
    SRxRespawnTargetCI &ci = components.Get(hcomp);
    return ci.available && CSysThread::AtomicUpdateVariable32((volatile RAD_LONG *)&ci.reserved, 0, 1);
}
inline CTransfQ CRxRespawnTargetCS::WorldTransform(SCompactPoolHandle hcomp) const { return components.Get(hcomp).volume.TransfQ(); }
}}

#include "engine/libs/physics/cphbody.h"
inline void NRadEngine::NRadGame::CRxRespawnTargetCS::SRespawnBodyQuery::ProcessBody(const ::NRadEngine::CPhBody &body, unsigned short) {
    bodyfound = 1;
    target = body.Target();
}

namespace NRadEngine { namespace NRadGame {
inline unsigned int SRxRespawnTargetCD::SProperties::OffScreenRequired() const { return flags.True(2); }
inline unsigned int SRxRespawnTargetCD::SProperties::DistanceRequired() const { return flags.True(4); }
inline unsigned int SRxRespawnTargetCD::SProperties::ConflictCheckRequired() const { return flags.True(8); }
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "components/ctransformcs.h"
namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SRxRespawnTargetCD::SProperties::ComponentType() { return RAD_SYM("RxRespawnTarget"); }
inline ::NRadEngine::CSymbol64 NRadEngine::NRadGame::SRxRespawnTargetCD::SProperties::DefaultName() { return ::NRadEngine::NRadGame::SRxRespawnTargetCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine { namespace NRadGame {
}}
