#include "engine/libs/essentials/cstream.h"
#include "engine/libs/io/cmemstream.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/presence/cpresence.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/threading/cspinlockptr.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/archive/carchiveresource.h"
#include "engine/libs/resource/cresourceinstance.h"
#include "engine/libs/archive/carchiveinstance.h"
#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "game/r14/r14components/cr14batterypackcs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/netservice/nstypes.h"
#include "game/r14/r14game/cr14game.h"
#include "broadcast/cmessageencoder.h"
#include "essentials/csymbol64.h"
#include "numerics/c3vector.h"
#include "script/cscriptinstance.h"
#include "gs/cgtexturecache.h"
#include "containers/cmemblock.h"
#include "containers/ctable.h"
#include "containers/cfreelist.h"
#include "engine/libs/essentials/csymbol64.h"
#include "simulation/cclock.h"

#include "engine/libs/essentials/csymbol64.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { struct SR14SaveSlotEntry; }}
namespace NRadEngine { namespace NRadGame { struct SR14SaveSlot; }}
namespace NRadEngine { namespace NRadGame {
struct SLevelLoadDefaultGameSpaceSize {
public:
    ::NRadEngine::CSymbol64 level;
    unsigned __int64 size;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SLevelLoadDefaultGameSpaceSize) == 16, "sizeof NRadEngine::NRadGame::SLevelLoadDefaultGameSpaceSize");
static_assert(offsetof(::NRadEngine::NRadGame::SLevelLoadDefaultGameSpaceSize, level) == 0, "offsetof NRadEngine::NRadGame::SLevelLoadDefaultGameSpaceSize::level");
static_assert(offsetof(::NRadEngine::NRadGame::SLevelLoadDefaultGameSpaceSize, size) == 8, "offsetof NRadEngine::NRadGame::SLevelLoadDefaultGameSpaceSize::size");
namespace NRadEngine { namespace NRadGame {
struct SSaveSlotEntryCompare {
public:
    static __int64 Compare(const ::NRadEngine::NRadGame::SR14SaveSlotEntry &, const ::NRadEngine::NRadGame::SR14SaveSlotEntry &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SSaveSlotEntryCompare) == 1, "sizeof NRadEngine::NRadGame::SSaveSlotEntryCompare");
namespace NRadEngine { namespace NRadGame {
struct SSaveSlotCompare {
public:
    static __int64 Compare(const ::NRadEngine::NRadGame::SR14SaveSlot &, const ::NRadEngine::NRadGame::SR14SaveSlot &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SSaveSlotCompare) == 1, "sizeof NRadEngine::NRadGame::SSaveSlotCompare");
#include "engine/libs/archive/carchiveinstance.h"
#include "engine/libs/audio/csoundlistener.h"
#include "engine/libs/audio/csoundlistenerlocator.h"
#include "engine/libs/audio/csoundplayer.h"
#include "engine/libs/audio/soundgamesyncs.h"
#include "engine/libs/components/cdialoguescenecs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/csoundcs.h"
#include "engine/libs/containers/cmainargs.h"
#include "engine/libs/containers/cmainargsyntax.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/error/cerrordb.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/events/ceventdb_impl.h"
#include "engine/libs/game/cgamesaveload.h"
#include "engine/libs/game/cgamespaceinitfiber.h"
#include "engine/libs/game/clevelloadset.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/gs/cgdisplay.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/gs/cgrenderpasses.h"
#include "engine/libs/gs/cgs.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/gui/gui.h"
#include "engine/libs/input/cinputdevice.h"
#include "engine/libs/io/cfilesp.h"
#include "engine/libs/io/cmemstream.h"
#include "engine/libs/json/json.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/netservice/cnsprovider.h"
#include "engine/libs/nodes/ccameranode.h"
#include "engine/libs/numerics/c2ivector.h"
#include "engine/libs/os/csysfile.h"
#include "engine/libs/os/csysinfo.h"
#include "engine/libs/os/csysos.h"
#include "engine/libs/os/thread/csysthread_win_xb1.h"
#include "engine/libs/os/utilities/csyssavedata.h"
#include "engine/libs/physics/cphsystem.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/nodes/cphysicsnode.h"
#include "engine/libs/archive/carchive.h"
#include "engine/libs/debug/logging/cdebugcrashreport.h"
#include "engine/libs/io/cfiletypes.h"
#include "game/r14/r14utils/sr14gfxsettings.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/viewer/cviewervrcamera.h"
#include "engine/libs/vr/cvr.h"
#include "essentials/callocatorselect.h"
#include "game/r14/r14components/cr14cuttertoolcs.h"
#include "engine/libs/numerics/cspring.h"
#include "engine/libs/components/canimationcs.h"
#include "game/r14/r14components/cr14radiationshieldscs.h"
#include "game/r14/r14components/cr14scanningtoolcs.h"
#include "game/r14/r14components/cr14spawnpointcs.h"
#include "game/r14/r14components/sr14graboffset.h"
#include "game/r14/r14game/cr14collisionfxhandler.h"
#include "game/r14/r14game/cr14collisionrumblehandler.h"
#include "game/r14/r14game/r14logger.h"
#include "game/r14/r14prencasystems/cr14handcontroller.h"
#include "game/r14/r14utils/cr14cuttingrenderer.h"
#include "game/r14/r14utils/cr14scanrenderer.h"
#include "game/r14/r14utils/cr14starrenderer.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14/r14utils/sr14gamesettings.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include <float.h>
#include "engine/libs/components/ccanvasuics.h"
#include "engine/libs/essentials/csymbol.h"
#include "engine/libs/ui2/cui2.h"
#include "engine/libs/game/cactorexchange.h"
#include "game/r14/r14resources/cr14resources.h"
#include "game/r14/r14components/cr14componentresources.h"
#include "game/r14/r14components/factories_r14components.h"
#include "game/r14/r14components/cr14componentdataregistry.h"
#include "game/r14net/r14netcomponents/cr14netcomponentresources.h"
#include "game/r14net/r14netcomponents/factories_r14netcomponents.h"
using namespace NRadEngine;
typedef CMessageDecoder *PMD;
template <> inline void CFreeListT<unsigned short>::Reset() {
    ranges.iused = 0;
    if (ranges.flags.flags[0] & 3) { ranges.mem = 0; ranges.size = 0; ranges.iallocated = 0; ranges.flags.flags[0] &= ~3u; }
    else if ((~(ranges.flags.flags[0] >> 1) & 1) && ranges.size > 0) { ranges.Resize(0, 1); ranges.iallocated = ranges.iused; }
    maxcount = 0; used = 0;
}

#if defined(LEQ_ANDROID) || defined(LEQ_BOTH)
void leqGameTick(::NRadEngine::NRadGame::CR14Game &);
#endif
#ifdef LEQ_BOTH
#include "engine/libs/gs/leq_backend.h"
#endif
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kSPGlobalGameSpaceName = RAD_SYM("r14_glb_global");
static const CSymbol64 kMPGlobalGameSpaceName = RAD_SYM("r14_glb_global_mp");
static const CSymbol64 kNewGameGameSpaceName = RAD_SYM("gpr_010_pre_tutorial");
static const CSymbol64 kNewGameActiveGameSpaces[2] = {kSPGlobalGameSpaceName, kNewGameGameSpaceName};
static const CSymbol64 kNewGameInactiveGameSpaces[6] = {RAD_SYM("stn_int_itc_master"), RAD_SYM("tst_cin_hud_boot"), RAD_SYM("stn_int_itc_bridge_night"),
                                                        RAD_SYM("stn_int_itc_bridge"), RAD_SYM("stn_int_itc_hallway"), RAD_SYM("tut_master")};
static const CSymbol64 kMenuGameSpaceName = RAD_SYM("mnu_master");
static const CSymbol64 kMPTutGameSpaceName = RAD_SYM("mpl_tut_master");
static const CSymbol64 kMPTutActiveGameSpaces[3] = {kSPGlobalGameSpaceName, kMPTutGameSpaceName, kMenuGameSpaceName};
static const CSymbol64 kPauseReadyEventName = RAD_SYM("pause_ready");
static const CSymbol64 kUnpauseReadyEventName = RAD_SYM("unpause_ready");
static const CSymbol64 kOnPauseEventName = RAD_SYM("onpause");
static const CSymbol64 kOnUnpauseEventName = RAD_SYM("onunpause");
static const CSymbol64 kPauseFinishedEventName = RAD_SYM("pause_finished");
static const CSymbol64 kUnpauseFinishedEventName = RAD_SYM("unpause_finished");
static const CSymbol64 kWaitOnLoadEventName = RAD_SYM("g_menu_load_wait");
static const CSymbol64 kQuitFromGameEventName = RAD_SYM("g_menu_quit_from_game");
static const CSymbol64 kMultiplayerTransitionEventName = RAD_SYM("g_menu_mp_transition");
static const CSymbol64 kEventBeginMultiplayer = RAD_SYM("MultiplayerStart");
static const C3Vector kDefaultOffset = C3Vector(1684.75098f, 171.462997f, 3321.41895f).Normalized() * 1000.0f;
static const CSymbol64 kCR14GameError = RAD_SYM("CR14Game Error: ");
static CSymbol64 kSysGamespaceNames[2] = {kSPGlobalGameSpaceName, kMenuGameSpaceName};
SLevelLoadDefaultGameSpaceSize kGameSpaceDefaults[22] = {
    {RAD_SYM("r14_glb_global"), 0x800000},
    {RAD_SYM("gpr_030_exterior_missions"), 0x300000},
    {RAD_SYM("mnu_master"), 0x400000},
    {RAD_SYM("stn_ext_itc_station_front"), 0x600000},
    {RAD_SYM("min_itc_dig_a"), 0x900000},
    {RAD_SYM("stn_ext_itc_containers_a"), 0x400000},
    {RAD_SYM("stn_ext_itc_satellites"), 0x600000},
    {RAD_SYM("min_itc_dig_b"), 0x800000},
    {RAD_SYM("min_itc_master"), 0x1800000},
    {RAD_SYM("stn_int_itc_airlock"), 0x400000},
    {RAD_SYM("stn_ext_itc_station_back"), 0x300000},
    {RAD_SYM("stn_ext_itc_containers_b"), 0x200000},
    {RAD_SYM("r14_glb_global_cube_sats"), 0xa00000},
    {RAD_SYM("gpr_020_post_tutorial"), 0x400000},
    {RAD_SYM("stn_int_itc_master"), 0x800000},
    {RAD_SYM("stn_int_itc_liv"), 0x400000},
    {RAD_SYM("stn_int_itc_bridge_night"), 0xe00000},
    {RAD_SYM("stn_int_itc_hallway"), 0x600000},
    {RAD_SYM("stn_int_itc_bridge"), 0xb00000},
    {RAD_SYM("gpr_020_post_tutorial_transitions"), 0x400000},
    {RAD_SYM("stn_int_itc_bridge_day"), 0x400000},
    {RAD_SYM("stn_int_itc_disc"), 0xa00000},
};
void R14InstallComponentSystemShutdownPriorities(CComponentSystemPriorities &);
void R14InstallComponentSystemEnablePriorities(CComponentSystemPriorities &);
void R14NetInstallComponentSystemEnablePriorities(CComponentSystemPriorities &);
void R14InstallComponentSystemDisablePriorities(CComponentSystemPriorities &);
void R14InstallComponentSystemSaveLoadPriorities(CComponentSystemPriorities &);
static void GetSettingsPath(CFixedStringT<512> &path, unsigned int multiplayer) {
    CFixedStringT<512> appdata;
    CSysInfo::GetLocalAppDataDirectory(appdata);
    if (multiplayer)
        path.SPrintF("%s/RAD/LoneEcho/settings_mp.json", appdata.Ascii());
    else
        path.SPrintF("%s/RAD/LoneEcho/settings_sp.json", appdata.Ascii());
    CFileSp::ResolvePathSeparator(path, 0);
}
}}

namespace NRadEngine { namespace NRadGame {
static void ParticleConfigVar(unsigned int &var, unsigned __int64 value) { var = value > 0 ? (unsigned int)value : var; }
}}

namespace NRadEngine { namespace NRadGame {

inline unsigned __int64 CR14Game::PlayedDuration() const { return (unsigned __int64)clock->TotalTimeSeconds() - beginsessionts + startduration; }
unsigned int CR14Game::CanReset() const { return disableresetcnt == 0; }
}}
namespace NRadEngine {
extern const float kR14PauseDelay;
extern const unsigned __int64 kR14EnableClientTelemetry;
extern const unsigned __int64 kR14MaxPointSpriteParticles;
extern const unsigned __int64 kR14MaxBSpriteParticles;
extern const unsigned __int64 kR14MaxMeshParticles;
extern const unsigned __int64 kR14MaxRibbonParticles;
extern const unsigned __int64 kR14MaxPSpriteSystems;
extern const unsigned __int64 kR14MaxBSpriteSystems;
extern const unsigned __int64 kR14MaxMeshSystems;
extern const unsigned __int64 kR14MaxRibbonSystems;
extern const unsigned __int64 kR14MaxNewSystemsPerFrame;
extern const unsigned __int64 kR14AvgDrawsPerMeshInst;
extern const float kR14NearPlane;
extern const float kR14FarPlane;
extern const float kR14FOV;
void SetActiveLanguageIndex(unsigned __int64);
extern const unsigned __int64 kR14PauseWhenHMDRemoved;
extern const unsigned __int64 kR14DisableWorldTranslation;
static const unsigned int kMSAASampleCounts[3] = {1, 2, 4};
extern const unsigned __int64 kR14Demo;
extern const unsigned __int64 kR14NoOVRPlatform;
extern const char *const kOculusAppSpID;
extern const char *const kOculusAppMpID;
extern const unsigned __int64 kDoTouchControls;
extern const float kR14CaptureGamma;
extern const float kR14Gamma;
namespace NRadGame { namespace NR14Net { extern const unsigned __int64 kClientVersion; }}
}
inline __int64 NRadEngine::NRadGame::SSaveSlotEntryCompare::Compare(const SR14SaveSlotEntry &a, const SR14SaveSlotEntry &b) {
    if (a.timestamp < b.timestamp)
        return 1;
    else if (a.timestamp > b.timestamp)
        return -1;
    return 0;
}
inline __int64 NRadEngine::NRadGame::SSaveSlotCompare::Compare(const SR14SaveSlot &a, const SR14SaveSlot &b) {
    if (a.saves.Empty() && b.saves.Empty())
        return 0;
    else if (a.saves.Empty())
        return -1;
    else if (b.saves.Empty())
        return 1;
    return SSaveSlotEntryCompare::Compare(a.saves[0], b.saves[0]);
}
namespace NRadEngine { namespace NRadGame {
int SR14SaveHeader::SaveLoad(CGameSaveStream &s) {
    CSymbol64 name = RAD_SYM("save file header");
    s.BeginBlock(name, 0);
    s.Copy(title);
    s.Copy(duration);
    s.Copy(majorversion);
    s.EndBlock(name);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14RefreshSaveSlotsFiber::Run() {
    CSystemAllocatorSelect as_;
    saveslots->RemoveAll();
    CTable<CFixedStringT<512> > files;
    CSysSaveData::EnumerateGameData(files);
    CFiber::Suspend(0);
    for (unsigned __int64 fileidx = 0; fileidx < files.Used(); ++fileidx) {
        const CFixedStringT<512> fullname = files[fileidx];
        unsigned __int64 splitidx = fullname.IndexOf(CFileSp::PathSeparator(), 1, 0);
        if (splitidx == (unsigned __int64)-1)
            continue;
        const CFixedStringT<512> slotname = fullname.SubStringUTF8(0, splitidx);
        const CFixedStringT<512> filename = fullname.SubStringUTF8(splitidx + 1, (unsigned __int64)-1);
        unsigned __int64 slotidx = 0;
        for (; slotidx < saveslots->Used(); ++slotidx) {
            if ((*saveslots)[slotidx].name.Equal(slotname.Ascii(), 1))
                break;
        }
        if (slotidx >= saveslots->Used()) {
            saveslots->Grow();
            saveslots->GetLast().name = slotname;
        }
        SR14SaveSlot &slot = (*saveslots)[slotidx];
        slot.saves.Grow();
        SR14SaveSlotEntry &entry = slot.saves.GetLast();
        entry.filename = filename;
        CSysSaveData::TimeStamp(fullname, entry.timestamp);
        loadingheader = 1;
        curheader = &entry.header;
        gamesaveload->Load(fullname.Ascii());
        while (loadingheader)
            CFiber::Suspend(0);
        if (entry.header.majorversion != 0x596c0556)
            slot.saves.RemoveLast();
    }
    for (unsigned __int64 i = 0; i < saveslots->Used(); ++i) {
        SR14SaveSlot &slot = (*saveslots)[i];
        slot.saves.Sort<SSaveSlotEntryCompare>();
    }
    saveslots->Sort<SSaveSlotCompare>();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14RefreshSaveSlotsFiber::LoadHeader(CGameSaveStream &s) {
    RAD_ASSERT(loadingheader);
    loadingheader = 0;
    s.SetError(curheader->SaveLoad(s));
    if (s.Error()) {
        curheader->title = "";
        curheader->duration = 0;
        curheader->majorversion = (unsigned __int64)-1;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::GuiAssetsCB(void *cxt) {
    OutputError(NRadGui::AddFont(RAD_SYM("arielroundedb24"), "Nunito", "Bold", 24.0f, C2Vector(0.0f)), NWriteLog::eError);
    OutputError(NRadGui::AddFont(RAD_SYM("arielroundedb48"), "Nunito", "Bold", 48.0f, C2Vector(0.0f)), NWriteLog::eError);
    OutputError(NRadGui::AddFont(RAD_SYM("DefaultFont"), "LiberationSerif", "Regular", 24.0f, C2Vector(0.0f)), NWriteLog::eError);
    OutputError(NRadGui::AddFont(RAD_SYM("TimesNewRoman-Small"), "LiberationSerif", "Regular", 16.0f, C2Vector(0.0f)), NWriteLog::eError);
    OutputError(NRadGui::AddFont(RAD_SYM("TimesNewRoman-Medium"), "LiberationSerif", "Regular", 24.0f, C2Vector(0.0f)), NWriteLog::eError);
    OutputError(NRadGui::AddFont(RAD_SYM("TimesNewRoman-Large"), "LiberationSerif", "Regular", 48.0f, C2Vector(0.0f)), NWriteLog::eError);
    OutputError(NRadGui::AddFont(RAD_SYM("TimesNewRoman-HUGE"), "LiberationSerif", "Regular", 72.0f, C2Vector(0.0f)), NWriteLog::eError);
    OutputError(NRadGui::AddFont(RAD_SYM("Arial-Small"), "LiberationSans", "Regular", 16.0f, C2Vector(0.0f)), NWriteLog::eError);
    OutputError(NRadGui::AddFont(RAD_SYM("Arial-Medium"), "LiberationSans", "Regular", 24.0f, C2Vector(0.0f)), NWriteLog::eError);
    OutputError(NRadGui::AddFont(RAD_SYM("Arial-Large"), "LiberationSans", "Regular", 46.0f, C2Vector(0.0f)), NWriteLog::eError);
    OutputError(NRadGui::AddFont(RAD_SYM("Arial-HUGE"), "LiberationSans", "Regular", 72.0f, C2Vector(0.0f)), NWriteLog::eError);
    OutputError(NRadGui::AddFont(RAD_SYM("ui_font_small"), "LiberationSans", "Regular", 16.0f, C2Vector(0.0f)), NWriteLog::eError);
    OutputError(NRadGui::AddFont(RAD_SYM("ui_font_medium"), "LiberationSans", "Regular", 24.0f, C2Vector(0.0f)), NWriteLog::eError);
    OutputError(NRadGui::AddFont(RAD_SYM("ui_font_large"), "LiberationSans", "Regular", 48.0f, C2Vector(0.0f)), NWriteLog::eError);
    OutputError(NRadGui::AddFont(RAD_SYM("ui_font_huge"), "LiberationSans", "Regular", 72.0f, C2Vector(0.0f)), NWriteLog::eError);
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14Game::ConfigureEngine(CEngineConfig &config) {
    RAD_CHECK_RETURN(CncaGame::ConfigureEngine(config));
    config.renderconfig.enablevr = flags.False(0x40000000000000LL);
    config.renderconfig.enableoutlinerendering = 1;
    config.renderconfig.enabledecals = 0;
    config.flags.SetTo(0x2000, flags.True(0x40000000000000LL));
    config.flags.SetTo(0x1000, flags.True(0x8000000000LL));
    LoadSettings(MultiplayerApp());
#ifdef LEQ_BOTH
    gLeqVulkan = NLeq::ChooseVulkan(gfxsettings.renderer == 1);  // before anything of gs/ or vr/ runs
#endif
    if (flags.True(0x1000000000LL) && msaamode != gfxsettings.msaa) {
        gfxsettings.qualitylevel = (EGfxQualityLevel)0;
        gfxsettings.msaa = msaamode;
    }
    if (flags.True(0x20000000000LL)) {
        C2iVector capturesize(1920, 1080);
        gfxsettings.fullscreen = 1;
        gfxsettings.resolutionscale = 1.0f;
        gfxsettings.adaptiveresolution = 0;
        config.targetfswidth = capturesize.x;
        config.targetfsheight = capturesize.y;
        config.extents = CiQuad(0, 0, capturesize.x, capturesize.y);
        CVR::SetRTSizeOverride(capturesize);
    }
    if (vrscale != 0.0f)
        gfxsettings.resolutionscale = vrscale;
    if (flags.True(0x8000000))
        gfxsettings.fullscreen = 1;
    if (displayidx != 0xffffffff)
        gfxsettings.display = displayidx;
    ApplyInitialGfxSettings(gfxsettings, config);
    config.flags.Set(0x20);
    SGParticleConfig &particleconfig = config.renderconfig.particleconfig;
    ParticleConfigVar(particleconfig.maxpointspriteparticles, kR14MaxPointSpriteParticles);
    ParticleConfigVar(particleconfig.maxbspriteparticles, kR14MaxBSpriteParticles);
    ParticleConfigVar(particleconfig.maxmeshparticles, kR14MaxMeshParticles);
    ParticleConfigVar(particleconfig.maxribbonparticles, kR14MaxRibbonParticles);
    ParticleConfigVar(particleconfig.maxpspritesystems, kR14MaxPSpriteSystems);
    ParticleConfigVar(particleconfig.maxbspritesystems, kR14MaxBSpriteSystems);
    ParticleConfigVar(particleconfig.maxmeshsystems, kR14MaxMeshSystems);
    ParticleConfigVar(particleconfig.maxribbonsystems, kR14MaxRibbonSystems);
    ParticleConfigVar(particleconfig.maxnewsystemsperframe, kR14MaxNewSystemsPerFrame);
    ParticleConfigVar(particleconfig.avgdrawspermeshinst, kR14AvgDrawsPerMeshInst);
    config.sections.Set(0x80);
    config.flags.Set(0x4000);
    if (mpflags.False(1)) {
        config.customrenderpasses.Grow(SCustomRenderPass(&cuttingrenderer, RAD_SYM("RP_Begin")));
        config.customrenderpasses.Grow(SCustomRenderPass(&starrenderer, CGRenderPassMain::Identity_()));
        config.appid = "r14netclient";
    } else {
        config.appid = "r14netserver";
    }
    config.flags.SetTo(0x8000, flags.False(0x40000000000000LL));
    config.guifproc = GuiAssetsCB;
    const char *logname = "r14";
    if (MultiplayerApp())
        logname = mpflags.True(1) ? "r14(server)" : "r14(client)";
    NR14Logger::Initialize(config, logname, logpath.Length() ? logpath.Ascii() : 0);
    if (kR14EnableClientTelemetry)
        config.sections.Set(0x40);
    config.currentlanguageid = languageaudioid;
    return 0;
}
}}

#define LINE_3174(line2019, line2020) line2020

namespace NRadEngine { namespace NRadGame {
int CR14Game::InitEngine() {
#ifdef LEQ_ANDROID
    LEQ_ZONE("init engine");
#endif
    CArchive::IgnoreAssetType(RAD_SYM("CGameSceneResourceWin7"));
    CArchive::IgnoreAssetType(RAD_SYM("CRadSourceResourceWin7"));
    CPhysicsNode::SetInitialZoneGridSize(1.5f);
    menuclock = RAD_NEW(CClock)();
    RAD_RETURN_ON_ERROR(CncaGame::InitEngine());

    gfxsettings.display = CGRenderConfig::DisplayIndex();
    if (flags.True(0x4000000000000000LL)) {
        AutoPickGfxSettings(gfxsettings);
        flags.Clear(0x4000000000000000LL);
        SaveSettings(0);
        SaveSettings(1);
    }
    ApplyRuntimeGfxSettings(gfxsettings);

    CFixedStringT<512> working;
    CSysInfo::GetExecutableDirectory(working);
    CGlobal<CFileTypes>::Instance_().RegisterType(RAD_SYM("CPlugin"), working.Ascii(), 0, (unsigned __int64)-1, 0);

    unsigned __int64 nsprovider;
    unsigned __int64 userprovider;
    if (!kR14NoOVRPlatform && mpflags.False(2)) {
        CJson ovrconfig;
        ovrconfig.SetString("appid", flags.False(0x800000000000000LL) ? kOculusAppSpID : kOculusAppMpID);
        ovrconfig.SetInt("mp|clientversion", NR14Net::kClientVersion);
        if (OutputError(CNSProvider::Create(ovrprovider, "pnsovr.dll", &ovrconfig), NWriteLog::eError))
            return AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14game/cr14game.cpp", 0x28c, RAD_SYM("OVREntitlementFail"),
                                        "Failed entitlement check. You must have purchased and downloaded the application via the Oculus store. If you feel this message is in error, try restarting the Oculus service from Oculus Home (Settings > Beta > Restart Oculus)."));
        CNSProvider::InitGlobals(ovrprovider, CJson::Allocator());
        nsprovider = ovrprovider;
        if (Demo()) {
            RAD_RETURN_ON_ERROR(CNSProvider::Create(dmoprovider, "pnsdemo.dll", 0));
            CNSProvider::InitGlobals(dmoprovider, CJson::Allocator());
            userprovider = dmoprovider;
        } else {
            userprovider = ovrprovider;
        }
    } else {
        RAD_RETURN_ON_ERROR(CNSProvider::Create(dmoprovider, "pnsdemo.dll", 0));
        CNSProvider::InitGlobals(dmoprovider, CJson::Allocator());
        userprovider = dmoprovider;
        nsprovider = userprovider;
    }
    radprovider = 0;
    unsigned __int64 voipprovider = radprovider;
    netgame = RAD_NEW(CR14NetGame)(*this, nsprovider, userprovider, voipprovider, mpflags, usercfgpath.Length() ? usercfgpath.Ascii() : 0);
    RAD_RETURN_ON_ERROR(netgame->InitializeStatusQueries());
    if (mpflags.True(1) && args->ArgValid("-publishgamedata")) {
        const char *alias = "";
        float frequency = 1.0f;
        const unsigned __int64 nparams = args->GetNumParameters("-publishgamedata");
        if (nparams > 0) {
            RAD_RETURN_ON_ERROR(args->GetParameter("-publishgamedata", alias, 0));
            if (nparams > 1)
                RAD_RETURN_ON_ERROR(args->GetParameterAsReal("-publishgamedata", frequency, 1));
        }
        RAD_RETURN_ON_ERROR(netgame->InitializeSessionPublisher(alias, frequency));
    }

    if (flags.True(0x20000000000LL)) {
        CGRenderConfig::SetEnableMultiResVR(0);
        CGRenderConfig::SetEnableVRVSync(1);
        CGRenderConfig::SetDisplayGamma(kR14CaptureGamma);
        CGRenderConfig::SetForceVRMonoRender(1);
    } else {
        CGRenderConfig::SetDisplayGamma(kR14Gamma);
    }
    if (CGRenderConfig::VREnabled())
        CGRenderConfig::SetPSSMLambda(0.9f);
    CGRenderConfig::SetEnableBackgroundTAA(0);
    CGRenderConfig::SetEnableBackgroundMultiRes(0);
    CGRenderConfig::SetEnableAutoExposure(0);

    cfxhandler = RAD_NEW(CR14CollisionFXHandler)(this);
    crumblehandler = RAD_NEW(CR14CollisionRumbleHandler)();

    CGlobal<CEngine> engine(0);
    CPhZone *zone = engine->RootNode3D()->Zone().ResolveZone();
    RAD_ASSERT(zone);
    zone->SetSubstepsDisabled(1);
    zone->SetMaxSweptDistance(40.0f);
    zone->SetRunPreSolverHitDetectionConstraints(1);
    CGlobal<CPhSystem>::Instance()->SetFixedTimeStep(0);
    RAD_RETURN_ON_ERROR(gameplayconstraintsolver.Initialize(zone));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14Game::ShutdownEngine() {
    if (cfxhandler) {
        RAD_DELETE(cfxhandler);
        cfxhandler = 0;
    }
    if (crumblehandler) {
        RAD_DELETE(crumblehandler);
        crumblehandler = 0;
    }
    RAD_CHECK_RETURN(gameplayconstraintsolver.Shutdown());
    if (netgame) {
        netgame->ShutdownStatusQueries();
        RAD_DELETE(netgame);
        netgame = 0;
    }
    CNSProvider::Destroy(dmoprovider);
    if (radprovider)
        CNSProvider::Destroy(radprovider);
    CNSProvider::Destroy(ovrprovider);
    dmoprovider = 0;
    radprovider = 0;
    ovrprovider = 0;
    if (menuclock) {
        RAD_DELETE(menuclock);
        menuclock = 0;
    }
    RAD_CHECK_RETURN(CncaGame::ShutdownEngine());
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14Game::InitFactories() {
    RAD_RETURN_ON_ERROR(CRxGame::InitFactories());
    CR14Resources::InstallFactories();
    CR14ComponentResources::InstallFactories();
    CR14ComponentSystems::InstallFactories();
    CR14ComponentDataRegistry::InstallFactories(componentdatareg);
    CR14NetComponentResources::InstallFactories();
    CR14NetComponentSystems::InstallFactories();
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14Game::ShutdownFactories() {
    RAD_RETURN_ON_ERROR(CRxGame::ShutdownFactories());
    CR14NetComponentSystems::UninstallFactories();
    CR14NetComponentResources::UninstallFactories();
    CR14ComponentSystems::UninstallFactories();
    CR14ComponentResources::UninstallFactories();
    CR14Resources::UninstallFactories();
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14Game::InitGameData() {
    gamedataarchive = RAD_NEW(CArchiveInstance)();
    int gderr = gamedataarchive->LoadAndInit(RAD_SYM("r14gamedata"), 0);
    if (gderr != 0) {
        if (gamedataarchive->Loaded())
            OutputError(gamedataarchive->UnloadAndShutdown(), NWriteLog::eError);
        RAD_DELETE(gamedataarchive);
        return gderr;
    } else {
        do { if (gderr != 0) ProxyHandleError(gderr); } while (0);
    }
    gamesettings.Apply();
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
 void R14InstallComponentScriptNodeBindings();}}
namespace NRadEngine { namespace NRadGame {
 void R14NetInstallComponentScriptNodeBindings();
}}
namespace NRadEngine { namespace NRadGame {
int CR14Game::InitScriptNodes() { RAD_RETURN_ON_ERROR(CRxGame::InitScriptNodes()); R14InstallComponentScriptNodeBindings(); R14NetInstallComponentScriptNodeBindings(); return 0; }
}}

namespace NRadEngine { namespace NRadGame {
int CR14Game::InitSaveLoad() {
    if (int erval = CncaGame::InitSaveLoad())
        return erval;
    flags.SetTo(0x2000, 1);
    RefreshSaveSlots();
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14Game::InitComponentResourceLoadCallbacks() {
    RAD_RETURN_ON_ERROR(CRxGame::InitComponentResourceLoadCallbacks());
    RAD_RETURN_ON_ERROR(CR14ComponentResources::InstallLoadCallbacks(componentresourceloadcbs));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14Game::InitComponentPriorities() {
    R14InstallComponentSystemShutdownPriorities(compsysshutdownpriorities);
    R14InstallComponentSystemEnablePriorities(compsysenablepriorities);
    R14NetInstallComponentSystemEnablePriorities(compsysenablepriorities);
    R14InstallComponentSystemDisablePriorities(compsysdisablepriorities);
    R14InstallComponentSystemSaveLoadPriorities(compsyssaveloadpriorities);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14Game::InitCreateGamespaces() {
    gamespaceinit.Setup(CMemParmsT<unsigned __int64>(0x20, 0, CMemoryContext::CurrentPtr()));
    gamespaceshutdown.Setup(CMemParmsT<unsigned __int64>(0x20, 0, CMemoryContext::CurrentPtr()));
    gamespaces.Setup(CMemParmsT<unsigned __int64>(0x20, 0, CMemoryContext::CurrentPtr()));
    disabledgamespaces.Setup(CMemParmsT<unsigned __int64>(0x20, 0, CMemoryContext::CurrentPtr()));
    levelset.Setup(CMemParmsT<unsigned __int64>(0x20, 0, CMemoryContext::CurrentPtr()));
    if (MultiplayerApp() && flags.False(0x1000000000000000LL)) {
        RAD_CHECK_RETURN(BeginMultiplayer());
    } else if (startlevel == kEmptySymbol) {
        SetStarRenderingIntensity(0.0f);
        sysgamespaces[1] = CreateGameSpace(SLevelLoad(kSysGamespaceNames[1], 0, C3Vector::realmax), 1, kDefaultPrimaryLevelLoadTimeSlice);
        sysgamespaces[1]->SetNoSave(1);
        sysgamespaces[1]->SetClock(menuclock);
        RequireGameSpace(kSysGamespaceNames[1], 1);
        sysgamespaces[1]->RegisterEventListener<SComponentEvent, CR14Game, &CR14Game::EventCB>(this, kUnpauseReadyEventName);
        r14gamemode = eMenuGameMode;
    } else {
        RAD_CHECK_RETURN(CreateStartGamespaces());
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14Game::CreateStartGamespaces() {
    BeginSetNewSaveSlot();
    RAD_CHECK_RETURN(ShutdownGamespaces());
    const float timeslice = kDefaultPrimaryLevelLoadTimeSlice;
    r14gamemode = eGameplayGameMode;
    CreateGameSpace(SLevelLoad(kSysGamespaceNames[0], 0, C3Vector::realmax), 1, timeslice);
    SLevelLoad leveldesc;
    leveldesc.levelname = startlevel;
    leveldesc.startdisabled = 0;
    CreateGameSpace(leveldesc, 1, timeslice);
    CreateMenuGamespaces();
    WaitOnLevelLoads(1);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::CreateMenuGamespaces() {
    for (unsigned __int64 i = 1; i < sizeof(kSysGamespaceNames) / sizeof(kSysGamespaceNames[0]); ++i) {
        SLevelLoad desc(kSysGamespaceNames[i], 1, C3Vector::realmax);
        sysgamespaces[i] = CreateGameSpace(desc, 1, -1.0f);
        sysgamespaces[i]->SetNoSave(1);
        sysgamespaces[i]->SetClock(menuclock);
        RequireGameSpace(kSysGamespaceNames[i], 1);
    }
    sysgamespaces[1]->RegisterEventListener<SComponentEvent, CR14Game, &CR14Game::EventCB>(this, kUnpauseReadyEventName);
}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14Game::InitUI() {
    RAD_CHECK_RETURN(CncaGame::InitUI());
    CArchiveSelect a_(&gamedataarchive->Archive());
    return ui2.LoadFonts("game/json/r14/config/r14ui_font_config.json");
}
}
}

namespace NRadEngine { namespace NRadGame {
int CR14Game::ShutdownUI() {
    RAD_CHECK_RETURN(CncaGame::ShutdownUI());
    RAD_CHECK_RETURN(fontarial24.UnloadAndShutdown());
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::InitializeGlobalGamespace(CncaGameSpace *gs) {
    CAllocatorSelect sas_(&CMemoryContext::System());
    sysgamespaces[0] = gs;
    CncaGameSpace *globalgs = gs;
    hplayernav.Find(gs->GetMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
    CR14PlayerNavCS::MT *playernavcs = hplayernav.ComponentSystem<CR14PlayerNavCS>();
    const SCompactPoolHandle hplayernavpool = hplayernav.Component();
    if (!hplayernav.Valid()) {
        OutputError(AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14game/cr14game.cpp", RAD_BUILD_LINE(0x457, LINE_3174(0x45a, 0x45f)), kCR14GameError,
                                         "Missing player actor in the global gamespace: %s", gs->LevelName().String())),
                    NWriteLog::eError);
        CSysOS::HardExit(1);
        return;
    }
    dialoguescenecs = gs->FindComponentSystem<CDialogueSceneCS>();
    if (!dialoguescenecs) {
        OutputError(AddErrorImpl(CErrMsg(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14game/cr14game.cpp", RAD_BUILD_LINE(0x45f, LINE_3174(0x462, 0x467)), kCR14GameError,
                                         "Missing a CDialogueSceneCS in the global gamespace: %s", gs->LevelName().String())),
                    NWriteLog::eError);
        CSysOS::HardExit(1);
        return;
    }
    CSoundPlayer *soundsystem = CGlobal<CEngine>::Instance()->SoundSystem();
    if (soundsystem) {
        SListenerHandle *listhnd = playernavcs->ListenerHandle(hplayernavpool);
        SListenerLocatorHandle *listlochnd = playernavcs->ListenerLocatorHandle(hplayernavpool);
        if (listhnd && listhnd->Valid())
            listhnd->listener->LinkToParent(gs->Level());
        if (listlochnd && listlochnd->Valid())
            listlochnd->listenerlocator->LinkToParent(gs->Level());
    }
    CGlobal<CPhSystem> physsystem;
    physsystem->SetNetAcceleration(C3Vector::zero);
    crumblehandler->Initialize(globalgs);
    if (flags.True(0x200000000000000LL)) {
        mcdeviceidx = input.AddDevice(&CGlobal<CInputDeviceSet>::Instance()->MotionController(0));
        input.Bind(0, 0x1a, mcdeviceidx);
    }
    pausereadycb = globalgs->RegisterEventListener<SComponentEvent, CR14Game, &CR14Game::EventCB>(this, kPauseReadyEventName);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::ShutdownGlobalGamespace(CncaGameSpace *gs) {
    CAllocatorSelect sas_(&CMemoryContext::System());
    if (flags.True(0x200000000000000LL) && mcdeviceidx != -1) {
        input.ClearBinding(0, 0x1a, mcdeviceidx);
        input.ClearDevice(mcdeviceidx);
        mcdeviceidx = -1;
    }
    if (pausereadycb != -1) {
        gs->UnregisterEventListener<SComponentEvent>(pausereadycb);
        pausereadycb = -1;
    }
    dialoguescenecs = 0;
    hplayernav.Invalidate();
    sysgamespaces[0] = 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::OnDynamicLevelCreate(CncaGameSpace *gs) { gs->LinkToParent(sysgamespaces[0]); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::OnLevelLoad(CncaGameSpace *gamespace_) {
    CncaGame::OnLevelLoad(gamespace_);
    if (netgame->flags.True(0x800))
        netgame->OnLevelLoad(gamespace_);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::OnLevelUnload(CncaGameSpace *gs) {
    CncaGame::OnLevelUnload(gs);
    if (netgame->Initialized())
        netgame->OnLevelUnload(gs);
    CAllocatorSelect as_(gs->Allocator());
    CncaGameSpace *globalgamespace = sysgamespaces[0];
    if (globalgamespace) {
        CR14ScanningToolCS *scancs = globalgamespace->FindComponentSystem<CR14ScanningToolCS>();
        if (scancs)
            scancs->OnLevelUnload(gs->LevelName());
    }
    if (gs == globalgamespace)
        ShutdownGlobalGamespace(gs);
    if (gs == sysgamespaces[1])
        sysgamespaces[1] = 0;
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14Game::PauseActiveGameSpaces() {
    if (hplayernav.Valid()) {
        const CR14PlayerNavCS *playernav = hplayernav.ComponentSystem<CR14PlayerNavCS>()->GetST();
        const SCompactPoolHandle pncomp = hplayernav.Component();
        for (unsigned __int64 i = 0; i < 2; ++i) {
            if (playernav->IsHoldingObject(pncomp, (EArm)i)) {
                pausesavedgrabs[i].holding = 1;
                pausesavedgrabs[i].holdable = playernav->HeldGrabAttachInfo(pncomp, (EArm)i);
                pausesavedgrabs[i].holdable.overrideattachobjecttohand = 1;
                pausesavedgrabs[i].holdable.attachobjecttohand = playernav->GrabOffset(pncomp, (EArm)i);
            } else {
                pausesavedgrabs[i].holding = 0;
            }
        }
    }
    inactivegameplaylevelnames.RemoveAll();
    for (unsigned __int64 i = 0; i < disabledgamespaces.Used(); ++i) {
        CncaGameSpace *gs = disabledgamespaces.GetValue(i);
        inactivegameplaylevelnames.Grow(gs->LevelName());
    }
    activegameplaylevelnames.RemoveAll();
    if (dialoguescenecs)
        dialoguescenecs->SetShouldAbortOnGamespaceDisabled(0);
    CTable<CncaGameSpace *> dmqgamespaces;
    dmqgamespaces.Setup(CMemParmsT<unsigned __int64>(gamespaces.Used(), 0, CThreadData<CStackAllocator, 0>::Instance()));
    dmqgamespaces.GrowAll();
    for (unsigned __int64 i = 0; i < gamespaces.Used(); ++i) {
        dmqgamespaces[i] = gamespaces.GetValue(i);
        gamespaces.GetValue(i)->MethodQueue().SetInvokeImmediate();
    }
    while (gamespaces.Used() != 0) {
        CncaGameSpace *gs = gamespaces.GetValue(0);
        activegameplaylevelnames.Grow(gs->LevelName());
        DisableGameSpace(gs);
    }
    if (dialoguescenecs)
        dialoguescenecs->SetShouldAbortOnGamespaceDisabled(1);
    for (unsigned __int64 i = 0; i < dmqgamespaces.Used(); ++i)
        dmqgamespaces[i]->MethodQueue().ClearInvokeImmediate();
    for (unsigned __int64 i = 0; i < gamespaceinit.Used(); ++i) {
        CGameSpaceInitFiber *gsinit = gamespaceinit[i];
        if (!gsinit->StartDisabled()) {
            activegameplaylevelnames.Grow(gsinit->levelname);
            gsinit->SetStartDisabled(1);
        }
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14Game::UnpauseActiveGameSpaces() {
    CTable<CncaGameSpace *> dmqgamespaces;
    dmqgamespaces.Setup(CMemParmsT<unsigned __int64>(activegameplaylevelnames.Used(), 0, CThreadData<CStackAllocator, 0>::Instance()));
    dmqgamespaces.GrowAll();
    for (unsigned __int64 i = 0; i < dmqgamespaces.Used(); ++i) {
        dmqgamespaces[i] = GameSpace(activegameplaylevelnames[i]);
        dmqgamespaces[i]->MethodQueue().SetInvokeImmediate();
    }
    for (unsigned __int64 i = 0; i < activegameplaylevelnames.Used(); ++i) {
        const CSymbol64 levelname = activegameplaylevelnames[i];
        CncaGameSpace *gs = GameSpace(levelname);
        EnableGameSpace(gs);
        for (unsigned __int64 j = 0; j < gamespaceinit.Used(); ++j) {
            CGameSpaceInitFiber *gsinit = gamespaceinit[j];
            if (gsinit->levelname == levelname) {
                gsinit->SetStartDisabled(0);
                break;
            }
        }
    }
    for (unsigned __int64 i = 0; i < 2; ++i) {
        if (pausesavedgrabs[i].holding && pausesavedgrabs[i].holdable.ti.Valid()) {
            const EArm arm = (EArm)i;
            CR14PlayerNavCS *playernav = hplayernav.ComponentSystem<CR14PlayerNavCS>()->GetST();
            const SCompactPoolHandle pncomp = hplayernav.Component();
            SGrabAttachInfo &holdable = pausesavedgrabs[i].holdable;
            playernav->HandControllerST(pncomp).AttachToHoldable(arm, holdable, 1, 0);
            SR14GrabOffset offset;
            offset.priority = (SR14GrabOffset::EGrabOffsetPriority)200;
            offset.transform = playernav->GrabOffset(pncomp, arm);
            offset.arm = arm;
            playernav->AddGrabOffset(pncomp, offset);
            playernav->HandControllerST(pncomp).DisableGripBreakUntilRelease(arm);
        }
    }
    for (unsigned __int64 i = 0; i < dmqgamespaces.Used(); ++i)
        dmqgamespaces[i]->MethodQueue().ClearInvokeImmediate();
    if (sysgamespaces[1])
        DisableGameSpace(sysgamespaces[1]);
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14Game::PreprocessCommandLine() {
    RAD_RETURN_ON_ERROR(CncaGame::PreprocessCommandLine());
    if (args->ArgValid("-novr"))
        flags.Set(0x40000000000000LL);
    if (args->ArgValid("-teststart"))
        flags.Set(0x2000000000LL);
    if (args->ArgValid("-usetouch"))
        flags.Set(0x200000000000000LL);
    if (kR14Demo)
        flags.Set(0x20000000000000LL);

    if (args->ArgValid("-usercfgpath")) {
        const unsigned __int64 argcnt = args->GetNumParameters("-usercfgpath");
        if (argcnt == 1) {
            const char *v = 0;
            RAD_RETURN_ON_ERROR(args->GetParameter("-usercfgpath", v, 0));
            if (v)
                usercfgpath.Append(v);
        }
    }
    if (args->ArgValid("-logpath")) {
        const unsigned __int64 argcnt = args->GetNumParameters("-logpath");
        if (argcnt == 1) {
            const char *v = 0;
            RAD_RETURN_ON_ERROR(args->GetParameter("-logpath", v, 0));
            if (v)
                logpath.Append(v);
        }
    }

    if (args->ArgValid("-mp"))
        flags.Set(0x800000000000000LL);
    if (args->ArgValid("-mpmnu"))
        flags.Set(0x1000000000000000LL | 0x800000000000000LL);
    if (args->ArgValid("-lobbyid")) {
        flags.Set(0x800000000000000LL);
        flags.Clear(0x1000000000000000LL);
        const char *lobbyid;
        RAD_RETURN_ON_ERROR(args->GetParameter("-lobbyid", lobbyid, 0));
        startlobbyid.FromString(CUuidString(lobbyid));
    }
    if (args->ArgValid("-lobbyaddr")) {
        flags.Set(0x800000000000000LL);
        flags.Clear(0x1000000000000000LL);
        const char *lobbyop;
        RAD_RETURN_ON_ERROR(args->GetParameter("-lobbyaddr", lobbyop, 0));
        startlobbyop = LocalSym(lobbyop);
        if (startlobbyop != RAD_SYM("create") && startlobbyop != RAD_SYM("join"))
            return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14game/cr14game.cpp", LINE_3174(0x5c9, 0x5ce), RAD_SYM("RAD:CODE ERROR"), "invalid -lobbyaddr operation '%s'", startlobbyop.String());
        const char *lobbyaddr = "";
        const unsigned __int64 nparams = args->GetNumParameters("-lobbyaddr");
        if (nparams > 1) {
            RAD_RETURN_ON_ERROR(args->GetParameter("-lobbyaddr", lobbyaddr, 1));
            if (nparams > 2) {
                unsigned __int64 team;
                RAD_RETURN_ON_ERROR(args->GetParameterAsUInt64("-lobbyaddr", team, 2));
                startlobbyteam = uint16_(team);
            }
        }
        CFixedStringT<16> ip("127.0.0.1");
        unsigned short port = 0;
        const unsigned __int64 ipend = CSysString::IndexOf(lobbyaddr, ':', 1, 0);
        if (ipend != (unsigned __int64)-1) {
            if (!CSysString::Equal(lobbyaddr, "localhost", 0, 9))
                CSysString::SubString(lobbyaddr, CSysString::Length(lobbyaddr, (unsigned __int64)-1), 0, ipend, ip.Ascii());
            port = uint16_(CSysString::ToUInt64(lobbyaddr + ipend + 1, 10));
        } else if (*lobbyaddr && !CSysString::Equal(lobbyaddr, "localhost", 0, (unsigned __int64)-1)) {
            ip = lobbyaddr;
        }
        startlobbyip = CSysNet::TIpv4Addr(ip.Ascii());
        startlobbyport = CSysNet::TPort(port);
    }
    if (args->ArgValid("-usevrsize"))
        flags.Set(0x8000000000LL);
    if (args->ArgValid("-capture"))
        flags.Set(0x20000000000LL);

    vrscale = 0.0f;
    if (args->ArgValid("-vrscale")) {
        const unsigned __int64 argcnt = args->GetNumParameters("-vrscale");
        if (argcnt == 1) {
            float vrscale_ = 0.0f;
            RAD_RETURN_ON_ERROR(args->GetParameterAsReal("-vrscale", vrscale_, 0));
            if (vrscale_ > 0.0f)
                vrscale = vrscale_;
        }
    }

    if (args->ArgValid("-language")) {
        args->GetParameterAsUInt32("-language", languagetextid, 0);
        languageaudioid = languagetextid;
        SetActiveLanguageIndex(languagetextid);
    }
    if (args->ArgValid("-languagetext")) {
        args->GetParameterAsUInt32("-languagetext", languagetextid, 0);
        SetActiveLanguageIndex(languagetextid);
    }
    if (args->ArgValid("-languageaudio"))
        args->GetParameterAsUInt32("-languageaudio", languageaudioid, 0);

    if (args->ArgValid("-smoothrotation") || NoVR())
        flags.Set(0x80000000000000LL);
    if (args->ArgValid("-smoothroll") || NoVR())
        flags.Set(0x100000000000000LL);
    if (kDoTouchControls && flags.False(0x40000000000000LL))
        flags.Set(0x200000000000000LL);

    if (args->ArgValid("-msaa")) {
        unsigned int msaa = 1;
        RAD_RETURN_ON_ERROR(args->GetParameterAsUInt32("-msaa", msaa, 0));
        for (unsigned int i = 0; i < 3; ++i) {
            if (msaa == kMSAASampleCounts[i]) {
                msaamode = (EMSAAMode)i;
                break;
            }
        }
        flags.Set(0x1000000000LL);
    }
    if (args->ArgValid("-nomsaa")) {
        msaamode = (EMSAAMode)0;
        flags.Set(0x1000000000LL);
    }
    if (args->ArgValid("-dumpstats"))
        flags.Set(0x8000000000000LL);
    if (args->ArgValid("-reportcrashes"))
        CDebugCrashReport::SetReportCrashes(1);
    if (args->ArgValid("-defaultsettings"))
        flags.Set(0x4000000000000000LL);
    if (args->ArgValid("-branding"))
        flags.Set(0x8000000000000000LL);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::BuildCmdLineSyntaxDefinitions(CMainArgSyntax &syntax) const {
    CncaGame::BuildCmdLineSyntaxDefinitions(syntax);
    syntax.AddArgSyntax("-novr", 0, 0, 0);
    syntax.AddArgHelpString("-novr", "Disable VR mode");
#ifdef LEQ_BOTH
    syntax.AddArgSyntax("-vulkan", 0, 0, 0);  // read by leq_main_win.cpp
    syntax.AddArgHelpString("-vulkan", "Render with Vulkan, whatever the settings say");
    syntax.AddArgSyntax("-d3d11", 0, 0, 0);
    syntax.AddArgHelpString("-d3d11", "Render with Direct3D 11, whatever the settings say");
    syntax.AddArgSyntax("-xrnull", 0, 0, 0);  // read by leq_ovr.cpp
    syntax.AddArgHelpString("-xrnull", "OpenXR runtime without a headset, for tests");
#endif
    syntax.AddArgSyntax("-nomsaa", 0, 0, 0);
    syntax.AddArgHelpString("-nomsaa", "Disable MSAA");
    syntax.AddArgSyntax("-vrscale", 1, 1, 0);
    syntax.AddParamToArg("-vrscale", "vr_scale");
    syntax.AddArgHelpString("-vrscale", "Scale VR resolution to improve performance");
    syntax.AddArgSyntax("-smoothrotation", 0, 0, 0);
    syntax.AddArgHelpString("-smoothrotation", "Enable smooth rotation");
    syntax.AddArgSyntax("-smoothroll", 0, 0, 0);
    syntax.AddArgHelpString("-smoothroll", "Enable smooth roll");
    syntax.AddArgSyntax("-teststart", 0, 0, 0);
    syntax.AddArgHelpString("-teststart", "Start game then stop to test for memleaks");
    syntax.AddArgSyntax("-msaa", 1, 1, 0);
    syntax.AddArgHelpString("-msaa", "The MSAA mode to use");
    syntax.AddParamToArg("-msaa", "msaa_mode");
    syntax.AddArgSyntax("-usetouch", 0, 0, 0);
    syntax.AddArgHelpString("-usetouch", "Use touch controls for the game");
    syntax.AddArgSyntax("-mp", 0, 0, 0);
    syntax.AddArgHelpString("-mp", "Boot into multiplayer");
    syntax.AddArgSyntax("-logpath", 1, 1, 0);
    syntax.AddArgHelpString("-logpath", "Path for the log file to go to");
    syntax.AddArgSyntax("-usercfgpath", 1, 1, 0);
    syntax.AddArgHelpString("-usercfgpath", "Path where the usercfg is located");
    syntax.AddArgSyntax("-mpmnu", 0, 0, 0);
    syntax.AddArgHelpString("-mpmnu", "Boot into multiplayer Menu");
    syntax.AddArgSyntax("-usevrsize", 0, 0, 0);
    syntax.AddArgHelpString("-usevrsize", "Size the window to VR native resolution");
    syntax.AddArgSyntax("-capture", 0, 0, 0);
    syntax.AddArgHelpString("-capture", "Run the game in a mode designed for recording with a capture device");
    syntax.AddArgSyntax("-dumpstats", 0, 0, 0);
    syntax.AddArgHelpString("-dumpstats", "Dump perfstats after 60 sec and exit for automated perf collection");
    syntax.AddArgSyntax("-reportcrashes", 0, 0, 0);
    syntax.AddArgHelpString("-reportcrashes", "Report crashes");
    syntax.AddArgSyntax("-defaultsettings", 0, 0, 0);
    syntax.AddArgHelpString("-defaultsettings", "Force the game to auto-pick graphics settings");
    syntax.AddArgSyntax("-lobbyid", 1, 1, 0);
    syntax.AddArgHelpString("-lobbyid", "ID of lobby to join on start");
    syntax.AddArgSyntax("-lobbyaddr", 1, 3, 0);
    syntax.AddArgHelpString("-lobbyaddr", "Address of lobby to create/join on start [create/join, ip:port, team]");
    syntax.AddArgSyntax("-publishgamedata", 0, 2, 0);
    syntax.AddArgHelpString("-publishgamedata", "Settings for publishing game data [alias, interval]");
    syntax.AddArgSyntax("-branding", 0, 0, 0);
    syntax.AddArgHelpString("-branding", "Enable arena branding (Intel, Oculus, ESL, VRCL)");
    syntax.AddArgSyntax("-language", 1, 1, 0);
    syntax.AddArgHelpString("-language", "The language id to use (text and audio)");
    syntax.AddParamToArg("-language", "language");
    syntax.AddArgSyntax("-languagetext", 1, 1, 0);
    syntax.AddArgHelpString("-languagetext", "The language id to use for text");
    syntax.AddParamToArg("-languagetext", "languagetext");
    syntax.AddArgSyntax("-languageaudio", 1, 1, 0);
    syntax.AddArgHelpString("-languageaudio", "The language id to use for audio");
    syntax.AddParamToArg("-languageaudio", "languageaudio");
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14Game::Initialize() {
#ifdef LEQ_ANDROID
    LEQ_ZONE("game initialize");
#endif
    disableresetcnt = 0;
    CGlobal<CR14Game>::SelectInstance(this);
    if (MultiplayerApp())
        SetAppName("Echo Arena");
    RAD_CHECK_RETURN(CncaGame::Initialize());
    if (CGlobal<CGDisplay>::Instance()) {
        vrcam = RAD_NEW(CViewerVRCamera)(0);
        vrcam->SetNearPlane(kR14NearPlane);
        vrcam->SetFarPlane(kR14FarPlane);
        C2Vector displaysize(CGlobal<CGDisplay>::Instance()->Size());
        vrcam->SetFovy((float)(2.0 * CMath::ArcTan(CMath::Tan((double)(kR14FOV * 0.5f)) * displaysize.y / displaysize.x)));
    }
    if (mpflags.False(1)) {
        RAD_CHECK_RETURN(cuttingrenderer.InitShaders());
        RAD_CHECK_RETURN(scanrenderer.InitShaders());
        RAD_CHECK_RETURN(starrenderer.InitShaders());
        CR14PlayerNavCS::InitializeTweaks();
        CR14CutterToolCS::InitializeTweaks();
        CR14RadiationShieldsCS::InitializeTweaks();
        gamesettings.Apply();
    }
    NRadGui::SetBackgroundHostsEnabled(0);
    NRadGui::SetMouseCooperativeWindow(0);
    NRadGui::SetCursorEnabled(0);
    NRadGui::HideGui();
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14Game::Shutdown() {
    CAllocatorSelect sas_(&CMemoryContext::System());
    CVR::WaitForSubmission();
    if (mpflags.False(1)) {
        cuttingrenderer.ShutdownShaders();
        scanrenderer.ShutdownShaders();
        RAD_CHECK_RETURN(starrenderer.ShutdownShaders());
    }
    RAD_CHECK_NOBREAK(EndMultiplayer());
    RAD_CHECK_RETURN(CncaGame::Shutdown());
    if (vrcam) {
        RAD_DELETE(vrcam);
        vrcam = 0;
    }
    NR14Logger::Shutdown();
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::UpdateSaveLoad() {
#ifdef LEQ_ANDROID
    LEQ_ZONE("save slots");
#endif
    if (RefreshingSaveSlots()) {
        if (saveloadtaskgroup) {
            CTaskScheduler &scheduler = CThreadData<CTaskKernel, 0>::Instance_().Scheduler();
            if (scheduler.IsGroupFinished(saveloadtaskgroup)) {
                if (flags.True(8))
                    FinishSaveGame();
                else if (flags.True(0x10))
                    FinishLoadGame();
                if (saveloadcb) {
                    saveloadcb(saveload);
                    saveloadcb = 0;
                }
                scheduler.RemoveGroup(saveloadtaskgroup);
                saveloadtaskgroup = 0;
            }
        }
        saveload->Update();
        refreshsaveslotsfiber->Resume();
        if (refreshsaveslotsfiber->Complete()) {
            RAD_DELETE(refreshsaveslotsfiber);
            refreshsaveslotsfiber = 0;
            saveslots.Swap(nextsaveslots);
            if (flags.True(0x40000000000LL))
                EndSetNewSaveSlot();
            else if (flags.True(0x80000000000LL))
                EndSaveActiveSaveSlot();
            else if (flags.True(0x100000000000LL))
                EndLoadLatestSaveSlot();
        }
    } else if (!Paused() && r14gamemode == eGameplayGameMode) {
        if (flags.True(2) && gamespaceinit.Used() != 0)
            WaitOnLevelLoads(1);
        else
            CncaGame::UpdateSaveLoad();
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::UpdateGame(unsigned __int64 type) {
    if (type == 1) {
#if defined(LEQ_ANDROID) || defined(LEQ_BOTH)
        leqGameTick(*this);  // port/src/leq_game.cpp: test commands
#endif
        input.Refresh(GlobalClock()->RealTimeDeltaUs());
        CncaGameSpace *menugs = sysgamespaces[1];
        pausetimer = CMath::Clamp(pausetimer - GlobalClock()->TimeDelta(), 0.0f, FLT_MAX);
        const unsigned int canpause = !Paused() && r14gamemode == eGameplayGameMode && flags.False(0x80000000000LL) && menugs && menugs->Initialized() &&
                                      !Multiplayer() && !IsPauseTransitioning() && !fsfxlockid;
        const unsigned int canunpause = Paused() && r14gamemode == eMenuGameMode && !Multiplayer() && !IsPauseTransitioning() && !fsfxlockid;
        if (ShouldForcePause()) {
            if (canpause)
                StartPauseTransition();
        } else if ((canpause || canunpause) && input.Pressed(0)) {
            if (r14gamemode == eGameplayGameMode || (r14gamemode == eMenuGameMode && menugs->Enabled())) {
                if (Paused())
                    StartUnpauseTransition();
                else
                    StartPauseTransition();
            }
        }
        if (input.Pressed(1))
            CycleNextSpawnPoint();
        if (flags.True(0x4000000000000LL) && CanReset()) {
            flags.Clear(0x4000000000000LL);
            ResetPlayer(flags.True(0x2000000000000LL));
        }
        if (CVR::ShouldQuit())
            CGlobal<CEngine>::Instance()->SetShouldExit(1);
        if (CVR::ShouldRecenter())
            CVR::CalibrateOrigin();
        if (MultiplayerApp() && sysgamespaces[1]) {
            if (sysgamespaces[1]->Enabled() && !netgame->StatusQueriesEnabled())
                netgame->BeginStatusQueries();
            if (!sysgamespaces[1]->Enabled() && netgame->StatusQueriesEnabled())
                netgame->EndStatusQueries();
        }
    } else if (type == 2) {
        UpdateR14Menus();
        UpdateCenterWorldSpace();
    }
    netgame->Update(type);
    CncaGame::UpdateGame(type);
}
}}

namespace NRadEngine { extern const float kLoadingScreenLevelLoadTimeSlice; }
namespace NRadEngine {
namespace NRadGame {
void CR14Game::UpdateUI(unsigned __int64 pass) {
    CncaGame::UpdateUI(pass);
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14Game::UpdateR14Menus() { UpdateGameMode(); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::UpdateGameMode() {
    if (r14gamemode == eToMenuGameMode) {
        SetTranslationEnabled(0);
        CncaGameSpace *menugs = sysgamespaces[1];
        if (menugs && menugs->Initialized())
            r14gamemode = eMenuGameMode;
        if (Paused()) {
            flags.Clear(0x1000);
            r14gamemode = eMenuUnpausedMode;
        }
    }
    if (r14gamemode == eToGameplayGameMode) {
        unsigned int ready = flags.False(0x20);
        if (flags.True(0x400000000LL) && ready) {
            for (unsigned __int64 i = 0; i < activegameplaylevelnames.Used(); ++i) {
                CncaGameSpace *gs = GameSpace(activegameplaylevelnames[i]);
                if (!gs || !gs->Initialized()) {
                    ready = 0;
                    break;
                }
            }
            if (flags.True(0x800000000LL)) {
                for (unsigned __int64 i = 0; i < inactivegameplaylevelnames.Used(); ++i) {
                    CncaGameSpace *gs = GameSpace(inactivegameplaylevelnames[i]);
                    if (!gs || !gs->Initialized()) {
                        ready = 0;
                        break;
                    }
                }
            }
        }
        if (ready) {
            if (flags.False(2)) {
                if (sysgamespaces[1])
                    DisableGameSpace(sysgamespaces[1]);
                UnpauseActiveGameSpaces();
                SetPaused(0);
            }
            r14gamemode = eGameplayGameMode;
            flags.Clear(0x400000000LL);
            flags.Clear(0x800000000LL);
            activegameplaylevelnames.RemoveAll();
            inactivegameplaylevelnames.RemoveAll();
            SetTranslationEnabled(1);
            if (flags.False(0x1000000000000LL)) {
                const unsigned __int64 index = gamespaces.FindKey(startlevel);
                if (index != (unsigned __int64)-1) {
                    CncaGameSpace *gs = gamespaces.GetValue(index);
                    SetCurrentSpawnGamespace(gs->GetMT());
                    ResetPlayer(0);
                    flags.Set(0x1000000000000LL);
                }
            }
            if (flags.True(0x800000000000LL)) {
                flags.Clear(0x800000000000LL);
                SComponentEvent evt;
                evt.name = kOnUnpauseEventName;
                sysgamespaces[0]->SendComponentEvent(evt);
            }
            if (applyonloadfssettings) {
                applyonloadfssettings = 0;
                *CGlobal<CGFullScreenEffectSettings>::Instance() = onloadfssettings;
            }
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14Game::InMenuGameMode() { return r14gamemode == 0 || r14gamemode == 1 || r14gamemode == 4 || r14gamemode == 5 || r14gamemode == 6; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::UpdateCenterWorldSpace() {
    if (kR14DisableWorldTranslation || LoadingLevels() || netgame->Initialized() || flags.True(0x20000000))
        return;
    const float maxdist = 100.0f;
    CCameraNode *camnode = CGlobal<CEngine>::Instance()->CameraNode(0);
    if (camnode) {
        C3Vector campos = camnode->FullLocalTransform().T();
        campos.Abs();
        if (campos.x > maxdist || campos.y > maxdist || campos.z > maxdist)
            RegisterExclusiveUpdate<CR14Game, &CR14Game::ExclusiveUpdateCenterWorldSpace>(this);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::ExclusiveUpdateCenterWorldSpace() {
    CCameraNode *camnode = CGlobal<CEngine>::Instance()->CameraNode(0);
    if (camnode) {
        C3Vector campos = camnode->FullLocalTransform().T();
        Translate(-campos);
    }
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14Game::Render() {
#ifdef LEQ_ANDROID
    LEQ_ZONE("game render");
#endif
    cuttingrenderer.Update(clock->TimeDelta());
    CncaGame::Render();
}
}
}
namespace NRadEngine { namespace NRadGame {

float CR14Game::GameSpaceInitFiberDurationOverride() {
    float duration = -1.0f;
    if ((r14gamemode & ~5u) == 0 && r14gamemode != 4)
        duration = kLoadingScreenLevelLoadTimeSlice;
    return duration;
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14Game::BeginSetNewSaveSlot() {
    RefreshSaveSlots();
    flags.Set(0x40000000000LL);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::EndSetNewSaveSlot() {
    flags.Clear(0x40000000000LL);
    unsigned int setname = 0;
    for (unsigned __int64 slotidx = 0; !setname; ++slotidx) {
        activesaveslot.SPrintF("slot%d", (unsigned int)slotidx);
        setname = 1;
        for (unsigned __int64 i = 0; i < saveslots.Used(); ++i) {
            if (saveslots[i].name.Equal(activesaveslot.Ascii())) {
                setname = 0;
                break;
            }
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::BeginSaveActiveSaveSlot() {
    RefreshSaveSlots();
    flags.Set(0x80000000000LL);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::EndSaveActiveSaveSlot() {
    flags.Clear(0x80000000000LL);
    SR14SaveSlot *slot = 0;
    for (unsigned __int64 i = 0; i < saveslots.Used(); ++i) {
        if (saveslots[i].name.Equal(activesaveslot.Ascii(), 1)) {
            slot = &saveslots[i];
            break;
        }
    }
    if (slot && !iskeysave) {
        CFixedStringT<512> curname;
        CFixedStringT<512> newname;
        CFixedStringT<512> path;
        CFixedStringT<512> newpath;
        for (__int64 i = slot->saves.Used() - 1; i >= 0; --i) {
            SR14SaveSlotEntry &entry = slot->saves[i];
            curname = entry.filename.Ascii();
            if (entry.filename.Equal("autosave", 1)) {
                newname = "prevautosave0";
                path = activesaveslot;
                CFileSp::PathAppend(path, curname.Ascii());
                newpath = activesaveslot;
                CFileSp::PathAppend(newpath, newname.Ascii());
                CSysSaveData::RenameSaveData(path, newpath);
                entry.filename = newname.Ascii();
            }
            if (entry.filename.StartsWith("prevautosave", 1, 0) && curname.StartsWith("prevautosave", 1, 0)) {
                CFixedStringT<512> saveidxstr = curname;
                saveidxstr.RemoveAll("prevautosave", 1);
                if (saveidxstr.IsUInt64(10)) {
                    const unsigned __int64 saveidx = saveidxstr.ToUInt64(10);
                    newname = MakeTStrPrintF<512>("prevautosave%d", (int)(saveidx + 1)).Ascii();
                    path = activesaveslot;
                    CFileSp::PathAppend(path, curname.Ascii());
                    if (saveidx + 1 < 3) {
                        newpath = activesaveslot;
                        CFileSp::PathAppend(newpath, newname.Ascii());
                        CSysSaveData::RenameSaveData(path, newpath);
                        entry.filename = newname.Ascii();
                    } else {
                        CSysSaveData::DeleteSaveData(path);
                        slot->saves.Remove(i, 1);
                    }
                }
            }
        }
    }
    CFixedStringT<512> filename = activesaveslot;
    if (iskeysave) {
        CFixedStringT<128> title = saveheader.title;
        title.StripWhitespace();
        CSysString::ToAlphaNumeric(title.Ascii(), '_');
        CFileSp::PathAppend(filename, title.Ascii());
    } else {
        CFileSp::PathAppend(filename, "autosave");
    }
    SaveGameFile(filename);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::EndLoadLatestSaveSlot() {
    flags.Clear(0x100000000000LL);
    activesaveslot.Reset();
    for (unsigned __int64 i = 0; i < saveslots.Used(); ++i) {
        if (saveslots[i].saves.Used()) {
            activesaveslot = saveslots[i].name;
            LoadGame(activesaveslot.Ascii(), saveslots[i].saves[0].filename.Ascii());
            break;
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14Game::ShouldForcePause() {
    unsigned int forcepause = 0;
    if (kR14PauseWhenHMDRemoved && flags.False(0x40000000000000LL) && !netgame->Initialized()) {
        const unsigned __int64 numtrackers = CVR::TrackerCount();
        unsigned __int64 numconnectedtrackers = 0;
        for (unsigned __int64 i = 0; i < numtrackers; ++i) {
            if (CVR::TrackerConnected(i))
                ++numconnectedtrackers;
        }
        const unsigned int trackerdisconnected = numtrackers == 0 || numconnectedtrackers < numtrackers;
        const unsigned int touchdisconnected = flags.True(0x200000000000000LL) && (!CVR::LeftTouchConnected() || !CVR::RightTouchConnected());
        if (!CVR::Visible() || !CVR::WearingHeadset() || trackerdisconnected || touchdisconnected)
            forcepause = 1;
    }
    isforcepaused = forcepause;
    return forcepause;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::StartPauseTransition() {
    CncaGameSpace *globalgs = sysgamespaces[0];
    if (globalgs && globalgs->Initialized() && globalgs->Enabled()) {
        SComponentEvent evt;
        evt.name = kOnPauseEventName;
        globalgs->SendComponentEvent(evt);
        flags.Set(0x200000000000LL);
    } else
        SetPaused(1);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::StartUnpauseTransition() {
    CncaGameSpace *globalgs = sysgamespaces[0];
    if (globalgs && globalgs->Initialized() && globalgs->Enabled()) {
        SComponentEvent evt;
        evt.name = kOnUnpauseEventName;
        globalgs->SendComponentEvent(evt);
        flags.Set(0x400000000000LL);
    } else
        SetPaused(0);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::PausedNotification() {
    if (CGlobal<CClock>::Instance())
        CGlobal<CClock>::Instance()->SetPaused(1);
    if (CGlobal<CEngine>::Instance() && CGlobal<CEngine>::Instance()->SoundSystem())
        CGlobal<CEngine>::Instance()->SoundSystem()->Pause(SSoundGameSyncs::kMasterPause);
    if (r14gamemode != eToGameplayGameMode) {
        CncaGameSpace *menugs = sysgamespaces[1];
        PauseActiveGameSpaces();
        EnableGameSpace(menugs);
        SComponentEvent evt;
        evt.name = kPauseFinishedEventName;
        menugs->SendComponentEvent(evt);
        r14gamemode = eMenuGameMode;
        pausetimer = kR14PauseDelay;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::UnpausedNotification() {
    if (CGlobal<CClock>::Instance())
        CGlobal<CClock>::Instance()->SetPaused(0);
    if (CGlobal<CEngine>::Instance() && CGlobal<CEngine>::Instance()->SoundSystem())
        CGlobal<CEngine>::Instance()->SoundSystem()->Resume(SSoundGameSyncs::kMasterResume);
    if (r14gamemode == eMenuGameMode)
        r14gamemode = eToGameplayGameMode;
    if (r14gamemode == eMenuUnpausedMode)
        r14gamemode = eToMenuGameMode;
    else
        DisableGameSpace(sysgamespaces[1]);
    UpdateGameMode();
    pausetimer = kR14PauseDelay;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14Game::EventCB(const SComponentEvent &evt) {
    if (evt.name == kPauseReadyEventName) {
        if (flags.True(0x200000000000LL)) {
            flags.Clear(0x200000000000LL);
            SetPaused(1);
        }
    } else if (evt.name == kUnpauseReadyEventName) {
        if (flags.True(0x400000000000LL)) {
            flags.Clear(0x400000000000LL);
            flags.Set(0x800000000000LL);
            SetPaused(0);
        }
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::ResetPlayer(unsigned int uselastcheckpoint) {
    CncaGameSpace *levelgs = GameSpace(respawnlevelname);
    if (levelgs) {
        CR14SpawnPointCS *spawncs = levelgs->FindComponentSystem<CR14SpawnPointCS>();
        if (spawncs) {
            if (uselastcheckpoint)
                spawncs->ResetPlayerLastSpawnPoint();
            else
                spawncs->ResetPlayer();
        }
    }
    CncaGameSpace *gs = GlobalGameSpace();
    if (!gs)
        return;
    CR14BatteryPackCS *batterycs = gs->FindComponentSystem<CR14BatteryPackCS>();
    if (batterycs)
        batterycs->Reset();
    CR14RadiationShieldsCS *shieldcs = gs->FindComponentSystem<CR14RadiationShieldsCS>();
    if (shieldcs)
        shieldcs->ResetAllRadiationShields();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::LoadSettings(unsigned int multiplayer) {
    CFixedStringT<512> path;
    GetSettingsPath(path, multiplayer);
    if (!CSysFile::FileExists(path, 0)) {
        flags.Set(0x4000000000000000LL);
        return;
    }
    CJson json;
    if (OutputError(json.DecodeFrom(CFileSp(path), 1), NWriteLog::eError)) {
        flags.Set(0x4000000000000000LL);
        return;
    }
    OutputError(gamesettings.FromJson(json, "game"), NWriteLog::eError);
    OutputError(ReadGfxSettingsFromJson(json, "graphics", gfxsettings), NWriteLog::eError);
    gamesettings.Apply();
    languageaudioid = gamesettings.languageaudioid;
    languagetextid = gamesettings.languagetextid;
    SetActiveLanguageIndex(languagetextid);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::SaveSettings(unsigned int multiplayer) {
    CFixedStringT<512> path;
    GetSettingsPath(path, multiplayer);
    CJson json;
    if (OutputError(gamesettings.ToJson(json, "game"), NWriteLog::eError))
        return;
    if (OutputError(WriteGfxSettingsToJson(json, "graphics", gfxsettings), NWriteLog::eError))
        return;
    OutputError(json.EncodeTo(CFileSp(path), 1, 1), NWriteLog::eError);
}
}}

namespace NRadEngine { namespace NRadGame {
CR14Game::CR14Game(const CMainArgs &args)
    : CRxGame(args), vrscale(0.0f), queuedlevel(kEmptySymbol), queuedcheckpoint(kEmptySymbol), isforcepaused(0), languagetextid(0), languageaudioid(0),
      input(&CGlobal<CInputDeviceSet>::Instance()->Gamepad(0)), scanrenderer(CR14ScanRenderer::DefaultInit()),
      startlobbyop(kEmptySymbol), startlobbyid(SUuid::kInvalid), startlobbyteam(0xffff),
      cuttingrenderer(CR14CuttingRenderer::DefaultInit()), starrenderer(CR14StarRenderer::DefaultInit()), pausetimer(0.0f), gamesettings(this),
      pausereadycb((unsigned __int64)-1), unpausereadycb((unsigned __int64)-1), mcdeviceidx((unsigned __int64)-1), mpflags(0) {
    for (unsigned int i = 0; i < 2; ++i)
        sysgamespaces[i] = 0;
    activesaveslot = "slot0";
    saveheader.title = "No Title";
    saveheader.duration = 0;
    saveheader.majorversion = 0x596c0556;
    applyonloadfssettings = 0;
    startduration = 0;
    beginsessionts = 0;
    refreshsaveslotsfiber = 0;
    dialoguescenecs = 0;
    ovrprovider = 0;
    radprovider = 0;
    dmoprovider = 0;
    netgame = 0;
    vrcam = 0;
    msaamode = (EMSAAMode)0;
    menuclock = 0;
    r14gamemode = eBootGameMode;
    cfxhandler = 0;
    crumblehandler = 0;
    for (unsigned int i = 0; i < 2; ++i)
        pausesavedgrabs[i].holding = 0;
    languagetextid = 0;
    languageaudioid = 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::UpdateClock() {
#ifdef LEQ_ANDROID
    LEQ_ZONE("clock and tracking");
#endif
    if (flags.False(0x40000000000000LL)) {
        CVR::UpdateTracking();
        clock->SetFixedTimeStep(1, (__int64)(CVR::DeltaTime() * 1000000.0), 0);
        menuclock->SetFixedTimeStep(1, (__int64)(CVR::DeltaTime() * 1000000.0), 0);
    }
    menuclock->HeartbeatBefore();
    CncaGame::UpdateClock();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::Update(unsigned __int64 updateidx) {
#ifdef LEQ_ANDROID
    static const char *const kUpdates[] = {"update before", "update", "update after"};
    LEQ_ZONE_NAMED(kUpdates[updateidx < 2 ? updateidx : 2]);
#endif
    if (updateidx == 0) {
        if (ovrprovider)
            CNSProvider::Update(ovrprovider);
        if (radprovider)
            CNSProvider::Update(radprovider);
        if (dmoprovider)
            CNSProvider::Update(dmoprovider);
        netgame->UpdateBefore();
    }
    if (flags.True(0x10000000000LL)) {
        if (updateidx == 0)
            clock->HeartbeatBefore();
        UpdateEngine(updateidx);
        UpdateCameras(updateidx);
        UpdateUI(updateidx);
        UpdateSceneGraph(updateidx);
        CGS::FlushDeferred();
    } else
        CncaGame::Update(updateidx);
}
}}

namespace NRadEngine { namespace NRadGame {
void R14RegisterComponentSystemInitMethods(CncaGameSpace &); void R14NetRegisterComponentSystemInitMethods(CncaGameSpace &); void R14RegisterComponentSystemUpdates(CncaGameSpace &); void R14NetRegisterComponentSystemUpdates(CncaGameSpace &);
void InstallComponentScriptNodeBindings(); void InstallRxComponentScriptNodeBindings();void CR14Game::RegisterComponentSystemInitMethods(CncaGameSpace &gs) const { R14RegisterComponentSystemInitMethods(gs); R14NetRegisterComponentSystemInitMethods(gs); }
}}
namespace NRadEngine { namespace NRadGame {
void CR14Game::RegisterComponentSystemUpdates(CncaGameSpace &gs) const { R14RegisterComponentSystemUpdates(gs); R14NetRegisterComponentSystemUpdates(gs); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::InputDevicesForActor(CSymbol64 a, unsigned __int64& b1, unsigned __int64& b2, unsigned __int64& b3, unsigned __int64& b4, unsigned __int64& b5, unsigned __int64& b6) const { b6 = 0; b5 = 0; b4 = 0; b3 = 0; b2 = 0; b1 = 0; }
}}

namespace NRadEngine { namespace NRadGame {
unsigned __int64 CR14Game::GetGameSpaceAllocatorSize(const SLevelLoad &desc) {
    for (unsigned __int64 i = 0; i < sizeof(kGameSpaceDefaults) / sizeof(kGameSpaceDefaults[0]); ++i) {
        const SLevelLoadDefaultGameSpaceSize &def = kGameSpaceDefaults[i];
        if (desc.levelname == def.level)
            return def.size;
    }
    do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "No r14 size specified for gamespace: %s", desc.levelname.String()); } while (0);
    return CncaGame::GetGameSpaceAllocatorSize(desc);
}
}}

namespace NRadEngine { namespace NRadGame {
CncaGameSpace *CR14Game::CreateGameSpace(const SLevelLoad &desc, unsigned int async, float initts) {
    SLevelLoad loaddesc = desc;
    if (!loaddesc.startdisabled && ((Paused() && r14gamemode == eMenuGameMode) || r14gamemode == eToGameplayGameMode)) {
        loaddesc.startdisabled = 1;
        activegameplaylevelnames.Grow(loaddesc.levelname);
    }
    CncaGameSpace *gamespace = CncaGame::CreateGameSpace(loaddesc, async, initts);
    if (Multiplayer() || NewPlayerExperience())
        gamespace->SetNoSave(1);
    return gamespace;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::DestroyGameSpace(CncaGameSpace *gs, unsigned int shouldsave) {
    CSymbol64 levelname = gs->LevelName();
    for (unsigned __int64 i = 0; i < activegameplaylevelnames.Used(); ++i) {
        if (activegameplaylevelnames[i] == levelname) {
            activegameplaylevelnames.Remove(i, 1);
            break;
        }
    }
    for (unsigned __int64 i = 0; i < inactivegameplaylevelnames.Used(); ++i) {
        if (inactivegameplaylevelnames[i] == levelname) {
            inactivegameplaylevelnames.Remove(i, 1);
            break;
        }
    }
    CncaGame::DestroyGameSpace(gs, shouldsave);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::InitializeGameSpace(CncaGameSpace *gs) {
    CAllocatorSelect as_(gs->Allocator());
    CncaGame::InitializeGameSpace(gs);
    if (gs->LevelName() == kSysGamespaceNames[0])
        InitializeGlobalGamespace(gs);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::FinishLoadGame() {
    if (RefreshingSaveSlots()) {
        CMemStream stream;
        stream.SetReadOnlyMemory(loadgamebuffer, loadgamebufferlen);
        CGameSaveStream s;
        s.BeginLoad(stream);
        refreshsaveslotsfiber->LoadHeader(s);
        CMemoryContext::System().Free(loadgamebuffer);
        loadgamebuffer = 0;
        loadgamebufferlen = 0;
    } else {
        CncaGame::FinishLoadGame();
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::OnGameSpaceEnabled(CncaGameSpace *gamespace_) {
    CncaGame::OnGameSpaceEnabled(gamespace_);
    if (netgame->flags.True(0x800))
        netgame->ApplyMPSettings();
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14Game::GameSaveLoad(CGameSaveStream &s) {
    CGFullScreenEffectSettings &fssettings = *CGlobal<CGFullScreenEffectSettings>::Instance();
    CGFullScreenEffectSettings prevfssettings;
    if (s.Loading())
        prevfssettings = fssettings;
    s.SetError(saveheader.SaveLoad(s));
    s.Copy(respawnlevelname);
    s.Copy(disableresetcnt);
    RAD_CHECK_RETURN(CSoundCS::SaveLoadGlobal(s));
    RAD_CHECK_RETURN(CncaGame::GameSaveLoad(s));
    if (s.Loading()) {
        applyonloadfssettings = 1;
        onloadfssettings = fssettings;
        fssettings = prevfssettings;
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::OnSaveGame() { RefreshSaveSlots(); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::OnLoadGame() {
    startduration = saveheader.duration;
    beginsessionts = (unsigned __int64)clock.Instance()->TotalTimeSeconds();
    WaitOnLevelLoads(1);
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14Game::SetMaxElapsedUS(unsigned __int64 maxelapsedus) {
    if (menuclock)
        menuclock->SetMaxElapsedUS(maxelapsedus);
    CncaGame::SetMaxElapsedUS(maxelapsedus);
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14Game::WaitOnLevelLoads(unsigned int waitoninactive) {
    if (flags.True(0x200000000000LL))
        return;
#ifdef LEQ_ANDROID
    LEQ_ZONE("start of level loads");
#endif
    CLevelLoadSet levels;
    inactivegameplaylevelnames.RemoveAll();
    activegameplaylevelnames.RemoveAll();
    for (unsigned __int64 i = 0; i < levelset.Used(); ++i) {
        SLevelLoad level = levelset[i];
        const unsigned int active = level.startdisabled == 0;
        if (active || level.levelname == kSysGamespaceNames[0])
            activegameplaylevelnames.Grow(level.levelname);
        else
            inactivegameplaylevelnames.Grow(level.levelname);
        level.startdisabled = 1;
        levels.Grow(level);
    }
    if (dialoguescenecs)
        dialoguescenecs->SetShouldAbortOnGamespaceDisabled(0);
    LoadLevelSet(levels);
    if (dialoguescenecs)
        dialoguescenecs->SetShouldAbortOnGamespaceDisabled(1);
    EnableGameSpace(sysgamespaces[1]);
    CncaGameSpace *menugs = sysgamespaces[1];
    if (menugs) {
        SComponentEvent evt;
        evt.name = kWaitOnLoadEventName;
        menugs->SendComponentEvent(evt);
    }
    flags.Set(0x400000000LL);
    flags.SetTo(0x800000000LL, waitoninactive);
    r14gamemode = eToGameplayGameMode;
    SetPaused(1);
    UpdateGameMode();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::EnableTransitionMenu() {
    EnableGameSpace(sysgamespaces[1]);
    CncaGameSpace *menugs = sysgamespaces[1];
    if (menugs) {
        SComponentEvent evt;
        evt.name = kMultiplayerTransitionEventName;
        menugs->SendComponentEvent(evt);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
const CTableXT<SR14SaveSlot> &CR14Game::SaveSlots() const { return saveslots; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::RefreshSaveSlots() {
    if (RefreshingSaveSlots())
        return;
    refreshsaveslotsfiber = RAD_NEW(CR14RefreshSaveSlotsFiber)();
    refreshsaveslotsfiber->saveslots = &nextsaveslots;
    refreshsaveslotsfiber->gamesaveload = saveload;
    refreshsaveslotsfiber->Initialize();
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14Game::RefreshingSaveSlots() const { return refreshsaveslotsfiber != 0; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::AutosaveGame(const char *title, unsigned int keysave) {
    if (Multiplayer() || NewPlayerExperience())
        return;
    saveheader.title = title;
    saveheader.duration = PlayedDuration();
    saveheader.majorversion = 0x596c0556;
    iskeysave = keysave;
    BeginSaveActiveSaveSlot();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::SetCurrentSpawnGamespace(CncaGameSpace::MT *gs) {
    if (gs) {
        CSymbol64 oldlevelname = respawnlevelname;
        if (!CSysThread::AtomicUpdateVariable64(&respawnlevelname.value, oldlevelname, gs->LevelName()))
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Multiple locations trying to set the spawn gamespace. Tried to change '%s' to '%s' but was set to '%s' instead.", oldlevelname.String(), gs->LevelNameStr(), respawnlevelname.String()); } while (0);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
const CncaGameSpace::MT *CR14Game::CurrentSpawnGamespaceMT() const {
    const CncaGameSpace *gs = GameSpace(respawnlevelname);
    return gs ? gs->GetMT() : 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::CycleNextSpawnPoint() { CR14SpawnPointCS::CycleSpawnPoint(*this, 1); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::RequestUnpause() {
    if (!ShouldForcePause())
        StartUnpauseTransition();
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14Game::NewGame() {
#ifdef LEQ_ANDROID
    ::NLeq::ProfMark("new game");
#endif
    startduration = 0;
    beginsessionts = (unsigned __int64)CGlobal<CClock>::Instance()->TotalTimeSeconds();
    BeginSetNewSaveSlot();
    ResetGameSpaceSaveBuffers();
    flags.Clear(0x1000000000000LL);
    startlevel = kNewGameGameSpaceName;
    CLevelLoadSet newgamelevels;
    for (unsigned __int64 i = 0; i < sizeof(kNewGameActiveGameSpaces) / sizeof(kNewGameActiveGameSpaces[0]); ++i)
        newgamelevels.Append(SLevelLoad(kNewGameActiveGameSpaces[i], 0, C3Vector::realmax));
    for (unsigned __int64 i = 0; i < sizeof(kNewGameInactiveGameSpaces) / sizeof(kNewGameInactiveGameSpaces[0]); ++i)
        newgamelevels.Append(SLevelLoad(kNewGameInactiveGameSpaces[i], 1, C3Vector::realmax));
    LoadLevelSet(newgamelevels);
    WaitOnLevelLoads(1);
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14Game::ContinueGame() {
    ResetGameSpaceSaveBuffers();
    RefreshSaveSlots();
    flags.Set(0x100000000000);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::LoadGame(const char *slot, const char *file) {
    ResetGameSpaceSaveBuffers();
    activesaveslot = slot;
    CFixedStringT<512> path(slot);
    CFileSp::PathAppend(path, file);
    LoadGameFile(path);
    if (Paused())
        StartUnpauseTransition();
    if (r14gamemode == eMenuGameMode) {
        flags.Set(0x400000000LL);
        r14gamemode = eToGameplayGameMode;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::QuitToMain() {
    OutputError(EndMultiplayer(), NWriteLog::eError);

    for (__int64 i = gamespaceinit.Used() - 1; i >= 0; --i) {
        CGameSpaceInitFiber *gsinit = gamespaceinit[i];
        CncaGameSpace *gamespace = gsinit->gamespace;
        levelset.FindAndRemove(SLevelLoad(gsinit->levelname, 0, C3Vector::realmax));
        if (gsinit->Started()) {
            gamespaceinit[i]->SetFailed(1);
        } else {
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
    }

    for (unsigned __int64 i = 0; i < gamespaces.Used(); ++i) {
        if (gamespaces.GetValue(i) != sysgamespaces[1])
            DisableGameSpace(gamespaces.GetValue(i));
    }
    activegameplaylevelnames.RemoveAll();
    inactivegameplaylevelnames.RemoveAll();

    if (!sysgamespaces[1])
        sysgamespaces[1] = CreateGameSpace(SLevelLoad(kSysGamespaceNames[1], 0, C3Vector::realmax), 1, kDefaultPrimaryLevelLoadTimeSlice);
    EnableGameSpace(sysgamespaces[1]);
    while (!disabledgamespaces.Empty())
        DestroyGameSpace(disabledgamespaces.GetValue(0), 0);
    if (sysgamespaces[0])
        DestroyGameSpace(sysgamespaces[0], 0);
    Translate(-WorldOffset());

    if (sysgamespaces[1]) {
        SComponentEvent evt;
        evt.name = kQuitFromGameEventName;
        sysgamespaces[1]->SendComponentEvent(evt);
    }
    r14gamemode = eToMenuGameMode;
    saveload->CheckAutosave(0);
    saveload->CheckUsersave(0);
}
}}

namespace NRadEngine {
void NRadGame::CR14Game::ScheduleQuitToMain() { RegisterExclusiveUpdate<CR14Game, &CR14Game::QuitToMain>(this); }
}

namespace NRadEngine { namespace NRadGame {
void CR14Game::LoadCheckpoint(CSymbol64 level, CSymbol64 checkpoint) {
    queuedlevel = level;
    queuedcheckpoint = checkpoint;
    flags.Clear(0x1000000000000ull);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::BeginMultiplayerTutorial() {
    ResetGameSpaceSaveBuffers();
    flags.Clear(0x1000000000000LL);
    startlevel = kMPTutGameSpaceName;
    CLevelLoadSet mptutlevels;
    for (unsigned __int64 i = 0; i < sizeof(kMPTutActiveGameSpaces) / sizeof(kMPTutActiveGameSpaces[0]); ++i)
        mptutlevels.Append(SLevelLoad(kMPTutActiveGameSpaces[i], 0, C3Vector::realmax));
    flags.Set(0x2000000000000000LL);
    LoadLevelSet(mptutlevels);
    WaitOnLevelLoads(1);
    flags.Set(0x400000000LL);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::ClearNewPlayerExperience() { flags.Clear(0x2000000000000000ull); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::BeginMultiplayerGameplay() {
    flags.Set(0x400000000);
    r14gamemode = (ER14GameMode)5;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::EndMultiplayerGameplay() { r14gamemode = (ER14GameMode)6; }
}}

namespace NRadEngine { namespace NRadGame {
int CR14Game::BeginMultiplayer() {
    if (!netgame->IsDedicated()) {
        if (!sysgamespaces[1])
            sysgamespaces[1] = CreateGameSpace(SLevelLoad(kSysGamespaceNames[1], 0, C3Vector::realmax), 1, kDefaultPrimaryLevelLoadTimeSlice);
        EnableGameSpace(sysgamespaces[1]);
        SComponentEvent evt;
        evt.name = kEventBeginMultiplayer;
        sysgamespaces[1]->SendComponentEvent(evt);
        unpausereadycb = sysgamespaces[1]->RegisterEventListener<SComponentEvent, CR14Game, &CR14Game::EventCB>(this, kUnpauseReadyEventName);
        if (IsGameSpaceLoaded(kMPTutGameSpaceName))
            DestroyGameSpace(GameSpace(kMPTutGameSpaceName), 0);
    }
    if (IsGameSpaceLoaded(kSysGamespaceNames[0]))
        DestroyGameSpace(GameSpace(kSysGamespaceNames[0]), 0);
    kSysGamespaceNames[0] = kMPGlobalGameSpaceName;
    if (startlobbyip != CSysNet::TIpv4Addr())
        OutputError(netgame->Initialize(startlobbyop, startlobbyip, startlobbyport, startlobbyteam), NWriteLog::eError);
    else if (startlobbyid != SUuid::kInvalid)
        OutputError(netgame->Initialize(startlobbyid), NWriteLog::eError);
    else
        OutputError(netgame->Initialize(), NWriteLog::eError);
    startlobbyid = SUuid::kInvalid;
    startlobbyop = kEmptySymbol;
    startlobbyip = CSysNet::TIpv4Addr();
    startlobbyport = CSysNet::TPort();
    startlobbyteam = 0xffff;
    SR14IronmanMultipliers m;
    m.singlehandmaxvel[0] = 1.0f;
    m.singlehandmaxvel[1] = 1.0f;
    m.doublehandmaxvel[0] = 1.0f;
    m.doublehandmaxvel[1] = 1.0f;
    m.accel[0] = 1.0f;
    m.accel[1] = 1.0f;
    CR14PlayerNavCS::SetIronManMultipliers(m);
    r14gamemode = eToMultiplayerGameMode;
    LoadSettings(1);
    ApplyRuntimeGfxSettings(gfxsettings);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14Game::EndMultiplayer() {
    flags.Clear(0x2000000000000000LL);
    if (!netgame || !netgame->Initialized())
        return 0;
    OutputError(netgame->Shutdown(), NWriteLog::eError);
    kSysGamespaceNames[0] = kSPGlobalGameSpaceName;
    if (unpausereadycb != -1) {
        if (sysgamespaces[1]) {
            sysgamespaces[1]->UnregisterEventListener<SComponentEvent>(unpausereadycb);
            unpausereadycb = -1;
        }
    }
    LoadSettings(0);
    ApplyRuntimeGfxSettings(gfxsettings);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14Game::HasAutoSave() const {
    unsigned int hasautosave = 0;
    for (unsigned __int64 i = 0; i < saveslots.Used(); ++i) {
        if (saveslots[i].saves.Used()) {
            hasautosave = 1;
            break;
        }
    }
    return hasautosave;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::WorldTeleport(CncaGameSpace::MT *gamespace, SActor actor, const CTransfQ &worldxf) {
    CComponentHandle<CPhysicsCS> actorphys;
    actorphys.Find(gamespace, actor, kEmptySymbol);
    if (actorphys.Valid()) {
        CPhTarget pritgt = actorphys.ComponentSystem<CPhysicsCS>()->PrimaryBody_(actorphys.Component());
        CPhBody *pribody = pritgt.ResolveBody();
        if (pribody && gameplayconstraintsolver.IsConstrained(pritgt)) {
            gameplayconstraintsolver.RecursiveTeleport(pritgt, worldxf);
            return;
        }
    }
    gamespace->DeferredWorldTeleport(actor, worldxf);
}
}}

namespace NRadEngine { namespace NRadGame {
CR14NetGame *CR14Game::NetGame() const { return netgame; }
}}

namespace NRadEngine { namespace NRadGame {

CR14NetGameMT *CR14Game::NetGameMT() const { return static_cast<CR14NetGameMT *>(netgame); }
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14Game::Multiplayer() const { return netgame && netgame->Initialized(); }
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14Game::MultiplayerApp() const { return flags.True(0x800000000000000LL); }
}}
namespace NRadEngine { namespace NRadGame {
void CR14Game::SetMultiplayerApp() {
    flags.SetTo(0x800000000000000, 1);
    flags.SetTo(0x1000000000000000, 1);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14Game::SettingValue(CSymbol64 group, CSymbol64 name, float &value) const {
    if (group == RAD_SYM("display"))
    {
        if (name == RAD_SYM("resolutionscale"))
        {
            value = gfxsettings.resolutionscale;
            return 1;
        }
        else if (name == RAD_SYM("sharpening"))
        {
            value = gfxsettings.sharpening;
            return 1;
        }
    }
    else if (group == RAD_SYM("audio"))
    {
        if (name == RAD_SYM("announcer"))
        {
            value = gamesettings.announcer;
            return 1;
        }
        else if (name == RAD_SYM("music"))
        {
            value = gamesettings.music;
            return 1;
        }
        else if (name == RAD_SYM("sfx"))
        {
            value = gamesettings.sfx;
            return 1;
        }
        else if (name == RAD_SYM("voip"))
        {
            value = gamesettings.voip;
            return 1;
        }
    }
    else if (group == RAD_SYM("game"))
    {
        if (name == RAD_SYM("smoothrotationspeed"))
        {
            value = gamesettings.smoothrotationspeed;
            return 1;
        }
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14Game::SettingValue(CSymbol64 category, CSymbol64 name, unsigned int &value) const {
    if (category == RAD_SYM("display")) {
        if (name == RAD_SYM("monitor")) {
            value = gfxsettings.display;
            return 1;
        }
        if (name == RAD_SYM("fullscreen")) {
            value = gfxsettings.fullscreen;
            return 1;
        }
        if (name == RAD_SYM("multires")) {
            value = CGRenderConfig::EnableMultiResVR();
            return 1;
        }
        if (name == RAD_SYM("autoresolution")) {
            value = gfxsettings.adaptiveresolution;
            return 1;
        }
    } else if (category == RAD_SYM("graphics")) {
        if (name == RAD_SYM("qualitylevel")) {
            value = gfxsettings.qualitylevel;
            return 1;
        }
        if (name == RAD_SYM("antialiasing")) {
            value = gfxsettings.msaa;
            return 1;
        }
        if (name == RAD_SYM("temporalaa")) {
            value = gfxsettings.temporalaa;
            return 1;
        }
        if (name == RAD_SYM("renderer")) {
            value = gfxsettings.renderer;
            return 1;
        }
        if (name == RAD_SYM("lightinglevel")) {
            value = gfxsettings.quality.lights;
            return 1;
        }
        if (name == RAD_SYM("volumetrics")) {
            value = gfxsettings.quality.volumetrics;
            return 1;
        }
        if (name == RAD_SYM("bloom")) {
            value = gfxsettings.quality.bloom;
            return 1;
        }
        if (name == RAD_SYM("displaycount")) {
            value = (unsigned int)CGS::DisplayCount();
            return 1;
        }
        if (name == RAD_SYM("shadowquality")) {
            value = (unsigned int)GetGfxShadowQuality(gfxsettings);
            return 1;
        }
        if (name == RAD_SYM("meshquality")) {
            value = gfxsettings.quality.meshes;
            return 1;
        }
        if (name == RAD_SYM("fxquality")) {
            value = gfxsettings.quality.fx;
            return 1;
        }
        if (name == RAD_SYM("lightingquality")) {
            value = gfxsettings.quality.lights;
            return 1;
        }
        if (name == RAD_SYM("texturequality")) {
            value = gfxsettings.quality.textures;
            return 1;
        }
    } else if (category == RAD_SYM("game")) {
        if (name == RAD_SYM("hud")) {
            value = gamesettings.HUD();
            return 1;
        }
        if (name == RAD_SYM("yaw")) {
            value = gamesettings.EnableYaw();
            return 1;
        }
        if (name == RAD_SYM("pitch")) {
            value = gamesettings.EnablePitch();
            return 1;
        }
        if (name == RAD_SYM("roll")) {
            value = gamesettings.EnableRoll();
            return 1;
        }
        if (name == RAD_SYM("smoothrotation")) {
            value = gamesettings.EnableSmoothRotation();
            return 1;
        }
        if (name == RAD_SYM("highperformancemode")) {
            value = gamesettings.HighPerformanceMode();
            return 1;
        }
    } else if (category == RAD_SYM("audio")) {
        if (name == RAD_SYM("voipmode")) {
            if (gamesettings.VOIPAlwaysOn()) {
                value = 0;
                return 1;
            }
            if (gamesettings.VOIPPushToTalk()) {
                value = 2;
                return 1;
            }
            if (gamesettings.VOIPPushToMute()) {
                value = 3;
                return 1;
            }
            value = 1;
            return 1;
        }
    } else if (category == RAD_SYM("localization")) {
        if (name == RAD_SYM("text")) {
            if (languagetextid == 0) {
                value = 0;
                return 1;
            }
            if (languagetextid == 2) {
                value = 1;
                return 1;
            }
            if (languagetextid == 4) {
                value = 2;
                return 1;
            }
            if (languagetextid == 0x10) {
                value = 3;
                return 1;
            }
            if (languagetextid == 0x12) {
                value = 4;
                return 1;
            }
            if (languagetextid == 0x13) {
                value = 5;
                return 1;
            }
            if (languagetextid == 0x14) {
                value = 6;
                return 1;
            }
        } else if (name == RAD_SYM("audio")) {
            if (languageaudioid == 0) {
                value = 0;
                return 1;
            }
            if (languageaudioid == 2) {
                value = 1;
                return 1;
            }
            if (languageaudioid == 4) {
                value = 2;
                return 1;
            }
            if (languageaudioid == 0x10) {
                value = 3;
                return 1;
            }
            if (languageaudioid == 0x12) {
                value = 4;
                return 1;
            }
            if (languageaudioid == 0x13) {
                value = 5;
                return 1;
            }
            if (languageaudioid == 0x14) {
                value = 6;
                return 1;
            }
        }
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14Game::ApplySettingValue(CSymbol64 category, CSymbol64 name, float value) {
    if (category == RAD_SYM("display")) {
        if (name == RAD_SYM("resolutionscale")) {
            gfxsettings.resolutionscale = value;
            ApplyRuntimeGfxSettings(gfxsettings);
        }
        if (name == RAD_SYM("sharpening")) {
            gfxsettings.sharpening = value;
            ApplyRuntimeGfxSettings(gfxsettings);
        }
    } else if (category == RAD_SYM("audio")) {
        if (name == RAD_SYM("announcer")) {
            gamesettings.announcer = value;
            gamesettings.Apply();
        } else if (name == RAD_SYM("music")) {
            gamesettings.music = value;
            gamesettings.Apply();
        } else if (name == RAD_SYM("sfx")) {
            gamesettings.sfx = value;
            gamesettings.Apply();
        } else if (name == RAD_SYM("voip")) {
            gamesettings.voip = value;
            gamesettings.Apply();
        }
    } else if (category == RAD_SYM("game")) {
        if (name == RAD_SYM("smoothrotationspeed")) {
            gamesettings.smoothrotationspeed = value;
            gamesettings.Apply();
        }
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14Game::ApplySettingValue(CSymbol64 category, CSymbol64 name, unsigned int value) {
    if (category == RAD_SYM("display")) {
        if (name == RAD_SYM("monitor")) {
            gfxsettings.display = value;
            ApplyRuntimeGfxSettings(gfxsettings);
        } else if (name == RAD_SYM("fullscreen")) {
            gfxsettings.fullscreen = value;
            ApplyRuntimeGfxSettings(gfxsettings);
        } else if (name == RAD_SYM("multires")) {
            gfxsettings.multires = value;
            ApplyRuntimeGfxSettings(gfxsettings);
        } else if (name == RAD_SYM("autoresolution")) {
            gfxsettings.adaptiveresolution = value;
            ApplyRuntimeGfxSettings(gfxsettings);
        }
    } else if (category == RAD_SYM("graphics")) {
        if (name == RAD_SYM("qualitylevel")) {
            gfxsettings.qualitylevel = (EGfxQualityLevel)value;
            GfxQualityTemplate(gfxsettings.qualitylevel, gfxsettings.quality);
            ApplyRuntimeGfxSettings(gfxsettings);
        } else if (name == RAD_SYM("antialiasing")) {
            gfxsettings.msaa = (EMSAAMode)value;
            ApplyRuntimeGfxSettings(gfxsettings);
        } else if (name == RAD_SYM("temporalaa")) {
            gfxsettings.temporalaa = value;
            ApplyRuntimeGfxSettings(gfxsettings);
        } else if (name == RAD_SYM("renderer")) {
            gfxsettings.renderer = value;  // read at the next start
        } else if (name == RAD_SYM("lightinglevel")) {
            gfxsettings.quality.lights = (EGfxLightQualityLevel)value;
            ApplyRuntimeGfxSettings(gfxsettings);
        } else if (name == RAD_SYM("volumetrics")) {
            gfxsettings.quality.volumetrics = value;
            ApplyRuntimeGfxSettings(gfxsettings);
        } else if (name == RAD_SYM("bloom")) {
            gfxsettings.quality.bloom = value;
            ApplyRuntimeGfxSettings(gfxsettings);
        } else if (name == RAD_SYM("display")) {
            gfxsettings.display = value;
        } else if (name == RAD_SYM("shadowquality")) {
            SetGfxShadowQualityLevel(gfxsettings.quality, value);
            ApplyRuntimeGfxSettings(gfxsettings);
        } else if (name == RAD_SYM("meshquality")) {
            gfxsettings.quality.meshes = (EGfxMeshQualityLevel)value;
            ApplyRuntimeGfxSettings(gfxsettings);
        } else if (name == RAD_SYM("fxquality")) {
            gfxsettings.quality.fx = (EGfxFXQualityLevel)value;
            ApplyRuntimeGfxSettings(gfxsettings);
        } else if (name == RAD_SYM("texturequality")) {
            gfxsettings.quality.textures = (EGfxTextureQualityLevel)value;
            ApplyRuntimeGfxSettings(gfxsettings);
        } else if (name == RAD_SYM("lightingquality")) {
            gfxsettings.quality.lights = (EGfxLightQualityLevel)value;
            ApplyRuntimeGfxSettings(gfxsettings);
        }
    } else if (category == RAD_SYM("game")) {
        if (name == RAD_SYM("hud")) {
            gamesettings.SetHUD(value);
            gamesettings.Apply();
            return 1;
        } else if (name == RAD_SYM("yaw")) {
            gamesettings.SetEnableYaw(value);
            gamesettings.Apply();
            return 1;
        } else if (name == RAD_SYM("pitch")) {
            gamesettings.SetEnablePitch(value);
            gamesettings.Apply();
            return 1;
        } else if (name == RAD_SYM("roll")) {
            gamesettings.SetEnableRoll(value);
            gamesettings.Apply();
            return 1;
        } else if (name == RAD_SYM("smoothrotation")) {
            gamesettings.SetEnableSmoothRotation(value);
            gamesettings.Apply();
            return 1;
        } else if (name == RAD_SYM("highperformancemode")) {
            gamesettings.SetHighPerformanceMode(value);
            gamesettings.Apply();
            return 1;
        }
    } else if (category == RAD_SYM("audio")) {
        if (name == RAD_SYM("voipmode")) {
            if (value == 0) {
                gamesettings.SetVOIPAlwaysOn(1);
                gamesettings.SetVOIPPushToTalk(0);
                gamesettings.SetVOIPPushToMute(0);
            } else if (value == 1) {
                gamesettings.SetVOIPAlwaysOn(0);
                gamesettings.SetVOIPPushToTalk(0);
                gamesettings.SetVOIPPushToMute(0);
            } else if (value == 2) {
                gamesettings.SetVOIPAlwaysOn(0);
                gamesettings.SetVOIPPushToTalk(1);
                gamesettings.SetVOIPPushToMute(0);
            } else if (value == 3) {
                gamesettings.SetVOIPAlwaysOn(0);
                gamesettings.SetVOIPPushToTalk(0);
                gamesettings.SetVOIPPushToMute(1);
            }
            gamesettings.Apply();
        }
    } else if (category == RAD_SYM("localization")) {
        if (name == RAD_SYM("text")) {
            if (value == 0)
                languagetextid = 0;
            else if (value == 1)
                languagetextid = 2;
            else if (value == 2)
                languagetextid = 4;
            else if (value == 3)
                languagetextid = 0x10;
            else if (value == 4)
                languagetextid = 0x12;
            else if (value == 5)
                languagetextid = 0x13;
            else if (value == 6)
                languagetextid = 0x14;
            SetActiveLanguageIndex(languagetextid);
            gamesettings.languagetextid = languagetextid;
            const CTable<CCanvasUICS::MT *> *canvasuis = GameSpaceMT(RAD_SYM("mnu_master"))->FindComponentSystemsOfTypeMT<CCanvasUICS>();
            if (canvasuis) {
                for (unsigned __int64 i = 0; i < canvasuis->Used(); ++i)
                    (*canvasuis)[i]->SetAllAsChanged();
            }
        } else if (name == RAD_SYM("audio")) {
            if (value == 0)
                languageaudioid = 0;
            else if (value == 1)
                languageaudioid = 2;
            else if (value == 2)
                languageaudioid = 4;
            else if (value == 3)
                languageaudioid = 0x10;
            else if (value == 4)
                languageaudioid = 0x12;
            else if (value == 5)
                languageaudioid = 0x13;
            else if (value == 6)
                languageaudioid = 0x14;
            gamesettings.languageaudioid = languageaudioid;
        }
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14Game::ToggleDebugCamera() {
    if (!hplayernav.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Global gamespace not initialized yet. Can't enable debug cam."); } while (0);
        return;
    }
    flags.Toggle(0x400000000000000LL);
    const unsigned int enabled = flags.True(0x400000000000000LL);
    if (enabled) {
        CTransfQS trans = hplayernav.ComponentSystem<CR14PlayerNavCS>()->FinalTransform(hplayernav.Component());
        CViewerCamera &camera = viewercammgr->Camera(0);
        camera.SetPos(trans.T());
        camera.SetRot(trans.R());
        if (vrcam) {
            camera.SetFovy(vrcam->FovY());
            camera.SetNearPlane(vrcam->NearPlane());
            camera.SetFarPlane(vrcam->FarPlane());
        }
    }
    SetTranslationEnabled(enabled ? 0 : 1);
}
}}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14Game::DebugCameraEnabled() const { return flags.True(0x400000000000000LL); }
}}

namespace NRadEngine {
template <int N> STempString<N> MakeTStrPrintF(const char *fmt, ...) {
    STempString<N> res;
    va_list args;
    va_start(args, fmt);
    CSysString::VSNPrintF(res.s, N, fmt, args);
    va_end(args);
    return res;
}
template STempString<512> MakeTStrPrintF<512>(const char *, ...);
int StandIn_cr14game() { return CThreadData<CRandom, 0>::Slot(); }
}
