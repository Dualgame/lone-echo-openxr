// Test commands that call engine functions; they run on the game thread (leq_test.h). leqGameTick is called by CR14Game::UpdateGame.
#ifdef LEQ_ANDROID
#include "leq_spin.h"
#include "leq_simplify.h"
#include "leq_pieces.h"
#include "leq_port.h"
#endif
#include <atomic>
#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string>
#include <vector>
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/cscriptcs.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/nodes/ccameranode.h"
#include "engine/libs/engine/cengine.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/script/cscriptinstance.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/os/csysstring.h"
#include "engine/libs/numerics/intersections.h"
#include "game/r14/r14components/cr14menuplayercs.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14spawnpointcs.h"
#include "game/r14/r14components/cr14vrmenuwidgetcs.h"
#include "game/r14/r14game/cr14game.h"
#include "leq_platform.h"
#include "leq_test.h"
#ifdef LEQ_ANDROID
#include "leq_mem.h"
#include "leq_warp.h"
#include "leq_x64.h"
#endif

namespace NLeq {
// Edges of the picture. "set ipd|aligneyes|rim|history|emptyoutline|strictedge|bloomborder|gutter 0|1"
std::atomic<bool> gRuntimeIpd{true}, gAlignEyes{true}, gRim{true}, gHistory{true}, gEmptyOutline{true}, gStrictEdge{true};
std::atomic<bool> gBloomBorder, gGutter;  // bloom is off; no effect of the gutter was seen
std::atomic<int> gLayerFilter{0};
#ifdef LEQ_ANDROID
extern int gRestJump;  // cphzone.cpp
#endif
std::atomic<int> gCameraSpin;
STestPose gCamera;  // read by CCameraNode::FullLocalTransform
static ::NRadEngine::NRadGame::CR14Game *gGame;
::NRadEngine::NRadGame::CR14Game *Game() { return gGame; }
#ifdef _WIN32
static int SetEnv(const char *name, const char *value) { return _putenv_s(name, value); }
#else
static int SetEnv(const char *name, const char *value) { return setenv(name, value, 1); }
#endif

static void List(std::string &out, const ::NRadEngine::CMap<::NRadEngine::CSymbol64, ::NRadEngine::CncaGameSpace *> &spaces, const char *what) {
    char text[160];
    for (unsigned __int64 i = 0; i < spaces.Used(); ++i) {
        const ::NRadEngine::CncaGameSpace *gs = spaces.GetValue(i);
        const ::NRadEngine::CSymbol64 key = spaces.GetKey(i)->identifier;
        snprintf(text, sizeof(text), " | %s %llx%s", what, (unsigned long long)*(const unsigned __int64 *)&key, gs->Initialized() ? "" : " loading");
        out += text;
    }
}
static ::NRadEngine::CSymbol64 Symbol(const std::string &name) {  // a name or 0x and its hash
    ::NRadEngine::CSymbol64 symbol = ::NRadEngine::CSysString::ToSymbol(name.c_str(), 0, 0);
    if (!name.compare(0, 2, "0x"))
        *(unsigned __int64 *)&symbol = strtoull(name.c_str(), nullptr, 16);
    return symbol;
}

// widgets: the buttons of the game's menu that its pointer can hit now (CR14VRMenuWidgetCS). press EVENT[@ACTOR]: what the pointer does with one of them, without a hand: look at it, activate it, look away,
// by the same events to the same receiver. Not possible for a button that lies behind another one, as for the pointer. A tool outside knows the names, and does the same with the hand of the player
static std::string Widgets(const std::string &wanted) {
    using namespace ::NRadEngine;
    typedef NRadGame::CR14VRMenuWidgetCS FWidgets;
    const size_t at = wanted.find('@');
    const CSymbol64 event = Symbol(wanted.substr(0, at)), actor = at == std::string::npos ? kEmptySymbol : Symbol(wanted.substr(at + 1));
    if (!wanted.empty() && gGame->IsForcePaused())
        return "error the game is paused: the headset is off, or a controller is missing (\"head here\", \"hand l ...\" and \"hand r ...\" stand for them)";
    std::string out = gGame->IsForcePaused() ? "ok paused" : "ok";
    char text[200];
    CncaGameSpace *space = nullptr;
    FWidgets *system = nullptr;
    unsigned found = 0, index = 0;
    for (unsigned __int64 n = 0; n < gGame->gamespaces.Used(); ++n) {
        CncaGameSpace *gs = gGame->gamespaces.GetValue(n);
        FWidgets *widgets = gs->Initialized() ? gs->FindComponentSystem<FWidgets>() : nullptr;
        if (!widgets || !widgets->SystemEnabled() || !widgets->datatable)
            continue;
        NRadGame::CR14MenuPlayerCS *player = gs->FindComponentSystem<NRadGame::CR14MenuPlayerCS>();
        if (!player && gs->Parent())
            player = gs->Parent()->FindComponentSystem<NRadGame::CR14MenuPlayerCS>();
        const CRay hand = player ? player->MenuRay() : CRay(C3Vector::zero, C3Vector::unitz);
        for (unsigned i = 0; i < widgets->components.numenabled; ++i) {
            const auto &data = (*widgets->datatable)[widgets->components.entries[i].dataidx];
            const CSymbol64 owner = gs->ActorNodeID(widgets->components.Owner(widgets->components.HandleFromCompactIndex(i)).actor);
            CRay ray(hand.origin, data.box.center - hand.origin);
            if (ray.dir.x || ray.dir.y || ray.dir.z)
                ray.dir.Normalize();
            float nearest = FLT_MAX, dist;
            unsigned first = i;
            C3Vector normal;
            for (unsigned k = 0; k < widgets->components.numenabled; ++k)
                // Not a box around the hand itself: without a controller the hand lies in the origin, inside of an invisible widget, and the pointer can press nothing until the hand moves
                if (IntersectsOBBRay((*widgets->datatable)[widgets->components.entries[k].dataidx].box, ray, dist, normal) && dist > 0 && dist < nearest)
                    nearest = dist, first = k;
            if (wanted.empty()) {  // the angles that the hand has to turn, left and up
                const C3Vector &d = ray.dir, &h = hand.dir;
                snprintf(text, sizeof(text), " | %016llx@%016llx turn %.1f %.1f%s%s", (unsigned long long)*(const unsigned __int64 *)&data.activateevent, (unsigned long long)*(const unsigned __int64 *)&owner,
                         57.29578f * atan2f(d.x * h.z - d.z * h.x, d.x * h.x + d.z * h.z), 57.29578f * (asinf(d.y) - asinf(h.y / sqrtf(h.x * h.x + h.y * h.y + h.z * h.z))), first == i ? "" : " covered",
                         widgets->components.HandleFromCompactIndex(i) == widgets->activewidget ? " aimed" : "");
                out += text;
            } else if (data.activateevent == event && (actor == kEmptySymbol || actor == owner)) {
                if (first != i)
                    return "error covered by another button";
                if (widgets->pausetimer > 0)
                    return "error the menu does not listen yet";
                ++found, space = gs, system = widgets, index = i;
            }
        }
    }
    if (wanted.empty())
        return out;
    if (found != 1)
        return found ? "error several buttons send this: add @ACTOR" : "error no such button now";
    const auto &data = (*system->datatable)[system->components.entries[index].dataidx];
    const SCompactPoolHandle widget = system->components.HandleFromCompactIndex(index);
    const SComponentID owner = system->components.Owner(widget);
    const bool aimed = widget == system->activewidget;
    if (!aimed && data.startlookevent != kEmptySymbol)
        space->SendComponentEvent(data.startlookevent, owner.actor, owner.componentname);
    if (data.activateevent != kEmptySymbol)
        space->SendComponentEvent(data.activateevent, owner.actor, owner.componentname);
    if (!aimed && data.stoplookevent != kEmptySymbol)
        space->SendComponentEvent(data.stoplookevent, owner.actor, owner.componentname);
    return out;
}
static std::vector<std::string> Split(const std::string &text, char at) {  // no empty parts; "-" stands for an empty list
    std::vector<std::string> out;
    for (size_t i = 0, e; i < text.size(); i = e + 1) {
        e = text.find(at, i) == std::string::npos ? text.size() : text.find(at, i);
        if (e > i && text.compare(i, e - i, "-"))
            out.push_back(text.substr(i, e - i));
    }
    return out;
}
static std::string PhotoCommand(const std::string &line) {
    using namespace ::NRadEngine;
    const std::vector<std::string> w = Split(line, ' ');
    if (w.empty())
        return "";
    float v[7] = {0, 0, 0, 0, 0, 0, 1};
    for (size_t i = 1; i < w.size() && i < 8; ++i)
        v[i - 1] = strtof(w[i].c_str(), nullptr);
    if (w[0] == "level" && w.size() >= 2) {  // level ACTIVE,.. [INACTIVE,..]: CR14Game::NewGame with other levels; the player starts in the last active one
        const std::vector<std::string> on = Split(w[1], ',');
        if (on.empty())
            return "error level ACTIVE,.. [INACTIVE,..]";
        CLevelLoadSet levels;
        for (const std::string &name : on)
            levels.Append(SLevelLoad(Symbol(name), 0, C3Vector::realmax));
        for (const std::string &name : Split(w.size() > 2 ? w[2] : "-", ','))
            levels.Append(SLevelLoad(Symbol(name), 1, C3Vector::realmax));
        gGame->RefreshSaveSlots();
        gGame->flags.Set(0x40000000000LL);  // BeginSetNewSaveSlot: an autosave does not touch the saves there are
        gGame->ResetGameSpaceSaveBuffers();
        gGame->flags.Clear(0x1000000000000LL);
        gGame->startlevel = Symbol(on.back());
        gGame->LoadLevelSet(levels);
        gGame->WaitOnLevelLoads(1);
        return "ok";
    }
    if (w[0] == "enable" || w[0] == "disable") {
        for (size_t i = 1; i < w.size(); ++i) {
            CncaGameSpace *gs = gGame->LoadedGameSpace(Symbol(w[i]));
            if (!gs || !gs->Initialized())
                return "error not loaded: " + w[i];
            if (w[0] == "enable" && !gs->Enabled())
                gGame->EnableGameSpace(gs);
            if (w[0] == "disable" && gs->Enabled())
                gGame->DisableGameSpace(gs);
        }
        return "ok";
    }
    if (w[0] == "camera") {  // camera x y z qx qy qz qw: the left eye, in the space of the levels; "camera off"
        gCamera.on = w.size() == 8;
        memcpy(gCamera.p, v, 12);
        memcpy(gCamera.q, v + 3, 16);
        gGame->flags.SetTo(0x20000000, gCamera.on);  // SetTranslationEnabled: the game moves the world when the camera is 100 m away
        return "ok";
    }
    if (w[0] == "player" && w.size() == 4) {  // player x y z
        if (!gGame->hplayernav.Valid())
            return "error no player";
        gGame->hplayernav.ComponentSystem<NRadGame::CR14PlayerNavCS>()->Teleport(gGame->hplayernav.Component(), CTransfQ(C3Vector(v[0], v[1], v[2]), CQuaternion(), 1.0f));
        return "ok";
    }
    if (gWorn && (w[0] == "freeze" || w[0] == "camera" || w[0] == "player"))
        return "error the headset is being worn";
    if (w[0] == "freeze" && w.size() == 2) {  // 1: about 1 us of game time a frame; a step of 0 would make the inverse step infinite
        gGame->clock->SetTimeScale(v[0] != 0 ? 1e-4f : 1.0f);
        return "ok";
    }
    if (w[0] == "event" && w.size() == 2) {  // event NAME: an event to all scripts, as the script node "send event global" does; the chapters are steered with them
        if (!gGame->gamespaces.Used())
            return "error no level";
::NRadEngine::SComponentEvent event;
        event.name = Symbol(w[1]);
        gGame->gamespaces.GetValue(0)->SendComponentEventGlobal(event);
        return "ok";
    }
    if (w[0] == "menu" && w.size() == 1) {  // where the page SETTINGS is. To use the menu: "widgets" and "press"
        std::string out = "ok";
        char text[96];
        for (unsigned __int64 n = 0; n < gGame->gamespaces.Used(); ++n) {
            CScriptCS *scripts = gGame->gamespaces.GetValue(n)->FindComponentSystem<CScriptCS>();
            for (unsigned i = 0; scripts && i < scripts->components.numenabled; ++i) {
                CScriptInstance *script = scripts->components.entries[i].script;
                if (!script || script->context.name != RAD_SYM("menu_central_region_settings"))
                    continue;
                snprintf(text, sizeof(text), " | page %d of %d, renderer %u", script->Integer(RAD_SYM("page")), script->Integer(RAD_SYM("page_max")), gGame->gfxsettings.renderer);
                out += text;
            }
        }
        return out.size() > 2 ? out : "error no menu";
    }
    if (w[0] == "widgets" && w.size() == 1)
        return Widgets("");
    if (w[0] == "press" && w.size() == 2)
        return Widgets(w[1]);
    if (w[0] == "spawn" && w.size() >= 2) {  // spawn LEVEL: lists its spawn points; spawn LEVEL N: moves the player to number N of that list
        CncaGameSpace *gs = gGame->LoadedGameSpace(Symbol(w[1]));
        NRadGame::CR14SpawnPointCS *points = gs ? gs->FindComponentSystem<NRadGame::CR14SpawnPointCS>() : nullptr;
        if (!points)
            return "error not loaded or no spawn points";
        std::string out = "ok";
        for (unsigned i = 0; i < points->components.numenabled; ++i) {
            const SCompactPoolHandle handle = points->components.HandleFromCompactIndex(i);
            const NRadGame::SR14SpawnPointCI &ci = points->components.entries[i];
            const C3Vector at = ci.htransform.ComponentSystem<CTransformCS>()->ComputeLocalToWorldTransfQ(ci.htransform.Component()).T();
            if (w.size() == 2) {
                char text[120];
                snprintf(text, sizeof(text), " | %u: %.0f %.0f %.0f %s", i, at.x, at.y, at.z, (*points->datatable)[ci.dataidx].checkpointevent.String());
                out += text;
            } else if (i == (unsigned)v[1]) {
                points->SetCurrent(handle);
                struct SOpen : NRadGame::CR14Game {
                    using NRadGame::CR14Game::ResetPlayer;
                };
                (gGame->*static_cast<void (NRadGame::CR14Game::*)(unsigned int)>(&SOpen::ResetPlayer))(1);  // 0 would be the first point of the level
                return "ok";
            }
        }
        return w.size() == 2 ? out : "error no such spawn point";
    }
    if (w[0] == "heap" && w.size() == 2) {  // heap MB: limit of the streamed textures; the texture cache follows at its next update
        CGRenderConfig::SetTextureHeapSize((unsigned __int64)v[0] << 20);
        return "ok";
    }
    if (w[0] == "model" && w.size() == 3) {  // model ACTOR 0|1: shows or hides the models of an actor
        CncaGameSpace *gs = nullptr;
        SActor actor;
        for (unsigned __int64 i = 0; i < gGame->gamespaces.Used(); ++i)
            if (gGame->gamespaces.GetValue(i)->LocalActor(Symbol(w[1]), actor)) {
                gs = gGame->gamespaces.GetValue(i);
                break;
            }
        CModelCS *models = gs ? gs->FindComponentSystem<CModelCS>() : nullptr;
        if (!models)
            return "error no such actor: " + w[1];
        int n = 0;
        SComponentID id;
        for (unsigned found = models->FirstActorComponent(actor, id); found; found = models->NextActorComponent(id), ++n)
            models->SetVisible(models->Component(id.actor, id.componentname), v[1] != 0);
        return "ok " + std::to_string(n) + " models";
    }
    return "";
}
std::string GameCommand(const std::string &line) {
    const std::string photo = PhotoCommand(line);
    if (!photo.empty())
        return photo;
    if (line == "newgame") {
        gGame->NewGame();
        return "ok";
    }
    if (line == "continue") {  // the last checkpoint of the active save slot
        gGame->ContinueGame();
        return "ok";
    }
    if (!line.compare(0, 4, "env ")) {  // env NAME VALUE, for example "env LEQ_TRACE now"
        const size_t at = line.find(' ', 4);
        return at != std::string::npos && !SetEnv(line.substr(4, at - 4).c_str(), line.c_str() + at + 1) ? "ok" : "error env NAME VALUE";
    }
    if (line == "game") {
        static const char *const kModes[] = {"boot", "menu", "menu unpaused", "gameplay", "to menu", "to gameplay", "to multiplayer"};
        const unsigned mode = gGame->GameMode();
        std::string out = std::string("ok ") + (mode < 7 ? kModes[mode] : "?");
        List(out, gGame->gamespaces, "on");
        List(out, gGame->disabledgamespaces, "off");
        using namespace ::NRadEngine;
        if (CCameraNode *camera = CGlobal<CEngine>::Instance()->CameraNode(0)) {  // in the space of the levels; the game moves the world when this is 100 m away from the origin
            const C3Vector at = camera->FullLocalTransform().T();
            char text[80];
            snprintf(text, sizeof(text), " | head %.1f %.1f %.1f", at.x, at.y, at.z);
            out += text;
        }
        return out;
    }
    if (line == "fx") {
        const auto &s = *::NRadEngine::CGlobal<::NRadEngine::CGFullScreenEffectSettings>::Instance();
        char text[700];
        snprintf(text, sizeof(text), "ok exposure flags %x %g key %g min %g max %g rate %g delay %u offset %g | alt %g | tone %u %g %g %g %g %g | tint %g %g %g scalar %g saturation %g %g %g %g inversion %g | bloom %g %g | vignette %g %g",
            *(const unsigned *)&s.exposure.flags, s.exposure.exposure, s.exposure.autoexposurekeyvalue, s.exposure.autoexposuremin, s.exposure.autoexposuremax, s.exposure.adaptationrate, s.exposure.exposuredelay, s.exposure.exposureoffset,
            s.altexposure.offset, s.tonemapping.type, s.tonemapping.shoulderstrength, s.tonemapping.linearstrength, s.tonemapping.linearangle, s.tonemapping.toestrength, s.tonemapping.whitepoint,
            s.screentint.tint.r, s.screentint.tint.g, s.screentint.tint.b, s.screentint.tintscalar, s.screentint.saturation, s.screentint.saturationlevels.r, s.screentint.saturationlevels.g, s.screentint.saturationlevels.b, s.screentint.colorinversion,
            s.bloom.magnitude, s.bloom.exposureoffset, s.vignette.curve, s.vignette.exposureoffset);
        return text;
    }
#ifdef LEQ_ANDROID
    if (line == "memdump") {  // owners of the memory, see leq_mem.h
        size_t bytes, blocks;
        if (!gMemTrack)
            return "error set property debug.leq.mem to 1 before the start";
        if (!MemDump((std::string(DataRoot()) + "/mem.txt").c_str(), bytes, blocks))
            return "error cannot write mem.txt";
        return "ok " + std::to_string(bytes >> 20) + " MB in " + std::to_string(blocks) + " blocks";
    }
    if (line == "mem") {  // quality settings in effect and the process's memory
        typedef ::NRadEngine::CGRenderConfig C;
        std::string out = "ok texture heap " + std::to_string(C::TextureHeapSize() >> 20) + " MB, mips " + std::to_string(C::MaxStreamedTextureMips()) + ", shadow map " + std::to_string(C::ShadowMapSize()) + ", cascades " +
                          std::to_string(C::ShadowCascadeMapSize());
        if (FILE *f = fopen("/proc/self/status", "re")) {
            char text[200];
            while (fgets(text, sizeof(text), f))
                if (!strncmp(text, "VmRSS", 5) || !strncmp(text, "RssAnon", 7) || !strncmp(text, "RssFile", 7) || !strncmp(text, "RssShmem", 8) || !strncmp(text, "VmSwap", 6)) {
                    text[strcspn(text, "\n")] = 0;
                    out += std::string(" | ") + text;
                }
            fclose(f);
        }
        return out;
    }
#endif
    {  // set NAME 0|1: switches of the renderer
        char name[32] = "";
        int v = -1;
        typedef ::NRadEngine::CGRenderConfig C;
        const struct {
            const char *name;
            void (*set)(unsigned int);
            unsigned int (*get)();
        } switches[] = {{"taa", C::SetEnableTemporalAA, C::EnableTemporalAA}, {"multires", C::SetEnableMultiResVR, C::EnableMultiResVR}, {"bloom", C::SetEnableBloom, C::EnableBloom}, {"resolve", C::SetEnableCustomResolve, C::EnableCustomResolve}, {"autores", C::SetEnableAutoResolution, C::EnableAutoResolution}};
        // numbers in percent or steps: lod (distance scale of the mesh details), scale (picture size, with autores 0), lights (1, 2 or 4),
        // hicut and medcut (zones of multires), sharp
        if (sscanf(line.c_str(), "set %31s %d", name, &v) == 2 && v >= 0) {
            if (!strcmp(name, "lod"))
                return C::SetGlobalLODDistanceScale((float)::NRadEngine::CMath::Max(v, 1) * 0.01f), "ok";
            if (!strcmp(name, "scale"))
                return C::SetCustomViewportScale(0, (float)::NRadEngine::CMath::Max(v, 10) * 0.01f), "ok";
            if (!strcmp(name, "fixedres")) {  // part of the eye picture that is drawn, in percent (default 100); 0: the dynamic resolution
                C::SetManualResolutionScale(v ? (float)v * 0.01f : 1.0f);
                return C::SetEnableAutoResolution(v == 0), "ok";
            }
            if (!strcmp(name, "hicut") || !strcmp(name, "medcut"))  // with multires: part of the picture in full and in medium resolution (50, 87)
                return name[0] == 'h' ? C::SetVRHiResolutionCutoff((float)v * 0.01f) : C::SetVRMedResolutionCutoff((float)v * 0.01f), "ok";
            if (!strcmp(name, "sharp"))  // sharpening of the finished picture; 0 saves its pass
                return C::SetSharpeningAmount((float)v * 0.01f), "ok " + std::to_string(C::SharpeningAmount());
            if (!strcmp(name, "props")) {  // "high performance mode" of the PC: more loose things in the levels. Before the level loads
                if (!gGame)
                    return "error no game yet";
                const_cast<::NRadEngine::NRadGame::SR14GameSettings &>(gGame->GameSettings()).SetHighPerformanceMode(v != 0);
                static_cast<::NRadEngine::CncaGame *>(gGame)->GameSettings().SetHighPropDensity(v != 0);
                return "ok";
            }
#ifdef LEQ_ANDROID  // changes of the engine that only the Quest build has
            if (!strcmp(name, "pieces")) {  // 0: actors are drawn whole again; the reply counts the pieces since the last call
                uint64_t tested, dropped;
                PiecesCount(tested, dropped);
                gPieces = v != 0;
                return "ok tested " + std::to_string(tested) + " dropped " + std::to_string(dropped);
            }
            if (!strcmp(name, "simplify")) {  // allowed error of coarser static meshes in hundredths of a pixel; the reply counts triangles since the last call
                unsigned long long full, drawn;
                LevelsCount(full, drawn);
                gLevelPixels = v * 0.01f;
                return "ok full " + std::to_string(full) + " drawn " + std::to_string(drawn);
            }
            if (!strcmp(name, "crowd"))
                return gLevelCrowd = v * 0.01f, "ok";
            if (!strcmp(name, "statesort"))
                return gStateSort = v, "ok";
            if (!strcmp(name, "allslices"))
                return gAllSlices = v, "ok";
            if (!strcmp(name, "fewtris"))
                return gFewTriangles = v, "ok";
            if (!strcmp(name, "x64")) {  // the scripts: 0 interpreter, 1 translated to arm64 (leq_x64_jit.inl)
                X64SetMode(v != 0);
                const SX64JitStats &t = X64Stats();
                char reply[400];
                snprintf(reply, sizeof(reply), "ok x64 %d: %llu scripts from files; translated %llu functions, %llu instructions, %llu KB of code in %.1f ms of CPU time, %llu left to the interpreter %s", X64Mode(),
                         (unsigned long long)t.files, (unsigned long long)t.functions, (unsigned long long)t.guest, (unsigned long long)t.bytes >> 10, t.ns * 1e-6, (unsigned long long)t.refused, t.why);
                return reply;
            }
            if (!strcmp(name, "noprepass"))
                return gNoPrepass = v, "ok";
            if (!strcmp(name, "lessequal"))
                return gLessEqual = v, "ok";
            if (!strcmp(name, "gutter"))
                return gGutter = v != 0, "ok";
            if (!strcmp(name, "emptyoutline"))
                return gEmptyOutline = v != 0, "ok";
            if (!strcmp(name, "bloomborder"))
                return gBloomBorder = v != 0, "ok";
            if (!strcmp(name, "spacewarp"))
                return gSpaceWarp = v, "ok";
            if (!strcmp(name, "layerfilter"))
                return gLayerFilter = v, "ok";
            if (!strcmp(name, "camspin"))
                return gCameraSpin = v, "ok";
            if (!strcmp(name, "warpscale"))
                return gWarpScale = v, "ok";
            if (!strcmp(name, "warpmark"))
                return gWarpMark = v, "ok";
            if (!strcmp(name, "warpflip"))
                return gWarpFlip = v, "ok";
            if (!strcmp(name, "restjump"))
                return gRestJump = v, "ok";
            if (!strcmp(name, "spinwait"))
                return gSpinWait = v != 0, "ok";
            if (!strcmp(name, "tasksleep"))
                return gTaskSleep = v != 0, "ok";
            if (!strcmp(name, "mipevery"))
                return gMipEvery = v, "ok";
            if (!strcmp(name, "smallmap"))
                return gSmallMap = v, "ok";
            if (!strcmp(name, "pairspan"))
                return gPairSpan = v < 1 ? 1 : v, "ok";
            if (!strcmp(name, "taskwait"))
                return gTaskWait = v != 0, "ok";
            if (!strcmp(name, "strictedge"))
                return gStrictEdge = v != 0, "ok";
#endif
            if (!strcmp(name, "ipd"))
                return gRuntimeIpd = v != 0, "ok " + std::to_string(EyeSeparation() * 1000) + " mm";
            if (!strcmp(name, "aligneyes"))
                return gAlignEyes = v != 0, "ok";
            if (!strcmp(name, "rim"))
                return gRim = v != 0, "ok";
            if (!strcmp(name, "history"))
                return gHistory = v != 0, "ok";
            if (!strcmp(name, "whole"))  // 1: copies take the whole target again, not only the part that was drawn
                return gWholeTargets = v != 0, "ok";
            if (!strcmp(name, "lights"))
                return C::SetLightQualityLevel((::NRadEngine::ELightQualityLevel)v), "ok";
        }
        if (line == "set" || sscanf(line.c_str(), "set %31s %d", name, &v) == 2) {
            std::string out = "ok";
            for (const auto &s : switches) {
                if (v >= 0 && !strcmp(name, s.name))
                    s.set((unsigned)v);
                out += std::string(" ") + s.name + " " + std::to_string(s.get());
            }
            return out;
        }
    }
    return "error unknown command: " + line;
}
}  // namespace NLeq

void leqGameTick(::NRadEngine::NRadGame::CR14Game &game) {
    NLeq::gGame = &game;
#ifndef LEQ_ANDROID
    static const bool started = (NLeq::TestStart(), true);
    (void)started;
#endif
    static bool worn;
    if (NLeq::gWorn && !worn) {  // somebody put the headset on during a test: the game runs again, seen from the head
        worn = true;
        game.clock->SetTimeScale(1.0f);
        NLeq::gCamera.on = false;
    }
#ifdef LEQ_ANDROID
    NLeq::BoostWhileLoading(NLeq::gLevelsLoading > 0);
#endif
    NLeq::TestGameThread();
}
