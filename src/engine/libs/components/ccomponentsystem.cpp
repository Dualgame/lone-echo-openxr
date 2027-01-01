#include "engine/libs/essentials/padding.h"
#include <stddef.h>
#ifndef RADX_PMEM
#define RADX_PMEM
struct __pmem8 { void *a; }; struct __pmem16 { void *a, *b; }; struct __pmem24 { void *a, *b, *c; };
#endif
namespace NRadEngine { class CComponentSystem; }
namespace NRadEngine { struct TTaskGroup; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine {
struct SComponentUpdateTask {
public:
    ::NRadEngine::CComponentSystem * cs;
    TMethod<void (::NRadEngine::CComponentSystem::*)(unsigned int, unsigned int), 24> method;
    ::NRadEngine::TTaskGroup * group;
    const ::NRadEngine::CSymbol64 * compsysaccess;
    unsigned int isglobal;
    ::NRadEngine::SPad<4> pad_;
    volatile RAD_LONG * index;
    RAD_LONG span;
    RAD_LONG count;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SComponentUpdateTask) == 72, "sizeof NRadEngine::SComponentUpdateTask");
static_assert(offsetof(::NRadEngine::SComponentUpdateTask, cs) == 0, "offsetof NRadEngine::SComponentUpdateTask::cs");
static_assert(offsetof(::NRadEngine::SComponentUpdateTask, method) == 8, "offsetof NRadEngine::SComponentUpdateTask::method");
static_assert(offsetof(::NRadEngine::SComponentUpdateTask, group) == 32, "offsetof NRadEngine::SComponentUpdateTask::group");
static_assert(offsetof(::NRadEngine::SComponentUpdateTask, compsysaccess) == 40, "offsetof NRadEngine::SComponentUpdateTask::compsysaccess");
static_assert(offsetof(::NRadEngine::SComponentUpdateTask, isglobal) == 48, "offsetof NRadEngine::SComponentUpdateTask::isglobal");
static_assert(offsetof(::NRadEngine::SComponentUpdateTask, pad_) == 52, "offsetof NRadEngine::SComponentUpdateTask::pad_");
static_assert(offsetof(::NRadEngine::SComponentUpdateTask, index) == 56, "offsetof NRadEngine::SComponentUpdateTask::index");
static_assert(offsetof(::NRadEngine::SComponentUpdateTask, span) == 64, "offsetof NRadEngine::SComponentUpdateTask::span");
static_assert(offsetof(::NRadEngine::SComponentUpdateTask, count) == 68, "offsetof NRadEngine::SComponentUpdateTask::count");
#include "game/cgamesavestream.h"
#include "game/cncagame.h"
#include "game/cncagamespace.h"
#include "numerics/c3vector.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/os/thread/csysthread.h"
#include "essentials/cglobal.h"
#include "multicore/ctaskscheduler.h"
#include "numerics/cirange.h"

namespace NRadEngine {
void SComponentUpdateTask::Main() {
#ifdef LEQ_ANDROID
    LEQ_ZONE_FUNCTION(nullptr, MethodAddress(method, cs));
#endif
    cs->BeginTaskedUpdate(group, compsysaccess, isglobal);
    if (span < 2) {
        for (RAD_LONG i = CSysThread::AtomicIncrementVariable32(index); i < count; i = CSysThread::AtomicIncrementVariable32(index))
            (cs->*method)(i, i + 1);
    } else {
        for (RAD_LONG i = CSysThread::AtomicAddVariable32(index, span); i < count; i = CSysThread::AtomicAddVariable32(index, span))
            (cs->*method)(i, i + span <= count ? i + span : count);
    }
    cs->EndTaskedUpdate();
}
}

namespace NRadEngine {
CComponentSystemInit::CComponentSystemInit(CSymbol64 cat, CSymbol64 id) : CPresenceInit(cat, id), gamespace(0) {}
}

namespace NRadEngine {
__declspec(thread) CComponentSystem::STaskedUpdateContext CComponentSystem::taskedupdatecontext;
}

namespace NRadEngine {
CComponentSystemInit::~CComponentSystemInit() {}
}

namespace NRadEngine {
void CComponentSystem::SaveLoadWorldPosition(CGameSaveStream &stream, C3Vector &position)
{
    CncaGame *game = gamespace->GetST()->Game();
    C3Vector offset = game->WorldOffset();
    stream.Copy(position);
    stream.Copy(offset);
    if (stream.Loading())
        position += game->WorldOffset() - offset;
}
}

namespace NRadEngine {
void CComponentSystem::TaskedUpdate(void (CComponentSystem::*method)(unsigned int, unsigned int), unsigned int count, unsigned int span,
                                    const char *name)
{
    if (!count)
        return;

    taskedupdateidx = 0;

    SComponentUpdateTask task;
    task.cs = this;
    task.method = method;
    task.group = updategroup;
    task.isglobal = updateglobal;
    task.compsysaccess = compsysaccess;
    task.index = &taskedupdateidx;
    task.span = span;
    task.count = count;

    CGlobal<CTaskScheduler> scheduler(nullptr);
    unsigned __int64 numtasks = scheduler->UsedKernels();
    unsigned __int64 maxtasks = (count + span - 1) / span;
    if (numtasks > maxtasks)
        numtasks = maxtasks;

    for (unsigned __int64 i = 0; i < numtasks; ++i)
        scheduler->WriteTask(task, updategroup, nullptr, 0xffffffff, 0xffffffff, eTaskPriorityNormal, name, 0x800000ff);
}
}

namespace NRadEngine {
CComponentSystem::CComponentSystem(const CComponentSystemInit &init)
    : CPresence(init), saveversion(0), prevupdatingcs(nullptr), compsysaccess(nullptr), updategroup(nullptr), disabled(1)
{
    gamespace = init.gamespace->GetMT();
    mspace = init.gamespace->Allocator();
}
}

namespace NRadEngine {
CComponentSystem::~CComponentSystem() {}
}
namespace NRadEngine {
void (*CComponentSystem::GetDestroyDataFunction() const)(void *) { return DestroyDataStub; }
}
namespace NRadEngine {
void CComponentSystem::SetDataOpaque(const void *) {}
}
namespace NRadEngine {
void *CComponentSystem::CreateData() const { return nullptr; }
}

namespace NRadEngine {
void CComponentSystem::DestroyData(void *data) const { GetDestroyDataFunction()(data); }
}

namespace NRadEngine {
void *CComponentSystem::CloneData(void *data) const { return GetCloneDataFunction()(data); }
}

namespace NRadEngine {
void *(*CComponentSystem::GetCloneDataFunction() const)(void *) { return CloneDataStub; }
}
namespace NRadEngine {
int CComponentSystem::SaveLoadData(void *, ::NRadEngine::CGameSaveStream &) const { return 0; }
}
namespace NRadEngine {
unsigned int CComponentSystem::CopyComponentData(void *, ::NRadEngine::SActor, ::NRadEngine::SComponentID) const { return 0; }
}
namespace NRadEngine {
unsigned int CComponentSystem::RemoveActorData(void *, ::NRadEngine::SActor) const { return 0; }
}
namespace NRadEngine {
void CComponentSystem::FinalizeData(void *) const {}
}
namespace NRadEngine {
int CComponentSystem::Initialize() { return 0; }
}
namespace NRadEngine {
int CComponentSystem::Finalize() { return 0; }
}
namespace NRadEngine {
int CComponentSystem::RemoveReferences() { return 0; }
}

namespace NRadEngine {
int CComponentSystem::Shutdown() {
    gamespace = nullptr;
    return 0;
}
}
namespace NRadEngine {
void CComponentSystem::OnArchiveUnload(::NRadEngine::CArchiveResource &) {}
}
namespace NRadEngine {
void CComponentSystem::OnGamespaceUnload(::NRadEngine::CncaGameSpace *) {}
}
namespace NRadEngine {
void CComponentSystem::OnGamespaceDisabled(::NRadEngine::CncaGameSpace *) {}
}
namespace NRadEngine {
void CComponentSystem::OnGamespaceEnabled(::NRadEngine::CncaGameSpace *) {}
}

namespace NRadEngine {
int CComponentSystem::SaveLoad(CGameSaveStream &s) {
    if (s.Loading())
        ResetActorGenerations();
    SaveLoadEnabledComponents(s);
    RAD_RETURN_ON_ERROR(SaveLoadInternal(s));
    return 0;
}
}

namespace NRadEngine {
int CComponentSystem::PrepareForLoad() { return 0; }
}

namespace NRadEngine {
int CComponentSystem::FinalizeLoad() { return 0; }
}
namespace NRadEngine {
void CComponentSystem::RestoreCheckpoint(::NRadEngine::CSymbol64) {}
}
namespace NRadEngine {
SCompactPoolHandle CComponentSystem::Component(SComponentID) const { return SCompactPoolHandle(); }
}
namespace NRadEngine {
SCompactPoolHandle CComponentSystem::Component(SActor actor, CSymbol64 name) const { return Component(SComponentID(actor, name)); }
}
namespace NRadEngine {
SCompactPoolHandle CComponentSystem::AnyComponent(SActor) const { return SCompactPoolHandle(); }
}
namespace NRadEngine {
SCompactPoolHandle CComponentSystem::AnyEnabledComponent(SActor) const { return SCompactPoolHandle(); }
}
namespace NRadEngine {
unsigned int CComponentSystem::IsComponentValid(SCompactPoolHandle) const { return 1; }
}

namespace NRadEngine {
SComponentGUID CComponentSystem::ComponentGUID(SCompactPoolHandle) const
{
    return SComponentGUID();
}
}
namespace NRadEngine {
unsigned int CComponentSystem::Enabled(SCompactPoolHandle) const { return 1; }
}

namespace NRadEngine {
unsigned int CComponentSystem::Enabled(SCompactPoolHandle, EComponentEnableCategory) const { return 1; }
}

namespace NRadEngine {
void CComponentSystem::Enable() {
    if (disabled) {
        disabled = 0;
        OnEnabledBeforeComponents();
        OnEnabledAfterComponents();
    }
}
}

namespace NRadEngine {
void CComponentSystem::Disable() {
    if (!disabled) {
        disabled = 1;
        OnDisabledBeforeComponents();
        OnDisabledAfterComponents();
    }
}
}

namespace NRadEngine {
unsigned int CComponentSystem::SystemEnabled() const { return disabled == 0; }
}
namespace NRadEngine {
void CComponentSystem::EnableComponent(::NRadEngine::SCompactPoolHandle, ::NRadEngine::EComponentEnableCategory) {}
}
namespace NRadEngine {
void CComponentSystem::DisableComponent(::NRadEngine::SCompactPoolHandle, ::NRadEngine::EComponentEnableCategory) {}
}
namespace NRadEngine {
void CComponentSystem::AllocatePooledComponents(::NRadEngine::SActor) {}
}
namespace NRadEngine {
void CComponentSystem::FreePooledComponents(::NRadEngine::SActor) {}
}

namespace NRadEngine {
unsigned int CComponentSystem::FirstActorComponent(SActor, SComponentID &compid) const {
    compid.actor.idx = 0xffff;
    compid.componentname = kEmptySymbol;
    return 0;
}
}

namespace NRadEngine {
unsigned int CComponentSystem::NextActorComponent(SComponentID &compid) const {
    compid.actor.idx = 0xffff;
    compid.componentname = kEmptySymbol;
    return 0;
}
}
namespace NRadEngine {
void CComponentSystem::Translate(const ::NRadEngine::C3Vector &) {}
}

namespace NRadEngine {
void CComponentSystem::Teleport(::NRadEngine::SCompactPoolHandle, const ::NRadEngine::CTransfQ &) {}
}

namespace NRadEngine {
void CComponentSystem::BeginUpdate(TTaskGroup *group_, const CSymbol64 *compsysaccess_, unsigned int isglobal) {
    prevupdatingcs = updatingcs;
    updatingcs = this;
    updateglobal = isglobal;
    SetUpdateGroup(group_);
    SetComponentSystemAccess(compsysaccess_);
}
}

namespace NRadEngine {
void CComponentSystem::EndUpdate() {
    updatingcs = prevupdatingcs;
    prevupdatingcs = 0;
    updateglobal = 0;
    SetUpdateGroup(0);
    SetComponentSystemAccess(0);
}
}

namespace NRadEngine {
inline void CComponentSystem::BeginTaskedUpdate(TTaskGroup *group, const CSymbol64 *access, unsigned int isglobal) {
    RAD_ASSERT(!taskedupdatecontext.runningtaskedupdate);
    taskedupdatecontext.runningtaskedupdate = 1;
    taskedupdatecontext.prevupdatingcs = updatingcs;
    updatingcs = this;
    taskedupdatecontext.updateglobal = isglobal;
    taskedupdatecontext.updategroup = group;
    taskedupdatecontext.compsysaccess = access;
}
}

namespace NRadEngine {
inline void CComponentSystem::EndTaskedUpdate() {
    RAD_ASSERT(taskedupdatecontext.runningtaskedupdate && updatingcs == this);
    taskedupdatecontext.runningtaskedupdate = 0;
    updatingcs = taskedupdatecontext.prevupdatingcs;
    taskedupdatecontext.prevupdatingcs = 0;
    taskedupdatecontext.updateglobal = 0;
    taskedupdatecontext.updategroup = 0;
    taskedupdatecontext.compsysaccess = 0;
}
}

namespace NRadEngine {
__declspec(thread) const CComponentSystem *CComponentSystem::updatingcs;
}
