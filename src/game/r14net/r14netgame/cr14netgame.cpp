#include "engine/libs/properties/cpropertylist.h"
#include "engine/libs/broadcast/creplicatedvariables.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/crypt/crypt.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/netservice/nstypes.h"
#include "engine/libs/os/utilities/csysservice.h"
#include "game/r14/r14components/cr14batterypackcs.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "game/r14net/r14netcommon/r14netconfig.h"
#include "game/r14/r14prencasystems/cvalueregistry.h"
#include "engine/libs/broadcast/creplicatedvariables.h"
#include "engine/libs/gs/cgtexture.h"
#include "engine/libs/json/cjsoninspectorread.h"
#include "engine/libs/netservice/cnsisocial.h"
#include "engine/libs/netservice/nsuserevents_service.h"
#include "game/r14net/r14netcommon/r14netleaderboards.h"
#include "game/r14net/r14netcommon/r14netuiswatches.h"
#include "game/r14net/r14netcommon/r14netunlocks.h"
#include "game/r14net/r14netcommon/sr14netloadout.h"
#include "engine/libs/game/cgamestats.h"
#include "game/r14net/r14netcommon/sr14netprofilestats.h"
#include "game/r14net/r14netcommon/sr14netmatchstats.h"
#include "game/r14net/r14netcommon/sr14netrewards.h"
#include "game/r14net/r14netgame/sr14userconductsettings.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "engine/libs/gs/cgrendercollector.h"
#include "engine/libs/netservice/cnsuser.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine { namespace NRadGame {
static const CSymbol64 kFontArialRnd = RAD_SYM("arielroundedb24");
static const CSymbol64 kGeneralLoadout = RAD_SYM("general");
}}

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include <stddef.h>
namespace NRadEngine { class CGTexture; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { namespace NRadGame {
struct SR14NetCompareTextureNames {
public:
    static __int64 Compare(const ::NRadEngine::CGTexture *, const ::NRadEngine::CGTexture *);
    static __int64 Compare(const ::NRadEngine::CGTexture *, ::NRadEngine::CSymbol64);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetCompareTextureNames) == 1, "sizeof NRadEngine::NRadGame::SR14NetCompareTextureNames");
namespace NRadEngine { namespace NRadGame {
struct SR14NetEarnedAward {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CSymbol64 stat;
    int score;
    ::NRadEngine::SPad<4> pad;
    SR14NetEarnedAward();
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14NetEarnedAward) == 24, "sizeof NRadEngine::NRadGame::SR14NetEarnedAward");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetEarnedAward, name) == 0, "offsetof NRadEngine::NRadGame::SR14NetEarnedAward::name");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetEarnedAward, stat) == 8, "offsetof NRadEngine::NRadGame::SR14NetEarnedAward::stat");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetEarnedAward, score) == 16, "offsetof NRadEngine::NRadGame::SR14NetEarnedAward::score");
static_assert(offsetof(::NRadEngine::NRadGame::SR14NetEarnedAward, pad) == 20, "offsetof NRadEngine::NRadGame::SR14NetEarnedAward::pad");
#include "engine/libs/input/cinputdevice.h"

#include "engine/libs/containers/cfixedstring.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/json/cjsoninspectorread.h"
#include "engine/libs/broadcast/cbroadcaster.h"
#include "engine/libs/broadcast/cbroadcaster_internal.h"
#include "engine/libs/broadcast/ctcpbroadcaster.h"
#include "engine/libs/containers/cpair.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/containers/ctemparray.h"
#include "engine/libs/essentials/utils.h"
#include "engine/libs/logging/writelog.h"
#include "game/r14net/r14netcomponents/cr14nettouchinteractcs.h"
#include "game/r14net/r14netcomponents/cr14netpunchablecs.h"
#include "game/r14net/r14netcomponents/cr14remoteplayercs.h"
#include "game/r14net/r14netcomponents/cr14playerbroadcastercs.h"
#include "engine/libs/netservice/cnslobby.h"
#include "engine/libs/netservice/cnsisocial.h"
#include "engine/libs/io/cfiletypes.h"
#include "engine/libs/netservice/nsuserevents_service.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/threading/cthreaddata.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14game/r14logger.h"
#include "game/r14net/r14netcommon/sr14netrewards.h"
#include "game/r14net/r14netgame/cr14netgame.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/netservice/cnsuser.h"
#include "engine/libs/os/network/csysnet.h"
#include "game/r14net/r14netgame/cr14netgameplay.h"
#include "game/r14net/r14netgame/r14netgameevents.h"
#include "game/r14net/r14netgame/r14netprofileevents.h"
#include "game/r14net/r14netgame/r14netuserevents.h"
#include "engine/libs/broadcast/tcpbroadcasterevents.h"
#include "engine/libs/game/clevelloadset.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14net/r14netgame/cr14netclientlobby.h"
#include "game/r14net/r14netgame/cr14netdedicatedlobby.h"
#include "game/r14net/r14netgame/r14mpsettings.h"
#include "game/r14/r14utils/cr14utils.h"
#include "game/r14net/r14netgame/cr14netlobby.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/game/cgamespaceselect.h"
#include "engine/libs/gs/cgtexture.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/io/cfilesp.h"
#include "engine/libs/netservice/cnsprovider.h"
#include "engine/libs/netservice/nslobbyevents.h"
#include "engine/libs/events/ceventdb_impl.h"
#include "game/r14net/r14netcomponents/cr14netpunchcs.h"
#include "engine/libs/containers/ctemptable.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/vr/cvr.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "game/r14/r14components/cr14bodycs.h"
#include "game/r14net/r14netcomponents/cr14netspectatorcameracs.h"
#include <limits>
#include "engine/libs/network/curicontainer.h"
#include "engine/libs/os/csysfile.h"
#include "engine/libs/os/csysinfo.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/essentials/cmemorycontext.h"
#include "engine/libs/os/csysinfo.h"

#include "engine/libs/json/cjsontraversal.h"
#include "engine/libs/netservice/nsuserevents.h"
#include "engine/libs/components/ccanvasuics.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14batterypackcs.h"
#include "game/r14/r14components/cr14frisbeecs.h"
#include "game/r14/r14components/cr14flagbasecs.h"
#include "engine/libs/essentials/csymbol.h"
#define localconfig localcfg
namespace NRadEngine { extern const unsigned __int64 kVoipEnabled; }
namespace NRadEngine { extern const unsigned __int64 kEnableMailboxCycling; }
namespace NRadEngine { extern const unsigned __int64 kMaxBoxCycleSize; }
namespace NRadEngine { extern const unsigned __int64 kEnableTimeSyncDebug; }
namespace NRadEngine { extern const unsigned __int64 kTimeSyncDebugInterval; }
namespace NRadEngine { extern const unsigned __int64 kUseSimTimeForNetTime; }
namespace NRadEngine { namespace NRadGame { namespace R14MP { void ShutdownSettings(); }}}
namespace NRadEngine { extern const unsigned __int64 kNetGameMaxDeferredMethodCalls; extern const unsigned __int64 kNetGameMaxDeferredMethodQueueSize; extern const unsigned __int64 kEnableFrisbeeMenuOnStartup; }
namespace NRadEngine { namespace NRadGame { namespace R14MP { int InitializeSettings(unsigned int); }}}
namespace NRadEngine { extern const unsigned __int64 kEnableNetLogging; }
namespace NRadEngine { namespace NRadGame { namespace R14MP { void ApplySettings(const SR14MPSettings &, CSymbol64); }}}

namespace NRadEngine { extern const char *const kNSLoginUri; extern const char *const kNSMatchmakerUri; extern const unsigned short kNSMatchmakerTcpPort; extern const unsigned short kNSLoginTcpPort; extern const unsigned short kNSLoginWsPort; }
namespace NRadEngine { namespace NRadGame { namespace NR14Net { extern const unsigned __int64 kClientVersion; }}}
namespace NRadEngine { namespace NRadGame { namespace R14MP { SR14MPSettings &Settings(); CSymbol64 ActiveSettingCategory(); }}}
namespace NRadEngine { extern const unsigned __int64 kNetGameAutoAssignNoVRToSpectator; }
namespace NRadEngine { namespace NRadGame {
static const CImVector kFadedGray(96, 96, 96, 143);
static const CImVector kForestGreenCol(34, 139, 34, 255);
}}
namespace NRadEngine { namespace NRadGame { static float kRefreshTime = 15.0f; }}

inline __int64 NRadEngine::NRadGame::SR14NetCompareTextureNames::Compare(const CGTexture *a, const CGTexture *b) { return CSymbol64::Compare(a->AssetID(), b->AssetID()); }
inline __int64 NRadEngine::NRadGame::SR14NetCompareTextureNames::Compare(const CGTexture *a, CSymbol64 b) { return CSymbol64::Compare(a->AssetID(), b); }

namespace NRadEngine { namespace NRadGame {
SR14NetProgression::SR14NetProgression() : maxlevel(0) {}
}}

namespace NRadEngine { namespace NRadGame {
int SR14NetProgression::Load() {
    CJson json;
    {
        CSuppressErrorBreakSelect _(1);
        OutputError(CJson::LoadFromSourceDb(json, "game/json/r14/multiplayer/player_rewards.json"), NWriteLog::eError);
    }
    CJsonInspectorRead read(json, 0, CMemoryContext::System());
    RAD_RETURN_ON_ERROR(Inspect(read));
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
SR14NetScreenStats::SR14NetScreenStats() : gamemode(kEmptySymbol), stats() {}
}}

namespace NRadEngine { namespace NRadGame {
SR14NetScreenStatsConfig::SR14NetScreenStatsConfig() : screens() {}
}}

namespace NRadEngine { namespace NRadGame {
int SR14NetScreenStatsConfig::Load() {
    CJson json;
    {
        CSuppressErrorBreakSelect _(1);
        OutputError(CJson::LoadFromSourceDb(json, "game/json/r14/multiplayer/screen_stats.json"), NWriteLog::eError);
    }
    CJsonInspectorRead read(json, 0, CMemoryContext::System());
    RAD_RETURN_ON_ERROR(Inspect(read));
    return 0;
}
}}
#include "engine/libs/broadcast/cbroadcaster.h"
#include "game/r14net/r14netgame/cr14netgame.h"

namespace NRadEngine { namespace NRadGame {
void SR14NetPlayerData::Reset() {
    profile.Reset();
    delta.Reset();
    prevprofilestats.Reset();
    unlocks.unlocks.RemoveAll();
    entrantdataprocessed = 0;
    for (unsigned __int64 i = 0; i < loadout.instances.Used(); ++i)
        loadout.instances[i].items.RemoveAll();
}
}}
namespace NRadEngine { namespace NRadGame {
inline void SR14NetPlayerData::AccumulateDeltas() { profile.profstats.Accumulate(delta.profstats); profile.matchstats.Accumulate(delta.matchstats); }
}}
namespace NRadEngine { namespace NRadGame {
void SR14NetPlayerData::To(CJson &json) {
    profile.profstats.To(json, "profile_stats");
    profile.matchstats.To(json, "match_stats");
    unlocks.To(json, "unlocks");
    loadout.To(json, "loadout");
}
}}

namespace NRadEngine { namespace NRadGame {
void SR14NetPlayerData::From(const CJson &json) {
    profile.profstats.From(json, "profile_stats");
    profile.matchstats.From(json, "match_stats");
    unlocks.From(json, "unlocks");
    loadout.From(json, "loadout");
}
}}

namespace NRadEngine { namespace NRadGame {
static const char *GameStatus(CSymbol64 gamestate, const char *defval) {
    if (gamestate == RAD_SYM("pre_match_enter"))
        return "pre_match";
    if (gamestate == RAD_SYM("pre_match_wait_for_ready_enter"))
        return "pre_match";
    if (gamestate == RAD_SYM("pre_match_wait_for_ready_update"))
        return "pre_match";
    if (gamestate == RAD_SYM("round_start"))
        return "round_start";
    if (gamestate == RAD_SYM("pre_launch_enter"))
        return "round_start";
    if (gamestate == RAD_SYM("pre_launch_update"))
        return "round_start";
    if (gamestate == RAD_SYM("main_loop_enter"))
        return "playing";
    if (gamestate == RAD_SYM("main_loop_update"))
        return "playing";
    if (gamestate == RAD_SYM("point_score_enter"))
        return "score";
    if (gamestate == RAD_SYM("point_score_update"))
        return "score";
    if (gamestate == RAD_SYM("round_over_enter"))
        return "round_over";
    if (gamestate == RAD_SYM("round_over_update"))
        return "round_over";
    if (gamestate == RAD_SYM("team_room_wait_enter"))
        return "round_start";
    if (gamestate == RAD_SYM("team_room_wait_update"))
        return "round_start";
    if (gamestate == RAD_SYM("post_match_celebration_enter"))
        return "post_match";
    if (gamestate == RAD_SYM("post_match_celebration_update"))
        return "post_match";
    if (gamestate == RAD_SYM("post_match_celebration_personal_stats_enter"))
        return "post_match";
    if (gamestate == RAD_SYM("post_match_celebration_personal_stats_update"))
        return "post_match";
    if (gamestate == RAD_SYM("waiting_to_return_to_lobby"))
        return "post_match";
    if (gamestate == RAD_SYM("pre_sudden_death_enter"))
        return "pre_sudden_death";
    if (gamestate == RAD_SYM("pre_sudden_death_update"))
        return "pre_sudden_death";
    if (gamestate == RAD_SYM("sudden_death_new_round_enter"))
        return "sudden_death";
    if (gamestate == RAD_SYM("sudden_death_new_round_update"))
        return "sudden_death";
    if (gamestate == RAD_SYM("post_sudden_death_enter"))
        return "post_sudden_death";
    if (gamestate == RAD_SYM("post_sudden_death_update"))
        return "post_sudden_death";
    return defval;
}
static CFixedStringT<9> TimeString(float seconds) {
    if (seconds < 0.0f)
        seconds = 0.0f;
    const unsigned int minutes = (unsigned int)(seconds / 60.0f);
    seconds -= minutes * 60.0f;
    const float tenths = (seconds - CMath::Trunc(seconds)) * 10.0f;
    const float hundredths = (tenths - CMath::Trunc(tenths)) * 10.0f;
    CFixedStringT<9> str;
    str.SPrintF("%02u:%02u.%1u%1u", minutes, (unsigned int)seconds, (unsigned int)tenths, (unsigned int)hundredths);
    return str;
}
CSymbol64 CR14NetGame::MatchGameType() const { return netlobby ? netlobby->GameType() : kEmptySymbol; }
unsigned int CR14NetGame::MatchIsPrivate() const { return netlobby ? netlobby->Private() : 0; }
}}

namespace NRadEngine { namespace NRadGame {
SPeer CR14NetGame::Peer(unsigned short useridx) const { RAD_ASSERT(IsServer()); return netlobby->NSLobby().EntrantPeer(EntrantSlot(useridx)); }
void CR14NetGame::ProcessUI() {}
}}

namespace NRadEngine { namespace NRadGame {
int CR14NetGame::LoadLocalConfig() {
    CGlobal<CFileTypes> filetypes(nullptr);
    if (!usercfgpath) {
        const char *localdir = filetypes->GetLocalDirectory();
        fspec = CFileSp(MakeTStrPrintF<512>("%s|%s", localdir, "config.json").Ascii());
    } else {
        const char *rootdir = filetypes->GetRootDirectory();
        fspec = CFileSp(MakeTStrPrintF<512>("%s|%s|%s", rootdir, usercfgpath, "config.json").Ascii());
    }
    if (!CSysFile::FileExists(fspec.Path(), 0))
        return 0;
    RAD_RETURN_ON_ERROR(localconfig.DecodeFrom(fspec, 1));
    localconfig.EnableCache();
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::UserSwap(unsigned short aidx, unsigned short bidx) {
    if (aidx == bidx)
        return;
    swap(useridtoindex[users[aidx].userslot].slotidx, useridtoindex[users[bidx].userslot].slotidx);
    swap(users[aidx], users[bidx]);
    swap(userinfo[aidx], userinfo[bidx]);
    swap(playerinfo[aidx], playerinfo[bidx]);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::UserDisconnect(unsigned short useridx) {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: User '%s' disconnected.", UserName(useridx));
        } while (0);
    WriteUserInfo(useridx);
    if (IsRemoteUser(useridx))
        SaveConductSettingsLocally();
    const SR14NetUserId userid = UserId(useridx);
    StopEmote(userid);
    VoipMuteUser(userid, 0);
    const unsigned __int64 eslot = EntrantSlot(useridx);
    playerdata[eslot].Reset();
    const unsigned short slotidx = UserSlot(useridx);
    CR14NetTouchInteractCS::Disconnect(globalgs, SR14NetUserId(slotidx, useridtoindex[slotidx].genidx));
    if (IsServer())
        CR14NetPunchCS::Disconnect(*GetMT(), SR14NetUserId(slotidx, useridtoindex[slotidx].genidx));
    const SActorGUID actor = UserActor(useridx);
    CncaGameSpace *gs = game.GameSpace(actor.gamespace);
    if (IsRemoteUser(useridx)) {
        gs->FindComponentSystem<CR14RemotePlayerCS>()->Disconnect(actor.actor);
    } else {
        globalgs->FindComponentSystem<CR14PlayerBroadcasterCS>()->Disconnect(actor.actor);
        localconnstats.packetlossratio = 0.0f;
        localconnstats.predictionoffset = 0;
        localconnstats.servertime = 0;
        localconnstats.pendingserverdelta = 0;
        localconnstats.pinghistory.Reset();
        if (!IsDedicated()) {
            replframenum = (unsigned int)-1;
            replicatedvars->Reset();
            if (kEnableNetLogging)
                do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Reseting replicated vars"); } while (0);
        }
    }
    SR14ClientPlayerConnStats &clientstats = clientplayerconnstats[eslot];
    clientstats.peertime = 0;
    clientstats.pendingpeerdelta = 0;
    clientstats.pstats.est = 0.0f;
    clientstats.lasttimerecvd = 0;
    SR14ServerPlayerConnStats &serverstats = serverplayerconnstats[eslot];
    serverstats.pinghistory.Reset();
    serverstats.clienttime = 0;
    if (actor.actor.poolidx != 0xffff) {
        UserParticipate(useridx);
        gs->FreePooledActor(actor.actor);
    }
    const unsigned short teamid = TeamId(useridx);
    if (teamid < 3) {
        if (IsServer())
            freeteamslots[teamid].Enqueue(TeamSlot(useridx));
        --nteammembers[teamid];
    }
    useridtoindex[slotidx].genidx = 0xffff;
    if (useridx < nlocalusers)
        --nlocalusers;
    --nusers;
    UserSwap(useridx, nusers);
    if (NR14Logger::LoggingLevel() >= eVerboseInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tNumber of team members [%hu, %hu, %hu]", nteammembers[0], nteammembers[1], nteammembers[2]);
        } while (0);
    if (NR14Logger::LoggingLevel() >= eVerboseInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tNumber of users '%hu'", nusers);
        } while (0);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::UserApplyTeamSettings(unsigned short useridx) {
    const SR14NetUser &user = users[useridx];
    const unsigned short teamid = user.teamid;
    const unsigned short teamslot = user.teamslot;
    CLocalComponentHandle<CPhysicsCS> hph(globalgs->GetMT(), UserActor(useridx).actor, kEmptySymbol);
    if (hph.Valid()) {
        CPhBody *b = hph.compsys->PrimaryBody_(hph.Component()).ResolveBody();
        if (b) {
            if (teamid == 0) {
                b->BodyType().Clear(0x800);
                b->BodyType().Set(0x1000);
            } else if (teamid == 1) {
                b->BodyType().Clear(0x1000);
                b->BodyType().Set(0x800);
            } else {
                b->BodyType().Clear(0x1800);
            }
        }
    }
    if (user.isready) {
        if (teamid < 2)
            UserParticipate(useridx);
        else
            UserSpectate(useridx);
    }
    if (!IsBot(useridx) && !IsDedicated())
        ApplyCurrentLoadout(useridx);
    if (NR14Logger::LoggingLevel() >= eVerboseInfo) do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: New user settings for '%s' after team [%hu] settings applied", UserName(useridx), teamid); } while (0);
    if (NR14Logger::LoggingLevel() >= eVerboseInfo) do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tTeam (%hu) new team count (%hu)", teamid, nteammembers[teamid]); } while (0);
    WriteUserInfo(useridx);
    if (IsLocalUser(useridx) && gameplay)
        gameplay->SetSpawnPoint(teamid, teamslot);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::UserSpectate(unsigned short useridx) {
    if (IsGhost(useridx))
        return;
    if (NR14Logger::LoggingLevel() >= eInfo) do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: User '%s' spectating", UserName(useridx)); } while (0);
    CR14NetTouchInteractCS::StripOwnershipGlobal(globalgs, UserId(useridx), 0);
    const SActorGUID actor = UserActor(useridx);
    CncaGameSpace *gs = game.GameSpace(actor.gamespace);
    if (IsLocalUser(useridx) && !IsBot(useridx)) {
        if (!InVR()) {
            gs->DisableActor(actor.actor);
            CR14NetSpectatorCameraCS::EnableSystem(gs->GetMT());
        } else {
            CLocalComponentHandle<CPhysicsCS> hphysics(gs->GetMT(), actor.actor, kEmptySymbol);
            if (hphysics.Valid())
                hphysics.compsys->SetPriority(hphysics.Component(), -1.0f);
            CLocalComponentHandle<CR14NetPunchCS> hnetpunch(gs->GetMT(), actor.actor, kEmptySymbol);
            if (hnetpunch.Valid())
                hnetpunch.compsys->DisableComponent(hnetpunch.Component(), eEnableComponent);
            CLocalComponentHandle<CR14PlayerBroadcasterCS> hnetbcast(gs->GetMT(), actor.actor, kEmptySymbol);
            if (hnetbcast.Valid())
                hnetbcast.compsys->DisableComponent(hnetbcast.Component(), eEnableComponent);
            CR14NetSpectatorCameraCS::SetSpectatorInVR(gs->GetMT(), 1);
        }
    } else {
        gs->DisableActor(actor.actor);
    }
    users[useridx].isghost = 1;
    WriteUserInfo(useridx);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::UserParticipate(unsigned short useridx) {
    if (!IsGhost(useridx))
        return;
    if (NR14Logger::LoggingLevel() >= eInfo) do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: User '%s' participating", UserName(useridx)); } while (0);
    const SActorGUID actor = UserActor(useridx);
    if (IsLocalUser(useridx) && !IsBot(useridx)) {
        CncaGameSpace *gs = game.GameSpace(actor.gamespace);
        if (!InVR()) {
            CR14NetSpectatorCameraCS::DisableSystem(gs->GetMT());
            gs->EnableActor(actor.actor);
        } else {
            CLocalComponentHandle<CPhysicsCS> hphysics(gs->GetMT(), actor.actor, kEmptySymbol);
            if (hphysics.Valid())
                hphysics.compsys->SetPriority(hphysics.Component(), 5.0f);
            CLocalComponentHandle<CR14NetPunchCS> hnetpunch(gs->GetMT(), actor.actor, kEmptySymbol);
            if (hnetpunch.Valid())
                hnetpunch.compsys->EnableComponent(hnetpunch.Component(), eEnableComponent);
            CLocalComponentHandle<CR14PlayerBroadcasterCS> hnetbcast(gs->GetMT(), actor.actor, kEmptySymbol);
            if (hnetbcast.Valid())
                hnetbcast.compsys->EnableComponent(hnetbcast.Component(), eEnableComponent);
            CR14NetSpectatorCameraCS::SetSpectatorInVR(gs->GetMT(), 0);
        }
    } else {
        globalgs->EnableActor(actor.actor);
    }
    users[useridx].isghost = 0;
    WriteUserInfo(useridx);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::AddLocalUser(unsigned __int64 slot) {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: Adding local user from entrant slot '%llu'", slot);
        } while (0);
    UserSwap(0, useridtoindex[slot].slotidx);
    CMemory::Construct<SR14NetUser>(&users[0]);
    users[0].actor.actor = hplayernav.Actor();
    users[0].actor.gamespace = globalgs->LevelName();
    users[0].entrantslot = slot;
    nlocalusers = 1;
    nusers = 1;
    playerdata[slot].delta.Reset();
    SetupLocalUserProfile(slot);
    if (IsServer())
        currentloadouts[slot] = playerdata[slot].loadout;
    const unsigned int channelmask = kVoipEnabled ? 0xffffffff : 0;
    SetVoipChannelMask(channelmask);
    LoadConductSettingsLocally();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::AddRemoteUser(unsigned __int64 slot) {
    UserSwap(nusers, useridtoindex[slot].slotidx);
    if (clientplayerconnstats[slot].peertime || serverplayerconnstats[slot].clienttime) {
        if (NR14Logger::LoggingLevel() >= eErrors)
            do {
                NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: Slot %llu peer time is incorrectly initialized", slot);
            } while (0);
    }
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: Adding remote user from entrant slot '%llu' with user idx '%hu'", slot, nusers);
        } while (0);
    SR14NetUser *user = CMemory::Construct<SR14NetUser>(&users[nusers]);
    user->actor.actor = globalgs->AllocatePooledActor(RAD_SYM("RemotePlayer")).actor;
    user->actor.gamespace = globalgs->LevelName();
    user->entrantslot = slot;
    ++nusers;
    if (IsDedicated())
        return;
    SR14NetPlayerData &data = playerdata[slot];
    data.delta.Reset();
    data.From(netlobby->NSLobby().EntrantData(slot));
    data.entrantdataprocessed = data.loadout.instances.Used() > 0;
    LoadConductSettingsLocally();
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::RemoveAllUsers() {
    RAD_ASSERT(CMemory::Compare(zero, nteammembers, sizeof(nteammembers)) == 0);
    while (nusers > 0)
        UserDisconnect(nusers - 1);
    CMemory::Fill(nteammembers, 0, sizeof(nteammembers));
    UnregisterUserCallbacks();
    UnregisterServiceCallbacks();
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::KickPlayer(SPeer peer) {
    if (broadcaster->Connected(peer))
        broadcaster->Disconnect(peer);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::SyncLobbyMemberData(unsigned __int64 slot) {
    if (!nsuser || !netlobby)
        return;
    netlobby->NSLobby().SetEntrantData(slot, nsuser->ReadOnlyData(), "profile_stats");
    netlobby->NSLobby().SetEntrantData(slot, nsuser->ReadOnlyData(), "match_stats");
    netlobby->NSLobby().SetEntrantData(slot, nsuser->ReadOnlyData(), "unlocks");
    netlobby->NSLobby().SetEntrantData(slot, nsuser->ReadOnlyData(), "loadout");
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::SyncPartyMemberData() {
    if (!nsuser || !social)
        return;
    CJson *data = social->MemberDataWritable(nsuser->LocalID());
    if (data) {
        CJsonTraversal traversal;
        traversal.Traverse(*data, nsuser->ReadOnlyData(), "profile_stats");
        if (state == eInGame) {
            if (MatchType() == RAD_SYM("social"))
                data->SetString("status", "In Lobby");
            else
                data->SetString("status", "In Arena");
        } else {
            data->SetString("status", "Connecting");
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::InPartyLobby() const {
    if (social && !social->IsHost() && social->LobbyId() != netlobby->NSLobby().LobbyId())
        return 0;
    return 1;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::PartyInLobby() const {
    const SUuid lobbyid = PartyIsHost() ? netlobby->NSLobby().LobbyId() : social->LobbyId();
    return lobbyid != SUuid::kInvalid;
}
}}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::SafeToReturnToSocial() const {
    if (flags.False(0x20000) || flags.True(0x10000))
        return 0;
    switch (state) {
    case eLobby:
        return netlobby->Status() == 0;
    case eInGame:
        return netlobby->Status() == 0xa || (netlobby->Status() > 0xc && netlobby->Status() <= CR14NetLobby::eLastNonFatalError);
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::SafeToFollowParty() const {
    if (flags.True(0x10000))
        return 0;
    switch (state) {
    case eLobby:
        return netlobby->Status() == 0;
    case eInGame:
        if (netlobby->GameType() == RAD_SYM("echo_arena") && flags.False(0x20000))
            return 0;
        return netlobby->Status() == 0xa || (netlobby->Status() > 0xc && netlobby->Status() <= CR14NetLobby::eLastNonFatalError);
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::FollowParty() {
    if (!social)
        return;
    if (flags.True(0x20000) && state == eInGame && netlobby->GameType() == RAD_SYM("social"))
        flags.Clear(0x20000);
    if (PartyIsHost()) {
        socialfailedsessionid = SUuid::kInvalid;
        if (SafeToReturnToSocial())
            ScheduleReturnToLobby();
    } else if (InPartyLobby()) {
        socialfailedsessionid = SUuid::kInvalid;
    } else if (social->LobbyId() == SUuid::kInvalid || social->LobbyId() != socialfailedsessionid) {
        socialfailedsessionid = SUuid::kInvalid;
        if (SafeToFollowParty())
            ScheduleJoinPartyLobby();
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::AddCustomizeTexture(CSymbol64 texture) {
    for (unsigned __int64 i = 0; i < customizetextures.Used(); ++i) {
        if (customizetextures[i]->AssetID() == texture)
            return;
    }
    CGTexture *tex = RAD_NEW_IN_(CMemoryContext::System(), CGTexture);
    if (OutputError(tex->LoadAndInit(texture, 0), NWriteLog::eError))
        return;
    customizetextures.Grow(tex);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::LoadCustomizeTextures() {
    if (IsDedicated())
        return;
    if (!customizetextures.Allocated()) {
        unsigned __int64 texcount = 0;
        for (unsigned __int64 i = 0; i < unlocks.items.Used(); ++i) {
            const SR14NetUnlockContent &content = unlocks.items[i].content;
            if (content.texture != kEmptySymbol)
                ++texcount;
            texcount += content.textures.Used();
        }
        customizetextures.Setup(CMemParmsT<unsigned __int64>(texcount, 0, &CMemoryContext::System()), 0);
    }
    CGameSpaceSelect sel(globalgs);
    for (unsigned __int64 i = 0; i < unlocks.items.Used(); ++i) {
        const SR14NetUnlockContent &content = unlocks.items[i].content;
        if (content.texture != kEmptySymbol)
            AddCustomizeTexture(content.texture);
        for (unsigned __int64 j = 0; j < content.textures.Used(); ++j) {
            if (content.textures[j] != kEmptySymbol)
                AddCustomizeTexture(content.textures[j]);
        }
    }
    customizetextures.Sort<SR14NetCompareTextureNames>();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::UnloadCustomizeTextures() {
    if (IsDedicated())
        return;
    for (unsigned __int64 i = 0; i < customizetextures.Used(); ++i) {
        OutputError(customizetextures[i]->UnloadAndShutdown(), NWriteLog::eError);
        RAD_DELETE(customizetextures[i]);
    }
    customizetextures.RemoveAll();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::AddSwatchTexture(CSymbol64 texture) {
    for (unsigned __int64 i = 0; i < uiswatchtextures.Used(); ++i) {
        if (uiswatchtextures[i]->AssetID() == texture)
            return;
    }
    CGTexture *tex = RAD_NEW_IN_(CMemoryContext::System(), CGTexture);
    if (OutputError(tex->LoadAndInit(texture, 0), NWriteLog::eError))
        return;
    uiswatchtextures.Grow(tex);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::LoadSwatchTextures() {
    if (IsDedicated())
        return;
    if (!uiswatchtextures.Allocated()) {
        unsigned __int64 texcount = 0;
        for (unsigned __int64 i = 0; i < uiswatches.categories.Used(); ++i)
            texcount += uiswatches.categories[i].swatches.Used();
        uiswatchtextures.Setup(CMemParmsT<unsigned __int64>(texcount, 0, &CMemoryContext::System()), 0);
    }
    CGameSpaceSelect sel(globalgs);
    for (unsigned __int64 i = 0; i < uiswatches.categories.Used(); ++i) {
        const SR14NetUISwatchCategory &category = uiswatches.categories[i];
        for (unsigned __int64 j = 0; j < category.swatches.Used(); ++j)
            AddSwatchTexture(category.swatches[j].texture);
    }
    uiswatchtextures.Sort<SR14NetCompareTextureNames>();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::UnloadSwatchTextures() {
    if (IsDedicated())
        return;
    for (unsigned __int64 i = 0; i < uiswatchtextures.Used(); ++i) {
        OutputError(uiswatchtextures[i]->UnloadAndShutdown(), NWriteLog::eError);
        RAD_DELETE(uiswatchtextures[i]);
    }
    uiswatchtextures.RemoveAll();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::EquipItemForPlayer(unsigned __int64 slot, CSymbol64 instanceid, CSymbol64 itemslot, CSymbol64 item) {
    SR14NetLoadout &loadout = playerdata[slot].loadout;
    unsigned __int64 instidx = (unsigned __int64)-1;
    for (unsigned __int64 i = 0; i < loadout.instances.Used(); ++i) {
        if (loadout.instances[i].name == instanceid) {
            instidx = i;
            break;
        }
    }
    if (instidx == (unsigned __int64)-1) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Unknown loadout instance name %s", instanceid.String()); } while (0);
        return;
    }
    SR14NetLoadoutInstance &inst = loadout.instances[instidx];
    unsigned __int64 idx = (unsigned __int64)-1;
    if (inst.items.BinarySearch<SR14NetLoadoutItem>(itemslot, idx))
        inst.items[idx].item = item;
    else
        inst.items.Insert(idx, SR14NetLoadoutItem(itemslot, item));
    const unsigned short useridx = UserIndex(slot);
    if (useridx == 0xffff) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Entrant slot %llu does not map to any known user for EquipItemForPlayer", slot); } while (0);
        return;
    }
    if (instanceid == CurrentLoadout(useridx) || instanceid == kGeneralLoadout)
        ApplyItem(item, itemslot, UserActor(useridx).actor, 1);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ApplyLoadoutItems(unsigned short useridx, CSymbol64 loadoutinstance, SActor otheractor) {
    const SR14NetLoadout &loadout = playerdata[EntrantSlot(useridx)].loadout;
    unsigned __int64 idx = (unsigned __int64)-1;
    for (unsigned __int64 i = 0; i < loadout.instances.Used(); ++i) {
        if (loadout.instances[i].name == loadoutinstance) {
            idx = i;
            break;
        }
    }
    if (idx == (unsigned __int64)-1) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Unknown loadout instance name %s", loadoutinstance.String()); } while (0);
        return;
    }
    const CTableXT<SR14NetLoadoutItem> &items = loadout.instances[idx].items;
    const unsigned int player = !otheractor.Valid();
    const SActor actor = player ? UserActor(useridx).actor : otheractor;
    for (unsigned __int64 i = 0; i < items.Used(); ++i)
        ApplyItem(items[i].item, items[i].itemslot, actor, player);
    SetLoadoutNumber(useridx, loadout.number, otheractor);
}
}}

namespace NRadEngine { namespace NRadGame {
CSymbol64 CR14NetGame::CurrentLoadout(unsigned short useridx) const {
    const unsigned int novr = game.NoVR();
    const CSymbol64 gametype = netlobby->GameType();
    const SR14NetUser &user = users[useridx];
    if (gametype == RAD_SYM("social") || (user.iscaptain && !novr))
        return RAD_SYM("social");
    else if (user.teamid == 0)
        return RAD_SYM("blue");
    else if (user.teamid == 1)
        return RAD_SYM("orange");
    return RAD_SYM("social");
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ApplyCurrentLoadout(unsigned short useridx) {
	ApplyLoadoutItems(useridx, CurrentLoadout(useridx), SActor());
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ExtractLoadout(unsigned __int64 slot, unsigned __int64 loadoutcount, const void *buf, unsigned short number) {
    SR14NetLoadout &loadout = playerdata[slot].loadout;
    loadout.number = number;
    unsigned __int64 itemoffset = 0;
    const unsigned __int64 *itemcounts = static_cast<const unsigned __int64 *>(buf);
    const CSymbol64 *items = static_cast<const CSymbol64 *>(buf) + loadoutcount;
    for (unsigned __int64 i = 0; i < loadoutcount; ++i) {
        SR14NetLoadoutInstance &instance = loadout.instances[i];
        instance.items.RemoveAll();
        for (unsigned __int64 j = 0; j < itemcounts[i]; ++j) {
            const CSymbol64 itemslot = items[itemoffset++];
            const CSymbol64 item = items[itemoffset++];
            instance.items.Grow(SR14NetLoadoutItem(itemslot, item));
        }
        instance.items.Sort();
    }
    const unsigned short useridx = UserIndex(slot);
    if (useridx == 0xffff)
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Entrant slot %llu does not map to any known user", slot); } while (0);
    else
        ApplyCurrentLoadout(useridx);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ServerAssignTeam(unsigned short useridx, unsigned short teamid) {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: Server Assigning Team for '%s'", UserName(useridx));
        } while (0);
    SR14NetUser &user = users[useridx];
    const unsigned int hasteam = user.teamid < 3;
    if (hasteam && user.teamid == teamid)
        return;
    if (teamid != 2) {
        const unsigned __int64 maxteammembers = CMath::Min<unsigned __int64>(5, netlobby->NSLobby().EntrantMax() / 2);
        if (teamid == 3) {
            teamid = nteammembers[0] > nteammembers[1];
            if (NR14Logger::LoggingLevel() >= eVerboseInfo)
                do {
                    NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tServerAssignTeam:  Server picking team %hu (prev blue team count = %hu, prev orange team count = %hu)", teamid, nteammembers[0], nteammembers[1]);
                } while (0);
            if (nteammembers[teamid] >= maxteammembers) {
                if (hasteam)
                    return;
                teamid = 2;
                if (NR14Logger::LoggingLevel() >= eVerboseInfo)
                    do {
                        NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tServerAssignTeam: Too many team members on %hu team assigning to spectator", teamid);
                    } while (0);
            }
        } else if (nteammembers[teamid] >= maxteammembers) {
            if (hasteam)
                return;
            if (NR14Logger::LoggingLevel() >= eVerboseInfo)
                do {
                    NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tServerAssignTeam: Assigned by matchmaker to team %hu", teamid);
                } while (0);
            if (NR14Logger::LoggingLevel() >= eVerboseInfo)
                do {
                    NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tServerAssignTeam: Too many team members on %hu team assigning to other team", teamid);
                } while (0);
            teamid = 1 - teamid;
            if (nteammembers[teamid] >= maxteammembers) {
                if (NR14Logger::LoggingLevel() >= eVerboseInfo)
                    do {
                        NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tServerAssignTeam: Too many team members on %hu team assigning to spectator", teamid);
                    } while (0);
                teamid = 2;
            }
        }
    }
    if (user.teamid == teamid) {
        if (NR14Logger::LoggingLevel() >= eVerboseInfo)
            do {
                NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tServerAssignTeam: attempting to assign to same team - early out");
            } while (0);
        return;
    }
    if (user.teamid < 3) {
        freeteamslots[user.teamid].Enqueue(user.teamslot);
        --nteammembers[user.teamid];
        if (NR14Logger::LoggingLevel() >= eVerboseInfo)
            do {
                NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tServerAssignTeam: user changed team so freeing its teamslot(%hu) for teamid(%hu)", user.teamslot, user.teamid);
            } while (0);
    }
    if (freeteamslots[teamid].Used() > 0) {
        user.teamslot = freeteamslots[teamid].GetFirst();
        freeteamslots[teamid].Dequeue();
        if (NR14Logger::LoggingLevel() >= eVerboseInfo)
            do {
                NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tServerAssignTeam: Dequeing teamslot (%hu) for teamid(%hu)", user.teamslot, teamid);
            } while (0);
    } else {
        user.teamslot = nteammembers[teamid];
        if (NR14Logger::LoggingLevel() >= eVerboseInfo)
            do {
                NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tServerAssignTeam: Grabbing last teamslot (%hu) for teamid(%hu)", user.teamslot, teamid);
            } while (0);
    }
    ++nteammembers[teamid];
    user.teamid = teamid;
    netlobby->NSLobby().SetOwnerInt(MakeTStrPrintF<512>("user[%llu]|team", user.entrantslot).Ascii(), teamid);
    netlobby->NSLobby().SetOwnerInt(MakeTStrPrintF<512>("user[%llu]|teamslot", user.entrantslot).Ascii(), user.teamslot);
    if (!IsDedicated())
        UserApplyTeamSettings(useridx);
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14NetGame::UpdateEmotes(float dt) {
    for (unsigned __int64 i = 0; i <= 15; ++i) {
        SR14NetPlayerEmote &emote = i == 15 ? dummyemote : playeremotes[i];
        if (emote.unlockidx == (unsigned __int64)-1)
            continue;
        if (!emote.canvas.Valid()) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Invalid canvas component for '%s'", i == 15 ? "Dummy" : netlobby->NSLobby().EntrantDisplayName(i, 1)); } while (0);
            emote.unlockidx = (unsigned __int64)-1;
            continue;
        }
        const SR14NetUnlockContent &content = unlocks.items[emote.unlockidx].content;
        const unsigned int numframes = (unsigned int)content.textures.Used();
        emote.curtime += dt;
        const unsigned int frameindex = (unsigned int)(emote.curtime * content.fps) % numframes;
        if (frameindex == emote.curframe)
            continue;
        if (frameindex < emote.curframe)
            ++emote.loopcount;
        if (emote.loopcount == content.loopcount) {
            if (NR14Logger::LoggingLevel() >= eInfo) do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: User '%s' has finished playing emote", netlobby->NSLobby().EntrantDisplayName(i, 1)); } while (0);
            emote.canvas.compsys->SetOverrideTexture(emote.canvas.Component(), content.overridetarget, 0);
            emote.unlockidx = (unsigned __int64)-1;
            continue;
        }
        emote.curframe = frameindex;
        const CSymbol64 texturename = content.textures[frameindex];
        const unsigned __int64 idx = customizetextures.BinarySearch<SR14NetCompareTextureNames>(texturename);
        const CGTexture *tex = customizetextures[idx];
        emote.canvas.compsys->SetOverrideTexture(emote.canvas.Component(), content.overridetarget, tex);
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::SwitchTo(EState newstate) {
    if (state == newstate)
        return;
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: NetGame switching state (from %lld, to %lld)", static_cast<__int64>(state), static_cast<__int64>(newstate));
        } while (0);
    switch (state) {
    case eLoadingGlobal:
        RegisterLobbyCallbacks();
        break;
    case eInGame:
        if (NR14Logger::LoggingLevel() >= eInfo)
            do {
                NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: Leaving game state");
            } while (0);
        UnregisterGameCallbacks();
        UnregisterGameEvents();
        if (!IsDedicated()) {
            UnbindInputs();
            if (hplayernav.Valid())
                globalgs->DisableActor(hplayernav.Actor());
        }
        break;
    }
    state = newstate;
    switch (state) {
    case eNoNetwork:
        uierrmsg = "No network connection detected";
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "%s", uierrmsg.Ascii()); } while (0);
        break;
    case ePortError:
        uierrmsg.SPrintF("Port %lld is unavailable", localconfig.Int("client_port", 0, 0));
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "%s", uierrmsg.Ascii()); } while (0);
        break;
    case eServiceUnavailable:
        uierrmsg = "Service is unavailable";
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Service @ %s:%hu is unavailable", localconfig.TString("login_host", kNSLoginUri, 0), kNSLoginTcpPort); } while (0);
        break;
    case eMatchmakerUnavailable:
        uierrmsg = "Matchmaker is unavailable";
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Matchmaker @ %s:%hu is unavailable", localconfig.TString("matchmaker_host", kNSMatchmakerUri, 0),
                            kNSMatchmakerTcpPort); } while (0);
        break;
    case eLoginFailed:
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Login failed: %s", uierrmsg.Ascii()); } while (0);
        errstate = state;
        ScheduleQuitOnError();
        break;
    case eNeedsUpdate:
        uierrmsg.SPrintF("A new version of %s is available. Please update the app from the Oculus Store.", game.AppName());
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "%s", uierrmsg.Ascii()); } while (0);
        PartyLeave();
        break;
    case eLoggedOut:
        UnregisterLobbyCallbacks();
        break;
    case eLoadingLevel:
        RequestLeaderboards();
        break;
    case eLoadingGlobal:
        LoadGlobalGamespace();
    case eIdle:
        game.EndMultiplayerGameplay();
        break;
    case eLobby:
        if (!IsDedicated()) {
            if (IsServer() || DevFlow()) {
                OutputError(profileview.FromJson(nsuser->Data()), NWriteLog::eError);
                static_cast<CR14NetClientLobby *>(netlobby)->BeginMenu();
            } else {
                if (flags.False(0x10000)) {
                    flags.Set(0x10000);
                    SNSClientVersionRequest().Send(*tcpbroadcaster);
                }
                game.EnableTransitionMenu();
            }
        }
        break;
    case eInGame:
        if (NR14Logger::LoggingLevel() >= eInfo)
            do {
                NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: Entering game state");
            } while (0);
        game.BeginMultiplayerGameplay();
        game.RegisterExclusiveUpdate<CR14NetGame, &CR14NetGame::ExclusiveEnableGamespaces>(this);
        if (!CR14NetSpectatorCameraCS::SystemEnabled() && !IsDedicated() && hplayernav.Valid())
            globalgs->EnableActor(hplayernav.Actor());
        if (!IsDedicated()) {
            BindInputs();
            flags.Set(0x8000);
        }
        RegisterGameCallbacks();
        RegisterGameEvents();
        gamestatrefresh = 0;
        break;
    }
    SyncPartyMemberData();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::EstablishConnections() {
    if (!CSysNet::HasInternet()) {
        SwitchTo(eNoNetwork);
        return;
    }
    if (!broadcaster->Initialized()) {
        CJson json;
        if (OutputError(CJson::LoadFromSourceDb(json, IsServer() ? "game/json/r14/config/netconfig_server.json" : "game/json/r14/config/netconfig_client.json"), NWriteLog::eError)) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "broadcaster config decode failed"); } while (0);
            SwitchTo(ePortError);
            return;
        }
        if (localconfig.IsInt("client_port"))
            json.SetInt("broadcaster_init|port", localconfig.Int("client_port", 0, 0));
        if (localconfig.IsInt("port_retries"))
            json.SetInt("broadcaster_init|retries", localconfig.Int("port_retries", 0, 0));
        json.EnableCache();
        if (!broadcaster->Initialize(json, RAD_SYM("broadcaster_init"))) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "broadcaster initialization failed"); } while (0);
            SwitchTo(ePortError);
            return;
        }
    }
    if (!CNSProvider::LoginHasConnection()) {
        CUriContainer loginuri;
        if (OutputError(loginuri.Parse(localconfig.TString("login_host", kNSLoginUri, 0)), NWriteLog::eError)) {
            SwitchTo(eServiceUnavailable);
            return;
        }
        if (OutputError(CNSProvider::ConnectLogin(*broadcaster, *tcpbroadcaster, loginuri), NWriteLog::eError)) {
            SwitchTo(eServiceUnavailable);
            return;
        }
    }
    CNSLobby &nslobby = netlobby->NSLobby();
    if (!nslobby.MatchmakerHasConnection()) {
        CUriContainer matchmakeruri;
        if (OutputError(matchmakeruri.Parse(localconfig.TString("matchmaker_host", kNSMatchmakerUri, 0)), NWriteLog::eError)) {
            SwitchTo(eMatchmakerUnavailable);
            return;
        }
        if (OutputError(nslobby.ConnectMatchmaker(matchmakeruri), NWriteLog::eError)) {
            SwitchTo(eMatchmakerUnavailable);
            return;
        }
    }
    if (IsServer() && !nslobby.ServerSupportEnabled())
        OutputError(nslobby.LoadServerSupport("pnsradgameserver"), NWriteLog::eError);
    BeginLogin();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ServiceConnectionFailedCB(const STcpMsg<STcpConnectionFailedEvent> &msg) {
    if (!IsDedicated()) {
        if (msg->cid == RAD_SYM("login"))
            SwitchTo(eServiceUnavailable);
        else if (msg->cid == RAD_SYM("matchmaker"))
            SwitchTo(eMatchmakerUnavailable);
    } else if (msg->cid == RAD_SYM("login")) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Server unable to establish connection to login service"); } while (0);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ServiceConnectionLostCB(const STcpMsg<STcpConnectionLostEvent> &msg) {
    if (!CSysNet::HasInternet())
        SwitchTo(eNoNetwork);
    else if (msg->cid == RAD_SYM("login"))
        SwitchTo(eServiceUnavailable);
    else if (msg->cid == RAD_SYM("matchmaker"))
        SwitchTo(eMatchmakerUnavailable);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ServiceConnectionRestoredCB(const STcpMsg<STcpConnectionRestoredEvent> &msg) {
    if (msg->cid == RAD_SYM("login")) {
        const CNSLobby &nslobby = netlobby->NSLobby();
        for (unsigned __int64 i = 0; i < nslobby.EntrantMax(); ++i) {
            if (!ValidPlayer(i))
                continue;
            if (playerdata[i].profile.Valid())
                continue;
            RefreshEntrantProfile(i);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::DisconnectCB(const SMsg<SBroadcasterDisconnectEvent> &msg) {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: DisconnectCB");
        } while (0);
    const unsigned int clientid = UserId(msg.sender).ToUint32();
    replicatedvars->DisconnectClient(clientid);
    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Disconnecting replicatedvars '%u'", clientid); } while (0);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::LoginResultCB(const SMsg<SNSLoginResult> &rec) {
    if (NR14Logger::LoggingLevel() >= eInfo) do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: LoginResultCB"); } while (0);
    UnregisterLoginCallbacks();
    if (rec->result == eNSHandshakeSuccess) {
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "User %s has logged in", nsuser->UserID().ToString().Ascii()); } while (0);
        if (social) {
            social->AddMember(nsuser->LocalID());
            SyncPartyMemberData();
        }
        SwitchTo(eLoadingGlobal);
    } else {
        if (rec->result == eNSHandshakeInvalidRequest)
            uierrmsg = "Invalid request";
        else if (rec->result == eNSHandshakeTimeout)
            uierrmsg = "Request timed out";
        else if (rec->result == eNSHandshakeCryptError)
            uierrmsg = "Cryptography error";
        else if (rec->result == eNSHandshakeConnectionLost)
            uierrmsg = "Lost connection to service";
        else if (rec->result == eNSHandshakeConnectionFailed)
            uierrmsg = "Failed to connect to service";
        else if (rec->result == eNSHandshakeProviderError)
            uierrmsg = "Authentication failed";
        else if (rec->result == eNSHandshakeRestricted)
            uierrmsg = "Your account is restricted";
        else
            uierrmsg = "Unknown error";
        SwitchTo(eLoginFailed);
    }
}
}}
#include "engine/libs/netservice/cnsisocial.h"
#include "engine/libs/netservice/cnsuser.h"
#include "engine/libs/os/network/csyshttp.h"
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::UserAssignTeamRequestCB(const SMsg<SR14NetUserAssignTeamRequest> &rec) {
    const unsigned short useridx = UserIndex(rec->userid);
    if (useridx == 0xffff)
        return;
    ServerAssignTeam(useridx, rec->teamid);
}
void CR14NetGame::ReliableTeamStatUpdateCB(const SMsg<SR14NetReliableTeamStatUpdate> &rec) {
    if (rec.size > 0 && rec->teamid < 2)
        teammatchstats[rec->teamid].From(rec.buf, rec.size);
}
void CR14NetGame::ReliablePostScoreUpdateCB(const SMsg<SR14NetReliablePostScoreStats> &rec) {
    gameinfo.lastscoreteam = rec->lastscoreteam;
    gameinfo.lastscorepoints = rec->lastscorepoints;
    gameinfo.lastgoaltype = rec->lastgoaltype;
    gameinfo.lastpersontoscoreuserid = rec->lastpersontoscoreuserid.ToSymbol();
    gameinfo.assistplayernameuserid = rec->assistplayernameuserid.ToSymbol();
    gameinfo.lastpersontoscore = UserName(rec->lastpersontoscoreuserid);
    gameinfo.assistplayername = UserName(rec->assistplayernameuserid);
    gameinfo.discspeed = rec->discspeed;
    gameinfo.distancethrown = rec->distancethrown;
    gameinfo.goaltime = rec->goaltime;
    globalgs->SendComponentEventGlobal(RAD_SYM("nevt_post_score_update_received"), SActor(), kEmptySymbol);
}
void CR14NetGame::PartyJoinErrorCB(ESocialJoinError e) {
    switch (e) {
    case ESocialJoinError::eLocked:
        globalgs->SendComponentEventGlobal(RAD_SYM("evt_party_join_error_locked"), SActor(), kEmptySymbol);
        break;
    case ESocialJoinError::eFull:
        globalgs->SendComponentEventGlobal(RAD_SYM("evt_party_join_error_full"), SActor(), kEmptySymbol);
        break;
    default:
        globalgs->SendComponentEventGlobal(RAD_SYM("evt_party_join_error_unknown"), SActor(), kEmptySymbol);
        break;
    }
}
const char *CR14NetGame::EnvironmentId() const { return "live"; }
int CR14NetGame::InitializeSessionPublisher(const char *alias, float frequency) {
    sessionalias = alias ? alias : "";
    putsessioninterval = 1.0f / frequency;
    putsessiontimer = 0.0f;
    return 0;
}
const SR14NetMatchStats &CR14NetGame::TeamMatchStats(unsigned __int64 teamid) const { return teammatchstats[teamid]; }
ESocialStatus CR14NetGame::PartyStatus() const { return social ? social->Status() : eUninitialized; }
ENSLobbyType CR14NetGame::PartyLobbyType() const { return social ? social->LobbyType() : eUnassigned; }
void CR14NetGame::SortUISwatches(CSymbol64 categoryname) {
    const auto comparefn = [this](const SR14NetUISwatch &a, const SR14NetUISwatch &b) -> __int64 {
        __int64 cmp = (__int64)IsItemUnlocked(b.name) - (__int64)IsItemUnlocked(a.name);
        if (cmp != 0)
            return cmp;
        cmp = (__int64)IsItemHidden(a.name) - (__int64)IsItemHidden(b.name);
        if (cmp != 0)
            return cmp;
        return CompareSimpleTypes<unsigned __int64, unsigned __int64>::Compare(a.idx, b.idx);
    };
    const unsigned __int64 iused = uiswatches.categories.Used();
    for (unsigned __int64 i = 0; i < iused; ++i) {
        SR14NetUISwatchCategory &category = uiswatches.categories[i];
        if (category.name == categoryname) {
            const unsigned __int64 nswatches = category.swatches.Used();
            CTempArray<SR14NetUISwatch, 0> temp(nswatches);
            StableSort(category.swatches.Get(), temp.Get(), nswatches, comparefn);
            category.unhiddencnt = nswatches;
            while (IsItemHidden(category.swatches[category.unhiddencnt - 1].name))
                --category.unhiddencnt;
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::UserSpectateCB(const SMsg<SR14NetUserSpectateEvent> &rec) {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: UserSpectateCB '%s'", UserName(rec->userid));
        } while (0);
    const unsigned short useridx = UserIndex(rec->userid);
    if (useridx == 0xffff)
        return;
    UserSpectate(useridx);
    if (IsServer())
        Broadcast(*rec, SPeer::kAllPeers, rec.sender, CBroadcaster::kReliable);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::UserParticipateCB(const SMsg<SR14NetUserParticipateEvent> &rec) {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: UserParticipateCB '%s'", UserName(rec->userid));
        } while (0);
    const unsigned short useridx = UserIndex(rec->userid);
    if (useridx == 0xffff)
        return;
    UserParticipate(useridx);
    if (IsServer())
        Broadcast(*rec, SPeer::kAllPeers, rec.sender, CBroadcaster::kReliable);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::UserInputStateCB(const SMsg<SR14NetUserInputStateEvent> &m) {
	SR14NetUserId id = m.item.userid;
	SR14NetUser *u = 0;
	if (id.slotidx < 15 && id.genidx != 0xffff && useridtoindex[id.slotidx].genidx == id.genidx) {
		unsigned short i = useridtoindex[id.slotidx].slotidx;
		if (i != 0xffff) u = &users[i];
	}
	if (u) u->inputstate = m.item.state;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::UserSpawnedCB(const SMsg<SR14NetUserSpawnedEvent> &rec) {
    SR14NetUser *user = User(rec->userid);
    if (!user)
        return;
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: UserSpawnedCB: '%s'", UserName(rec->userid));
        } while (0);
    user->isready = 1;
    if (IsServer())
        Broadcast(*rec, SPeer::kAllPeers, rec.sender, CBroadcaster::kReliable);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::LobbySessionFailureCB(const SMsg<SNSLobbySessionFailurev2> &msg) {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: LobbySessionFailureCB");
        } while (0);
    if (!social || social->IsHost())
        return;
    if (msg->gamesessionuuid != SUuid::kInvalid && msg->gamesessionuuid == social->LobbyId())
        socialfailedsessionid = msg->gamesessionuuid;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::LobbyJoinAcceptedCB(const SMsg<SNSLobbyJoinAcceptedv2> &rec) {
    if (NR14Logger::LoggingLevel() >= eInfo) do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: LobbyJoinAcceptedCB"); } while (0);
    if (!IsServer()) {
        replframenum = 0xffffffff;
        replicatedvars->Reset();
        if (kEnableNetLogging)
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Reseting replicated vars"); } while (0);
             game.SetBranding(netlobby->NSLobby().OwnerBoolean("game|branding", 0));
    }
    RegisterUserCallbacks();
    RegisterServiceCallbacks();
    const SNSEntrantID &etrid = rec.etrsessions[0].entrantid;
    const unsigned __int64 etrslot = uint16_(etrid.slot);
    AddLocalUser(etrslot);
    useridtoindex[etrslot].genidx = etrid.genidx;
    for (unsigned short i = 0; i < netlobby->NSLobby().EntrantSlots(); ++i) {
        if (i == etrslot || !netlobby->NSLobby().ValidEntrant(i))
            continue;
        AddRemoteUser(i);
        useridtoindex[i].genidx = netlobby->NSLobby().EntrantGenIdx(i);
        if (!IsServer() && playerdata[i].entrantdataprocessed) {
            SR14NetCurrentLoadoutRequest req;
            req.slot = i;
            Broadcast(req, Server(), CBroadcaster::kReliable);
        }
    }
    CR14PlayerBroadcasterCS *playerbroadcastercs = globalgs->FindComponentSystem<CR14PlayerBroadcasterCS>();
    playerbroadcastercs->Connect(UserActor().actor, UserId());
    CR14RemotePlayerCS *remoteplayercs = globalgs->FindComponentSystem<CR14RemotePlayerCS>();
    for (unsigned short i = nlocalusers; i < nusers; ++i)
        remoteplayercs->Connect(UserActor(i).actor, UserId(i));
    const unsigned int novr = game.NoVR();
    netlobby->NSLobby().SetEntrantBoolean(etrslot, "novr", novr);
    if (!IsDedicated() && !mapgs)
        LoadMap();
    if (!IsDedicated() && IsServer())
        ServerAssignTeam(0, 3);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::LobbyJoinRejectedCB(const SMsg<SNSLobbyJoinRejected> &msg) {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: LobbyJoinRejectedCB");
        } while (0);
    if (!social || social->IsHost())
        return;
    if (msg->gamesessionid != SUuid::kInvalid && msg->gamesessionid == social->LobbyId())
        socialfailedsessionid = msg->gamesessionid;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::AcceptPlayersCB(const SMsg<SNSLobbyAcceptPlayersSuccessv2> &) {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: Accept Player");
        } while (0);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::SessionStartingCB(const SMsg<SNSLobbySessionStarting> &) {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: Session Started");
        } while (0);
    netlobby->NSLobby().SetOwnerBoolean("game|branding", game.Branding());
    if (!IsDedicated())
        return;
    if (replicatedvars) {
        replicatedvars->Reset();
        if (kEnableNetLogging)
            do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Reseting replicated vars"); } while (0);
    }
    RegisterUserCallbacks();
    RegisterServiceCallbacks();
    if (gameplay)
        gameplay->RestartSession();
    flags.Clear(0x1000);
    LoadMap();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::EntrantAddedCB(const SMsg<SNSLobbyEntrantAdded> &rec) {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: Entrant Added to slot: %llu", rec->slot);
        } while (0);
    AddRemoteUser(rec->slot);
    useridtoindex[rec->slot].genidx = netlobby->NSLobby().EntrantGenIdx(rec->slot);
    const unsigned short useridx = nusers - 1;
    users[useridx].isready = 0;
    if (IsServer())
        RefreshEntrantProfile(rec->slot);
    if (IsServer()) {
        SR14NetServerInfo infomsg;
        infomsg.serverid = localconfig.TString("server_id", "local rad server", 0);
        infomsg.serverlocation = localconfig.TString("server_location", "RAD office", 0);
        infomsg.servercountry = localconfig.TString("server_country", "US West", 0);
        Broadcast(infomsg, netlobby->NSLobby().EntrantPeer(rec->slot), CBroadcaster::kReliable);
        unsigned short teamid = netlobby->NSLobby().EntrantTeamIdx(rec->slot);
        if (teamid == 0xffff)
            teamid = 3;
        if (teamid > 2)
            teamid = 3;
        if (kNetGameAutoAssignNoVRToSpectator && netlobby->NSLobby().EntrantBoolean(rec->slot, "novr", 0))
            teamid = 2;
        ServerAssignTeam(useridx, teamid);
    }
    CR14RemotePlayerCS *remoteplayercs = globalgs->FindComponentSystem<CR14RemotePlayerCS>();
    const SActor actor = UserActor(nusers - 1).actor;
    SR14NetUserId userid = UserId(nusers - 1);
    remoteplayercs->Connect(actor, userid);
    if (IsServer()) {
        currentloadouts[rec->slot] = playerdata[rec->slot].loadout;
        const SPeer newclient = netlobby->NSLobby().EntrantPeer(rec->slot);
        const unsigned __int64 numlbs = leaderboarddata.leaderboards.Used();
        for (unsigned __int64 i = 0; i < numlbs; ++i) {
            SR14NetLeaderboard &lb = leaderboards[i];
            CJson clientjson;
            lb.To(clientjson);
            SR14NetLeaderboardMsg msg;
            msg.name = leaderboarddata.leaderboards[i].name;
            msg.Send(*this, newclient, clientjson);
        }
        const unsigned int id = userid.ToUint32();
        replicatedvars->ConnectClient(id);
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Connecting client to replicated vars '%u'", id); } while (0);
        SR14NetGameSettingsEvent config;
        config.settings = R14MP::Settings();
        config.settingtype = R14MP::ActiveSettingCategory();
        Broadcast(config, newclient, CBroadcaster::kReliable);
    } else if (playerdata[rec->slot].entrantdataprocessed) {
        SR14NetCurrentLoadoutRequest req;
        req.slot = rec->slot;
        Broadcast(req, Server(), CBroadcaster::kReliable);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ServerInfoCB(const SMsg<SR14NetServerInfo> &msg) {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: ServerInfoCB");
        } while (0);
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tServer ID         : %s", msg->serverid.Ascii());
        } while (0);
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tServer Location   : %s", msg->serverlocation.Ascii());
        } while (0);
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tServer Country    : %s", msg->servercountry.Ascii());
        } while (0);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::RemovingEntrantCB(const SMsg<SNSLobbyRemovingEntrant> &rec) {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: Removing Entrant (slot: %llu)", rec->slot);
        } while (0);
    if (IsServer()) {
        netlobby->NSLobby().SetOwnerInt(MakeTStrPrintF<512>("user[%llu]|team", rec->slot).Ascii(), 3);
        netlobby->NSLobby().SetOwnerInt(MakeTStrPrintF<512>("user[%llu]|teamslot", rec->slot).Ascii(), 0xffff);
    }
    for (unsigned short useridx = 0; useridx < nusers; ++useridx) {
        if (rec->slot == users[useridx].entrantslot) {
            UserDisconnect(useridx);
            return;
        }
    }
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: Couldn't find entrant to remove (entrant slot: %llu)", rec->slot);
        } while (0);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::EntrantDataChangedCB(const SMsg<SNSLobbyEntrantDataChanged> &rec) {
    if (netlobby->NSLobby().InvalidEntrant(rec->slot) || netlobby->NSLobby().LocalEntrant(rec->slot))
        return;
    playerdata[rec->slot].From(netlobby->NSLobby().EntrantData(rec->slot));
    const unsigned short useridx = UserIndex(rec->slot);
    if (useridx == 0xffff) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Entrant slot %llu does not map to any known user for EntrantDataChangedCB", rec->slot); } while (0);
        return;
    }
    ApplyCurrentLoadout(useridx);
    if (!IsServer() && !playerdata[rec->slot].entrantdataprocessed) {
        playerdata[rec->slot].entrantdataprocessed = 1;
        SR14NetCurrentLoadoutRequest req;
        req.slot = rec->slot;
        Broadcast(req, Server(), CBroadcaster::kReliable);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::OwnerDataChangedCB(const SMsg<SNSLobbyOwnerState> &rec) {
    const unsigned __int64 numetrslots = netlobby->NSLobby().EntrantSlots();
    for (unsigned short etrslot = 0; etrslot < numetrslots; ++etrslot) {
        if (!netlobby->NSLobby().ValidEntrant(etrslot))
            continue;
        const unsigned short useridx = UserIndex(etrslot);
        if (useridx == 0xffff)
            continue;
        SR14NetUser &user = users[useridx];
        const unsigned short teamid = uint16_(netlobby->NSLobby().OwnerInt(MakeTStrPrintF<512>("user[%llu]|team", user.entrantslot).Ascii(), 0));
        const unsigned short teamslot = uint16_(netlobby->NSLobby().OwnerInt(MakeTStrPrintF<512>("user[%llu]|teamslot", user.entrantslot).Ascii(), 0));
        if ((user.teamid != teamid || user.teamslot != teamslot) && teamslot != 0xffff) {
            if (!IsServer()) {
                if (user.teamid < 3)
                    --nteammembers[user.teamid];
                if (teamid < 3)
                    ++nteammembers[teamid];
            }
            user.teamid = teamid;
            user.teamslot = teamslot;
            UserApplyTeamSettings(useridx);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::SettingsCB(const SMsg<SR14NetGameSettingsEvent> &msg) {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: SettingsCB");
        } while (0);
    R14MP::ApplySettings(msg->settings, msg->settingtype);
    ApplyMPSettings();
    if (IsServer())
        Broadcast(*msg, SPeer::kAllPeers, CBroadcaster::kReliable);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::BotSpawnRequestCB(const SMsg<SR14NetGameBotSpawnRequest> &rec) {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: BotSpawnRequestCB '%s'", Broadcaster().PeerDisplayName(rec.sender));
        } while (0);
    const unsigned short maxbots = uint16_(globalgs->NumPooledActors(RAD_SYM("Bot")));
    if (NumBots() >= maxbots) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Exceeded bot limit (%hu)", maxbots); } while (0);
        return;
    }
    netlobby->NSLobby().RequestAddBot();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::TutorialModeRequestCB(const SMsg<SR14NetGameTutorialModeRequest> &rec) {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: TutorialModeRequestCB '%s'", Broadcaster().PeerDisplayName(rec.sender));
        } while (0);
    SR14NetComponentEvent evt;
    evt.data.name = rec->enable ? RAD_SYM("nevt_show_controllers") : RAD_SYM("nevt_hide_controllers");
    for (unsigned short i = 0; i < nusers; ++i) {
        const unsigned short teamid = TeamId(i);
        if (teamid == rec->teamid)
            Broadcast(evt, Peer(i), CBroadcaster::kReliable);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::RefreshProfileFromServerCB(const SMsg<SNSRefreshProfileFromServer> &rec) {
    if (!nsuser || nsuser->UserID() != rec->userid)
        return;
    CJson profdata;
    if (OutputError(profdata.DecodeFrom(static_cast<const char *>(rec.buf), rec.size - 1), NWriteLog::eError))
        return;
    nsuser->Traverse(profdata);
    const unsigned __int64 slot = netlobby->NSLobby().EntrantSlot(rec->userid);
    playerdata[slot].prevprofilestats = playerdata[slot].profile.profstats;
    playerdata[slot].From(profdata);
    SyncLobbyMemberData(slot);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ComponentEventCB(const SMsg<SR14NetComponentEvent> &rec) {
    if (rec->relay)
        Broadcast(*rec, SPeer::kAllPeers, rec.sender, CBroadcaster::kReliable);
    if ((rec->teamid == 3 || rec->teamid == TeamId()) && globalgs) {
        SComponentEvent evt = rec->data;
        evt.userdata = rec.sender;
        globalgs->SendComponentEventGlobal(evt);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ReplicatedDeltaUnreliableVarsCB(const SMsg<SR14NetReplicatedDeltaUnreliableVars> &rec) {
    if (!CMath::ModGT(rec->framenum, replframenum, (unsigned int)-1) && replframenum != (unsigned int)-1)
        return;
    if (!replicatedvars->SerializeFromPacket(rec.buf, rec.size))
        return;
    replframenum = rec->framenum;
    SR14NetReplicatedDeltaAck msg;
    msg.framenum = rec->framenum;
    msg.clientid = UserId().ToUint32();
    unsigned __int64 mailbox = replackmailboxid;
    if (kEnableMailboxCycling) {
        const unsigned __int64 mailboxcyle = game.FrameCount() % kMaxBoxCycleSize;
        mailbox += mailboxcyle * 15;
    }
    Broadcast(msg, Server(), mailbox + UserSlot());
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ReplicatedDeltaAckCB(const SMsg<SR14NetReplicatedDeltaAck> &rec) { replicatedvars->AcknowledgePacket(rec.item.clientid, rec.item.framenum); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::LeaderboardResponseCB(const STcpMsg<SNSLeaderboardResponse> &rec) {
    CJson lbjson;
    if (OutputError(SNSLeaderboardResponse::Decode(rec, lbjson), NWriteLog::eError))
        return;
    unsigned __int64 idx = (unsigned __int64)-1;
    for (unsigned __int64 i = 0; i < leaderboarddata.leaderboards.Used(); ++i) {
        const SR14NetLeaderboardData &data = leaderboarddata.leaderboards[i];
        const CSymbol64 username = CSymbol64::Append(data.name, "_user", 0);
        const CSymbol64 globalname = CSymbol64::Append(data.name, "_global", 0);
        if (rec->tag == username || rec->tag == globalname) {
            idx = i;
            break;
        }
    }
    if (idx == (unsigned __int64)-1) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Unknown leaderboard tag %lld", static_cast<__int64>(rec->tag)); } while (0);
        return;
    }
    SR14NetLeaderboard &lb = leaderboards[idx];
    lb.FromService(lbjson);
    if (IsServer()) {
        CJson clientjson;
        lb.To(clientjson);
        SR14NetLeaderboardMsg msg;
        msg.name = leaderboarddata.leaderboards[idx].name;
        msg.Send(*this, SPeer::Mask(4), clientjson);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ProfileResponseCB(const STcpMsg<SNSProfileResponse> &rec) {
    if (CMath::ModGT(rec->id, profilelastrecvid, (unsigned __int64)-1))
        profilelastrecvid = rec->id;
    CJson json;
    if (OutputError(SNSProfileResponse::Decode(rec, json), NWriteLog::eError))
        return;
    json.EnableCache();
    profilecache.FindOrCreate(rec->userid.accountid) = static_cast<CJson &&>(json);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ClientVersionResponseCB(const STcpMsg<SNSClientVersionResponse> &rec) {
    if (NR14Net::kClientVersion >= rec->clientversion) {
        if (PartyIsHost()) {
            if (startlobbyip != CSysNet::TIpv4Addr()) {
                if (startlobbyop == RAD_SYM("create")) {
                    SR14NetMatchSettings matchsettings;
                    matchsettings.level = game.startlevel != kEmptySymbol ? game.startlevel : RAD_SYM("mpl_arena_a");
                    matchsettings.gametype = matchsettings.level == RAD_SYM("mpl_arena_a") ? RAD_SYM("echo_arena_private") : RAD_SYM("social");
                    matchsettings.lobbytype = ePrivate;
                    matchsettings.teams.Grow(startlobbyteam);
                    static_cast<CR14NetClientLobby *>(netlobby)->CreateLobby(matchsettings, startlobbyip, startlobbyport);
                } else if (startlobbyop == RAD_SYM("join")) {
                    static_cast<CR14NetClientLobby *>(netlobby)->JoinLobby(startlobbyip, startlobbyport, startlobbyteam);
                }
            } else if (startlobbyid != SUuid::kInvalid) {
                static_cast<CR14NetClientLobby *>(netlobby)->JoinLobby(startlobbyid, 1);
            } else {
                static_cast<CR14NetClientLobby *>(netlobby)->RequestFindSocialLobby();
            }
            startlobbyid = SUuid::kInvalid;
            startlobbyip = CSysNet::TIpv4Addr();
            startlobbyport = CSysNet::TPort();
            startlobbyteam = 0xffff;
        }
    } else {
        SwitchTo(eNeedsUpdate);
    }
    flags.Clear(0x10000);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::PlayEmoteCB(const SMsg<SR14NetPlayEmote> &rec) {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: PlayEmoteCB for user %s", UserName(rec->userid));
        } while (0);
    if (IsDedicated()) {
        Broadcast(*rec, SPeer::Mask(4), CBroadcaster::kReliable);
        return;
    }
    if (IsServer())
        Broadcast(*rec, SPeer::kAllPeers, SPeer::kSelf, CBroadcaster::kReliable);
    if (rec->userid != UserId())
        PlayEmote(rec->userid, rec->emoteslot);
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14NetGame::TierRewardCB(const SMsg<SR14NetTierRewardMsg> &msg) {
    postmatchawards.tierrewards.RemoveAll();
    postmatchawards.tierrewards.Grow(msg->reward);
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::TopAwardsCB(const SMsg<SR14NetTopAwardsMsg> &rec) {
    postmatchawards.topawards.RemoveAll();
    const CSymbol64 *names = static_cast<const CSymbol64 *>(rec.buf);
    const CSymbol64 *stats = names + rec->count;
    const __int64 *statvals = (const __int64 *)(stats + rec->count);
    const unsigned __int64 *slots = (const unsigned __int64 *)(statvals + rec->count);
    const SR14NetUserId *userids = (const SR14NetUserId *)(slots + rec->count);
    const char *dnames = (const char *)(userids + rec->count);
    for (unsigned __int64 i = 0; i < rec->count; ++i) {
        SR14NetPlayerTopAward taward;
        taward.name = names[i];
        taward.stat = stats[i];
        taward.statval = statvals[i];
        taward.plretrslot = slots[i];
        taward.userid = userids[i];
        taward.displayname = dnames + i * CFixedStringT<32>::Size();
        postmatchawards.topawards.Grow(taward);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ReliableStatUpdateCB(const SMsg<SR14NetReliableStatUpdate> &msg) {
    if (msg.size > 0) {
        CJson json;
        OutputError(json.DecodeFrom(static_cast<const char *>(msg.buf), msg.size - 1), NWriteLog::eError);
        playerdata[msg->etrslot].delta.matchstats.From(json, "");
    }
}
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::NewUnlocksCB(const SMsg<SR14NetNewUnlocks> &rec) {
    const CSymbol64 *names = static_cast<const CSymbol64 *>(rec.buf);
    for (unsigned __int64 i = 0; i < rec->count; ++i)
        newunlocks.Grow(names[i]);
    newunlocks.Sort(CompareSimpleTypes<CSymbol64, CSymbol64>::Compare);
    CJson &data = nsuser->Data();
    data.Clear("newunlocks", 0);
    for (unsigned __int64 i = 0; i < newunlocks.Used(); ++i)
        data.SetSymbol(MakeTStrPrintF<512>("newunlocks[%llu]", i).Ascii(), newunlocks[i]);
    nsuser->SetDirty();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::SaveLoadoutRequestCB(const SMsg<SR14NetSaveLoadoutRequest> &rec) {
    SR14NetLoadout temploadout;
    CThreadData<CStackAllocator, 0> alloc;
    temploadout.instances.Setup(CMemParmsT<unsigned __int64>(rec->loadoutcount, 0, CThreadData<CStackAllocator, 0>::Instance()), 0);
    unsigned __int64 itemoffset = 0;
    const unsigned __int64 *itemcounts = static_cast<const unsigned __int64 *>(rec.buf);
    for (unsigned __int64 i = 0; i < rec->loadoutcount; ++i) {
        temploadout.instances.Grow();
        SR14NetLoadoutInstance &inst = temploadout.instances.GetLast();
        inst.items.Setup(CMemParmsT<unsigned __int64>(itemcounts[itemoffset++], 0, CThreadData<CStackAllocator, 0>::Instance()), 0);
    }
    const CSymbol64 *items = reinterpret_cast<const CSymbol64 *>(itemcounts + itemoffset);
    unsigned int failure = 0;
    unsigned __int64 offset = 0;
    const SR14NetPlayerUnlocks &plrunlocks = playerdata[rec->slot].unlocks;
    for (unsigned __int64 i = 0; i < rec->loadoutcount && !failure; ++i) {
        SR14NetLoadoutInstance &inst = temploadout.instances[i];
        for (unsigned __int64 j = 0; j < inst.items.Allocated(); ++j) {
            CSymbol64 itemslot = items[offset++];
            CSymbol64 item = items[offset++];
            if (!plrunlocks.unlocks.Contains(item)) {
                failure = 1;
                do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Player loadout has item %s, which is not in his unlock list!", item.String()); } while (0);
                break;
            } else {
                inst.items.Grow(SR14NetLoadoutItem(itemslot, item));
            }
        }
    }
    SR14NetSaveLoadoutResult result;
    SR14NetLoadout &loadout = playerdata[rec->slot].loadout;
    if (failure) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Unable to verify loadout for user %s", netlobby->NSLobby().EntrantDisplayName(rec->slot, 1)); } while (0);
        result.Send(*this, rec.sender, loadout, rec->slot);
        return;
    }
    result.Send(*this, rec.sender, temploadout, rec->slot);
    loadout.number = rec->number;
    for (unsigned __int64 i = 0; i < rec->loadoutcount; ++i) {
        const SR14NetLoadoutInstance &srcinst = temploadout.instances[i];
        SR14NetLoadoutInstance &inst = loadout.instances[i];
        inst.items.RemoveAll();
        for (unsigned __int64 j = 0; j < srcinst.items.Used(); ++j)
            inst.items.Grow(srcinst.items[j]);
        inst.items.Sort();
    }
    if (!VerifyServerLoginConnection()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Login service connection failed, unable to update loadout for player %llu", rec->slot); } while (0);
        return;
    }
    CJson data;
    loadout.To(data, "loadout");
    SUuid loginid = netlobby->NSLobby().EntrantLoginId(rec->slot);
    SNSUserID userid = netlobby->NSLobby().EntrantUserID(rec->slot);
    SNSUpdateProfileFromServer().Send(*tcpbroadcaster, loginid, userid, data);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::SaveLoadoutResultCB(const SMsg<SR14NetSaveLoadoutResult> &rec) {
    ExtractLoadout(rec->slot, rec->loadoutcount, rec.buf, playerdata[rec->slot].loadout.number);
    CJson data;
    playerdata[rec->slot].loadout.To(data, "loadout");
    nsuser->Traverse(data);
    netlobby->NSLobby().SetEntrantData(rec->slot, nsuser->ReadOnlyData(), "loadout");
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::CurrentLoadoutRequestCB(const SMsg<SR14NetCurrentLoadoutRequest> &rec) {
    SR14NetCurrentLoadoutResult().Send(*this, rec.sender, currentloadouts[rec->slot], rec->slot);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::CurrentLoadoutResultCB(const SMsg<SR14NetCurrentLoadoutResult> &rec) { ExtractLoadout(rec.item.slot, rec.item.loadoutcount, rec.buf, rec.item.number); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ItemEquippedCB(const SMsg<SR14NetItemEquippedMsg> &rec) {
    if (IsServer()) {
        SR14NetLoadout &loadout = currentloadouts[rec->slot];
        for (unsigned __int64 i = 0; i < loadout.instances.Used(); ++i) {
            SR14NetLoadoutInstance &inst = loadout.instances[i];
            if (inst.name == rec->loadoutinstance) {
                unsigned __int64 idx = (unsigned __int64)-1;
                if (inst.items.BinarySearch<SR14NetLoadoutItem>(rec->itemslot, idx))
                    inst.items[idx].item = rec->item;
                else
                    inst.items.Insert(idx, SR14NetLoadoutItem(rec->itemslot, rec->item));
                break;
            }
        }
    }
    if (IsDedicated()) {
        Broadcast(*rec, SPeer::Mask(4), CBroadcaster::kReliable);
        return;
    }
    if (rec->slot != users[0].entrantslot)
        EquipItemForPlayer(rec->slot, rec->loadoutinstance, rec->itemslot, rec->item);
    if (IsServer())
        Broadcast(*rec, SPeer::kAllPeers, SPeer::kSelf, CBroadcaster::kReliable);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::LoadoutNumberCB(const SMsg<SR14NetLoadoutNumberMsg> &msg) {
    if (IsDedicated()) {
        Broadcast(*msg, SPeer::Mask(4), CBroadcaster::kReliable);
        return;
    }
    if (msg->slot != users[0].entrantslot)
        SetLoadoutNumber(UserIndex(msg->slot), msg->number, SActor());
    if (IsServer())
        Broadcast(*msg, SPeer::kAllPeers, SPeer::kSelf, CBroadcaster::kReliable);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ServerLeaderboardCB(const SMsg<SR14NetLeaderboardMsg> &msg) {
    unsigned __int64 idx = (unsigned __int64)-1;
    for (unsigned __int64 i = 0; i < leaderboarddata.leaderboards.Used(); ++i) {
        const SR14NetLeaderboardData &data = leaderboarddata.leaderboards[i];
        if (msg->name == data.name) {
            idx = i;
            break;
        }
    }
    if (idx == (unsigned __int64)-1) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Unknown leaderboard %s", msg->name.String()); } while (0);
        return;
    }
    CJson json;
    OutputError(json.DecodeFrom(static_cast<const char *>(msg.buf), msg.size - 1), NWriteLog::eError);
    SR14NetLeaderboard &leaderboard = leaderboards[idx];
    leaderboard.From(json);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::RefreshProfileResultHostCB(const STcpMsg<SNSRefreshProfileResult> &rec) {
    const unsigned __int64 etrslot = netlobby->NSLobby().EntrantSlot(rec->userid);
    if (etrslot == (unsigned __int64)-1)
        return;
    if (rec->result == eNSHandshakeDbError) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Retrying retrieve profile data for %s due to database error", rec->userid.ToString().Ascii()); } while (0);
        SNSRefreshProfile().Send(*tcpbroadcaster, netlobby->NSLobby().EntrantLoginId(etrslot), rec->userid, 1);
        return;
    }
    if (rec->result != eNSHandshakeSuccess) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Kicking player %s due to profile retrieval error", rec->userid.ToString().Ascii()); } while (0);
        KickPlayer(netlobby->NSLobby().EntrantPeer(etrslot));
        return;
    }
    CJson data;
    if (OutputError(data.DecodeFrom(static_cast<const char *>(rec.buf), rec.size - 1), NWriteLog::eError))
        return;
    playerdata[etrslot].From(data);
    playerdata[etrslot].profile.userid = rec->userid;
    currentloadouts[etrslot] = playerdata[etrslot].loadout;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::RefreshProfileResultClientCB(const STcpMsg<SNSRefreshProfileResult> &rec) {
    if (rec->userid != nsuser->UserID())
        return;
    const unsigned __int64 etrslot = netlobby->NSLobby().EntrantSlot(rec->userid);
    if (etrslot == (unsigned __int64)-1)
        return;
    if (rec->result == eNSHandshakeDbError) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Retrying retrieve of local profile data for %s due to database error", rec->userid.ToString().Ascii()); } while (0);
        nsuser->RefreshData();
        return;
    }
    if (rec->result != eNSHandshakeSuccess) {
        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Retrieving local profile data for %s failed with error %d", rec->userid.ToString().Ascii(), rec->result); } while (0);
        return;
    }
    playerdata[etrslot].From(nsuser->ReadOnlyData());
    SyncLobbyMemberData(etrslot);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ServerFrameClientCB(const SMsg<SR14NetServerFrameMsg> &rec) {
    CFixedQueue<CPair<unsigned __int64, unsigned __int64>, 450> &pinghistory = localconnstats.pinghistory;
    if (!pinghistory.IsEmpty() && rec->framenum < pinghistory.GetLast().first)
        return;
    if (pinghistory.Full())
        pinghistory.Dequeue();
    pinghistory.Enqueue(CPair<unsigned __int64, unsigned __int64>(rec->framenum, rec->servertime));
    const unsigned __int64 totalpackets = pinghistory.GetLast().first - pinghistory.GetFirst().first;
    if (totalpackets == 0)
        localconnstats.packetlossratio = 0.0f;
    else
        localconnstats.packetlossratio = 1.0f - (float)pinghistory.Used() / (float)totalpackets;
    SR14NetClientPingResponseMsg msg;
    msg.framenum = rec->framenum;
    msg.servertime = rec->servertime;
    msg.clienttime = FrameTimeStampMicroSeconds();
    msg.packetlossratio = localconnstats.packetlossratio;
    msg.userid = UserId();
    const unsigned __int64 etrslot = EntrantSlot(UserId());
    if (etrslot == (unsigned __int64)-1)
        return;
    unsigned __int64 pingresponsemailbox = clientresponsembid;
    if (kEnableMailboxCycling) {
        const unsigned __int64 mailboxcyle = game.FrameCount() % kMaxBoxCycleSize;
        pingresponsemailbox += mailboxcyle * 15;
    }
    msg.Send(*GetMT(), pingresponsemailbox + etrslot);
    if (localconnstats.servertime == 0) {
        localconnstats.servertime = rec->servertime;
        localconnstats.pendingserverdelta = 0;
    } else {
        const unsigned __int64 maxadvance = 0x14d;
        const unsigned __int64 maxdelay = 0x29a;
        const unsigned __int64 maxdelta = 0x87a1e;
        const unsigned __int64 adjustedservertime = localconnstats.servertime + localconnstats.pendingserverdelta;
        if (rec->servertime < adjustedservertime) {
            const unsigned __int64 delta = adjustedservertime - rec->servertime;
            if (delta < maxdelta) {
                localconnstats.pendingserverdelta -= CMath::Min(maxdelay, delta);
            } else {
                localconnstats.servertime = rec->servertime;
                localconnstats.pendingserverdelta = 0;
            }
        } else if (rec->servertime > adjustedservertime) {
            const unsigned __int64 delta = rec->servertime - adjustedservertime;
            if (delta < maxdelta) {
                localconnstats.pendingserverdelta += CMath::Min(maxadvance, delta);
            } else {
                localconnstats.servertime = rec->servertime;
                localconnstats.pendingserverdelta = 0;
            }
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ClientPingResponseCB(const SMsg<SR14NetClientPingResponseMsg> &rec) {
    const unsigned __int64 deltatimeus = FrameTimeStampMicroSeconds() - rec->servertime;
    const unsigned __int64 etrslot = EntrantSlot(rec->userid);
    if (etrslot == (unsigned __int64)-1)
        return;
    if (rec->clienttime < serverplayerconnstats[etrslot].clienttime)
        return;
    CFixedQueue<unsigned __int64, 450> &pinghistory = serverplayerconnstats[etrslot].pinghistory;
    if (pinghistory.Full())
        pinghistory.Dequeue();
    if (pinghistory.Used() && pinghistory.GetFirstIndex() >= pinghistory.MaxSize())
        __debugbreak();
    pinghistory.Enqueue(deltatimeus);
    if (pinghistory.Used() && pinghistory.GetFirstIndex() >= pinghistory.MaxSize())
        __debugbreak();
    serverplayerconnstats[etrslot].packetlossratio = rec->packetlossratio;
    serverplayerconnstats[etrslot].clienttime = rec->clienttime;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ClientsPingEstCB(const SMsg<SR14NetUserPingEstMsg> &rec) {
    const unsigned __int64 etrslot = EntrantSlot(rec->userid);
    if (etrslot == (unsigned __int64)-1)
        return;
    if (rec->clienttime <= clientplayerconnstats[etrslot].lasttimerecvd)
        return;
    clientplayerconnstats[etrslot].pstats.est = rec->pingest;
    clientplayerconnstats[etrslot].lasttimerecvd = rec->clienttime;
    if (!IsDedicated() && rec->userid == UserId()) {
        if (localconnstats.predictionoffset == 0) {
            localconnstats.predictionoffset = static_cast<unsigned __int64>(rec->pingest);
        } else {
            unsigned __int64 targetoffset = static_cast<unsigned __int64>(rec->pingest);
            targetoffset += 11111;
            if (targetoffset < localconnstats.predictionoffset)
                localconnstats.predictionoffset -= CMath::Min<unsigned __int64>(333, localconnstats.predictionoffset - targetoffset);
            else if (targetoffset > localconnstats.predictionoffset)
                localconnstats.predictionoffset += CMath::Min<unsigned __int64>(333, targetoffset - localconnstats.predictionoffset);
            if (localconnstats.predictionoffset > 222220)
                localconnstats.predictionoffset = 222220;
        }
    }
    if (clientplayerconnstats[etrslot].peertime == 0) {
        clientplayerconnstats[etrslot].peertime = rec->clienttime;
        clientplayerconnstats[etrslot].pendingpeerdelta = 0;
        return;
    }
    const unsigned __int64 adjustedpeertime = clientplayerconnstats[etrslot].peertime + clientplayerconnstats[etrslot].pendingpeerdelta;
    if (rec->clienttime < adjustedpeertime) {
        const unsigned __int64 delta = adjustedpeertime - rec->clienttime;
        if (delta < 555550) {
            clientplayerconnstats[etrslot].pendingpeerdelta -= CMath::Min<unsigned __int64>(666, delta);
        } else {
            clientplayerconnstats[etrslot].peertime = rec->clienttime;
            clientplayerconnstats[etrslot].pendingpeerdelta = 0;
        }
    } else if (rec->clienttime > adjustedpeertime) {
        const unsigned __int64 delta = rec->clienttime - adjustedpeertime;
        if (delta < 555550) {
            clientplayerconnstats[etrslot].pendingpeerdelta += CMath::Min<unsigned __int64>(333, delta);
        } else {
            clientplayerconnstats[etrslot].peertime = rec->clienttime;
            clientplayerconnstats[etrslot].pendingpeerdelta = 0;
        }
    }
}
}}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::OnRoundStartCB(const SComponentEvent &) {
    RAD_ASSERT(IsServer());
    flags.Set(0x1000);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::OnRoundEndCB(const SComponentEvent &) {
    RAD_ASSERT(IsServer());
    flags.Clear(0x1000);
    return 0;
}
}}
void NRadEngine::NRadGame::CR14NetGame::PartyMemberJoinedCB(::NRadEngine::UserAccountID, const char *) {}
void NRadEngine::NRadGame::CR14NetGame::PartyMemberLeftCB(::NRadEngine::UserAccountID, const char *) {}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::RegisterLoginCallbacks() {
    UnregisterLoginCallbacks();
    logincbs.Grow(Listen(this, &CR14NetGame::LoginResultCB));
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::UnregisterLoginCallbacks() {
    for (unsigned __int64 i = 0; i < logincbs.Used(); ++i)
        Unlisten(logincbs.data[i]);
    logincbs.RemoveAll();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::RegisterUserCallbacks() {
    UnregisterUserCallbacks();
    if (IsServer()) {
        usercbs.Grow(Listen(this, &CR14NetGame::UserAssignTeamRequestCB));
        usercbs.Grow(Listen(this, &CR14NetGame::UserInputStateCB));
        usercbs.Grow(Listen(this, &CR14NetGame::ClientPingResponseCB));
    }
    usercbs.Grow(Listen(this, &CR14NetGame::UserSpawnedCB));
    usercbs.Grow(Listen(this, &CR14NetGame::UserSpectateCB));
    usercbs.Grow(Listen(this, &CR14NetGame::UserParticipateCB));
    usercbs.Grow(Listen(this, &CR14NetGame::ServerInfoCB));
    if (!IsDedicated()) {
        usercbs.Grow(Listen(this, &CR14NetGame::ReplicatedDeltaUnreliableVarsCB));
        usercbs.Grow(Listen(this, &CR14NetGame::ClientsPingEstCB));
        usercbs.Grow(Listen(this, &CR14NetGame::ServerFrameClientCB));
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::UnregisterUserCallbacks() {
    for (unsigned __int64 i = 0; i < usercbs.Used(); ++i)
        Unlisten(usercbs.data[i]);
    usercbs.RemoveAll();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::RegisterLobbyCallbacks() {
    UnregisterLobbyCallbacks();
    lobbycbs.Grow(Listen(this, &CR14NetGame::EntrantAddedCB));
    lobbycbs.Grow(Listen(this, &CR14NetGame::RemovingEntrantCB));
    lobbycbs.Grow(Listen(this, &CR14NetGame::OwnerDataChangedCB));
    if (!IsDedicated()) {
        lobbycbs.Grow(Listen(this, &CR14NetGame::LobbySessionFailureCB));
        lobbycbs.Grow(Listen(this, &CR14NetGame::LobbyJoinAcceptedCB));
        lobbycbs.Grow(Listen(this, &CR14NetGame::LobbyJoinRejectedCB));
        lobbycbs.Grow(Listen(this, &CR14NetGame::EntrantDataChangedCB));
    }
    if (IsServer()) {
        lobbycbs.Grow(Listen(this, &CR14NetGame::SessionStartingCB));
        lobbycbs.Grow(Listen(this, &CR14NetGame::AcceptPlayersCB));
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::UnregisterLobbyCallbacks() {
    for (unsigned __int64 i = 0; i < lobbycbs.Used(); ++i)
        Unlisten(lobbycbs.data[i]);
    lobbycbs.RemoveAll();
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::RegisterGameCallbacks() {
    UnregisterGameCallbacks();
    if (IsServer()) {
        gamecbs.Grow(Listen(this, &CR14NetGame::BotSpawnRequestCB));
        gamecbs.Grow(Listen(this, &CR14NetGame::TutorialModeRequestCB));
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::UnregisterGameCallbacks() {
    for (unsigned __int64 i = 0; i < gamecbs.Used(); ++i)
        Unlisten(gamecbs.data[i]);
    gamecbs.RemoveAll();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::RegisterServiceCallbacks() {
    UnregisterServiceCallbacks();
    if (IsServer())
        servicecbs.Grow(tcpbroadcaster->Listen(this, &CR14NetGame::RefreshProfileResultHostCB));
    else
        servicecbs.Grow(tcpbroadcaster->Listen(this, &CR14NetGame::RefreshProfileResultClientCB));
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::UnregisterServiceCallbacks() {
    for (unsigned __int64 i = 0; i < servicecbs.Used(); ++i)
        tcpbroadcaster->Unlisten(servicecbs[i]);
    servicecbs.RemoveAll();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::RegisterGameEvents() {
    if (IsServer()) {
        onroundstartcb = globalgs->RegisterEventListener<SComponentEvent, CR14NetGame, &CR14NetGame::OnRoundStartCB>(this, RAD_SYM("main_loop_enter"));
        onroundendcb = globalgs->RegisterEventListener<SComponentEvent, CR14NetGame, &CR14NetGame::OnRoundEndCB>(this, RAD_SYM("round_over_enter"));
    }
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::UnregisterGameEvents() {
    if (onroundstartcb != (unsigned __int64)-1) {
        globalgs->UnregisterEventListener<SComponentEvent>(onroundstartcb);
        onroundstartcb = (unsigned __int64)-1;
    }
    if (onroundendcb != (unsigned __int64)-1) {
        globalgs->UnregisterEventListener<SComponentEvent>(onroundendcb);
        onroundendcb = (unsigned __int64)-1;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::BindInputs() {
    input.Bind(0, 0x10, 0);
    input.Bind(1, 0x11, 0);
    input.Bind(4, 0x1e, 0);
    input.Bind(2, 0x12, 0);
    input.Bind(3, 0x13, 0);
    input.Bind(5, 0x1f, 0);
    input.Bind(6, 0x18, 0);
    input.Bind(7, 0x19, 0);
    input.Bind(8, 0x1a, 0);
    input.Bind(9, 0x1b, 0);
    input.Bind(10, 0x9, 0);
    if (game.UseTouchControls()) {
        input.Bind(0, 0xa, 1);
        input.Bind(1, 0xc, 1);
        input.Bind(4, 0x4, 1);
        input.Bind(2, 0xb, 1);
        input.Bind(3, 0xd, 1);
        input.Bind(5, 0x5, 1);
        input.Bind(6, 0x0, 1);
        input.Bind(7, 0x1, 1);
        input.Bind(8, 0x2, 1);
        input.Bind(9, 0x3, 1);
        input.Bind(10, 0x9, 1);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::UnbindInputs() {
	input.ClearBinding(0); input.ClearBinding(1); input.ClearBinding(4); input.ClearBinding(2); input.ClearBinding(3); input.ClearBinding(5);
	input.ClearBinding(6); input.ClearBinding(7); input.ClearBinding(8); input.ClearBinding(9); input.ClearBinding(10);
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14NetGame::InitNet() {
    mailboxids.Init(0x10000, &CMemoryContext::System());
    if (IsServer()) {
        Listen(this, &CR14NetGame::DisconnectCB);
        Listen(this, &CR14NetGame::SaveLoadoutRequestCB);
        Listen(this, &CR14NetGame::CurrentLoadoutRequestCB);
        Listen(this, &CR14NetGame::ReplicatedDeltaAckCB);
        tcpbroadcaster->Listen(this, &CR14NetGame::ServiceConnectionRestoredCB);
    } else {
        Listen(this, &CR14NetGame::SettingsCB);
    }
    if (!IsDedicated()) {
        Listen(this, &CR14NetGame::RefreshProfileFromServerCB);
        Listen(this, &CR14NetGame::TierRewardCB);
        Listen(this, &CR14NetGame::TopAwardsCB);
        Listen(this, &CR14NetGame::ReliableStatUpdateCB);
        Listen(this, &CR14NetGame::ReliableTeamStatUpdateCB);
        Listen(this, &CR14NetGame::ReliablePostScoreUpdateCB);
        Listen(this, &CR14NetGame::NewUnlocksCB);
        Listen(this, &CR14NetGame::SaveLoadoutResultCB);
        Listen(this, &CR14NetGame::CurrentLoadoutResultCB);
        Listen(this, &CR14NetGame::ServerLeaderboardCB);
        tcpbroadcaster->Listen(this, &CR14NetGame::ServiceConnectionLostCB);
        tcpbroadcaster->Listen(this, &CR14NetGame::ProfileResponseCB);
        tcpbroadcaster->Listen(this, &CR14NetGame::ClientVersionResponseCB);
    }
    Listen(this, &CR14NetGame::ItemEquippedCB);
    Listen(this, &CR14NetGame::LoadoutNumberCB);
    Listen(this, &CR14NetGame::ComponentEventCB);
    Listen(this, &CR14NetGame::PlayEmoteCB);
    tcpbroadcaster->Listen(this, &CR14NetGame::LeaderboardResponseCB);
    tcpbroadcaster->Listen(this, &CR14NetGame::ServiceConnectionFailedCB);
    RAD_RETURN_ON_ERROR(R14MP::InitializeSettings(IsServer()));
    gameplay = RAD_NEW(CR14NetGameplay)(*this);
    replicatedvars = RAD_NEW(CReplicatedVariables);
    replackmailboxid = AllocMailboxRange(kMaxBoxCycleSize * 15);
    repldeltamailboxid = AllocMailboxRange(kMaxBoxCycleSize * 15);
    if (IsServer())
        replicatedvars->InitializeAsServer();
    else
        replicatedvars->InitializeAsClient();
    RAD_RETURN_ON_ERROR(screenconfig.Load());
    RAD_RETURN_ON_ERROR(unlocks.Load());
    if (!IsDedicated())
        RAD_RETURN_ON_ERROR(uiswatches.Load());
    RAD_RETURN_ON_ERROR(leaderboarddata.Load());
    leaderboards.Setup(CMemParmsT<unsigned __int64>(leaderboarddata.leaderboards.Used(), 0), 0);
    leaderboards.GrowAll();
    RAD_RETURN_ON_ERROR(progression.Load());
    unsigned __int64 maxtiered = 0;
    unsigned __int64 maxdisplayed = 0;
    for (unsigned __int64 i = 0; i < progression.gamerewards.Used(); ++i) {
        const SR14NetRewards &rewards = progression.gamerewards[i];
        const unsigned __int64 numtiers = rewards.xprewards.tiered.Used();
        for (unsigned __int64 j = 0; j < numtiers; ++j) {
            const unsigned __int64 numstats = rewards.xprewards.tiered[j].stats.Used();
            const unsigned __int64 totalstats = numstats * numtiers;
            if (totalstats > maxtiered)
                maxtiered = totalstats;
        }
        const unsigned __int64 numdisplayed = rewards.maxawardsdisplayed;
        if (numdisplayed > maxdisplayed)
            maxdisplayed = numdisplayed;
    }
    postmatchawards.tierrewards.Setup(CMemParmsT<unsigned __int64>(maxtiered, 0, &CMemoryContext::System()), 0);
    postmatchawards.topawards.Setup(CMemParmsT<unsigned __int64>(maxdisplayed + 1, 0, &CMemoryContext::System()), 0);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::LoadGlobalGamespace() {
    globalgs = game.CreateGameSpace(SLevelLoad(RAD_SYM("r14_glb_global_mp"), 1, C3Vector::realmax), 1, 0.01f);
    menugs = game.CreateGameSpace(SLevelLoad(RAD_SYM("mnu_master_mp_ingame"), 1, C3Vector::realmax), 1, 0.01f);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ExclusiveQuitOnError() {
    if (game.LoadingLevels())
        return;
    OutputError(game.EndMultiplayer(), NWriteLog::eError);
    CncaGameSpace *menugs = game.GameSpace(RAD_SYM("mnu_master"));
    if (menugs) {
        SComponentEvent evt;
        evt.name = RAD_SYM("mp_critical_error");
        menugs->SendComponentEvent(evt);
    }
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ExclusiveEnableGamespaces() {
    if (mapgs == nullptr)
        return;
    if (menugs)
        game.DisableGameSpace(menugs);
    game.EnableGameSpace(globalgs);
    game.EnableGameSpace(mapgs);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::LoadMap() {
    CSymbol64 level = netlobby->NSLobby().OwnerSymbol("level", kEmptySymbol);
    mapgs = game.CreateGameSpace(SLevelLoad(level, 1, C3Vector::realmax), 1, 0.01f);
    game.SetCurrentSpawnGamespace(mapgs->GetMT());
    gameplay->flags.Set(1);
    SwitchTo(eLoadingLevel);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::InitClientMutableData() {
    newunlocks.RemoveAll();
    const CJson &data = nsuser->Data();
    const unsigned __int64 count = data.Count("newunlocks");
    for (unsigned __int64 i = 0; i < count; ++i)
        newunlocks.Grow(data.Symbol(MakeTStrPrintF<512>("newunlocks[%llu]", i).Ascii(), kEmptySymbol, 0));
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::SetupLocalUserProfile(unsigned __int64 slot) {
    nsuser->RefreshData();
    playerdata[slot].From(nsuser->ReadOnlyData());
    playerdata[slot].prevprofilestats = playerdata[slot].profile.profstats;
    InitClientMutableData();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ResetPlayerData() {
    for (unsigned __int64 i = 0; i < 15; ++i)
        playerdata[i].Reset();
         for (unsigned __int64 i = 0; i < 2; ++i)
             teammatchstats[i].Reset();
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::ValidPlayer(unsigned __int64 slot) {
    return netlobby->NSLobby().ValidEntrant(slot) && !netlobby->NSLobby().EntrantBoolean(slot, "bot", 0);
}
}}

namespace NRadEngine {
unsigned int NRadGame::CR14NetGame::VerifyServerLoginConnection()
{
    RAD_ASSERT(IsServer());
    if (tcpbroadcaster->HasConnection(RAD_SYM("login")))
        return 1;
    CUriContainer loginuri;
    if (OutputError(loginuri.Parse(localconfig.TString("login_host", kNSLoginUri, 0)), NWriteLog::eError))
        return 0;
    STcpConnectionSettings settings;
    settings.portdefaults[SUriScheme::eTcp] = kNSLoginTcpPort;
    settings.portdefaults[SUriScheme::eWs] = kNSLoginWsPort;
    tcpbroadcaster->BeginConnection(RAD_SYM("login"), (ETcpBroadcastConnectionMode)1, loginuri, settings);
    return 1;
}
}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::UploadProfileStats(unsigned __int64 slot) {
    if (!VerifyServerLoginConnection()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Login service connection failed, unable to update profile for player %llu", slot); } while (0);
        return;
    }
    const SPeer peer = netlobby->NSLobby().EntrantPeer(slot);
    const SUuid loginid = netlobby->NSLobby().EntrantLoginId(slot);
    const SNSUserID userid = netlobby->NSLobby().EntrantUserID(slot);
    CJson json;
    playerdata[slot].To(json);
    SNSUpdateProfileFromServer().Send(*tcpbroadcaster, loginid, userid, json);
    SNSRefreshProfileFromServer().Send(*broadcaster, peer, userid, json);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::RefreshEntrantProfile(unsigned __int64 slot) {
    if (!VerifyServerLoginConnection()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Login service connection failed, unable to retrieve profile for player %llu", slot); } while (0);
        return;
    }
    SNSRefreshProfile().Send(*tcpbroadcaster, netlobby->NSLobby().EntrantLoginId(slot), netlobby->NSLobby().EntrantUserID(slot), 1);
}
}}
namespace NRadEngine {
CSymbol64 NRadGame::CR14NetGame::LevelIcon(unsigned int level) const {
    if (level - 1 >= progression.levelicons.Used()) return kEmptySymbol;
    return progression.levelicons[level - 1];
}
}

namespace NRadEngine { namespace NRadGame {
const SR14NetRewards &CR14NetGame::CurrentGameRewards() const {
    RAD_ASSERT(progression.gamerewards.Used() > 0);
    const CSymbol64 curgametype = MatchGameType();
    for (unsigned __int64 i = 0; i < progression.gamerewards.Used(); ++i) {
        if (progression.gamerewards[i].gamemode == curgametype)
            return progression.gamerewards[i];
    }
    RAD_ASSERT(false);
    return progression.gamerewards[0];
}
}}
namespace NRadEngine { namespace NRadGame {
const CTable<CSymbol64> &CR14NetGame::CurrentGameScreenStats() const {
    RAD_ASSERT(screenconfig.screens.Used() > 0);
    const CSymbol64 curgametype = MatchGameType();
    for (unsigned __int64 i = 0; i < screenconfig.screens.Used(); ++i) {
        if (screenconfig.screens[i].gamemode == curgametype)
            return screenconfig.screens[i].stats;
    }
    RAD_ASSERT(false);
    return screenconfig.screens[0].stats;
}
}}

inline NRadEngine::NRadGame::SR14NetEarnedAward::SR14NetEarnedAward() : name(::NRadEngine::kEmptySymbol), stat(::NRadEngine::kEmptySymbol), score(0) {}

namespace NRadEngine { namespace NRadGame {
static void ExcludePlayerAndAwards(CTable<unsigned __int64> &excludedplrs, const CTableXT<CTableXT<SR14NetEarnedAward>> &plrawards,
                                   const CSimpleTable<unsigned __int64> &plrslots, unsigned __int64 plrslotidx) {
    unsigned __int64 insertidx = (unsigned __int64)-1;
    const unsigned __int64 plr = plrslots[plrslotidx];
    if (excludedplrs.BinarySearch<CompareSimpleTypes<unsigned __int64, unsigned __int64>>(plr, insertidx))
        return;
    excludedplrs.Insert(insertidx, plr);
    for (unsigned __int64 i = 0; i < plrawards[plrslotidx].Used(); ++i) {
        const CSymbol64 name = plrawards[plrslotidx][i].name;
        const int score = plrawards[plrslotidx][i].score;
        CTempArray<CPair<unsigned __int64, unsigned __int64>, 0> awardidxs(plrslots.Used());
        unsigned __int64 awardidxscnt = 0;
        unsigned int betterscorefound = 0;
        for (unsigned __int64 j = 0; j < plrslots.Used() && !betterscorefound; ++j) {
            if (j == plrslotidx)
                continue;
            const CTableXT<SR14NetEarnedAward> &awards = plrawards[j];
            for (unsigned __int64 k = 0; k < awards.Used(); ++k) {
                if (awards[k].name == name) {
                    awardidxs[awardidxscnt++] = CPair<unsigned __int64, unsigned __int64>(k, j);
                    if (awards[k].score > score)
                        betterscorefound = 1;
                    break;
                }
            }
        }
        if (!betterscorefound) {
            for (unsigned __int64 j = 0; j < awardidxscnt; ++j)
                plrawards[awardidxs[j].second].Remove(awardidxs[j].first, 1);
            plrawards[plrslotidx].Remove(i, 1);
            --i;
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ProcessPostMatchStats() {
    RAD_ASSERT(IsServer());
    postmatchawards.topawards.RemoveAll();
    postmatchawards.tierrewards.RemoveAll();
    CThreadData<CStackAllocator, 0> alloc;
    CSimpleTable<unsigned __int64> plrslots(CMemParmsT<unsigned __int64>(15, 0, CThreadData<CStackAllocator, 0>::Instance()));
    for (unsigned __int64 i = 0; i < plrslots.Max(); ++i) {
        if (!ValidPlayer(i))
            continue;
        const SNSUserID userid = netlobby->NSLobby().EntrantUserID(i);
        if (!playerdata[i].profile.Valid()) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "ProcessPostMatchStats: A valid profile was never received for %s - skipping", userid.ToString().Ascii());
            } while (0);
            continue;
        }
        if (userid != playerdata[i].profile.userid) {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "ProcessPostMatchStats: There's been a mix-up between %s and %s - skipping", userid.ToString().Ascii(),
                                    playerdata[i].profile.userid.ToString().Ascii());
            } while (0);
            continue;
        }
        const unsigned short idx = UserIndex(i);
        if (idx == 0xffff)
            continue;
        if (TeamId(idx) == 2)
            continue;
        plrslots.Grow(i);
    }
    if (!plrslots.Used())
        return;
    SendGameStatsToClients();
    for (unsigned __int64 i = 0; i < plrslots.Used(); ++i) {
        unsigned __int64 etrslot = plrslots[i];
        const char *name = netlobby->NSLobby().EntrantDisplayName(etrslot, 1);
        const CUuidString sessionname = netlobby->NSLobby().LobbyId().ToString();
        const auto &db = playerdata[etrslot].delta.matchstats.DB();
        for (unsigned __int64 idx = db.Next((unsigned __int64)-1); idx != (unsigned __int64)-1; idx = db.Next(idx)) {
            const CGameStats::SRec *rec = db.ItemAtIndex(idx);
            if (rec->type == CGameStats::eReal)
                do {
                    NWriteLog::WriteLog(NWriteLog::eInfo, 0, "MATCHSTAT,{%s},%s,%s,%.2f", sessionname.Ascii(), name, rec->name, rec->AsReal());
                } while (0);
            else
                do {
                    NWriteLog::WriteLog(NWriteLog::eInfo, 0, "MATCHSTAT,{%s},%s,%s,%d", sessionname.Ascii(), name, rec->name, rec->AsInt());
                } while (0);
        }
    }
    const SR14NetRewards &curgamerewards = CurrentGameRewards();
    const unsigned __int64 numawards = curgamerewards.awards.Used();
    CTableXT<CTableXT<SR14NetEarnedAward>> plrawards(CMemParmsT<unsigned __int64>(plrslots.Used(), 0, CThreadData<CStackAllocator, 0>::Instance()));
    for (unsigned __int64 i = 0; i < plrslots.Used(); ++i) {
        plrawards.Grow(CTableXT<SR14NetEarnedAward>(CMemParmsT<unsigned __int64>(numawards, 0, CThreadData<CStackAllocator, 0>::Instance())));
        CTableXT<SR14NetEarnedAward> &earnedawards = plrawards.GetLast();
        for (unsigned __int64 j = 0; j < numawards; ++j) {
            const SR14NetAward &award = curgamerewards.awards[j];
            SR14NetEarnedAward earnedaward;
            earnedaward.name = award.name;
            earnedaward.stat = award.stat;
            const SR14NetMatchStats &matchstats = playerdata[plrslots[i]].delta.matchstats;
            RAD_ASSERT(matchstats.Exists(award.stat));
            if (!matchstats.Exists(award.stat))
                continue;
            const CGameStats::EType type = matchstats.TypeOf(award.stat);
            if (type == CGameStats::eReal) {
                float score = matchstats.AsReal(award.stat, 0.0f) * award.multiplier;
                earnedaward.score = CMath::RealToInt32_Round(score);
            } else {
                earnedaward.score = award.multiplier * matchstats.AsInt(award.stat, 0);
            }
            earnedawards.Grow(earnedaward);
            playerdata[plrslots[i]].delta.matchstats.AccumulateScore(earnedaward.score);
        }
        unsigned int swapped = 1;
        while (swapped) {
            swapped = 0;
            for (unsigned __int64 j = 0; j + 1 < earnedawards.Used(); ++j) {
                if (earnedawards[j].score < earnedawards[j + 1].score) {
                    earnedawards.SwapEntries(j, j + 1);
                    swapped = 1;
                }
            }
        }
    }
    __int64 mvpscore = -1;
    unsigned __int64 mvpplr = (unsigned __int64)-1;
    unsigned __int64 mvpplrslotidx = (unsigned __int64)-1;
    for (unsigned __int64 i = 0; i < plrslots.Used(); ++i) {
        __int64 plrscore = playerdata[plrslots[i]].delta.matchstats.Score();
        if (plrscore > mvpscore) {
            mvpscore = plrscore;
            mvpplr = plrslots[i];
            mvpplrslotidx = i;
        }
    }
    RAD_ASSERT(mvpplr != (unsigned __int64)-1);
    CTable<unsigned __int64> excludedplrs(CMemParmsT<unsigned __int64>(plrslots.Used(), 0, CThreadData<CStackAllocator, 0>::Instance()));
    ExcludePlayerAndAwards(excludedplrs, plrawards, plrslots, mvpplrslotidx);
    SR14NetPlayerTopAward mvpaward(RAD_SYM("mvp"), RAD_SYM("score"), mvpscore, mvpplr,
                                   SR14NetUserId((unsigned short)mvpplr, netlobby->NSLobby().EntrantGenIdx(mvpplr)), netlobby->NSLobby().EntrantDisplayName(mvpplr, 1));
    postmatchawards.topawards.Grow(mvpaward);
    for (__int64 i = 0; i < curgamerewards.maxawardsdisplayed; ++i) {
        SR14NetPlayerTopAward best;
        __int64 bestscore = -1;
        unsigned __int64 bestplrslotidx = (unsigned __int64)-1;
        for (unsigned __int64 j = 0; j < plrslots.Used(); ++j) {
            if (excludedplrs.BinarySearch<CompareSimpleTypes<unsigned __int64, unsigned __int64>>(plrslots[j]) != (unsigned __int64)-1)
                continue;
            const CTableXT<SR14NetEarnedAward> &awards = plrawards[j];
            const __int64 myawardscount = awards.Used();
            RAD_ASSERT(myawardscount >= curgamerewards.maxawardsdisplayed - i);
            if (myawardscount < curgamerewards.maxawardsdisplayed - i)
                continue;
            const int score = awards[0].score;
            if (score > bestscore) {
                bestscore = score;
                bestplrslotidx = j;
                best.name = awards[0].name;
                best.stat = awards[0].stat;
                best.plretrslot = plrslots[j];
                best.displayname = netlobby->NSLobby().EntrantDisplayName(best.plretrslot, 1);
                best.userid = SR14NetUserId((unsigned short)best.plretrslot, netlobby->NSLobby().EntrantGenIdx(best.plretrslot));
            }
        }
        if (best.plretrslot == (unsigned __int64)-1)
            continue;
        const SR14NetMatchStats &matchstats = playerdata[best.plretrslot].delta.matchstats;
        const CGameStats::EType type = matchstats.TypeOf(best.stat);
        best.statval = type == CGameStats::eReal ? CMath::RealToInt64_Round(matchstats.AsReal(best.stat, 0.0f)) : matchstats.AsInt(best.stat, 0);
        postmatchawards.topawards.Grow(best);
        ExcludePlayerAndAwards(excludedplrs, plrawards, plrslots, bestplrslotidx);
    }
    SR14NetTopAwardsMsg().Send(*this, SPeer::Mask(4), postmatchawards.topawards);
    if (!netlobby->Private())
        ProcessProfileUpdates(plrslots);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ProcessProfileUpdates(const CSimpleTable<unsigned __int64> &plrslots) {
    RAD_ASSERT(IsServer());
    const SR14NetRewards &curgamerewards = CurrentGameRewards();
    unsigned int tied = 0;
    unsigned short winningteam = 0xffff;
    const unsigned __int64 bluepoints = gameplay->teampoints[0];
    const unsigned __int64 redpoints = gameplay->teampoints[1];
    if (bluepoints > redpoints)
        winningteam = 0;
    else if (redpoints > bluepoints)
        winningteam = 1;
    else
        tied = 1;
    CTempArray<SNSPlayerSkillEntry, 0> skillentries;
    skillentries.Reset(plrslots.Used());
    for (unsigned __int64 i = 0; i < plrslots.Used(); ++i) {
        const unsigned __int64 slot = plrslots[i];
        SR14NetPlayerProfile &delta = playerdata[slot].delta;
        delta.profstats.AccumulateXP(curgamerewards.xprewards.matchcomplete);
        const unsigned short teamid = TeamId(UserIndex(slot));
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "Blue points: %llu, Red points: %llu, user '%s, %s', teamid '%hu'", bluepoints, redpoints,
                                netlobby->NSLobby().EntrantUserID(slot).ToString().Ascii(), netlobby->NSLobby().EntrantDisplayName(slot, 1), teamid);
        } while (0);
        SR14NetProfileStats &profstats = playerdata[slot].profile.profstats;
        if (curgamerewards.gamemode == RAD_SYM("echo_arena")) {
            delta.profstats.AccumulateArenaGamesPlayed(1);
            if (tied) {
                delta.profstats.AccumulateArenaTies(1);
                profstats.ResetCurrentArenaWinStreak();
            } else if (teamid == winningteam) {
                delta.profstats.AccumulateArenaWins(1);
                delta.profstats.AccumulateXP(curgamerewards.xprewards.win);
                delta.profstats.SetCurrentArenaWinStreak(1);
                const int highestwinstreak = profstats.CurrentArenaWinStreak() + 1;
                delta.profstats.SetHighestArenaWinStreak(highestwinstreak);
            } else if (teamid == 1 - winningteam) {
                delta.profstats.AccumulateArenaLosses(1);
                profstats.ResetCurrentArenaWinStreak();
            }
            skillentries[i].loginid = netlobby->NSLobby().EntrantLoginId(slot);
            skillentries[i].userid = netlobby->NSLobby().EntrantUserID(slot);
            skillentries[i].teamidx = teamid;
            delta.profstats.SetPoints(delta.matchstats.Points());
            delta.profstats.SetHighestPoints(delta.matchstats.Points());
            delta.profstats.SetGoals(delta.matchstats.Goals());
            delta.profstats.SetStuns(delta.matchstats.Stuns());
            delta.profstats.SetHighestStuns(delta.matchstats.Stuns());
            delta.profstats.SetBlocks(delta.matchstats.Blocks());
            delta.profstats.SetPunchesReceived(delta.matchstats.PunchesReceived());
            delta.profstats.SetAssists(delta.matchstats.Assists());
            delta.profstats.SetSaves(delta.matchstats.Saves());
            delta.profstats.SetHighestSaves(delta.matchstats.Saves());
            delta.profstats.SetInterceptions(delta.matchstats.Interceptions());
            delta.profstats.SetSteals(delta.matchstats.Steals());
            delta.profstats.SetJoustsWon(delta.matchstats.JoustsWon());
            delta.profstats.SetCatches(delta.matchstats.Catches());
            delta.profstats.SetPasses(delta.matchstats.Passes());
            delta.profstats.SetClears(delta.matchstats.Clears());
            delta.profstats.SetBounceGoals(delta.matchstats.BounceGoals());
            delta.profstats.SetOnePointGoals(delta.matchstats.OnePointGoals());
            delta.profstats.SetTwoPointGoals(delta.matchstats.TwoPointGoals());
            delta.profstats.SetThreePointGoals(delta.matchstats.ThreePointGoals());
            delta.profstats.SetShotsOnGoal(delta.matchstats.ShotsOnGoal());
            delta.profstats.SetShotsOnGoalAgainst(delta.matchstats.ShotsOnGoalAgainst());
            delta.profstats.SetPossessionTime(delta.matchstats.PossessionTime());
            delta.profstats.SetHatTricks(delta.matchstats.HatTricks());
            if (postmatchawards.topawards[0].plretrslot == slot) {
                delta.profstats.AccumulateArenaMVPs(1);
                delta.profstats.AccumulateXP(curgamerewards.xprewards.mvp);
                delta.profstats.SetCurrentArenaMVPStreak(1);
                const int highestmvpstreak = profstats.CurrentArenaMVPStreak() + 1;
                delta.profstats.SetHighestArenaMVPStreak(highestmvpstreak);
            } else {
                profstats.ResetCurrentArenaMVPStreak();
            }
            delta.profstats.SetGoalsPerGame(delta.matchstats.Goals());
            delta.profstats.SetSavesPerGame(delta.matchstats.Saves());
            delta.profstats.SetAssistsPerGame(delta.matchstats.Assists());
            delta.profstats.SetStunsPerGame(delta.matchstats.Stuns());
            delta.profstats.SetAveragePossessionTimePerGame(delta.matchstats.PossessionTime());
            delta.profstats.SetAverageTopSpeedPerGame(delta.matchstats.HighestSpeed());
            delta.profstats.SetAveragePointsPerGame(delta.matchstats.Points());
            const int wins = profstats.ArenaWins() + delta.profstats.ArenaWins();
            const int gamesplayed = profstats.ArenaGamesPlayed() + delta.profstats.ArenaGamesPlayed();
            float pct = gamesplayed > 0 ? wins * 100.0f / gamesplayed : 0.0f;
            delta.profstats.SetArenaWinPercentage(pct);
            const int mvps = profstats.ArenaMVPs() + delta.profstats.ArenaMVPs();
            pct = gamesplayed > 0 ? mvps * 100.0f / gamesplayed : 0.0f;
            delta.profstats.SetArenaMVPPercentage(pct);
            const int goals = profstats.Goals() + delta.profstats.Goals();
            const int shotsongoal = profstats.ShotsOnGoal() + delta.profstats.ShotsOnGoal();
            pct = shotsongoal > 0 ? goals * 100.0f / shotsongoal : 0.0f;
            delta.profstats.SetGoalScorePercentage(pct);
            const int saves = profstats.Saves() + delta.profstats.Saves();
            const int shotsongoalagainst = profstats.ShotsOnGoalAgainst() + delta.profstats.ShotsOnGoalAgainst();
            pct = shotsongoalagainst > 0 ? saves * 100.0f / shotsongoalagainst : 0.0f;
            delta.profstats.SetGoalSavePercentage(pct);
            const int blocks = profstats.Blocks() + delta.profstats.Blocks();
            const int punchesreceived = profstats.PunchesReceived() + delta.profstats.PunchesReceived();
            pct = punchesreceived > 0 ? blocks * 100.0f / punchesreceived : 0.0f;
            delta.profstats.SetBlockPercentage(pct);
        } else {
            do {
                NWriteLog::WriteLog(NWriteLog::eError, 0, "Unknown game mode %s trying to process profile updates", curgamerewards.gamemode.String());
            } while (0);
        }
    }
    SNSProcessSkillUpdates().Send(*tcpbroadcaster, skillentries, winningteam);
    const unsigned __int64 numtiers = curgamerewards.xprewards.tiered.Used();
    CThreadData<CStackAllocator, 0> alloc;
    CTable<unsigned __int64> excludedplrs(CMemParmsT<unsigned __int64>(plrslots.Used(), 0, CThreadData<CStackAllocator, 0>::Instance()));
    for (unsigned __int64 i = 0; i < numtiers; ++i) {
        const SR14NetTieredXPReward &tier = curgamerewards.xprewards.tiered[i];
        for (unsigned __int64 j = 0; j < tier.stats.Used(); ++j) {
            int bestval = -1;
            float bestfval = -1.0f;
            unsigned __int64 bestslot = (unsigned __int64)-1;
            CSymbol64 stat = tier.stats[j];
            for (unsigned __int64 k = 0; k < plrslots.Used(); ++k) {
                if (excludedplrs.BinarySearch<CompareSimpleTypes<unsigned __int64, unsigned __int64>>(plrslots[k]) != (unsigned __int64)-1)
                    continue;
                const SR14NetMatchStats &matchstats = playerdata[plrslots[k]].delta.matchstats;
                RAD_ASSERT(matchstats.Exists(stat));
                if (!matchstats.Exists(stat))
                    continue;
                const CGameStats::EType type = matchstats.TypeOf(stat);
                if (type == CGameStats::eReal) {
                    const float realval = matchstats.AsReal(stat, 0.0f);
                    if (realval > bestfval) {
                        bestfval = realval;
                        bestslot = plrslots[k];
                    }
                } else {
                    const int intval = matchstats.AsInt(stat, 0);
                    if (intval > bestval) {
                        bestval = intval;
                        bestslot = plrslots[k];
                    }
                }
            }
            if (bestval <= 0 && bestfval <= 0.0f)
                continue;
            if (bestslot != (unsigned __int64)-1) {
                SR14NetPlayerTierReward tr;
                tr.plretrslot = bestslot;
                tr.stat = stat;
                tr.tier = tier.name;
                tr.xp = tier.xp;
                postmatchawards.tierrewards.Grow(tr);
                unsigned __int64 insertidx = (unsigned __int64)-1;
                const unsigned int found = excludedplrs.BinarySearch<CompareSimpleTypes<unsigned __int64, unsigned __int64>>(bestslot, insertidx);
                RAD_ASSERT(!found);
                if (!found)
                    excludedplrs.Insert(insertidx, bestslot);
                playerdata[bestslot].delta.profstats.AccumulateXP(tier.xp);
            }
        }
    }
    for (unsigned __int64 i = 0; i < postmatchawards.tierrewards.Used(); ++i) {
        const SR14NetPlayerTierReward &reward = postmatchawards.tierrewards[i];
        SR14NetTierRewardMsg msg;
        msg.reward = reward;
        Broadcast(msg, netlobby->NSLobby().EntrantPeer(reward.plretrslot), CBroadcaster::kReliable);
    }
    const __int64 time = CSysTime::GetTime();
    for (unsigned __int64 i = 0; i < plrslots.Used(); ++i) {
        const unsigned __int64 slot = plrslots[i];
        SR14NetProfileStats &profstats = playerdata[slot].profile.profstats;
        do {
            if (NR14Logger::LoggingLevel() >= eInfo)
                do {
                    NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: Player '%s' pre-process level: %d, xp earned: %d", netlobby->NSLobby().EntrantDisplayName(slot, 1),
                                        profstats.Level(), playerdata[slot].delta.profstats.XP());
                } while (0);
        } while (0);
        playerdata[slot].AccumulateDeltas();
        const int curlevel = profstats.Level();
        if (curlevel >= progression.maxlevel) {
            profstats.ResetXP();
        } else {
            int curxp = profstats.XP();
            const unsigned __int64 maxlvlidx = progression.xpprogression.Used() - 1;
            unsigned __int64 lvlidx = CMath::Clamp((unsigned __int64)(curlevel - 1), (unsigned __int64)0, maxlvlidx);
            while (lvlidx <= maxlvlidx) {
                const int xptonext = progression.xpprogression[lvlidx];
                if (curxp >= xptonext) {
                    profstats.AccumulateLevel(1);
                    curxp -= xptonext;
                    lvlidx = CMath::Max(lvlidx + 1, maxlvlidx);
                } else {
                    break;
                }
            }
            profstats.SetXP(curxp);
        }
        do {
            if (NR14Logger::LoggingLevel() >= eInfo)
                do {
                    NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: Player '%s' post-process level: %d, xp: %d", netlobby->NSLobby().EntrantDisplayName(slot, 1),
                                        profstats.Level(), profstats.XP());
                } while (0);
        } while (0);
        ProcessUnlocks(slot, time);
        UploadProfileStats(slot);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ProcessUnlocks(unsigned __int64 slot, __int64 time) {
    const SR14NetProfileStats &profile = playerdata[slot].profile.profstats;
    SR14NetPlayerUnlocks &plrunlock = playerdata[slot].unlocks;
    const unsigned __int64 numunlocks = unlocks.items.Used();
    CThreadData<CStackAllocator, 0> alloc;
    CTable<CSymbol64> tempunlocks(CMemParmsT<unsigned __int64>(numunlocks, 0, CThreadData<CStackAllocator, 0>::Instance()));
    const __int64 level = profile.Level();
    for (unsigned __int64 i = 0; i < numunlocks; ++i) {
        const SR14NetUnlock &unlock = unlocks.items[i];
        if (level < unlock.prereqs.level)
            continue;
        if (time < unlock.starttime || time > unlock.endtime)
            continue;
        if (!plrunlock.unlocks.Contains(unlock.name))
            tempunlocks.Grow(unlock.name);
    }
    for (unsigned __int64 i = 0; i < tempunlocks.Used(); ++i)
        plrunlock.unlocks.AddUnsorted(tempunlocks[i]);
    plrunlock.unlocks.Sort();
    if (tempunlocks.Used() > 0)
        SR14NetNewUnlocks().Send(*this, netlobby->NSLobby().EntrantPeer(slot), tempunlocks);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::SendGameStatsToClients() {
    RAD_ASSERT(IsServer());
    const CTable<CSymbol64> &stats = CurrentGameScreenStats();
    for (unsigned short teamid = 0; teamid < 2; ++teamid)
        teammatchstats[teamid].Reset();
    for (unsigned short useridx = 0; useridx < NumUsers(); ++useridx) {
        const unsigned __int64 etrslot = EntrantSlot(useridx);
        const unsigned short teamid = TeamId(useridx);
        if (teamid < 2)
            teammatchstats[teamid].Accumulate(playerdata[etrslot].delta.matchstats);
        SR14NetReliableStatUpdate msg;
        msg.etrslot = uint32_(etrslot);
        msg.Send(*this, SPeer::Mask(4), playerdata[etrslot].delta.matchstats, stats);
    }
    for (unsigned __int64 teamidx = 0; teamidx < 2; ++teamidx) {
        SR14NetReliableTeamStatUpdate teammsg;
        teammsg.teamid = uint32_(teamidx);
        teammsg.Send(*this, SPeer::Mask(4), teammatchstats[teamidx], stats);
    }
    gamestatrefresh = 0.0f;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::RequestLeaderboards() {
    if (IsServer() && !VerifyServerLoginConnection()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Login service connection failed, unable to update leaderboards"); } while (0);
        return;
    }
    for (unsigned __int64 i = 0; i < leaderboarddata.leaderboards.Used(); ++i) {
        const SR14NetLeaderboardData &lb = leaderboarddata.leaderboards[i];
        const unsigned __int64 numstats = lb.stats.Used();
        CTempArray<const char *, 0> stats(numstats);
        for (unsigned __int64 j = 0; j < numstats; ++j)
            stats[j] = lb.stats[j].Ascii();
        SNSLeaderboardRequest req;
        if (!IsDedicated()) {
            CTempArray<SNSUserID, 0> userid(1);
            userid[0] = nsuser->UserID();
            req.tag = CSymbol64::Append(lb.name, "_user", 0);
            req.Send(*tcpbroadcaster, lb.keystat.Ascii(), userid.Get(), 1, stats.Get(), numstats);
        }
        if (IsServer()) {
            req.tag = CSymbol64::Append(lb.name, "_global", 0);
            req.ascending = !lb.descending;
            req.stop = lb.count - 1;
            req.Send(*tcpbroadcaster, lb.keystat.Ascii(), stats.Get(), numstats);
        }
    }
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::UpdateLeaderboards(float dt) {
    leaderboardrefresh += dt;
    if (leaderboardrefresh >= leaderboarddata.refreshrate) {
        leaderboardrefresh = 0.0f;
        RequestLeaderboards();
    }
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::UpdateExpressionInfo() {
    UpdateExpressionGameInfo();
    UpdateExpressionUserInfo();
    UpdateExpressionPlayerInfo();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::UpdateExpressionGameInfo() {
    gameinfo.initialized = flags.True(0x800) != 0;
    gameinfo.isserver = IsServer() != 0;
    gameinfo.isdedicatedserver = IsDedicated() != 0;
    gameinfo.ingame = InGame() != 0;
    gameinfo.loggedin = LoggedIn() != 0;
    gameinfo.nonetwork = errstate == eNoNetwork;
    gameinfo.porterror = errstate == ePortError;
    gameinfo.serviceunavailable = errstate == eMatchmakerUnavailable || errstate == eServiceUnavailable;
    gameinfo.loginfailed = errstate == eLoginFailed;
    gameinfo.haslobby = netlobby != 0;
    gameinfo.blueteamcount = nteammembers[0];
    gameinfo.orangeteamcount = nteammembers[1];
    gameinfo.numberofusers = nusers;
    gameinfo.matchisprivate = MatchIsPrivate() != 0;
    gameinfo.matchgametype = MatchGameType();
    gameinfo.matchlevel = MatchLevel();
    gameinfo.serveravailable = serveravailable != 0;
    gameinfo.uierrmsg = uierrmsg;
    gameinfo.servermsg = servermsg.Ascii();
    if (!gameplay)
        return;
    const CR14NetGameplayMT &netgameplay = *gameplay->GetMT();
    if (IsServer()) {
    gameinfo.lastscoreteam = netgameplay.LastScoreTeam();
    gameinfo.lastscorepoints = uint16_(netgameplay.LastScorePointAmount());
    gameinfo.lastgoaltype = (unsigned short)netgameplay.GoalType();
    gameinfo.lastpersontoscore = UserName(netgameplay.LastPersonToScore());
    gameinfo.assistplayername = UserName(netgameplay.AssistUserId());
    gameinfo.lastpersontoscoreuserid = netgameplay.LastPersonToScore().ToSymbol();
    gameinfo.assistplayernameuserid = netgameplay.AssistUserId().ToSymbol();
    gameinfo.discspeed = netgameplay.DiscSpeed();
    gameinfo.distancethrown = netgameplay.DistanceThrown();
        gameinfo.goaltime = netgameplay.GoalTime();
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::UpdateExpressionUserInfo() {
    const unsigned short numusers = NumUsers();
    for (unsigned short i = 0; i < numusers; ++i) {
        const SR14NetUserId userid = UserId(i);
        SR14NetUserInfo &info = userinfo[i];
        SR14NetUserInfo &previnfo = prevuserinfo[i];
        info.valid = true;
        info.username = UserName(userid);
        info.loadout = Loadout(userid);
        info.loadoutnumber = LoadoutNumber(userid);
        info.userslot = UserSlot(userid);
        info.teamslot = TeamSlot(userid);
        info.teamid = TeamId(userid);
        info.iscaptain = IsCaptain(userid);
        info.isghost = IsGhost(userid);
        info.islocal = IsLocalUser(userid);
        info.isremote = IsRemoteUser(userid);
        info.isplayer = IsPlayerUser(userid);
        info.isbot = IsBot(userid);
        info.voipenabled = VoipEnabled(userid);
        info.isdev = IsDev(userid);
        const SR14NetUser &user = users[i];
        CComponentHandle<CR14BodyCS> hbody(game.GameSpaceMT(user.actor.gamespace), user.actor.actor, kEmptySymbol);
        CR14BodyCS::MT *bodycs = hbody.ComponentSystem<CR14BodyCS>();
        info.headpos = bodycs->HelmetTransform(hbody.Component()).T();
        const SR14NetProfileStats &stats = playerdata[users[i].entrantslot].profile.profstats;
        info.level = (unsigned short)stats.Level();
        info.dirty = previnfo.dirty;
        info.ping = previnfo.ping;
        info.dirty = CMemory::Compare(&info, &previnfo, sizeof(SR14NetUserInfo)) != 0;
        info.ping = Ping(userid);
    }
    CMemory::Copy(prevuserinfo, userinfo, sizeof(userinfo));
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::UpdateExpressionPlayerInfo() {
    for (unsigned short i = 0, iused = NumUsers(); i < iused; ++i) {
        const SR14NetUserId userid = UserId(i);
        const SR14NetUser &user = users[i];
        SR14NetPlayerInfo &info = playerinfo[i];
        CncaGameSpace::MT *gs = game.GameSpaceMT(user.actor.gamespace);
        info.userid = userid.ToSymbol();
        CComponentHandle<CR14NetPunchableCS> hpunchable(gs, user.actor.actor, kEmptySymbol);
        const CR14NetPunchableCS::MT *punchablecs = hpunchable.ComponentSystem<CR14NetPunchableCS>();
        const SCompactPoolHandle hpunchablepool = hpunchable.Component();
        info.hit = punchablecs->Hit(hpunchablepool);
        info.stunned = punchablecs->Stunned(hpunchablepool);
        info.invulnerable = punchablecs->Invulnerable(hpunchablepool);
        info.punchedfromlefthand = punchablecs->PunchedFromLeftHand(hpunchablepool);
        info.punchedfromrighthand = punchablecs->PunchedFromRightHand(hpunchablepool);
        info.occluded = punchablecs->Occluded(hpunchablepool);
        info.distancetoplayer = punchablecs->DistanceToPlayer(hpunchablepool);
        info.blocking = punchablecs->Blocking(hpunchablepool);
        info.blockprogresspercent = punchablecs->BlockProgressPercent(hpunchablepool);
        info.timesincelastblockedpunch = punchablecs->TimeSinceLastBlockedPunch(hpunchablepool);
        if (IsRemoteUser(userid)) {
            CComponentHandle<CR14RemotePlayerCS> hremote(gs, user.actor.actor, kEmptySymbol);
            const CR14RemotePlayerCS::MT *rpcs = hremote.ComponentSystem<CR14RemotePlayerCS>();
            const SCompactPoolHandle hremotepool = hremote.Component();
            info.leftpunchheld = rpcs->LeftPunchHeld(hremotepool);
            info.rightpunchheld = rpcs->RightPunchHeld(hremotepool);
            info.boosting = rpcs->Boosting(hremotepool);
            info.braking = rpcs->Braking(hremotepool);
            info.handattachedstaticleft = rpcs->LeftHandAttached(hremotepool);
            info.handattachedstaticright = rpcs->RightHandAttached(hremotepool);
            info.leftthrusting = rpcs->LeftThrusting(hremotepool);
            info.rightthrusting = rpcs->RightThrusting(hremotepool);
            const SR14NetUserId useridleft = rpcs->HoldingOnto(hremotepool, eLeftArm);
            const SR14NetUserId useridright = rpcs->HoldingOnto(hremotepool, eRightArm);
            info.handattachedplayerleft = useridleft != SR14NetUserId::kInvalid;
            info.handattachedplayerright = useridright != SR14NetUserId::kInvalid;
            CComponentHandle<CR14BodyCS> hbody(gs, user.actor.actor, kEmptySymbol);
            const CR14BodyCS::MT *bodycs = hbody.ComponentSystem<CR14BodyCS>();
            const CQuaternion ori = bodycs->LocalHelmetRotation(hbody.Component());
            ori.ToEulerAngles(info.headori.x, info.headori.y, info.headori.z);
            info.headori *= 57.2957802f;
        } else if (IsBot(userid)) {
        } else if (IsLocalUser(userid)) {
            CComponentHandle<CR14NetPunchCS> hpunch(gs, user.actor.actor, kEmptySymbol);
            const CR14NetPunchCS::MT *punchcs = hpunch.ComponentSystem<CR14NetPunchCS>();
            const SCompactPoolHandle hpunchpool = hpunch.Component();
            info.leftpunchheld = punchcs->PunchHeld(hpunchpool, eLeftArm);
            info.rightpunchheld = punchcs->PunchHeld(hpunchpool, eRightArm);
            info.blockcooldownactive = punchcs->BlockCooldownActive(hpunchpool);
            info.blockattemptfailed = punchcs->BlockAttemptFailed(hpunchpool);
            info.blockcooldownpercent = punchcs->BlockCooldownProgressPercent(hpunchpool);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::StripOwnership() {
    if (globalgs && nlocalusers > 0)
        CR14NetTouchInteractCS::StripOwnershipGlobal(globalgs, UserId((unsigned short)0), 1);
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ScheduleStripOwnership() {
    game.RegisterExclusiveUpdate<CR14NetGame, &CR14NetGame::StripOwnership>(this);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::WriteUserInfo(unsigned short useridx) const {
    const unsigned short userslot = UserSlot(useridx);
    const SR14NetUserId userid = UserId(useridx);
    const SActorGUID act = UserActor(useridx);
    if (NR14Logger::LoggingLevel() >= eVerboseInfo) do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tName            : %s", UserName(useridx)); } while (0);
    if (NR14Logger::LoggingLevel() >= eVerboseInfo) do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tNPUserID        : %llu", NSUserId(useridx).accountid); } while (0);
    if (NR14Logger::LoggingLevel() >= eVerboseInfo) do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tUserID          : [%hu, %hu]", userid.slotidx, userid.genidx); } while (0);
    if (NR14Logger::LoggingLevel() >= eVerboseInfo) do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tUserID Symbol   : 0x%llu", (__int64)userid.ToSymbol()); } while (0);
    if (NR14Logger::LoggingLevel() >= eVerboseInfo) do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tUser Index      : %hu", useridx); } while (0);
    if (NR14Logger::LoggingLevel() >= eVerboseInfo) do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tUser Slot       : %hu", userslot); } while (0);
    if (NR14Logger::LoggingLevel() >= eVerboseInfo) do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tTeam Slot       : %hu", TeamSlot(useridx)); } while (0);
    if (NR14Logger::LoggingLevel() >= eVerboseInfo) do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tTeam ID         : %hu", TeamId(useridx)); } while (0);
    if (NR14Logger::LoggingLevel() >= eVerboseInfo) do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tEntrant Slot    : %llu", EntrantSlot(useridx)); } while (0);
    if (NR14Logger::LoggingLevel() >= eVerboseInfo) do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tActor           : [%s %hu, %hu, %hu]", act.gamespace.String(), act.actor.idx, act.actor.poolidx, act.actor.genidx); } while (0);
    if (NR14Logger::LoggingLevel() >= eVerboseInfo) do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tPeer            : %llu", IsServer() ? Peer(useridx) : SPeer::kInvalidPeer); } while (0);
    if (NR14Logger::LoggingLevel() >= eVerboseInfo) do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tIs Captain      : %s", IsCaptain(useridx) ? "true" : "false"); } while (0);
    if (NR14Logger::LoggingLevel() >= eVerboseInfo) do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tIs Ghost        : %s", IsGhost(useridx) ? "true" : "false"); } while (0);
    if (NR14Logger::LoggingLevel() >= eVerboseInfo) do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tIs Bot          : %s", IsBot(useridx) ? "true" : "false"); } while (0);
    if (NR14Logger::LoggingLevel() >= eVerboseInfo) do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tIn VR           : %s", InVR(useridx) ? "true" : "false"); } while (0);
    if (NR14Logger::LoggingLevel() >= eVerboseInfo) do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tVOIP Enabled    : %s", VoipEnabled(useridx) ? "true" : "false"); } while (0);
    if (NR14Logger::LoggingLevel() >= eVerboseInfo) do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: \tIs Dev          : %s", IsDev(useridx) ? "true" : "false"); } while (0);
}
}}

namespace NRadEngine { namespace NRadGame {
CR14NetGame::CR14NetGame(CR14Game &game, unsigned __int64 nsprovider, unsigned __int64 userprovider, unsigned __int64 voipprovider, CFlagsT<unsigned int, 1> flags,
                         const char *usercfgpath)
    : usercfgpath(usercfgpath), nsprovider(nsprovider), userprovider(userprovider), voipprovider(voipprovider), game(game), flags(flags), prevforcedres(0, 0),
      input(&CGlobal<CInputDeviceSet>::Instance()->Gamepad(0)), fspec(static_cast<const char *>(0)), servermsg(CMemParmsT<unsigned __int64>()), sessionalias(CMemParmsT<unsigned __int64>()),
      profilecache(CMemParmsT<unsigned __int64>(0, 256)), profilenextid(0), profilelastrecvid((unsigned __int64)-2) {
    RAD_ASSERT(nsprovider != CNSProvider::kInvalid);
    RAD_ASSERT(userprovider != CNSProvider::kInvalid);
    RAD_ASSERT(voipprovider != CNSProvider::kInvalid);
    for (unsigned short i = 0; i < 15; ++i) {
        useridtoindex[i].slotidx = users[i].userslot = i;
    }
    prevvoipchannelmask = kVoipEnabled ? 0xffffffff : 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14NetGame::Initialize(const SUuid &startlobbyid) {
    this->startlobbyid = startlobbyid;
    return Initialize();
}
int CR14NetGame::Initialize(CSymbol64 startlobbyop, CSysNet::TIpv4Addr startlobbyip, CSysNet::TPort startlobbyport, unsigned short startlobbyteam) {
    this->startlobbyop = startlobbyop;
    this->startlobbyport = startlobbyport ? startlobbyport : CSysNet::TPort(6792);
    this->startlobbyip = startlobbyip != CSysNet::TIpv4Addr("127.0.0.1") ? startlobbyip : CSysNet::LocalHost(this->startlobbyport).Ipv4Addr();
    this->startlobbyteam = startlobbyteam;
    return Initialize();
}
int CR14NetGame::Initialize() {
    RAD_RETURN_ON_ERROR(LoadLocalConfig());
    errstate = eNoErrState;
    nettimer.RememberMicroSeconds();
    CVR::SetHUDVisible(0);
    CGRenderConfig::SetEnableAutoExposure(0);
    prevforcedres = CGRenderConfig::ForcedUIResolution();
    CGRenderConfig::SetForcedUIResolution(C2iVector(0x600, 0x360));
    methodqueue.Initialize(kNetGameMaxDeferredMethodCalls, kNetGameMaxDeferredMethodQueueSize, CMemoryContext::System());
    broadcaster = RAD_NEW(CBroadcaster);
    tcpbroadcaster = RAD_NEW(CTcpBroadcaster);
    tcpbroadcaster->InitializeClient();
    RAD_RETURN_ON_ERROR(InitNet());
    game.LoadSettings(1);
    if (!IsDedicated()) {
        social = CNSProvider::Social(nsprovider);
        if (social) {
            RAD_RETURN_ON_ERROR(social->Initialize(15));
            CNSISocial::SCallbacks cbs;
            cbs.joinerrorcb = {this, &CR14NetGame::PartyJoinErrorCB};
            cbs.memberjoinedcb = {this, &CR14NetGame::PartyMemberJoinedCB};
            cbs.memberleftcb = {this, &CR14NetGame::PartyMemberLeftCB};
            social->SetCallbacks(cbs);
        }
    }
    flags.SetTo(0x200, kEnableFrisbeeMenuOnStartup != 0);
    const unsigned int novr = game.NoVR();
    if (IsDedicated())
        netlobby = RAD_NEW(CR14NetDedicatedLobby)(*this);
    else
        netlobby = RAD_NEW(CR14NetClientLobby)(*this, profileview);
    if (!IsDedicated()) {
        input.SetDevice(&CGlobal<CInputDeviceSet>(nullptr)->Gamepad(0), 0);
        if (!novr)
            input.AddDevice(&CGlobal<CInputDeviceSet>(nullptr)->MotionController(0));
    }
    ResetPlayerData();
    flags.Set(0x800);
    serverping = 0.0f;
    if (!IsDedicated())
        EstablishConnections();
    else
        SwitchTo(eLoadingGlobal);
    localconnstats.packetlossratio = 0.0f;
    localconnstats.predictionoffset = 0;
    localconnstats.servertime = 0;
    localconnstats.pendingserverdelta = 0;
    for (unsigned __int64 i = 0; i < 15; ++i) {
        clientplayerconnstats[i].peertime = 0;
        clientplayerconnstats[i].pendingpeerdelta = 0;
        clientplayerconnstats[i].adjforwardcount = 0;
        clientplayerconnstats[i].adjbackcount = 0;
        clientplayerconnstats[i].totalforwardadj = 0;
        clientplayerconnstats[i].totalbackadj = 0;
        clientplayerconnstats[i].lasttimerecvd = 0;
    }
    for (unsigned __int64 i = 0; i < 15; ++i)
        serverplayerconnstats[i].clienttime = 0;
    serverframembid = AllocMailboxRange(kMaxBoxCycleSize);
    clientresponsembid = AllocMailboxRange(kMaxBoxCycleSize * 15);
    userpingestmbid = AllocMailboxRange(kMaxBoxCycleSize * 15);
    profilenextid = 0;
    profilelastrecvid = (unsigned __int64)-2;
    if (IsServer())
        sessiondata.SetString("game_status", "pre_match");
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14NetGame::Shutdown() {
    flags.Clear(0x800);
    SaveConductSettingsToJson();
    if (globalgs)
        globalgs->MethodQueue().SetInvokeImmediate();
    if (mapgs)
        mapgs->MethodQueue().SetInvokeImmediate();
    LeaveGame(0);
    if (netlobby) {
        RAD_DELETE(netlobby);
        netlobby = 0;
    }
    if (social)
        social->Shutdown();
    if (nsuser) {
        CNSProvider::Logout(nsuser->UserID());
        CNSProvider::DeleteUser(userprovider, LocalUserID(0));
        nsuser = 0;
    }
    Disconnect();
    if (serverframembid != (unsigned __int64)-1) {
        FreeMailboxRange(serverframembid, kMaxBoxCycleSize);
        serverframembid = (unsigned __int64)-1;
    }
    if (clientresponsembid != (unsigned __int64)-1) {
        FreeMailboxRange(clientresponsembid, kMaxBoxCycleSize * 15);
        clientresponsembid = (unsigned __int64)-1;
    }
    if (userpingestmbid != (unsigned __int64)-1) {
        FreeMailboxRange(userpingestmbid, kMaxBoxCycleSize * 15);
        userpingestmbid = (unsigned __int64)-1;
    }
    if (gameplay) {
        RAD_DELETE(gameplay);
        gameplay = 0;
    }
    if (menugs) {
        game.DestroyGameSpace(menugs, 1);
        menugs = 0;
    }
    if (globalgs) {
        game.DestroyGameSpace(globalgs, 1);
        UnloadCustomizeTextures();
        UnloadSwatchTextures();
        globalgs = 0;
    }
    if (replicatedvars) {
        FreeMailboxRange(replackmailboxid, kMaxBoxCycleSize * 15);
        FreeMailboxRange(repldeltamailboxid, kMaxBoxCycleSize * 15);
        RAD_DELETE(replicatedvars);
        replicatedvars = 0;
    }
    R14MP::ShutdownSettings();
    CR14PlayerNavCS::InitializeTweaks();
    mailboxids.FreeAll();
    mailboxids.Reset();
    NR14Logger::Shutdown();
    broadcaster->UnlistenAll(this);
    RAD_DELETE(broadcaster);
    broadcaster = 0;
    tcpbroadcaster->UnlistenAll(this);
    RAD_DELETE(tcpbroadcaster);
    tcpbroadcaster = 0;
    methodqueue.Shutdown();
    flags.Clear(0x4000);
    CVR::SetHUDVisible(1);
    CGRenderConfig::SetEnableAutoExposure(1);
    CGRenderConfig::SetForcedUIResolution(prevforcedres);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {

int CR14NetGame::InitializeStatusQueries() {
    RAD_RETURN_ON_ERROR(LoadLocalConfig());
    RAD_RETURN_ON_ERROR(CSysHttp::Initialize());
    httpinitialized = 1;
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ShutdownStatusQueries() {
    CSysHttp::Shutdown();
    httpinitialized = 0;
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::BeginStatusQueries() { statusrefreshtimer = 0.0f; }
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::EndStatusQueries() { statusrefreshtimer = std::numeric_limits<float>::infinity(); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::RefreshStatusQueries() {
    if (!httpinitialized)
        return;
    if (statusrefreshtimer != std::numeric_limits<float>::infinity()) {
        statusrefreshtimer -= CGlobal<CClock>(nullptr)->TimeDelta();
        if (statusrefreshtimer <= 0.0f) {
            statusrefreshtimer = kRefreshTime;
            if (OutputError(statusreq.Create("https://api.readyatdawn.com", CSysHttp::eGet,
                                             MakeTStrPrintF<512>("status/serverdb?env=%s&projectid=rad14", EnvironmentId()).Ascii()), NWriteLog::eError) ||
                OutputError(statusreq.Perform(), NWriteLog::eError)) {
                serveravailable = 1;
                servermsg = "";
            } else {
                statusreqinprogress = 1;
            }
        }
    }
    if (statusreqinprogress && statusreq.ResponseReady()) {
        statusreqinprogress = 0;
        if (statusreq.StatusSuccess()) {
            CJson statusresp;
            OutputError(statusreq.ReadResponse(statusresp), NWriteLog::eError);
            serveravailable = statusresp.Boolean("available", 0, 0);
            servermsg = statusresp.TString("message", "", 0);
        } else {
            CString statusline = CMemParmsT<unsigned __int64>();
            statusline.SetAllocator(CThreadData<CStackAllocator, 0>::Instance_());
            statusreq.StatusLine(statusline);
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Server status query failed: %s", statusline.Ascii()); } while (0);
        }
    }
}
}}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::StatusQueriesEnabled() const { return statusrefreshtimer != std::numeric_limits<float>::infinity(); }
}}
namespace NRadEngine {
SPeer NRadGame::CR14NetGame::Peer(SActorGUID useractor) const {
    for (unsigned short i = 0; i < nusers; ++i) {
        if (UserActor(i) == useractor) return Peer(i);
    }
    return SPeer::kInvalidPeer;
}
}
namespace NRadEngine { namespace NRadGame {
unsigned short CR14NetGame::Ping(unsigned short useridx) const {
    const unsigned __int64 etrslot = EntrantSlot(useridx);
    return netlobby->NSLobby().EntrantPing(etrslot);
}
}}
namespace NRadEngine { namespace NRadGame {
CSymbol64 CR14NetGame::MatchLevel() const { return netlobby ? netlobby->Level() : kEmptySymbol; }
}}
namespace NRadEngine { namespace NRadGame {
const char *CR14NetGame::ServerMessage() const { return servermsg.Ascii(); }
}}
namespace NRadEngine { namespace NRadGame {
CBroadcaster &CR14NetGame::Broadcaster() { RAD_ASSERT(broadcaster != nullptr); return *broadcaster; }
}}
namespace NRadEngine { namespace NRadGame {
const CBroadcaster &CR14NetGame::Broadcaster() const { RAD_ASSERT(broadcaster != nullptr); return *broadcaster; }
}}
namespace NRadEngine { namespace NRadGame {
CNSUser &CR14NetGame::NSUser() { return *nsuser; }
}}
namespace NRadEngine {
CncaGameSpace::MT *NRadGame::CR14NetGame::GlobalGameSpaceMT() { return (CncaGameSpace::MT *)globalgs; }
}

namespace NRadEngine { namespace NRadGame {
SPeer CR14NetGame::Server() const { return IsServer() ? SPeer::kSelf : netlobby->NSLobby().HostPeer(); }
}}

namespace NRadEngine { namespace NRadGame {
SR14NetUserId CR14NetGame::UserId(SPeer peer) const {
    RAD_ASSERT(IsServer());
    for (unsigned short i = 0; i < nusers; ++i) {
        if (Peer(i) == peer)
            return UserId(i);
    }
    return SR14NetUserId::kInvalid;
}
}}

namespace NRadEngine { namespace NRadGame {
SR14NetUserId CR14NetGame::UserId(SActorGUID actor) const {
    for (unsigned short i = 0; i < nusers; ++i) {
        if (UserActor(i) == actor)
            return UserId(i);
    }
    return SR14NetUserId::kInvalid;
}
}}

namespace NRadEngine { namespace NRadGame {
SR14NetUserId CR14NetGame::UserId(unsigned short teamid, unsigned short teamslot) const {
    for (unsigned short i = 0; i < nusers; ++i) {
        if (TeamId(i) == teamid && TeamSlot(i) == teamslot)
            return UserId(i);
    }
    return SR14NetUserId::kInvalid;
}
}}
namespace NRadEngine { namespace NRadGame {
SNSUserID CR14NetGame::NSUserId(unsigned short useridx) const { return netlobby->NSLobby().EntrantUserID(EntrantSlot(useridx)); }
}}

namespace NRadEngine { namespace NRadGame {
const char *CR14NetGame::UserName(unsigned short idx) const {
    const unsigned __int64 slot = EntrantSlot(idx);
    return slot == (unsigned __int64)-1 ? "Unknown" : netlobby->NSLobby().EntrantDisplayName(slot, 1);
}
}}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::InVR(unsigned short useridx) const { return netlobby->NSLobby().EntrantBoolean(EntrantSlot(useridx), "user|invr", 0); }
}}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::VoipEnabled(unsigned short useridx) const { return netlobby->NSLobby().EntrantBoolean(EntrantSlot(useridx), "user|voip|enabled", 0); }
}}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::VoipChannelMask(unsigned short useridx) const { return netlobby->NSLobby().EntrantInt(EntrantSlot(useridx), "user|voip|channelmask", 0); }
}}
namespace NRadEngine { namespace NRadGame {
CSymbol64 CR14NetGame::Loadout(unsigned short useridx) const { return netlobby->NSLobby().EntrantSymbol(EntrantSlot(useridx), "user|loadout", kEmptySymbol); }
}}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::IsDev(unsigned short useridx) const { return netlobby->NSLobby().EntrantBoolean(EntrantSlot(useridx), "user|isdev", 0); }
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::InParty(unsigned short useridx) const {
    if (useridx < nlocalusers)
        return 1;
    if (useridx < nusers && social)
        return social->IsMember(netlobby->NSLobby().EntrantAccountID(EntrantSlot(useridx)));
    return 0;
}
}}
namespace NRadEngine {
NRadGame::SR14NetUserId NRadGame::CR14NetGame::TeamCaptain(unsigned short teamid) const {
    for (unsigned short i = 0; i < nusers; ++i) {
        if (TeamId(i) == teamid && users[i].iscaptain) return UserId(i);
    }
    return SR14NetUserId::kInvalid;
}
}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::VoipCanTalk(SR14NetUserId from, SR14NetUserId to) const {
    const unsigned int mask = VoipChannelMask(to);
    const unsigned int slot = uint32_(EntrantSlot(from));
    return (mask & (1u << slot)) != 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::VoipMuteUser(SR14NetUserId user, unsigned int mute) {
    if (user == SR14NetUserId::kInvalid)
        return;
    const unsigned int slot = uint32_(EntrantSlot(user));
    unsigned int mask = prevvoipchannelmask;
    if (mute)
        mask &= ~(1 << slot);
    else
        mask |= 1 << slot;
    SetVoipChannelMask(mask);
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::VoipMuteAll() { SetVoipChannelMask(0); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::VoipUnmuteAll() {
    SetVoipChannelMask(0xffffffff);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::SetVoipEnabled(unsigned __int64 slot, unsigned int enabled) {
    netlobby->NSLobby().SetEntrantBoolean(slot, "user|voip|enabled", enabled);
}
}}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::VoipAllMuted(const SR14NetUserId &userid) const {
    if (IsDedicated())
        return 0;
    return !netlobby->NSLobby().EntrantInt(EntrantSlot(userid), "user|voip|channelmask", 0);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::GhostPlayer(SR14NetUserId userid, unsigned int ghost) {
    const unsigned short useridx = UserIndex(userid);
    if (useridx == 0xffff)
        return;
    const unsigned int isghost = IsGhost(useridx);
    if (ghost == isghost)
        return;
    if (!IsRemoteUser(useridx))
        return;
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: User '%s' is being %s", UserName(useridx), ghost ? "ghosted" : "unghosted");
        } while (0);
    const SActorGUID actor = UserActor(useridx);
    CncaGameSpace *gs = game.GameSpace(actor.gamespace);
    if (ghost) {
        gs->DisableActor(actor.actor);
        users[useridx].isghost = 1;
    } else {
        gs->EnableActor(actor.actor);
        users[useridx].isghost = 0;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::SaveConductSettingsLocally() {
    if (IsDedicated())
        return;
    for (unsigned short useridx = 0; useridx < nusers; ++useridx) {
        const SR14NetUserId userid = UserId(users[useridx].teamid, users[useridx].teamslot);
        if (IsLocalUser(useridx)) {
            conductsettings.selfmuted = !VoipEnabled(useridx);
            conductsettings.allmuted = VoipAllMuted(userid);
            continue;
        }
        const unsigned int usermuted = !VoipCanTalk(userid, UserId());
        unsigned int savesettings = IsGhost(useridx) || usermuted;
        const CSymbol64 username = TmpSym(UserName(useridx));
        for (unsigned __int64 i = 0; i < conductsettings.table.Used(); ++i) {
            if (conductsettings.table[i].username == username) {
                if (savesettings) {
                    conductsettings.table[i].muted = usermuted;
                    conductsettings.table[i].ghost = IsGhost(useridx);
                } else {
                    conductsettings.table.SwapEntries(i, conductsettings.table.Used() - 1);
                    conductsettings.table.RemoveLast();
                }
                savesettings = 0;
                break;
            }
        }
        if (savesettings) {
            SR14UserConductSetting userconductsettings;
            userconductsettings.username = username;
            userconductsettings.muted = usermuted;
            userconductsettings.ghost = IsGhost(useridx);
            conductsettings.table.Grow(userconductsettings);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::SaveConductSettingsToJson() {
    if (IsDedicated())
        return;
    SaveConductSettingsLocally();
    CJson json;
    OutputError(conductsettings.ToJson(json, ""), NWriteLog::eError);
    CFixedStringT<512> fname;
    GetConductSettingsPath(fname);
    OutputError(json.EncodeTo(CFileSp(fname), 1, 1), NWriteLog::eError);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::LoadConductSettingsFromJson() {
    if (IsDedicated())
        return;
    CJson json;
    CFixedStringT<512> fname;
    GetConductSettingsPath(fname);
    {
        CSuppressErrorBreakSelect s(1);
        if (OutputError(json.DecodeFrom(CFileSp(fname), 1), NWriteLog::eError)) {
            do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Error opening %s. Ignore if first time running.", "conduct.json"); } while (0);
            return;
        }
    }
    OutputError(conductsettings.FromJson(json, ""), NWriteLog::eError);
    LoadConductSettingsLocally();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::LoadConductSettingsLocally() {
    if (IsDedicated())
        return;
    if (NumLocalUsers() > 0) {
        if (conductsettings.allmuted)
            VoipMuteAll();
        if (conductsettings.selfmuted)
            VoipMuteUser(UserId(), 1);
    }
    for (unsigned short useridx = 0; useridx < nusers; ++useridx) {
        for (unsigned __int64 i = 0; i < conductsettings.table.Used(); ++i) {
            if (conductsettings.table[i].username == TmpSym(UserName(useridx))) {
                if (conductsettings.table[i].muted)
                    VoipMuteUser(UserId(useridx), 1);
                if (conductsettings.table[i].ghost)
                    GhostPlayer(UserId(useridx), 1);
            }
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::GetConductSettingsPath(CFixedStringT<512> &fname) {
    CFixedStringT<512> appdata;
    CSysInfo::GetLocalAppDataDirectory(appdata);
    fname.SPrintF("%s/RAD/LoneEcho/%s", appdata.Ascii(), "conduct.json");
}
}}
namespace NRadEngine { namespace NRadGame {
CR14NetGameplayMT &CR14NetGame::GameplayMT() { return *gameplay->GetMT(); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::SetVoipChannelMask(unsigned int mask) {
    if (mask == prevvoipchannelmask || IsDedicated())
        return;
    if (netlobby->NSLobby().ValidEntrant(EntrantSlot()))
        netlobby->NSLobby().SetEntrantInt(EntrantSlot(), "user|voip|channelmask", mask);
    prevvoipchannelmask = mask;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::BeginLogin() {
    if (state > 0)
        Logout();
    nsuser = CNSProvider::CreateUser(userprovider, 0);
    if (nsuser->LoginInfoRequired()) {
        uiprofile = uipassword = "";
        SwitchTo(eLoginPrompt);
    } else {
        flags.Clear(8);
        Login();
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::Login() {
    RegisterLoginCallbacks();
    nsuser->RequestLogin();
    SwitchTo(eLoggingIn);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::LeaveGame(unsigned int joinqueued) {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: R14NetGame::LeaveGame()");
        } while (0);
    RemoveAllUsers();
    if (netlobby)
        netlobby->EndLobby(joinqueued);
    if (mapgs)
        game.DestroyGameSpace(mapgs, 1);
    dummyemote.unlockidx = (unsigned __int64)-1;
    mapgs = nullptr;
    if (globalgs)
        game.DisableGameSpace(globalgs);
    CncaGameSpace *ingamemenu = game.GameSpace(RAD_SYM("mnu_master_mp_ingame"));
    if (ingamemenu)
        game.DisableGameSpace(ingamemenu);
    CncaGameSpace *mainmenu = game.GameSpace(RAD_SYM("mnu_master"));
    if (mainmenu)
        game.EnableGameSpace(mainmenu);
    SwitchTo(eIdle);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ReturnToLobby() {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: Return to lobby");
        } while (0);
    if (PartyIsHost()) {
        if (state == eInGame) {
            LeaveGame(0);
            SwitchTo(eLobby);
        } else {
            static_cast<CR14NetClientLobby *>(netlobby)->RequestFindSocialLobby();
        }
    } else {
        flags.Set(0x20000);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ScheduleReturnToLobby() {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: Scheduling return to lobby");
        } while (0);
    game.RegisterExclusiveUpdate<CR14NetGame, &CR14NetGame::ReturnToLobby>(this);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::LeaveForMatch() {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: Leave For Match"); } while (0);
    RAD_ASSERT(!IsDedicated());
    LeaveGame(1);
    static_cast<CR14NetClientLobby *>(netlobby)->JoinFoundLobby();
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ScheduleLeaveForMatch() {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: Scheduling leave for match");
        } while (0);
    game.RegisterExclusiveUpdate<CR14NetGame, &CR14NetGame::LeaveForMatch>(this);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::JoinPartyLobby() {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: Join Party Lobby");
        } while (0);
    if (InPartyLobby() || !SafeToFollowParty())
        return;
    if (state == eInGame && flags.True(0x20000)) {
        LeaveGame(0);
        SwitchTo(eLobby);
    } else if (PartyInLobby()) {
        const unsigned int join = state != eInGame;
        static_cast<CR14NetClientLobby *>(netlobby)->JoinLobby(social->LobbyId(), join);
        if (!join)
            globalgs->SendComponentEventGlobal(RAD_SYM("event_mpl_interface_joiningparty"), SActor(), kEmptySymbol);
    }
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ScheduleJoinPartyLobby() {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: Scheduling party lobby join");
        } while (0);
    game.RegisterExclusiveUpdate<CR14NetGame, &CR14NetGame::JoinPartyLobby>(this);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::Logout() {
    if (NR14Logger::LoggingLevel() >= eInfo)
        do {
            NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: Logout");
        } while (0);
    LeaveGame(0);
    if (gameplay)
        gameplay->Shutdown();
    if (menugs) {
        game.DestroyGameSpace(menugs, 1);
        menugs = 0;
    }
    if (globalgs) {
        game.DestroyGameSpace(globalgs, 1);
        UnloadCustomizeTextures();
        UnloadSwatchTextures();
        globalgs = 0;
    }
    if (nsuser) {
        if (social)
            social->RemoveMember(nsuser->LocalID());
        CNSProvider::Logout(nsuser->UserID());
        CNSProvider::DeleteUser(userprovider, LocalUserID(0));
        nsuser = 0;
    }
    SwitchTo(eLoggedOut);
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::Disconnect() {
    if (!IsDedicated())
        Logout();
    CNSProvider::DisconnectLogin();
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ScheduleQuitOnError() { game.RegisterExclusiveUpdate<CR14NetGame, &CR14NetGame::ExclusiveQuitOnError>(this); }
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::SetErrorMessage(const char *errmsg) { uierrmsg = errmsg; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::OnLevelLoad(CncaGameSpace *gs) {
    if (gs == globalgs) {
        hplayernav.Find(gs->GetMT(), CR14Utils::kActorIDPlayer, kEmptySymbol);
        gameplay->RegisterEvents();
        if (IsDedicated() && hplayernav.Valid())
            globalgs->DisableActor(hplayernav.Actor());
        LoadCustomizeTextures();
        LoadSwatchTextures();
        LoadConductSettingsFromJson();
    } else {
        LoadConductSettingsLocally();
    }
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::OnLevelUnload(CncaGameSpace *gs) {
    if (gs == globalgs) {
        UnloadCustomizeTextures();
        UnloadSwatchTextures();
    }
    SaveConductSettingsLocally();
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned __int64 CR14NetGame::PeerTime(SR14NetUserId userid) const {
    if (userid == SR14NetUserId::kInvalid) {
        if (IsServer())
            return FrameTimeStampMicroSeconds();
        return localconnstats.servertime;
    }
    const unsigned __int64 slot = EntrantSlot(userid);
    if (slot == (unsigned __int64)-1)
        return 0;
    return clientplayerconnstats[slot].peertime;
}
}}
namespace NRadEngine { namespace NRadGame {
float CR14NetGame::Real(CSymbol64 name) const {
    CSpinLocker lock_(const_cast<CSpinLockPtr &>(repllock), 0, 1);
    return replicatedvars->GetValue<float>(name);
}
}}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::Flag(CSymbol64 name) const {
    CSpinLocker lock_(const_cast<CSpinLockPtr &>(repllock), 0, 1);
    return replicatedvars->GetValue<unsigned char>(name);
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14NetGame::Int(CSymbol64 name) const {
    CSpinLocker locker(*repllock, 0, 1);
    if (replicatedvars)
        return replicatedvars->GetValue<int>(name);
    do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Unable to get the int '%s' as mutliplayer has not been initialized.", name.String()); } while (0);
    return -1;
}
}}
namespace NRadEngine { namespace NRadGame {
CSymbol64 CR14NetGame::Symbol(CSymbol64 name) const {
    CSpinLocker lock_(const_cast<CSpinLockPtr &>(repllock), 0, 1);
    return CSymbol64(replicatedvars->GetValue<__int64>(name));
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::SetReal(CSymbol64 name, float value) {
    CSpinLocker lock_(repllock, 0, 1);
    replicatedvars->SetValue(name, value, 0.0f, -1.0f);
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::SetFlag(CSymbol64 name, unsigned int value) {
    CSpinLocker lock_(repllock, 0, 1);
    replicatedvars->SetValue<unsigned char>(name, (unsigned char)value, 0.0f, -1.0f);
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::SetInt(CSymbol64 name, int value) {
    CSpinLocker lock_(repllock, 0, 1);
    replicatedvars->SetValue(name, value, 0.0f, -1.0f);
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::SetSymbol(CSymbol64 name, CSymbol64 value, float lifetime) {
    CSpinLocker lock_(repllock, 0, 1);
    replicatedvars->SetValue<__int64>(name, value, 0.0f, lifetime);
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::RemoveVar(CSymbol64 name) {
    CSpinLocker lock_(repllock, 0, 1);
    replicatedvars->RemoveVariable(name);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::UpdateBefore() {
    if (!Initialized()) {
        UpdateExpressionInfo();
        return;
    }
    if (flags.True(0x4000)) {
        methodqueue.ClearInvokeImmediate();
        flags.Clear(0x4000);
    }
    const unsigned __int64 prevtimestamp = frametimestamp;
    frametimestamp = nettimer.DeltaMicroSeconds();
    if (kUseSimTimeForNetTime)
        frametimestamp = CGlobal<CClock>(nullptr)->TotalTime();
    const unsigned __int64 delta = frametimestamp - prevtimestamp;
    if (!IsDedicated()) {
        const float adjustrate = 1.0f;
        if (localconnstats.servertime != 0) {
            localconnstats.servertime += delta;
            const __int64 adjust = (__int64)((float)localconnstats.pendingserverdelta * adjustrate);
            localconnstats.pendingserverdelta -= adjust;
            localconnstats.servertime += adjust;
        }
        for (unsigned short i = 0; i < 15; ++i) {
            if (!netlobby->NSLobby().ValidEntrant(i))
                continue;
            SR14ClientPlayerConnStats &stats = clientplayerconnstats[i];
            if (stats.peertime == 0)
                continue;
            stats.peertime += delta;
            const __int64 adjust = (__int64)((float)stats.pendingpeerdelta * adjustrate);
            stats.pendingpeerdelta -= adjust;
            stats.peertime += adjust;
            if (kEnableTimeSyncDebug) {
                if (adjust > 0) {
                    ++stats.adjforwardcount;
                    stats.totalforwardadj += adjust;
                } else if (adjust < 0) {
                    ++stats.adjbackcount;
                    stats.totalbackadj += CMath::Abs(adjust);
                }
                if (game.FrameCount() % kTimeSyncDebugInterval == 0)
                    do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "TimeSync: %s fwd adj %lld %lld back adj %lld %lld", UserName(UserIndex((unsigned __int64)i)), stats.adjforwardcount, stats.adjforwardcount > 0 ? stats.totalforwardadj / stats.adjforwardcount : 0, stats.adjbackcount, stats.adjbackcount > 0 ? stats.totalbackadj / stats.adjbackcount : 0); } while (0);
            }
        }
    }
    const float dt = CGlobal<CClock>(nullptr)->TimeDelta();
    input.Refresh(CGlobal<CClock>(nullptr)->RealTimeDeltaUs());
    if (social) {
        CNSISocial::SUpdateParameters params;
        params.allowrecovery = state >= 0 && errstate == eNoErrState && (game.NoVR() || CVR::WearingHeadset());
        social->Update(params);
    }
    unsigned int globalimmediate = 0;
    unsigned int mapimmediate = 0;
    if (globalgs) {
        globalgs->MethodQueue().SetInvokeImmediate();
        globalimmediate = 1;
    }
    if (mapgs) {
        mapgs->MethodQueue().SetInvokeImmediate();
        mapimmediate = 1;
    }
    if (broadcaster->Initialized())
        broadcaster->Update();
    if (tcpbroadcaster->Initialized())
        tcpbroadcaster->Update(dt);
    const unsigned __int64 numnsusers = CNSProvider::NumUsers();
    for (unsigned __int64 i = 0; i < numnsusers; ++i)
        CNSProvider::UserByIndex(i)->Update();
    netlobby->Update(dt);
    if (globalgs && globalimmediate)
        globalgs->MethodQueue().ClearInvokeImmediate();
    if (mapgs && mapimmediate)
        mapgs->MethodQueue().ClearInvokeImmediate();
    if (IsServer()) {
        const unsigned __int64 packetsize = replicatedvars->ComputeDeltaPacketSize();
        if (packetsize > 0) {
            CAllocator *alloc = CThreadData<CStackAllocator, 0>::Instance();
            void *packet = alloc->Alloc(packetsize);
            replicatedvars->GenerateDeltaPacket(packet, packetsize);
            SR14NetReplicatedDeltaUnreliableVars msg;
            msg.framenum = replicatedvars->ServerFrame();
            unsigned __int64 mailbox = repldeltamailboxid;
            if (kEnableMailboxCycling) {
                const unsigned __int64 mailboxcyle = game.FrameCount() % kMaxBoxCycleSize;
                mailbox += mailboxcyle * 15;
            }
            unsigned __int64 peerbox = 0;
            for (unsigned short i = 0; i < 15; ++i) {
                if (!netlobby->NSLobby().ValidEntrant(i))
                    continue;
                SR14NetUserId userid = UserId(UserIndex((unsigned __int64)i));
                const SPeer peer = Peer(userid);
                const unsigned int clientid = userid.ToUint32();
                if (replicatedvars->ClientConnected(clientid))
                    Broadcast(msg, packet, packetsize, peer, mailbox + peerbox);
                ++peerbox;
            }
            alloc->Free(packet);
        }
        replicatedvars->Update(dt);
        if (state == eInGame && flags.True(0x1000)) {
            gamestatrefresh += dt;
            if (gamestatrefresh >= 3.0f)
                SendGameStatsToClients();
        }
        if (state == eInGame && netlobby->GameType() != RAD_SYM("social")) {
            putsessiontimer -= dt;
            if (putsessionstatus == EPutSessionStatus::ePending && putsessionreq.ResponseReady()) {
                if (putsessionreq.StatusSuccess()) {
                    putsessionstatus = EPutSessionStatus::eIdle;
                } else {
                    unsigned __int64 httpcode;
                    if (OutputError(putsessionreq.StatusCode(httpcode), NWriteLog::eError)) {
                        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Put session request failed"); } while (0);
                        putsessionstatus = EPutSessionStatus::eFailed;
                    } else if (httpcode != 500 && (httpcode < 502 || httpcode > 504)) {
                        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Put session request failed: %llu - %s", httpcode, putsessionreq.StatusLine().Ascii()); } while (0);
                        putsessionstatus = EPutSessionStatus::eFailed;
                    } else {
                        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Put session request retrying: %llu - %s", httpcode, putsessionreq.StatusLine().Ascii()); } while (0);
                        putsessionstatus = EPutSessionStatus::eIdle;
                        putsessiontimer = putsessioninterval;
                    }
                }
            }
            if (putsessionstatus == EPutSessionStatus::eIdle && putsessiontimer <= 0.0f) {
                const CUuidString sessionid = netlobby->NSLobby().LobbyId().ToString();
                const CSymbol64 gamestate = Symbol(RAD_SYM("game_state"));
                const float gametimer = Real(RAD_SYM("game_timer"));
                const SR14NetUserId ownerid = gameplay->OwnerId();
                sessiondata.Clear("");
                sessiondata.SetString("sessionid", sessionid.Ascii());
                sessiondata.SetString("game_status", GameStatus(gamestate, sessiondata.TString("game_status", "", 0)));
                sessiondata.SetReal("game_clock", gametimer);
                sessiondata.SetString("game_clock_display", TimeString(gametimer).Ascii());
                sessiondata.SetInt("possession[0]", int64_(TeamId(ownerid)));
                sessiondata.SetInt("possession[1]", int64_(TeamSlot(ownerid)));
                unsigned short teamcounts[2] = {0};
                for (unsigned short useridx = 0; useridx < nusers; ++useridx) {
                    const unsigned short team = TeamId(useridx);
                    if (team >= 2)
                        continue;
                    const unsigned short teammbridx = teamcounts[team]++;
                    const unsigned short etrslot = (unsigned short)EntrantSlot(useridx);
                    const SR14NetMatchStats stats = playerdata[etrslot].delta.matchstats;
                    sessiondata.SetInt(MakeTStrPrintF<512>("teams[%hu]|players[%hu]|playerid", team, teammbridx).Ascii(), etrslot);
                    sessiondata.SetInt(MakeTStrPrintF<512>("teams[%hu]|players[%hu]|userid", team, teammbridx).Ascii(), NSUserId(useridx).accountid);
                    sessiondata.SetString(MakeTStrPrintF<512>("teams[%hu]|players[%hu]|name", team, teammbridx).Ascii(), UserName(useridx));
                    sessiondata.SetBoolean(MakeTStrPrintF<512>("teams[%hu]|players[%hu]|possession", team, teammbridx).Ascii(), EntrantSlot(ownerid) == etrslot);
                    sessiondata.SetReal(MakeTStrPrintF<512>("teams[%hu]|players[%hu]|stats|possession_time", team, teammbridx).Ascii(), stats.PossessionTime());
                    sessiondata.SetInt(MakeTStrPrintF<512>("teams[%hu]|players[%hu]|stats|points", team, teammbridx).Ascii(), stats.Points());
                    sessiondata.SetInt(MakeTStrPrintF<512>("teams[%hu]|players[%hu]|stats|goals", team, teammbridx).Ascii(), stats.Goals());
                    sessiondata.SetInt(MakeTStrPrintF<512>("teams[%hu]|players[%hu]|stats|stuns", team, teammbridx).Ascii(), stats.Stuns());
                    sessiondata.SetInt(MakeTStrPrintF<512>("teams[%hu]|players[%hu]|stats|blocks", team, teammbridx).Ascii(), stats.Blocks());
                    sessiondata.SetInt(MakeTStrPrintF<512>("teams[%hu]|players[%hu]|stats|assists", team, teammbridx).Ascii(), stats.Assists());
                    sessiondata.SetInt(MakeTStrPrintF<512>("teams[%hu]|players[%hu]|stats|saves", team, teammbridx).Ascii(), stats.Saves());
                    sessiondata.SetInt(MakeTStrPrintF<512>("teams[%hu]|players[%hu]|stats|interceptions", team, teammbridx).Ascii(), stats.Interceptions());
                    sessiondata.SetInt(MakeTStrPrintF<512>("teams[%hu]|players[%hu]|stats|steals", team, teammbridx).Ascii(), stats.Steals());
                    sessiondata.SetInt(MakeTStrPrintF<512>("teams[%hu]|players[%hu]|stats|catches", team, teammbridx).Ascii(), stats.Catches());
                    sessiondata.SetInt(MakeTStrPrintF<512>("teams[%hu]|players[%hu]|stats|passes", team, teammbridx).Ascii(), stats.Passes());
                    sessiondata.SetInt(MakeTStrPrintF<512>("teams[%hu]|players[%hu]|stats|shots_taken", team, teammbridx).Ascii(), stats.ShotsOnGoal());
                    const SActorGUID actorguid = UserActor(useridx);
                    CncaGameSpace *gs = game.GameSpace(actorguid.gamespace);
                    if (gs) {
                        CLocalComponentHandle<CTransformCS> hxf(gs->GetMT(), actorguid.actor, kEmptySymbol);
                        if (!hxf.Valid()) {
                        } else {
                            const C3Vector t = hxf.compsys->ComputeLocalToLevelTransfQ(hxf.Component()).T();
                            sessiondata.SetReal(MakeTStrPrintF<512>("teams[%hu]|players[%hu]|position[0]", team, teammbridx).Ascii(), CMath::Round(t.x * 1000.0f) * 0.001f);
                            sessiondata.SetReal(MakeTStrPrintF<512>("teams[%hu]|players[%hu]|position[1]", team, teammbridx).Ascii(), CMath::Round(t.y * 1000.0f) * 0.001f);
                            sessiondata.SetReal(MakeTStrPrintF<512>("teams[%hu]|players[%hu]|position[2]", team, teammbridx).Ascii(), CMath::Round(t.z * 1000.0f) * 0.001f);
                        }
                    }
                }
                const char *const kTeamNames[] = {"blue", "orange"};
                for (unsigned short team = 0; team < 2; ++team) {
                    if (teamcounts[team] == 0)
                        continue;
                    sessiondata.SetString(MakeTStrPrintF<512>("teams[%hu]|team", team).Ascii(), kTeamNames[team]);
                    sessiondata.SetBoolean(MakeTStrPrintF<512>("teams[%hu]|possession", team).Ascii(), TeamId(ownerid) == team);
                    for (unsigned short teammbridx = 0; teammbridx < teamcounts[team]; ++teammbridx)
                        CJsonAccumulator().Traverse(sessiondata, MakeTStrPrintF<512>("teams[%hu]|stats", team).Ascii(), MakeTStrPrintF<512>("teams[%hu]|players[%hu]|stats", team, teammbridx).Ascii());
                }
                if (!OutputError(putsessionreq.Create("https://api.readyatdawn.com", CSysHttp::ePut, MakeTStrPrintF<512>("sessions/%s?alias=%s&env=%s", sessionid.Ascii(), sessionalias.Ascii(), EnvironmentId()).Ascii()), NWriteLog::eError) &&
                    !OutputError(putsessionreq.Perform(sessiondata), NWriteLog::eError)) {
                    putsessionstatus = EPutSessionStatus::ePending;
                    putsessiontimer = putsessioninterval;
                }
            }
        }
    }
    FollowParty();
    if (state == eInGame) {
        if (flags.True(0x8000) && gameplay->InitialSpawnPointSet()) {
            flags.Clear(0x8000);
            SR14NetUserSpawnedEvent evt;
            evt.userid = UserId();
            Broadcast(evt, Server(), CBroadcaster::kReliable);
        }
        gameplay->Update();
        UpdateEmotes(dt);
        UpdateLeaderboards(dt);
    }
    if (!IsServer()) {
        if (broadcaster->Initialized())
            serverping = broadcaster->Ping(Server());
    } else {
        serverping = 0.0f;
    }
    UpdateExpressionInfo();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::Update(unsigned __int64 type) {
    if (type == 1)
        RefreshStatusQueries();
    if (!Initialized())
        return;
    if (!IsDedicated() && !CVR::HeadsetConnected())
        ScheduleStripOwnership();
    methodqueue.InvokeMethods();
    if (type == 1) {
        ProcessUI();
        if ((state == eLoadingGlobal || state == eLoadingLevel) && !game.LoadingLevels()) {
            if (state == eLoadingGlobal || !mapgs) {
                SwitchTo(eLobby);
            } else {
                SwitchTo(eInGame);
            }
        }
        if (!IsDedicated() && IsGhost() && state == eInGame && MatchType() != RAD_SYM("social")) {
            const SActorGUID actor = UserActor(UserId());
            CncaGameSpace *gs = game.GameSpace(actor.gamespace);
            if (!CR14NetSpectatorCameraCS::SystemEnabled()) {
                if (!CVR::WearingHeadset())
                    CR14NetSpectatorCameraCS::EnableSystem(gs->GetMT());
            } else if (CVR::WearingHeadset()) {
                CR14NetSpectatorCameraCS::DisableSystem(gs->GetMT());
            }
        }
        if (IsServer()) {
            SR14NetServerFrameMsg smsg;
            smsg.framenum = game.FrameCount();
            smsg.servertime = FrameTimeStampMicroSeconds();
            unsigned __int64 serverframemailbox = serverframembid;
            if (kEnableMailboxCycling)
                serverframemailbox += game.FrameCount() % kMaxBoxCycleSize;
            smsg.Send(*GetMT(), serverframemailbox);
            for (unsigned short i = 0; i < 15; ++i) {
                if (!netlobby->NSLobby().ValidEntrant(i))
                    continue;
                const SR14NetUserId slotuserid = UserId(UserIndex((unsigned __int64)i));
                SR14ServerPlayerConnStats &stats = serverplayerconnstats[i];
                const unsigned __int64 totalusedcount = stats.pinghistory.Used();
                if (totalusedcount == 0)
                    continue;
                unsigned int curidx = stats.pinghistory.GetFirstIndex();
                CFixedTable<unsigned __int64, 450> sortedtble;
                curidx = stats.pinghistory.GetFirstIndex();
                while (curidx != 0xffffffff) {
                    sortedtble.Grow(stats.pinghistory.GetEntry(curidx));
                    curidx = stats.pinghistory.GetNextIndex(curidx);
                }
                sortedtble.Sort<CompareSimpleTypes<unsigned __int64, unsigned __int64>>();
                const unsigned __int64 medianidx = sortedtble.Used() / 2;
                float median = 0.0f;
                if (medianidx < totalusedcount)
                    median = (float)sortedtble[medianidx];
                float variance = 0.0f;
                float pmin = 3.402823466e+38f;
                float pmax = 1.175494351e-38f;
                for (unsigned __int64 cur : sortedtble) {
                    variance += ((float)cur - median) * ((float)cur - median);
                    pmin = CMath::Min((float)cur, pmin);
                    pmax = CMath::Max((float)cur, pmax);
                }
                float stddev = 0.0f;
                if (totalusedcount)
                    stddev = CMath::Sqrt(variance / (float)totalusedcount);
                float total = 0.0f;
                unsigned __int64 used = 0;
                for (unsigned __int64 cur : sortedtble) {
                    if (CMath::Abs((float)cur - median) <= stddev) {
                        total += (float)cur;
                        ++used;
                    }
                }
                float est = 0.0f;
                if (used)
                    est = total / (float)used;
                stats.pstats.est = est;
                stats.pstats.min = pmin;
                stats.pstats.max = pmax;
                stats.pstats.std = stddev;
                stats.pstats.median = median;
                SR14NetUserPingEstMsg msg;
                msg.userid = slotuserid;
                msg.clienttime = stats.clienttime;
                msg.pingest = stats.pstats.est;
                unsigned __int64 mailbox = userpingestmbid;
                if (kEnableMailboxCycling)
                    mailbox += game.FrameCount() % kMaxBoxCycleSize * 15;
                msg.Send(*GetMT(), mailbox + i);
            }
        }
    } else if (type == 2) {
        ApplyFullscreenSettings();
        methodqueue.SetInvokeImmediate();
        flags.Set(0x4000);
        if (errstate != eNoErrState)
            ExclusiveQuitOnError();
        if (state == eInGame)
            gameplay->UpdateAfter();
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ApplyMPSettings() {
    if (!globalgs || !globalgs->Initialized())
        return;
    const SR14MPSettings &settings = R14MP::Settings();
    CR14PlayerNavCS::OverrideTweaks(settings.move);
    CR14BatteryPackCS::GlobalOverrideTweaks(globalgs->GetMT(), settings.maxpower, settings.overchargemaxpower, settings.rechargerate, settings.rechargedelay);
    SR14FrisbeeTweaks tweaks;
    tweaks.aimassitminangle = settings.aimassitminangle;
    tweaks.aimassitmaxangle = settings.aimassitmaxangle;
    tweaks.aimassitminanglepercent = settings.aimassitminanglepercent;
    tweaks.aimassitmaxanglepercent = settings.aimassitmaxanglepercent;
    tweaks.frisbeegrabrange = settings.frisbeegrabrange;
    tweaks.firstslowdownspeed = settings.move.firstslowdownspeed;
    tweaks.secondslowdownspeed = settings.move.secondslowdownspeed;
    tweaks.startslowdownafter = settings.move.startslowdownafter;
    tweaks.timetoslowdown = settings.move.timetoslowdown;
    tweaks.flags.SetTo(1, settings.flags.True(1));
    tweaks.flags.SetTo(2, settings.flags.True(0x10));
    tweaks.flags.SetTo(4, settings.flags.True(2));
    CR14FrisbeeCS::GlobalOverrideTweaks(globalgs->GetMT(), tweaks);
    CR14FlagBaseCS::SetScoreValues(settings.zone0pointvalue, settings.zone1pointvalue, settings.zone2pointvalue);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ApplyFullscreenSettings() {
    CGlobal<CGFullScreenEffectSettings> fullscreen(nullptr);
    if (!CGlobal<CGFullScreenEffectSettings>::Instance())
        return;
    const SR14MPSettings &settings = R14MP::Settings();
    fullscreen->outline.intensity = 1.0f;
    fullscreen->outline.channel0 = CColor4f(settings.outlineorangeteamcolor.AsC4Vector());
    fullscreen->outline.channel1 = CColor4f(settings.outlineblueteamcolor.AsC4Vector());
    fullscreen->outline.flags.SetTo(4, 1);
    fullscreen->outline.flags.SetTo(8, 1);
    fullscreen->outline.channel2 = CColor4f(settings.outlinefrisbeecolor.AsC4Vector());
    fullscreen->outline.channel2fade.l = settings.outlinefrisbeeminfade;
    fullscreen->outline.channel2fade.h = settings.outlinefrisbeemaxfade;
    fullscreen->outline.channel3 = CColor4f(settings.outlinefrisbeespherecolor.AsC4Vector());
    fullscreen->outline.channel3fade.l = settings.outlinefrisbeesphereminfade;
    fullscreen->outline.channel3fade.h = settings.outlinefrisbeespheremaxfade;
    fullscreen->outline.shadowintensity = settings.dropshadowstrength;
    fullscreen->outline.shadowangle = settings.dropshadowangle;
    fullscreen->outline.shadowdistance = settings.dropshadowdistance;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::CreateMatch(SR14NetMatchSettings settings) {
    if (settings.teams.Used() > 0) {
        const unsigned __int64 nparty = PartyCount();
        while (settings.teams.Used() < nparty)
            settings.teams.Grow(SR14NetTeamMapping{0xffff});
        settings.teams.SetUsed(nparty);
    }
    static_cast<CR14NetClientLobby *>(netlobby)->CreateLobby(settings);
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::FindMatch(SR14NetMatchSettings settings) {
    if (settings.teams.Used() > 0) {
        const unsigned __int64 nparty = PartyCount();
        while (settings.teams.Used() < nparty)
            settings.teams.Grow(0xffff);
        settings.teams.SetUsed(nparty);
    }
    static_cast<CR14NetClientLobby *>(netlobby)->FindLobby(settings);
}
}}

namespace NRadEngine {
namespace NRadGame {

void CR14NetGame::CancelFindMatch() { static_cast<CR14NetClientLobby *>(netlobby)->CancelFindLobby(); }
}
}

namespace NRadEngine {
namespace NRadGame {
unsigned __int64 CR14NetGame::LobbyStatus() const { return netlobby ? netlobby->Status() : (unsigned __int64)-1; }
}
}
namespace NRadEngine { namespace NRadGame {
CSymbol64 CR14NetGame::MatchType() const { return netlobby ? netlobby->GameType() : kEmptySymbol; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::LockLobby(unsigned int lock) {
    CNSLobby &lobby = netlobby->NSLobby();
    if (lock) {
        if (MatchType() == RAD_SYM("echo_arena"))
            lobby.LockEntrants();
    } else {
        lobby.UnlockEntrants();
    }
}
}}
namespace NRadEngine {
const NRadGame::SR14NetXPRewards &NRadGame::CR14NetGame::CurrentXPRewards() const {
    const NRadGame::SR14NetRewards &curgamerewards = CurrentGameRewards();
    return curgamerewards.xprewards;
}
}
namespace NRadEngine { namespace NRadGame {
SR14NetMatchStats *CR14NetGame::MatchStatsForUser(SR14NetUserId id) {
	if (id.slotidx < 15 && id.genidx != 0xffff && useridtoindex[id.slotidx].genidx == id.genidx) {
		unsigned short i = useridtoindex[id.slotidx].slotidx;
		if (i != 0xffff) return &playerdata[users[i].entrantslot].delta.matchstats;
	}
	return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
const SR14NetMatchStats *CR14NetGame::MatchStatsForUserMT(SR14NetUserId id) const {
	if (id.slotidx < 15 && id.genidx != 0xffff && useridtoindex[id.slotidx].genidx == id.genidx) {
		unsigned short i = useridtoindex[id.slotidx].slotidx;
		if (i != 0xffff) return &playerdata[users[i].entrantslot].delta.matchstats;
	}
	return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
const SR14NetProfileStats *CR14NetGame::ProfileStatsForUserMT(SR14NetUserId id) const {
	if (id.slotidx < 15 && id.genidx != 0xffff && useridtoindex[id.slotidx].genidx == id.genidx) {
		unsigned short i = useridtoindex[id.slotidx].slotidx;
		if (i != 0xffff) return &playerdata[users[i].entrantslot].profile.profstats;
	}
	return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
const SR14NetProfileStats *CR14NetGame::PrevProfileStatsForUserMT(SR14NetUserId userid) const {
    unsigned short userindex = UserIndex(userid);
    if (userindex == 0xffff)
        return nullptr;
    return &playerdata[users[userindex].entrantslot].prevprofilestats;
}
}}

namespace NRadEngine {
namespace NRadGame {
const SR14NetPlayerTierReward *CR14NetGame::TierRewardForUser(SR14NetUserId userid) const {
    const unsigned short useridx = UserIndex(userid);
    if (useridx == 0xffff)
        return 0;
    const unsigned __int64 entrantslot = users[useridx].entrantslot;
    for (unsigned __int64 i = 0; i < postmatchawards.tierrewards.Used(); ++i) {
        if (postmatchawards.tierrewards[i].plretrslot == entrantslot)
            return &postmatchawards.tierrewards[i];
    }
    return 0;
}
}
}
namespace NRadEngine {
unsigned __int64 NRadGame::CR14NetGame::TopAwardsCount() const { return postmatchawards.topawards.Used(); }
}
namespace NRadEngine { namespace NRadGame {
const SR14NetPlayerTopAward &CR14NetGame::TopAward(unsigned __int64 idx) const { return postmatchawards.topawards[idx]; }
}}
namespace NRadEngine {
__int64 NRadGame::CR14NetGame::XPToNext(__int64 level) const {
    return progression.xpprogression[CMath::Clamp<__int64>(level - 1, 0, progression.xpprogression.Used() - 1)];
}
}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::RefreshLocalPlayerProfile() { nsuser->RefreshData(); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::RemoveNewlyUnlockedItem(CSymbol64 item) {
    const unsigned __int64 idx = newunlocks.BinarySearch<CompareSimpleTypes<CSymbol64, CSymbol64>>(item);
    if (idx != (unsigned __int64)-1) {
        newunlocks.Remove(idx, 1);
        CJson &data = nsuser->Data();
        data.Remove("newunlocks", idx, 0);
        flags.Set(0x2000);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::IsItemUnlocked(CSymbol64 name) const {
    RAD_ASSERT(!IsDedicated());
    const unsigned __int64 etrslot = netlobby->NSLobby().EntrantSlot(nsuser->UserID());
    return playerdata[etrslot].unlocks.unlocks.Contains(name);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::IsItemNewlyUnlocked(CSymbol64 item) const {
    return newunlocks.BinarySearch<CompareSimpleTypes<CSymbol64, CSymbol64>>(item) != (unsigned __int64)-1;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::IsItemHidden(CSymbol64 item) const {
    if (IsItemUnlocked(item))
        return 0;
    const unsigned __int64 idx = unlocks.items.BinarySearch<SR14NetUnlock>(item);
    if (idx == (unsigned __int64)-1) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Looking for hidden status of unknown item %s", item.String()); } while (0);
        return 0;
    }
    return unlocks.items[idx].prereqs.hidden;
}
}}

namespace NRadEngine { namespace NRadGame {
CSymbol64 CR14NetGame::EquippedItem(CSymbol64 loadout, CSymbol64 itemslot) const {
    const unsigned __int64 etrslot = netlobby->NSLobby().EntrantSlot(nsuser->UserID());
    const CTableXT<SR14NetLoadoutInstance> &instances = playerdata[etrslot].loadout.instances;
    for (unsigned __int64 i = 0; i < instances.Used(); ++i) {
        const SR14NetLoadoutInstance &inst = instances[i];
        if (inst.name == loadout) {
            const unsigned __int64 idx = inst.items.BinarySearch<SR14NetLoadoutItem>(itemslot);
            if (idx == (unsigned __int64)-1) {
                do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Unknown item slot %s", itemslot.String()); } while (0);
                return kEmptySymbol;
            }
            return inst.items[idx].item;
        }
    }
    do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Unable to find loadout %s", loadout.String()); } while (0);
    return kEmptySymbol;
}
}}

namespace NRadEngine { namespace NRadGame {
__int64 CR14NetGame::ItemUnlockLevel(CSymbol64 item) const {
    const unsigned __int64 idx = unlocks.items.BinarySearch<SR14NetUnlock>(item);
    if (idx == (unsigned __int64)-1) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Looking for unlock level for unknown item %s", item.String()); } while (0);
        return -1;
    }
    return unlocks.items[idx].prereqs.level;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ApplyItem(CSymbol64 item, CSymbol64 itemslot, SActor actor, unsigned int player) {
    RAD_ASSERT(!IsDedicated());
    const unsigned __int64 unlockidx = unlocks.items.BinarySearch<SR14NetUnlock>(item);
    if (unlockidx == (unsigned __int64)-1) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Unknown item %s is being applied", item.String()); } while (0);
        return;
    }
    const unsigned __int64 slotidx = unlocks.equipslotconfigs.BinarySearch<SR14NetEquipSlotConfig>(itemslot);
    if (slotidx == (unsigned __int64)-1) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Unknown item slot %s trying to apply item %s", itemslot.String(), item.String()); } while (0);
        return;
    }
    CncaGameSpace::MT *gs = player ? globalgs->GetMT() : (mapgs ? mapgs->GetMT() : globalgs->GetMT());
    const SR14NetUnlock &itemdata = unlocks.items[unlockidx];
    const CSymbol64 compname = unlocks.equipslotconfigs[slotidx].component;
    if (itemdata.type == RAD_SYM("tint")) {
        CLocalComponentHandle<CModelCS> model(gs, actor, compname);
        if (!model.Valid()) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Item %s is specifying component %s which does not exist on actor %s", item.String(), compname.String(), gs->ActorDisplayName(actor)); } while (0);
            return;
        }
        for (unsigned __int64 i = 0; i < itemdata.content.colortargets.Used(); ++i) {
            const SR14NetUnlockColorTarget &ct = itemdata.content.colortargets[i];
            const unsigned __int64 clridx = unlocks.colors.BinarySearch<SR14NetUnlockColor>(ct.color);
            if (clridx == (unsigned __int64)-1) {
                do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Item %s is specifying property %s but has invalid color %s", item.String(), ct.propertyname.String(), ct.color.String()); } while (0);
                continue;
            }
            model.compsys->DeferredSetPropertyOnMaterials(model.Component(), ct.propertyname, unlocks.colors[clridx].values);
        }
    } else if (itemdata.type == RAD_SYM("pattern")) {
        CLocalComponentHandle<CModelCS> model(gs, actor, compname);
        if (!model.Valid()) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Item %s is specifying component %s which does not exist on actor %s", item.String(), compname.String(), gs->ActorDisplayName(actor)); } while (0);
            return;
        }
        const unsigned __int64 idx = customizetextures.BinarySearch<SR14NetCompareTextureNames>(itemdata.content.texture);
        const CGTexture *texture = customizetextures[idx];
        model.compsys->DeferredOverrideTexture(model.Component(), itemdata.content.overridetarget, texture->Texture());
    } else if (itemdata.type == RAD_SYM("decal")) {
        CLocalComponentHandle<CCanvasUICS> canvas(gs, actor, compname);
        if (!canvas.Valid()) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Item %s is specifying component %s which does not exist on actor %s", item.String(), compname.String(), gs->ActorDisplayName(actor)); } while (0);
            return;
        }
        const unsigned __int64 idx = customizetextures.BinarySearch<SR14NetCompareTextureNames>(itemdata.content.texture);
        const CGTexture *texture = customizetextures[idx];
        canvas.compsys->SetOverrideTexture(canvas.Component(), itemdata.content.overridetarget, texture);
    } else if (itemdata.type == RAD_SYM("emote")) {
        if (!player) {
            const unsigned __int64 emoteidx = unlocks.items.BinarySearch<SR14NetUnlock>(item);
            const SR14NetUnlockContent &content = unlocks.items[emoteidx].content;
            dummyemote.canvas.Find(mapgs->GetMT(), actor, compname);
            if (!dummyemote.canvas.Valid()) {
                do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Dummy actor %s does not have canvas component %s to play emote", mapgs->ActorDisplayName(actor), compname.String()); } while (0);
                return;
            }
            dummyemote.curframe = 0;
            dummyemote.unlockidx = emoteidx;
            dummyemote.curtime = 0.0f;
            dummyemote.loopcount = 0;
            const CSymbol64 texturename = content.textures[0];
            const unsigned __int64 idx = customizetextures.BinarySearch<SR14NetCompareTextureNames>(texturename);
            dummyemote.canvas.compsys->SetOverrideTexture(dummyemote.canvas.Component(), content.overridetarget, customizetextures[idx]);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::EquipItem(CSymbol64 instanceid, CSymbol64 itemslot, CSymbol64 item) {
    const unsigned __int64 slot = netlobby->NSLobby().EntrantSlot(nsuser->UserID());
    if (!playerdata[slot].unlocks.unlocks.Contains(item)) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Trying to equip item %s in slot %s for loadout %s which isn't unlocked!", item.String(), itemslot.String(),
                            instanceid.String()); } while (0);
        return;
    }
    EquipItemForPlayer(slot, instanceid, itemslot, item);
    if (instanceid == CurrentLoadout(0) || instanceid == kGeneralLoadout) {
        SR14NetItemEquippedMsg msg;
        msg.slot = slot;
        msg.loadoutinstance = instanceid;
        msg.itemslot = itemslot;
        msg.item = item;
        Broadcast(msg, Server(), CBroadcaster::kReliable);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::SetLoadoutNumber(unsigned short useridx, unsigned short number, SActor otheractor) {
    if (useridx == 0xffff)
        return;
    RAD_ASSERT(!IsDedicated());
    const unsigned __int64 slot = EntrantSlot(useridx);
    if (slot == (unsigned __int64)-1) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Invalid player (index %hu) trying to set loadout number", useridx); } while (0);
        return;
    }
    if (playerdata[slot].loadout.number == number)
        return;
    playerdata[slot].loadout.number = number;
    const CSymbol64 compname = unlocks.numberconfig.component;
    CLocalComponentHandle<CCanvasUICS> canvas;
    if (otheractor.Valid()) {
        CncaGameSpace::MT *gs = mapgs ? mapgs->GetMT() : globalgs->GetMT();
        canvas.Find(gs, otheractor, compname);
        if (!canvas.Valid()) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Unknown canvas component %s does not exist on actor %s!", compname.String(), gs->ActorDisplayName(otheractor)); } while (0);
            return;
        }
    } else {
        canvas.Find(globalgs->GetMT(), UserActor(useridx).actor, compname);
        if (!canvas.Valid()) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Unknown canvas component %s does not exist on player %s!", compname.String(), netlobby->NSLobby().EntrantDisplayName(slot, 1)); } while (0);
            return;
        }
    }
    CFixedStringT<16> text;
    if (number < 10)
        text.SPrintF("0%hu", number);
    else
        text.SPrintF("%hu", number);
    canvas.ComponentSystem<CCanvasUICS>()->SetText(canvas.Component(), unlocks.numberconfig.elementname, text.Ascii());
    if (IsLocalUser(useridx) && !otheractor.Valid()) {
        SR14NetLoadoutNumberMsg msg;
        msg.slot = slot;
        msg.number = number;
        Broadcast(msg, Server(), CBroadcaster::kReliable);
    }
}
}}
namespace NRadEngine { namespace NRadGame {
unsigned short CR14NetGame::LoadoutNumber(unsigned short useridx) const {
    const unsigned __int64 etrslot = EntrantSlot(useridx);
    if (etrslot == (unsigned __int64)-1) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Trying to get loadout number for invalid user at index %hu", useridx); } while (0);
        return 0;
    }
    return playerdata[etrslot].loadout.number;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::SaveLoadout() {
    const unsigned __int64 slot = netlobby->NSLobby().EntrantSlot(nsuser->UserID());
    SR14NetLoadout &loadout = playerdata[slot].loadout;
    SR14NetSaveLoadoutRequest req;
    req.Send(*this, Server(), slot, loadout);
    if (flags.True(0x2000))
        nsuser->SetDirty();
    flags.Clear(0x2000);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ApplyLoadoutToActor(unsigned short useridx, CSymbol64 loadout, SActor actor) {
    if (!actor.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Invalid target actor given to ApplyLoadoutToActor (useridx %hu, loadout %s", useridx, loadout.String()); } while (0);
        return;
    }
    ApplyLoadoutItems(useridx, loadout, actor);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::PlayEmote(SR14NetUserId userid, CSymbol64 emoteslot) {
    const unsigned __int64 etrslot = EntrantSlot(userid);
    if (etrslot == (unsigned __int64)-1) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Unknown player 0x%llu trying to play emote %s", static_cast<unsigned __int64>(userid.ToSymbol()), emoteslot.String()); } while (0);
        return;
    }
    const SR14NetLoadout &loadout = playerdata[etrslot].loadout;
    unsigned __int64 idx = (unsigned __int64)-1;
    const CSymbol64 loadoutname = kGeneralLoadout;
    for (unsigned __int64 i = 0; i < loadout.instances.Used(); ++i) {
        if (loadout.instances[i].name == loadoutname) {
            idx = i;
            break;
        }
    }
    if (idx == (unsigned __int64)-1) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Cannot find loadout general in player %llu loadout", etrslot); } while (0);
        return;
    }
    const unsigned __int64 itemidx = loadout.instances[idx].items.BinarySearch<SR14NetLoadoutItem>(emoteslot);
    if (itemidx == (unsigned __int64)-1) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "No emote equipped in slot %s to play for player %llu", emoteslot.String(), etrslot); } while (0);
        return;
    }
    const unsigned __int64 slotidx = unlocks.equipslotconfigs.BinarySearch<SR14NetEquipSlotConfig>(emoteslot);
    if (slotidx == (unsigned __int64)-1) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "No equip config for emote slot %s, player %llu", emoteslot.String(), etrslot); } while (0);
        return;
    }
    const CSymbol64 emotename = loadout.instances[idx].items[itemidx].item;
    const unsigned __int64 unlockidx = unlocks.items.BinarySearch<SR14NetUnlock>(emotename);
    if (unlockidx == (unsigned __int64)-1) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Trying to play unknown emote %s on player %llu", emotename.String(), etrslot); } while (0);
        return;
    }
    const unsigned int localplayer = netlobby->NSLobby().LocalEntrant(etrslot);
    if (localplayer) {
        SR14NetPlayEmote msg;
        msg.userid = userid;
        msg.emoteslot = emoteslot;
        Broadcast(msg, Server(), CBroadcaster::kReliable);
    }
    const SR14NetUnlockContent &content = unlocks.items[unlockidx].content;
    const CSymbol64 compname = localplayer ? unlocks.equipslotconfigs[slotidx].localcomponent : unlocks.equipslotconfigs[slotidx].component;
    SR14NetPlayerEmote &emote = playeremotes[etrslot];
    emote.canvas.Find(globalgs->GetMT(), UserActor(userid).actor, compname);
    if (!emote.canvas.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Player %llu does not have canvas component %s to play emote", etrslot, compname.String()); } while (0);
        return;
    }
    do { if (NR14Logger::LoggingLevel() >= eInfo) do { NWriteLog::WriteLog(NWriteLog::eInfo, 0, "[NETGAME]: User '%s' playing emote '%s' in slot '%s'.", UserName(userid), emotename.String(), emoteslot.String()); } while (0); } while (0);
    emote.curframe = 0;
    emote.unlockidx = unlockidx;
    emote.curtime = 0.0f;
    emote.loopcount = 0;
    const CSymbol64 texturename = content.textures[0];
    idx = customizetextures.BinarySearch<SR14NetCompareTextureNames>(texturename);
    const CGTexture *texture = customizetextures[idx];
    CCanvasUICS::MT *canvascs = emote.canvas.ComponentSystem<CCanvasUICS>();
    canvascs->SetOverrideTexture(emote.canvas.Component(), content.overridetarget, texture);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::StopEmote(SR14NetUserId userid) {
    const unsigned __int64 slot = EntrantSlot(userid);
    if (slot == (unsigned __int64)-1) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Unknown player 0x%llu trying to stop emote", static_cast<unsigned __int64>(userid.ToSymbol())); } while (0);
        return;
    }
    SR14NetPlayerEmote &emote = playeremotes[slot];
    if (emote.unlockidx == (unsigned __int64)-1)
        return;
    const SR14NetUnlockContent &content = unlocks.items[emote.unlockidx].content;
    emote.canvas.compsys->SetOverrideTexture(emote.canvas.Component(), content.overridetarget, nullptr);
    emote.unlockidx = (unsigned __int64)-1;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::IsEmotePlaying(SR14NetUserId userid) const {
    const unsigned __int64 slot = EntrantSlot(userid);
    if (slot == (unsigned __int64)-1) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Unknown player 0x%llu checking for emote play", static_cast<__int64>(userid.ToSymbol())); } while (0);
        return 0;
    }
    return playeremotes[slot].unlockidx != (unsigned __int64)-1;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ApplyUISwatch(CComponentHandle<CCanvasUICS> comp, CSymbol64 element, CSymbol64 category, unsigned __int64 idx) {
    if (!comp.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Invalid canvas UI component given to ApplyUISwatch (element %s, category %s, index %llu", element.String(), category.String(), idx); } while (0);
        return;
    }
    const unsigned __int64 catidx = uiswatches.categories.BinarySearch<SR14NetUISwatchCategory>(category);
    if (catidx == (unsigned __int64)-1) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Unable to find swatch category %s to apply swatch (element %s)", category.String(), element.String()); } while (0);
        return;
    }
    const CTableXT<SR14NetUISwatch> &swatches = uiswatches.categories[catidx].swatches;
    if (idx >= swatches.Used()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Invalid swatch index %llu for category %s to apply swatch", idx, category.String()); } while (0);
        return;
    }
    const CSymbol64 texturename = swatches[idx].texture;
    const unsigned __int64 texidx = uiswatchtextures.BinarySearch<SR14NetCompareTextureNames>(texturename);
    if (texidx == (unsigned __int64)-1) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Unable to find swatch texture %s (category %s, element %s)", texturename.String(), category.String(), element.String()); } while (0);
        return;
    }
    CGTexture *tex = uiswatchtextures[texidx];
    CCanvasUICS::MT *cuics = comp.ComponentSystem<CCanvasUICS>();
    cuics->SetOverrideTexture(comp.Component(), element, tex);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::ClearUISwatch(CComponentHandle<CCanvasUICS> comp, CSymbol64 element) {
    if (!comp.Valid()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Invalid canvas UI component given to ClearUISwatch (element %s)", element.String()); } while (0);
        return;
    }
    CCanvasUICS::MT *cuics = comp.ComponentSystem<CCanvasUICS>();
    cuics->SetOverrideTexture(comp.Component(), element, 0);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned __int64 CR14NetGame::UISwatchCount(CSymbol64 category) const {
    const unsigned __int64 idx = uiswatches.categories.BinarySearch<SR14NetUISwatchCategory>(category);
    if (idx == (unsigned __int64)-1) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Trying to get count of unknown swatch category %s", category.String()); } while (0);
        return 0;
    }
    return uiswatches.categories[idx].unhiddencnt;
}
}}

namespace NRadEngine { namespace NRadGame {
CSymbol64 CR14NetGame::ItemFromUISwatch(CSymbol64 category, unsigned __int64 swatchidx) const {
    const unsigned __int64 idx = uiswatches.categories.BinarySearch<SR14NetUISwatchCategory>(category);
    if (idx == (unsigned __int64)-1) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Trying to get item in unknown swatch category %s", category.String()); } while (0);
        return kEmptySymbol;
    }
    const SR14NetUISwatchCategory &cat = uiswatches.categories[idx];
    if (swatchidx >= cat.swatches.Used()) {
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Trying to get item at index %llu in swatch category %s that is out of range", swatchidx, category.String()); } while (0);
        return kEmptySymbol;
    }
    return cat.swatches[swatchidx].name;
}
}}
namespace NRadEngine { namespace NRadGame {
const SR14NetLeaderboard *CR14NetGame::Leaderboard(unsigned __int64 idx) const {
    if (idx >= leaderboarddata.leaderboards.Used())
        return nullptr;
    return &leaderboards[idx];
}
}}
namespace NRadEngine { namespace NRadGame {
unsigned __int64 CR14NetGame::NumLeaderboards() const { return leaderboarddata.leaderboards.Used(); }
}}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::PartyIsHost() const { return social ? social->IsHost() : 1; }
}}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::PartyCount() const { return social ? social->MemberCount() : 1; }
}}

namespace NRadEngine { namespace NRadGame {
unsigned short CR14NetGame::PartyTeam() const { return social ? social->Team() : (unsigned short)0xffff; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::Party(SNSUserID *members, unsigned __int64 max) const {
    if (!nsuser)
        return;
    if (!social) {
        members[0] = nsuser->UserID();
        return;
    }
    const unsigned int count = social->MemberCount();
    for (unsigned int i = 0; i < count; ++i) {
        members[i].providerid = nsuser->ProviderID();
        members[i].accountid = social->MemberId(i);
    }
}
}}
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::PartyLeave() {
    if (social)
        social->Leave();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::PartyPassOwnership(unsigned int index) {
    if (social && index < social->MemberCount())
        social->PassOwnership(index);
}
}}

namespace NRadEngine { namespace NRadGame {
}}

namespace NRadEngine { namespace NRadGame {
}}

#include "engine/libs/broadcast/creplicatedvariables.h"
namespace NRadEngine { namespace NRadGame {
void CR14NetGame::PartyKick(unsigned int idx) {
	if (social) {
		if (idx < social->MemberCount()) {
			if (idx == 0) social->Leave(); else social->Kick(idx);
		}
	}
}
}}
namespace NRadEngine { namespace NRadGame {
const char *CR14NetGame::PartyMemberName(unsigned int i) const {
    if (social == nullptr)
        return i == 0 && nsuser != nullptr ? nsuser->DisplayName() : "";
    if (i < social->MemberCount())
        return social->MemberName(i);
    return "";
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::PartyMemberIsHost(unsigned int i) const {
    if (!social)
        return i == 0;
    else if (i < social->MemberCount())
        return social->Host() == social->MemberId(i);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::PartyMemberIsLocal(unsigned int i) const {
    if (social != nullptr && i < social->MemberCount())
        return social->IsLocal(i);
    return 1;
}
}}

namespace NRadEngine { namespace NRadGame {
const CJson *CR14NetGame::PartyMemberData(unsigned int idx) const { return social && idx < social->MemberCount() ? &social->MemberData(idx) : 0; }
}}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::RefreshingFriends() const { return social != nullptr ? social->RefreshingFriends() : 0; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::RefreshFriends() {
    if (social)
        social->RefreshFriends();
}
}}
namespace NRadEngine { namespace NRadGame {
}}
namespace NRadEngine {
unsigned int NRadGame::CR14NetGame::FriendCount() const { return social ? social->FriendCount() : 0; }
}
namespace NRadEngine { namespace NRadGame {
UserAccountID CR14NetGame::FriendId(unsigned int i) const {
    return social != nullptr ? social->FriendId(i) : UserAccountID(0);
}
const char *CR14NetGame::FriendName(unsigned int i) const { return social != nullptr ? social->FriendName(i) : ""; }
const char *CR14NetGame::FriendStatus(unsigned int i) const { return social != nullptr ? social->FriendStatus(i) : ""; }
unsigned int CR14NetGame::PartyRefreshingInvitableUsers() const { return social != nullptr ? social->RefreshingInvitableUsers() : 0; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::PartyRefreshInvitableUsers() {
    if (social)
        social->RefreshInvitableUsers();
}
}}

namespace NRadEngine { namespace NRadGame {

}}
namespace NRadEngine { namespace NRadGame {

}}
namespace NRadEngine { namespace NRadGame {

}}
namespace NRadEngine { namespace NRadGame {

}}
namespace NRadEngine { namespace NRadGame {

}}

namespace NRadEngine {
unsigned int NRadGame::CR14NetGame::PartyInvitableUserCount() const { return social ? social->InvitableUserCount() : 0; }
}
namespace NRadEngine { namespace NRadGame {
UserAccountID CR14NetGame::PartyInvitableUserId(unsigned int i) const {
    return social != nullptr && i < social->InvitableUserCount() ? social->InvitableUserId(i) : UserAccountID(0);
}
}}
namespace NRadEngine {
}
namespace NRadEngine { namespace NRadGame {
const char *CR14NetGame::PartyInvitableUserName(unsigned int i) const {
    if (social != nullptr && i < social->InvitableUserCount())
        return social->InvitableUserName(i);
    return "";
}
}}
namespace NRadEngine {
}
namespace NRadEngine { namespace NRadGame {
const char *CR14NetGame::PartyInvitableUserStatus(unsigned int i) const {
    if (social != nullptr && i < social->InvitableUserCount())
        return social->InvitableUserStatus(i);
    return "";
}
}}
namespace NRadEngine {
}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::PartySendInvite(unsigned int index) {
    if (social && index < social->InvitableUserCount())
        social->SendInvite(index);
}
}}
namespace NRadEngine {
}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::PartyInvitableUser(UserAccountID id) const { return social != nullptr ? social->InvitableUser(id) : 0xffffffff; }
}}
namespace NRadEngine {
}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::PartyRefreshingInvites() const { return social != nullptr ? social->RefreshingInvites() : 0; }
}}
namespace NRadEngine {
}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::PartyRefreshInvites() {
    if (social)
        social->RefreshInvites();
}
}}
namespace NRadEngine {
unsigned int NRadGame::CR14NetGame::PartyInviteCount() const { return social ? social->InviteCount() : 0; }
}
namespace NRadEngine { namespace NRadGame {
const char *CR14NetGame::PartyInviteSender(unsigned int i) const {
    if (social != nullptr && i < social->InviteCount())
        return social->InviteSender(i);
    return "";
}
}}
namespace NRadEngine { namespace NRadGame {
__int64 CR14NetGame::PartyInviteSentTime(unsigned int i) const {
    if (social != nullptr && i < social->InviteCount())
        return social->InviteSentTime(i);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::PartyAcceptInvite(unsigned int index) {
    if (social && index < social->InviteCount())
        social->AcceptInvite(index);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::PartyDismissInvite(unsigned int index) {
    if (social && index < social->InviteCount())
        social->DismissInvite(index);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned __int64 CR14NetGame::FetchProfile(UserAccountID account) {
    SNSUserID userid;
    const SNSProviderID providerid(CNSProvider::ProviderID(nsprovider));
    userid.providerid = providerid;
    userid.accountid = account;
    SNSProfileRequest().Send(*tcpbroadcaster, profilenextid, userid, nullptr);
    const unsigned __int64 id = profilenextid;
    while (++profilenextid == (unsigned __int64)-1)
        ;
    return id;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14NetGame::ProfileReceived(unsigned __int64 id) const { return CMath::ModLE(id, profilelastrecvid, (unsigned __int64)-1); }
}}

namespace NRadEngine { namespace NRadGame {
const CJson *CR14NetGame::Profile(UserAccountID id) const { return profilecache.Resolve(id); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14NetGame::PausedNotification() {
    if (hplayernav.Valid()) {
        CR14PlayerNavCS::MT *playernav = hplayernav.ComponentSystem<CR14PlayerNavCS>();
        CComponentHandle<CR14TouchInteractCS> left;
        CComponentHandle<CR14TouchInteractCS> right;
        left = playernav->HoldableObject(hplayernav.Component(), (EArm)0);
        right = playernav->HoldableObject(hplayernav.Component(), (EArm)1);
        if (left.Valid())
            playernav->DeferredForceReleaseHeldObject(hplayernav.Component(), (EArm)0, 0);
        if (right.Valid())
            playernav->DeferredForceReleaseHeldObject(hplayernav.Component(), (EArm)1, 0);
    }
    SR14NetPlayerPausedMsg msg;
    msg.userid = UserId();
    msg.paused = 1;
    Broadcast(msg, Server(), CBroadcaster::kReliable);
}
void CR14NetGame::UnpausedNotification() {
    SR14NetPlayerPausedMsg msg;
    msg.userid = UserId();
    msg.paused = 0;
    Broadcast(msg, Server(), CBroadcaster::kReliable);
}
}}

namespace NRadEngine {
namespace NRadGame {
#ifndef LEQ_ANDROID  // the PC linker dropped it: no user, and it calls functions that src/ does not have
unsigned int CR14NetGame::ProfileIsCaptain() const { return nsuser->Boolean("options|multiplayer|is_captain", 0); }
#endif
}
}

namespace NRadEngine {
#pragma inline_depth(0)
void StandIn_cr14netgame(void *p) { new (p) CGTexture; }
#pragma inline_depth()
}
namespace NRadEngine {
const char *StandIn_cr14netgame_text(int on) { return on ? "ERROR" : "WAIT FOR IT . . ."; }
}
