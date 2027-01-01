#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/components/cactorlodcs.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/game/cncagame.h"
#include "engine/libs/game/sgamesettings.h"

#include "components/cactorlodcs.h"
#include "components/ccomponentsystem.h"
#ifdef LEQ_ANDROID
#include "leq_platform.h"
#endif

namespace NRadEngine {
int CActorLODCS::InitActorLODCI(SActorLODCI &ci, const SActorLODCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    ci.dataidx = dataidx;
    const SActor actor = ComponentOwner(comphandle);
    unsigned int shouldbeenabled = 1;
    if (cd.flags.True(2))
        shouldbeenabled &= gamespace->GameMT()->GameSettingsReadOnly().HighPropDensity();
    if (shouldbeenabled)
        gamespace->GetST()->LODEnableActor(actor);
    else
        gamespace->GetST()->LODDisableActor(actor);
    ci.enabledbylod = shouldbeenabled;
    return 0;
}
}

namespace NRadEngine {
CActorLODCS::CActorLODCS(const CComponentSystemInit &init) : CComponentSystem(init), datatable(0) {}
}

namespace NRadEngine {
CActorLODCS::~CActorLODCS() {}
}

namespace NRadEngine {
int CActorLODCS::Initialize() {
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CActorLODCS::InitActorLODCI, 0));
    UpdateMT(0, components.numenabled);
#ifdef LEQ_ANDROID
    unsigned int extra = 0, on = 0;  // things that only the "high performance mode" of the PC shows (test command "set props 1")
    for (unsigned int i = 0; i < components.numenabled; ++i)
        if ((*datatable)[components.entries[i].dataidx].flags.True(2)) ++extra, on += components.entries[i].enabledbylod;
    if (components.numenabled)
        ::NLeq::Log("level: %u things with a level of detail of their own, %u only with extra props, %u of them on", components.numenabled, extra, on);
#endif
    return 0;
}
}

namespace NRadEngine {
int CActorLODCS::Shutdown() {
    for (unsigned short i = 0; i < components.numenabled; ++i) {
    }
    components.Shutdown();
    datatable = 0;
    return CComponentSystem::Shutdown();
}
}

namespace NRadEngine {
void CActorLODCS::UpdateMT(unsigned int start, unsigned int end)
{
    for (unsigned int i = start; i < end; ++i) {
        SActorLODCI &ci = components.entries[i];
        const SActorLODCD::SProperties &cd = (*datatable)[ci.dataidx];
        const SActor actor = ComponentOwner(components.HandleFromCompactIndex(i));
        unsigned int shouldbeenabled = 1;
        if (cd.flags.True(2))
            shouldbeenabled &= gamespace->GameMT()->GameSettingsReadOnly().HighPropDensity();
        if (ci.enabledbylod != shouldbeenabled) {
            if (shouldbeenabled)
                gamespace->DeferredLODEnableActor(actor);
            else
                gamespace->DeferredLODDisableActor(actor);
        }
        ci.enabledbylod = shouldbeenabled;
    }
}
}

namespace NRadEngine {
extern const unsigned __int64 kComponentLODUpdateMT;

void CActorLODCS::Update()
{
    if (kComponentLODUpdateMT)
        TaskedUpdate(static_cast<void (CComponentSystem::*)(unsigned int, unsigned int)>(&CActorLODCS::UpdateMT),
                     components.numitems, 10, "CActorLODCS");
    else
        UpdateMT(0, components.numitems);
}
}
