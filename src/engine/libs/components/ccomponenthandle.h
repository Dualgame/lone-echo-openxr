#pragma once
#include "components/scomponentid.h"
#include "containers/ccompactpool.h"
#include "game/cncagamespace.h"

namespace NRadEngine {

class CncaGame;
class CGameSaveStream;
class CGameSaveStream;
struct SActorGUID;
template <class T> class CLocalComponentHandle;

template <class T> class CComponentHandle {
public:
    CncaGame *game;
    CSymbol64 gamespace;
    CSymbol64 compsys;
    SActor actor;
    SCompactPoolHandle comp;
    unsigned int transerable;
    CSymbol64 compname;
protected:
    void RefreshActor();
    template <class C> void SetT(typename C::MT *compsys_, SCompactPoolHandle comp_) {
        C *cs = compsys_;
        if (cs) {
            CncaGameSpace::MT *gs = cs->GameSpaceMT();
            game = gs->Game();
            gamespace = gs->LevelName();
            compsys = cs->Identity();
            comp = comp_;
            compname = cs->ComponentID(comp_).componentname;
            RefreshActor();
        } else {
            game = 0;
            gamespace = kEmptySymbol;
            compsys = kEmptySymbol;
            comp.Invalidate();
            compname = kEmptySymbol;
            actor = SActor();
            transerable = 0;
        }
        comp = comp_;
    }
public:
    CComponentHandle() : game(0) {}
    CComponentHandle(CncaGameSpace::MT *gs, CSymbol64 actornodeid, CSymbol64 componentname) : game(0) { Find(gs, actornodeid, componentname); }
    CComponentHandle(CncaGameSpace::MT *gs, const SActorGUID &actor, CSymbol64 componentname) : game(0) { Find(gs, actor, componentname); }
    CComponentHandle(CncaGameSpace::MT *gs, SActor actor, CSymbol64 componentname) : game(0) { Find(gs, actor, componentname); }
    CComponentHandle(CLocalComponentHandle<T>);
    void Find(CncaGameSpace::MT *, CSymbol64, CSymbol64);
    void Find(CncaGameSpace::MT *, const SActorGUID &, CSymbol64);
    void Find(CncaGameSpace::MT *, SActor, CSymbol64);
    template <class T2> void Find(CComponentHandle<T2> &, CSymbol64);
    template <class M> void Set(M *cs, SCompactPoolHandle h) { SetT<T>(cs, h); }
    CncaGameSpace::MT *GamespaceMT() const;
    template <class C> typename C::MT *ComponentSystem();
    template <class C> const typename C::MT *ComponentSystem() const;
    SCompactPoolHandle Component() const;
    unsigned int Valid() const {
        const typename T::MT *cs = ComponentSystem<T>();
        return game && cs && cs->IsComponentValid(Component());
    }
    void Invalidate() { game = 0; }
    SActor Actor();
    CSymbol64 NodeID();
    static __int64 Compare(const CComponentHandle &a, const CComponentHandle &b);
    unsigned int operator==(const CComponentHandle &rhs) const { return Compare(*this, rhs) == 0; }
    unsigned int operator!=(const CComponentHandle &rhs) const { return Compare(*this, rhs) != 0; }
    void SaveLoad(CGameSaveStream &, CncaGame &);
};

template <class T> void FindCompSystemAndPoolHandle(T *&compsys, SCompactPoolHandle &comp, CncaGameSpace::MT *gamespace, SActor actor, CSymbol64 name) {
#ifdef _MSC_VER
    const CTable<typename T::MT *> *compsystemsoftype = gamespace->template FindComponentSystemsOfTypeMT<T>();
#else  // clang finds the constructor of that name with typename
    const CTable<struct T::MT *> *compsystemsoftype = gamespace->template FindComponentSystemsOfTypeMT<T>();
#endif
    if (compsystemsoftype) {
        const CTable<typename T::MT *> &compsystems = *compsystemsoftype;
        for (unsigned __int64 i = 0; i < compsystems.Used(); ++i) {
            compsys = compsystems[i];
            comp = compsys->Component(actor, name);
            if (compsys->IsComponentValid(comp))
                break;
            else
                compsys = 0;
        }
    } else {
        compsys = 0;
    }
}
template <class T> void FindCompSystemAndPoolHandle(T *&compsys, SCompactPoolHandle &comp, CncaGameSpace::MT *gamespace, CSymbol64 actornodeid, CSymbol64 name) {
    SActor actor((unsigned short)0xffff);
    if (gamespace && gamespace->LocalActor(actornodeid, actor))
        FindCompSystemAndPoolHandle<T>(compsys, comp, gamespace, actor, name);
    else
        compsys = nullptr;
}
template <class T> void FindAnyCompSystemAndPoolHandlePreferEnabled(T *&, SCompactPoolHandle &, CncaGameSpace::MT *, SActor);

template <class T> class CLocalComponentHandle {
public:
    T *compsys;
    SCompactPoolHandle comp;
    SPad<4> pad_;
    CLocalComponentHandle() : compsys(0) {}
    CLocalComponentHandle(CncaGameSpace::MT *gs, SActor actor, CSymbol64 componentname) : compsys(0) { Find(gs, actor, componentname); }
    CLocalComponentHandle(CncaGameSpace::MT *gs, CSymbol64 actornodeid, CSymbol64 componentname) : compsys(0) { Find(gs, actornodeid, componentname); }
    template <class M> void Set(M *cs, SCompactPoolHandle h) { SetT<T>(cs, h); }
    template <class C> void SetT(typename C::MT *cs, SCompactPoolHandle h) { compsys = cs; comp = h; }
    void Find(CncaGameSpace::MT *gs, SActor actor, CSymbol64 name) { FindCompSystemAndPoolHandle<T>(compsys, comp, gs, actor, name); }
    void Find(CncaGameSpace::MT *gs, CSymbol64 actornodeid, CSymbol64 name) { FindCompSystemAndPoolHandle<T>(compsys, comp, gs, actornodeid, name); }
    template <class T2> void Find(CLocalComponentHandle<T2> &, CSymbol64);
    SCompactPoolHandle Component() const { return comp; }
    unsigned int Valid() const {
        const typename T::MT *cs = ComponentSystem<T>();
        return cs && cs->IsComponentValid(comp);
    }
    void Invalidate() { compsys = 0; }
    unsigned int operator==(const CLocalComponentHandle &rhs) const {
        return ComponentSystem<T>() == rhs.template ComponentSystem<T>() && Component() == rhs.Component();
    }
    unsigned int operator!=(const CLocalComponentHandle &rhs) const { return !(*this == rhs); }
    void IncrementGeneration() { comp.generation++; }
    void SaveLoad(CGameSaveStream &, CncaGame &);
    template <class C> typename C::MT *ComponentSystem() { return prcast_<C>(compsys)->GetMT(); }
    template <class C> const typename C::MT *ComponentSystem() const { return prcast_<C>(compsys)->GetMT(); }
};

template <class T> void CComponentHandle<T>::Find(CncaGameSpace::MT *gs, SActor actor, CSymbol64 name) {
    if (!gs) {
        SetT<T>(0, SCompactPoolHandle());
    } else {
        game = gs->game;
        typename T::MT *cs = 0;
        const CTable<typename T::MT *> *compsystemsoftype = gs->template FindComponentSystemsOfTypeMT<T>();
        if (compsystemsoftype) {
            const CTable<typename T::MT *> &compsystems = *compsystemsoftype;
            for (unsigned __int64 i = 0; i < compsystems.Used(); i++) {
                cs = compsystems[i];
                comp = cs->Component(actor, name);
                if (cs->IsComponentValid(comp))
                    break;
                else
                    cs = 0;
            }
        }
        SetT<T>(cs, comp);
    }
}

template <class T> void CComponentHandle<T>::Find(CncaGameSpace::MT *gs, CSymbol64 actornodeid, CSymbol64 name) {
    typename T::MT *cs = 0;
    SActor actor;
    CncaGameSpace::MT *actorgs;
    if (gs && gs->ActorMT(actornodeid, actorgs, actor)) {
        const CTable<typename T::MT *> *compsystemsoftype = actorgs->template FindComponentSystemsOfTypeMT<T>();
        if (compsystemsoftype) {
            const CTable<typename T::MT *> &compsystems = *compsystemsoftype;
            for (unsigned __int64 i = 0; i < compsystems.Used(); i++) {
                cs = compsystems[i];
                comp = cs->Component(actor, name);
                if (cs->IsComponentValid(comp))
                    break;
                else
                    cs = 0;
            }
        }
        SetT<T>(cs, comp);
    } else {
        SetT<T>(0, SCompactPoolHandle());
    }
}
template <class T> template <class T2> void CComponentHandle<T>::Find(CComponentHandle<T2> &from, CSymbol64 name) {
    typename T2::MT *fromcs = from.template ComponentSystem<T2>();
    SCompactPoolHandle fromcomp = from.Component();
    CncaGameSpace::MT *gs = from.GamespaceMT();
    if (gs) {
        SActor actor = fromcs->ComponentOwner(fromcomp);
        typename T::MT *cs = 0;
        const CTable<typename T::MT *> *compsystemsoftype = gs->template FindComponentSystemsOfTypeMT<T>();
        if (compsystemsoftype) {
            const CTable<typename T::MT *> &compsystems = *compsystemsoftype;
            for (unsigned __int64 i = 0; i < compsystems.Used(); i++) {
                cs = compsystems[i];
                comp = cs->Component(actor, name);
                if (cs->IsComponentValid(comp))
                    break;
                else
                    cs = 0;
            }
        }
        SetT<T>(cs, comp);
    } else {
        SetT<T>(0, SCompactPoolHandle());
    }
}
template <class T> template <class T2> void CLocalComponentHandle<T>::Find(CLocalComponentHandle<T2> &from, CSymbol64 name) {
    typename T2::MT *fromcs = from.template ComponentSystem<T2>();
    SCompactPoolHandle fromcomp = from.Component();
    CncaGameSpace::MT *gs = fromcs->GameSpaceMT();
    if (gs) {
        SActor actor = fromcs->ComponentOwner(fromcomp);
        typename T::MT *cs = 0;
        const CTable<typename T::MT *> *compsystemsoftype = gs->template FindComponentSystemsOfTypeMT<T>();
        if (compsystemsoftype) {
            const CTable<typename T::MT *> &compsystems = *compsystemsoftype;
            for (unsigned __int64 i = 0; i < compsystems.Used(); i++) {
                cs = compsystems[i];
                comp = cs->Component(actor, name);
                if (cs->IsComponentValid(comp))
                    break;
                else
                    cs = 0;
            }
        }
        SetT<T>(cs, comp);
    } else {
        SetT<T>(0, SCompactPoolHandle());
    }
}

template <class T> void CComponentHandle<T>::Find(CncaGameSpace::MT *gs, const SActorGUID &guid, CSymbol64 name) {
    if (!gs) {
        SetT<T>(0, SCompactPoolHandle());
        return;
    }
    game = gs->game;
    CncaGameSpace *space = game->GameSpace(guid.gamespace);
    if (!space) {
        SetT<T>(0, SCompactPoolHandle());
        return;
    }
    typename T::MT *cs = 0;
    const SActor &actor = guid.actor;
    const CTable<typename T::MT *> *compsystemsoftype = space->template FindComponentSystemsOfTypeMT<T>();
    if (compsystemsoftype) {
        const CTable<typename T::MT *> &compsystems = *compsystemsoftype;
        for (unsigned __int64 i = 0; i < compsystems.Used(); i++) {
            cs = compsystems[i];
            comp = cs->Component(actor, name);
            if (cs->IsComponentValid(comp))
                break;
            else
                cs = 0;
        }
    }
    SetT<T>(cs, comp);
}

template <class T> template <class C> inline typename C::MT *CComponentHandle<T>::ComponentSystem() {
    if (game) {
        CncaGameSpace *gs = game->GameSpace(gamespace);
        if (transerable) {
            SActorGUID guid(gamespace, actor);
            SActorGUID curguid = game->CurrentActorGUID(guid);
            gs = game->GameSpace(curguid.gamespace);
        }
        if (gs) {
            C *cs = prcast_<C>(gs->FindComponentSystem(compsys));
            if (cs)
                return cs->GetMT();
        }
    }
    return 0;
}

template <class T> template <class C> inline const typename C::MT *CComponentHandle<T>::ComponentSystem() const {
    if (game) {
        CncaGameSpace *gs = game->GameSpace(gamespace);
        if (transerable) {
            SActorGUID guid(gamespace, actor);
            SActorGUID curguid = game->CurrentActorGUID(guid);
            gs = game->GameSpace(curguid.gamespace);
        }
        if (gs) {
            C *cs = prcast_<C>(gs->FindComponentSystem(compsys));
            if (cs)
                return cs->GetMT();
        }
    }
    return 0;
}

template <class T> inline CComponentHandle<T>::CComponentHandle(CLocalComponentHandle<T> local) : game(0) {
    if (local.Valid()) {
        typename T::MT *cs = local.template ComponentSystem<T>();
        CncaGameSpace::MT *gs = cs->gamespace;
        game = gs->Game();
        gamespace = gs->LevelName();
        compsys = cs->Identity();
        comp = local.Component();
        compname = cs->ComponentID(comp).componentname;
        RefreshActor();
    }
}

template <class T> inline SCompactPoolHandle CComponentHandle<T>::Component() const {
    SCompactPoolHandle h = comp;
    if (transerable) {
        const typename T::MT *cs = ComponentSystem<T>();
        if (cs) {
            SActorGUID guid(gamespace, actor);
            SActorGUID curguid = game->CurrentActorGUID(guid);
            h = cs->Component(curguid.actor, compname);
        }
    }
    return h;
}

template <class T> inline SActor CComponentHandle<T>::Actor() {
    SActor result = actor;
    if (transerable) {
        SActorGUID guid(gamespace, actor);
        SActorGUID curguid = game->CurrentActorGUID(guid);
        result = curguid.actor;
    }
    return result;
}

template <class T> inline CSymbol64 CComponentHandle<T>::NodeID() {
    return GamespaceMT()->ActorNodeID(Actor());
}

template <class T> inline CncaGameSpace::MT *CComponentHandle<T>::GamespaceMT() const {
    CncaGameSpace::MT *gs = 0;
    if (game) {
        gs = game->GameSpaceMT(gamespace);
        if (transerable) {
            SActorGUID guid(gamespace, actor);
            SActorGUID curguid = game->CurrentActorGUID(guid);
            gs = game->GameSpaceMT(curguid.gamespace);
        }
    }
    return gs;
}

template <class T> void CComponentHandle<T>::RefreshActor() {
    actor = SActor();
    transerable = 0;
    if (game) {
        CncaGameSpace::MT *gs = game->GameSpaceMT(gamespace);
        typename T::MT *cs = ComponentSystem<T>();
        if (gs && cs && cs->IsComponentValid(comp)) {
            actor = cs->ComponentOwner(comp);
            transerable = gs->ActorTransferable(actor);
            if (transerable) {
                SActorGUID guid(gamespace, actor);
                SActorGUID orig;
                orig = game->OriginalActorGUID(guid);
                gamespace = orig.gamespace;
                actor = orig.actor;
            }
        }
    }
}

template <class T> void CComponentHandle<T>::SaveLoad(CGameSaveStream &s, CncaGame &game_) {
    unsigned char valid = Valid() ? 1 : 0;
    s.Copy(valid);
    if (!valid) {
        if (s.Loading())
            Invalidate();
        return;
    }
    CSymbol64 actorname = kEmptySymbol;
    if (s.Saving()) {
        typename T::MT *cs = ComponentSystem<T>();
        actorname = cs->GameSpaceMT()->ActorNodeID(Actor());
        if (actor.genidx != 0xffff)
            actor.genidx = 0;
    }
    s.Copy(gamespace);
    s.Copy(compsys);
    s.Copy(actor);
    s.Copy(actorname);
    s.Copy(compname);
    s.Copy(transerable);
    if (s.Loading()) {
        SActor curactor;
        unsigned int foundcuractor = 0;
        unsigned int found = 0;
        game = &game_;
        CncaGameSpace::MT *gs = GamespaceMT();
        if (gs) {
            if (actor.poolidx == 0xffff)
                foundcuractor = gs->LocalActor(actorname, curactor);
            else
                foundcuractor = gs->LocalPooledActor(actorname, curactor);
            if (foundcuractor) {
                actor.idx = curactor.idx;
                typename T::MT *cs = (typename T::MT *)gs->FindComponentSystem(compsys);
                if (cs) {
                    found = 1;
                    comp = cs->Component(actor, compname);
                    if (transerable) {
                        SActorGUID guid;
                        guid = game->OriginalActorGUID(SActorGUID(gs->LevelName(), actor));
                        gamespace = guid.gamespace;
                        actor = guid.actor;
                    }
                }
            }
        }
        if (!found)
            Invalidate();
    }
}

template <class T> void CLocalComponentHandle<T>::SaveLoad(CGameSaveStream &s, CncaGame &game_) {
    unsigned char valid = Valid() ? 1 : 0;
    s.Copy(valid);
    if (!valid) {
        if (s.Loading())
            Invalidate();
        return;
    }
    SActor actor;
    CSymbol64 gamespacename = kEmptySymbol;
    CSymbol64 actorname = kEmptySymbol;
    CSymbol64 compname = kEmptySymbol;
    unsigned int transferable = 0;
    if (s.Saving()) {
        typename T::MT *cs = ComponentSystem<T>();
        CncaGameSpace::MT *gs = cs->GameSpaceMT();
        SComponentGUID compguid = cs->ComponentGUID(comp);
        actor = compguid.componentid.actor;
        gamespacename = gs->LevelName();
        actorname = gs->ActorNodeID(actor);
        compname = compguid.componentid.componentname;
        transferable = gs->ActorTransferable(actor);
        if (actor.genidx != 0xffff)
            actor.genidx = 0;
    }
    s.Copy(actor);
    s.Copy(gamespacename);
    s.Copy(actorname);
    s.Copy(compname);
    s.Copy(transferable);
    if (s.Loading()) {
        SActor curactor;
        unsigned int foundcuractor = 0;
        if (transferable) {
            SActorGUID guid(gamespacename, actor);
            SActorGUID curguid = game_.CurrentActorGUID(guid);
            if (curguid.gamespace != gamespacename) {
                CncaGameSpace *gs = game_.GameSpace(curguid.gamespace);
                compsys = gs ? gs->template FindComponentSystem<T>() : 0;
                if (compsys) {
                    comp = compsys->Component(curguid.actor, compname);
                    return;
                }
            }
        }
        CncaGameSpace *gs = game_.GameSpace(gamespacename);
        if (!gs) {
            Invalidate();
            return;
        }
        if (actor.poolidx == 0xffff)
            foundcuractor = gs->LocalActor(actorname, curactor);
        else
            foundcuractor = gs->LocalPooledActor(actorname, curactor);
        if (foundcuractor) {
            actor.idx = curactor.idx;
            Find(gs->GetMT(), actor, compname);
        } else {
            Invalidate();
        }
    }
}

template <class T> __int64 CComponentHandle<T>::Compare(const CComponentHandle &a, const CComponentHandle &b) {
    if (a.game == b.game) {
        if (a.gamespace == b.gamespace) {
            if (a.compsys == b.compsys)
                return SCompactPoolHandle::Compare(a.Component(), b.Component());
            return (__int64)a.compsys < (__int64)b.compsys ? -1 : 1;
        }
        return (__int64)a.gamespace < (__int64)b.gamespace ? -1 : 1;
    }
    return a.game < b.game ? -1 : 1;
}

}

#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/cgamesavestream.h"

namespace NRadEngine {
template <class T> void FindAnyCompSystemAndPoolHandlePreferEnabled(T *&compsys, SCompactPoolHandle &comp, CncaGameSpace::MT *gamespace, SActor actor) {
    const CTable<typename T::MT *> *compsystemsoftype = gamespace->template FindComponentSystemsOfTypeMT<T>();
    if (compsystemsoftype) {
        const CTable<typename T::MT *> &compsystems = *compsystemsoftype;
        for (unsigned __int64 i = 0; i < compsystems.Used(); ++i) {
            compsys = compsystems[i];
            comp = compsys->AnyEnabledComponent(actor);
            if (compsys->IsComponentValid(comp)) {
                break;
            } else {
                comp = compsys->AnyComponent(actor);
                if (compsys->IsComponentValid(comp))
                    break;
                else
                    compsys = 0;
            }
        }
    } else {
        compsys = 0;
    }
}
}
