#pragma once

#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/events/ceventreg.h"
#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/ckeytable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/font/cfont2.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/gs/data/cgmaterialfxdata.h"
#include "engine/libs/gs/gstypes.h"
#include "engine/libs/input/cinputlistener.h"
#include "engine/libs/os/csysuuid.h"
#include "engine/libs/os/network/csysnet.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
#include "engine/libs/threading/cfiber.h"
#include "game/r14/r14components/r14playershareddata.h"
#include "game/rx/rxgame/crxgame.h"
#include "game/r14/r14game/cr14gameplayconstraintsolver.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "game/r14/r14prencasystems/cvalueregistry.h"
#include "game/r14/r14utils/cr14cuttingrenderer.h"
#include "game/r14/r14utils/cr14scanrenderer.h"
#include "game/r14/r14utils/cr14starrenderer.h"
#include "game/r14/r14utils/sr14gamesettings.h"
#include "game/r14/r14utils/sr14gfxsettings.h"
#include <stddef.h>
namespace NRadEngine { class CEvent; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CPresenceTagged; }
namespace NRadEngine { class CEventParms; }
namespace NRadEngine { class CncaGame; }
namespace NRadEngine { class CGMaterialFX; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { class CGMaterialFXData; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CSoundSymbol; }
namespace NRadEngine { struct SPhCollisionEventRecord; }
namespace NRadEngine { class CGameSaveStream; }
namespace NRadEngine { namespace NRadGame { struct SR14SaveSlotEntry; }}
namespace NRadEngine { namespace NRadGame { struct SR14SaveSlot; }}
namespace NRadEngine { class CGameSaveLoad; }
namespace NRadEngine { namespace NRadGame { struct SR14SaveHeader; }}
namespace NRadEngine { class CncaGameSpace; }
namespace NRadEngine { class CClock; }
namespace NRadEngine { namespace NRadGame { class CR14RefreshSaveSlotsFiber; }}
namespace NRadEngine { class CViewerVRCamera; }
namespace NRadEngine { namespace NRadGame { class CR14CollisionFXHandler; }}
namespace NRadEngine { namespace NRadGame { class CR14CollisionRumbleHandler; }}
namespace NRadEngine { namespace NRadGame { class CR14NetGame; }}
namespace NRadEngine { class CDialogueSceneCS; }
namespace NRadEngine { namespace NRadGame { class CR14PlayerNavCS; }}
namespace NRadEngine { class CMainArgSyntax; }
namespace NRadEngine { class CEngineConfig; }
namespace NRadEngine { struct SComponentEvent; }
namespace NRadEngine { class CDeferredMethodMarker; }
namespace NRadEngine { namespace NRadGame { class CR14Game; }}
namespace NRadEngine { class CMainArgs; }
namespace NRadEngine { struct SLevelLoad; }
namespace NRadEngine { class CValueRegistry; }
namespace NRadEngine { namespace NRadGame { class CR14ScanRenderer; }}
namespace NRadEngine { namespace NRadGame { class CR14CuttingRenderer; }}
namespace NRadEngine { namespace NRadGame { class CR14StarRenderer; }}
namespace NRadEngine { namespace NRadGame { class CR14GameplayConstraintSolver; }}
namespace NRadEngine { namespace NRadGame { struct SR14GameSettings; }}
namespace NRadEngine { namespace NRadGame { struct SR14GfxSettings; }}
struct NRadEngine_CncaGameSpace_MT;
namespace NRadEngine { struct SActor; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { namespace NRadGame { class CR14NetGameMT; }}
namespace NRadEngine { namespace NRadGame {
struct SR14SaveHeader {
public:
    ::NRadEngine::CFixedStringT<128> title;
    unsigned __int64 duration;
    unsigned __int64 majorversion;
    int SaveLoad(::NRadEngine::CGameSaveStream &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SaveHeader) == 144, "sizeof NRadEngine::NRadGame::SR14SaveHeader");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SaveHeader, title) == 0, "offsetof NRadEngine::NRadGame::SR14SaveHeader::title");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SaveHeader, duration) == 128, "offsetof NRadEngine::NRadGame::SR14SaveHeader::duration");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SaveHeader, majorversion) == 136, "offsetof NRadEngine::NRadGame::SR14SaveHeader::majorversion");
namespace NRadEngine { namespace NRadGame {
struct SR14SaveSlotEntry {
public:
    ::NRadEngine::CFixedStringT<512> filename;
    __int64 timestamp;
    ::NRadEngine::NRadGame::SR14SaveHeader header;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SaveSlotEntry) == 664, "sizeof NRadEngine::NRadGame::SR14SaveSlotEntry");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SaveSlotEntry, filename) == 0, "offsetof NRadEngine::NRadGame::SR14SaveSlotEntry::filename");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SaveSlotEntry, timestamp) == 512, "offsetof NRadEngine::NRadGame::SR14SaveSlotEntry::timestamp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SaveSlotEntry, header) == 520, "offsetof NRadEngine::NRadGame::SR14SaveSlotEntry::header");
namespace NRadEngine { namespace NRadGame {
struct SR14SaveSlot {
public:
    ::NRadEngine::CFixedStringT<512> name;
    ::NRadEngine::CTable<::NRadEngine::NRadGame::SR14SaveSlotEntry> saves;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14SaveSlot) == 568, "sizeof NRadEngine::NRadGame::SR14SaveSlot");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SaveSlot, name) == 0, "offsetof NRadEngine::NRadGame::SR14SaveSlot::name");
static_assert(offsetof(::NRadEngine::NRadGame::SR14SaveSlot, saves) == 512, "offsetof NRadEngine::NRadGame::SR14SaveSlot::saves");
namespace NRadEngine { namespace NRadGame {
class CR14RefreshSaveSlotsFiber : public ::NRadEngine::CFiber {
public:
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SaveSlot> * saveslots;
    ::NRadEngine::CGameSaveLoad * gamesaveload;
    unsigned int loadingheader;
    ::NRadEngine::SPad<4> pad_;
    ::NRadEngine::NRadGame::SR14SaveHeader * curheader;
    virtual void Run();
    void LoadHeader(::NRadEngine::CGameSaveStream &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14RefreshSaveSlotsFiber) == 104, "sizeof NRadEngine::NRadGame::CR14RefreshSaveSlotsFiber");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RefreshSaveSlotsFiber, saveslots) == 72, "offsetof NRadEngine::NRadGame::CR14RefreshSaveSlotsFiber::saveslots");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RefreshSaveSlotsFiber, gamesaveload) == 80, "offsetof NRadEngine::NRadGame::CR14RefreshSaveSlotsFiber::gamesaveload");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RefreshSaveSlotsFiber, loadingheader) == 88, "offsetof NRadEngine::NRadGame::CR14RefreshSaveSlotsFiber::loadingheader");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RefreshSaveSlotsFiber, pad_) == 92, "offsetof NRadEngine::NRadGame::CR14RefreshSaveSlotsFiber::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14RefreshSaveSlotsFiber, curheader) == 96, "offsetof NRadEngine::NRadGame::CR14RefreshSaveSlotsFiber::curheader");
namespace NRadEngine { namespace NRadGame {
class CR14Game : public ::NRadEngine::NRadGame::CRxGame {
    friend class CR14SaveSettingsNode;
public:
    enum ER14GameMode : unsigned int { eBootGameMode = 0, eMenuGameMode = 1, eMenuUnpausedMode = 2, eGameplayGameMode = 3, eToMenuGameMode = 4, eToGameplayGameMode = 5, eToMultiplayerGameMode = 6 };
    struct MT;
    struct SSavedGrab;
    ::NRadEngine::CncaGameSpace * sysgamespaces[2];
    ::NRadEngine::CClock * menuclock;
    float vrscale;
    ::NRadEngine::NRadGame::CR14Game::ER14GameMode r14gamemode;
    ::NRadEngine::CSymbol64 queuedlevel;
    ::NRadEngine::CSymbol64 queuedcheckpoint;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> activegameplaylevelnames;
    ::NRadEngine::CTable<::NRadEngine::CSymbol64> inactivegameplaylevelnames;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SaveSlot> saveslots;
    ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SaveSlot> nextsaveslots;
    ::NRadEngine::NRadGame::CR14RefreshSaveSlotsFiber * refreshsaveslotsfiber;
    ::NRadEngine::CFixedStringT<512> activesaveslot;
    ::NRadEngine::NRadGame::SR14SaveHeader saveheader;
    unsigned int iskeysave;
    unsigned int isforcepaused;
    unsigned int languagetextid;
    unsigned int languageaudioid;
    ::NRadEngine::SPad<4> padding;
    unsigned int applyonloadfssettings;
    ::NRadEngine::CGFullScreenEffectSettings onloadfssettings;
    unsigned __int64 startduration;
    unsigned __int64 beginsessionts;
    ::NRadEngine::CValueRegistry valuereg;
    ::NRadEngine::CInputListener input;
    ::NRadEngine::CViewerVRCamera * vrcam;
    ::NRadEngine::CFont2 fontarial24;
    ::NRadEngine::NRadGame::CR14CollisionFXHandler * cfxhandler;
    ::NRadEngine::NRadGame::CR14CollisionRumbleHandler * crumblehandler;
    unsigned __int64 ovrprovider;
    unsigned __int64 radprovider;
    unsigned __int64 dmoprovider;
    ::NRadEngine::NRadGame::CR14NetGame * netgame;
    ::NRadEngine::CSymbol64 startlobbyop;
    ::NRadEngine::SUuid startlobbyid;
    ::NRadEngine::CSysNet::TIpv4Addr startlobbyip;
    ::NRadEngine::CSysNet::TPort startlobbyport;
    unsigned short startlobbyteam;
    ::NRadEngine::CDialogueSceneCS * dialoguescenecs;
    ::NRadEngine::CComponentHandle<::NRadEngine::NRadGame::CR14PlayerNavCS> hplayernav;
    ::NRadEngine::NRadGame::CR14ScanRenderer scanrenderer;
    ::NRadEngine::NRadGame::CR14CuttingRenderer cuttingrenderer;
    ::NRadEngine::NRadGame::CR14StarRenderer starrenderer;
    ::NRadEngine::EMSAAMode msaamode;
    float pausetimer;
    ::NRadEngine::NRadGame::SR14GameSettings gamesettings;
    ::NRadEngine::NRadGame::SR14GfxSettings gfxsettings;
    ::NRadEngine::NRadGame::CR14GameplayConstraintSolver gameplayconstraintsolver;
    ::NRadEngine::CSymbol64 respawnlevelname;
    unsigned __int64 disableresetcnt;
    unsigned __int64 pausereadycb;
    unsigned __int64 unpausereadycb;
    unsigned __int64 mcdeviceidx;
    ::NRadEngine::CFlagsT<unsigned int,1> mpflags;
    ::NRadEngine::CFixedStringT<64> usercfgpath;
    ::NRadEngine::CFixedStringT<64> logpath;
    float perfstatstotaltime;
    struct SSavedGrab {
    public:
        unsigned int holding;
        ::NRadEngine::SPad<4> pad_;
        ::NRadEngine::NRadGame::SGrabAttachInfo holdable;
    };
    ::NRadEngine::NRadGame::CR14Game::SSavedGrab pausesavedgrabs[2];
protected:
    static void GuiAssetsCB(void *);
    unsigned __int64 AbilityMaskFromConfig(unsigned __int64);
    unsigned __int64 AbilityMaskFromActiveClone(unsigned __int64);
    virtual int PreprocessCommandLine();
    virtual void BuildCmdLineSyntaxDefinitions(::NRadEngine::CMainArgSyntax &) const;
    virtual int Initialize();
    virtual int Shutdown();
    virtual int ConfigureEngine(::NRadEngine::CEngineConfig &);
    virtual int InitEngine();
    virtual int ShutdownEngine();
    virtual int InitFactories();
    virtual int ShutdownFactories();
    virtual int InitGameData();
    virtual int InitScriptNodes();
    virtual int InitSaveLoad();
    virtual int InitComponentResourceLoadCallbacks();
    virtual int InitComponentPriorities();
    virtual int InitCreateGamespaces();
    int CreateStartGamespaces();
    void CreateMenuGamespaces();
    virtual int InitUI();
    virtual int ShutdownUI();
    void InitializeGlobalGamespace(::NRadEngine::CncaGameSpace *);
    void ShutdownGlobalGamespace(::NRadEngine::CncaGameSpace *);
    virtual void OnDynamicLevelCreate(::NRadEngine::CncaGameSpace *);
    virtual void OnLevelLoad(::NRadEngine::CncaGameSpace *);
    virtual void OnLevelUnload(::NRadEngine::CncaGameSpace *);
    void PauseActiveGameSpaces();
    void UnpauseActiveGameSpaces();
    virtual void UpdateSaveLoad();
    virtual void UpdateGame(unsigned __int64);
    virtual void UpdateUI(unsigned __int64);
    virtual void UpdateR14Menus();
    void UpdateGameMode();
    virtual void UpdateCenterWorldSpace();
    void ExclusiveUpdateCenterWorldSpace();
    virtual void Render();
    virtual float GameSpaceInitFiberDurationOverride();
    void BeginSetNewSaveSlot();
    void EndSetNewSaveSlot();
    void BeginSaveActiveSaveSlot();
    void EndSaveActiveSaveSlot();
    void BeginLoadLatestSaveSlot();
    void EndLoadLatestSaveSlot();
public:
    unsigned int ShouldForcePause();
protected:
    void StartPauseTransition();
    void StartUnpauseTransition();
    virtual void PausedNotification();
    virtual void UnpausedNotification();
    unsigned int EventCB(const ::NRadEngine::SComponentEvent &);
    unsigned int CanReset() const;
    void ResetPlayer(unsigned int);
    void SaveSettings(unsigned int);
    unsigned int WaitingForPauseReady() const;
    void SetWaitingForPauseReady(unsigned int);
    unsigned int WaitingForUnpauseReady() const;
    void SetWaitingForUnpauseReady(unsigned int);
    unsigned int TriggeredUnpause() const;
    void SetTriggeredUnpause(unsigned int);
public:
    ::NRadEngine::CDeferredMethodQueue & __MethodQueue() { return MethodQueue(); }
    ::NRadEngine::CDeferredMethodMarker DeferredMethodMarker() const;
    MT *GetMT() { return (MT *)this; }
    const ::NRadEngine::NRadGame::CR14Game::MT * GetMT() const;
    ::NRadEngine::NRadGame::CR14Game * GetST();
    const ::NRadEngine::NRadGame::CR14Game * GetST() const;
    ::NRadEngine::NRadGame::CR14Game * UnsafeGetST();
    const ::NRadEngine::NRadGame::CR14Game * UnsafeGetST() const;
    CR14Game(const ::NRadEngine::CMainArgs &);
    virtual void UpdateClock();
    virtual void Update(unsigned __int64);
    virtual void RegisterComponentSystemInitMethods(::NRadEngine::CncaGameSpace &) const;
    virtual void RegisterComponentSystemUpdates(::NRadEngine::CncaGameSpace &) const;
    virtual void InputDevicesForActor(::NRadEngine::CSymbol64, unsigned __int64 &, unsigned __int64 &, unsigned __int64 &, unsigned __int64 &, unsigned __int64 &, unsigned __int64 &) const;
    virtual unsigned __int64 GetGameSpaceAllocatorSize(const ::NRadEngine::SLevelLoad &);
    virtual ::NRadEngine::CncaGameSpace * CreateGameSpace(const ::NRadEngine::SLevelLoad &, unsigned int, float);
    virtual void DestroyGameSpace(::NRadEngine::CncaGameSpace *, unsigned int);
    virtual void InitializeGameSpace(::NRadEngine::CncaGameSpace *);
    virtual void FinishLoadGame();
    virtual void OnGameSpaceEnabled(::NRadEngine::CncaGameSpace *);
    virtual int GameSaveLoad(::NRadEngine::CGameSaveStream &);
    virtual void OnSaveGame();
    virtual void OnLoadGame();
    virtual void SetMaxElapsedUS(unsigned __int64);
    void WaitOnLevelLoads(unsigned int);
    void EnableTransitionMenu();
    const ::NRadEngine::CTableXT<::NRadEngine::NRadGame::SR14SaveSlot> & SaveSlots() const;
    void RefreshSaveSlots();
    unsigned int RefreshingSaveSlots() const;
    void AutosaveGame(const char *, unsigned int);
    void SetCurrentSpawnGamespace(::NRadEngine::CncaGameSpace::MT *);
    const ::NRadEngine::CncaGameSpace * CurrentSpawnGamespace() const;
    const ::NRadEngine::CncaGameSpace::MT * CurrentSpawnGamespaceMT() const;
    void CyclePrevSpawnPoint();
    void CycleNextSpawnPoint();
    void SetStartLevel(::NRadEngine::CSymbol64);
    unsigned int InMenuGameMode();
    void RequestPause();
    void RequestUnpause();
    void NewGame();
    void ContinueGame();
    void LoadGame(const char *, const char *);
    void QuitToMain();
    void ScheduleQuitToMain();
    void LoadCheckpoint(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    int BeginMultiplayer();
    void BeginMultiplayerGameplay();
    void EndMultiplayerGameplay();
    void BeginMultiplayerTutorial();
    int EndMultiplayer();
    void ClearNewPlayerExperience();
    unsigned int HasAutoSave() const;
    ::NRadEngine::CncaGameSpace * GlobalGameSpace();
    const ::NRadEngine::CncaGameSpace * GlobalGameSpace() const;
    ::NRadEngine::CncaGameSpace::MT * GlobalGameSpaceMT();
    const ::NRadEngine::CncaGameSpace::MT * GlobalGameSpaceMT() const;
    ::NRadEngine::CValueRegistry & ValueRegistry();
    ::NRadEngine::NRadGame::CR14ScanRenderer * ScanRenderer();
    ::NRadEngine::NRadGame::CR14CuttingRenderer * CuttingRenderer();
    ::NRadEngine::NRadGame::CR14StarRenderer * StarRenderer();
    ::NRadEngine::CViewerVRCamera * VRCamera();
    ::NRadEngine::NRadGame::CR14GameplayConstraintSolver & GameplayConstraintSolver();
    const ::NRadEngine::NRadGame::CR14GameplayConstraintSolver & GameplayConstraintSolver() const;
    ::NRadEngine::NRadGame::CR14GameplayConstraintSolver::MT * GameplayConstraintSolverMT();
    const ::NRadEngine::NRadGame::SR14GameSettings & GameSettings() const;
    const ::NRadEngine::NRadGame::SR14GfxSettings & GfxSettings() const;
    unsigned int LanguageTextID() const;
    unsigned int LanguageAudioID() const;
    virtual void WorldTeleport(::NRadEngine::CncaGameSpace::MT *, ::NRadEngine::SActor, const ::NRadEngine::CTransfQ &);
    unsigned int Demo() const;
    unsigned int NoVR() const;
    unsigned int EnableSmoothRotation() const;
    unsigned int EnableSmoothRoll() const;
    unsigned int UseTouchControls() const;
    unsigned int DebugCamEnabled() const;
    unsigned int NewPlayerExperience() const;
    unsigned int SavingActiveSaveSlot() const;
    unsigned int Branding() const;
    void SetBranding(unsigned int);
    ::NRadEngine::NRadGame::CR14Game::ER14GameMode GameMode() const;
    unsigned __int64 PlayedDuration() const;
    unsigned int IsForcePaused() const;
    unsigned int IsPauseTransitioning() const;
    ::NRadEngine::NRadGame::CR14NetGame * NetGame() const;
    ::NRadEngine::NRadGame::CR14NetGameMT * NetGameMT() const;
    unsigned int Multiplayer() const;
    unsigned int MultiplayerApp() const;
#ifdef LEQ_BOTH
    void LeqSaveSettings() { SaveSettings(MultiplayerApp()); }  // leq_menu.cpp
#endif
    void SetMultiplayerApp();
    void SetStarRenderingIntensity(float);
    void LoadSettings(unsigned int);
    void RequestReset(unsigned int);
    void DisableReset(unsigned int);
    unsigned int SettingValue(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, float &) const;
    unsigned int SettingValue(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned int &) const;
    unsigned int ApplySettingValue(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, float);
    unsigned int ApplySettingValue(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, unsigned int);
    CFuture<unsigned int> DeferredApplySettingValue(CSymbol64 category, CSymbol64 name, float value) {
        return CDeferredMethodQueue::SFunctor3<unsigned int,CR14Game,CSymbol64,CSymbol64,float>::QueueMethod(__MethodQueue(), this, &CR14Game::ApplySettingValue, category, name, value);
    }
    CFuture<unsigned int> DeferredApplySettingValue(CSymbol64 category, CSymbol64 name, unsigned int value) {
        return CDeferredMethodQueue::SFunctor3<unsigned int,CR14Game,CSymbol64,CSymbol64,unsigned int>::QueueMethod(__MethodQueue(), this, &CR14Game::ApplySettingValue, category, name, value);
    }
    void ToggleDebugCamera();
    unsigned int DebugCameraEnabled() const;
    void DeferredToggleDebugCamera() {
        CDeferredMethodQueue::SFunctor0<void, CR14Game>::QueueMethod(__MethodQueue(), this, &CR14Game::ToggleDebugCamera);
    }
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14Game) == 18232, "sizeof NRadEngine::NRadGame::CR14Game");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, sysgamespaces) == 7040, "offsetof NRadEngine::NRadGame::CR14Game::sysgamespaces");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, menuclock) == 7056, "offsetof NRadEngine::NRadGame::CR14Game::menuclock");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, vrscale) == 7064, "offsetof NRadEngine::NRadGame::CR14Game::vrscale");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, r14gamemode) == 7068, "offsetof NRadEngine::NRadGame::CR14Game::r14gamemode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, queuedlevel) == 7072, "offsetof NRadEngine::NRadGame::CR14Game::queuedlevel");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, queuedcheckpoint) == 7080, "offsetof NRadEngine::NRadGame::CR14Game::queuedcheckpoint");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, activegameplaylevelnames) == 7088, "offsetof NRadEngine::NRadGame::CR14Game::activegameplaylevelnames");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, inactivegameplaylevelnames) == 7144, "offsetof NRadEngine::NRadGame::CR14Game::inactivegameplaylevelnames");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, saveslots) == 7200, "offsetof NRadEngine::NRadGame::CR14Game::saveslots");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, nextsaveslots) == 7256, "offsetof NRadEngine::NRadGame::CR14Game::nextsaveslots");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, refreshsaveslotsfiber) == 7312, "offsetof NRadEngine::NRadGame::CR14Game::refreshsaveslotsfiber");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, activesaveslot) == 7320, "offsetof NRadEngine::NRadGame::CR14Game::activesaveslot");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, saveheader) == 7832, "offsetof NRadEngine::NRadGame::CR14Game::saveheader");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, iskeysave) == 7976, "offsetof NRadEngine::NRadGame::CR14Game::iskeysave");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, isforcepaused) == 7980, "offsetof NRadEngine::NRadGame::CR14Game::isforcepaused");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, languagetextid) == 7984, "offsetof NRadEngine::NRadGame::CR14Game::languagetextid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, languageaudioid) == 7988, "offsetof NRadEngine::NRadGame::CR14Game::languageaudioid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, padding) == 7992, "offsetof NRadEngine::NRadGame::CR14Game::padding");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, applyonloadfssettings) == 7996, "offsetof NRadEngine::NRadGame::CR14Game::applyonloadfssettings");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, onloadfssettings) == 8000, "offsetof NRadEngine::NRadGame::CR14Game::onloadfssettings");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, startduration) == 9152, "offsetof NRadEngine::NRadGame::CR14Game::startduration");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, beginsessionts) == 9160, "offsetof NRadEngine::NRadGame::CR14Game::beginsessionts");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, valuereg) == 9168, "offsetof NRadEngine::NRadGame::CR14Game::valuereg");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, input) == 9600, "offsetof NRadEngine::NRadGame::CR14Game::input");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, vrcam) == 9744, "offsetof NRadEngine::NRadGame::CR14Game::vrcam");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, fontarial24) == 9752, "offsetof NRadEngine::NRadGame::CR14Game::fontarial24");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, cfxhandler) == 9824, "offsetof NRadEngine::NRadGame::CR14Game::cfxhandler");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, crumblehandler) == 9832, "offsetof NRadEngine::NRadGame::CR14Game::crumblehandler");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, ovrprovider) == 9840, "offsetof NRadEngine::NRadGame::CR14Game::ovrprovider");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, radprovider) == 9848, "offsetof NRadEngine::NRadGame::CR14Game::radprovider");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, dmoprovider) == 9856, "offsetof NRadEngine::NRadGame::CR14Game::dmoprovider");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, netgame) == 9864, "offsetof NRadEngine::NRadGame::CR14Game::netgame");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, startlobbyop) == 9872, "offsetof NRadEngine::NRadGame::CR14Game::startlobbyop");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, startlobbyid) == 9880, "offsetof NRadEngine::NRadGame::CR14Game::startlobbyid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, startlobbyip) == 9896, "offsetof NRadEngine::NRadGame::CR14Game::startlobbyip");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, startlobbyport) == 9900, "offsetof NRadEngine::NRadGame::CR14Game::startlobbyport");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, startlobbyteam) == 9902, "offsetof NRadEngine::NRadGame::CR14Game::startlobbyteam");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, dialoguescenecs) == 9904, "offsetof NRadEngine::NRadGame::CR14Game::dialoguescenecs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, hplayernav) == 9912, "offsetof NRadEngine::NRadGame::CR14Game::hplayernav");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, scanrenderer) == 9960, "offsetof NRadEngine::NRadGame::CR14Game::scanrenderer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, cuttingrenderer) == 12400, "offsetof NRadEngine::NRadGame::CR14Game::cuttingrenderer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, starrenderer) == 13992, "offsetof NRadEngine::NRadGame::CR14Game::starrenderer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, msaamode) == 15464, "offsetof NRadEngine::NRadGame::CR14Game::msaamode");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, pausetimer) == 15468, "offsetof NRadEngine::NRadGame::CR14Game::pausetimer");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, gamesettings) == 15472, "offsetof NRadEngine::NRadGame::CR14Game::gamesettings");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, gfxsettings) == 15512, "offsetof NRadEngine::NRadGame::CR14Game::gfxsettings");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, gameplayconstraintsolver) == 15616, "offsetof NRadEngine::NRadGame::CR14Game::gameplayconstraintsolver");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, respawnlevelname) == 17720, "offsetof NRadEngine::NRadGame::CR14Game::respawnlevelname");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, disableresetcnt) == 17728, "offsetof NRadEngine::NRadGame::CR14Game::disableresetcnt");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, pausereadycb) == 17736, "offsetof NRadEngine::NRadGame::CR14Game::pausereadycb");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, unpausereadycb) == 17744, "offsetof NRadEngine::NRadGame::CR14Game::unpausereadycb");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, mcdeviceidx) == 17752, "offsetof NRadEngine::NRadGame::CR14Game::mcdeviceidx");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, mpflags) == 17760, "offsetof NRadEngine::NRadGame::CR14Game::mpflags");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, usercfgpath) == 17764, "offsetof NRadEngine::NRadGame::CR14Game::usercfgpath");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, logpath) == 17828, "offsetof NRadEngine::NRadGame::CR14Game::logpath");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, perfstatstotaltime) == 17892, "offsetof NRadEngine::NRadGame::CR14Game::perfstatstotaltime");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game, pausesavedgrabs) == 17896, "offsetof NRadEngine::NRadGame::CR14Game::pausesavedgrabs");
static_assert(sizeof(::NRadEngine::NRadGame::CR14Game::SSavedGrab) == 168, "sizeof NRadEngine::NRadGame::CR14Game::SSavedGrab");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game::SSavedGrab, holding) == 0, "offsetof NRadEngine::NRadGame::CR14Game::SSavedGrab::holding");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game::SSavedGrab, pad_) == 4, "offsetof NRadEngine::NRadGame::CR14Game::SSavedGrab::pad_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14Game::SSavedGrab, holdable) == 8, "offsetof NRadEngine::NRadGame::CR14Game::SSavedGrab::holdable");
struct NRadEngine::NRadGame::CR14Game::MT : public ::NRadEngine::NRadGame::CR14Game {
public:
private:
    MT(const ::NRadEngine::CMainArgs &);
};
static_assert(sizeof(::NRadEngine::NRadGame::CR14Game::MT) == 18232, "sizeof NRadEngine::NRadGame::CR14Game::MT");
#include "engine/libs/netservice/cnsprovider.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14Game::UseTouchControls() const { return flags.True(0x200000000000000LL); }
inline CR14ScanRenderer *CR14Game::ScanRenderer() { return &scanrenderer; }
inline CR14GameplayConstraintSolver &CR14Game::GameplayConstraintSolver() { return gameplayconstraintsolver; }
inline const CR14GameplayConstraintSolver &CR14Game::GameplayConstraintSolver() const { return gameplayconstraintsolver; }
inline CR14GameplayConstraintSolver::MT *CR14Game::GameplayConstraintSolverMT() { return static_cast<CR14GameplayConstraintSolver::MT *>(&gameplayconstraintsolver); }
inline unsigned int CR14Game::DebugCamEnabled() const { return flags.True(0x400000000000000LL); }
inline unsigned int CR14Game::NoVR() const { return flags.True(0x40000000000000LL); }
inline CViewerVRCamera *CR14Game::VRCamera() { return vrcam; }
inline unsigned int CR14Game::EnableSmoothRotation() const { return flags.True(0x80000000000000LL); }
inline unsigned int CR14Game::EnableSmoothRoll() const { return flags.True(0x100000000000000LL); }
inline CncaGameSpace *CR14Game::GlobalGameSpace() { return sysgamespaces[0]; }
inline CncaGameSpace::MT *CR14Game::GlobalGameSpaceMT() { return sysgamespaces[0]->GetMT(); }
inline const CncaGameSpace::MT *CR14Game::GlobalGameSpaceMT() const { return sysgamespaces[0]->GetMT(); }
inline const SR14GameSettings &CR14Game::GameSettings() const { return gamesettings; }
}}

namespace NRadEngine { namespace NRadGame { inline CR14CuttingRenderer *CR14Game::CuttingRenderer() { return &cuttingrenderer; } }}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14Game::NewPlayerExperience() const { return flags.True(0x2000000000000000LL); }
}}

namespace NRadEngine { namespace NRadGame {
inline void CR14Game::RequestReset(unsigned int waitongamespaces)
{
    flags.SetTo(0x2000000000000LL, waitongamespaces);
    flags.Set(0x4000000000000LL);
}
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14Game::Demo() const { return flags.True(0x20000000000000LL); }
}}

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/threading/cdeferredmethodqueue.h"
namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine {
namespace NRadGame {
}
}

namespace NRadEngine { namespace NRadGame {
inline CR14Game::ER14GameMode CR14Game::GameMode() const { return r14gamemode; }
inline CR14Game *CR14Game::GetST() { return this; }
inline unsigned int CR14Game::IsForcePaused() const { return isforcepaused; }
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14Game::IsPauseTransitioning() const {
    return WaitingForPauseReady() || WaitingForUnpauseReady() || TriggeredUnpause() || NextPauseState() != Paused() || pausetimer > 0.0f;
}
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14Game::WaitingForPauseReady() const { return flags.True(0x200000000000LL); }
inline unsigned int CR14Game::WaitingForUnpauseReady() const { return flags.True(0x400000000000LL); }
inline unsigned int CR14Game::TriggeredUnpause() const { return flags.True(0x800000000000LL); }
}}

namespace NRadEngine { namespace NRadGame {
inline const SR14GfxSettings &CR14Game::GfxSettings() const { return gfxsettings; }
}}

namespace NRadEngine {
inline void NRadGame::CR14Game::SetStarRenderingIntensity(float intensity) { starrenderer.SetIntensity(intensity); }
}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14Game::Branding() const { return flags.True(0x8000000000000000ULL); }
inline void CR14Game::SetBranding(unsigned int enable) { flags.SetTo(0x8000000000000000ULL, enable); }
}}
