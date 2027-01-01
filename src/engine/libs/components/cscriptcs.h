#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/scomponentid.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/resource/cassetname.h"
#include "engine/libs/threading/clockfreequeue.h"
#include <stddef.h>
#ifndef RADX_PMEM
#define RADX_PMEM
struct __pmem8 { void *a; }; struct __pmem16 { void *a, *b; }; struct __pmem24 { void *a, *b, *c; };
#endif
namespace NRadEngine { class CScriptCS; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CScriptInstance; }
namespace NRadEngine { struct SComponentScriptNodeContext; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { struct SScriptCI; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { enum EExclusiveUpdatePriority : int; }
namespace NRadEngine { class CComponentScriptNode; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine {
struct SComponentScriptNodeContext {
public:
    ::NRadEngine::CScriptCS * scriptcs;
    ::NRadEngine::SComponentID componentid;
};
}
static_assert(sizeof(::NRadEngine::SComponentScriptNodeContext) == 24, "sizeof NRadEngine::SComponentScriptNodeContext");
static_assert(offsetof(::NRadEngine::SComponentScriptNodeContext, scriptcs) == 0, "offsetof NRadEngine::SComponentScriptNodeContext::scriptcs");
static_assert(offsetof(::NRadEngine::SComponentScriptNodeContext, componentid) == 8, "offsetof NRadEngine::SComponentScriptNodeContext::componentid");
namespace NRadEngine {
struct SScriptCD {
public:
    struct SProperties;
    struct SStringData;
    struct SFlagData;
    struct SSymbolData;
    struct SIntData;
    struct SReal4Data;
    struct SReal3Data;
    struct SReal2Data;
    struct SRealData;
};
}
static_assert(sizeof(::NRadEngine::SScriptCD) == 1, "sizeof NRadEngine::SScriptCD");
struct NRadEngine::SScriptCD::SRealData {
public:
    ::NRadEngine::CSymbol64 name;
    float value;
    ::NRadEngine::SPad<4> pad_;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::SScriptCD::SRealData) == 16, "sizeof NRadEngine::SScriptCD::SRealData");
static_assert(offsetof(::NRadEngine::SScriptCD::SRealData, name) == 0, "offsetof NRadEngine::SScriptCD::SRealData::name");
static_assert(offsetof(::NRadEngine::SScriptCD::SRealData, value) == 8, "offsetof NRadEngine::SScriptCD::SRealData::value");
static_assert(offsetof(::NRadEngine::SScriptCD::SRealData, pad_) == 12, "offsetof NRadEngine::SScriptCD::SRealData::pad_");
struct NRadEngine::SScriptCD::SReal2Data {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::C2Vector value;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(name);
        RAD_INSPECT(value);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::SScriptCD::SReal2Data) == 16, "sizeof NRadEngine::SScriptCD::SReal2Data");
static_assert(offsetof(::NRadEngine::SScriptCD::SReal2Data, name) == 0, "offsetof NRadEngine::SScriptCD::SReal2Data::name");
static_assert(offsetof(::NRadEngine::SScriptCD::SReal2Data, value) == 8, "offsetof NRadEngine::SScriptCD::SReal2Data::value");
struct NRadEngine::SScriptCD::SReal3Data {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::C3Vector value;
    ::NRadEngine::SPad<4> pad_;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(name);
        RAD_INSPECT(value);
        RAD_INSPECT(pad_);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::SScriptCD::SReal3Data) == 24, "sizeof NRadEngine::SScriptCD::SReal3Data");
static_assert(offsetof(::NRadEngine::SScriptCD::SReal3Data, name) == 0, "offsetof NRadEngine::SScriptCD::SReal3Data::name");
static_assert(offsetof(::NRadEngine::SScriptCD::SReal3Data, value) == 8, "offsetof NRadEngine::SScriptCD::SReal3Data::value");
static_assert(offsetof(::NRadEngine::SScriptCD::SReal3Data, pad_) == 20, "offsetof NRadEngine::SScriptCD::SReal3Data::pad_");
struct NRadEngine::SScriptCD::SReal4Data {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::C4Vector value;
    template <class I> int Inspect(I &inspector) {
        RAD_TRACE_SCOPE();
        RAD_INSPECT(name);
        RAD_INSPECT(value);
        return 0;
    }
};
static_assert(sizeof(::NRadEngine::SScriptCD::SReal4Data) == 24, "sizeof NRadEngine::SScriptCD::SReal4Data");
static_assert(offsetof(::NRadEngine::SScriptCD::SReal4Data, name) == 0, "offsetof NRadEngine::SScriptCD::SReal4Data::name");
static_assert(offsetof(::NRadEngine::SScriptCD::SReal4Data, value) == 8, "offsetof NRadEngine::SScriptCD::SReal4Data::value");
struct NRadEngine::SScriptCD::SIntData {
public:
    ::NRadEngine::CSymbol64 name;
    __int64 value;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::SScriptCD::SIntData) == 16, "sizeof NRadEngine::SScriptCD::SIntData");
static_assert(offsetof(::NRadEngine::SScriptCD::SIntData, name) == 0, "offsetof NRadEngine::SScriptCD::SIntData::name");
static_assert(offsetof(::NRadEngine::SScriptCD::SIntData, value) == 8, "offsetof NRadEngine::SScriptCD::SIntData::value");
struct NRadEngine::SScriptCD::SSymbolData {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 value;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::SScriptCD::SSymbolData) == 16, "sizeof NRadEngine::SScriptCD::SSymbolData");
static_assert(offsetof(::NRadEngine::SScriptCD::SSymbolData, name) == 0, "offsetof NRadEngine::SScriptCD::SSymbolData::name");
static_assert(offsetof(::NRadEngine::SScriptCD::SSymbolData, value) == 8, "offsetof NRadEngine::SScriptCD::SSymbolData::value");
struct NRadEngine::SScriptCD::SFlagData {
public:
    ::NRadEngine::CSymbol64 name;
    unsigned int value;
    ::NRadEngine::SPad<4> pad_;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::SScriptCD::SFlagData) == 16, "sizeof NRadEngine::SScriptCD::SFlagData");
static_assert(offsetof(::NRadEngine::SScriptCD::SFlagData, name) == 0, "offsetof NRadEngine::SScriptCD::SFlagData::name");
static_assert(offsetof(::NRadEngine::SScriptCD::SFlagData, value) == 8, "offsetof NRadEngine::SScriptCD::SFlagData::value");
static_assert(offsetof(::NRadEngine::SScriptCD::SFlagData, pad_) == 12, "offsetof NRadEngine::SScriptCD::SFlagData::pad_");
struct NRadEngine::SScriptCD::SStringData {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CFixedStringT<64> value;
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::SScriptCD::SStringData) == 72, "sizeof NRadEngine::SScriptCD::SStringData");
static_assert(offsetof(::NRadEngine::SScriptCD::SStringData, name) == 0, "offsetof NRadEngine::SScriptCD::SStringData::name");
static_assert(offsetof(::NRadEngine::SScriptCD::SStringData, value) == 8, "offsetof NRadEngine::SScriptCD::SStringData::value");
struct NRadEngine::SScriptCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    ::NRadEngine::CAssetName scriptasset;
    ::NRadEngine::CTable<::NRadEngine::SScriptCD::SRealData> realdata;
    ::NRadEngine::CTable<::NRadEngine::SScriptCD::SReal2Data> real2data;
    ::NRadEngine::CTable<::NRadEngine::SScriptCD::SReal3Data> real3data;
    ::NRadEngine::CTable<::NRadEngine::SScriptCD::SReal4Data> real4data;
    ::NRadEngine::CTable<::NRadEngine::SScriptCD::SIntData> intdata;
    ::NRadEngine::CTableXT<::NRadEngine::SScriptCD::SSymbolData> symdata;
    ::NRadEngine::CTableXT<::NRadEngine::SScriptCD::SFlagData> flagdata;
    ::NRadEngine::CTableXT<::NRadEngine::SScriptCD::SStringData> stringdata;
    SProperties() {}
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::SScriptCD::SProperties) == 488, "sizeof NRadEngine::SScriptCD::SProperties");
static_assert(offsetof(::NRadEngine::SScriptCD::SProperties, scriptasset) == 32, "offsetof NRadEngine::SScriptCD::SProperties::scriptasset");
static_assert(offsetof(::NRadEngine::SScriptCD::SProperties, realdata) == 40, "offsetof NRadEngine::SScriptCD::SProperties::realdata");
static_assert(offsetof(::NRadEngine::SScriptCD::SProperties, real2data) == 96, "offsetof NRadEngine::SScriptCD::SProperties::real2data");
static_assert(offsetof(::NRadEngine::SScriptCD::SProperties, real3data) == 152, "offsetof NRadEngine::SScriptCD::SProperties::real3data");
static_assert(offsetof(::NRadEngine::SScriptCD::SProperties, real4data) == 208, "offsetof NRadEngine::SScriptCD::SProperties::real4data");
static_assert(offsetof(::NRadEngine::SScriptCD::SProperties, intdata) == 264, "offsetof NRadEngine::SScriptCD::SProperties::intdata");
static_assert(offsetof(::NRadEngine::SScriptCD::SProperties, symdata) == 320, "offsetof NRadEngine::SScriptCD::SProperties::symdata");
static_assert(offsetof(::NRadEngine::SScriptCD::SProperties, flagdata) == 376, "offsetof NRadEngine::SScriptCD::SProperties::flagdata");
static_assert(offsetof(::NRadEngine::SScriptCD::SProperties, stringdata) == 432, "offsetof NRadEngine::SScriptCD::SProperties::stringdata");
namespace NRadEngine {
struct SScriptCI {
public:
    unsigned __int64 dataidx;
    ::NRadEngine::CScriptInstance * script;
    ::NRadEngine::SComponentScriptNodeContext * context;
    int SaveLoad(::NRadEngine::CGameSaveStream &, ::NRadEngine::CComponentSystem &, ::NRadEngine::SCompactPoolHandle);
};
}
static_assert(sizeof(::NRadEngine::SScriptCI) == 24, "sizeof NRadEngine::SScriptCI");
static_assert(offsetof(::NRadEngine::SScriptCI, dataidx) == 0, "offsetof NRadEngine::SScriptCI::dataidx");
static_assert(offsetof(::NRadEngine::SScriptCI, script) == 8, "offsetof NRadEngine::SScriptCI::script");
static_assert(offsetof(::NRadEngine::SScriptCI, context) == 16, "offsetof NRadEngine::SScriptCI::context");
namespace NRadEngine {
class CScriptCS : public ::NRadEngine::CComponentSystem {
public:
    struct MT;
    struct SScriptNodeExclusiveUpdate {
    public:
        ::NRadEngine::CComponentScriptNode * node;
    TMethod<void (::NRadEngine::CComponentScriptNode::*)(), 24> method;
    };
    const ::NRadEngine::CTableXT<::NRadEngine::SScriptCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::SScriptCI,::NRadEngine::SComponentID> components;
    __int64 numexclusiveupdates[2];
    ::NRadEngine::CLockFreeQueue<::NRadEngine::CScriptCS::SScriptNodeExclusiveUpdate> exclusiveupdatequeues[2];
protected:
    int InitScriptCI(::NRadEngine::SScriptCI &, const ::NRadEngine::SScriptCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual void OnComponentRecycled(::NRadEngine::SCompactPoolHandle);
    virtual int PrepareForLoad();
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    virtual int SaveLoadComponentInternal(::NRadEngine::CGameSaveStream &, ::NRadEngine::SComponentID);
    virtual int FinalizeLoad();
    void RebindScriptFunctions();
    void UpdateScriptMT(unsigned int, unsigned int);
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::SScriptCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CScriptCS::Category_() && a1 == ::NRadEngine::CScriptCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    CDeferredMethodMarker DeferredMethodMarker() const { return GameSpaceMT()->MethodQueue().GetMarker(); }
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::CScriptCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CScriptCS::MT *> &);
    ::NRadEngine::CScriptCS * GetST();
    const ::NRadEngine::CScriptCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CScriptCS *> &);
    ::NRadEngine::CScriptCS * UnsafeGetST();
    const ::NRadEngine::CScriptCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SScriptCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SScriptCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SScriptCD, 0>::CreateData(); }
    static void DestroyDataS(void* a0) { ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SScriptCD, 0 >::DestroyData(a0); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SScriptCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SScriptCD, 0>::DestroyData; }
    static void* CloneDataS(void* a0) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SScriptCD, 0 >::CloneData(a0); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SScriptCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SScriptCD, 0>::CloneData; }
    static int SaveLoadDataS(void* a0, ::NRadEngine::CGameSaveStream& a1) { return ::NRadEngine::CComponentSystem::SDataFactory<::NRadEngine::SScriptCD, 0 >::SaveLoadData(a0, a1); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SScriptCD, 0>::SaveLoadData(data, s); }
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
        if (FirstActorComponentT<SScriptCI>(components, a, id)) return components.HandleFromOwner(id);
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
        return GetComponentPropertiesDataT<SScriptCD>(*(CTableXT<SScriptCD::SProperties> *)data, actor, *datatable, id);
    }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SScriptCD>(*(CTableXT<SScriptCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::SScriptCD::SProperties> *a0) { datatable = a0; }
    CScriptCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CScriptCS();
    virtual int Initialize();
    int InitializeStartScripts();
    virtual int RemoveReferences();
    virtual int Shutdown();
    virtual void RestoreCheckpoint(::NRadEngine::CSymbol64);
    void Run(::NRadEngine::SCompactPoolHandle);
    void DeferredRun(::NRadEngine::SCompactPoolHandle handle) {
        ::NRadEngine::CDeferredMethodQueue::SFunctor1<void, ::NRadEngine::CScriptCS, ::NRadEngine::SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &::NRadEngine::CScriptCS::Run, handle);
    }
    void Stop(::NRadEngine::SCompactPoolHandle);
    void DeferredStop(SCompactPoolHandle handle) {
        CDeferredMethodQueue::SFunctor1<void, CScriptCS, SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CScriptCS::Stop, handle);
    }
    void UpdateScripts();
    void UpdateScriptsExclusive(::NRadEngine::EExclusiveUpdatePriority);
    void UpdateScriptsExclusiveNormal();
    void UpdateScriptsExclusiveLevelLoad();
    void RegisterScriptNodeExclusiveUpdate(::NRadEngine::CComponentScriptNode *, void (::NRadEngine::CComponentScriptNode::*)(), ::NRadEngine::EExclusiveUpdatePriority);
    float Real(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64) const;
    ::NRadEngine::C2Vector Real2(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64) const;
    ::NRadEngine::C3Vector Real3(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64) const;
    ::NRadEngine::C4Vector Real4(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64) const;
    int Integer(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64) const;
    ::NRadEngine::CSymbol64 Symbol(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64) const;
    bool Flag(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64) const;
    const char * String(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64) const;
    void SetReal(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, float);
    void SetReal2(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::C2Vector);
    void SetReal3(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::C3Vector);
    void SetReal4(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::C4Vector);
    void SetInteger(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, int);
    void SetSymbol(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    void SetFlag(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, bool);
    void SetString(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, const char *);
    unsigned int FunctionExists(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64);
    void FunctionSetParam(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, const void *, void *);
    void FunctionCall(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, void *, void *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, __int64);
    void FunctionRebind(::NRadEngine::SCompactPoolHandle, void *, void *, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, __int64);
    void DeferredSetReal(SCompactPoolHandle a1, CSymbol64 a2, float a3) { CDeferredMethodQueue::SFunctor3<void, CScriptCS, SCompactPoolHandle, CSymbol64, float>::QueueMethod(__MethodQueue(), this, &CScriptCS::SetReal, a1, a2, a3); }
    void DeferredSetReal2(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::C2Vector);
    void DeferredSetReal3(SCompactPoolHandle a0, CSymbol64 a1, C3Vector a2) {
        CDeferredMethodQueue::SFunctor3<void, CScriptCS, SCompactPoolHandle, CSymbol64, C3Vector>::QueueMethod(__MethodQueue(), this, &CScriptCS::SetReal3, a0, a1, a2);
    }
    void DeferredSetReal4(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, ::NRadEngine::C4Vector);
    void DeferredSetInteger(SCompactPoolHandle a1, CSymbol64 a2, int a3) { CDeferredMethodQueue::SFunctor3<void, CScriptCS, SCompactPoolHandle, CSymbol64, int>::QueueMethod(__MethodQueue(), this, &CScriptCS::SetInteger, a1, a2, a3); }
    void DeferredSetSymbol(SCompactPoolHandle a1, CSymbol64 a2, CSymbol64 a3) { CDeferredMethodQueue::SFunctor3<void, CScriptCS, SCompactPoolHandle, CSymbol64, CSymbol64>::QueueMethod(__MethodQueue(), this, &CScriptCS::SetSymbol, a1, a2, a3); }
    void DeferredSetFlag(SCompactPoolHandle a1, CSymbol64 a2, bool a3) { CDeferredMethodQueue::SFunctor3<void, CScriptCS, SCompactPoolHandle, CSymbol64, bool>::QueueMethod(__MethodQueue(), this, &CScriptCS::SetFlag, a1, a2, a3); }
    void DeferredSetString(::NRadEngine::SCompactPoolHandle, ::NRadEngine::CSymbol64, const char *);
    void DeferredFunctionCall(::NRadEngine::SCompactPoolHandle a0, ::NRadEngine::CSymbol64 a1, void *a2, void *a3, ::NRadEngine::CSymbol64 a4, ::NRadEngine::CSymbol64 a5, __int64 a6) {
        ::NRadEngine::CDeferredMethodQueue::SFunctor7<void, CScriptCS, SCompactPoolHandle, CSymbol64, void *, void *, CSymbol64, CSymbol64, __int64>::QueueMethod(__MethodQueue(), this, &CScriptCS::FunctionCall, a0, a1, a2, a3, a4, a5, a6);
    }
    void DeferredFunctionRebind(::NRadEngine::SCompactPoolHandle component, void *params, void *out, ::NRadEngine::CSymbol64 caller, ::NRadEngine::CSymbol64 callercomponent, __int64 nodeid) {
        ::NRadEngine::CDeferredMethodQueue::SFunctor6<void, CScriptCS, SCompactPoolHandle, void *, void *, CSymbol64, CSymbol64, __int64>::QueueMethod(GameSpaceMT()->MethodQueue(), this, &CScriptCS::FunctionRebind, component, params, out, caller, callercomponent, nodeid);
    }
    unsigned int Running(::NRadEngine::SCompactPoolHandle) const;
    void TransferParticipants(::NRadEngine::CComponentHandle<::NRadEngine::CScriptCS>, ::NRadEngine::SCompactPoolHandle);
    void DeferredTransferParticipants(CComponentHandle<CScriptCS> a1, SCompactPoolHandle a2) { CDeferredMethodQueue::SFunctor2<void, CScriptCS, CComponentHandle<CScriptCS>, SCompactPoolHandle>::QueueMethod(__MethodQueue(), this, &CScriptCS::TransferParticipants, a1, a2); }
};
}
static_assert(sizeof(::NRadEngine::CScriptCS) == 992, "sizeof NRadEngine::CScriptCS");
static_assert(offsetof(::NRadEngine::CScriptCS, datatable) == 168, "offsetof NRadEngine::CScriptCS::datatable");
static_assert(offsetof(::NRadEngine::CScriptCS, components) == 176, "offsetof NRadEngine::CScriptCS::components");
static_assert(offsetof(::NRadEngine::CScriptCS, numexclusiveupdates) == 288, "offsetof NRadEngine::CScriptCS::numexclusiveupdates");
static_assert(offsetof(::NRadEngine::CScriptCS, exclusiveupdatequeues) == 304, "offsetof NRadEngine::CScriptCS::exclusiveupdatequeues");
static_assert(sizeof(::NRadEngine::CScriptCS::SScriptNodeExclusiveUpdate) == 32, "sizeof NRadEngine::CScriptCS::SScriptNodeExclusiveUpdate");
static_assert(offsetof(::NRadEngine::CScriptCS::SScriptNodeExclusiveUpdate, node) == 0, "offsetof NRadEngine::CScriptCS::SScriptNodeExclusiveUpdate::node");
static_assert(offsetof(::NRadEngine::CScriptCS::SScriptNodeExclusiveUpdate, method) == 8, "offsetof NRadEngine::CScriptCS::SScriptNodeExclusiveUpdate::method");
struct NRadEngine::CScriptCS::MT : public ::NRadEngine::CScriptCS {
public:
};
static_assert(sizeof(::NRadEngine::CScriptCS::MT) == 992, "sizeof NRadEngine::CScriptCS::MT");
namespace NRadEngine {
}
namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/inspect.h"
namespace NRadEngine {
template <class I> int SScriptCD::SRealData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    RAD_INSPECT(value);
    RAD_INSPECT(pad_);
    return 0;
}
}
namespace NRadEngine {
}
namespace NRadEngine {
}
namespace NRadEngine {
}
namespace NRadEngine {
template <class I> int SScriptCD::SIntData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    RAD_INSPECT(value);
    return 0;
}
}
namespace NRadEngine {
template <class I> int SScriptCD::SSymbolData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    RAD_INSPECT(value);
    return 0;
}
}
namespace NRadEngine {
template <class I> int SScriptCD::SFlagData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    RAD_INSPECT(value);
    RAD_INSPECT(pad_);
    return 0;
}
}
namespace NRadEngine {
template <class I> int SScriptCD::SStringData::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_INSPECT(name);
    RAD_INSPECT(value);
    return 0;
}
}
namespace NRadEngine {
template <class I> int SScriptCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    RAD_INSPECT(scriptasset);
    RAD_INSPECT_TABLE(realdata, "realdata");
    RAD_INSPECT_TABLE(real2data, "real2data");
    RAD_INSPECT_TABLE(real3data, "real3data");
    RAD_INSPECT_TABLE(real4data, "real4data");
    RAD_INSPECT_TABLE(intdata, "intdata");
    RAD_INSPECT_TABLE(symdata, "symdata");
    RAD_INSPECT_TABLE(flagdata, "flagdata");
    RAD_INSPECT_TABLE(stringdata, "stringdata");
    return 0;
}
}

#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "engine/libs/game/cncagamespace.h"

namespace NRadEngine {
}

namespace NRadEngine {
inline CScriptCS *CScriptCS::GetST() { return GetSTInternal<CScriptCS>(); }
inline const CScriptCS *CScriptCS::GetST() const { return GetSTInternal<CScriptCS>(); }
}

#include "engine/libs/components/sactor.h"
#include "engine/libs/components/scomponentid.h"
namespace NRadEngine {
}
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine { inline void CScriptCS::DeferredSetString(SCompactPoolHandle component, CSymbol64 name, const char *value) { CDeferredMethodQueue::SFunctor3<void, CScriptCS, SCompactPoolHandle, CSymbol64, const char *>::QueueMethod(__MethodQueue(), this, &CScriptCS::SetString, component, name, value); } }

namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"

#include "engine/libs/essentials/csymbol64.h"
inline ::NRadEngine::CSymbol64 NRadEngine::SScriptCD::SProperties::ComponentType() { return RAD_SYM("ncaScript"); }
inline ::NRadEngine::CSymbol64 NRadEngine::SScriptCD::SProperties::DefaultName() { return ::NRadEngine::SScriptCD::SProperties::ComponentType(); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}

namespace NRadEngine {
}
