#pragma once
#ifndef RAD_ASSERT_LOG
#define RAD_ASSERT_LOG(cond) do { do { } while (0); } while (0)
#endif

#include "engine/libs/containers/creaderswriterbuffer.h"
#include "engine/libs/containers/cset.h"

#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/sncacomponentdata.h"
#include "engine/libs/containers/ccompactpool.h"
#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/containers/cset.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/io/cmemstream.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include <stddef.h>
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { template <class T0, __int64 N1> class CFixedQueue; }
namespace NRadEngine { struct SDialogueScene; }
namespace NRadEngine { template <class T0> class CReadersWriterBuffer; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { struct SDialogueSceneCI; }
namespace NRadEngine { struct SComponentID; }
namespace NRadEngine { enum EComponentDataLayout : int; }
namespace NRadEngine { struct SCompactPoolHandle; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { class CComponentSystemInit; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { class CDialogueSceneCS; }
namespace NRadEngine { enum EComponentEnableCategory : int; }
namespace NRadEngine { struct SActor; }
namespace NRadEngine { struct SComponentGUID; }
namespace NRadEngine { class CncaGameSpace; }
namespace NRadEngine { struct SDialogueChannel; }
namespace NRadEngine {
struct SDialogueSceneCD {
public:
    struct SProperties;
};
}
static_assert(sizeof(::NRadEngine::SDialogueSceneCD) == 1, "sizeof NRadEngine::SDialogueSceneCD");
struct NRadEngine::SDialogueSceneCD::SProperties : public ::NRadEngine::SncaComponentData::SProperties {
    static ::NRadEngine::CSymbol64 ComponentType();
    static ::NRadEngine::CSymbol64 AppendComponentType(::NRadEngine::CSymbol64);
    static ::NRadEngine::CSymbol64 DefaultName();
    static const unsigned __int64 kDataVersion;
    SProperties();
    template <class T0> int Inspect(T0 &);
};
static_assert(sizeof(::NRadEngine::SDialogueSceneCD::SProperties) == 32, "sizeof NRadEngine::SDialogueSceneCD::SProperties");
namespace NRadEngine {
struct SDialogueScene {
public:
    ::NRadEngine::CSymbol64 scenename;
    ::NRadEngine::CSymbol64 levelname;
    ::NRadEngine::CSymbol64 scenetype;
    SDialogueScene() : scenename((__int64)-1), levelname((__int64)-1), scenetype((__int64)-1) {}
};
}
static_assert(sizeof(::NRadEngine::SDialogueScene) == 24, "sizeof NRadEngine::SDialogueScene");
static_assert(offsetof(::NRadEngine::SDialogueScene, scenename) == 0, "offsetof NRadEngine::SDialogueScene::scenename");
static_assert(offsetof(::NRadEngine::SDialogueScene, levelname) == 8, "offsetof NRadEngine::SDialogueScene::levelname");
static_assert(offsetof(::NRadEngine::SDialogueScene, scenetype) == 16, "offsetof NRadEngine::SDialogueScene::scenetype");
namespace NRadEngine {
struct SDialogueChoice {
    static unsigned __int64 key;
    ::NRadEngine::CSymbol64 scenename;
    const char * text;
    unsigned __int64 id;
    float time;
    float totaltime;
};
}
static_assert(sizeof(::NRadEngine::SDialogueChoice) == 32, "sizeof NRadEngine::SDialogueChoice");
static_assert(offsetof(::NRadEngine::SDialogueChoice, scenename) == 0, "offsetof NRadEngine::SDialogueChoice::scenename");
static_assert(offsetof(::NRadEngine::SDialogueChoice, text) == 8, "offsetof NRadEngine::SDialogueChoice::text");
static_assert(offsetof(::NRadEngine::SDialogueChoice, id) == 16, "offsetof NRadEngine::SDialogueChoice::id");
static_assert(offsetof(::NRadEngine::SDialogueChoice, time) == 24, "offsetof NRadEngine::SDialogueChoice::time");
static_assert(offsetof(::NRadEngine::SDialogueChoice, totaltime) == 28, "offsetof NRadEngine::SDialogueChoice::totaltime");
typedef ::NRadEngine::CFixedQueue<::NRadEngine::SDialogueScene,10> NRadEngine_CFixedQueue_NRadEngine_SDialogueScene_10;
namespace NRadEngine {
template <> class CFixedQueue<::NRadEngine::SDialogueScene,10> {
public:
    ::NRadEngine::SDialogueScene data[10];
    unsigned int current;
    unsigned int end;
    unsigned int count;
    ::NRadEngine::SPad<4> pad;
    CFixedQueue();
    void Enqueue(const ::NRadEngine::SDialogueScene &);
    unsigned int Dequeue();
    unsigned int Dequeue(::NRadEngine::SDialogueScene &);
    void Reset();
    ::NRadEngine::SDialogueScene & GetFirst();
    const ::NRadEngine::SDialogueScene & GetFirst() const;
    ::NRadEngine::SDialogueScene & GetLast();
    const ::NRadEngine::SDialogueScene & GetLast() const;
    unsigned __int64 MaxSize() const;
    unsigned __int64 Used() const;
    unsigned int Full() const;
    unsigned int IsEmpty() const;
    unsigned int GetFirstIndex() const;
    unsigned int GetNextIndex(unsigned int) const;
    unsigned int GetLastIndex() const;
    unsigned int GetPrevIndex(unsigned int) const;
    const ::NRadEngine::SDialogueScene & GetEntry(unsigned int) const;
    ::NRadEngine::SDialogueScene & GetEntry(unsigned int);
    void Remove(unsigned int);
    void *DataPointer();
};
}
static_assert(sizeof(::NRadEngine_CFixedQueue_NRadEngine_SDialogueScene_10) == 256, "sizeof NRadEngine_CFixedQueue_NRadEngine_SDialogueScene_10");
static_assert(offsetof(::NRadEngine_CFixedQueue_NRadEngine_SDialogueScene_10, data) == 0, "offsetof NRadEngine_CFixedQueue_NRadEngine_SDialogueScene_10::data");
static_assert(offsetof(::NRadEngine_CFixedQueue_NRadEngine_SDialogueScene_10, current) == 240, "offsetof NRadEngine_CFixedQueue_NRadEngine_SDialogueScene_10::current");
static_assert(offsetof(::NRadEngine_CFixedQueue_NRadEngine_SDialogueScene_10, end) == 244, "offsetof NRadEngine_CFixedQueue_NRadEngine_SDialogueScene_10::end");
static_assert(offsetof(::NRadEngine_CFixedQueue_NRadEngine_SDialogueScene_10, count) == 248, "offsetof NRadEngine_CFixedQueue_NRadEngine_SDialogueScene_10::count");
static_assert(offsetof(::NRadEngine_CFixedQueue_NRadEngine_SDialogueScene_10, pad) == 252, "offsetof NRadEngine_CFixedQueue_NRadEngine_SDialogueScene_10::pad");
namespace NRadEngine {
struct SDialogueChannel {
public:
    ::NRadEngine::SDialogueScene current;
    ::NRadEngine::SDialogueScene next;
    ::NRadEngine::CFixedTable<::NRadEngine::SDialogueChoice,10> choices;
    ::NRadEngine::CFixedQueue<::NRadEngine::SDialogueScene,10> queue;
};
}
static_assert(sizeof(::NRadEngine::SDialogueChannel) == 632, "sizeof NRadEngine::SDialogueChannel");
static_assert(offsetof(::NRadEngine::SDialogueChannel, current) == 0, "offsetof NRadEngine::SDialogueChannel::current");
static_assert(offsetof(::NRadEngine::SDialogueChannel, next) == 24, "offsetof NRadEngine::SDialogueChannel::next");
static_assert(offsetof(::NRadEngine::SDialogueChannel, choices) == 48, "offsetof NRadEngine::SDialogueChannel::choices");
static_assert(offsetof(::NRadEngine::SDialogueChannel, queue) == 376, "offsetof NRadEngine::SDialogueChannel::queue");
namespace NRadEngine {
struct SDialogueSceneCI {
public:
    unsigned __int64 dataidx;
};
}
static_assert(sizeof(::NRadEngine::SDialogueSceneCI) == 8, "sizeof NRadEngine::SDialogueSceneCI");
static_assert(offsetof(::NRadEngine::SDialogueSceneCI, dataidx) == 0, "offsetof NRadEngine::SDialogueSceneCI::dataidx");
namespace NRadEngine {
class CDialogueSceneCS : public ::NRadEngine::CComponentSystem {
public:
    enum EInteraction : int { eAbort = 0, eQueueLine = 1, eQueueScene = 2, eInterrupt = 3 };
    enum EEnqueue : int { eIgnore = 0, eReplace = 1, eEnqueue = 2 };
    struct MT;
    const ::NRadEngine::CTableXT<::NRadEngine::SDialogueSceneCD::SProperties> * datatable;
    ::NRadEngine::CCompactPool<::NRadEngine::SDialogueSceneCI,::NRadEngine::SComponentID> components;
    ::NRadEngine::CSet<::NRadEngine::CSymbol64,::NRadEngine::CTable> history;
    ::NRadEngine::CReadersWriterBuffer<::NRadEngine::CSet<::NRadEngine::CSymbol64,::NRadEngine::CTable> > hbb;
    ::NRadEngine::CFixedTable<::NRadEngine::SDialogueChannel,10> channels;
    unsigned __int64 choiceid;
    unsigned int abortongamespacedisable;
    unsigned int choiceschanged;
protected:
    int InitDialogueCI(::NRadEngine::SDialogueSceneCI &, const ::NRadEngine::SDialogueSceneCD::SProperties &, ::NRadEngine::SComponentID, ::NRadEngine::SCompactPoolHandle, unsigned __int64, void *);
    virtual int SaveLoadInternal(::NRadEngine::CGameSaveStream &);
    ::NRadEngine::CDialogueSceneCS::EInteraction InteractionBehavior(const ::NRadEngine::SDialogueScene &, const ::NRadEngine::SDialogueScene &) const;
    ::NRadEngine::CDialogueSceneCS::EEnqueue EnqueueBehavior(const ::NRadEngine::SDialogueScene &, const ::NRadEngine::SDialogueScene &) const;
    void AbortLevel(::NRadEngine::CSymbol64);
    void AbortLevel(unsigned int, ::NRadEngine::CSymbol64);
    void CommitChannels();
    void CommitHistory();
    void DeferredCommitChannels() {
        CDeferredMethodQueue::SFunctor0<void, CDialogueSceneCS>::QueueMethod(__MethodQueue(), this, &CDialogueSceneCS::CommitChannels);
    }
    void DeferredCommitHistory() {
        CDeferredMethodQueue::SFunctor0<void,CDialogueSceneCS>::QueueMethod(__MethodQueue(), this, &CDialogueSceneCS::CommitHistory);
    }
public:
    static ::NRadEngine::CSymbol64 Category_() { return ::NRadEngine::CComponentSystem::Category_(); }
    static ::NRadEngine::CSymbol64 Identity_() { return ::NRadEngine::SDialogueSceneCD::SProperties::ComponentType(); }
    static unsigned int StaticIsA(::NRadEngine::CSymbol64 a0, ::NRadEngine::CSymbol64 a1) { if (a0 == ::NRadEngine::CDialogueSceneCS::Category_() && a1 == ::NRadEngine::CDialogueSceneCS::Identity_()) return 1; return ::NRadEngine::CComponentSystem::StaticIsA(a0, a1); }
    virtual unsigned int IsA(CSymbol64 a0, CSymbol64 a1) const { return StaticIsA(a0, a1); }
    static void StaticParentInfo(::NRadEngine::CSymbol64 &a0, ::NRadEngine::CSymbol64 &a1, unsigned __int64 a2) { if (!a2) { a0 = ::NRadEngine::CComponentSystem::Category_(); a1 = ::NRadEngine::CComponentSystem::Identity_(); } else ::NRadEngine::CComponentSystem::StaticParentInfo(a0, a1, a2 - 1); }
    virtual void ParentInfo(CSymbol64 &category, CSymbol64 &identity, unsigned __int64 depth) const { StaticParentInfo(category, identity, depth); }
    static const ::NRadEngine::CComponentSystemInit &DefaultInit() { static ::NRadEngine::CComponentSystemInit init(Category_(), Identity_()); return init; }
    CDeferredMethodMarker DeferredMethodMarker() const { return GameSpaceMT()->MethodQueue().GetMarker(); }
    static const ::NRadEngine::EComponentDataLayout layout;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::CDialogueSceneCS::MT * GetMT() const;
    unsigned int GlobalGetMT(::NRadEngine::CTable<::NRadEngine::CDialogueSceneCS::MT *> &);
    ::NRadEngine::CDialogueSceneCS * GetST();
    const ::NRadEngine::CDialogueSceneCS * GetST() const;
    unsigned int GlobalGetST(::NRadEngine::CTable<::NRadEngine::CDialogueSceneCS *> &);
    ::NRadEngine::CDialogueSceneCS * UnsafeGetST();
    const ::NRadEngine::CDialogueSceneCS * UnsafeGetST() const;
    virtual void SetDataOpaque(const void *data_) { datatable = static_cast<const CTableXT<SDialogueSceneCD::SProperties> *>(data_); }
    static void *CreateDataS() { return CComponentSystem::SDataFactory<SDialogueSceneCD, 0>::CreateData(); }
    virtual void *CreateData() const { return CComponentSystem::SDataFactory<SDialogueSceneCD, 0>::CreateData(); }
    static void DestroyDataS(void *data) { CComponentSystem::SDataFactory<SDialogueSceneCD, 0>::DestroyData(data); }
    virtual void DestroyData(void *data) const { CComponentSystem::SDataFactory<SDialogueSceneCD, 0>::DestroyData(data); }
    virtual void (*GetDestroyDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SDialogueSceneCD, 0>::DestroyData; }
    static void *CloneDataS(void *data) { return CComponentSystem::SDataFactory<SDialogueSceneCD, 0>::CloneData(data); }
    virtual void *CloneData(void *data) const { return CComponentSystem::SDataFactory<SDialogueSceneCD, 0>::CloneData(data); }
    virtual void *(*GetCloneDataFunction() const)(void *) { return &CComponentSystem::SDataFactory<SDialogueSceneCD, 0>::CloneData; }
    static int SaveLoadDataS(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SDialogueSceneCD, 0>::SaveLoadData(data, s); }
    virtual int SaveLoadData(void *data, CGameSaveStream &s) { return CComponentSystem::SDataFactory<SDialogueSceneCD, 0>::SaveLoadData(data, s); }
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
        if (FirstActorComponentT<SDialogueSceneCI>(components, a, id)) return components.HandleFromOwner(id);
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
    virtual unsigned int CopyComponentData(void *data, SActor actor, SComponentID compid) const { return GetComponentPropertiesDataT<SDialogueSceneCD>(*(CTableXT<SDialogueSceneCD::SProperties> *)data, actor, *datatable, compid); }
    virtual unsigned int RemoveActorData(void *dest, SActor actor) const { return RemoveActorPropertiesDataT<SDialogueSceneCD>(*(CTableXT<SDialogueSceneCD::SProperties> *)dest, actor); }
    void SetData(const ::NRadEngine::CTableXT<::NRadEngine::SDialogueSceneCD::SProperties> * p) { datatable = p; }
    CDialogueSceneCS(const ::NRadEngine::CComponentSystemInit &);
    virtual ~CDialogueSceneCS();
    virtual int Initialize();
    virtual int Shutdown();
    virtual void OnGamespaceUnload(::NRadEngine::CncaGameSpace *);
    virtual void OnGamespaceDisabled(::NRadEngine::CncaGameSpace *);
    void Update();
    const ::NRadEngine::CFixedTable<::NRadEngine::SDialogueChannel,10> & Channels() const;
    unsigned int HasSceneFinished(::NRadEngine::CSymbol64) const;
    unsigned int IsSceneCurrent(::NRadEngine::CSymbol64) const;
    unsigned int IsSceneCurrent(unsigned int, ::NRadEngine::CSymbol64) const;
    unsigned int IsSceneNext(unsigned int, ::NRadEngine::CSymbol64) const;
    unsigned int IsSceneActive(::NRadEngine::CSymbol64) const;
    unsigned int IsSceneActive(unsigned int, ::NRadEngine::CSymbol64) const;
    unsigned int CanPlay(unsigned int, ::NRadEngine::SDialogueScene) const;
    unsigned int IsChannelPlayingAnyScene(unsigned int) const;
    ::NRadEngine::CSymbol64 CurrentSceneType(unsigned int) const;
    unsigned __int64 SelectedChoice() const;
    unsigned int ShouldAbortOnGamespaceDisabled() const;
    void SetShouldAbortOnGamespaceDisabled(unsigned int);
    void RequestScene(unsigned int, ::NRadEngine::SDialogueScene);
    void FinishScene(::NRadEngine::CSymbol64);
    void AbortScene(::NRadEngine::CSymbol64);
    void ForceFinishScene(::NRadEngine::CSymbol64);
    void ClearFinishScene(::NRadEngine::CSymbol64);
    void CheckNextScene();
    void StopAllDialogue();
    void StopAllDialogueInChannel(unsigned int);
    unsigned __int64 AddChoice(::NRadEngine::CSymbol64, const char *, float);
    void RemoveChoice(unsigned __int64);
    void SelectChoice(unsigned __int64);
    void AcceptChoice(unsigned __int64);
    void UpdateChoiceTime(unsigned __int64, float);
    void DeferredRequestScene(unsigned int channel, SDialogueScene scene) {
        CDeferredMethodQueue::SFunctor2<void, CDialogueSceneCS, unsigned int, SDialogueScene>::QueueMethod(__MethodQueue(), this, &CDialogueSceneCS::RequestScene, channel, scene);
    }
    void DeferredFinishScene(CSymbol64 scenename) {
        CDeferredMethodQueue::SFunctor1<void, CDialogueSceneCS, CSymbol64>::QueueMethod(__MethodQueue(), this, &CDialogueSceneCS::FinishScene, scenename);
    }
    void DeferredAbortScene(CSymbol64 scenename) {
        CDeferredMethodQueue::SFunctor1<void, CDialogueSceneCS, CSymbol64>::QueueMethod(__MethodQueue(), this, &CDialogueSceneCS::AbortScene, scenename);
    }
    void DeferredForceFinishScene(CSymbol64 scenename) {
        CDeferredMethodQueue::SFunctor1<void, CDialogueSceneCS, CSymbol64>::QueueMethod(__MethodQueue(), this, &CDialogueSceneCS::ForceFinishScene, scenename);
    }
    void DeferredClearFinishScene(CSymbol64 scenename) {
        CDeferredMethodQueue::SFunctor1<void, CDialogueSceneCS, CSymbol64>::QueueMethod(__MethodQueue(), this, &CDialogueSceneCS::ClearFinishScene, scenename);
    }
    CFuture<unsigned __int64> DeferredAddChoice(CSymbol64 a1, const char *a2, float a3)
    {
        return CDeferredMethodQueue::SFunctor3<unsigned __int64, CDialogueSceneCS, CSymbol64, const char *, float>::QueueMethod(__MethodQueue(), this, &CDialogueSceneCS::AddChoice, a1, a2, a3);
    }
    void DeferredRemoveChoice(unsigned __int64 choice) { CDeferredMethodQueue::SFunctor1<void, CDialogueSceneCS, unsigned __int64>::QueueMethod(__MethodQueue(), this, &CDialogueSceneCS::RemoveChoice, choice); }
    void DeferredSelectChoice(unsigned __int64 choice) {
        CDeferredMethodQueue::SFunctor1<void, CDialogueSceneCS, unsigned __int64>::QueueMethod(__MethodQueue(), this, &CDialogueSceneCS::SelectChoice, choice);
    }
    void DeferredAcceptChoice(unsigned __int64 a0) {
        CDeferredMethodQueue::SFunctor1<void, CDialogueSceneCS, unsigned __int64>::QueueMethod(__MethodQueue(), this, &CDialogueSceneCS::AcceptChoice, a0);
    }
    void DeferredUpdateChoiceTime(unsigned __int64 choice, float time) {
        ::NRadEngine::CDeferredMethodQueue::SFunctor2<void, ::NRadEngine::CDialogueSceneCS, unsigned __int64, float>::QueueMethod(__MethodQueue(), this, &::NRadEngine::CDialogueSceneCS::UpdateChoiceTime, choice, time);
    }
    void DeferredCheckNextScene() {
        CDeferredMethodQueue::SFunctor0<void, CDialogueSceneCS>::QueueMethod(__MethodQueue(), this, &CDialogueSceneCS::CheckNextScene);
    }
    void DeferredStopAllDialogue() {
        CDeferredMethodQueue::SFunctor0<void, CDialogueSceneCS>::QueueMethod(__MethodQueue(), this, &CDialogueSceneCS::StopAllDialogue);
    }
    void DeferredStopAllDialogueInChannel(unsigned int channel) {
        CDeferredMethodQueue::SFunctor1<void, CDialogueSceneCS, unsigned int>::QueueMethod(__MethodQueue(), this, &CDialogueSceneCS::StopAllDialogueInChannel, channel);
    }
    void EmitOnChoicesChanged(::NRadEngine::SCompactPoolHandle handle) const {
        gamespace->SendComponentEventGlobal(RAD_SYM("delegate_OnChoicesChanged"), ComponentOwner(handle),
                                            ComponentID(handle).componentname);
    }
};
}
static_assert(sizeof(::NRadEngine::CDialogueSceneCS) == 6776, "sizeof NRadEngine::CDialogueSceneCS");
static_assert(offsetof(::NRadEngine::CDialogueSceneCS, datatable) == 168, "offsetof NRadEngine::CDialogueSceneCS::datatable");
static_assert(offsetof(::NRadEngine::CDialogueSceneCS, components) == 176, "offsetof NRadEngine::CDialogueSceneCS::components");
static_assert(offsetof(::NRadEngine::CDialogueSceneCS, history) == 288, "offsetof NRadEngine::CDialogueSceneCS::history");
static_assert(offsetof(::NRadEngine::CDialogueSceneCS, hbb) == 344, "offsetof NRadEngine::CDialogueSceneCS::hbb");
static_assert(offsetof(::NRadEngine::CDialogueSceneCS, channels) == 432, "offsetof NRadEngine::CDialogueSceneCS::channels");
static_assert(offsetof(::NRadEngine::CDialogueSceneCS, choiceid) == 6760, "offsetof NRadEngine::CDialogueSceneCS::choiceid");
static_assert(offsetof(::NRadEngine::CDialogueSceneCS, abortongamespacedisable) == 6768, "offsetof NRadEngine::CDialogueSceneCS::abortongamespacedisable");
static_assert(offsetof(::NRadEngine::CDialogueSceneCS, choiceschanged) == 6772, "offsetof NRadEngine::CDialogueSceneCS::choiceschanged");
struct NRadEngine::CDialogueSceneCS::MT : public ::NRadEngine::CDialogueSceneCS {
public:
};
static_assert(sizeof(::NRadEngine::CDialogueSceneCS::MT) == 6776, "sizeof NRadEngine::CDialogueSceneCS::MT");

namespace NRadEngine { inline CFixedQueue<SDialogueScene, 10>::CFixedQueue() : current(0), end(0), count(0), pad(0) {} }
namespace NRadEngine {
}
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
inline SDialogueSceneCD::SProperties::SProperties() {}
}
namespace NRadEngine {
template <class I> int SDialogueSceneCD::SProperties::Inspect(I &inspector) {
    RAD_TRACE_SCOPE();
    RAD_CHECK_RETURN(::NRadEngine::SncaComponentData::SProperties::Inspect(inspector));
    return 0;
}
}

namespace NRadEngine {
}
inline ::NRadEngine::CDialogueSceneCS *NRadEngine::CDialogueSceneCS::UnsafeGetST() { return this; }

#include "engine/libs/game/cncagamespace.h"
namespace NRadEngine {
}

#include "engine/libs/game/cncagamespace.h"
namespace NRadEngine {
inline unsigned int CFixedQueue<SDialogueScene, 10>::IsEmpty() const { return count == 0; }
inline unsigned int CFixedQueue<SDialogueScene, 10>::Full() const { return count == 10; }
inline void CFixedQueue<SDialogueScene, 10>::Enqueue(const SDialogueScene &entry) {
    RAD_ASSERT_LOG(Full() == false);
    data[end] = entry;
    if (++end == 10)
        end = 0;
    ++count;
}
inline unsigned int CFixedQueue<SDialogueScene, 10>::Dequeue() {
    if (IsEmpty())
        return 0;
    if (++current == 10)
        current = 0;
    --count;
    return 1;
}
inline void CFixedQueue<SDialogueScene, 10>::Reset() {
    current = 0;
    end = 0;
    count = 0;
}
inline SDialogueScene &CFixedQueue<SDialogueScene, 10>::GetFirst() { RAD_ASSERT(IsEmpty() == false); return data[current]; }
inline unsigned int CFixedQueue<SDialogueScene, 10>::GetFirstIndex() const { RAD_ASSERT(IsEmpty() == false); return current; }
inline unsigned int CFixedQueue<SDialogueScene, 10>::GetNextIndex(unsigned int curridx) const {
    RAD_ASSERT(curridx < 10);
    if (++curridx == 10)
        curridx = 0;
    if (curridx == end)
        return (unsigned int)-1;
    return curridx;
}
inline const SDialogueScene &CFixedQueue<SDialogueScene, 10>::GetEntry(unsigned int idx) const { return data[idx]; }
}

#include "engine/libs/os/thread/csysthread_win_xb1.h"
namespace NRadEngine {
template <> inline void CReadersWriterBuffer<CSet<CSymbol64, CTable> >::CommitWrite() {
    RAD_ASSERT(readptr != writeptr);
    CSet<CSymbol64, CTable> *volatile oldptr = readptr;
    const unsigned int updated = CSysThread::AtomicUpdatePointer((void *volatile *)&readptr, oldptr, writeptr);
    RAD_ASSERT(updated);
}
}

namespace NRadEngine {
inline unsigned __int64 CFixedQueue<SDialogueScene, 10>::Used() const { return count; }
inline SDialogueScene &CFixedQueue<SDialogueScene, 10>::GetEntry(unsigned int i) { return data[i]; }
}

#include "engine/libs/error/errormacros.h"
#include "engine/libs/io/cbinarystreaminspectorattach.h"
#include "engine/libs/io/cbinarystreaminspectorwrite.h"
#include "engine/libs/io/cmemstream.h"
#include "engine/libs/os/thread/csysthread_win_xb1.h"
namespace NRadEngine {
template <> inline void CReadersWriterBuffer<CSet<CSymbol64, CTable> >::CopyBackToReadBuffer() {
    RAD_ASSERT(readptr == writeptr);
    stream.SetReadWriteMemory(readbuff.GetString(), readbuff.Size());
    CBinaryStreamInspectorWrite<1> writeserializer(stream);
    RAD_CHECK_NOBREAK(Inspect(writeserializer, *writeptr, RAD_SYM("*writeptr")));
    stream.SetReadOnlyMemory(readbuff.GetString(), readbuff.Size());
    stream.SetPersistent();
    CSet<CSymbol64, CTable> *newreadptr = nullptr;
    CBinaryStreamInspectorAttach readserializer(stream);
    RAD_CHECK_NOBREAK(readserializer.Fixup(newreadptr));
    CSet<CSymbol64, CTable> *volatile prev = readptr;
    const unsigned int updated = CSysThread::AtomicUpdatePointer((void *volatile *)&readptr, prev, newreadptr);
    RAD_ASSERT(updated);
}
}

inline NRadEngine::CDialogueSceneCS *NRadEngine::CDialogueSceneCS::GetST() { return GetSTInternal<CDialogueSceneCS>(); }

#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}

namespace NRadEngine {
}

#include "engine/libs/essentials/csymbol64.h"
inline const ::NRadEngine::CFixedTable<::NRadEngine::SDialogueChannel,10> & NRadEngine::CDialogueSceneCS::Channels() const { return channels; }
inline unsigned __int64 NRadEngine::CDialogueSceneCS::SelectedChoice() const { return choiceid; }
inline void NRadEngine::CDialogueSceneCS::SetShouldAbortOnGamespaceDisabled(unsigned int a0) { abortongamespacedisable = a0; }
inline ::NRadEngine::CSymbol64 NRadEngine::SDialogueSceneCD::SProperties::ComponentType() { return RAD_SYM("ncaDialogueScene"); }

#include "engine/libs/components/ccomponentsystem.h"
namespace NRadEngine {
}
