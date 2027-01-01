#include "engine/libs/components/cactordataresource.h"
#include "engine/libs/components/ccomponentspaceresource.h"
#ifdef LEQ_ANDROID
#include "leq_platform.h"
#endif
#include "engine/libs/properties/cpropertylist.h"
#include "io/cmemblockstream.h"
#include "engine/libs/game/cncagamespace.h"
#include "components/ccomponentspaceresource.h"
#include "physics/cphsystem.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "essentials/ccomputesizestream.h"
#include "gs/cglight.h"
#include "gs/cglightinstance.h"
#include "gs/cgscenesetsdata.h"
#include "nodes/cmodel.h"
#include "numerics/cobb.h"
#include "numerics/csphere.h"
#include "physics/cphbody.h"
#include "runtime/data/sshapelist.h"

#include "game/cncagamespace.h"
#include "components/ccomponentsystem.h"
#include "essentials/csymbol64.h"
#include "error/cerrmsg.h"
#include "events/ceventdb_impl.h"
#include "nodes/cphysicsfeature.h"
#include "game/resource/cradsourceresource.h"
#include "game/data/sradsourcedata.h"
#include "game/data/sgameleveldata.h"
#include "io/cmemstream.h"
#include "nodes/clevel.h"
#include "nodes/cphysicsnode.h"
#include "physics/cphzone.h"
#include "multicore/ctaskkernel.h"
#include "multicore/ctaskscheduler.h"
#include "threading/clockfreequeue.h"
#include "threading/cthreaddata.h"
#include "containers/cstackallocator.h"
#include "containers/csimplepool.h"
#include "containers/csimpletable.h"
#include "components/ccomponentsystempriorities.h"
#include "components/sactordata.h"
#include "components/scomponentid.h"
#include "essentials/callocatorselect.h"
#include "containers/radixsort.h"
#include "threading/cfiber.h"
#include "game/resource/cgamelevelresource.h"
#include "audio/csoundplayer.h"
#include "archive/carchiveloader.h"
#include "scene/cparticleeffectmanager.h"
#include "events/cevent.h"
#include "error/errormacros.h"
#include "engine/libs/threading/cfiber.h"
#include "script/cscriptinstance.h"
#include "profile/ctimer.h"
#include "game/cgamesavestream.h"
#include "game/cgamesavestreaminspector.h"
#include "game/cgamespaceselect.h"
#include "game/clevelloadset.h"
#include "game/cncagame.h"
#include "nodes/cgpuparticlesystemnode.h"
#include "presence/cpresencefactory.h"
#include "threading/cthreadselect.h"
#include "engine/cengine.h"
#include "gs/cgscene.h"
#include "gs/data/cgfullscreeneffectsettings.h"
#include "numerics/ccolor3f.h"
#include "engine/libs/components/ccomponentresourceloadcallbacks.h"
#include "engine/libs/components/scomponentspacedata.h"
#include "engine/libs/components/cactordataresource.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/gs/cgsceneresource.h"
#include "engine/libs/simulation/cbvhtree.h"
#include "engine/libs/os/thread/csysthread.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/csimplefullbodycs.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/physics/cphregionevent.h"
#include "engine/libs/physics/phevents.h"

namespace NRadEngine {
static void UpdateComponentSystem(CTaskKernel &kernel, const STask &task) {
    CncaGameSpace::SComponentSystemUpdate &update = *static_cast<CncaGameSpace::SComponentSystemUpdate *>(task.mem);
#ifdef LEQ_ANDROID
    LEQ_ZONE_FUNCTION(nullptr, MethodAddress(update.method, update.compsys));
#endif
    CGameSpaceSelect as_(update.compsys->GameSpaceMT());
    update.compsys->BeginUpdate(update.taskgroup, update.compsysaccess, update.isglobal);
    (update.compsys->*update.method)();
    update.compsys->EndUpdate();
}
}

namespace NRadEngine {
void CncaGameSpace::InitializeCsTypesTable() {
    unsigned __int64 numcstypes = compsysmap.Used();
    for (unsigned __int64 i = 0, iused = compsysmap.Used(); i < iused; ++i) {
        CComponentSystem *&compsys = compsysmap.GetValue(i);
        CSymbol64 cat;
        CSymbol64 id;
        unsigned __int64 depth = 0;
        compsys->ParentInfo(cat, id, depth++);
        while (id != CComponentSystem::Identity_()) {
            ++numcstypes;
            compsys->ParentInfo(cat, id, depth++);
        }
    }
    CThreadData<CStackAllocator, 0> stkalloc;
    CMapXT<CSymbol64, CTable<CComponentSystem *> > tmpcompsysbytype(CMemParmsT<unsigned __int64>(numcstypes, 0, stkalloc));
    for (unsigned __int64 i = 0, iused = compsysmap.Used(); i < iused; ++i) {
        CComponentSystem *&compsys = compsysmap.GetValue(i);
        CSymbol64 id = compsys->Identity();
        unsigned __int64 selfidx;
        if (!tmpcompsysbytype.FindKey(id, selfidx)) {
            tmpcompsysbytype.AddKeyAtIndex(id, selfidx);
            tmpcompsysbytype.GetValue(selfidx).Setup(CMemParmsT<unsigned __int64>(numcstypes--, 0, stkalloc));
        }
        CTable<CComponentSystem *> &selftypes = tmpcompsysbytype.GetValue(selfidx);
        selftypes.Insert(0, compsys, 1);
        unsigned __int64 depth = 0;
        CSymbol64 cat;
        compsys->ParentInfo(cat, id, depth++);
        while (id != CComponentSystem::Identity_()) {
            unsigned __int64 idx;
            if (!tmpcompsysbytype.FindKey(id, idx)) {
                tmpcompsysbytype.AddKeyAtIndex(id, idx);
                tmpcompsysbytype.GetValue(idx).Setup(CMemParmsT<unsigned __int64>(numcstypes--, 0, stkalloc));
            }
            CTable<CComponentSystem *> &types = tmpcompsysbytype.GetValue(idx);
            types.Grow(compsys);
            compsys->ParentInfo(cat, id, depth++);
        }
    }
    compsysbytype.Setup(CMemParmsT<unsigned __int64>(tmpcompsysbytype.Used(), 0, allocator), 0);
    compsysbytype.GrowAll();
    for (unsigned __int64 i = 0, iused = tmpcompsysbytype.Used(); i < iused; ++i) {
        compsysbytype[i].identifier = tmpcompsysbytype[i].identifier;
        CTable<CComponentSystem *> &src = tmpcompsysbytype[i].Value();
        CTable<CComponentSystem *> &dst = compsysbytype[i].Value();
        dst.Setup(CMemParmsT<unsigned __int64>(src.Used(), 0, allocator));
        dst.GrowAll();
        CMemory::Copy(dst.Get(), src.Get(), src.UsedSize());
    }
}
}

namespace NRadEngine {

void CncaGameSpace::AddUpdateTask(SComponentSystemUpdate &update) {
    CTaskScheduler &scheduler = CThreadData<CTaskKernel, 0>::Instance_().Scheduler();
    update.taskgroup = game->AddUpdateTaskGroup(update.endpriority);
    scheduler.AddTask(UpdateComponentSystem, &update, sizeof(update), update.taskgroup, 0, (unsigned int)-1, (unsigned int)-1, eTaskPriorityNormal,
                      "Unknown Task", 0x80ff0000);
}
}

namespace NRadEngine {
int CncaGameSpace::SaveLoad(CGameSaveStream &stream) {
    CGameSaveStreamInspector inspector(stream);
    CTransfQS leveltolocal = level->ToLocal();
    stream.Copy(leveltolocal);
    CGlobal<CEngine> engine(0);
    CPhZone *zone = engine->RootNode3D()->Zone().ResolveZone();
    C3Vector contentstranslation = zone->ContentsTranslation();
    stream.Copy(contentstranslation);
    if (stream.Loading()) {
        const C3Vector localdelta = level->ToLocal().T() - leveltolocal.T();
        const C3Vector contentsdelta = zone->ContentsTranslation() - contentstranslation;
        level->Translate(contentsdelta - localdelta);
        cachedleveltoworld = CNode3D::ComputeLocalToWorldTransfQ(level);
        cachedworldtolevel = cachedleveltoworld.Inverse();
    }
    stream.Copy(activecheckpoint);
    unsigned short numactors = actordata != 0 ? actordata->ActorCount() : 0;
    stream.Copy(numactors);
    for (unsigned short iactor = 0; iactor < numactors; ++iactor) {
        unsigned short actorid = 0xffff;
        CSymbol64 nodeid = kEmptySymbol;
        unsigned short numpooled = 0xffff;
        if (stream.Saving()) {
            actorid = iactor;
            nodeid = actordata->nodeids[iactor];
            numpooled = actordata->numpooled[iactor];
            if (numpooled == 0xffff)
                numpooled = 0;
        }
        stream.Copy(nodeid);
        stream.Copy(numpooled);
        if (stream.Loading())
            actorid = actordata->ActorID(nodeid);
        if (numpooled == 0) {
            unsigned int disabled;
            if (stream.Saving())
                disabled = actordisabled.True(actorid);
            stream.Copy(disabled);
            if (stream.Loading() && actorid != 0xffff)
                actordisabled.SetTo(actorid, disabled);
        } else {
            CSimplePool<unsigned short, unsigned short> temppool;
            CBitMap tempdisabled;
            CSimplePool<unsigned short, unsigned short> *pool;
            CBitMap *disabled;
            if (stream.Saving()) {
                pool = &actorpools[iactor];
                disabled = &pooldisabled[iactor];
            } else if (actorid != 0xffff) {
                pool = &actorpools[actorid];
                disabled = &pooldisabled[actorid];
            } else {
                temppool.Initialize(numpooled, CThreadData<CStackAllocator, 0>::Instance());
                pool = &temppool;
                tempdisabled.Setup(CThreadData<CStackAllocator, 0>::Instance(), numpooled);
                disabled = &tempdisabled;
            }
            RAD_RETURN_ON_ERROR(Inspect(inspector, *pool, SInspectName<CSymbol64>::Get("*pool", RAD_SYM("*pool"))));
            RAD_RETURN_ON_ERROR(Inspect(inspector, *disabled, SInspectName<CSymbol64>::Get("*disabled", RAD_SYM("*disabled"))));
            if (stream.Loading() && actorid != 0xffff)
                CMemory::Fill(&(*pool)[0], 0, pool->Max() * sizeof(unsigned short));
        }
    }
    const unsigned int numcompsys = uint32_(compsysmap.Used());
    unsigned int numsaved = uint32_(compsysmap.Used());
    stream.Copy(numsaved);
    if (numsaved > 0) {
        const CComponentSystemPriorities &saveloadpriorities = game->ComponentSystemSaveLoadPriorities();
        CMemParmsT<unsigned __int64> memparms(numcompsys, 0, CThreadData<CStackAllocator, 0>::Instance());
        CSimpleTable<unsigned int> priorities(memparms);
        CSimpleTable<unsigned int> indices(memparms);
        CSimpleTable<unsigned int> sortedindices(memparms);
        priorities.SetUsed(numcompsys);
        indices.SetUsed(numcompsys);
        sortedindices.SetUsed(numcompsys);
        for (unsigned int isystem = 0; isystem < numcompsys; ++isystem) {
            const unsigned int priority = saveloadpriorities.Priority(compsysmap[isystem].value->Identity());
            priorities[isystem] = priority;
            indices[isystem] = isystem;
        }
        RadixSortIndices(priorities.data, indices.data, sortedindices.data, numcompsys, 0);
        for (unsigned int isaved = 0, count = numsaved; isaved < count; ++isaved) {
            CSymbol64 systemname = kEmptySymbol;
            if (stream.Saving()) {
                const unsigned int isystem = sortedindices[isaved];
                systemname = compsysmap.GetKeyID(isystem);
            }
            stream.Copy(systemname);
            CComponentSystem *compsys = FindComponentSystem(systemname);
            if (compsys == 0)
                return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/game/cncagamespace.cpp", 417, RAD_SYM("RAD:SAVE ERROR"), "Couldn't find component system '%s' to load.", systemname.String()));
            stream.BeginBlock(systemname, compsys->SaveVersion());
            stream.SetError(compsys->SaveLoad(stream));
            stream.EndBlock(systemname);
            if (stream.Error())
                return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/game/cncagamespace.cpp", 428, RAD_SYM("RAD:SAVE ERROR"), "error during save/load of %s", systemname.String()));
        }
    }
    RAD_RETURN_ON_ERROR(SaveLoadModel(stream));
    if (stream.Loading() && !game->QuickSave()) {
        const CSymbol64 checkpoint = game->ActiveCheckpoint();
        numsaved = uint32_(compsysmap.Used());
        for (unsigned int isystem = 0; isystem < numsaved; ++isystem) {
            CComponentSystem *compsys = compsysmap.GetValue(isystem);
            compsys->RestoreCheckpoint(checkpoint);
        }
    }
    if (stream.Loading()) {
        const unsigned __int64 numgamespaces = game->NumLoadedGameSpaces();
        for (unsigned __int64 igs = 0; igs < numgamespaces; ++igs) {
            CncaGameSpace *gs = game->LoadedGameSpace(igs);
            if (gs != 0)
                gs->FinalizeSaveLoad();
        }
    }
    return 0;
}
}

namespace NRadEngine {
int CncaGameSpace::SaveLoadModel(CGameSaveStream &s) {
    if (!level || !level->Model())
        return 0;
    CModel *model = level->Model();
    CGScene &scene = model->Scene();
    s.Copy(model->ToLocal());
    s.Copy(scene.SceneSets().ActiveMasks());
    if (s.Loading() && Enabled())
        SetVisible(1);
    unsigned __int64 numlights = scene.NumLights();
    s.Copy(numlights);
    for (unsigned __int64 i = 0; i < numlights; ++i) {
        CSymbol64 name;
        unsigned char enabled;
        float attenmethod;
        C3Vector color(0.0f);
        CGLight *light;
        if (s.Saving()) {
            light = &scene.Light(i);
            name = light->Name();
            enabled = light->Enabled() ? 1 : 0;
            attenmethod = light->LightParams().attenmethod;
            color = light->LightParams().primarycolor;
        }
        s.Copy(name);
        s.Copy(enabled);
        s.Copy(attenmethod);
        s.Copy(color);
        if (s.Loading()) {
            light = scene.Light(name);
            if (light) {
                light->SetEnabled(enabled);
                light->LightParams().attenmethod = attenmethod;
                light->LightParams().primarycolor = color;
            }
            CGLightInstance *lightinst = scene.LightInstance(name);
            if (lightinst)
                lightinst->SetPrimaryColor(color);
        }
    }
    return 0;
}
}

namespace NRadEngine {
void CncaGameSpace::FinalizeSaveLoad() {
    for (unsigned __int64 isystem = 0, numcompsys = compsysmap.Used(); isystem < numcompsys; ++isystem) {
        CComponentSystem *&compsys = compsysmap.GetValue(isystem);
        if (compsys)
            OutputError(compsys->FinalizeLoad(), NWriteLog::eError);
    }
}
}

namespace NRadEngine {
void CncaGameSpace::ReportArchiveUnload(CArchiveResource &archive) {
    for (unsigned __int64 igs = 0; igs < game->NumLoadedGameSpaces(); ++igs) {
        CncaGameSpace *gs = game->LoadedGameSpace(igs);
        gs->OnArchiveUnload(archive);
    }
    CTable<CArchiveResource *> &parents = archive.Archive().Parents();
    for (unsigned __int64 i = 0, numparents = parents.Used(); i < numparents; ++i) {
        CArchiveResource *parent = parents[i];
        if (parent == 0)
            continue;
        const __int64 refs = parent->AddReference();
        parent->RemoveReference();
        if (refs == 1)
            ReportArchiveUnload(*parent);
    }
}
}

namespace NRadEngine {
void CncaGameSpace::OnArchiveUnload(CArchiveResource &archive)
{
    for (unsigned __int64 isystem = 0, nsystems = compsysmap.Used(); isystem < nsystems; ++isystem) {
        compsysmap.GetValue(isystem)->OnArchiveUnload(archive);
        CFiber::Suspend(0);
    }
}
}

namespace NRadEngine {
void CncaGameSpace::ReportGamespaceUnload() {
    for (unsigned __int64 igs = 0; igs < game->NumLoadedGameSpaces(); ++igs) {
        CncaGameSpace *gs = game->LoadedGameSpace(igs);
        for (unsigned __int64 isystem = 0, nsystems = gs->compsysmap.Used(); isystem < nsystems; ++isystem) {
            CComponentSystem *cs = gs->compsysmap.GetValue(isystem);
            cs->OnGamespaceUnload(this);
        }
    }
}
}

namespace NRadEngine {
void CncaGameSpace::ReportGamespaceEnabled() {
    for (unsigned __int64 igs = 0; igs < game->NumLoadedGameSpaces(); ++igs) {
        CncaGameSpace *gs = game->LoadedGameSpace(igs);
        for (unsigned __int64 isystem = 0, nsystems = gs->compsysmap.Used(); isystem < nsystems; ++isystem) {
            CComponentSystem *cs = gs->compsysmap.GetValue(isystem);
            cs->OnGamespaceEnabled(this);
        }
    }
}
}

namespace NRadEngine {
void CncaGameSpace::ReportGamespaceDisabled() {
    for (unsigned __int64 igs = 0; igs < game->NumLoadedGameSpaces(); ++igs) {
        CncaGameSpace *gs = game->LoadedGameSpace(igs);
        for (unsigned __int64 isystem = 0, nsystems = gs->compsysmap.Used(); isystem < nsystems; ++isystem) {
            CComponentSystem *cs = gs->compsysmap.GetValue(isystem);
            cs->OnGamespaceDisabled(this);
        }
    }
}
}

namespace NRadEngine {
void CncaGameSpace::SetAsLoader(CLevelLoadSet &levels) const {
    unsigned int found = 0;
    for (unsigned __int64 i = 0; i < levels.Used(); ++i) {
        found = found || levels[i].levelname == levelname;
        levels[i].loaderlevelname = levelname;
    }
    if (!found)
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Level '%s' is attempting to unload itself", levelname.String()); } while (0);
}
}
namespace NRadEngine {
extern const unsigned __int64 kEnableTransferableActors;
}
namespace NRadEngine {
unsigned int CncaGameSpace::VolumeCB(const SPhRegionEventRecord &record) {
    if (!kEnableTransferableActors)
        return 0;
    CPhRegionEvent *evt = record.region.ResolveRegionEvent();
    CPhBody *body = record.body.ResolveBody();
    if (!evt || !body)
        return 0;
    SActorGUID actor = CPhysicsCS::ActorFromBody(body);
    if (!actor.Valid())
        actor = CSimpleFullBodyCS::ActorFromBody(body);
    if (!actor.Valid())
        return 0;
    CncaGameSpace *gs = (CncaGameSpace *)evt->Context();
    CncaGame *game = gs->Game();
    if (record.type == 0)
        game->TransferActorInside(actor, gs->LevelName());
    else if (record.type == 1)
        game->TransferActorOutside(actor, gs->LevelName());
    CncaGameSpace *actorgs = game->GameSpace(actor.gamespace);
    const SActorData::SResource &actordata = *(const SActorData::SResource *)actorgs->actordata;
    unsigned __int64 prefabidx;
    if (actordata.prefablookup.FindKey(actordata.prefabids[actor.actor.idx], prefabidx)) {
        const CTableXT<unsigned short> &prefabactoridxs = actordata.prefablookup.GetValue(prefabidx);
        SActorGUID prefabactor = actor;
        for (unsigned __int64 i = 0; i < prefabactoridxs.Used(); ++i) {
            prefabactor.actor.idx = prefabactoridxs[i];
            CComponentHandle<CPhysicsCS> prefabphys(actorgs->GetMT(), prefabactor, kEmptySymbol);
            if (actorgs->ActorTransferable(prefabactor.actor) && !prefabphys.Valid() && actorgs->IsSubActor(prefabactor.actor, actor.actor)) {
                if (record.type == 0)
                    game->TransferActorInside(prefabactor, gs->LevelName());
                else if (record.type == 1)
                    game->TransferActorOutside(prefabactor, gs->LevelName());
            }
        }
    }
    return 0;
}
}
namespace NRadEngine {
unsigned int CncaGameSpace::PortalEnterCB(const SPhRegionEventRecord &record) {
    if (!kEnableTransferableActors)
        return 0;
    if (record.type != 0)
        return 0;
    CPhRegionEvent *evt = record.region.ResolveRegionEvent();
    CPhBody *body = record.body.ResolveBody();
    if (!evt || !body)
        return 0;
    SActorGUID actor = CPhysicsCS::ActorFromBody(body);
    if (!actor.Valid())
        actor = CSimpleFullBodyCS::ActorFromBody(body);
    if (!actor.Valid())
        return 0;
    CncaGameSpace *gs = (CncaGameSpace *)evt->Context();
    CncaGame *game = gs->Game();
    game->TransferActorEnterPortal(actor, gs->LevelName());
    CncaGameSpace *actorgs = game->GameSpace(actor.gamespace);
    const SActorData::SResource &actordata = *(const SActorData::SResource *)actorgs->actordata;
    unsigned __int64 prefabidx;
    if (actordata.prefablookup.FindKey(actordata.prefabids[actor.actor.idx], prefabidx)) {
        const CTableXT<unsigned short> &prefabactoridxs = actordata.prefablookup.GetValue(prefabidx);
        SActorGUID prefabactor = actor;
        for (unsigned __int64 i = 0; i < prefabactoridxs.Used(); ++i) {
            prefabactor.actor.idx = prefabactoridxs[i];
            CComponentHandle<CPhysicsCS> prefabphys(actorgs->GetMT(), prefabactor, kEmptySymbol);
            if (actorgs->ActorTransferable(prefabactor.actor) && !prefabphys.Valid() && actorgs->IsSubActor(prefabactor.actor, actor.actor))
                game->TransferActorEnterPortal(prefabactor, gs->LevelName());
        }
    }
    return 0;
}
}
namespace NRadEngine {
unsigned int CncaGameSpace::PortalExitCB(const SPhRegionEventRecord &record) {
    if (!kEnableTransferableActors)
        return 0;
    if (record.type != 0)
        return 0;
    CPhRegionEvent *evt = record.region.ResolveRegionEvent();
    CPhBody *body = record.body.ResolveBody();
    if (!evt || !body)
        return 0;
    SActorGUID actor = CPhysicsCS::ActorFromBody(body);
    if (!actor.Valid())
        actor = CSimpleFullBodyCS::ActorFromBody(body);
    if (!actor.Valid())
        return 0;
    CncaGameSpace *gs = (CncaGameSpace *)evt->Context();
    CncaGame *game = gs->Game();
    game->TransferActorExitPortal(actor, gs->LevelName());
    CncaGameSpace *actorgs = game->GameSpace(actor.gamespace);
    const SActorData::SResource &actordata = *(const SActorData::SResource *)actorgs->actordata;
    unsigned __int64 prefabidx;
    if (actordata.prefablookup.FindKey(actordata.prefabids[actor.actor.idx], prefabidx)) {
        const CTableXT<unsigned short> &prefabactoridxs = actordata.prefablookup.GetValue(prefabidx);
        SActorGUID prefabactor = actor;
        for (unsigned __int64 i = 0; i < prefabactoridxs.Used(); ++i) {
            prefabactor.actor.idx = prefabactoridxs[i];
            CComponentHandle<CPhysicsCS> prefabphys(actorgs->GetMT(), prefabactor, kEmptySymbol);
            if (actorgs->ActorTransferable(prefabactor.actor) && !prefabphys.Valid() && actorgs->IsSubActor(prefabactor.actor, actor.actor))
                game->TransferActorExitPortal(prefabactor, gs->LevelName());
        }
    }
    return 0;
}
}
namespace NRadEngine {
CncaGameSpace *CncaGameSpace::GetST() { return this; }
}

namespace NRadEngine {
CncaGameMT *CncaGameSpace::GameMT() const { return game->GetMT(); }
}

namespace NRadEngine {
CncaGameSpace::CncaGameSpace() : clock(0), eventdb(CMemParmsT<unsigned __int64>(16, 0)), flags((__int64)0), invisiblecount(0) {
    allocator = 0;
    game = 0;
    parent = 0;
    levelname = kEmptySymbol;
    level = 0;
    levelarchive = 0;
    levelinstance = 0;
    archiveloaded = 0;
    activecheckpoint = kEmptySymbol;
    nextactivecheckpoint = kEmptySymbol;
    actordata = 0;
    levelvolume = 0.0f;
    volumecb = (unsigned __int64)-1;
    portalentercb = (unsigned __int64)-1;
    portalexitcb = (unsigned __int64)-1;
    firstupdatebeforeidx = (unsigned __int64)-1;
    firstupdateidx = (unsigned __int64)-1;
    firstupdateafteridx = (unsigned __int64)-1;
    firstupdaterenderidx = (unsigned __int64)-1;
    flags = 0;
    flags.Set(1);
}
}

namespace NRadEngine {
CncaGameSpace::~CncaGameSpace() {}
}

namespace NRadEngine {
void CncaGameSpace::Initialize(CAllocator *a, CncaGame *g) {
    allocator = a;
    game = g;
    parent = 0;
    CAllocatorSelect as_(allocator);
    children.Setup(CMemParmsT<unsigned __int64>(32, 0, allocator));
    initmethods.Setup(CMemParmsT<unsigned __int64>(64, 0, allocator));
    initpriorities.Setup(CMemParmsT<unsigned __int64>(64, 0, allocator));
    updates.Setup(CMemParmsT<unsigned __int64>(64, 0, allocator));
    for (unsigned __int64 i = 0; i < 2; ++i) {
        if (i != eExclusiveUpdatePriorityLevelLoad)
            exclusiveupdatequeues[i].Initialize(16);
        else
            exclusiveupdatequeues[i].Initialize(2);
    }
    physeffects.Setup(CMemParmsT<unsigned __int64>(64, 0, CMemoryContext::CurrentPtr()), 0);
    methodqueue.Initialize(960, 0x10000, *allocator);
}
}

namespace NRadEngine {
void CncaGameSpace::Shutdown() {
    flags.Set(8);
    methodqueue.InvokeMethods();
    OutputError(UnloadLevel(), NWriteLog::eError);
    LinkToParent(0);
    for (unsigned __int64 i = 0, numchildren = children.Used(); i < numchildren; ++i)
        children[i]->LinkToParent(0);
    children.RemoveAll();
    for (unsigned __int64 i = 0; i < 2; ++i)
        exclusiveupdatequeues[i].Shutdown();
    methodqueue.Shutdown();
}
}

namespace NRadEngine {
void CncaGameSpace::LinkToParent(CncaGameSpace *parent_) {
    if (parent) {
        for (unsigned __int64 i = 0, numchildren = parent->children.Used(); i < numchildren; ++i) {
            if (parent->children[i] == this) {
                parent->children.Remove(i, 1);
                break;
            }
        }
    }
    parent = parent_;
    if (parent)
        parent->children.Grow(this);
}
}

namespace NRadEngine {
int CncaGameSpace::LoadLevel(CSymbol64 name, CLevelLoadOptions &options) {
#ifdef LEQ_ANDROID
    LEQ_ZONE("CncaGameSpace::LoadLevel");
#endif
    RAD_CHECK_RETURN(UnloadLevel());
    flags.Set(0x101);
    flags.Clear(0x23c);
    CFiber::Suspend(0);
    CProfileTimer timer;
    timer.Save();
    levelname = name;
#ifdef LEQ_ANDROID
    struct SLoads { SLoads() { ++::NLeq::gLevelsLoading; } ~SLoads() { --::NLeq::gLevelsLoading; } } loads;
#endif
    if (kOutputLevelLoadsToConsole) {
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[LEVELLOAD] Loading level '%s'", levelname.String());
        } while (0);
    }
    CGlobal<CEngine> engine(0);
    CAllocatorSelect allocsel_(allocator);
    CArchiveLoader *archiveloader = game->ArchiveLoader();
    RAD_CHECK_RETURN(archiveloader->LoadArchiveAsync(name, &CMemoryContext::System()));
    CFiber::Suspend(0);
    while (!levelarchive) {
        RAD_CHECK_RETURN(archiveloader->AsyncLoadComplete(name, &levelarchive));
        CFiber::Suspend(1);
    }
    CGameSpaceSelect as_(this);
    levelinstance = new (allocator->Alloc(sizeof(CGameLevelInstance))) CGameLevelInstance();
    RAD_CHECK_RETURN(levelinstance->LoadAndInit(name, 0));
    CFiber::Suspend(0);
    const SGameLevelData &leveldata = levelinstance->Resource()->Data();
    const CSymbol64 primarycheckpoint = leveldata.primarycheckpoint;
    if (game->ActiveCheckpoint() == kEmptySymbol && primarycheckpoint != kEmptySymbol)
        game->SetActiveCheckpoint(levelname, primarycheckpoint);
    const CSymbol64 parentname = levelinstance->Resource()->Data().parent;
    if (!parent && parentname != kEmptySymbol) {
        CncaGameSpace *parentgs = game->GameSpace(parentname);
        if (!parentgs) {
            SLevelLoad parentload(parentname, 0, C3Vector::realmax);
            parentgs = game->CreateGameSpace(parentload, 1, -1.0f);
        }
        LinkToParent(parentgs);
    }
    while (parent && parent->Initializing())
        CFiber::Suspend(0);
    if (parent) {
        if (game->ShuttingDown())
            parent->MethodQueue().SetInvokeImmediate();
        if (!options.OffsetModel())
            options.SetOffsetModel(parent->Level()->Model());
    }
    level = RAD_NEW_IN_(*allocator, CLevel)(CLevel::DefaultInit());
    level->LinkToParent(engine->RootNode3D());
    SetVisible(0);
    level->SetActive(0);
    level->SetT(options.Transform().T());
    if (options.Transform().T() != C3Vector::zero && kOutputLevelLoadsToConsole) {
        const C3Vector &translation = options.Transform().T();
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[LEVELLOAD] Level '%s' loading in at (%.3f, %.3f, %.3f)", levelname.String(), translation.x, translation.y, translation.z);
        } while (0);
    }
    options.SetLevel(level);
    options.SetPhysicsContext(level);
    options.SetUseOffsetModelOrigin(1);
    while (!level->Loaded()) {
        RAD_CHECK_RETURN(level->LoadHeartbeat(name, options));
        CFiber::Suspend(0);
    }
    cachedleveltoworld = CNode3D::ComputeLocalToWorldTransfQ(level);
    cachedworldtolevel = cachedleveltoworld.Inverse();
    if (level->Model()->Physics())
        RAD_CHECK_RETURN(level->Model()->Physics()->Deactivate(0));
    CSoundPlayer::CreateSoundStructures(level);
    CFiber::Suspend(0);
    levelvolume = CalculateShapeVolume(leveldata.volumes);
    CreateTransferableActorEvent<&CncaGameSpace::VolumeCB>(leveldata.volumes, volumeevt, volumecb);
    CreateTransferableActorEvent<&CncaGameSpace::PortalEnterCB>(leveldata.enterportals, portalenterevt, portalentercb);
    CreateTransferableActorEvent<&CncaGameSpace::PortalExitCB>(leveldata.exitportals, portalexitevt, portalexitcb);
    CFiber::Suspend(0);
    const CComponentSpaceInstance &componentspace = levelinstance->ComponentSpace();
    if (componentspace.Loaded()) {
        RAD_CHECK_RETURN(CreateComponentSystems(componentspace.Resource()->Data()));
    } else {
        game->InitializeGameSpace(this);
        CFiber::Suspend(0);
        CFiber::SetSync();
    }
    flags.Clear(1);
    if (kOutputLevelLoadsToConsole) {
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[LEVELLOAD] Finished loading level '%s' in %llu ms", levelname.String(), timer.DeltaAsMilliSeconds());
        } while (0);
    }
    return 0;
}
}

namespace NRadEngine {
int CncaGameSpace::ValidateComponentSystemUpdates() { return 0; }
int CncaGameSpace::LoadDynamicLevel(CSymbol64 loadlevelname, const CTable<const SNodeGraph *> *nodegraphs_, const SActorData::SResource &actordata_,
                                    const CTable<CSymbol64> &cs, const CTable<void *> &csdata, CArchiveResource *archive) {
    RAD_RETURN_ON_ERROR(UnloadLevel());
    flags.Set(0xd01);
    flags.Clear(0x23c);
    CFiber::Suspend(0);
    CProfileTimer loadtimer;
    loadtimer.Save();
    levelname = loadlevelname;
    if (kOutputLevelLoadsToConsole) {
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[LEVELLOAD] Loading dynamic level '%s'", levelname.String());
        } while (0);
    }
    CGlobal<CEngine> engine(0);
    CAllocatorSelect allocsel_(allocator);
    levelarchive = archive;
    levelinstance = 0;
    CGameSpaceSelect as_(this);
    nodegraphs.RemoveAll();
    if (nodegraphs_)
        nodegraphs.Append(*nodegraphs_);
    level = RAD_NEW_IN_(*allocator, CLevel)(CLevel::DefaultInit());
    RAD_RETURN_ON_ERROR(level->LoadDynamicLevel(levelname));
    level->LinkToParent(engine->RootNode3D());
    SetVisible(0);
    level->SetActive(0);
    actordata = &actordata_;
    const unsigned short numactors = actordata->ActorCount();
    actordisabled.Setup(allocator, numactors);
    actordisabled = actordata->disabled;
    pooldisabled.Setup(CMemParmsT<unsigned __int64>(numactors, 0, allocator), 0);
    actorpools.Setup(CMemParmsT<unsigned __int64>(numactors, 0, allocator), 0);
    for (unsigned short iactor = 0; iactor < numactors; ++iactor) {
        RAD_ASSERT(actordata->numpooled[iactor] == 0xffff);
        actorpools.Grow();
        pooldisabled.Grow();
    }
    for (unsigned __int64 i = 0; i < cs.Used(); ++i) {
        CComponentSystem *compsys;
        RAD_RETURN_ON_ERROR(InstallComponentSystem(compsys, cs[i]));
        compsys->SetDataOpaque(csdata[i]);
    }
    InitializeCsTypesTable();
    CFiber::Suspend(0);
    game->RegisterComponentSystemInitMethods(*this);
    RAD_RETURN_ON_ERROR(InitializeComponentSystems());
    CFiber::Suspend(0);
    game->InitializeGameSpace(this);
    CFiber::Suspend(0);
    CFiber::SetSync();
    for (unsigned __int64 i = 0, iused = compsysmap.Used(); i < iused; ++i) {
        CComponentSystem *sys = compsysmap.GetValue(i);
        RAD_RETURN_ON_ERROR(sys->Finalize());
    }
    game->RegisterComponentSystemUpdates(*this);
    RAD_RETURN_ON_ERROR(ValidateComponentSystemUpdates());
    flags.Clear(1);
    if (kOutputLevelLoadsToConsole) {
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[LEVELLOAD] Finished loading dynamic level '%s' in %llu ms", levelname.String(), loadtimer.DeltaAsMilliSeconds());
        } while (0);
    }
    return 0;
}
}

namespace NRadEngine {
int CncaGameSpace::RemoveLevelReferences() {
    CAllocatorSelect allocsel_(allocator);
    if (flags.True(4))
        return 0;
    const unsigned int numcompsys = compsysmap.Used();
    if (numcompsys == 0)
        return 0;
    CMemParmsT<unsigned __int64> temptablememparms(numcompsys, 0, CThreadData<CStackAllocator, 0>::Instance());
    CSimpleTable<unsigned int> priorities(temptablememparms);
    CSimpleTable<unsigned int> sortedindices(temptablememparms);
    CSimpleTable<unsigned int> indices(temptablememparms);
    priorities.SetUsed(numcompsys);
    sortedindices.SetUsed(numcompsys);
    indices.SetUsed(numcompsys);
    const CComponentSystemPriorities &shutdownpriorities = game->ComponentSystemShutdownPriorities();
    for (unsigned int i = 0; i < numcompsys; ++i) {
        const unsigned int priority = shutdownpriorities.Priority(compsysmap[i].value->Identity());
        priorities[i] = priority;
        sortedindices[i] = i;
    }
    RadixSortIndices(priorities.data, sortedindices.data, indices.data, numcompsys, 0);
    flags.Set(4);
    RAD_ASSERT(CanAccessST());
    CDeferredMethodSetInvokeImmediate dmimmediatemode_(methodqueue);
    for (unsigned int i = 0; i < numcompsys; ++i) {
        CComponentSystem *compsys = compsysmap[indices[i]].value;
        OutputError(compsys->RemoveReferences(), NWriteLog::eError);
    }
    return 0;
}
}

namespace NRadEngine {
int CncaGameSpace::UnloadLevel() {
#ifdef LEQ_ANDROID
    LEQ_ZONE("CncaGameSpace::UnloadLevel");
#endif
    CAllocatorSelect allocsel_(allocator);
    flags.Clear(1);
    if (level)
        level->LinkToParent(0);
    DestroyTransferableActorEvents();
    CGlobal<CParticleEffectManager> effectmanager(0);
    for (unsigned __int64 i = 0; i < physeffects.Used(); ++i) {
        CParticleEffectNodeHandle &effect = physeffects[i];
        effectmanager->DestroyEffect(effect);
    }
    physeffects.RemoveAll();
    while (updates.Used())
        UnregisterUpdate(updates[0].compsys, updates[0].method);
    if (flags.False(0x400)) {
        if (levelarchive) {
            if (kOutputLevelLoadsToConsole) {
                do {
                    NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[LEVELLOAD] Unloading level '%s'", levelname.String());
                } while (0);
            }
            ReportGamespaceUnload();
            CArchiveLoader *archiveloader = game->ArchiveLoader();
            if (archiveloader->ArchiveLoaded(levelarchive->Name())) {
                if (levelinstance) {
                    CGameSpaceSelect as_(this);
                    if (levelinstance->Loaded()) {
                        if (level) {
                            if (level->Loaded()) {
                                CGlobal<CEngine> engine(0);
                                engine->SoundSystem()->RemoveLevel(level);
                                CSoundPlayer::DestroySoundStructures(level);
                                CFiber::Suspend(0);
                                RAD_CHECK_RETURN(DeleteComponentSystems());
                                CFiber::Suspend(0);
                                level->UnsetGlobalEffects();
                                RAD_CHECK_RETURN(level->Unload());
                                CFiber::Suspend(0);
                            }
                            RAD_DELETE_IN_(*allocator, level);
                            level = 0;
                            CFiber::Suspend(0);
                        }
                        RAD_CHECK_RETURN(levelinstance->UnloadAndShutdown());
                        CFiber::Suspend(0);
                    }
                    RAD_DELETE_IN_(*allocator, levelinstance);
                    levelinstance = 0;
                    CFiber::Suspend(0);
                }
                CGlobal<CParticleEffectManager> effectmanager(0);
                effectmanager->ProcessDeathList();
                CFiber::Suspend(0);
                ReportArchiveUnload(*levelarchive);
                CFiber::Suspend(0);
                RAD_CHECK_RETURN(archiveloader->UnloadArchive(*levelarchive, 1));
                CFiber::Suspend(0);
                while (archiveloader->AsyncUnloadCount() > 0)
                    CFiber::Suspend(0);
                archiveloaded = 0;
            }
        }
    } else {
        if (kOutputLevelLoadsToConsole) {
            do {
                NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[LEVELLOAD] Unloading dynamic level '%s'", levelname.String());
            } while (0);
        }
        ReportGamespaceUnload();
        CGameSpaceSelect as_(this);
        CGlobal<CEngine> engine(0);
        engine->SoundSystem()->RemoveLevel(level);
        CSoundPlayer::DestroySoundStructures(level);
        CFiber::Suspend(0);
        RAD_CHECK_RETURN(DeleteComponentSystems());
        CFiber::Suspend(0);
        RAD_DELETE_IN_(*allocator, level);
        level = 0;
        CFiber::Suspend(0);
        CGlobal<CParticleEffectManager> effectmanager(0);
        effectmanager->ProcessDeathList();
        CFiber::Suspend(0);
    }
    levelname = kEmptySymbol;
    levelarchive = 0;
    return 0;
}
}

namespace NRadEngine {
void CncaGameSpace::AbortInitialization() { flags.SetTo(2, 1); }
}

namespace NRadEngine {
int CncaGameSpace::Enable() {
#ifdef LEQ_ANDROID
    LEQ_ZONE("CncaGameSpace::Enable");
#endif
    RAD_ASSERT(level != 0);
    if (flags.False(0x100))
        return 0;
    CGameSpaceSelect as_(this);
    if (kOutputLevelLoadsToConsole) {
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[LEVELLOAD] Enabling level '%s'", levelname.String());
        } while (0);
    }
    flags.Clear(0x100);
    flags.Set(0x200);
    CGlobal<CEngine> engine(0);
    if (levelinstance && levelinstance->Resource()->Data().SetFsNode()) {
        if (kOutputLevelFSFXToConsole) {
            do {
                NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[LEVELFSFX] LEVEL FSFX via SetFSNode for level: %s", levelname.String());
            } while (0);
        }
        game->SetMostRecentLevelFSSettings(LevelFSEffectsSettings());
        RAD_RETURN_ON_ERROR(level->SetGlobalEffects(*CGlobal<CEngine>::Instance()));
    }
    engine->SoundSystem()->AddLevel(level);
    SetVisible(1);
    level->SetActive(1);
    if (level->Model()->Physics())
        RAD_RETURN_ON_ERROR(level->Model()->Physics()->Activate(0, 0));
    if (volumeevt.HasTarget())
        volumeevt.ResolveRegionEvent()->SetLocallyActive(1);
    if (portalenterevt.HasTarget())
        portalenterevt.ResolveRegionEvent()->SetLocallyActive(1);
    if (portalexitevt.HasTarget())
        portalexitevt.ResolveRegionEvent()->SetLocallyActive(1);
    const unsigned int numcompsys = uint32_(compsysmap.Used());
    if (numcompsys > 0) {
        const CComponentSystemPriorities &enablepriorities = game->ComponentSystemEnablePriorities();
        CMemParmsT<unsigned __int64> sortmp(numcompsys, 0, CThreadData<CStackAllocator, 0>::Instance());
        CSimpleTable<unsigned int> priorities(sortmp);
        CSimpleTable<unsigned int> indices(sortmp);
        CSimpleTable<unsigned int> sortedindices(sortmp);
        priorities.SetUsed(numcompsys);
        indices.SetUsed(numcompsys);
        sortedindices.SetUsed(numcompsys);
        for (unsigned int i = 0; i < numcompsys; ++i) {
            const unsigned int priority = enablepriorities.Priority(compsysmap[i].Value()->Identity());
            priorities[i] = priority;
            indices[i] = i;
        }
        RadixSortIndices(priorities.data, indices.data, sortedindices.data, numcompsys, 0);
        for (unsigned int i = 0; i < numcompsys; ++i) {
            CComponentSystem *compsys = compsysmap[sortedindices[i]].Value();
            compsys->Enable();
        }
    }
    ReportGamespaceEnabled();
    flags.Clear(0x200);
    return 0;
}
}

namespace NRadEngine {
int CncaGameSpace::Disable() {
    if (flags.True(0x100))
        return 0;
    CGameSpaceSelect as_(this);
    if (kOutputLevelLoadsToConsole) {
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[LEVELLOAD] Disabling level '%s'", levelname.String());
        } while (0);
    }
    ReportGamespaceDisabled();
    flags.Set(0x100);
    const unsigned int numcompsys = uint32_(compsysmap.Used());
    if (numcompsys > 0) {
        const CComponentSystemPriorities &disablepriorities = game->ComponentSystemDisablePriorities();
        CMemParmsT<unsigned __int64> sortmp(numcompsys, 0, CThreadData<CStackAllocator, 0>::Instance());
        CSimpleTable<unsigned int> priorities(sortmp);
        CSimpleTable<unsigned int> indices(sortmp);
        CSimpleTable<unsigned int> sortedindices(sortmp);
        priorities.SetUsed(numcompsys);
        indices.SetUsed(numcompsys);
        sortedindices.SetUsed(numcompsys);
        for (unsigned int i = 0; i < numcompsys; ++i) {
            const unsigned int priority = disablepriorities.Priority(compsysmap[i].Value()->Identity());
            priorities[i] = priority;
            indices[i] = i;
        }
        RadixSortIndices(priorities.data, indices.data, sortedindices.data, numcompsys, 0);
        for (unsigned int i = 0; i < numcompsys; ++i) {
            CComponentSystem *compsys = compsysmap[sortedindices[i]].Value();
            compsys->Disable();
        }
    }
    if (levelinstance && levelinstance->Resource()->Data().SetFsNode())
        level->UnsetGlobalEffects();
    CGlobal<CEngine> engine(0);
    engine->SoundSystem()->RemoveLevel(level);
    SetVisible(0);
    level->SetActive(0);
    if (level->Model()->Physics())
        RAD_RETURN_ON_ERROR(level->Model()->Physics()->Deactivate(0));
    if (volumeevt.HasTarget())
        volumeevt.ResolveRegionEvent()->SetLocallyActive(1);
    if (portalenterevt.HasTarget())
        portalenterevt.ResolveRegionEvent()->SetLocallyActive(1);
    if (portalexitevt.HasTarget())
        portalexitevt.ResolveRegionEvent()->SetLocallyActive(1);
    return 0;
}
}

namespace NRadEngine {
void CncaGameSpace::SetActiveCheckpoint(CSymbol64 ckpt) {
    for (__int64 old = nextactivecheckpoint; !CSysThread::AtomicUpdateVariable64(&nextactivecheckpoint, old, ckpt); old = nextactivecheckpoint) {}
}
}

namespace NRadEngine {
int CncaGameSpace::SaveGame(CMemBlock &savebuffer) {
    CGameSpaceSelect as_(this);
    CGameSaveStream savestream;
    if (NoSave()) {
        savebuffer.Resize(0, 1);
        return 0;
    }
    if (kCalculateGameSpaceSaveBufferLen) {
        CComputeSizeStream sizestream;
        savestream.BeginSave(sizestream);
        savestream.SetError(SaveLoad(savestream));
        savestream.End();
        if (savestream.Error()) {
            savebuffer.Resize(0, 0);
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/game/cncagamespace.cpp", 0x677, RAD_SYM("RAD:SAVE ERROR"), "error saving %s", levelname.String()));
        }
        savebuffer.Resize(sizestream.Size(), 0);
    } else {
        savebuffer.Resize(kEstimateGameSpaceSaveBufferLen, 0);
    }
    CMemBlockStream memstream;
    memstream.SetMemBlock(savebuffer);
    savestream.BeginSave(memstream);
    savestream.SetError(SaveLoad(savestream));
    savestream.End();
    savebuffer.Resize(memstream.GetPos(), 1);
    if (savestream.Error()) {
        savebuffer.Resize(0, 0);
        return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/game/cncagamespace.cpp", 0x68e, RAD_SYM("RAD:SAVE ERROR"), "error saving %s", levelname.String()));
    }
    return 0;
}
}

namespace NRadEngine {
int CncaGameSpace::LoadGame(CMemBlock &savebuffer) {
    CGameSpaceSelect as_(this);
    if (NoSave())
        return 0;
    CDeferredMethodSetInvokeImmediate dmimmediatemode_(methodqueue);
    CMemStream memstream;
    memstream.SetReadOnlyMemory(savebuffer.GetString(), savebuffer.Size());
    CGameSaveStream savestream;
    savestream.BeginLoad(memstream);
    savestream.SetError(SaveLoad(savestream));
    savestream.End();
    if (savestream.Error())
        return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/game/cncagamespace.cpp", 0x6ac, RAD_SYM("RAD:SAVE ERROR"), "error loading %s", levelname.String()));
    return 0;
}
}

namespace NRadEngine {
int CncaGameSpace::PrepareForLoad() {
    const CComponentSystemPriorities &saveloadpriorities = game->ComponentSystemSaveLoadPriorities();
    const unsigned int numcompsys = uint32_(compsysmap.Used());
    CMemParmsT<unsigned __int64> sortmp(numcompsys, 0, CThreadData<CStackAllocator, 0>::Instance());
    CSimpleTable<unsigned int> priorities(sortmp);
    CSimpleTable<unsigned int> indices(sortmp);
    CSimpleTable<unsigned int> sortedindices(sortmp);
    priorities.SetUsed(numcompsys);
    indices.SetUsed(numcompsys);
    sortedindices.SetUsed(numcompsys);
    for (unsigned int i = 0; i < numcompsys; ++i) {
        const unsigned int priority = saveloadpriorities.Priority(compsysmap[i].Value()->Identity());
        priorities[i] = priority;
        indices[i] = i;
    }
    RadixSortIndices(priorities.data, indices.data, sortedindices.data, numcompsys, 0);
    for (unsigned int i = 0; i < numcompsys; ++i) {
        const unsigned int sortedindex = sortedindices[i];
        CSymbol64 compsysname = compsysmap.GetKeyID(sortedindex);
        CComponentSystem *cs = FindComponentSystem(compsysname);
        if (!cs)
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/game/cncagamespace.cpp", 0x6cf, RAD_SYM("RAD:SAVE ERROR"), "Couldn't find component system '%s' to load.",
                                        compsysname.String()));
        int err = cs->PrepareForLoad();
        if (err)
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/game/cncagamespace.cpp", 0x6d4, RAD_SYM("RAD:SAVE ERROR"), "Error preparing '%s' / '%s' for load.",
                                        LevelNameStr(), compsysname.String()));
        do { do { if (err != 0) ProxyHandleError(err); } while (0); } while (0);
    }
    return 0;
}
}

namespace NRadEngine {
void CncaGameSpace::DestroyTransferableActorEvents() {
    CEventDB &eventdb = CGlobal<CPhSystem>(0)->EventDB();
    if (volumecb != (unsigned __int64)-1) {
        eventdb.UnregisterListener<SPhRegionEventRecord>(volumecb);
        volumecb = (unsigned __int64)-1;
    }
    if (portalentercb != (unsigned __int64)-1) {
        eventdb.UnregisterListener<SPhRegionEventRecord>(portalentercb);
        portalentercb = (unsigned __int64)-1;
    }
    if (portalexitcb != (unsigned __int64)-1) {
        eventdb.UnregisterListener<SPhRegionEventRecord>(portalexitcb);
        portalexitcb = (unsigned __int64)-1;
    }

    CPhZone *zone = level ? level->Zone().ResolveZone() : 0;
    if (!zone)
        return;
    if (volumeevt.HasTarget()) {
        zone->DeleteRegionEvent(volumeevt.Id());
        volumeevt.Reset();
    }
    if (portalenterevt.HasTarget()) {
        zone->DeleteRegionEvent(portalenterevt.Id());
        portalenterevt.Reset();
    }
    if (portalexitevt.HasTarget()) {
        zone->DeleteRegionEvent(portalexitevt.Id());
        portalexitevt.Reset();
    }
}
}

namespace NRadEngine {
float CncaGameSpace::CalculateShapeVolume(const CSet<CSymbol64, CTable> &shapes) const {
    float volume = 0.0f;
    if (shapes.Empty())
        return volume;
    CThreadData<CStackAllocator, 0> stkalloc;
    for (unsigned __int64 shapeitr = 0; shapeitr < shapes.Used(); ++shapeitr) {
        CTable<const COBB *> boxes;
        boxes.SetAllocator(CThreadData<CStackAllocator, 0>::Instance_());
        ShapeLists().Boxes(shapes[shapeitr], boxes);
        for (unsigned __int64 boxitr = 0; boxitr < boxes.Used(); ++boxitr) {
            C3Vector dims = boxes[boxitr]->HalfDims() * 2.0f;
            dims.Abs();
            volume += dims.x * dims.y * dims.z;
        }
        CTable<const CSphere *> spheres;
        spheres.SetAllocator(CThreadData<CStackAllocator, 0>::Instance_());
        ShapeLists().Spheres(shapes[shapeitr], spheres);
        for (unsigned __int64 sphereitr = 0; sphereitr < spheres.Used(); ++sphereitr)
            volume += spheres[sphereitr]->Volume();
    }
    return volume;
}
}

namespace NRadEngine {
int CncaGameSpace::CreateComponentSystems(const SComponentSpaceData &data)
{
#ifdef LEQ_ANDROID
    LEQ_ZONE("create component systems");
#endif
    actordatainstances.Setup(CMemParmsT<unsigned __int64>(1, 0, allocator));
    componentinstances.Setup(CMemParmsT<unsigned __int64>(data.componentsetrefs.Used(), 0, allocator));

    actordatainstances.Grow();
    CActorDataInstance *&actordatainstance = actordatainstances.GetLast();
    actordatainstance = RAD_NEW_IN_(CMemoryContext::System(), CActorDataInstance)();
    RAD_RETURN_ON_ERROR(actordatainstance->LoadAndInit(data.actordata, 0));
    actordata = actordatainstance->Resource()->DataPtr();

    const unsigned short actorcount = actordata->ActorCount();
    actordisabled.Setup(allocator, actorcount);
    actordisabled = actordata->disabled;
    pooldisabled.Setup(CMemParmsT<unsigned __int64>(actorcount, 0, allocator), 0);
    actorpools.Setup(CMemParmsT<unsigned __int64>(actorcount, 0, allocator), 0);
    for (unsigned short i = 0; i < actorcount; ++i) {
        actorpools.Grow();
        pooldisabled.Grow();
        CSimplePool<unsigned short, unsigned short> &pool = actorpools.GetLast();
        CBitMap &disabled = pooldisabled.GetLast();
        if (actordata->numpooled[i] == 0xffff)
            continue;
        pool.Initialize(actordata->numpooled[i], allocator);
        disabled.Setup(allocator, actordata->numpooled[i]);
        for (unsigned short j = 0; j < actordata->numpooled[i]; ++j) {
            pool[j] = 0;
            if (actordisabled.True(i))
                disabled.Set(j);
            else
                disabled.Clear(j);
        }
    }
    CFiber::Suspend(0);

    compsysmap.Setup(CMemParmsT<unsigned __int64>(data.componentsetrefs.Used(), 0, allocator));
    const CComponentResourceLoadCallbacks &callbacks = game->ComponentResourceLoadCallbacks();
    for (unsigned __int64 i = 0, iused = data.componentsetrefs.Used(); i < iused; ++i) {
        const SComponentResourceRef &ref = data.componentsetrefs[i];
        int (*loadcallback)(CAllocator &, CTable<CResourceInstance *> &, CSymbol64, CComponentSystem *) = callbacks.ResourceLoadCallback(ref.componenttype);
        if (loadcallback == 0)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/game/cncagamespace.cpp", 1999, RAD_SYM("RAD:CODE ERROR"), "Couldn't find resource load callback for %s component data", ref.componenttype.String());
        CComponentSystem *compsys;
        RAD_RETURN_ON_ERROR(InstallComponentSystem(compsys, ref.componenttype));
        RAD_RETURN_ON_ERROR(loadcallback(CMemoryContext::System(), componentinstances, ref.resourcename, compsys));
        CFiber::Suspend(0);
    }
    InitializeCsTypesTable();
    CFiber::Suspend(0);
    game->RegisterComponentSystemInitMethods(*this);
    RAD_RETURN_ON_ERROR(InitializeComponentSystems());
    CFiber::Suspend(0);
    game->InitializeGameSpace(this);
    CFiber::Suspend(0);
    CFiber::SetSync();

    const unsigned __int64 numsystems = compsysmap.Used();
    for (unsigned __int64 i = 0; i < numsystems; ++i)
        RAD_RETURN_ON_ERROR(compsysmap.GetValue(i)->Finalize());
    game->RegisterComponentSystemUpdates(*this);
    return 0;
}
}

namespace NRadEngine {
int CncaGameSpace::DeleteComponentSystems() {
    const unsigned int numcompsys = compsysmap.Used();
    if (numcompsys > 0) {
        CMemParmsT<unsigned __int64> temptablememparms(numcompsys, 0, CThreadData<CStackAllocator, 0>::Instance());
        CSimpleTable<unsigned int> priorities(temptablememparms);
        CSimpleTable<unsigned int> sortedindices(temptablememparms);
        CSimpleTable<unsigned int> indices(temptablememparms);
        priorities.SetUsed(numcompsys);
        sortedindices.SetUsed(numcompsys);
        indices.SetUsed(numcompsys);
        const CComponentSystemPriorities &shutdownpriorities = game->ComponentSystemShutdownPriorities();
        for (unsigned int i = 0; i < numcompsys; ++i) {
            const unsigned int priority = shutdownpriorities.Priority(compsysmap[i].value->Identity());
            priorities[i] = priority;
            sortedindices[i] = i;
        }
        RadixSortIndices(priorities.data, sortedindices.data, indices.data, numcompsys, 0);
        CFiber::Suspend(0);
        if (flags.False(4)) {
            flags.Set(4);
            for (unsigned int i = 0; i < numcompsys; ++i) {
                CComponentSystem *compsys = compsysmap[indices[i]].value;
                RAD_CHECK_RETURN(compsys->RemoveReferences());
                CFiber::Suspend(0);
            }
        }
        for (unsigned int i = 0; i < numcompsys; ++i) {
            CComponentSystem *&compsys = compsysmap[indices[i]].value;
            RAD_CHECK_RETURN(compsys->Shutdown());
            RAD_DELETE_IN_(*allocator, compsys);
            compsys = 0;
            CFiber::Suspend(0);
        }
        compsysmap.Reset();
    }
    ShutdownCsTypesTable();
    actordisabled.Reset();
    actordata = 0;
    for (unsigned __int64 i = 0; i < actorpools.Used(); ++i) {
        actorpools[i].Shutdown();
        pooldisabled[i].Reset();
    }
    actorpools.Reset();
    pooldisabled.Reset();
    CFiber::Suspend(0);
    for (unsigned __int64 i = 0, iused = componentinstances.Used(); i < iused; ++i) {
        CResourceInstance *&instance = componentinstances[i];
        RAD_CHECK_RETURN(instance->UnloadAndShutdown());
        RAD_DELETE_IN_(CMemoryContext::System(), instance);
        instance = 0;
        CFiber::Suspend(0);
    }
    componentinstances.Reset();
    for (unsigned __int64 i = 0, iused = actordatainstances.Used(); i < iused; ++i) {
        CActorDataInstance *&instance = actordatainstances[i];
        RAD_CHECK_RETURN(instance->UnloadAndShutdown());
        RAD_DELETE_IN_(CMemoryContext::System(), instance);
        instance = 0;
        CFiber::Suspend(0);
    }
    actordatainstances.Reset();
    return 0;
}
}

namespace NRadEngine {
int CncaGameSpace::InstallComponentSystem(CComponentSystem *&system, CSymbol64 systemidentity) {
    system = 0;
    unsigned __int64 idx;
    if (!compsysmap.FindKey(systemidentity, idx)) {
        CComponentSystemInit init(CComponentSystem::Category_(), systemidentity);
        init.gamespace = this;
        CGlobal<CPresenceFactory> presencefactory(0);
        CFactoryBase *factory = presencefactory->FindFactory(CComponentSystem::Category_(), systemidentity);
        if (!factory)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/game/cncagamespace.cpp", 2185, RAD_SYM("RAD:CODE ERROR"),
                                              "Couldn't find factory for %s component system", systemidentity.String());
        CComponentSystem *componentsystem = static_cast<CComponentSystem *>(factory->CreateInstance(&init));
        if (!componentsystem)
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/game/cncagamespace.cpp", 2192, RAD_SYM("RAD:CODE ERROR"),
                                              "Failed to create %s component system", systemidentity.String());
        compsysmap.AddKeyAtIndex(systemidentity, componentsystem, idx);
    }
    system = compsysmap.GetValue(idx);
    return 0;
}
}

namespace NRadEngine {
int CncaGameSpace::InitializeComponentSystems() {
#ifdef LEQ_ANDROID
    LEQ_ZONE("initialize component systems");
#endif
    const unsigned int numinitmethods = uint32_(initmethods.Used());
    if (numinitmethods > 0) {
        CMemParmsT<unsigned __int64> tempmp(numinitmethods, 0, CThreadData<CStackAllocator, 0>::Instance());
        CSimpleTable<unsigned int> priorities(tempmp);
        CSimpleTable<unsigned int> indices(tempmp);
        CSimpleTable<unsigned int> sortedindices(tempmp);
        priorities.GrowAll();
        indices.GrowAll();
        sortedindices.GrowAll();
        for (unsigned int i = 0; i < numinitmethods; ++i) {
            priorities[i] = initpriorities[i];
            indices[i] = i;
        }
        RadixSortIndices(priorities.data, indices.data, sortedindices.data, numinitmethods, 0);
        CFiber::Suspend(0);
        for (unsigned int i = 0; i < numinitmethods; ++i) {
            SComponentSystemInitMethod &initmethod = initmethods[sortedindices[i]];
#ifdef LEQ_ANDROID
            LEQ_ZONE_FUNCTION(nullptr, MethodAddress(initmethod.method, initmethod.compsys));
#endif
            RAD_RETURN_ON_ERROR((initmethod.compsys->*initmethod.method)());
            CFiber::Suspend(0);
        }
    }
    return 0;
}
}

namespace NRadEngine {
SActorGUID CncaGameSpace::AllocatePooledActor(CSymbol64 name) {
    CncaGameSpace *gs = 0;
    SActorGUID guid;
    guid.gamespace = kEmptySymbol;
    if (PooledActor(name, gs, guid.actor)) {
        guid.gamespace = gs->LevelName();
        CSimplePool<unsigned short, unsigned short> &pool = gs->actorpools[guid.actor.idx];
        if (pool.Used() < pool.Max()) {
            guid.actor.poolidx = pool.Grow();
            guid.actor.genidx = pool[guid.actor.poolidx];
        } else {
            guid.actor.idx = 0xffff;
        }
        if (guid.actor.Valid()) {
            for (unsigned __int64 isystem = 0, iused = gs->compsysmap.Used(); isystem < iused; ++isystem)
                gs->compsysmap.GetValue(isystem)->AllocatePooledComponents(guid.actor);
        }
    }
    return guid;
}
}

namespace NRadEngine {
void CncaGameSpace::FreePooledActor(SActor actor) {
    CSimplePool<unsigned short, unsigned short> &pool = actorpools[actor.idx];
    ++pool[actor.poolidx];
    pool.Free(actor.poolidx);
    if (actor.Valid()) {
        for (unsigned __int64 isystem = 0, iused = compsysmap.Used(); isystem < iused; ++isystem)
            compsysmap.GetValue(isystem)->FreePooledComponents(actor);
    }
}
}

namespace NRadEngine {
unsigned __int64 CncaGameSpace::NumPooledActors(CSymbol64 name) {
    CncaGameSpace *gs = nullptr;
    SActorGUID actorguid(kEmptySymbol, (unsigned short)0xffff);
    if (PooledActor(name, gs, actorguid.actor)) {
        CSimplePool<unsigned short, unsigned short> &pool = gs->actorpools[actorguid.actor.idx];
        return pool.Max();
    }
    return 0;
}
}

namespace NRadEngine {
unsigned __int64 CncaGameSpace::AvailablePooledActors(CSymbol64 name) {
    CncaGameSpace *gs = nullptr;
    SActorGUID actorguid(kEmptySymbol, (unsigned short)0xffff);
    if (PooledActor(name, gs, actorguid.actor)) {
        CSimplePool<unsigned short, unsigned short> &pool = gs->actorpools[actorguid.actor.idx];
        return CMath::Clamp<unsigned __int64>(0, pool.Max() - pool.Used(), pool.Max());
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int CncaGameSpace::Actor(CSymbol64 nodeid, CncaGameSpace *&gs, SActor &actor) {
    for (gs = this; gs; gs = gs->parent) {
        if (gs->LocalActor(nodeid, actor))
            return 1;
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int CncaGameSpace::ActorMT(CSymbol64 name, MT *&gs, SActor &actor) { return Actor(name, (CncaGameSpace *&)gs, actor); }
}

namespace NRadEngine {
unsigned int CncaGameSpace::LocalActor(CSymbol64 nodeid, SActor &actor) const {
    const SActorData::SResource *ad = (const SActorData::SResource *)actordata;
    unsigned __int64 idx;
    if (ad && ad->lookup.FindKey(nodeid, idx)) {
        actor = SActor(ad->lookup.GetValue(idx));
        if (((const SActorData::SResource *)actordata)->numpooled[actor.idx] == 0xffff)
            return 1;
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int CncaGameSpace::PooledActor(CSymbol64 name, CncaGameSpace *&gs, SActor &actor) {
    for (gs = this; gs; gs = gs->parent) {
        if (gs->LocalPooledActor(name, actor))
            return 1;
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int CncaGameSpace::PooledActorMT(CSymbol64 name, MT *&gs, SActor &actor) { return PooledActor(name, (CncaGameSpace *&)gs, actor); }
}

namespace NRadEngine {
unsigned int CncaGameSpace::LocalPooledActor(CSymbol64 nodeid, SActor &actor) const {
    const SActorData::SResource *ad = (const SActorData::SResource *)actordata;
    unsigned __int64 idx;
    if (ad && ad->lookup.FindKey(nodeid, idx)) {
        actor = SActor(ad->lookup.GetValue(idx));
        if (((const SActorData::SResource *)actordata)->numpooled[actor.idx] != 0xffff)
            return 1;
    }
    return 0;
}
}

namespace NRadEngine {
CComponentSystemMT *CncaGameSpace::FindComponentSystemMT(CSymbol64 name) { CComponentSystem *cs = FindComponentSystem(name); return cs ? cs->GetBaseMT() : 0; }
}

namespace NRadEngine {
unsigned int CncaGameSpace::GlobalFindComponentSystem(CSymbol64 type, CTable<CComponentSystem *> *cs) {
    if (!cs) {
        if (Initializing() && FindComponentSystem(type))
            return 1;
        for (unsigned __int64 i = 0; i < game->NumGameSpaces(); ++i) {
            if (game->GameSpace(i)->FindComponentSystem(type))
                return 1;
        }
        return 0;
    }
    cs->RemoveAll();
    if (Initializing()) {
        CComponentSystem *compsys = FindComponentSystem(type);
        if (compsys)
            cs->Grow(compsys);
    }
    for (unsigned __int64 i = 0; i < game->NumGameSpaces(); ++i) {
        CComponentSystem *compsys = game->GameSpace(i)->FindComponentSystem(type);
        if (compsys)
            cs->Grow(compsys);
    }
    return cs->Used() ? 1 : 0;
}
}

namespace NRadEngine {
unsigned int CncaGameSpace::GlobalFindComponentSystem(CSymbol64 type, CTable<const CComponentSystem *> *cs) const {
    if (!cs) {
        if (Initializing() && FindComponentSystem(type))
            return 1;
        for (unsigned __int64 i = 0; i < game->NumGameSpaces(); ++i) {
            if (game->GameSpace(i)->FindComponentSystem(type))
                return 1;
        }
        return 0;
    }
    cs->RemoveAll();
    if (Initializing()) {
        const CComponentSystem *compsys = FindComponentSystem(type);
        if (compsys)
            cs->Grow(compsys);
    }
    for (unsigned __int64 i = 0; i < game->NumGameSpaces(); ++i) {
        const CComponentSystem *compsys = game->GameSpace(i)->FindComponentSystem(type);
        if (compsys)
            cs->Grow(compsys);
    }
    return cs->Used() ? 1 : 0;
}
}

namespace NRadEngine {
unsigned __int64 CncaGameSpace::NumGameSpaces() const {
    unsigned __int64 numgs = game->NumGameSpaces();
    if (Initializing())
        ++numgs;
    return numgs;
}
}

namespace NRadEngine {
void CncaGameSpace::RegisterInit(CComponentSystem *compsys, int (CComponentSystem::*method)(), unsigned short priority) {
    initmethods.Grow();
    SComponentSystemInitMethod &initmethod = initmethods.GetLast();
    initmethod.compsys = compsys;
    initmethod.method = method;
    initpriorities.Grow(priority);
}
}

namespace NRadEngine {
void CncaGameSpace::SetInitPriority(CComponentSystem *compsys, int (CComponentSystem::*method)(), unsigned short priority) {
    for (unsigned __int64 i = 0, iused = initmethods.Used(); i < iused; ++i) {
        const SComponentSystemInitMethod &initmethod = initmethods[i];
        if (initmethod.compsys == compsys && initmethod.method == method) {
            initpriorities[i] = priority;
            return;
        }
    }
}
}

namespace NRadEngine {
void CncaGameSpace::RegisterUpdate(CComponentSystem *compsys, void (CComponentSystem::*method)(), unsigned short startpriority,
                                  unsigned short endpriority, unsigned int isglobal, const CSymbol64 *compsysaccess) {
    RAD_ASSERT(startpriority != CComponentSystemPriorities::eInvalidPriority);
    RAD_ASSERT(endpriority != CComponentSystemPriorities::eInvalidPriority);
    RAD_ASSERT(startpriority <= endpriority);
    RAD_ASSERT(((startpriority >= eUpdateBeforeBase) && (endpriority <= eUpdateBeforeEnd)) || ((startpriority >= eUpdateBase) && (endpriority <= eUpdateEnd)) || ((startpriority >= eUpdateAfterBase) && (endpriority <= eUpdateAfterEnd)) || ((startpriority >= eUpdateRenderBase) && (endpriority <= eUpdateRenderEnd)));
    flags.Set(0x10);
    updates.Grow();
    SComponentSystemUpdate &update = updates.GetLast();
    update.compsys = compsys;
    update.compsysaccess = compsysaccess;
    update.method = method;
    update.startpriority = startpriority;
    update.endpriority = endpriority;
    update.isglobal = isglobal;
}
}

namespace NRadEngine {
void CncaGameSpace::RegisterExclusiveUpdate(CComponentSystem *compsys, void (CComponentSystem::*method)(), EExclusiveUpdatePriority priority) {
    SComponentSystemExclusiveUpdate u = { compsys, method };
    exclusiveupdatequeues[priority].Enqueue(u);
}
}

namespace NRadEngine {
void CncaGameSpace::BeginUpdate(unsigned __int64 type) {
    const unsigned __int64 numupdates = updates.Used();
    if (flags.True(0x10)) {
        flags.Clear(0x10);
        updates.Sort();
        firstupdatebeforeidx = (unsigned __int64)-1;
        firstupdateidx = (unsigned __int64)-1;
        firstupdateafteridx = (unsigned __int64)-1;
        firstupdaterenderidx = (unsigned __int64)-1;
        for (unsigned __int64 i = 0; i < numupdates; ++i) {
            const unsigned short pri = updates[i].startpriority;
            if (firstupdatebeforeidx == (unsigned __int64)-1 && pri >= 0 && pri <= 0x1ffe)
                firstupdatebeforeidx = i;
            if (firstupdateidx == (unsigned __int64)-1 && pri >= 0x2000 && pri <= 0x3ffe)
                firstupdateidx = i;
            if (firstupdateafteridx == (unsigned __int64)-1 && pri >= 0x8000 && pri <= 0x9ffe)
                firstupdateafteridx = i;
            if (firstupdaterenderidx == (unsigned __int64)-1 && pri >= 0xa000 && pri <= 0xbffe)
                firstupdaterenderidx = i;
        }
    }

    if (type == 0) {
        updatepri = 0;
        updateendpri = 0x1ffe;
        updateidx = firstupdatebeforeidx;
    } else if (type == 1) {
        updatepri = 0x2000;
        updateendpri = 0x3ffe;
        updateidx = firstupdateidx;
    } else if (type == 2) {
        updatepri = 0x8000;
        updateendpri = 0x9ffe;
        updateidx = firstupdateafteridx;
    } else if (type == 3) {
        updatepri = 0xa000;
        updateendpri = 0xbffe;
        updateidx = firstupdaterenderidx;
    }
}
}

namespace NRadEngine {
unsigned int CncaGameSpace::QueueTasksToNextSync(unsigned short &sync) {
    const unsigned __int64 numupdates = updates.Used();
    while (updateidx < numupdates && updates[updateidx].startpriority <= updateendpri) {
        SComponentSystemUpdate &update = updates[updateidx];
        if (update.isglobal) {
            CTable<CComponentSystem *> allcompsys(CMemParmsT<unsigned __int64>(NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance()));
            GlobalFindComponentSystem(update.compsys->Identity(), &allcompsys);
            if (allcompsys[0] != update.compsys) {
                ++updateidx;
                continue;
            }
        }
        if (update.startpriority > updatepri) {
            sync = update.startpriority - 1;
            return 1;
        }
        AddUpdateTask(update);
        ++updateidx;
    }
    sync = updateendpri;
    return updatepri < updateendpri ? 1 : 0;
}
}

namespace NRadEngine {
void CncaGameSpace::AdvanceToNextSync(unsigned short sync) { updatepri = sync + 1; }
}

namespace NRadEngine {
void CncaGameSpace::EndUpdate(unsigned __int64 type) {
    CGameSpaceSelect as_(this);
    flags.Set(0x40);
    methodqueue.InvokeMethods();
    flags.Clear(0x40);
    flags.Set(0x80);
    eventdb.FireDeferred();
    flags.Clear(0x80);
    if (type == 2)
        UpdateEffects();
}
}

namespace NRadEngine {
void CncaGameSpace::DisabledUpdate(unsigned __int64 type) {
    CGameSpaceSelect as_(this);
    flags.Set(0x40);
    methodqueue.InvokeMethods();
    flags.Clear(0x40);
    flags.Set(0x80);
    eventdb.FireDeferred();
    flags.Clear(0x80);
}
}

namespace NRadEngine {
void CncaGameSpace::UpdateEffects() {
    CGlobal<CParticleEffectManager> effectmanager(0);
    for (unsigned __int64 i = 0; i < physeffects.Used(); ++i) {
        if (!physeffects[i].Valid()) {
            effectmanager->DestroyEffect(physeffects[i]);
            physeffects.SwapEntries(i, physeffects.Last());
            --i;
            physeffects.RemoveLast();
        }
    }
}
}

namespace NRadEngine {
void CncaGameSpace::ExclusiveUpdate(EExclusiveUpdatePriority priority) {
    CLockFreeQueue<SComponentSystemExclusiveUpdate> &queue = exclusiveupdatequeues[priority];
    SComponentSystemExclusiveUpdate update;
    while (queue.Dequeue(update))
#ifdef LEQ_ANDROID
    {
        LEQ_ZONE_FUNCTION(nullptr, MethodAddress(update.method, update.compsys));
        (update.compsys->*update.method)();
    }
#else
        (update.compsys->*update.method)();
#endif
    if (nextactivecheckpoint != kEmptySymbol) {
        activecheckpoint = CSymbol64(nextactivecheckpoint);
        nextactivecheckpoint = kEmptySymbol;
        game->SetActiveCheckpoint(levelname, activecheckpoint);
    }
}
}

namespace NRadEngine {
unsigned int CncaGameSpace::StaticRaycast(const CRay &ray, SBVHHit &hitdata, MT *&gamespace) const { return game->StaticRaycast(ray, hitdata, gamespace); }
}

namespace NRadEngine {
unsigned int CncaGameSpace::StaticRaycastOccluded(const C3Vector &start, const C3Vector &end) const { return game->StaticRaycastOccluded(start, end); }
}

namespace NRadEngine {
unsigned int CncaGameSpace::LocalStaticRaycast(const CRay &levelray, SBVHHit &hitdata) const { return level->Scene()->BVHTree().Intersect(levelray, hitdata); }
}

namespace NRadEngine {
unsigned int CncaGameSpace::LocalStaticRaycastOccluded(const C3Vector &start, const C3Vector &end) const { return level->Scene()->BVHTree().Occluded(start, end); }
}
namespace NRadEngine {
const CGMaterialFX *CncaGameSpace::GetMaterialFX(const SBVHHit &hit) const { return level->GetMaterialFX(hit); }
}
namespace NRadEngine {
const CGMaterialFX *CncaGameSpace::GetMaterialFX(const CBVHHitUserData &userdata) const { return level->GetMaterialFX(userdata); }
}

namespace NRadEngine {
const CGMaterial *CncaGameSpace::GetMaterial(const SBVHHit &hit) const { return level->GetMaterial(hit); }
}

namespace NRadEngine {
CncaGameSpace::MT *CncaGameSpace::GameSpaceMT(CSymbol64 name) const { return game->GameSpaceMT(name); }
unsigned int CncaGameSpace::IntersectDynamicBody(const CRay &r, SDynRayQueryResults &hitres, CFlagsT<unsigned int, 1> opts, CPhId bodyid,
                                                 unsigned int resultinhitgs) const {
    CTransfQ worldtolevel(C3Vector(0.0f), CQuaternion(), 1.0f);
    if (!resultinhitgs)
        ComputeWorldToLevel(worldtolevel);
    unsigned int ret = game->IntersectDynamicBody(r, hitres, opts, bodyid);
    if (ret && resultinhitgs) {
        const CPhBody *b = hitres.phtarget.ResolveBody();
        if (b && b->Context()) {
            if (b->Context()->IsType<CComponentSystem>()) {
                const CComponentSystem *cs = (const CComponentSystem *)b->Context();
                cs->GameSpaceMT()->ComputeWorldToLevel(worldtolevel);
            } else if (b->Context()->IsType<CLevel>()) {
                const CLevel *lvl = (const CLevel *)b->Context();
                const MT *gs = GameSpaceMT(lvl->AssetID());
                if (gs)
                    gs->ComputeWorldToLevel(worldtolevel);
            }
        }
    }
    hitres.colpt = hitres.colpt * worldtolevel;
    hitres.colnml = hitres.colnml * worldtolevel.R();
    hitres.colnml.Normalize();
    return ret;
}
}

namespace NRadEngine {
unsigned int CncaGameSpace::QueryCollision(SPhQueryCollisionRequest &req, CPhId bodyid) const { return game->QueryCollision(req, bodyid); }
}

namespace NRadEngine {
CPhBody *CncaGameSpace::ResolveBody(CPhId id) const {
    if (id == -1)
        return nullptr;
    CPhZone *z = ResolveZone();
    return &z->Body(id);
}
}

namespace NRadEngine {
CPhZone *CncaGameSpace::ResolveZone() const { return CGlobal<CEngine>(0)->RootNode3D()->Zone().ResolveZone(); }
}

namespace NRadEngine {
unsigned int CncaGameSpace::LevelArchiveLoaded() {
    if (archiveloaded)
        return 1;
    if (Dynamic()) {
        archiveloaded = levelarchive != 0;
    } else {
        CArchiveLoader *archiveloader = game->ArchiveLoader();
        archiveloaded = levelarchive && archiveloader && archiveloader->ArchiveLoaded(levelarchive->Name());
    }
    return archiveloaded;
}
}

namespace NRadEngine {
template <unsigned int (*CB)(const SPhRegionEventRecord &)> void CncaGameSpace::CreateTransferableActorEvent(const CSet<CSymbol64, CTable> &shapes, CPhTarget &evttgt, unsigned __int64 &cb) {
    if (!kEnableTransferableActors)
        return;
    if (shapes.Empty())
        return;
    CPhZone *zone = level->Zone().ResolveZone();
    if (!zone)
        return;
    CPhId evtid = zone->CreateRegionEvent();
    CPhRegionEvent &evt = zone->RegionEvent(evtid);
    evttgt = evt.Target();
    evt.SetContext((CPresence *)this);
    evt.SetEventData(0);
    evt.BodyMask() = 0x80000000;
    evt.BodyMask().Set(0x8000000);
    CThreadData<CStackAllocator, 0> stkalloc;
    for (unsigned __int64 shapeitr = 0; shapeitr < shapes.Used(); ++shapeitr) {
        CTable<const COBB *> boxes;
        boxes.SetAllocator(CThreadData<CStackAllocator, 0>::Instance_());
        ShapeLists().Boxes(shapes[shapeitr], boxes);
        for (unsigned __int64 boxitr = 0; boxitr < boxes.Used(); ++boxitr)
            evt.AddBox(*boxes[boxitr], 0);
        CTable<const CSphere *> spheres;
        spheres.SetAllocator(CThreadData<CStackAllocator, 0>::Instance_());
        ShapeLists().Spheres(shapes[shapeitr], spheres);
        for (unsigned __int64 sphereitr = 0; sphereitr < spheres.Used(); ++sphereitr)
            evt.AddSphere(*spheres[sphereitr], 0);
    }
    CTransfQ leveltoworld;
    ComputeLevelToWorld(leveltoworld);
    evt.SetPosition(leveltoworld.T(), 0);
    evt.SetOrientation(leveltoworld.R(), 0);
    evt.UpdateBounds();
    CEventDB &eventdb = CGlobal<CPhSystem>(0)->EventDB();
    CSymbol64 evtfilter = SPhRegionEventRecord::MakeFilter(evt);
    cb = eventdb.RegisterListener<SPhRegionEventRecord>(evtfilter, CCallback<const SPhRegionEventRecord &, unsigned int>::Create<CB>());
    evt.SetLocallyActive(0);
}
CUI2 *CncaGameSpace::UI2() { return game->UI2(); }
}

namespace NRadEngine {
unsigned int CncaGameSpace::LoadingSaveData() const { return game->LoadingSaveData(); }
}

namespace NRadEngine {
unsigned int CncaGameSpace::SavingSaveData() const { return game->SavingSaveData(); }
}

namespace NRadEngine {
void CncaGameSpace::ComputeLevelToWorld(CTransfQ &out) const { out = cachedleveltoworld; }
}

namespace NRadEngine {
void CncaGameSpace::ComputeWorldToLevel(CTransfQ &worldtolevel) const { worldtolevel = cachedworldtolevel; }
}

namespace NRadEngine {
void CncaGameSpace::ComputeLocalToLevel(CTransfQ &transf, const CNode3D &node) const {
    if (node.Ancestor(level))
        transf = CNode3D::ComputeLocalToHigherTransfQ(level, &node);
    else
        transf = CTransfQ::Combine(CNode3D::ComputeLocalToWorldTransfQ(&node), CNode3D::ComputeWorldToLocalTransfQ(level));
}
}

namespace NRadEngine {
void CncaGameSpace::ComputeLevelToLocal(CTransfQ &transf, const CNode3D &node) const {
    if (node.Ancestor(level))
        transf = CNode3D::ComputeHigherToLocalTransfQ(level, &node);
    else
        transf = CTransfQ::Combine(CNode3D::ComputeLocalToWorldTransfQ(&node), CNode3D::ComputeWorldToLocalTransfQ(level)).Inverse();
}
}

namespace NRadEngine {
void CncaGameSpace::ComputeParentToLevel(CTransfQ &transf, const CNode3D &node) const {
    if (node.Ancestor(level))
        transf = CNode3D::ComputeParentToHigherTransfQ(level, &node);
    else
        transf = CTransfQ::Combine(CNode3D::ComputeParentToWorldTransfQ(&node), CNode3D::ComputeWorldToLocalTransfQ(level));
}
}

namespace NRadEngine {
void CncaGameSpace::ComputeLevelToParent(CTransfQ &transf, const CNode3D &node) const {
    if (node.Ancestor(level))
        transf = CNode3D::ComputeHigherToParentTransfQ(level, &node);
    else
        transf = CTransfQ::Combine(CNode3D::ComputeParentToWorldTransfQ(&node), CNode3D::ComputeWorldToLocalTransfQ(level)).Inverse();
}
}

namespace NRadEngine {

void CncaGameSpace::SendComponentEvent(CSymbol64 name, SActor actor, CSymbol64 component) {
    SComponentEvent evt;
    evt.name = name;
    evt.component = component;
    evt.gamespace = levelname;
    if (actor.Valid()) {
        evt.actor = ActorName(actor);
        evt.nodeid = ActorNodeID(actor);
        evt.poolidx = actor.poolidx;
    }
    SendComponentEvent(evt);
}
void CncaGameSpace::SendComponentEvent(const SComponentEvent &evt) { SendEvent<SComponentEvent>(evt, evt.name); }
}

namespace NRadEngine {
void CncaGameSpace::SendComponentEventGlobal(CSymbol64 name, SActor actor, CSymbol64 component) {
    SComponentEvent evt;
    evt.name = name;
    evt.component = component;
    evt.gamespace = levelname;
    if (actor.Valid()) {
        evt.actor = ActorName(actor);
        evt.nodeid = ActorNodeID(actor);
        evt.poolidx = actor.poolidx;
    }
    SendComponentEventGlobal(evt);
}
}

namespace NRadEngine {
void CncaGameSpace::SendComponentEventGlobal(const SComponentEvent &evt) {
    for (unsigned __int64 i = 0; i < game->NumGameSpaces(); ++i) {
        CncaGameSpace *gs = game->GameSpace(i);
        gs->SendComponentEvent(evt);
    }
}
}

namespace NRadEngine {
const CClock *CncaGameSpace::GlobalClock() const { return CGlobal<CClock>::Instance(); }
}

namespace NRadEngine {
unsigned __int64 CncaGameSpace::FrameNumber() const { return game->framecount; }
}

namespace NRadEngine {

void CncaGameSpace::LoadLevelSet(const CLevelLoadSet &levels) {
    CLevelLoadSet modified = levels;
    SetAsLoader(modified);
    game->LoadLevelSet(modified);
}
}

namespace NRadEngine {
void CncaGameSpace::PushLevelSet(const CLevelLoadSet &levels) {
    CLevelLoadSet modified = levels;
    SetAsLoader(modified);
    game->PushLevelSet(levels);
}
}

namespace NRadEngine {
void CncaGameSpace::PopLevelSet() { game->PopLevelSet(); }
}

namespace NRadEngine {
unsigned int CncaGameSpace::LoadingLevels() const { return game->LoadingLevels(); }
}

namespace NRadEngine {
unsigned int CncaGameSpace::LoadingActiveLevels() const { return game->LoadingActiveLevels(); }
}

namespace NRadEngine {
unsigned int CncaGameSpace::LookupSceneSetSet(CSymbol64 name) const {
    if (level != nullptr && level->Model() != nullptr) return level->Model()->Scene().Data().Sets().LookupSet(name);
    return 0xffffffff;
}
}

namespace NRadEngine {
unsigned int CncaGameSpace::LookupSceneSetGroup(CSymbol64 name) const {
    if (level != nullptr && level->Model() != nullptr) return level->Model()->Scene().Data().Sets().LookupGroup(name);
    return 0xffffffff;
}
}

namespace NRadEngine {
unsigned int CncaGameSpace::GetSceneSetActiveViewportMask(unsigned __int64 bit) const {
    if (level != nullptr && level->Model() != nullptr) return level->Model()->Scene().SceneSets().GetActiveViewportMask((unsigned int)bit);
    return 0;
}
}

namespace NRadEngine {
void CncaGameSpace::LockSceneSet(unsigned int set) {
    if (level && level->Model())
        level->Model()->Scene().LockSet(set);
}
}

namespace NRadEngine {
void CncaGameSpace::UnlockSceneSet(unsigned int set) {
    if (level && level->Model())
        level->Model()->Scene().UnlockSet(set);
}
}

namespace NRadEngine {
unsigned int CncaGameSpace::IsSceneSetLocked(unsigned int index) const {
    if (level != nullptr && level->Model() != nullptr)
        return level->Model()->Scene().IsSetLocked(index);
    return 0;
}
}

namespace NRadEngine {
void CncaGameSpace::ForceActivateSceneSetGroup(unsigned int a, unsigned int b) {
  if (level && level->model) level->model->scene.ForceActivateGroup(a, b);
}
}

namespace NRadEngine {
void CncaGameSpace::ForceActivateSceneSet(unsigned int set, unsigned int exclusive, unsigned int viewports) {
    if (level && level->Model())
        level->Model()->Scene().ForceActivateSet(set, exclusive, viewports);
}
}

namespace NRadEngine {
void CncaGameSpace::ForceDeactivateSceneSetGroup(unsigned int a, unsigned int b) {
  if (level && level->model) level->model->scene.ForceDeactivateGroup(a, b);
}
}

namespace NRadEngine {
void CncaGameSpace::ForceDeactivateSceneSet(unsigned int set, unsigned int exclusive, unsigned int viewports) {
    if (level && level->Model())
        level->Model()->Scene().ForceDeactivateSet(set, exclusive, viewports);
}
}

namespace NRadEngine {
void CncaGameSpace::ActivateSceneSetGroup(unsigned int a, unsigned int b) {
  if (level && level->model) level->model->scene.ActivateGroup(a, b);
}
}

namespace NRadEngine {
void CncaGameSpace::ActivateSceneSet(unsigned int set, unsigned int exclusive, unsigned int viewports) {
    if (level && level->Model())
        level->Model()->Scene().ActivateSet(set, exclusive, viewports);
}
}

namespace NRadEngine {
void CncaGameSpace::DeactivateSceneSetGroup(unsigned int a, unsigned int b) {
  if (level && level->model) level->model->scene.DeactivateGroup(a, b);
}
}

namespace NRadEngine {
void CncaGameSpace::DeactivateSceneSet(unsigned int set, unsigned int exclusive, unsigned int viewports) {
    if (level && level->Model())
        level->Model()->Scene().DeactivateSet(set, exclusive, viewports);
}
}

namespace NRadEngine {
void CncaGameSpace::SetLightEnabled(CSymbol64 name, unsigned int enabled, unsigned int hex) { level->Scene()->SetLightEnabled(name, enabled, hex); }
}

namespace NRadEngine {
void CncaGameSpace::SetLightColor(CSymbol64 name, C3Vector color, unsigned int hex) { level->Scene()->SetLightColor(name, color, hex); }
}

namespace NRadEngine {
void CncaGameSpace::SetLightIntensity(CSymbol64 name, float intensity, unsigned int hex) { level->Scene()->SetLightIntensity(name, intensity, hex); }
}

namespace NRadEngine {
void CncaGameSpace::SetLightAttenuation(CSymbol64 name, float atten, unsigned int hex) { level->Scene()->SetLightAttenuation(name, atten, hex); }
}

namespace NRadEngine {
void CncaGameSpace::FadeLights(CSymbol64 setname, unsigned int fadein, float fadetime) { level->Scene()->FadeLightsInSceneSet(setname, fadein, fadetime); }
}

namespace NRadEngine {
void CncaGameSpace::ApplyLevelFullScreenEffects() {
    CGlobal<CEngine> engine(0);
    game->SetMostRecentLevelFSSettings(LevelFSEffectsSettings());
    OutputError(level->SetGlobalEffects(*engine.Instance()), NWriteLog::eError);
}
}

namespace NRadEngine {
void CncaGameSpace::SetFullScreenExposure(float exposure) {
    CGlobal<CGFullScreenEffectSettings> effects(0);
    if (effects.Valid())
        effects->exposure.exposure = exposure;
}
}

namespace NRadEngine {
void CncaGameSpace::SetFullScreenBloom(float bloom) {
    CGlobal<CGFullScreenEffectSettings> effects(0);
    if (effects.Valid())
        effects->bloom.magnitude = bloom;
}
}

namespace NRadEngine {
void CncaGameSpace::SetFullScreenTint(C3Vector tint, float saturation) {
    CGlobal<CGFullScreenEffectSettings> effects(0);
    if (effects.Valid()) {
        effects->screentint.tint = CColor3f(tint);
        effects->screentint.saturation = saturation;
    }
}
}

namespace NRadEngine {
void CncaGameSpace::SetFullScreenGrading(C3Vector offsetlow, C3Vector offsetmid, C3Vector offsethigh, float offsetcenter) {
    CGlobal<CGFullScreenEffectSettings> effects(0);
    if (effects.Valid()) {
        effects->screentint.offsetlow = CColor3f(offsetlow);
        effects->screentint.offsetmid = CColor3f(offsetmid);
        effects->screentint.offsethigh = CColor3f(offsethigh);
        effects->screentint.offsetcenter = offsetcenter;
    }
}
}

namespace NRadEngine {
void CncaGameSpace::SetFullScreenFoliageAnimationIntensity(float intensity) {
    CGlobal<CGFullScreenEffectSettings> effects(0);
    if (effects.Valid())
        effects->ambient.foliageanimationintensity = intensity;
}
}

namespace NRadEngine {
const SShapeLists &CncaGameSpace::ShapeLists() const { return level->Scene()->ShapeLists(); }
}

namespace NRadEngine {
unsigned __int64 CncaGameSpace::NumNodeGraphs() const {
    unsigned __int64 num = 0;
    if (Dynamic())
        return nodegraphs.Used();
    if (level != nullptr && level->Scene() != nullptr)
        ++num;
    if (levelinstance != nullptr)
        num += levelinstance->RadSources().Used();
    return num;
}
}

namespace NRadEngine {
void CncaGameSpace::NodeGraphs(CTable<const SNodeGraph *> &graphs) const {
    if (Dynamic()) {
        graphs.Append(nodegraphs);
        return;
    }
    if (level && level->Scene())
        graphs.Grow(&level->Scene()->NodeGraph());
    if (levelinstance) {
        const CTableXT<CRadSourceInstance> &radsources = levelinstance->RadSources();
        for (unsigned __int64 i = 0, numradsources = radsources.Used(); i < numradsources; ++i) {
            const CRadSourceInstance &radsource = radsources[i];
            graphs.Grow(&radsource->Data().nodegraph);
        }
    }
}
}

namespace NRadEngine {
unsigned int CncaGameSpace::IsSubActor(SActor subactor, SActor mainactor) const {
    CSymbol64 subnodeid = ActorNodeID(subactor);
    CSymbol64 mainnodeid = ActorNodeID(mainactor);
    CTable<const SNodeGraph *> graphs;
    graphs.Setup(CMemParmsT<unsigned __int64>(NumNodeGraphs(), 0, CThreadData<CStackAllocator, 0>::Instance()));
    NodeGraphs(graphs);
    for (unsigned __int64 i = 0; i < graphs.Used(); ++i) {
        if (graphs[i]->Contains(subnodeid) && graphs[i]->Contains(mainnodeid)) {
            CSymbol64 curnodeid = subnodeid;
            while (curnodeid != kEmptySymbol) {
                if (curnodeid == mainnodeid)
                    return 1;
                curnodeid = graphs[i]->Parent(curnodeid);
            }
        }
    }
    return 0;
}
}

namespace NRadEngine {
unsigned int CncaGameSpace::LevelHasPortals() const {
    unsigned int ret = 0;
    if (levelinstance && levelinstance->Resource()) {
        const SGameLevelData &leveldata = levelinstance->Resource()->Data();
        ret = leveldata.enterportals.Used() + leveldata.exitportals.Used() > 0;
    }
    return ret;
}
}

namespace NRadEngine {
void CncaGameSpace::EnableActor(SActor actor) {
    RAD_ASSERT(actor.idx < actordata->ActorCount());
    if (actor.poolidx != 0xffff) {
        if (pooldisabled[actor.idx].False(actor.poolidx))
            return;
        pooldisabled[actor.idx].Clear(actor.poolidx);
    } else {
        if (actordisabled.False(actor.idx))
            return;
        actordisabled.Clear(actor.idx);
    }
    const CComponentSystemPriorities &enablepriorities = game->ComponentSystemEnablePriorities();
    const unsigned int numcompsys = uint32_(compsysmap.Used());
    CMemParmsT<unsigned __int64> sortmp(numcompsys, 0, CThreadData<CStackAllocator, 0>::Instance());
    CSimpleTable<unsigned int> priorities(sortmp);
    CSimpleTable<unsigned int> indices(sortmp);
    CSimpleTable<unsigned int> sortedindices(sortmp);
    priorities.GrowAll();
    indices.GrowAll();
    sortedindices.GrowAll();
    for (unsigned int i = 0; i < numcompsys; ++i) {
        const unsigned int priority = enablepriorities.Priority(compsysmap.GetValue(i)->Identity());
        priorities[i] = priority;
        indices[i] = i;
    }
    RadixSortIndices(priorities.data, indices.data, sortedindices.data, numcompsys, 0);
    SComponentID compid;
    for (unsigned int i = 0; i < numcompsys; ++i) {
        CComponentSystem *compsys = compsysmap.GetValue(sortedindices[i]);
        for (compsys->FirstActorComponent(actor, compid); compid.actor.Valid(); compsys->NextActorComponent(compid)) {
            SCompactPoolHandle hcomp = compsys->Component(compid.actor, compid.componentname);
            compsys->EnableComponent(hcomp, eEnableActor);
        }
    }
}
}

namespace NRadEngine {
void CncaGameSpace::LODEnableActor(SActor actor)
{
    const CComponentSystemPriorities &enablepriorities = game->ComponentSystemEnablePriorities();
    const unsigned int numcompsys = uint32_(compsysmap.Used());
    CMemParmsT<unsigned __int64> sortmp(numcompsys, 0, CThreadData<CStackAllocator, 0>::Instance());
    CSimpleTable<unsigned int> priorities(sortmp);
    CSimpleTable<unsigned int> indices(sortmp);
    CSimpleTable<unsigned int> sortedindices(sortmp);
    priorities.GrowAll();
    indices.GrowAll();
    sortedindices.GrowAll();
    for (unsigned int i = 0; i < numcompsys; ++i) {
        priorities[i] = enablepriorities.Priority(compsysmap[i].value->Identity());
        indices[i] = i;
    }
    RadixSortIndices(priorities.data, indices.data, sortedindices.data, numcompsys, 0);
    SComponentID compid;
    for (unsigned int i = 0; i < numcompsys; ++i) {
        CComponentSystem *compsys = compsysmap.GetValue(sortedindices[i]);
        for (compsys->FirstActorComponent(actor, compid); compid.actor.Valid(); compsys->NextActorComponent(compid)) {
            SCompactPoolHandle hcomp = compsys->Component(compid.actor, compid.componentname);
            compsys->EnableComponent(hcomp, (EComponentEnableCategory)0x20);
        }
    }
}

void CncaGameSpace::LODDisableActor(SActor actor)
{
    const CComponentSystemPriorities &disablepriorities = game->ComponentSystemDisablePriorities();
    const unsigned int numcompsys = uint32_(compsysmap.Used());
    CMemParmsT<unsigned __int64> sortmp(numcompsys, 0, CThreadData<CStackAllocator, 0>::Instance());
    CSimpleTable<unsigned int> priorities(sortmp);
    CSimpleTable<unsigned int> indices(sortmp);
    CSimpleTable<unsigned int> sortedindices(sortmp);
    priorities.GrowAll();
    indices.GrowAll();
    sortedindices.GrowAll();
    for (unsigned int i = 0; i < numcompsys; ++i) {
        priorities[i] = disablepriorities.Priority(compsysmap[i].value->Identity());
        indices[i] = i;
    }
    RadixSortIndices(priorities.data, indices.data, sortedindices.data, numcompsys, 0);
    SComponentID compid;
    for (unsigned int i = 0; i < numcompsys; ++i) {
        CComponentSystem *compsys = compsysmap.GetValue(sortedindices[i]);
        for (compsys->FirstActorComponent(actor, compid); compid.actor.Valid(); compsys->NextActorComponent(compid)) {
            SCompactPoolHandle hcomp = compsys->Component(compid.actor, compid.componentname);
            compsys->DisableComponent(hcomp, (EComponentEnableCategory)0x20);
        }
    }
}
}

namespace NRadEngine {
void CncaGameSpace::DisableActor(SActor actor) {
    RAD_ASSERT(actor.idx < actordata->ActorCount());
    if (actor.poolidx != 0xffff) {
        if (pooldisabled[actor.idx].True(actor.poolidx))
            return;
        pooldisabled[actor.idx].Set(actor.poolidx);
    } else {
        if (actordisabled.True(actor.idx))
            return;
        actordisabled.Set(actor.idx);
    }
    const CComponentSystemPriorities &disablepriorities = game->ComponentSystemDisablePriorities();
    const unsigned int numcompsys = uint32_(compsysmap.Used());
    CMemParmsT<unsigned __int64> sortmp(numcompsys, 0, CThreadData<CStackAllocator, 0>::Instance());
    CSimpleTable<unsigned int> priorities(sortmp);
    CSimpleTable<unsigned int> indices(sortmp);
    CSimpleTable<unsigned int> sortedindices(sortmp);
    priorities.GrowAll();
    indices.GrowAll();
    sortedindices.GrowAll();
    for (unsigned int i = 0; i < numcompsys; ++i) {
        const unsigned int priority = disablepriorities.Priority(compsysmap.GetValue(i)->Identity());
        priorities[i] = priority;
        indices[i] = i;
    }
    RadixSortIndices(priorities.data, indices.data, sortedindices.data, numcompsys, 0);
    SComponentID compid;
    for (unsigned int i = 0; i < numcompsys; ++i) {
        CComponentSystem *compsys = compsysmap.GetValue(sortedindices[i]);
        for (compsys->FirstActorComponent(actor, compid); compid.actor.Valid(); compsys->NextActorComponent(compid)) {
            SCompactPoolHandle hcomp = compsys->Component(compid.actor, compid.componentname);
            compsys->DisableComponent(hcomp, eEnableActor);
        }
    }
}
}

namespace NRadEngine {
void CncaGameSpace::Translate(const C3Vector &translation) {
    if (levelinstance && levelinstance->Resource() && levelinstance->Resource()->Data().IgnoreTranslate())
        return;
    level->Translate(translation);
    cachedleveltoworld = CNode3D::ComputeLocalToWorldTransfQ(level);
    cachedworldtolevel = cachedleveltoworld.Inverse();
    for (unsigned __int64 i = 0; i < compsysmap.Used(); ++i) {
        CComponentSystem *compsys = compsysmap.GetValue(i);
        compsys->Translate(translation);
    }
}
}

namespace NRadEngine {
void CncaGameSpace::LocalTeleport(SActor actor, CTransfQ levelxf) {
    SComponentID compid;
    for (unsigned __int64 isystem = 0, iused = compsysmap.Used(); isystem < iused; ++isystem) {
        CComponentSystem *compsys = compsysmap.GetValue(isystem);
        for (compsys->FirstActorComponent(actor, compid); compid.actor.Valid(); compsys->NextActorComponent(compid))
            compsys->Teleport(compsys->Component(compid.actor, compid.componentname), levelxf);
    }
}
}

namespace NRadEngine {

void CncaGameSpace::WorldTeleport(SActor actor, CTransfQ worldxf) {
    CTransfQ worldtolevel;
    ComputeWorldToLevel(worldtolevel);
    LocalTeleport(actor, CTransfQ::Combine(worldxf, worldtolevel));
}
}

namespace NRadEngine {
void CncaGameSpace::CreateParticleEffect(CSymbol64 effect, CTransfQS transf) {
    CGlobal<CParticleEffectManager> effectmanager(0);
    CGameSpaceSelect as_(this);
    if (!physeffects.Full()) {
        physeffects.Grow(effectmanager->CreateEffect(effect, transf, level, 1));
    } else {
        do {
            NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Tried to create particle effect %s in gamespace %s but table is full.", effect.String(), LevelNameStr());
        } while (0);
    }
}
}
