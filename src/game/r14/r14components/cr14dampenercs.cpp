#include "game/r14/r14components/cr14dampenercs.h"
#include <stddef.h>
namespace NRadEngine { class CPhysicsCS; }
namespace NRadEngine { namespace NRadGame { class CR14TouchInteractCS; }}
namespace NRadEngine { class CModelCS; }
namespace NRadEngine { class CTransformCS; }
namespace NRadEngine { namespace NRadGame { namespace  {
struct SInitDampenerCI {
public:
    ::NRadEngine::CPhysicsCS * pcs;
    ::NRadEngine::NRadGame::CR14TouchInteractCS * tics;
    ::NRadEngine::CModelCS * mcs;
    ::NRadEngine::CTransformCS * tcs;
};
}}}
static_assert(sizeof(::NRadEngine::NRadGame::SInitDampenerCI) == 32, "sizeof NRadEngine::NRadGame::SInitDampenerCI");
static_assert(offsetof(::NRadEngine::NRadGame::SInitDampenerCI, pcs) == 0, "offsetof NRadEngine::NRadGame::SInitDampenerCI::pcs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitDampenerCI, tics) == 8, "offsetof NRadEngine::NRadGame::SInitDampenerCI::tics");
static_assert(offsetof(::NRadEngine::NRadGame::SInitDampenerCI, mcs) == 16, "offsetof NRadEngine::NRadGame::SInitDampenerCI::mcs");
static_assert(offsetof(::NRadEngine::NRadGame::SInitDampenerCI, tcs) == 24, "offsetof NRadEngine::NRadGame::SInitDampenerCI::tcs");
#include "engine/libs/components/cmodelcs.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "game/r14/r14utils/cr14utils.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/essentials/utils.h"
#include "game/r14/r14game/cr14game.h"
#include <limits>
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/simulation/cclock.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/os/thread/csysthread.h"

namespace NRadEngine { namespace NRadGame {
int SR14DampenerCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hpool) {
    s.Copy(dampening);
    s.Copy(defaultlineardecel);
    s.Copy(defaultangulardecel);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14DampenerCS::OnComponentRecycled(SCompactPoolHandle comp) {
    SR14DampenerCI &ci = components.Get(comp);
    ci.ph.generation++;
    ci.th.generation++;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14DampenerCS::InitDampenerCI(SR14DampenerCI& ci,const SR14DampenerCD::SProperties& cd,SComponentID compid,SCompactPoolHandle,unsigned __int64 dataidx,void* userdata) {
    auto systems=static_cast<CComponentSystem**>(userdata);
    ci.dataidx=dataidx;
    ci.dampening=0;
    ci.defaultlineardecel=cd.lineardecel;
    ci.defaultangulardecel=cd.angulardecel;
    ci.ph=systems[0]->Component(compid.actor,kEmptySymbol);
    if(systems[1]) ci.th=systems[1]->Component(compid.actor,kEmptySymbol);
    if(systems[2]) ci.modelhandle=systems[2]->Component(compid.actor,kEmptySymbol);
    ci.transformhandle=systems[3]->Component(compid.actor,kEmptySymbol);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14DampenerCS::SaveLoadInternal(CGameSaveStream &s) { return SaveLoadComponentInstances(s, components); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14DampenerCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine {
namespace NRadGame {
int CR14DampenerCS::Initialize()
{
    int erval = CComponentSystem::Initialize();
    if (erval == 0) {
        SInitDampenerCI init;
        init.pcs = gamespace->GetST()->FindComponentSystem<CPhysicsCS>();
        init.tics = gamespace->GetST()->FindComponentSystem<CR14TouchInteractCS>();
        init.mcs = gamespace->GetST()->FindComponentSystem<CModelCS>();
        init.tcs = gamespace->GetST()->FindComponentSystem<CTransformCS>();
        playernav.Find(gamespace, CR14Utils::kActorIDPlayer, kEmptySymbol);
        erval = InitializeComponentsFromData(datatable, components, &CR14DampenerCS::InitDampenerCI, &init);
    }
    return erval;
}
}
}
namespace NRadEngine { namespace NRadGame {
int CR14DampenerCS::Shutdown() {
    components.Shutdown();
    datatable = nullptr;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine {
extern const unsigned __int64 kR14DampenerPooledMaxUndampened;
extern const unsigned __int64 kR14DampenerPooledMaxUndampenedHighPerformanceMode;
namespace NRadGame {
void CR14DampenerCS::UpdateGlobal()
{
    CTable<CR14DampenerCS *> systems(CMemParmsT<unsigned __int64>(gamespace->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance()));
    GlobalGetST(systems);

    struct SPooledDampeningMRU {
        CComponentHandle<CR14DampenerCS> comp;
        float lastusedtime;
        SPad<4> pad_;
    };
    const unsigned __int64 maxundampened = gamespace->GameMT<CR14Game>()->GameSettings().HighPerformanceMode() ? kR14DampenerPooledMaxUndampenedHighPerformanceMode : kR14DampenerPooledMaxUndampened;
    CTable<SPooledDampeningMRU> mru(CMemParmsT<unsigned __int64>(maxundampened, 0, CThreadData<CStackAllocator, 0>::Instance()));
    auto compare = [](const SPooledDampeningMRU &a, const SPooledDampeningMRU &b) {
        return -CompareSimpleTypes<float, float>::Compare(a.lastusedtime, b.lastusedtime);
    };
    unsigned __int64 nnotdampened = 0;

    for (unsigned __int64 i = 0, used = systems.Used(); i < used; ++i) {
        CR14DampenerCS *cs = systems[i];
        for (unsigned __int64 ciidx = 0, ciidxused = cs->components.numenabled; ciidx < ciidxused; ++ciidx) {
            SR14DampenerCI &ci = cs->components.entries[ciidx];
            const SR14DampenerCD::SProperties &cd = (*cs->datatable)[ci.dataidx];
            if (cd.flags.False(0x10))
                continue;
            CPhysicsCS::MT *pcs = cs->gamespace->FindComponentSystemMT<CPhysicsCS>();
            if (!pcs->Enabled(ci.ph))
                continue;
            if (!mru.Full()) {
                mru.Grow();
                SPooledDampeningMRU &last = mru.GetLast();
                last.comp.Set(cs->GetMT(), cs->components.HandleFromCompactIndex((unsigned short)ciidx));
                last.lastusedtime = ci.lastusedtime;
                mru.Sort(compare);
                ci.pooleddampening = 0;
                ++nnotdampened;
            } else {
                SPooledDampeningMRU &last = mru.GetLast();
                if (ci.lastusedtime > last.lastusedtime) {
                    CR14DampenerCS *evictcs = last.comp.ComponentSystem<CR14DampenerCS>()->GetST();
                    SR14DampenerCI &evictci = evictcs->components.Get(last.comp.Component());
                    RAD_ASSERT(evictci.pooleddampening == false);
                    evictci.pooleddampening = 1;
                    --nnotdampened;
                    last.comp.Set(cs->GetMT(), cs->components.HandleFromCompactIndex((unsigned short)ciidx));
                    last.lastusedtime = ci.lastusedtime;
                    mru.Sort(compare);
                    ci.pooleddampening = 0;
                    ++nnotdampened;
                } else {
                    ci.pooleddampening = 1;
                }
            }
        }
    }
    RAD_ASSERT(nnotdampened == mru.Used());
}
}
}

namespace NRadEngine {
namespace NRadGame {
void CR14DampenerCS::Update()
{
    float dt = GameSpaceClock()->TimeDelta();
    CPhysicsCS::MT *pcs = gamespace->FindComponentSystemMT<CPhysicsCS>();
    CR14TouchInteractCS::MT *tics = gamespace->FindComponentSystemMT<CR14TouchInteractCS>();
    CModelCS::MT *mcs = gamespace->FindComponentSystemMT<CModelCS>();
    CTransformCS::MT *tcs = gamespace->FindComponentSystemMT<CTransformCS>();

    for (unsigned short i = 0; i < components.numenabled; ++i) {
        SR14DampenerCI &ci = components.entries[i];
        if (tics && tics->IsComponentValid(ci.th) && tics->Held(ci.th)) {
            ci.dampening = 0;
            continue;
        }
        if (!pcs->Enabled(ci.ph))
            continue;

        const SR14DampenerCD::SProperties &cd = (*datatable)[ci.dataidx];
        float lindecel = ci.defaultlineardecel;
        float angdecel = ci.defaultangulardecel;

        if (cd.flags.True(0x10)) {
            unsigned int used = 0;
            C3Vector vel = pcs->LocalVelocity(ci.ph);
            if (vel.SquaredMag() > 0.0100000007f) {
                if ((vel - ci.pooleddampeningprevvel).SquaredMag() > 9.99999975e-05f && vel.SquaredMag() >= ci.pooleddampeningprevvel.SquaredMag() * 0.5f) {
                    ci.lastusedtime = GameSpaceClock()->TotalUnpausedTimeSeconds();
                    used = 1;
                }
            }
            C3Vector omega = pcs->LocalAngularVelocity(ci.ph);
            if (!used && omega.SquaredMag() > 0.0100000007f) {
                if ((omega - ci.pooleddampeningprevomega).SquaredMag() > 9.99999975e-05f && omega.SquaredMag() > ci.pooleddampeningprevomega.SquaredMag() * 0.5f) {
                    ci.lastusedtime = GameSpaceClock()->TotalUnpausedTimeSeconds();
                    used = 1;
                }
            }
            if (ci.pooleddampening && !used) {
                lindecel = cd.pooledlineardecel;
                angdecel = cd.pooledangulardecel;
            }
            ci.pooleddampeningprevvel = vel;
            ci.pooleddampeningprevomega = omega;
        }

        if (cd.flags.True(2)) {
            unsigned int dampening = 0;
            if (cd.flags.True(4)) {
                unsigned int offscreen = !mcs->SceneVisible(ci.modelhandle);
                if (offscreen) {
                    float curtime = GameSpaceClock()->TotalUnpausedTimeSeconds();
                    if (ci.firsttimeoffscreen == std::numeric_limits<float>::infinity())
                        ci.firsttimeoffscreen = curtime;
                    if (curtime - ci.firsttimeoffscreen > cd.conditionaldampeningoffscreentime)
                        dampening = 1;
                }
            }
            if (!dampening && cd.flags.True(8)) {
                C3Vector playerworldpos = playernav.ComponentSystem<CR14PlayerNavCS>()->FinalTransform(playernav.Component()).T();
                C3Vector worldpos = tcs->ComputeLocalToWorldTransfQ(ci.transformhandle).T();
                float sqdistance = (playerworldpos - worldpos).SquaredMag();
                if (sqdistance > cd.conditionaldampeningdistance * cd.conditionaldampeningdistance)
                    dampening = 1;
            }
            if (dampening) {
                lindecel = cd.conditionallineardecel;
                angdecel = cd.conditionalangulardecel;
            }
        }

        unsigned int dirty = 0;
        if (lindecel != 0.0f) {
            C3Vector vel = pcs->LocalVelocity(ci.ph);
            float linspeed = vel.Mag();
            if (CMath::FuzzyCmpNE(linspeed, 0.0f, 4.76837158e-07f)) {
                dirty = 1;
                vel /= linspeed;
                linspeed = CMath::Max(linspeed - lindecel * dt, 0.0f);
                C3Vector newvel = vel * linspeed;
                PH_VALIDATE(newvel);
                pcs->DeferredSetLocalVelocity(ci.ph, newvel);
                ci.pooleddampeningprevvel = newvel;
            }
        }
        if (angdecel != 0.0f) {
            C3Vector omega = pcs->LocalAngularVelocity(ci.ph);
            float angspeed = omega.Mag();
            if (CMath::FuzzyCmpNE(angspeed, 0.0f, 4.76837158e-07f)) {
                dirty = 1;
                omega /= angspeed;
                angspeed = CMath::Max(angspeed - angdecel * dt, 0.0f);
                C3Vector newangvel = omega * angspeed;
                PH_VALIDATE(newangvel);
                pcs->DeferredSetLocalAngularVelocity(ci.ph, newangvel);
                ci.pooleddampeningprevomega = newangvel;
            }
        }
        ci.dampening = dirty;
    }
}
}
}

namespace NRadEngine { namespace NRadGame {
void CR14DampenerCS::SetLinearDecel(SCompactPoolHandle hpool, float val) const {
    SR14DampenerCI &ci = components.Get(hpool);
    const RAD_LONG oldval = bitcast_<RAD_LONG>(ci.defaultlineardecel);
    const RAD_LONG newval = bitcast_<RAD_LONG>(val);
    volatile RAD_LONG *target = (volatile RAD_LONG *)&ci.defaultlineardecel;
    CSysThread::AtomicUpdateVariable32(target, oldval, newval);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14DampenerCS::SetAngularDecel(SCompactPoolHandle hpool, float val) const {
    SR14DampenerCI &ci = components.Get(hpool);
    const RAD_LONG oldval = bitcast_<RAD_LONG>(ci.defaultangulardecel);
    const RAD_LONG newval = bitcast_<RAD_LONG>(val);
    volatile RAD_LONG *target = (volatile RAD_LONG *)&ci.defaultangulardecel;
    CSysThread::AtomicUpdateVariable32(target, oldval, newval);
}
}}
