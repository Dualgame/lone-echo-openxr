#include "game/r14/r14components/cr14powercs.h"
#include "numerics/c3vector.h"
#include "numerics/ccylinder.h"
#include "numerics/cobb.h"
#include "numerics/csphere.h"
#include "engine/libs/os/thread/csysthread_win_xb1.h"
#include "engine/libs/simulation/cclock.h"
#include "containers/ccompactpool.h"
#include "containers/ctable.h"
#include "essentials/cmemorycontext.h"
#include "game/r14/r14components/cr14powerfieldsensorcs.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/containers/cstackallocator.h"
#include "game/r14/r14utils/cr14damagetypes.h"
#include "engine/libs/components/ctransformcs.h"
#include "engine/libs/error/cerrmsg.h"
#include "engine/libs/game/cncagamespace.h"
#include "engine/libs/gs/cgscene.h"
#include "engine/libs/runtime/data/connectiontypes.h"
#include "engine/libs/runtime/data/sshapelist.h"
#include "engine/libs/nodes/clevel.h"
#include "engine/libs/game/cgamesavestream.h"
#include "engine/libs/numerics/cbox.h"

namespace NRadEngine { namespace NRadGame {
int SR14PowerCI::SaveLoad(CGameSaveStream &s, CComponentSystem &cs, SCompactPoolHandle hcomp)
{
    s.Copy(flags);
    s.Copy(currenttargets);
    s.Copy(power);
    CncaGame &game = *cs.GameSpaceMT()->GetST()->Game();
    hsource.SaveLoad(s, game);
    CR14PowerCS &powercs = static_cast<CR14PowerCS &>(cs);
    for (unsigned __int64 i = 0; i < SR14PowerCD::ePowerTargetCount; ++i) {
        CTable<CComponentHandle<CR14PowerCS> > &targets = powercs.Targets(dataidx, (SR14PowerCD::EPowerTargetGroup)i);
        unsigned __int64 targetsused = targets.Used();
        s.Copy(targetsused);
        if (s.Loading())
            targets.SetUsed(targetsused);
        for (unsigned __int64 j = 0; j < targetsused; ++j)
            targets[j].SaveLoad(s, game);
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
namespace {
struct SInitPowerCI {
    unsigned __int64 dynamiccount;
    CTransformCS::MT *transformcs;
    CTransfQ leveltoworld;
};
}

int CR14PowerCS::InitPowerCI(SR14PowerCI &ci, const SR14PowerCD::SProperties &cd, SComponentID compid, SCompactPoolHandle comphandle, unsigned __int64 dataidx, void *context)
{
    SInitPowerCI &compinit = *(SInitPowerCI *)context;

    ci.dataidx = uint32_(dataidx);
    float &activepower = activepowers[ci.dataidx];
    ci.power = cd.InfinitePower() ? cd.maxpower : cd.initialpower;
    activepower = cd.activepower;

    CComponentHandle<CR14PowerCS> &hself = handles[ci.dataidx];
    hself.Set(GetMT(), comphandle);

    if (cd.Dynamic()) {
        ++compinit.dynamiccount;
        cantrigger.SetTo(ci.dataidx, cd.CanTrigger());
    }

    C3Vector pos(0.0f);
    CTransfQ transform(pos, CQuaternion(), 1.0f);
    RAD_ASSERT(compinit.transformcs != 0);
    ci.htransform.Set(compinit.transformcs, compinit.transformcs->Component(compid.actor, kEmptySymbol));
    if (!ci.htransform.Valid())
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14powercs.cpp", 0x75, RAD_SYM("RAD:DATA ERROR"), "R14PowerComponent requires the actor to have a Transform.");
    transform = compinit.transformcs->ComputeLocalToLevelTransfQ(ci.htransform.Component());

    CTable<SR14OBBPowerField> &obbpowerfields = OBBPowerFields(ci.dataidx);
    CTable<SR14SpherePowerField> &spherepowerfields = SpherePowerFields(ci.dataidx);
    CTable<SR14CylinderPowerField> &cylinderpowerfields = CylinderPowerFields(ci.dataidx);
    const SShapeLists &shapes = gamespace->ShapeLists();
    for (unsigned __int64 ishape = 0, ishapeused = cd.shapes.Used(); ishape < ishapeused; ++ishape) {
        const SR14PowerField &field = cd.shapes[ishape];
        const CSymbol64 &shapename = field.volume.NodeID();
        const unsigned int shapetype = field.volume.Type();
        SR14PowerField *rtfield = nullptr;
        switch (shapetype) {
        case 200: {
            spherepowerfields.Grow(SR14SpherePowerField());
            SR14SpherePowerField &rtpfield = spherepowerfields.GetLast();
            rtfield = &spherepowerfields.GetLast();
            rtpfield.currentshape = CSphere(C3Vector::zero, 1.0f);
            rtpfield.originalshape = rtpfield.currentshape;
            worldspheres[dataidx].Grow(CSphere(rtpfield.originalshape.c * compinit.leveltoworld, rtpfield.originalshape.r));
            break;
        }
        case 201: {
            obbpowerfields.Grow(SR14OBBPowerField());
            SR14OBBPowerField &rtpfield = obbpowerfields.GetLast();
            rtfield = &obbpowerfields.GetLast();
            rtpfield.currentshape = COBB(C3Vector::one, C3Vector::one, C3Vector::one, C3Vector::zero);
            rtpfield.originalshape = rtpfield.currentshape;
            worldboxes[dataidx].Grow(rtpfield.originalshape.Transform(compinit.leveltoworld));
            break;
        }
        case 202: {
            cylinderpowerfields.Grow(SR14CylinderPowerField());
            SR14CylinderPowerField &rtpfield = cylinderpowerfields.GetLast();
            rtfield = &cylinderpowerfields.GetLast();
            rtpfield.currentshape = CCylinder(C3Vector::zero, C3Vector::unity, 1.0f);
            rtpfield.originalshape = rtpfield.currentshape;
            CCylinder wcyl(rtpfield.currentshape.base, rtpfield.currentshape.axis * rtpfield.transform.R(), rtpfield.currentshape.radius);
            worldcylinders[dataidx].Grow(wcyl.Transform(compinit.leveltoworld));
            break;
        }
        case eConnectionSphere: {
            if (gamespace->Dynamic())
                continue;
            const CSphere *sphere = shapes.Sphere(shapename);
            if (sphere == nullptr) {
                do { NWriteLog::WriteLog(NWriteLog::eError, 0, "'%s' / '%s' cannot find sphere '%s'", ActorDisplayName(hself.Component()), cd.lookup.name.String(), shapename.String()); } while (0);
                continue;
            }
            spherepowerfields.Grow(SR14SpherePowerField());
            SR14SpherePowerField &rtpfield = spherepowerfields.GetLast();
            rtfield = &spherepowerfields.GetLast();
            rtpfield.currentshape = *sphere;
            rtpfield.originalshape = rtpfield.currentshape;
            rtpfield.offset = sphere->c - transform.T();
            worldspheres[dataidx].Grow(CSphere(rtpfield.originalshape.c * compinit.leveltoworld, rtpfield.originalshape.r));
            break;
        }
        case eConnectionBox: {
            if (gamespace->Dynamic())
                continue;
            const COBB *box = shapes.Box(shapename);
            if (box == nullptr) {
                do { NWriteLog::WriteLog(NWriteLog::eError, 0, "'%s' / '%s' cannot find OBB '%s'", ActorDisplayName(hself.Component()), cd.lookup.name.String(), shapename.String()); } while (0);
                continue;
            }
            if (field.cylinderradius > 0.0f) {
                cylinderpowerfields.Grow(SR14CylinderPowerField());
                SR14CylinderPowerField &rtpfield = cylinderpowerfields.GetLast();
                rtfield = &cylinderpowerfields.GetLast();
                float height = box->AxisMag(1) * 2.0f;
                C3Vector axis = C3Vector::unity * height;
                rtpfield.originalshape = CCylinder(box->center - axis * box->ori * 0.5f, axis, field.cylinderradius);
                rtpfield.currentshape = rtpfield.originalshape;
                rtpfield.transform = CTransfQ(rtpfield.currentshape.base, box->ori, 1.0f);
                CCylinder wcyl(rtpfield.currentshape.base, rtpfield.currentshape.axis * rtpfield.transform.R(), rtpfield.currentshape.radius);
                worldcylinders[dataidx].Grow(wcyl.Transform(compinit.leveltoworld));
            } else {
                obbpowerfields.Grow(SR14OBBPowerField());
                SR14OBBPowerField &rtpfield = obbpowerfields.GetLast();
                rtfield = &obbpowerfields.GetLast();
                rtpfield.currentshape = *box;
                rtpfield.originalshape = rtpfield.currentshape;
                worldboxes[dataidx].Grow(rtpfield.originalshape.Transform(compinit.leveltoworld));
            }
            break;
        }
        default:
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Unsupported shape type for power field on '%s' / '%s': %s", ActorDisplayName(comphandle), cd.lookup.name.String(), CncaConnection::PropertyType((EConnectionType)shapetype).String()); } while (0);
            break;
        }

        if (rtfield) {
            rtfield->pivot = field.pivot;
            rtfield->flags = field.flags;
            rtfield->minscale = field.minscale;
            rtfield->maxscale = field.maxscale;
        }
    }

    obbpowerfields.SetExpansion(0);
    spherepowerfields.SetExpansion(0);
    cylinderpowerfields.SetExpansion(0);
    worldboxes[dataidx].SetExpansion(0);
    worldspheres[dataidx].SetExpansion(0);
    worldcylinders[dataidx].SetExpansion(0);

    unsigned __int64 totaltargets = 0;
    for (unsigned int group = 0; group < SR14PowerCD::ePowerTargetCount; ++group) {
        CTable<CComponentHandle<CR14PowerCS> > &targets = Targets(ci.dataidx, (SR14PowerCD::EPowerTargetGroup)group);
        const CTableXT<SActorComponentPair> &targetdata = cd.targets[group];
        const unsigned __int64 targetcnt = targetdata.Used();
        totaltargets += targetcnt;
        targets.Reserve(targetcnt);
        targets.SetExpansion(0);
    }

    CTable<CComponentHandle<CR14PowerCS> > &targets = Targets(ci.dataidx, SR14PowerCD::ePowerTargetA);
    targets.SetExpansion(1);
    targets.Reserve(1);
    targets.SetExpansion(0);
    return 0;
}

}}

namespace NRadEngine { namespace NRadGame {
void CR14PowerCS::UpdatePowerFields()
{
    for (unsigned __int64 iused = 0, numitems = components.numitems; iused < numitems; ++iused) {
        SR14PowerCI &ci = components.entries[iused];
        const SR14PowerCD::SProperties &cd = (*datatable)[ci.dataidx];
        unsigned int dirty = CSysThread::AtomicAndVariable32((volatile RAD_LONG *)&ci.dirty, 0);
        if (dirty == 0 && !cd.Dynamic() && !ci.AbledThisFrame())
            continue;
        ci.SetAbledThisFrame(0);
        CComponentHandle<CR14PowerCS> &hself = handles[ci.dataidx];
        float power = Power(hself.Component(), 1);
        powers[ci.dataidx] = power;
        float pct = CMath::Clamp(power / cd.maxpower, 0.0f, 1.0f);
        CTable<SR14OBBPowerField> &obbpowerfields = OBBPowerFields(ci.dataidx);
        CTable<SR14SpherePowerField> &spherepowerfields = SpherePowerFields(ci.dataidx);
        CTable<SR14CylinderPowerField> &cylinderpowerfields = CylinderPowerFields(ci.dataidx);
        CTransformCS::MT *tfcs = ci.htransform.ComponentSystem<CTransformCS>();
        SCompactPoolHandle htransform = ci.htransform.Component();
        CNode3D *node = tfcs->Node(htransform);
        while (node && !node->IsType<CLevel>())
            node = (CNode3D *)node->Parent();
        CLevel *levelnode = (CLevel *)node;
        RAD_ASSERT(levelnode);
        if (!levelnode)
            continue;
        CncaGameSpace::MT *correctgamespace = gamespace->GameSpaceMT(levelnode->AssetID());
        RAD_ASSERT(correctgamespace);
        CTransfQ leveltoworld;
        correctgamespace->ComputeLevelToWorld(leveltoworld);
        for (unsigned __int64 jused = 0, used = obbpowerfields.Used(); jused < used; ++jused) {
            SR14OBBPowerField &field = obbpowerfields[jused];
            float scale = pct / (field.maxscale - field.minscale) + field.minscale;
            if (!field.Binary()) {
                C3Vector scaledpivot(field.pivot.x > 0.0f ? scale : 1.0f, field.pivot.y > 0.0f ? scale : 1.0f, field.pivot.z > 0.0f ? scale : 1.0f);
                C3Vector b = -field.originalshape.HalfDims();
                C3Vector t = field.originalshape.HalfDims();
                C3Vector newt = C3Vector::Lerp(scaledpivot, b, t);
                CTransfQ transf = field.originalshape.TransfQ();
                transf.T() += field.offset;
                field.currentshape = COBB(CBox(b, newt), transf);
                worldboxes[ci.dataidx][jused] = field.currentshape.Transform(leveltoworld);
            }
        }
        for (unsigned __int64 jused = 0, used = spherepowerfields.Used(); jused < used; ++jused) {
            SR14SpherePowerField &field = spherepowerfields[jused];
            float scale = pct / (field.maxscale - field.minscale) + field.minscale;
            if (!field.Binary()) {
                field.currentshape.r = field.originalshape.r * scale;
                if (cd.Dynamic()) {
                    CTransfQ transform;
                    correctgamespace->ComputeLocalToLevel(transform, *tfcs->Node(htransform));
                    field.currentshape.c = field.offset * transform;
                }
                worldspheres[ci.dataidx][jused] = CSphere(field.currentshape.c * leveltoworld, field.currentshape.r);
            }
        }
        for (unsigned __int64 jused = 0, used = cylinderpowerfields.Used(); jused < used; ++jused) {
            SR14CylinderPowerField &field = cylinderpowerfields[jused];
            float scale = pct / (field.maxscale - field.minscale) + field.minscale;
            if (!field.Binary()) {
                C3Vector scaledpivot(field.pivot.x > 0.0f ? scale : 1.0f, field.pivot.y > 0.0f ? scale : 1.0f, 0.0f);
                field.currentshape.axis = field.originalshape.axis * scaledpivot.y;
                field.currentshape.radius = field.originalshape.radius * scaledpivot.x;
                CCylinder wcyl(field.currentshape.base, field.currentshape.axis * field.transform.R(), field.currentshape.radius);
                worldcylinders[ci.dataidx][jused] = wcyl.Transform(leveltoworld);
            }
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14PowerCS::SaveLoadInternal(CGameSaveStream &s)
{
    RAD_RETURN_ON_ERROR(SaveLoadComponentInstances(s, components));
    s.Copy(uicurrentsource);
    s.Copy(uitimer);
    s.CopyTable(powers);
    if (s.Loading())
        powers.GrowAll(0.0f);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14PowerCS::SaveLoadComponentInternal(CGameSaveStream &s, SComponentID compid) { return SaveLoadComponentInstance(s, components, compid); }
}}

namespace NRadEngine { namespace NRadGame {
int CR14PowerCS::Initialize()
{
    RAD_RETURN_ON_ERROR(CComponentSystem::Initialize());
    SInitPowerCI compinit;
    compinit.dynamiccount = 0;
    compinit.transformcs = gamespace->FindComponentSystemMT<CTransformCS>();
    if (!compinit.transformcs)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/game/r14/r14components/cr14powercs.cpp", 0x18e, RAD_SYM("RAD:DATA ERROR"), "No transforms detected in level, so Power won't work");
    const unsigned __int64 dataused = datatable->Used();
    CMemParmsT<unsigned __int64> tableparms(dataused, 0, CMemoryContext::CurrentPtr());
    for (unsigned __int64 group = 0; group < SR14PowerCD::ePowerTargetCount; ++group) {
        citargets[group].Setup(tableparms, 0);
        citargets[group].GrowAll();
    }
    ciobbpowerfields.Setup(tableparms, 0);
    ciobbpowerfields.GrowAll();
    cispherepowerfields.Setup(tableparms, 0);
    cispherepowerfields.GrowAll();
    cicylinderpowerfields.Setup(tableparms, 0);
    cicylinderpowerfields.GrowAll();
    powers.Setup(tableparms);
    powers.GrowAll(0.0f);
    activepowers.Setup(tableparms);
    activepowers.GrowAll(1.0f);
    worldspheres.Setup(tableparms, 0);
    worldspheres.GrowAll();
    worldboxes.Setup(tableparms, 0);
    worldboxes.GrowAll();
    worldcylinders.Setup(tableparms, 0);
    worldcylinders.GrowAll();
    handles.Setup(tableparms, 0);
    handles.GrowAll(CComponentHandle<CR14PowerCS>());
    cantrigger.Setup(tableparms);
    cantrigger.Grow(dataused);
    powerupdate.staticupdatequeue = &staticupdatequeue;
    powerupdate.dynamicupdatequeue = &dynamicupdatequeue;
    powerupdate.powers = &powers;
    powerupdate.activepowers = &activepowers;
    powerupdate.worldspheres = &worldspheres;
    powerupdate.worldboxes = &worldboxes;
    powerupdate.worldcylinders = &worldcylinders;
    powerupdate.handles = &handles;
    powerupdate.cantrigger = &cantrigger;
    gamespace->ComputeLevelToWorld(compinit.leveltoworld);
    RAD_RETURN_ON_ERROR(InitializeComponentsFromData(datatable, components, &CR14PowerCS::InitPowerCI, &compinit));
    staticupdatequeue.Setup(CMemParmsT<unsigned __int64>(dataused - compinit.dynamiccount, 0, CMemoryContext::CurrentPtr()));
    dynamicupdatequeue.Setup(CMemParmsT<unsigned __int64>(compinit.dynamiccount, 0, CMemoryContext::CurrentPtr()));
    dynamicsources.Setup(CMemParmsT<unsigned __int64>(compinit.dynamiccount, 0, CMemoryContext::CurrentPtr()));
    for (unsigned short i = 0; i < components.numitems; ++i) {
        SR14PowerCI &ci = components.entries[i];
        const SR14PowerCD::SProperties &cd = (*datatable)[ci.dataidx];
        SCompactPoolHandle hpool = components.HandleFromCompactIndex(i);
        const unsigned __int64 numfields = cd.shapes.Used();
        if (cd.Dynamic()) {
            dynamicsources.Grow(hpool);
            if (numfields > 0)
                dynamicupdatequeue.Grow(ci.dataidx);
        } else if (numfields > 0) {
            staticupdatequeue.Grow(ci.dataidx);
        }
    }
    RAD_RETURN_ON_ERROR(InitializeTargets());
    UpdatePowerFields();
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14PowerCS::Shutdown()
{
    for (unsigned short iused = 0, numitems = components.numitems; iused < numitems; ++iused) {
        SR14PowerCI &ci = components.entries[iused];
        CComponentHandle<CR14PowerCS> &hself = handles[ci.dataidx];
        for (unsigned __int64 j = 0; j < SR14PowerCD::ePowerTargetCount; ++j) {
            CTable<CComponentHandle<CR14PowerCS> > &targets = Targets(ci.dataidx, (SR14PowerCD::EPowerTargetGroup)j);
            for (unsigned __int64 kused = 0, targetsused = targets.Used(); kused < targetsused; ++kused) {
                CComponentHandle<CR14PowerCS> &htarget = targets[kused];
                Unlink(hself, htarget, (SR14PowerCD::EPowerTargetGroup)j, 0);
            }
            targets.SetUsed(0);
        }
    }
    components.Shutdown();
    datatable = 0;
    return CComponentSystem::Shutdown();
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14PowerCS::InitializeTargets()
{
    for (unsigned short i = 0, iused = components.numitems; i < iused; ++i) {
        SR14PowerCI &ci = components.entries[i];
        SR14PowerCD::SProperties &cd = (*datatable)[ci.dataidx];
        CComponentHandle<CR14PowerCS> sourcehandle;
        sourcehandle.Set(GetMT(), components.HandleFromCompactIndex(i));
        if (cd.defaulttargetindex > SR14PowerCD::ePowerTargetNone) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "'%s' has an invalid default target index %llu", ActorDisplayName(components.HandleFromCompactIndex(i)), cd.defaulttargetindex); } while (0);
            ci.currenttargets = SR14PowerCD::ePowerTargetNone;
        } else {
            ci.currenttargets = (SR14PowerCD::EPowerTargetGroup)cd.defaulttargetindex;
        }
        for (unsigned __int64 groupidx = 0; groupidx < SR14PowerCD::ePowerTargetCount; ++groupidx) {
            const CTableXT<SActorComponentPair> &tdata = cd.targets[groupidx];
            for (unsigned __int64 targetidx = 0, jused = tdata.Used(); targetidx < jused; ++targetidx) {
                CComponentHandle<CR14PowerCS> targethandle;
                targethandle.Find(gamespace, tdata[targetidx].actor.NodeID(), tdata[targetidx].component);
                if (!targethandle.Valid()) {
                    do { NWriteLog::WriteLog(NWriteLog::eError, 0, "'%s'/'%s' target '%s'/'%s' could not be found.", ActorDisplayName(components.HandleFromCompactIndex(i)), cd.lookup.name.String(), tdata[targetidx].actor.NodeID().String(), tdata[targetidx].component.String()); } while (0);
                    continue;
                }
                Link(sourcehandle, targethandle, (SR14PowerCD::EPowerTargetGroup)groupidx, 0);
            }
        }
    }
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {

void CR14PowerCS::Translate(const C3Vector &offset_)
{
    for (unsigned __int64 dataidx = 0; dataidx < datatable->Used(); ++dataidx) {
        CTable<CSphere> &spheres = worldspheres[dataidx];
        for (unsigned __int64 shapeidx = 0; shapeidx < spheres.Used(); ++shapeidx)
            spheres[shapeidx].c += offset_;
        CTable<COBB> &boxes = worldboxes[dataidx];
        for (unsigned __int64 shapeidx = 0; shapeidx < boxes.Used(); ++shapeidx)
            boxes[shapeidx].Translate(offset_);
        CTable<CCylinder> &cylinders = worldcylinders[dataidx];
        for (unsigned __int64 shapeidx = 0; shapeidx < cylinders.Used(); ++shapeidx)
            cylinders[shapeidx].base += offset_;
    }
}

}}

namespace NRadEngine { namespace NRadGame {
void CR14PowerCS::Update()
{
    float dt = GameSpaceClock()->TimeDelta();
    unsigned short numenabled = components.numenabled;
    for (unsigned short iused = 0; iused < numenabled; ++iused)
    {
        SR14PowerCI& ci = components.entries[iused];
        const SR14PowerCD::SProperties& cd = (*datatable)[ci.dataidx];
        if (ci.ContinuousDrainActive() && cd.continuousdrain > 0.0f)
            Drain(components.HandleFromCompactIndex(iused), cd.continuousdrain * dt);
    }
    UpdatePowerFields();
    CMemParmsT<unsigned __int64> mparms(gamespace->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance());
    CTable<CR14PowerFieldSensorCS::MT*> pfcs(mparms);
    gamespace->GlobalFindComponentSystemMT<CR14PowerFieldSensorCS>(&pfcs);
    unsigned __int64 numpfcs = pfcs.Used();
    for (unsigned __int64 i = 0; i < numpfcs; ++i)
    {
        pfcs[i]->RecalculateStaticPower(powerupdate);
        pfcs[i]->AddDynamicPower(powerupdate);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PowerCS::EnableContinuousDrain(SCompactPoolHandle h, unsigned int on) {
    components.Get(h).SetContinuousDrainActive(on);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14PowerCS::DiscreteDrain(SCompactPoolHandle component) {
    const SR14PowerCD::SProperties &cd = (*datatable)[components.Get(component).dataidx];
    if (Power(component, 1) >= cd.discretedrain)
        return Drain(component, cd.discretedrain) > 0.0f;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
float CR14PowerCS::DiscreteDrainAmount(SCompactPoolHandle cmpt) const {
    const NRadGame::SR14PowerCI &ci = components.Get(cmpt);
    const NRadGame::SR14PowerCD::SProperties &props = (*datatable)[ci.dataidx];
    return props.discretedrain;
}
}}

namespace NRadEngine { namespace NRadGame {
float CR14PowerCS::Drain(SCompactPoolHandle hcomponent, float power)
{
    SR14PowerCI &ci = components.Get(hcomponent);
    const SR14PowerCD::SProperties &cd = (*datatable)[ci.dataidx];
    float &drained = power;
    if (!CanDrain(hcomponent)) {
        drained = 0.0f;
    } else if (ci.hsource.Valid()) {
        return ci.hsource.ComponentSystem<CR14PowerCS>()->Drain(ci.hsource.Component(), power);
    } else if (!cd.InfinitePower()) {
        if (cd.type != 0) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Trying to drain power from '%s' but it is either not a power source or has no parent", ActorDisplayName(hcomponent)); } while (0);
            return 0.0f;
        }
        float &curpower = ci.power;
        float prevpower = curpower;
        AdjustPower(ci, -power);
        if (curpower < 0.0f) {
            drained += curpower;
            SetPower(ci, 0.0f);
        } else {
            PowerChanged(hcomponent, prevpower, Power(hcomponent, 1));
        }
    }
    return drained;
}
}}

namespace NRadEngine { namespace NRadGame {
float CR14PowerCS::Charge(SCompactPoolHandle hcomponent, float power)
{
    SR14PowerCI &ci = components.Get(hcomponent);
    float &charged = power;
    if (!CanCharge(hcomponent)) {
        charged = 0.0f;
    } else if (ci.hsource.Valid()) {
        return ci.hsource.ComponentSystem<CR14PowerCS>()->Charge(ci.hsource.Component(), power);
    } else {
        const SR14PowerCD::SProperties &cd = (*datatable)[ci.dataidx];
        if (cd.type != 0) {
            RAD_ASSERT(false);
            return 0.0f;
        }
        float &curpower = ci.power;
        float prevpower = curpower;
        AdjustPower(ci, power);
        if (cd.maxpower < curpower) {
            charged = cd.maxpower - prevpower;
            SetPower(ci, cd.maxpower);
        } else {
            PowerChanged(hcomponent, prevpower, Power(hcomponent, 1));
        }
    }
    return charged;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PowerCS::SetPower(SCompactPoolHandle hcomponent, float power)
{
    SR14PowerCI &ci = components.Get(hcomponent);
    if (ci.hsource.Valid()) {
        MT *sourcepowercs = ci.hsource.ComponentSystem<CR14PowerCS>();
        sourcepowercs->DeferredSetPower(ci.hsource.Component(), power);
    } else {
        float &curpower = ci.power;
        const SR14PowerCD::SProperties &cd = (*datatable)[ci.dataidx];
        float prevpower = curpower;
        SetPower(ci, CMath::Clamp(power, 0.0f, cd.maxpower));
        PowerChanged(hcomponent, prevpower, Power(hcomponent, 1));
    }
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14PowerCS::IsActiveTarget(SCompactPoolHandle hsource, CComponentHandle<CR14PowerCS> htarget) const
{
    const SR14PowerCI &source = components.Get(hsource);
    if (source.currenttargets > SR14PowerCD::ePowerTargetC)
        return 0;
    return Targets(source.dataidx, source.currenttargets).BinarySearch<CComponentHandle<CR14PowerCS>, CComponentHandle<CR14PowerCS> >(htarget) != (unsigned __int64)-1;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14PowerCS::IsTargetGroupActive(SCompactPoolHandle cmpt, SR14PowerCD::EPowerTargetGroup group) const { return components.Get(cmpt).currenttargets == group; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14PowerCS::Link(CComponentHandle<CR14PowerCS> hparent, CComponentHandle<CR14PowerCS> hchild, SR14PowerCD::EPowerTargetGroup group, unsigned int exclusive)
{
    if (hparent.Valid() && hchild.Valid()) {
        if (exclusive) {
            hparent.ComponentSystem<CR14PowerCS>()->GetST()->AddTarget(hparent.Component(), hchild, group);
            hchild.ComponentSystem<CR14PowerCS>()->GetST()->SetSource(hchild.Component(), hparent);
        } else {
            hparent.ComponentSystem<CR14PowerCS>()->DeferredAddTarget(hparent.Component(), hchild, group);
            hchild.ComponentSystem<CR14PowerCS>()->DeferredSetSource(hchild.Component(), hparent);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PowerCS::Unlink(CComponentHandle<CR14PowerCS> hparent, CComponentHandle<CR14PowerCS> hchild, SR14PowerCD::EPowerTargetGroup group, unsigned int exclusive)
{
    if (hchild.Valid()) {
        if (exclusive)
            hchild.ComponentSystem<CR14PowerCS>()->GetST()->ClearSource(hchild.Component());
        else
            hchild.ComponentSystem<CR14PowerCS>()->DeferredClearSource(hchild.Component());
    }
    if (hparent.Valid()) {
        if (exclusive)
            hparent.ComponentSystem<CR14PowerCS>()->GetST()->RemoveTarget(hparent.Component(), hchild, group);
        else
            hparent.ComponentSystem<CR14PowerCS>()->DeferredRemoveTarget(hparent.Component(), hchild, group);
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PowerCS::SwitchTargetGroup(SCompactPoolHandle hcomponent, SR14PowerCD::EPowerTargetGroup group)
{
    RAD_ASSERT(group <= SR14PowerCD::ePowerTargetPrev);
    SR14PowerCI &ci = components.Get(hcomponent);
    RAD_ASSERT((*datatable)[ci.dataidx].type == 2);
    SR14PowerCD::EPowerTargetGroup oldtargets = ci.currenttargets;
    SR14PowerCD::EPowerTargetGroup newtargets;
    if (group == SR14PowerCD::ePowerTargetNext)
        newtargets = (SR14PowerCD::EPowerTargetGroup)((oldtargets + 1) % (SR14PowerCD::ePowerTargetCount + 1));
    else if (group == SR14PowerCD::ePowerTargetPrev)
        newtargets = (SR14PowerCD::EPowerTargetGroup)((oldtargets + 3) % (SR14PowerCD::ePowerTargetCount + 1));
    else
        newtargets = group;
    if (oldtargets == newtargets)
        return;
    ci.currenttargets = newtargets;
    float power = Power(hcomponent, 1);
    if (oldtargets != SR14PowerCD::ePowerTargetNone) {
        RAD_ASSERT(oldtargets < SR14PowerCD::ePowerTargetCount);
        CTable<CComponentHandle<CR14PowerCS> > &targets = Targets(ci.dataidx, oldtargets);
        for (unsigned __int64 iused = 0, used = targets.Used(); iused < used; ++iused) {
            CComponentHandle<CR14PowerCS> &target = targets[iused];
            MT *powercs = target.ComponentSystem<CR14PowerCS>();
            powercs->DeferredPowerChanged(target.Component(), power, 0.0f);
        }
    }
    if (newtargets != SR14PowerCD::ePowerTargetNone) {
        RAD_ASSERT(newtargets < SR14PowerCD::ePowerTargetCount);
        CTable<CComponentHandle<CR14PowerCS> > &targets = Targets(ci.dataidx, newtargets);
        for (unsigned __int64 iused = 0, used = targets.Used(); iused < used; ++iused) {
            CComponentHandle<CR14PowerCS> &target = targets[iused];
            MT *powercs = target.ComponentSystem<CR14PowerCS>();
            powercs->DeferredPowerChanged(target.Component(), 0.0f, power);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PowerCS::FireEvent(SCompactPoolHandle hcomponent, EPowerEvent powerevent)
{
    RAD_ASSERT(powerevent < ePowerEventCount);
    const SR14PowerCI &ci = components.Get(hcomponent);
    const SR14PowerCD::SProperties &cd = (*datatable)[ci.dataidx];
    const CSymbol64 &event = powerevent == ePowerEventFull ? cd.onfullevent : powerevent == ePowerEventActive ? cd.onactiveevent : powerevent == ePowerEventInactive ? cd.oninactiveevent : cd.onemptyevent;
    if (!gamespace->Initializing() && event != kEmptySymbol)
        gamespace->SendComponentEvent(event, ComponentOwner(hcomponent), cd.lookup.name);
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14PowerCS::PowerChanged(SCompactPoolHandle hcomponent, float oldpower, float newpower)
{
    if (!Enabled(hcomponent))
        newpower = 0.0f;
    if (oldpower == newpower)
        return;
    SR14PowerCI &ci = components.Get(hcomponent);
    SR14PowerCD::SProperties &cd = (*datatable)[ci.dataidx];
    EmitOnPowerChanged(hcomponent);
    if (newpower < cd.activepower && oldpower >= cd.activepower) {
        FireEvent(hcomponent, ePowerEventInactive);
        EmitOnInactive(hcomponent);
    }
    if (newpower == 0.0f) {
        FireEvent(hcomponent, ePowerEventEmpty);
        EmitOnEmpty(hcomponent);
    }
    if (newpower == cd.maxpower) {
        FireEvent(hcomponent, ePowerEventFull);
        EmitOnFull(hcomponent);
    }
    if (newpower >= cd.activepower && oldpower < cd.activepower) {
        FireEvent(hcomponent, ePowerEventActive);
        EmitOnActivate(hcomponent);
    }
    CSysThread::AtomicOrVariable32((volatile RAD_LONG *)&ci.dirty, 1);
    if (ci.currenttargets != SR14PowerCD::ePowerTargetNone) {
        CTable<CComponentHandle<CR14PowerCS> > &targets = Targets(ci.dataidx, ci.currenttargets);
        for (unsigned __int64 iused = 0, used = targets.Used(); iused < used; ++iused) {
            CComponentHandle<CR14PowerCS> &target = targets[iused];
            if (target.Valid()) {
                MT *targetpcs = target.ComponentSystem<CR14PowerCS>();
                targetpcs->DeferredPowerChanged(target.Component(), oldpower, newpower);
            }
        }
    }
}
}}
