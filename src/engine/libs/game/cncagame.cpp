#include "engine/libs/essentials/inspect.h"
#include "engine/libs/os/utilities/csysservice.h"
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include <stddef.h>
#include "presence/cpresencefactory.h"
#include "os/csyswindow.h"
#include "os/network/csysnet.h"
#include "input/cinputdevice.h"
#include "containers/cmainargs.h"
#include "containers/cmainargsyntax.h"
#include "containers/cstring.h"
#include "containers/ctemptable.h"
#include "containers/clinearallocator.h"
#include "containers/cstackallocator.h"
#include "threading/cthreadselect.h"
#include "threading/cthreaddata.h"
#include "game/cgamespaceshutdownfiber.h"
#include "game/cgamesaveload.h"
#include "nodes/clevel.h"
#include "nodes/cphysicsnode.h"
#include "error/errormacros.h"
#include "error/cerrordb.h"
#include "environment/cenvdata.h"
#include "gs/cgtexturecache.h"
#include "archive/carchive.h"
#include "simulation/cclock.h"
#include "essentials/callocatorselect.h"
#include "audio/soundgamesyncs.h"
#include "engine/libs/events/ceventreg.h"
#include "viewer/cviewercamera.h"
#include "os/csyscompression.h"
#include "gs/cgs.h"
#include "simulation/cbvhtree.h"
#include "physics/cphsystem.h"
#include "game/cncagame.h"
#include "components/ccomponentresources.h"
#include "components/factories_componentsystems.h"
#include "game/resource/cgameresources.h"
#include "engine/libs/components/factories_componentsystems.h"
#include "engine/libs/game/resource/cgameresources.h"
#include "engine/libs/components/ccomponentresources.h"
#include "game/cgamespaceinitfiber.h"
#include "game/cncagamespace.h"
#include "essentials/callocator.h"
#include "essentials/cmemory.h"
#include "essentials/cmemorycontext.h"
#include "game/r14/r14utils/sr14gamesettings.h"
#include "archive/carchiveresource.h"
#include "io/cstreamingioprocessor.h"
#include "essentials/csymbol64.h"
#include "components/sactordata.h"
#include "game/clevelloadset.h"
#include "game/data/snodegraph.h"
#include "essentials/cglobal.h"
#include "threading/cdeferredmethodqueue.h"
#include "scene/c3dscenegraph.h"
#include "archive/carchiveinstance.h"
#include "multicore/ctaskkernel.h"
#include "multicore/ctaskscheduler.h"
#include "numerics/ctransf.h"
#include "engine/cengine.h"
#include "audio/csoundplayer.h"
#include "presence/cpresence.h"
namespace NRadEngine { class CncaGameSpace; }
namespace NRadEngine { class CMemBlock; }
namespace NRadEngine {
struct SSaveGameSpaceSaveBufferTask {
public:
    ::NRadEngine::CncaGameSpace * gs;
    ::NRadEngine::CMemBlock * savebuffer;
};
}
static_assert(sizeof(::NRadEngine::SSaveGameSpaceSaveBufferTask) == 16, "sizeof NRadEngine::SSaveGameSpaceSaveBufferTask");
static_assert(offsetof(::NRadEngine::SSaveGameSpaceSaveBufferTask, gs) == 0, "offsetof NRadEngine::SSaveGameSpaceSaveBufferTask::gs");
static_assert(offsetof(::NRadEngine::SSaveGameSpaceSaveBufferTask, savebuffer) == 8, "offsetof NRadEngine::SSaveGameSpaceSaveBufferTask::savebuffer");
#include "os/utilities/csysservice.h"
#include "gs/compute/cggpupsystemrenderer.h"
#include "gs/cgrenderer.h"
#include "game/cgamesavestream.h"
#include "io/cmemstream.h"
#include "essentials/ccomputesizestream.h"
#include "physics/cphzone.h"
#include "nodes/ccameranode.h"
#include "scene/ccanvasdisplay.h"
#include "numerics/cmath.h"
#include "profile/ctimer.h"
#include "os/thread/csysthread.h"
#include "error/cerrmsg.h"
#include "gs/data/cgfullscreeneffectsettings.h"
#include "components/ccomponentsystempriorities.h"
namespace NRadEngine {
static const CSymbol64 kNoSaves[7] = {
    RAD_SYM("mpl_tut_master"), RAD_SYM("tut_hands"), RAD_SYM("tut_movement"), RAD_SYM("tut_microthrusters"),
    RAD_SYM("tut_boost"), RAD_SYM("tut_air_brake"), RAD_SYM("mnu_credits"),
};
}

namespace NRadEngine {
int CncaGame::PreprocessCommandLine() {
    CMainArgSyntax syntaxobj;
    BuildCmdLineSyntaxDefinitions(syntaxobj);
    if (int erval = syntaxobj.ValidateMainArgs(args))
        return erval;

    if (args->ArgValid("-crash")) {
        *(int *)NULL = 1;
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%u", 1); } while (0);
    }

    if (args->ArgValid("-noaudio"))
        flags.Set(0x8000);
    if (args->ArgValid("-speakersetup")) {
        const char *speakersetup = NULL;
        if (int erval = args->GetParameter("-speakersetup", speakersetup, 0))
            return erval;
        CString _speakersetup(speakersetup, 0, CMemParmsT<unsigned __int64>());
        if (_speakersetup == "stereo")
            flags.Set(0x10000);
        else if (_speakersetup == "5point1")
            flags.Set(0x20000);
    }
    if (args->ArgValid("-panningrule")) {
        const char *panningrule = NULL;
        if (int erval = args->GetParameter("-panningrule", panningrule, 0))
            return erval;
        CString _panningrule(panningrule, 0, CMemParmsT<unsigned __int64>());
        if (_panningrule == "speakers")
            flags.Set(0x40000);
        else if (_panningrule == "headphones")
            flags.Set(0x80000);
    }
    if (args->ArgValid("-defaultports"))
        flags.Set(0x100000);

    if (args->ArgValid("-datadir")) {
        if (int erval = args->GetParameter("-datadir", datadir, 0))
            return erval;
    } else {
        datadir = "_data";
    }

    if (args->ArgValid("-nosymbollookup"))
        flags.Set(0x200000000);
    unsigned int notexturestreaming = 0;
    notexturestreaming = notexturestreaming || flags.True(0x800000);
    CGTextureCache::EnableTextureStreaming(!notexturestreaming, 0);
    if (args->ArgValid("-fullscreen"))
        flags.Set(0x8000000);

    if (args->ArgValid("-display")) {
        if (int erval = args->GetParameterAsUInt32("-display", displayidx, 0))
            return erval;
        if (displayidx > 0)
            --displayidx;
    }
    if (args->ArgValid("-adapter")) {
        if (int erval = args->GetParameterAsUInt32("-adapter", adapteridx, 0))
            return erval;
    }
    if (args->ArgValid("-fullscreen_res")) {
        if (int erval = args->GetParameterAsUInt32("-fullscreen_res", fswidth, 0))
            return erval;
        if (int erval = args->GetParameterAsUInt32("-fullscreen_res", fsheight, 1))
            return erval;
    }
    return 0;
}
}

namespace NRadEngine {
int CncaGame::ProcessCommandLine() {
    CMainArgSyntax syntax;
    BuildCmdLineSyntaxDefinitions(syntax);
    RAD_RETURN_ON_ERROR(syntax.ValidateMainArgs(args));
    if (args->ArgValid("-help"))
        syntax.PrintHelpInfo();
    return 0;
}
}

namespace NRadEngine {
void CncaGame::BuildCmdLineSyntaxDefinitions(CMainArgSyntax &syntaxobj) const {
    syntaxobj.AddArgSyntax("-crash", 0, 0, 0);
    syntaxobj.AddArgHelpString("-crash", "Force .exe to crash");
    syntaxobj.AddArgSyntax("-level", 1, 1, 0);
    syntaxobj.AddParamToArg("-level", "level_name");
    syntaxobj.AddArgHelpString("-level", "Load a level to run");
    syntaxobj.AddArgSyntax("-startlevel", 1, 1, 0);
    syntaxobj.AddParamToArg("-startlevel", "level_name");
    syntaxobj.AddArgHelpString("-startlevel", "Load a level to run");
    syntaxobj.AddArgSyntax("-checkpoint", 1, 1, 0);
    syntaxobj.AddParamToArg("-checkpoint", "checkpoint_name");
    syntaxobj.AddArgHelpString("-checkpoint", "Active checkpoint to load into");
    syntaxobj.AddArgSyntax("-startcheckpoint", 1, 1, 0);
    syntaxobj.AddParamToArg("-startcheckpoint", "checkpoint_name");
    syntaxobj.AddArgHelpString("-startcheckpoint", "Active checkpoint to load into");
    syntaxobj.AddArgSyntax("-nolevelloads", 0, 0, 0);
    syntaxobj.AddArgHelpString("-nolevelloads", "Prohibit level loads");
    syntaxobj.AddArgSyntax("-noaudio", 0, 0, 0);
    syntaxobj.AddArgHelpString("-noaudio", "Disable audio");
    syntaxobj.AddArgSyntax("-speakersetup", 1, 1, 0);
    syntaxobj.AddParamToArg("-speakersetup", "speaker_setup");
    syntaxobj.AddArgHelpString("-speakersetup", "Speaker setup (stereo/5point1)");
    syntaxobj.AddArgSyntax("-panningrule", 1, 1, 0);
    syntaxobj.AddParamToArg("-panningrule", "panning_rule");
    syntaxobj.AddArgHelpString("-panningrule", "Panning rule (speakers/headphones)");
    syntaxobj.AddArgSyntax("-defaultports", 0, 0, 0);
    syntaxobj.AddArgHelpString("-defaultports", "Turns off dynamic ports for Wwise");
    syntaxobj.AddArgSyntax("-datadir", 1, 1, 0);
    syntaxobj.AddParamToArg("-datadir", "data_dir");
    syntaxobj.AddArgHelpString("-datadir", "Set an alternative to _data to load data from");
    syntaxobj.AddArgSyntax("-nosymbollookup", 0, 0, 0);
    syntaxobj.AddArgHelpString("-nosymbollookup", "Do not use symbol lookup");
    syntaxobj.AddArgSyntax("-fullscreen", 0, 0, 0);
    syntaxobj.AddArgHelpString("-fullscreen", "Starts the game in fullscreen mode");
    syntaxobj.AddArgSyntax("-display", 1, 1, 0);
    syntaxobj.AddArgHelpString("-display", "Specifies the index of the display used for fullscreen mode");
    syntaxobj.AddArgSyntax("-adapter", 1, 1, 0);
    syntaxobj.AddArgHelpString("-adapter", "Specifies the index of the GPU to use");
    syntaxobj.AddArgSyntax("-fullscreen_res", 2, 2, 0);
    syntaxobj.AddArgHelpString("-fullscreen_res", "Sets the target fullscreen resolution");
}
}

namespace NRadEngine {
template <>
void CLockFreeQueue<CncaGame::SGameExclusiveUpdate>::Attach(void *mem, unsigned __int64 count)
{
    Setup();
}

int CncaGame::Initialize()
{
    int erval = InitEngine();
    if (erval)
        return erval;
    erval = InitFactories();
    if (erval)
        return erval;
    erval = InitGameData();
    if (erval)
        return erval;

    methodqueue.Initialize(maxdeferredcalls, methodqueuesize, CMemoryContext::System());
    CDeferredMethodSetInvokeImmediate dmqimmediate_(methodqueue);

    void *mem = CMemoryContext::CurrentPtr()->AllocAligned(64, 0x400);
    exclusiveupdatequeue.datacount = 0x10;
    exclusiveupdatequeue.data = static_cast<CLockFreeQueue<CncaGame::SGameExclusiveUpdate>::SNode *>(mem);
    exclusiveupdatequeue.Attach(mem, 0x10);

    actorexchange.Initialize();
    actorexchange.game = this;

    erval = InitSaveLoad();
    if (erval)
        return erval;
    erval = InitCameras();
    if (erval)
        return erval;
    erval = InitEvents();
    if (erval)
        return erval;
    erval = InitScriptNodes();
    if (erval)
        return erval;
    erval = InitComponentResourceLoadCallbacks();
    if (erval)
        return erval;
    erval = InitComponentPriorities();
    if (erval)
        return erval;
    erval = InitCreateGamespaces();
    if (erval)
        return erval;
    if (flags.False_(32)) {
        erval = InitUI();
        if (erval)
            return erval;
    }
    return InitProfilerUI();
}
}

namespace NRadEngine {
int CncaGame::Shutdown() {
    flags.Set(0x400);
    exclusiveupdatequeue.Shutdown();
    methodqueue.SetInvokeImmediate();
    int erval = ShutdownGamespaces();
    if (erval)
        return erval;
    actorexchange.Shutdown();
    erval = ShutdownUI();
    if (erval)
        return erval;
    erval = ShutdownProfilerUI();
    if (erval)
        return erval;
    erval = ShutdownEvents();
    if (erval)
        return erval;
    erval = ShutdownCameras();
    if (erval)
        return erval;
    erval = ShutdownSaveLoad();
    if (erval)
        return erval;
    erval = ShutdownGameData();
    if (erval)
        return erval;
    erval = ShutdownFactories();
    if (erval)
        return erval;
    if (CGlobal<CEngine>::Instance()->SoundSystem())
        CGlobal<CEngine>::Instance()->SoundSystem()->StopAll(CSoundSymbol(0u), 0.0f);
    CThreadSelect<CArchive, 1>::SelectInstance(NULL);
    erval = ShutdownEngine();
    if (erval)
        return erval;
    methodqueue.ClearInvokeImmediate();
    methodqueue.Shutdown();
    return 0;
}
}

namespace NRadEngine {
int CncaGame::ConfigureEngine(CEngineConfig &config) {
    CiQuad extents(0, 0, 1536, 864);
    unsigned int sections = 0x135;
    if (!flags.True(0x8000))
        sections |= 2;
    config.extents = extents;
    config.sections = CFlagsT<unsigned int, 1>(sections);
    config.soundbank = RAD_SYM("init_rad14");
    config.numviews = 1;
    config.flags.Set(2);
    if (flags.True(0x8000))
        config.sections.Clear(2);
    if (flags.True(0x10000))
        config.soundengineconfig.Set(1);
    else if (flags.True(0x20000))
        config.soundengineconfig.Set(2);
    if (flags.True(0x40000))
        config.soundengineconfig.Set(4);
    else if (flags.True(0x80000))
        config.soundengineconfig.Set(8);
    if (flags.True(0x100000))
        config.soundengineconfig.Set(0x10);
    config.datadir = datadir;
    config.flags.Set(0x20);
    if (adapteridx != (unsigned int)-1)
        config.renderconfig.adapteridx = adapteridx;
    if (displayidx != (unsigned int)-1)
        config.displayidx = displayidx;
    if (fswidth)
        config.targetfswidth = fswidth;
    if (fsheight)
        config.targetfsheight = fsheight;
    config.flags.SetTo(0x200, flags.False(0x200000000));
    return 0;
}
}

namespace NRadEngine {
int CncaGame::InitEngine() {
    CEngineConfig config(CiQuad(0), CFlagsT<unsigned int, 1>(0x195));
    if (!CGlobal<CPresenceFactory>::Instance())
        CGlobal<CPresenceFactory> presencefactory(RAD_NEW(CPresenceFactory)());
    RAD_RETURN_ON_ERROR(ConfigureEngine(config));
    const unsigned int renderdisabled = config.sections.False(1);
    flags.SetTo(0x100000000, renderdisabled);
    {
        CSystemAllocatorSelect s_;
        CGlobal<CEngine>::InitData(RAD_NEW_IN_(CMemoryContext::System(), CEngine)());
    }
    CGlobal<CEngine> engine(0);
    if (!renderdisabled)
        displayhandle = CSysWindow::Create(appname, CQuad(config.extents), 0);
    clock = RAD_NEW(CClock)();
    SetMaxElapsedUS(0x1046a);
    RAD_RETURN_ON_ERROR(CSysNet::Initialize());
    RAD_RETURN_ON_ERROR(engine->Initialize(config, displayhandle));
    archiveloader = CGlobal<CArchiveLoader>::Instance();
    return 0;
}
}

namespace NRadEngine {
int CncaGame::ShutdownEngine() {
    RAD_DELETE(CGlobal<CClock>::Instance());
    clock = CGlobal<CClock>(0);
    CPresence::ProcessDeathLists((unsigned __int64)-1);
    CGlobal<CEngine> engine(0);
    engine->Shutdown();
    {
        CSystemAllocatorSelect s_;
        CGlobal<CEngine>::ShutdownData();
    }
    CSysNet::Shutdown();
    CGlobal<CEngine>::UnselectInstance();
    CSysWindow::Destroy(displayhandle);
    if (CGlobal<CPresenceFactory>::Instance()) {
        RAD_DELETE(CGlobal<CPresenceFactory>::Instance());
        CGlobal<CPresenceFactory>::UnselectInstance();
    }
    return 0;
}
}

namespace NRadEngine {
int CncaGame::InitFactories() {
#ifdef LEQ_ANDROID
    LEQ_ZONE("init factories");
#endif
    CComponentResources::InstallFactories();
    CGameResources::InstallFactories();
    CComponentSystems::InstallFactories();
    componentdatareg.InstallFactories();
    return 0;
}
}

namespace NRadEngine {
int NRadEngine::CncaGame::ShutdownFactories() {
    ::NRadEngine::CComponentSystems::UninstallFactories();
    ::NRadEngine::CGameResources::UninstallFactories();
    ::NRadEngine::CComponentResources::UninstallFactories();
    componentdatareg.UninstallFactories();
    return 0;
}
}

namespace NRadEngine {
int CncaGame::ShutdownGameData() {
    if (gamedataarchive && gamedataarchive->Loaded()) {
        OutputError(gamedataarchive->UnloadAndShutdown(), NWriteLog::eError);
        CAllocator *prevallocator = CMemoryContext::CurrentPtr();
        CMemoryContext::SetCurrent(CMemoryContext::CurrentPtr());
        CMemoryContext::CurrentPtr()->Free(CMemory::Destruct(gamedataarchive));
        CMemoryContext::SetCurrent(prevallocator);
    }
    gamedataarchive = NULL;
    return 0;
}
}

namespace NRadEngine {
int CncaGame::InitCameras() {
    viewercammgr = RAD_NEW(CViewerCameraMgr);
    viewercammgr->UseFreeCam(1.0f);
    CViewerCamera &camera = viewercammgr->Camera(0);
    camera.SetProjection(0.942477822f, 1.0f, 0.1f, 350.0f);
    camera.SetPos(C3Vector(0.0f, 3.0f, 12.5f));
    CQuaternion q;
    q.FromAngleAxis(3.14159274f, C3Vector::unity);
    camera.SetRot(q);
    return 0;
}
}

namespace NRadEngine {
int CncaGame::ShutdownCameras()
{
    CAllocator &old___ = CMemoryContext::Current();
    CMemoryContext::SetCurrent(&CMemoryContext::Current());
    CAllocator &ad_ = CMemoryContext::Current();
    ad_.Free(CMemory::Destruct(viewercammgr));
    CMemoryContext::SetCurrent(&old___);
    viewercammgr = NULL;
    return 0;
}
}

namespace NRadEngine {
int CncaGame::InitEvents() {
    CEventReg *events = RAD_NEW(CEventReg);
    eventreg = CGlobal<CEventReg>(events);
    CGlobal<CEventReg>::SelectInstance(events);
    return 0;
}
}

namespace NRadEngine {
int CncaGame::ShutdownEvents() {
    RAD_DELETE(CGlobal<CEventReg>::Instance());
    CGlobal<CEventReg>::UnselectInstance();
    return 0;
}
}

namespace NRadEngine {
void InstallComponentScriptNodeBindings();

int CncaGame::InitScriptNodes() {
#ifdef LEQ_ANDROID
    LEQ_ZONE("init script nodes");
#endif
    InstallComponentScriptNodeBindings();
    return 0;
}
}
namespace NRadEngine {
int CncaGame::ShutdownScriptNodes() { return 0; }
}

namespace NRadEngine {
int CncaGame::InitSaveLoad() {
    saveload = RAD_NEW(CGameSaveLoad);
    saveload->SetGame(this);
    pendingsavefilename.SPrintF("savefile");
    flags.Clear(1);
    flags.Clear(2);
    flags.Clear(0x2000);
    savedframe = (unsigned __int64)-1;
    saveloaderror = 0;
    saveloadtaskgroup = nullptr;
    saveloadcb = nullptr;
    return 0;
}
}

namespace NRadEngine {
int CncaGame::ShutdownSaveLoad() {
    if (saveload != NULL) {
        CAllocator *prevallocator = CMemoryContext::CurrentPtr();
        CMemoryContext::SetCurrent(CMemoryContext::CurrentPtr());
        CMemoryContext::CurrentPtr()->Free(CMemory::Destruct(saveload));
        CMemoryContext::SetCurrent(prevallocator);
    }
    saveload = NULL;
    savedframe = (unsigned __int64)-1;
    saveloaderror = 0;
    saveloadtaskgroup = NULL;
    saveloadcb = NULL;
    return 0;
}
}

namespace NRadEngine {
int CncaGame::InitComponentResourceLoadCallbacks() {
    RAD_RETURN_ON_ERROR(CComponentResources::InstallLoadCallbacks(componentresourceloadcbs));
    return 0;
}
}

namespace NRadEngine {
void InstallComponentSystemShutdownPriorities(CComponentSystemPriorities &);
void InstallComponentSystemEnablePriorities(CComponentSystemPriorities &);
void InstallComponentSystemDisablePriorities(CComponentSystemPriorities &);
void InstallComponentSystemSaveLoadPriorities(CComponentSystemPriorities &);

int CncaGame::InitComponentPriorities() {
    InstallComponentSystemShutdownPriorities(compsysshutdownpriorities);
    InstallComponentSystemEnablePriorities(compsysenablepriorities);
    InstallComponentSystemDisablePriorities(compsysdisablepriorities);
    InstallComponentSystemSaveLoadPriorities(compsyssaveloadpriorities);
    return 0;
}
}

namespace NRadEngine {
int CncaGame::InitCreateGamespaces() {
#ifdef LEQ_ANDROID
    LEQ_ZONE("init game spaces");
#endif
    gamespaceinit.Setup(CMemParmsT<unsigned __int64>(32, 0));
    gamespaceshutdown.Setup(CMemParmsT<unsigned __int64>(32, 0));
    gamespaces.Setup(CMemParmsT<unsigned __int64>(32, 0));
    disabledgamespaces.Setup(CMemParmsT<unsigned __int64>(32, 0));
    levelset.Setup(CMemParmsT<unsigned __int64>(32, 0));
    levelsetstack.Setup(CMemParmsT<unsigned __int64>(16, 8), 0);
    if (startlevel != kEmptySymbol) {
        SLevelLoad desc(startlevel, 0, C3Vector::realmax);
        CreateGameSpace(desc, 1, -1.0f);
    }
    return 0;
}
}

namespace NRadEngine {
int CncaGame::ShutdownGamespaces() {
    SetAllInvokeImmediate();
    alreadyloadedlevels.RemoveAll();
    requiredlevels.RemoveAll();
    for (__int64 i = gamespaceinit.Used() - 1; i >= 0; --i) {
        CGameSpaceInitFiber *gsinit = gamespaceinit[i];
        if (gsinit->Started())
            continue;
        CncaGameSpace *gamespace = gsinit->gamespace;
        levelset.FindAndRemove(SLevelLoad(gsinit->levelname, 0, C3Vector::realmax));
        gamespaceinit.Remove(i, 1);
        RAD_DELETE_IN_(CMemoryContext::System(), gsinit);
        CAllocator *alloc = gamespace->Allocator();
        {
            CAllocatorSelect as_(alloc);
            gamespace->MethodQueue().SetInvokeImmediate();
            gamespace->Shutdown();
            RAD_DELETE_IN_(*alloc, gamespace);
        }
        RAD_DELETE_IN_(CMemoryContext::System(), alloc);
    }
    while (gamespaceinit.Used() > 0) {
        UpdateGameSpaceInit();
        CGlobal<CStreamingIOProcessor>(0)->Update();
    }
    while (gamespaces.Used() > 0)
        DisableGameSpace(gamespaces.GetValue(0));
    while (disabledgamespaces.Used() > 0)
        DestroyGameSpace(disabledgamespaces.GetValue(0), 1);
    while (gamespaceshutdown.Used() > 0) {
        UpdateGameSpaceShutdown();
        CGlobal<CStreamingIOProcessor>(0)->Update();
    }
    ClearAllInvokeImmediate();
    return 0;
}
}

namespace NRadEngine {
int CncaGame::InitUI() {
#ifdef LEQ_ANDROID
    LEQ_ZONE("init user interface");
#endif
    ui2.Initialize();
    RAD_RETURN_ON_ERROR(ui2.LoadFonts("engine/core/json/config/ui_font_config.json"));
    return 0;
}
}

namespace NRadEngine {
int CncaGame::ShutdownUI() {
    ui2.Shutdown();
    return 0;
}
}
namespace NRadEngine {
int CncaGame::InitProfilerUI() { return 0; }
}
namespace NRadEngine {
int CncaGame::ShutdownProfilerUI() { return 0; }
}
namespace NRadEngine {
void CncaGame::OnLevelCreate(::NRadEngine::CncaGameSpace *) {}
}
namespace NRadEngine {
void CncaGame::OnDynamicLevelCreate(::NRadEngine::CncaGameSpace *) {}
}

namespace NRadEngine {
CMemBlock &CncaGame::GameSpaceSaveBuffer(CSymbol64 name) {
    unsigned __int64 savebufferidx = gamespacesavebuffers.FindKey(name);
    if (savebufferidx == (unsigned __int64)-1) {
        gamespacesavebuffers.AddKeySorted(name);
        savebufferidx = gamespacesavebuffers.FindKey(name);
    }
    RAD_ASSERT(savebufferidx != (unsigned __int64)-1);
    return gamespacesavebuffers.GetValue(savebufferidx);
}
}
namespace NRadEngine {
void CncaGame::OnLevelLoad(::NRadEngine::CncaGameSpace *) {}
}

namespace NRadEngine {
void CncaGame::OnLevelUnload(CncaGameSpace *gs) {
    unsigned __int64 iused = gamespaceinit.Used();
    for (unsigned __int64 i = 0; i < iused; ++i) {
        CGameSpaceInitFiber *gsinit = gamespaceinit[i];
        if (gsinit->loaderlevelname == gs->LevelName() && gsinit->options.offsetmodel) {
            gsinit->options.offsetmodel = NULL;
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Level '%s' is unloading, level '%s' will not be offset", gs->LevelName().String(), gsinit->levelname.String()); } while (0);
        }
    }
}
}

namespace NRadEngine {
void CncaGame::RunLoop() {
    CGlobal<CEngine> engine(0);
    CTimer timer;
    while (!engine->ShouldExit()) {
        timer.RememberMicroSeconds();
#ifdef LEQ_ANDROID
        ::NLeq::ProfFrame();
#endif
        UpdateSaveLoad();
        if (!UpdateGameSpaceShutdown())
            UpdateGameSpaceInit();
        UpdateEndTranslation();
        UpdateClock();
        Update(0);
        Update(1);
        Update(2);
        UpdateBeginTranslation();
        Render();
        UpdateReset();
        const unsigned __int64 frametime = timer.DeltaMicroSeconds();
        if (frametime < minframetimeus)
            CSysThread::PrecisionSleep(minframetimeus - frametime);
    }
}
}

namespace NRadEngine {
void CncaGame::UpdateReset() {
    if (flags.True_(2))
        Reset();
}
}

namespace NRadEngine {
void CncaGame::UpdateSaveLoad() {
#ifdef LEQ_ANDROID
    LEQ_ZONE("save and load");
#endif
    if (flags.True(0x100) || flags.True(0x200))
        return;

    if (flags.True(1)) {
        flags.Clear(1);
        saveload->Save(pendingsavefilename.Ascii());
    }

    if (flags.True(2)) {
        flags.Clear(2);
        saveload->Load(pendingsavefilename.Ascii());
    }

    if (saveloadtaskgroup) {
        CTaskScheduler &scheduler = CThreadData<CTaskKernel, 0>::Instance_().Scheduler();
        if (scheduler.IsGroupFinished(saveloadtaskgroup)) {
            if (flags.True(8))
                FinishSaveGame();
            else if (flags.True(0x10))
                FinishLoadGame();

            if (saveloadcb) {
                saveloadcb(saveload);
                saveloadcb = nullptr;
            }

            scheduler.RemoveGroup(saveloadtaskgroup);
            saveloadtaskgroup = nullptr;
        }
    }

    saveload->Update();
}
}

namespace NRadEngine {
unsigned int CncaGame::UpdateGameSpaceShutdown() {
    if (gamespaceshutdown.Used() == 0)
        return 0;
#ifdef LEQ_ANDROID
    LEQ_ZONE("level unload");
    ::NLeq::CProfLoad loading;
#endif
    CSystemAllocatorSelect allocsel_;
    SetAllInvokeImmediate();
    unsigned int ranfiber = 0;
    for (__int64 i = gamespaceshutdown.Used() - 1; i >= 0; --i) {
        CGameSpaceShutdownFiber *gsshutdown = gamespaceshutdown[i];
        if (gsshutdown->gamespace->Child(0))
            continue;
        const float timeslice = CMath::Max(gsshutdown->timeslice, GameSpaceInitFiberDurationOverride());
        gsshutdown->RunForDuration(timeslice);
        if (gsshutdown->Complete()) {
            gamespaceshutdown.Remove(i, 1);
            RAD_DELETE(gsshutdown);
        }
        ranfiber = 1;
        break;
    }
    ClearAllInvokeImmediate();
    return ranfiber;
}
}

namespace NRadEngine {
unsigned int CncaGame::UpdateGameSpaceInit() {
    if (!gamespaceinit.Used() && flags.False(0x20))
        return 0;
#ifdef LEQ_ANDROID
    LEQ_ZONE("level load");
    ::NLeq::CProfLoad loading;
#endif
    CSystemAllocatorSelect allocsel_;
    SetAllInvokeImmediate();
    unsigned int preloadinglevelarchives = 0;
    if (flags.True(0x4000)) {
        for (__int64 i = gamespaceinit.Used() - 1; i >= 0; --i) {
            CGameSpaceInitFiber *gsinit = gamespaceinit[i];
            if (!gsinit->gamespace->LevelArchiveLoaded()) {
                preloadinglevelarchives = 1;
                break;
            }
        }
        if (!preloadinglevelarchives)
            flags.Clear(0x4000);
    }
    unsigned int ranfiber = 0;
    unsigned int initcomplete = 1;
    for (__int64 i = gamespaceinit.Used() - 1; i >= 0; --i) {
        CGameSpaceInitFiber *gsinit = gamespaceinit[i];
        if (flags.True(0x20)) {
            if (gsinit->Complete())
                continue;
            CMemBlock &savebuffer = GameSpaceSaveBuffer(gsinit->levelname);
            if (!preloadinglevelarchives && !savebuffer.Size())
                continue;
        }
        initcomplete = 0;
        if (preloadinglevelarchives && gsinit->gamespace->LevelArchiveLoaded())
            continue;
        if (gsinit->gamespace->Parent() && gsinit->gamespace->Parent()->Initializing())
            continue;
        gsinit->RunForDuration(CMath::Max(gsinit->timeslice, GameSpaceInitFiberDurationOverride()));
        if (gsinit->Failed()) {
            disabledgamespaces.InsertSorted(gsinit->gamespace->LevelName(), gsinit->gamespace);
            gamespaceinit.Remove(i, 1);
            gsinit->gamespace->AbortInitialization();
            DestroyGameSpace(gsinit->gamespace, 0);
            RAD_DELETE(gsinit);
        } else if (gsinit->Complete()) {
            if (!levelset.Contains(SLevelLoad(gsinit->gamespace->LevelName(), 0, C3Vector::realmax))) {
                disabledgamespaces.InsertSorted(gsinit->gamespace->LevelName(), gsinit->gamespace);
                gamespaceinit.Remove(i, 1);
                DestroyGameSpace(gsinit->gamespace, 0);
                RAD_DELETE(gsinit);
            } else if (flags.False(0x20)) {
                disabledgamespaces.InsertSorted(gsinit->gamespace->LevelName(), gsinit->gamespace);
                gamespaceinit.Remove(i, 1);
                CMemBlock &savebuffer = GameSpaceSaveBuffer(gsinit->gamespace->LevelName());
                if (savebuffer.Size() > 0) {
                    unsigned int loadfailed = 0;
                    loadfailed = OutputError(gsinit->gamespace->PrepareForLoad(), NWriteLog::eError);
                    if (!loadfailed)
                        loadfailed = OutputError(gsinit->gamespace->LoadGame(savebuffer), NWriteLog::eError);
                    if (loadfailed)
                        DestroyGameSpace(gsinit->gamespace, 1);
                }
                OnLevelLoad(gsinit->gamespace);
                if (!gsinit->StartDisabled())
                    EnableGameSpace(gsinit->gamespace);
                RAD_DELETE(gsinit);
            }
        }
        ranfiber = 1;
        break;
    }
    if (flags.True(0x20) && initcomplete) {
        CTable<CGameSpaceInitFiber *> completedgsinit{CMemParmsT<unsigned __int64>()};
        completedgsinit.Setup(CMemParmsT<unsigned __int64>(gamespaceinit.Used(), 0, CThreadData<CStackAllocator, 0>::Instance()));
        for (__int64 i = gamespaceinit.Used() - 1; i >= 0; --i) {
            if (gamespaceinit[i]->Complete()) {
                completedgsinit.Grow(gamespaceinit[i]);
                gamespaceinit.Remove(i, 1);
            }
        }
        for (unsigned __int64 i = 0; i < completedgsinit.Used(); ++i) {
            CGameSpaceInitFiber *gsinit = completedgsinit[i];
            disabledgamespaces.InsertSorted(gsinit->gamespace->LevelName(), gsinit->gamespace);
        }
        for (unsigned __int64 i = 0; i < completedgsinit.Used(); ++i) {
            CGameSpaceInitFiber *gsinit = completedgsinit[i];
            CMemBlock &savebuffer = GameSpaceSaveBuffer(gsinit->gamespace->LevelName());
            if (savebuffer.Size() > 0)
                OutputError(gsinit->gamespace->PrepareForLoad(), NWriteLog::eError);
        }
        for (unsigned __int64 i = 0; i < alreadyloadedlevels.Used(); ++i) {
            CSymbol64 levelname = alreadyloadedlevels[i];
            CncaGameSpace *gs = GameSpace(levelname);
            CMemBlock &savebuffer = GameSpaceSaveBuffer(levelname);
            if (gs && savebuffer.Size() > 0)
                OutputError(gs->LoadGame(savebuffer), NWriteLog::eError);
        }
        for (unsigned __int64 i = 0; i < completedgsinit.Used(); ++i) {
            CGameSpaceInitFiber *gsinit = completedgsinit[i];
            CMemBlock &savebuffer = GameSpaceSaveBuffer(gsinit->gamespace->LevelName());
            if (savebuffer.Size() > 0) {
                if (OutputError(gsinit->gamespace->LoadGame(savebuffer), NWriteLog::eError)) {
                    DestroyGameSpace(gsinit->gamespace, 0);
                    RAD_DELETE(gsinit);
                    continue;
                }
            }
            OnLevelLoad(gsinit->gamespace);
            if (!gsinit->StartDisabled())
                EnableGameSpace(gsinit->gamespace);
            RAD_DELETE(gsinit);
        }
        flags.Clear(0x20);
        alreadyloadedlevels.RemoveAll();
        ranfiber = 1;
    }
    ClearAllInvokeImmediate();
    return ranfiber;
}
}

namespace NRadEngine {
void CncaGame::UpdateEngine(unsigned __int64 type) {
    CGlobal<CEngine> engine(0);
    if (type == 0)
        engine->HeartbeatBefore(0);
    else if (type == 1)
        engine->Heartbeat();
    else if (type == 2)
        engine->HeartbeatAfter();
}
}

namespace NRadEngine {
void CncaGame::UpdateSceneGraph(unsigned __int64 phase) {
#ifdef LEQ_ANDROID
    LEQ_ZONE("simulation");
#endif
    if (phase == 0) CGlobal<CEngine, 0>::Instance()->SimulationBefore();
    else if (phase == 1) CGlobal<CEngine, 0>::Instance()->Simulation();
    else if (phase == 2) { CGlobal<CEngine, 0>::Instance()->FlattenSceneGraph(); CGlobal<CEngine, 0>::Instance()->SimulationAfter(); }
}
}

namespace NRadEngine {

void CncaGame::UpdateCameras(unsigned __int64 type) {
#ifdef LEQ_ANDROID
    LEQ_ZONE("cameras");
#endif
    if (type == 2) {
        prevcamera = CameraTransform();
        CGlobal<CEngine> engine(0);
        CCameraNode *camnode = engine->CameraNode(0);
        if (flags.False(0x10000000) && camnode) {
            CViewerCamera &cam = viewercammgr->Camera(0);
            CGDisplay *display = engine->Canvas().Display();
            cam.SetDisplay(display);
            cam.Update(1);
            camnode->SetT(cam.Transform().T());
            camnode->SetQ(cam.Transform().R());
            C2Vector displaysize(display->Size());
            camnode->SetFieldOfView(static_cast<float>(2.0 * CMath::ArcTan(CMath::Tan(static_cast<double>(cam.FovY() * 0.5f)) * displaysize.x / displaysize.y)));
            camnode->SetNearPlane(cam.NearPlane());
            camnode->SetFarPlane(cam.FarPlane());
        }
    }
}
}

namespace NRadEngine {
void CncaGame::UpdateGameSpaces(unsigned __int64 type) {
#ifdef LEQ_ANDROID
    LEQ_ZONE("game spaces");
#endif
    CTaskKernel &kernel = CThreadData<CTaskKernel, 0>::Instance_();
    CTaskScheduler &scheduler = kernel.Scheduler();
    if (type == 0 || type == 3)
        flags.Set(0x80);
    if (type == 2)
        CGlobal<CEngine>::Instance()->RootNode3D()->PullAllTransformsFromPhysics();
    for (unsigned __int64 i = 0; i < gamespaces.Used(); ++i)
        gamespaces.GetValue(i)->BeginUpdate(type);

    unsigned int updatespending = 1;
    while (updatespending) {
        updatespending = 0;
        unsigned short nextsync = 0xffff;
        for (unsigned __int64 i = 0; i < gamespaces.Used(); ++i) {
            unsigned short sync;
            updatespending |= gamespaces.GetValue(i)->QueueTasksToNextSync(sync);
            nextsync = CMath::Min(sync, nextsync);
        }
        while (updatetaskgroups.Used() && updatetaskgroups.GetKeyID(0) <= nextsync) {
            TTaskGroup *tgroup = updatetaskgroups.GetValue(0);
            kernel.SyncOnGroup(tgroup, eTaskGroupSyncGroupOnly, "<sync>");
            scheduler.RemoveGroup(tgroup);
            updatetaskgroups.Remove(0, 1);
        }
        for (unsigned __int64 i = 0; i < gamespaces.Used(); ++i)
            gamespaces.GetValue(i)->AdvanceToNextSync(nextsync);
    }

    for (unsigned __int64 i = 0; i < gamespaces.Used(); ++i)
        gamespaces.GetValue(i)->EndUpdate(type);
    for (unsigned __int64 i = 0; i < disabledgamespaces.Used(); ++i)
        disabledgamespaces.GetValue(i)->DisabledUpdate(type);
    if (type == 2 || type == 3)
        flags.Clear(0x80);
}
}

namespace NRadEngine {
void CncaGame::UpdateGame(unsigned __int64) {
#ifdef LEQ_ANDROID
    LEQ_ZONE("deferred methods");
#endif
    methodqueue.InvokeMethods();
}
}

namespace NRadEngine {
void CncaGame::UpdatePause(unsigned __int64 type) {
    unsigned int paused = flags.True(0x800);
    unsigned int pendingpause = flags.True(0x1000);
    if (paused != pendingpause)
    {
        flags.SetTo(0x800, pendingpause);
        if (pendingpause)
            PausedNotification();
        else
            UnpausedNotification();
    }
}
}

namespace NRadEngine {
void CncaGame::UpdateUI(unsigned __int64 type) {
#ifdef LEQ_ANDROID
    LEQ_ZONE("user interface");
#endif
    if (type == 1)
        ui2.Update();
}
}

namespace NRadEngine {
void CncaGame::UpdateBeginTranslation() {
    if (flags.True(0x100) && flags.False(4) && !LoadingLevels()) {
        const C3Vector &offset = pendingtranslationoffset;
        CGlobal<CPhSystem> phsys(0);
        RAD_ASSERT(phsys.Valid());
        RAD_ASSERT(phsys->Zones().Used() == 2);
        CPhZone &zone = phsys->Zone(CPhId(1));
        zone.BeginTranslateContents(offset);
        for (unsigned __int64 i = 0; i < gamespaces.Used(); ++i)
            gamespaces.GetValue(i)->Translate(offset);
        for (unsigned __int64 i = 0; i < disabledgamespaces.Used(); ++i)
            disabledgamespaces.GetValue(i)->Translate(offset);
        CGlobal<CGRenderer> renderer(0);
        RAD_ASSERT(renderer.Valid());
        for (unsigned __int64 viewportidx = 0; viewportidx < renderer->MaxViewports(); ++viewportidx)
            renderer->SetCameraCut(viewportidx, 2);
        flags.Clear(0x100);
        flags.Set(0x200);
    }
}
}

namespace NRadEngine {
void CncaGame::UpdateEndTranslation() {
    if (flags.True(0x200)) {
        CGlobal<CPhSystem> phsys(0);
        CPhZone &zone = phsys->Zone(CPhId(1));
        zone.EndTranslateContents();
        CGlobal<CGGPUPSystemRenderer> psysrenderer(0);
        RAD_ASSERT(psysrenderer.Valid());
        psysrenderer->TranslateLevel(pendingtranslationoffset);
        flags.Clear(0x200);
    }
}
}

namespace NRadEngine {
void CncaGame::ExclusiveUpdateGameSpaces() {
#ifdef LEQ_ANDROID
    LEQ_ZONE("exclusive update");
#endif
    SetAllInvokeImmediate();
    CTempArray<CncaGameSpace *, 0> updategamespaces(gamespaces.Used());
    for (unsigned __int64 i = 0; i < gamespaces.Used(); ++i)
        updategamespaces[i] = gamespaces.GetValue(i);
    for (unsigned __int64 i = 0; i < updategamespaces.Used(); ++i)
        updategamespaces[i]->ExclusiveUpdate(eExclusiveUpdatePriorityNormal);
    for (unsigned __int64 i = 0; i < updategamespaces.Used(); ++i)
        updategamespaces[i]->ExclusiveUpdate(eExclusiveUpdatePriorityLevelLoad);
    ClearAllInvokeImmediate();
}
}

namespace NRadEngine {
void CncaGame::ExclusiveUpdateGame() {
#ifdef LEQ_ANDROID
    LEQ_ZONE("exclusive update game");
#endif
    SGameExclusiveUpdate update;
    while (exclusiveupdatequeue.Dequeue(update))
        update.proxy(update.self);
}
}

namespace NRadEngine {
void CncaGame::SetAllInvokeImmediate() {
    if (invokeimmediatecount == 0) {
        methodqueue.SetInvokeImmediate();
        for (unsigned __int64 i = 0; i < gamespaces.Used(); ++i) {
            CncaGameSpace *gs = gamespaces.GetValue(i);
            invokeimmediategamespaces.Grow(gs->LevelName());
            gs->MethodQueue().SetInvokeImmediate();
        }
        for (unsigned __int64 i = 0; i < disabledgamespaces.Used(); ++i) {
            CncaGameSpace *gs = disabledgamespaces.GetValue(i);
            invokeimmediategamespaces.Grow(gs->LevelName());
            gs->MethodQueue().SetInvokeImmediate();
        }
        CGS::SetInvokeImmediate();
    }
    ++invokeimmediatecount;
}
}

namespace NRadEngine {
void CncaGame::ClearAllInvokeImmediate() {
    RAD_ASSERT(invokeimmediatecount > 0);
    --invokeimmediatecount;
    if (invokeimmediatecount == 0) {
        methodqueue.ClearInvokeImmediate();
        for (unsigned __int64 i = 0; i < invokeimmediategamespaces.Used(); ++i) {
            CncaGameSpace *gs = GameSpace(invokeimmediategamespaces[i]);
            if (gs)
                gs->MethodQueue().ClearInvokeImmediate();
        }
        invokeimmediategamespaces.RemoveAll();
        CGS::ClearInvokeImmediate();
    }
}
}

namespace NRadEngine {
void CncaGame::Render() {
#ifdef LEQ_ANDROID
    LEQ_ZONE("render");
#endif
    CGlobal<CEngine> engine(0);
    if (flags.False(0x100000000)) {
        engine->RenderBefore();
        UpdateGameSpaces(3);
        UpdateGame(3);
        ui2.Render();
        engine->Render();
    } else {
        engine->Render();
    }
    ++framecount;
}
}

namespace NRadEngine {
float CncaGame::GameSpaceInitFiberDurationOverride() { return -1.0f; }
}

namespace NRadEngine {
void CncaGame::PausedNotification() {
    CGlobal<CEngine> engine(0);
    if (engine.Valid())
        engine->Pause(CEngine::ePauseSimulation, SSoundGameSyncs::kMasterPause);
    CGlobal<CClock> gameclock(0);
    if (gameclock.Valid())
        gameclock->SetPaused(1);
}
}

namespace NRadEngine {
void CncaGame::UnpausedNotification() {
    CGlobal<CEngine> engine(0);
    if (engine.Valid())
        engine->Unpause(CEngine::ePauseSimulation, SSoundGameSyncs::kMasterResume);
    CGlobal<CClock> gameclock(0);
    if (gameclock.Valid())
        gameclock->SetPaused(0);
}
}

namespace NRadEngine {
CncaGame::CncaGame(const CMainArgs &args_)
    : args(&args_), clock(0), eventreg(0), pendingtranslationoffset(0.0f), appname("Ready At Dawn: Engine 4.0"),
      prevcamera(C3Vector(0.0f), CQuaternion(), 1.0f), fsfxlockid(0), fsfxlockedgamespace(kEmptySymbol),
      displayidx((unsigned int)-1), adapteridx((unsigned int)-1), fswidth(0), fsheight(0) {
    flags.Clear(0x800);
    flags.Clear(0x1000);
    framecount = 0;
    returncode = 0;
    startlevel = kEmptySymbol;
    activecheckpointgamespace = kEmptySymbol;
    activecheckpoint = kEmptySymbol;
    archiveloader = NULL;
    saveload = NULL;
    viewercammgr = NULL;
    displayhandle = NULL;
    invokeimmediatecount = 0;
    datadir = "_data";
    maxdeferredcalls = 128;
    methodqueuesize = 0x2000;
    gamedataarchive = NULL;
    minframetimeus = 0;
}
}

namespace NRadEngine {
CncaGame::~CncaGame() {}
}

namespace NRadEngine {
unsigned int CncaGame::LoadingActiveLevels() const {
    for (unsigned __int64 i = 0; i < gamespaceinit.Used(); ++i) {
        if (!gamespaceinit[i]->StartDisabled()) return 1;
    }
    return 0;
}
}

namespace NRadEngine {
void RegisterComponentSystemInitMethods(CncaGameSpace &);
void RegisterComponentSystemUpdates(CncaGameSpace &);

void CncaGame::RegisterComponentSystemInitMethods(CncaGameSpace &gamespace) const { ::NRadEngine::RegisterComponentSystemInitMethods(gamespace); }

void CncaGame::RegisterComponentSystemUpdates(CncaGameSpace &gamespace) const { ::NRadEngine::RegisterComponentSystemUpdates(gamespace); }
}

namespace NRadEngine {
unsigned int CncaGame::StaticRaycast(const CRay &worldray, SBVHHit &hitdata, CncaGameSpace::MT *&gamespace) const {
    gamespace = 0;
    unsigned int hit = 0;
    float closest = FLT_MAX;
    SBVHHit localhitdata;
    CRay levelray;
    for (unsigned __int64 i = 0; i < gamespaces.Used(); ++i) {
        CTransfQ worldtolevel;
        gamespaces[i].Value()->ComputeWorldToLevel(worldtolevel);
        levelray = worldray;
        levelray.origin = levelray.origin * worldtolevel;
        levelray.dir = levelray.dir * worldtolevel.R();
        if (gamespaces[i].Value()->LocalStaticRaycast(levelray, localhitdata) && localhitdata.t < closest) {
            hit = 1;
            hitdata = localhitdata;
            gamespace = gamespaces[i].Value()->GetMT();
            closest = localhitdata.t;
        }
    }
    return hit;
}
}

namespace NRadEngine {
unsigned int CncaGame::StaticRaycastOccluded(const C3Vector &start, const C3Vector &end) const
{
    for (size_t i = 0; i < gamespaces.Used(); ++i)
    {
        CTransfQ worldtolevel;
        gamespaces[i].Value()->ComputeWorldToLevel(worldtolevel);
        if (gamespaces[i].Value()->LocalStaticRaycastOccluded(start * worldtolevel, end * worldtolevel))
            return 1;
    }
    return 0;
}
}

namespace NRadEngine {

unsigned int CncaGame::IntersectDynamicBody(CRay r, SDynRayQueryResults &hit, CFlagsT<unsigned int, 1> opts, CPhId bodyid) const {
    SPhQueryCollisionRequest req(r.origin, r.origin + r.dir);
    req.bsettype = 0;
    req.bsetmask = 0x80000000;
    req.opts.dynamics = opts.True(1);
    req.opts.statics = opts.True(2);
    req.opts.statcomp = opts.True(4);
    req.opts.effects = opts.True(8);
    QueryCollision(req, bodyid);
    hit.colpt = req.poc;
    hit.colnml = req.nor;
    hit.smplept = req.hpt;
    hit.phtarget = PhTarget(req.hit);
    hit.toc = req.toc;
    hit.hit = req.hit != 0xffffffff;
    return hit.hit;
}
}

namespace NRadEngine {
unsigned int CncaGame::QueryCollision(SPhQueryCollisionRequest &req, CPhId bodyid) const {
    CPhZone *zone = ResolveZone();
    RAD_ASSERT(zone != 0);
    zone->QueryCollisionParticle(req, bodyid);
    return req.hit != 0xffffffff;
}
}

namespace NRadEngine {
CPhTarget CncaGame::PhTarget(CPhId bodyid) const {
    if (bodyid == 0xffffffff)
        return CPhTarget();
    const CPhZone *zone = ResolveZone();
    RAD_ASSERT(zone != 0);
    return zone->Body(bodyid).Target();
}
}

namespace NRadEngine {
CPhZone *CncaGame::ResolveZone() const {
    CGlobal<CEngine> engine(0);
    return engine->RootNode3D()->Zone().ResolveZone();
}
}

namespace NRadEngine {
static void SaveGameSpaceSaveBufferMT(CTaskKernel &, const STask &task) {
    const SSaveGameSpaceSaveBufferTask *savetask = static_cast<const SSaveGameSpaceSaveBufferTask *>(task.mem);
    OutputError(savetask->gs->SaveGame(*savetask->savebuffer), NWriteLog::eError);
}
}

namespace NRadEngine {
void CncaGame::SaveGameSpaceSaveBuffers(const CLevelLoadSet &levelnames) {
    if (savedframe == FrameCount())
        return;
    const unsigned __int64 numlevels = levelnames.Used();
    for (unsigned __int64 i = 0; i < numlevels; ++i)
        GameSpaceSaveBuffer(levelnames[i].levelname);

    CTempTable<SSaveGameSpaceSaveBufferTask, 0> savetasks(numlevels);
    for (unsigned __int64 i = 0; i < numlevels; ++i) {
        const CSymbol64 levelname = levelnames[i].levelname;
        savetasks.Grow();
        savetasks[i].gs = GameSpace(levelname);
        savetasks[i].savebuffer = &GameSpaceSaveBuffer(levelname);
    }

    CTaskKernel &kernel = CThreadData<CTaskKernel, 0>::Instance_();
    CTaskScheduler &scheduler = kernel.Scheduler();
    TTaskGroup *group = scheduler.AddGroup();
    for (unsigned __int64 i = 0; i < numlevels; ++i) {
        if (savetasks[i].gs && !savetasks[i].gs->Initializing())
            scheduler.AddTask(SaveGameSpaceSaveBufferMT, &savetasks[i], sizeof(SSaveGameSpaceSaveBufferTask), group, NULL, (unsigned int)-1,
                              (unsigned int)-1, eTaskPriorityNormal, "<task>", 0x800000ff);
    }
    kernel.SyncOnGroup(group, eTaskGroupSyncGroupOnly, "<sync>");
    scheduler.RemoveGroup(group);
    savedframe = FrameCount();
}
}

namespace NRadEngine {
void CncaGame::ResetGameSpaceSaveBuffers() {
    SetActiveCheckpoint(kEmptySymbol, kEmptySymbol);
    gamespacesavebuffers.RemoveAllKeys();
}
}

namespace NRadEngine {
void CncaGame::SaveProfile(CMemBlock &savebuffer) {
    CComputeSizeStream sizestream;
    CGameSaveStream savestream;
    savestream.BeginSave(sizestream);
    savestream.SetError(ProfileSaveLoad(savestream));
    savestream.End();
    const unsigned __int64 size = sizestream.Size();
    savebuffer.Resize(size, 0);
    CMemStream memstream;
    memstream.SetReadWriteMemory(savebuffer.GetString(), size);
    savestream.BeginSave(memstream);
    savestream.SetError(ProfileSaveLoad(savestream));
    savestream.End();
}
}

namespace NRadEngine {
void CncaGame::LoadProfile(CMemBlock &savebuffer) {
    CMemStream memstream;
    memstream.SetReadOnlyMemory(savebuffer.GetString(), savebuffer.Size());
    CGameSaveStream savestream;
    savestream.BeginLoad(memstream);
    savestream.SetError(ProfileSaveLoad(savestream));
    savestream.End();
}
}

namespace NRadEngine {
static void SaveGameMT(CTaskKernel &, const STask &task) {
    const CncaGame::SSaveGameTask &savetask = *static_cast<const CncaGame::SSaveGameTask *>(task.mem);
    char *compressbuff = static_cast<char *>(CMemoryContext::System().Alloc(CSysCompression::LZ4CompressBound((int)savetask.size) + sizeof(unsigned __int64)));
    *reinterpret_cast<unsigned __int64 *>(compressbuff) = savetask.size;
    const unsigned __int64 compressedsize = CSysCompression::LZ4Compress(savetask.savebuff, compressbuff + sizeof(unsigned __int64), (int)savetask.size);
    savetask.savebuffer->Resize(0, 0);
    savetask.savebuffer->Attach(compressbuff, compressedsize + sizeof(unsigned __int64), &CMemoryContext::System());
    CMemoryContext::System().Free(savetask.savebuff);
}
}

namespace NRadEngine {
void CncaGame::SaveGame(CMemBlock &savebuffer, void (*savecb)(CGameSaveLoad *)) {
    flags.Set(8);
    CComputeSizeStream sizestream;
    CGameSaveStream savestream;
    savestream.BeginSave(sizestream);
    savestream.SetError(GameSaveLoad(savestream));
    savestream.End();
    const unsigned __int64 size = sizestream.Size();
    char *savebuff = static_cast<char *>(CMemoryContext::System().Alloc(size));
    CMemStream memstream;
    memstream.SetReadWriteMemory(savebuff, size);
    savestream.BeginSave(memstream);
    savestream.SetError(GameSaveLoad(savestream));
    savestream.End();
    saveloaderror = savestream.Error();
    CTaskScheduler &scheduler = CThreadData<CTaskKernel, 0>::Instance_().Scheduler();
    RAD_ASSERT(saveloadtaskgroup == 0);
    saveloadtaskgroup = scheduler.AddGroup();
    savegametask.size = size;
    savegametask.savebuff = savebuff;
    savegametask.savebuffer = &savebuffer;
    saveloadcb = savecb;
    scheduler.AddTask(SaveGameMT, &savegametask, sizeof(savegametask), saveloadtaskgroup, 0, (unsigned int)-1, (unsigned int)-1, eTaskPriorityNormal,
                      "<task>", 0x800000ff);
}
}

namespace NRadEngine {
static void LoadGameMT(CTaskKernel &, const STask &task) {
    const CncaGame::SLoadGameTask *loadtask = static_cast<const CncaGame::SLoadGameTask *>(task.mem);
    const unsigned __int64 compressedsize = loadtask->savebuffer->Size() - sizeof(unsigned __int64);
    const unsigned __int64 uncompressedsize = *static_cast<const unsigned __int64 *>(loadtask->savebuffer->Get());
    char *uncompressed = static_cast<char *>(CMemoryContext::System().Alloc(uncompressedsize));
    CSysCompression::LZ4Decompress(loadtask->savebuffer->GetString() + sizeof(unsigned __int64), uncompressed, (int)compressedsize, (int)uncompressedsize);
    *loadtask->uncompressedbuffer = uncompressed;
    *loadtask->uncompressedbufferlen = uncompressedsize;
}

void CncaGame::LoadGame(CMemBlock &savebuffer, void (*loadcb)(CGameSaveLoad *)) {
    flags.Set(0x10);
    CTaskScheduler &scheduler = CThreadData<CTaskKernel, 0>::Instance_().Scheduler();
    saveloadtaskgroup = scheduler.AddGroup();
    loadgametask.savebuffer = &savebuffer;
    loadgametask.uncompressedbuffer = &loadgamebuffer;
    loadgametask.uncompressedbufferlen = &loadgamebufferlen;
    saveloadcb = loadcb;
    scheduler.AddTask(LoadGameMT, &loadgametask, sizeof(loadgametask), saveloadtaskgroup, 0, (unsigned int)-1, (unsigned int)-1, eTaskPriorityNormal,
                      "<task>", 0x800000ff);
}
}

namespace NRadEngine {
void CncaGame::FinishSaveGame() {
    if (!saveloaderror) OnSaveGame();
    else OnSaveGameError();
    saveloaderror = 0;
    flags.Clear(0x48);
}
}

namespace NRadEngine {
void CncaGame::FinishLoadGame() {
    CMemStream memstream;
    memstream.SetReadOnlyMemory(loadgamebuffer, loadgamebufferlen);
    CGameSaveStream savestream;
    savestream.BeginLoad(memstream);
    savestream.SetError(GameSaveLoad(savestream));
    savestream.End();
    CMemoryContext::System().Free(loadgamebuffer);
    loadgamebuffer = 0;
    loadgamebufferlen = 0;
    if (!savestream.Error())
        OnLoadGame();
    else
        OnLoadGameError();
    flags.Clear(0x10);
    flags.Clear(0x40);
}
}

namespace NRadEngine {
void CncaGame::SaveGameFile(const CFixedStringT<512> &filename) {
    pendingsavefilename = filename;
    flags.Set(1);
}
}

namespace NRadEngine {
void CncaGame::LoadGameFile(const CFixedStringT<512> &filename) {
    pendingsavefilename = filename;
    flags.Set(2);
}
}
namespace NRadEngine {
void CncaGame::OnSaveGame() {}
}
namespace NRadEngine {
void CncaGame::OnLoadGame() {}
}

namespace NRadEngine {
void CncaGame::OnSaveGameError() {
    do { NWriteLog::WriteLog(NWriteLog::eError, 0, "error saving game"); } while (0);
}
}

namespace NRadEngine {
void CncaGame::OnLoadGameError() {
    CLevelLoadSet nolevels;
    LoadLevelSet(nolevels);
    do { NWriteLog::WriteLog(NWriteLog::eError, 0, "error loading game"); } while (0);
}
}
namespace NRadEngine {
int CncaGame::ProfileSaveLoad(::NRadEngine::CGameSaveStream &) { return 0; }
}

namespace NRadEngine {
int CncaGame::GameSaveLoad(CGameSaveStream &s) {
    CSystemAllocatorSelect allocsel_;
    if (s.Loading()) {
        if (flags.False(0x2000)) {
            while (gamespaceinit.Used() || gamespaceshutdown.Used()) {
                UpdateGameSpaceInit();
                CGlobal<CStreamingIOProcessor>(0)->Update();
            }
        } else {
            RAD_ASSERT(gamespaceinit.Empty());
        }
        RAD_CHECK_RETURN(PrepareForLoad());
    }

    unsigned __int64 numlevelsetstack = levelsetstack.Used();
    s.Copy(numlevelsetstack);
    if (s.Loading())
        levelsetstack.SetUsed(numlevelsetstack);
    for (unsigned __int64 i = 0; i < numlevelsetstack; ++i)
        s.Copy(levelsetstack[i]);

    s.Copy(activecheckpointgamespace);
    s.Copy(activecheckpoint);

    CLevelLoadSet activelevelnames;
    if (s.Saving()) {
        const unsigned __int64 numactivelevels = levelset.Used();
        for (unsigned __int64 i = 0; i < numactivelevels; ++i) {
            CncaGameSpace *gs = GameSpace(levelset[i].levelname);
            if (gs && gs->Dynamic())
                continue;
            activelevelnames.Append(levelset[i]);
        }
    }
    s.Copy(activelevelnames);

    if (s.Saving())
        SaveGameSpaceSaveBuffers(activelevelnames);
    if (s.Loading())
        gamespacesavebuffers.RemoveAllKeys();
    unsigned __int64 numsavebuffers = gamespacesavebuffers.Used();
    s.Copy(numsavebuffers);
    for (unsigned __int64 i = 0; i < numsavebuffers; ++i) {
        CSymbol64 name = s.Saving() ? gamespacesavebuffers.GetKeyID(i) : kEmptySymbol;
        s.Copy(name);
        CMemBlock &savebuffer = GameSpaceSaveBuffer(name);
        unsigned __int64 len = savebuffer.Size();
        s.Copy(len);
        if (s.Loading())
            savebuffer.Resize(len, 1);
        if (len > 0)
            s.CopyBuffer(savebuffer.GetString(), len);
    }

    if (s.Loading()) {
        alreadyloadedlevels.RemoveAll();
        for (unsigned __int64 i = 0; i < levelset.Used(); ++i)
            alreadyloadedlevels.Add(levelset[i].levelname);
        LoadLevelSet(activelevelnames);
        flags.Set(0x4000);
        if (flags.False(0x2000)) {
            CGS::FlushDeferred();
            while (gamespaceinit.Used() || gamespaceshutdown.Used()) {
                UpdateGameSpaceInit();
                CGlobal<CStreamingIOProcessor>(0)->Update();
            }
        }
    }

    CGlobal<CGFullScreenEffectSettings> fssettings(0);
    s.Copy(*CGlobal<CGFullScreenEffectSettings>::Instance());
    s.Copy(mostrecentlevelfssettings);
    RAD_CHECK_RETURN(actorexchange.SaveLoad(s));
    if (s.Error())
        return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/game/cncagame.cpp", RAD_BUILD_LINE(2531, 2540), RAD_SYM("RAD:SAVE ERROR"), "error during game save/load"));
    if (s.Loading())
        flags.Set(0x20);
    return 0;
}
}

namespace NRadEngine {
int CncaGame::PrepareForLoad() {
    for (unsigned __int64 i = 0; i < gamespaces.Used(); ++i) {
        CncaGameSpace *gs = gamespaces.GetValue(i);
        if (GameSpaceSaveBuffer(gs->LevelName()).Size() > 0)
            RAD_RETURN_ON_ERROR(gs->PrepareForLoad());
    }
    for (unsigned __int64 i = 0; i < disabledgamespaces.Used(); ++i) {
        CncaGameSpace *gs = disabledgamespaces.GetValue(i);
        if (GameSpaceSaveBuffer(gs->LevelName()).Size() > 0)
            RAD_RETURN_ON_ERROR(gs->PrepareForLoad());
    }
    return 0;
}
}
namespace NRadEngine {
void CncaGame::ProfileSaveLabel(::NRadEngine::CGameSaveLoad::SSaveFileLabel &) {}
}
namespace NRadEngine {
void CncaGame::NewGameSaveLabel(::NRadEngine::CGameSaveLoad::SSaveFileLabel &) {}
}

namespace NRadEngine {
SGameSettings &CncaGame::GameSettings() { return gamesettings; }
}

namespace NRadEngine { extern const unsigned __int64 kDefaultGameSpaceMemory; }

namespace NRadEngine {
const SGameSettings &CncaGame::GameSettingsReadOnly() const { return gamesettings; }
}
namespace NRadEngine {
void CncaGame::CurrentGameSaveLabel(::NRadEngine::CGameSaveLoad::SSaveFileLabel &) {}
}

namespace NRadEngine {
unsigned __int64 CncaGame::GetGameSpaceAllocatorSize(const SLevelLoad &desc) { return kDefaultGameSpaceMemory; }
}

namespace NRadEngine {
CncaGameSpace *CncaGame::CreateGameSpace(const SLevelLoad &desc, unsigned int async, float initts) {
    CSystemAllocatorSelect allocsel_;
    const float primaryts = kDefaultPrimaryLevelLoadTimeSlice;
    const float levelts = kDefaultLevelLoadTimeSlice;
    if (!levelset.Add(desc))
        return GameSpace(desc.levelname);

    unsigned __int64 gsallocatorsize = GetGameSpaceAllocatorSize(desc);
    CncaGameSpace *gamespace = NULL;
    CLinearAllocator *linearalloc = RAD_NEW(CLinearAllocator);
    linearalloc->Initialize(CMemoryContext::System(), gsallocatorsize, 0, desc.levelname.String(), 1);
    {
        CAllocatorSelect as_(linearalloc);
        gamespace = RAD_NEW_IN_(*linearalloc, CncaGameSpace);
        gamespace->Initialize(linearalloc, this);
    }
    OnLevelCreate(gamespace);

    if (initts < 0.0f) {
        const unsigned int primary = gamespaceinit.Used() == 0 && gamespaces.Used() == 0 && disabledgamespaces.Used() == 0;
        initts = primary ? primaryts : levelts;
    }
    CGameSpaceInitFiber *gsinit = RAD_NEW(CGameSpaceInitFiber);
    gsinit->gamespace = gamespace;
    gsinit->levelname = desc.levelname;
    if (desc.loaderlevelname != kEmptySymbol) {
        unsigned __int64 idx;
        if (desc.loaderlevelname != desc.levelname && gamespaces.FindKey(desc.loaderlevelname, idx))
            gsinit->options.SetOffsetModel(gamespaces.GetValue(idx)->Level()->Model());
    } else if (desc.offset != C3Vector::realmax) {
        gsinit->options.SetTransform(CTransfQ(desc.offset, CQuaternion(), 1.0f));
    }
    gsinit->timeslice = initts;
    gsinit->SetStartDisabled(desc.startdisabled);
    gsinit->Initialize();
    gamespaceinit.Insert(0, gsinit, 1);
    if (!async) {
        while (UpdateGameSpaceShutdown() || UpdateGameSpaceInit())
            CGlobal<CStreamingIOProcessor>(0)->Update();
    }
    return gamespace;
}
}

namespace NRadEngine {
CncaGameSpace *CncaGame::CreateDynamicGameSpace(const SLevelLoad &desc, const CTable<const SNodeGraph *> *nodegraphs, const SActorData::SResource &actordata, const CTable<CSymbol64> &cs, const CTable<void *> &csdata, CArchiveResource *archive, unsigned int async, float ts) {
    CncaGameSpace *gamespace = CreateGameSpace(desc, 1, ts);
    OnDynamicLevelCreate(gamespace);
    for (unsigned __int64 i = 0; i < gamespaceinit.Used(); ++i) {
        CGameSpaceInitFiber *initfiber = gamespaceinit[i];
        if (initfiber->gamespace == gamespace) {
            initfiber->flags.Set(2);
            initfiber->nodegraphs = nodegraphs;
            initfiber->actordata = &actordata;
            initfiber->cs = &cs;
            initfiber->csdata = &csdata;
            initfiber->archive = archive;
            break;
        }
    }
    if (!async) {
        while (UpdateGameSpaceShutdown() || UpdateGameSpaceInit())
            CGlobal<CStreamingIOProcessor, 0>::Instance()->Update();
    }
    return gamespace;
}
}
namespace NRadEngine {

void CncaGame::DestroyGameSpace(CncaGameSpace *gs, unsigned int shouldsave) {
    CSystemAllocatorSelect allocsel_;
    const float timeslice = kDefaultLevelShutdownTimeSlice;
    if (!gs)
        return;
    CSymbol64 name = gs->LevelName();
    if (gs != GameSpace(name))
        return;
    if (!gs->Initialized() && !gs->Aborted()) {
        levelset.FindAndRemove(SLevelLoad(name, 0, C3Vector::realmax));
        return;
    }
    if (gs->Enabled())
        DisableGameSpace(gs);
    if (gs->Initialized() && flags.False(0x400) && shouldsave) {
        for (unsigned __int64 i = 0, n = 7; i < n; ++i) {
            if (gs->LevelName() == kNoSaves[i])
                shouldsave = 0;
        }
        if (shouldsave)
            OutputError(gs->SaveGame(GameSpaceSaveBuffer(name)), NWriteLog::eError);
    }
    OnLevelUnload(gs);
    OutputError(gs->RemoveLevelReferences(), NWriteLog::eError);
    levelset.FindAndRemove(SLevelLoad(name, 0, C3Vector::realmax));
    disabledgamespaces.RemoveKey(name);
    CGameSpaceShutdownFiber *gsshutdown = RAD_NEW(CGameSpaceShutdownFiber);
    gsshutdown->gamespace = gs;
    gsshutdown->levelname = name;
    gsshutdown->timeslice = timeslice;
    gsshutdown->Initialize();
    gamespaceshutdown.Grow(gsshutdown);
}
}

namespace NRadEngine {
extern const unsigned __int64 kOutputLevelFSFXToConsole;
void CncaGame::InitializeGameSpace(CncaGameSpace *gs) {
    if (gs->LevelName() == startlevel) {
        if (kOutputLevelFSFXToConsole)
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[LEVELFSFX] LEVEL FSFX via -startlevel for level: %s", gs->LevelName().String()); } while (0);
        gs->ApplyLevelFullScreenEffects();
    }
}
}
namespace NRadEngine {
void CncaGame::EnableGameSpace(CncaGameSpace *gs) {
    unsigned __int64 idx;
    if (disabledgamespaces.FindKey(gs->LevelName(), idx)) {
        CDeferredMethodSetInvokeImmediate dmsii_(gs->MethodQueue());
        OutputError(disabledgamespaces.GetValue(idx)->Enable(), NWriteLog::eError);
        disabledgamespaces.RemoveKeyAt(idx);
        gamespaces.InsertSorted(gs->LevelName(), gs);
        const unsigned __int64 setidx = levelset.Find(SLevelLoad(gs->LevelName(), 0, C3Vector::realmax));
        static_cast<CTable<SLevelLoad> &>(levelset)[setidx].startdisabled = 0;
        OnGameSpaceEnabled(gs);
    }
}
}

namespace NRadEngine {

void CncaGame::DisableGameSpace(CncaGameSpace *gs) {
    RAD_ASSERT(gs != 0);
    unsigned __int64 idx;
    if (gamespaces.FindKey(gs->LevelName(), idx)) {
        if (gs->LevelName() == fsfxlockedgamespace)
            LockFSFX(fsfxlockid, fsfxlockedgamespace, 0);
        RAD_ASSERT(gs->CanAccessST());
        CDeferredMethodSetInvokeImmediate dmsii_(gs->MethodQueue());
        OutputError(gs->Disable(), NWriteLog::eError);
        gamespaces.RemoveKeyAt(idx);
        disabledgamespaces.InsertSorted(gs->LevelName(), gs);
        const unsigned __int64 setidx = levelset.Find(SLevelLoad(gs->LevelName(), 0, C3Vector::realmax));
        static_cast<CTable<SLevelLoad> &>(levelset)[setidx].startdisabled = 1;
        OnGameSpaceDisabled(gs);
    }
}
}

namespace NRadEngine {
void CncaGame::OnGameSpaceEnabled(CncaGameSpace *gs) { actorexchange.OnGameSpaceEnabled(gs); }
}

namespace NRadEngine {
void CncaGame::OnGameSpaceDisabled(CncaGameSpace *gs) { actorexchange.OnGameSpaceDisabled(gs); }
}

namespace NRadEngine {
void CncaGame::RequireGameSpace(CSymbol64 gsname, unsigned int required) {
    if (required)
        requiredlevels.Add(gsname);
    else
        requiredlevels.FindAndRemove(gsname);
}
}

namespace NRadEngine {
void CncaGame::PushLevelSet(const CLevelLoadSet &levels) {
    CLevelLoadSet topush;
    for (unsigned __int64 i = 0, iused = levelset.Used(); i < iused; ++i)
        topush.Grow(levelset[i]);
    levelsetstack.Grow(topush);
    LoadLevelSet(levels);
}
}

namespace NRadEngine {
void CncaGame::PopLevelSet() {
    if (levelsetstack.Used() == 0) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "[GAME] Trying to pop level set but stack is empty"); } while (0);
        return;
    }
    LoadLevelSet(levelsetstack.GetLast());
    levelsetstack.RemoveLast();
}
}

namespace NRadEngine {
void CncaGame::RegisterGameSpaceLoadCallback(CncaGameSpace *gs, void (*callback)(void *, CncaGameSpace *, unsigned int), void *context) {
    RAD_ASSERT(gs && !gs->Initialized());
    for (unsigned __int64 i = 0; i < gamespaceinit.Used(); ++i) {
        CGameSpaceInitFiber &gsinit = *gamespaceinit[i];
        if (gsinit.gamespace == gs) {
            gsinit.callback = callback;
            gsinit.callbackcontext = context;
            break;
        }
    }
}
}

namespace NRadEngine {
void CncaGame::RegisterGameSpaceUnloadCallback(CncaGameSpace *gs, void (*callback)(void *, CSymbol64), void *context) {
    RAD_ASSERT(gs);
    for (unsigned __int64 i = 0; i < gamespaceshutdown.Used(); ++i) {
        CGameSpaceShutdownFiber &gsshutdown = *gamespaceshutdown[i];
        if (gsshutdown.gamespace == gs) {
            gsshutdown.callback = callback;
            gsshutdown.callbackcontext = context;
            break;
        }
    }
}
}

namespace NRadEngine {
void CncaGame::SetMostRecentLevelFSSettings(const CGFullScreenEffectSettings fssettings) {
    mostrecentlevelfssettings = fssettings;
}
}

namespace NRadEngine {
void CncaGame::SetIgnoreViewerCamera(unsigned int enable) {
    if (enable != 0) {
        flags.flags[0] |= 0x10000000;
        return;
    }
    flags.flags[0] &= ~0x10000000ull;
}
}

namespace NRadEngine {
void CncaGame::LoadLevelSet(const CLevelLoadSet &levels) {
    if (DisableLevelLoads())
        return;
    CLevelLoadSet newlevelset;
    newlevelset.CFixedTable<SLevelLoad, 32>::Append(levels);
    for (unsigned __int64 reqitr = 0; reqitr < requiredlevels.Used(); ++reqitr) {
        const CncaGameSpace *gs = GameSpace(requiredlevels[reqitr]);
        unsigned int enabled = 0;
        if (gs) {
            if (gs->Initialized()) {
                enabled = gs->Enabled();
            } else {
                for (unsigned __int64 inititr = 0; inititr < gamespaceinit.Used(); ++inititr) {
                    if (gamespaceinit[inititr]->gamespace == gs) {
                        enabled = !gamespaceinit[inititr]->StartDisabled();
                        break;
                    }
                }
            }
        }
        newlevelset.Append(SLevelLoad(requiredlevels[reqitr], !enabled, C3Vector::realmax));
    }
    SetAllInvokeImmediate();
    CSet<SLevelLoad, CTable> toloadlevelset(CMemParmsT<unsigned __int64>(32, 0, CThreadData<CStackAllocator, 0>::Instance()));
    for (unsigned __int64 lvlitr = 0; lvlitr < newlevelset.Used(); ++lvlitr) {
        RAD_ASSERT(newlevelset[lvlitr].levelname != kEmptySymbol);
        if (newlevelset[lvlitr].levelname != kEmptySymbol) {
            toloadlevelset.Add(newlevelset[lvlitr]);
            const CncaGameSpace *gs = LoadedGameSpace(newlevelset[lvlitr].levelname);
            if (gs) {
                for (gs = gs->Parent(); gs; gs = gs->Parent()) {
                    if (!newlevelset.Contains(gs->LevelName())) {
                        toloadlevelset.Add(SLevelLoad(gs->LevelName(), gs->Disabled(), C3Vector::realmax));
                    }
                }
            }
        }
    }
    RAD_ASSERT(toloadlevelset.Sorted());
    for (unsigned __int64 gsitr = 0; gsitr < gamespaces.Used(); ++gsitr) {
        CSymbol64 gsname = gamespaces.GetKeyID(gsitr);
        unsigned __int64 idx;
        if (!toloadlevelset.Find(SLevelLoad(gsname, 0, C3Vector::realmax), idx) || toloadlevelset[idx].startdisabled) {
            DisableGameSpace(gamespaces.GetValue(gsitr));
            --gsitr;
        }
    }
    if (flags.False(0x400)) {
        for (unsigned __int64 gsitr = 0; gsitr < disabledgamespaces.Used(); ++gsitr) {
            CSymbol64 gsname = disabledgamespaces.GetKeyID(gsitr);
            CncaGameSpace *gs = GameSpace(gsname);
            unsigned __int64 idx;
            if (!toloadlevelset.Find(SLevelLoad(gsname, 0, C3Vector::realmax), idx)) {
                unsigned int shouldsave = 1;
                for (unsigned __int64 i = 0, n = 7; i < n; ++i) {
                    if (gs->LevelName() == kNoSaves[i])
                        shouldsave = 0;
                }
                if (shouldsave)
                    OutputError(gs->SaveGame(GameSpaceSaveBuffer(gsname)), NWriteLog::eError);
            }
        }
    }
    for (unsigned __int64 gsitr = 0; gsitr < disabledgamespaces.Used(); ++gsitr) {
        CSymbol64 gsname = disabledgamespaces.GetKeyID(gsitr);
        unsigned __int64 idx;
        if (!toloadlevelset.Find(SLevelLoad(gsname, 0, C3Vector::realmax), idx)) {
            DestroyGameSpace(disabledgamespaces.GetValue(gsitr), 0);
            --gsitr;
        } else if (!toloadlevelset[idx].startdisabled) {
            EnableGameSpace(disabledgamespaces.GetValue(gsitr));
            --gsitr;
        }
    }
    for (unsigned __int64 inititr = 0; inititr < gamespaceinit.Used(); ++inititr) {
        CSymbol64 lvlname = gamespaceinit[inititr]->levelname;
        unsigned __int64 idx;
        if (!toloadlevelset.Find(SLevelLoad(lvlname, 0, C3Vector::realmax), idx))
            levelset.FindAndRemove(SLevelLoad(lvlname, 0, C3Vector::realmax));
    }
    for (unsigned __int64 lvlitr = 0; lvlitr < newlevelset.Used(); ++lvlitr) {
        CSymbol64 lvlname = newlevelset[lvlitr].levelname;
        if (gamespaces.FindKey(lvlname) != (unsigned __int64)-1 || disabledgamespaces.FindKey(lvlname) != (unsigned __int64)-1)
            continue;
        unsigned int initializing = 0;
        for (unsigned __int64 inititr = 0; inititr < gamespaceinit.Used(); ++inititr) {
            if (gamespaceinit[inititr]->levelname == lvlname) {
                gamespaceinit[inititr]->SetStartDisabled(newlevelset[lvlitr].startdisabled);
                unsigned __int64 idx;
                if (gamespaces.FindKey(newlevelset[lvlitr].loaderlevelname, idx))
                    gamespaceinit[inititr]->options.SetOffsetModel(gamespaces.GetValue(idx)->Level()->Model());
                initializing = 1;
                break;
            }
        }
        if (initializing)
            continue;
        CreateGameSpace(newlevelset[lvlitr], 1, -1.0f);
    }
    ClearAllInvokeImmediate();
}
}

namespace NRadEngine {
C3Vector CncaGame::WorldOffset() { return CGlobal<CPhSystem>(0)->Zone(CPhId(1)).ContentsTranslation(); }
}

namespace NRadEngine {
void CncaGame::Translate(const C3Vector &offset) {
    if (offset.IsEqualZ(C3Vector::zero, 9.53674316e-07f))
        return;
    flags.Set(0x100);
    pendingtranslationoffset = offset;
}
}

namespace NRadEngine {
unsigned int CncaGame::IsGameSpaceLoading(CSymbol64 gsname) const {
    for (unsigned __int64 i = 0, iused = gamespaceinit.Used(); i < iused; ++i)
        if (gamespaceinit[i]->levelname == gsname)
            return 1;
    return 0;
}
}

namespace NRadEngine {
unsigned int CncaGame::IsGameSpaceLoaded(CSymbol64 name) const { unsigned __int64 idx; if (gamespaces.FindKey(name,idx) || disabledgamespaces.FindKey(name,idx)) return 1; return 0; }
}

namespace NRadEngine {
unsigned int CncaGame::IsGameSpaceEnabled(CSymbol64 name) const { unsigned __int64 idx; if (gamespaces.FindKey(name,idx)) return 1; return 0; }
}
namespace NRadEngine {
CncaGameSpace *CncaGame::GameSpace(CSymbol64 name) {
    unsigned __int64 idx;
    if (gamespaces.FindKey(name, idx))
        return gamespaces.GetValue(idx);
    if (disabledgamespaces.FindKey(name, idx))
        return disabledgamespaces.GetValue(idx);
    for (unsigned __int64 i = 0; i < gamespaceinit.Used(); ++i) {
        if (gamespaceinit[i]->levelname == name)
            return gamespaceinit[i]->gamespace;
    }
    return 0;
}
}

namespace NRadEngine {
const CncaGameSpace *CncaGame::GameSpace(CSymbol64 name) const { unsigned __int64 idx; if (gamespaces.FindKey(name,idx)) return gamespaces.GetValue(idx); if (disabledgamespaces.FindKey(name,idx)) return disabledgamespaces.GetValue(idx); for (unsigned __int64 i=0;i<gamespaceinit.Used();++i) if(gamespaceinit[i]->levelname==name) return gamespaceinit[i]->gamespace; return nullptr; }
}
namespace NRadEngine {
CncaGameSpace *CncaGame::GameSpace(unsigned __int64 index) {
    if (index < gamespaces.Used())
        return gamespaces.GetValue(index);
    return nullptr;
}
}
namespace NRadEngine {
CncaGameSpace *CncaGame::LoadedGameSpace(unsigned __int64 index) {
    if (index < gamespaces.Used())
        return gamespaces.GetValue(index);
    index -= gamespaces.Used();
    if (index < disabledgamespaces.Used())
        return disabledgamespaces.GetValue(index);
    return nullptr;
}
}

namespace NRadEngine {
CncaGameSpace *CncaGame::LoadedGameSpace(CSymbol64 name) {
    unsigned __int64 idx;
    if (gamespaces.FindKey(name, idx))
        return gamespaces.GetValue(idx);
    if (disabledgamespaces.FindKey(name, idx))
        return disabledgamespaces.GetValue(idx);
    return 0;
}
}

namespace NRadEngine {
void CncaGame::SetActiveCheckpoint(CSymbol64 gsname, CSymbol64 ckptname) {
    activecheckpointgamespace = gsname;
    activecheckpoint = ckptname;
}
}

namespace NRadEngine {
SActorGUID CncaGame::OriginalActorGUID(const SActorGUID &guid) const { return actorexchange.OriginalGUID(guid); }
}

namespace NRadEngine {
SActorGUID CncaGame::CurrentActorGUID(const SActorGUID &guid) const { return actorexchange.CurrentGUID(guid); }
}

namespace NRadEngine {
void CncaGame::TransferActorInside(const SActorGUID &actor, CSymbol64 gs) { actorexchange.TransferActorInside(actor, gs); }
}

namespace NRadEngine {
void CncaGame::TransferActorOutside(const SActorGUID &actor, CSymbol64 gs) { actorexchange.TransferActorOutside(actor, gs); }
}

namespace NRadEngine {
void CncaGame::TransferActorEnterPortal(const SActorGUID &actor, CSymbol64 gs) { actorexchange.TransferActorEnterPortal(actor, gs); }
}

namespace NRadEngine {
void CncaGame::TransferActorExitPortal(const SActorGUID &actor, CSymbol64 gs) { actorexchange.TransferActorExitPortal(actor, gs); }
}

namespace NRadEngine {
void CncaGame::WorldTeleport(CncaGameSpace::MT *gamespace, SActor actor, const CTransfQ &worldxf) { gamespace->DeferredWorldTeleport(actor, worldxf); }
}

namespace NRadEngine {
CTransfQ CncaGame::CameraTransform() const {
    CTransfQ transform(C3Vector(0.0f), CQuaternion(), 1.0f);
    const CCameraNode *camnode = CGlobal<CEngine>::Instance()->CameraNode(0);
    if (camnode)
        transform = camnode->FullWorldTransform();
    return transform;
}
}

namespace NRadEngine {
CTransfQ CncaGame::PreviousCameraTransform() const { return prevcamera; }
}

namespace NRadEngine {
void CncaGame::Reset() {
    RAD_ASSERT(CanAccessST());
    flags.Clear(4);
    {
        CDeferredMethodSetInvokeImmediate dmqimmediate_(methodqueue);
        CAllocator &stkalloc = CThreadData<CStackAllocator, 0>::Instance_();
        const unsigned __int64 numgamespaces = gamespaces.Used() + disabledgamespaces.Used();
        const unsigned __int64 numenabledgamespaces = gamespaces.Used();
        CSymbol64 *levelnames = RAD_NEW_ARRAY_IN_(stkalloc, CSymbol64, numgamespaces);
        unsigned __int64 *parentindices = RAD_NEW_ARRAY_IN_(stkalloc, unsigned __int64, numgamespaces);
        C3Vector *offsets = RAD_NEW_ARRAY_IN_(stkalloc, C3Vector, numgamespaces);
        CncaGameSpace **newgamespaces = RAD_NEW_ARRAY_IN_(stkalloc, CncaGameSpace *, numgamespaces);
        for (unsigned __int64 i = 0; i < numgamespaces; ++i) {
            CncaGameSpace *gs;
            if (i < numenabledgamespaces)
                gs = gamespaces.GetValue(i);
            else
                gs = disabledgamespaces.GetValue(i - numenabledgamespaces);
            CncaGameSpace *parentgs = gs->Parent();
            levelnames[i] = gs->LevelName();
            offsets[i] = gs->Level()->ToLocal().T();
            if (i < numenabledgamespaces) {
                if (!parentgs || !gamespaces.FindKey(parentgs->LevelName(), parentindices[i]))
                    parentindices[i] = (unsigned __int64)-1;
            } else {
                if (!parentgs || !disabledgamespaces.FindKey(parentgs->LevelName(), parentindices[i]))
                    parentindices[i] = (unsigned __int64)-1;
            }
        }
        {
            RAD_CHECK_NOBREAK(ShutdownGamespaces());
        }
        SLevelLoad desc;
        for (unsigned __int64 i = 0; i < numgamespaces; ++i) {
            desc.levelname = levelnames[i];
            desc.startdisabled = i >= numenabledgamespaces ? 1 : 0;
            desc.offset = offsets[i];
            newgamespaces[i] = CreateGameSpace(desc, 1, -1.0f);
        }
        for (unsigned __int64 i = 0; i < numgamespaces; ++i) {
            if (parentindices[i] != (unsigned __int64)-1)
                newgamespaces[i]->LinkToParent(newgamespaces[parentindices[i]]);
        }
        RAD_DELETE_ARRAY_IN_(stkalloc, newgamespaces);
        RAD_DELETE_ARRAY_IN_(stkalloc, offsets);
        RAD_DELETE_ARRAY_IN_(stkalloc, parentindices);
        RAD_DELETE_ARRAY_IN_(stkalloc, levelnames);
    }
}
}

namespace NRadEngine {
void CncaGame::SetMaxElapsedUS(unsigned __int64 max) {
    if (clock.Valid())
        clock->SetMaxElapsedUS(max);
    if (CGlobal<CPhSystem>::Valid())
        CGlobal<CPhSystem>(0)->SetMaxTimeStep(max);
}
}

namespace NRadEngine {
void CncaGame::Run() {
    int err;
    err = PreprocessCommandLine();
    if (OutputError(err, NWriteLog::eError) || err == -1)
        return;
    err = Initialize();
    if (err != 0) {
        CErrorDb *errordb = CEnvData<CErrorDb, 0>::Instance();
        CBaseErr *errbase = NULL;
        errordb->ErrorData(errbase, err);
        unsigned int crash = 1;
        CSymbol64 errcode = errbase->ErrorCode();
        if (errcode == RAD_SYM("NoD3D11Device")) {
            CSysWindow::ShowMessageBox(displayhandle, "Failed to create a Direct3D 11 device! Please make sure that your PC meets the minimum requirements, and that your drivers are up-to-date.", appname);
        } else if (errcode == RAD_SYM("AlreadyRunning")) {
            crash = 0;
            CSysWindow::ShowMessageBox(displayhandle, "Another instance of this application is already running.", appname);
        } else if (errcode == RAD_SYM("OVRInitFail")) {
            CSysWindow::ShowMessageBox(displayhandle, "Failed to initialize Oculus VR session. Please make sure that you have the latest Oculus Runtime, and that your headset is properly connected to your PC.", appname);
        } else if (errcode == RAD_SYM("OVRD3DFail")) {
            CSysWindow::ShowMessageBox(displayhandle, "Failed to initialize a D3D swap chain for the VR headset. Please make sure that your headset is connected to your video card through an HDMI port, and that you have the latest drivers for your video card.", appname);
        } else if (errcode == RAD_SYM("OVREntitlementFail")) {
            crash = 0;
            CSysWindow::ShowMessageBox(displayhandle, "Failed entitlement check. You must have purchased and downloaded the application via the Oculus store. If you feel this is message is in error, try restarting the Oculus service from Oculus Home (Settings > Beta > Restart Oculus).", appname);
        }
        OutputError(err, NWriteLog::eError);
        if (crash) {
            unsigned int *address = NULL;
            *address = 1;
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "%u", *address); } while (0);
        }
        RAD_CHECK_NOBREAK(Shutdown());
        return;
    } else if (err != 0) {
        ProxyHandleError(err);
    }

    CGlobal<CInputDeviceSet> inputdevices(0);
    inputdevices->Enumerate();
    err = ProcessCommandLine();
    if (OutputError(err, NWriteLog::eError)) {
        RAD_CHECK_NOBREAK(Shutdown());
        return;
    }
    RunLoop();
    err = Shutdown();
    OutputError(err, NWriteLog::eError);
}
}

namespace NRadEngine {
void CncaGame::UpdateClock() {
    UpdatePause(0);
    clock->HeartbeatBefore();
}
}

namespace NRadEngine {
void CncaGame::Update(unsigned __int64 type) {
    if (type == 0)
        CSysService::Update();
    UpdateEngine(type);
    UpdateCameras(type);
    UpdateGameSpaces(type);
    UpdateGame(type);
    if (flags.False(0x100000000))
        UpdateUI(type);
    if (type == 2) {
        SetAllInvokeImmediate();
        ExclusiveUpdateGameSpaces();
        ExclusiveUpdateGame();
        ClearAllInvokeImmediate();
    }
    UpdateSceneGraph(type);
    CGS::FlushDeferred();
}
}

namespace NRadEngine {
TTaskGroup *CncaGame::AddUpdateTaskGroup(unsigned short endpriority) {
    unsigned __int64 tgroupidx;
    TTaskGroup *tgroup;
    if (updatetaskgroups.FindKey(endpriority, tgroupidx)) {
        tgroup = updatetaskgroups.GetValue(tgroupidx);
    } else {
        CTaskScheduler &scheduler = CThreadData<CTaskKernel, 0>::Instance_().Scheduler();
        tgroup = scheduler.AddGroup();
        updatetaskgroups.AddKeyAtIndex(endpriority, tgroup, tgroupidx);
    }
    return tgroup;
}
}

namespace NRadEngine {
unsigned int CncaGame::LockFSFX(__int64 id, CSymbol64 gamespace, unsigned int lock) {
    if (lock) {
        const unsigned int locked = CSysThread::AtomicUpdateVariable64(&fsfxlockid, 0, id);
        if (locked)
            fsfxlockedgamespace = gamespace;
        return locked;
    } else if (fsfxlockid == id) {
        RAD_ASSERT(fsfxlockedgamespace == gamespace);
        fsfxlockedgamespace = kEmptySymbol;
        return CSysThread::AtomicUpdateVariable64(&fsfxlockid, id, 0);
    }
    return 0;
}
}

namespace NRadEngine {
__int64 CncaGame::FSFXLockID() const { return fsfxlockid; }
}
