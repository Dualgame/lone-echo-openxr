#include "game/r14/r14prencasystems/cr14handcontroller.h"
#include "game/r14/r14components/cr14playernavcs.h"
#include "numerics/ctransf.h"
#include "game/r14/r14components/r14playershareddata.h"
#include "components/cactorlodcs.h"
#include "game/r14/r14components/cr14touchinteractcs.h"
#include "containers/ccompactpool.h"
#include "engine/libs/components/ccomponentsystem.h"
#include "engine/libs/components/ccomponenthandle.h"
#include "engine/libs/components/cphysicscs.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/game/cncagamespace.h"
#include "game/r14/r14components/cr14impulsetohand2waytouchtypecs.h"
#include "game/r14/r14game/cr14game.h"
#include "game/r14/r14game/cr14gameplayconstraintsolver.h"
#include "game/r14/r14prencasystems/cr14touchinteractquery.h"
#include "game/r14/r14components/cr14rumblecs.h"
#include "game/r14/r14components/sr14rumbledata.h"
#include "game/r14/r14components/cr14buttoninteractcs.h"
#include "game/r14/r14components/cr14futurecuttablecs.h"
#include "game/r14/r14components/sr14graboffset.h"
#include "engine/libs/error/errormacros.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/numerics/cmathutil.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/threading/cspinlocker.h"
#include "engine/libs/threading/cspinlockptr.h"
namespace NRadEngine {
extern const float kArmLength;
extern const float kLungeGrabDistance;
extern const float kTouchGrabDistance;
extern const float kHandBackOffset;
extern const float kPreGrabTime;
extern const float kPreGrabTimeNearButtonDist;
extern const float kPreGrabTimeNearButton;
extern const float kGrabRadiusScaleNearButtonDist;
extern const float kGrabRadiusScaleNearButton;
extern const unsigned __int64 kIsButtonPreGrabTimePermanent;
extern const unsigned __int64 kIsButtonPreGrabRadiusPermanent;
}
#include "engine/libs/numerics/ckdop.h"
#include "engine/libs/numerics/cbox.h"
#include "engine/libs/numerics/cobb.h"
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/physics/cphzone_trianglequery.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/multicore/ctaskscheduler.h"
#include "game/r14/r14components/cr14creepybiocs.h"
#include "game/r14/r14components/cr14leveltouchinteractcs.h"
#include "game/r14/r14components/cr14spaceballcs.h"
#include "game/r14/r14components/cr14staticarttouchinteractcs.h"
#include "game/r14/r14utils/sr14dangerutils.h"
#include "engine/libs/containers/cpriorityq.h"
#include "engine/libs/containers/cset.h"
#include "engine/libs/numerics/cgeomath.h"
#include "engine/libs/numerics/crandom.h"
#include "engine/libs/physics/cphgeo.h"
#include "engine/libs/simulation/cclock.h"

namespace NRadEngine { namespace NRadGame {
static void UpdateTouchCandidateFromBodyQueryResults(SGrabAttachInfo &candidate, const CR14HandController::SPalmPropBodyQuery &query)
{
    if (query.bestdistsq < FLT_MAX)
    {
        CPhBody *body = query.result.bodytgt.ResolveBody();
        if (body && body->QueryCollision())
        {
            candidate = query.result;
            if (body->Context() && body->Context()->IsType<CComponentSystem>())
            {
                CComponentSystem *cs = static_cast<CComponentSystem *>(body->Context());
                candidate.gamespace = cs->GameSpaceMT()->LevelName();
            }
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
static void GenerateRaysNoVR(const SPlayerState &player, EArm armidx, CRay *rays, unsigned __int64 &numrays, unsigned __int64 maxrays, const CTable<C3Vector> &sweeppattern)
{
    numrays = 0;
    const bool novr = !CGlobal<CR14Game>(nullptr)->UseTouchControls();
    if (novr)
    {
        C3Vector left = player.left;
        C3Vector up = C3Vector::Cross(left, player.at).Normalized();
        C3Vector side = armidx == 0 ? left : left * -1.0f;
        numrays = CMath::Min(sweeppattern.Used(), maxrays);
        for (unsigned __int64 i = 0; i < numrays; ++i)
        {
            C3Vector pt = sweeppattern[i];
            C3Vector dir = pt.x * side + pt.y * up + pt.z * player.at;
            rays[i] = CRay(player.headpos, dir);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
static void UpdateTouchCandidateFromRayResults(SGrabAttachInfo &candidate, const CComponentHandle<CR14TouchInteractCS> &ti, const SMeshHit &hit)
{
    candidate.ti = ti;
    candidate.gamespace = hit.gamespace;
    candidate.bodytgt = hit.phhitresult.phtarget;
    candidate.samplept = hit.phhitresult.smplept;
    candidate.attachpt = hit.phhitresult.colpt;
    candidate.attachnml = hit.phhitresult.colnml;
}
}}

namespace NRadEngine { namespace NRadGame {
CR14HandController::SPalmPropBodyQuery::SPalmPropBodyQuery(const C3Vector &palmpos_, const C3Vector &handdir_, CncaGameSpace::MT *gs, CLocalComponentHandle<CR14PlayerNavCS> &hplayernav_, const COBB &cobb_)
    : palmpos(palmpos_), handdir(handdir_), hplayernav(hplayernav_), cobb(cobb_), bestdistsq(FLT_MAX), pad_(0)
{
    lvlcs = gs->FindComponentSystemMT<CR14LevelTouchInteractCS>()->GetST();
    result = SGrabAttachInfo();
}
}}

namespace NRadEngine {
extern const unsigned __int64 kPalmBodyQueryMaxTris;
namespace NRadGame {
void CR14HandController::SPalmPropBodyQuery::ProcessBody(const CPhBody &b, unsigned short ssb)
{
    CComponentHandle<CR14TouchInteractCS> ti = CR14TouchInteractQuery::HandleFromPhTarget(b.Target(), 0, nullptr, lvlcs, (EGrabTarget)(eGTDynamic | eGTLevel | eGTTouch), hplayernav);
    if (!ti.Valid())
        return;
    CR14TouchInteractCS::MT *hti = ti.ComponentSystem<CR14TouchInteractCS>();
    if (!hti->CanPlayerMoveObject(ti.Component()))
        return;
    struct SQueueTri {
        unsigned int triidx;
        C3Vector closestpt;
        C3Vector pad_;
        float distsq;
        static unsigned int HasHigherPriority(const SQueueTri &a, const SQueueTri &b) { return a.distsq < b.distsq; }
        SQueueTri(unsigned int triidx_, const CPhBody &b, const C3Vector &palmpos) : closestpt(0.0f), pad_(0.0f)
        {
            triidx = triidx_;
            const CPhTriangle &phtri = b.Geo().Full().triangles[triidx];
            const CTable<CPhParticle> &particles = b.Particles();
            const C3Vector &t0 = particles[phtri.p0].p;
            const C3Vector &t1 = particles[phtri.p1].p;
            const C3Vector &t2 = particles[phtri.p2].p;
            closestpt = CGeoMath::ClosestTrianglePoint(palmpos, t0, t1, t2);
            distsq = (closestpt - palmpos).SquaredMag();
        }
    };
    static unsigned __int64 maxsteps = kPalmBodyQueryMaxTris;
    CStackAllocator *allocator = CThreadData<CStackAllocator, 0>::Instance();
    CMemParmsT<unsigned __int64> parms(maxsteps + 1, 0, allocator);
    CPriorityQ<SQueueTri, SQueueTri> openlist(parms);
    CSet<unsigned int, CTable> visitqueued(parms);
    const unsigned int numtris = uint32_(b.Geo().Full().triangles.Used());
    const CClock *clock = hti->GameSpaceClock();
    CRandom random(uint32_(clock->TotalUnpausedTime() & 0xffffffff));
    for (unsigned __int64 i = 0; i < 5; ++i) {
        unsigned int triidx = random.dice_(numtris);
        SQueueTri initialtri(triidx, b, palmpos);
        openlist.Enqueue(initialtri);
        visitqueued.Add(triidx);
    }
    unsigned int numvisited = 0;
    while (openlist.HasEntries() && numvisited < maxsteps) {
        SQueueTri cand = openlist.Dequeue();
        const CPhTriangle &tri = b.Geo().Full().triangles[cand.triidx];
        ++numvisited;
        if (cand.distsq < 0.05f * 0.05f && cobb.Intersects(cand.closestpt)) {
            const CTable<CPhParticle> &particles = b.Particles();
            const C3Vector &t0 = particles[tri.p0].p;
            const C3Vector &t1 = particles[tri.p1].p;
            const C3Vector &t2 = particles[tri.p2].p;
            C3Vector norm = C3Vector::Cross(t0, t1, t2);
            norm.Normalize();
            if (norm.Dot(handdir) < 0.0f) {
                bestdistsq = cand.distsq;
                float u, v, w;
                CGeoMath::Barycentrics(cand.closestpt, t0, t1, t2, u, v, w);
                CPhSamplePoint sp(cand.triidx, CPhSamplePoint::eTriangle, u, v, w);
                result.ti = ti;
                result.gamespace = kEmptySymbol;
                result.bodytgt = b.Target();
                result.samplept = sp;
                result.attachpt = cand.closestpt;
                result.attachnml = norm;
                break;
            }
        }
        const int numedges = 3;
        for (int e = 0; e < numedges; ++e) {
            const unsigned int eidx = e == 0 ? tri.e0 : (e == 1 ? tri.e1 : tri.e2);
            const CPhEdge &edge = b.Geo().Full().edges[eidx];
            if (edge.tcount == 2) {
                unsigned int othertri = edge.t0 != cand.triidx ? edge.t0 : edge.t1;
                RAD_ASSERT(othertri != (unsigned int)-1);
                if (othertri == (unsigned int)-1)
                    continue;
                if (visitqueued.Contains(othertri))
                    continue;
                if (visitqueued.Used() >= maxsteps)
                    continue;
                SQueueTri newqtri(othertri, b, palmpos);
                openlist.Enqueue(newqtri);
                visitqueued.Add(othertri);
            }
        }
    }
}
}
}

namespace NRadEngine {extern const unsigned __int64 kOnlyGrabOutwardNormals;
namespace NRadGame {

void CR14HandController::STouchRayCastTask::Main()
{
    RAD_ASSERT(gs != nullptr);
    rayresult = SMeshHit();
    CR14TouchInteractCS::SR14TouchInteractQuery query(ray.origin);
    CR14TouchInteractCS::FindClosestGrabbableGlobal(gs, query);
    if (query.handle.Valid())
    {
        intersected = 1;
        distresult = query.handle;
        rayresult.phhitresult.toc = (query.pos - ray.origin).SquaredMag() / ray.dir.SquaredMag();
        rayresult.gamespace = query.handle.GamespaceMT()->LevelName();
    }
    else
    {
        float t;
        C3Vector unscaleddir = ray.dir;
        ray.dir *= maxraydist;
        if (dynamic)
            intersected = CR14TouchInteractQuery::RayQueryDynamic(gs, ray, filterbybodyid, rayresult, t);
        else
            intersected = CR14TouchInteractQuery::RayQueryStatic(gs, ray, rayresult, t);
        if (kOnlyGrabOutwardNormals && intersected && rayresult.phhitresult.colnml.Dot(ray.dir) > 0.0f)
            intersected = 0;
        ray.dir = unscaleddir;
        if (intersected)
            rayresult.phhitresult.toc = rayresult.phhitresult.toc * maxraydist;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
static void Task_TouchRayCast(CTaskKernel &, const STask &task) { static_cast<CR14HandController::STouchRayCastTask *>(task.mem)->Main(); }
}}
namespace NRadEngine {
namespace NRadGame {
void CR14HandController::UpdateQueryBodiesNearHands(const SPlayerState &playerstate_)
{
    CPhZone *zone = gamespace->ResolveZone();
    for (unsigned int armidx = 0; armidx < 2; ++armidx)
    {
        CBox boxsize(C3Vector(-0.02f, -0.026f, -0.025f), C3Vector(0.02f, 0.021f, 0.058f));
        C3Vector handdir = playerstate_.handtransf[armidx].R().LeftMultUnitX();
        if (armidx == 0)
        {
            handdir *= -1.0f;
            boxsize.t.x += 0.035f;
        }
        else
        {
            boxsize.b.x -= 0.035f;
        }
        C3Vector handoffset(0.0f, -0.035f, -0.035f);
        CTransfQ boxxform = CTransfQ::Combine(handoffset, CTransfQ(playerstate_.handtransf[armidx]));
        COBB box(boxsize, boxxform);
        CKDop<3> dop(box);
        SPalmPropBodyQuery bodyquery(boxxform.T(), handdir, gamespace, hplayernav, box);
        zone->BodyQuery(dop, bodyquery, CPhZone::eQueryDynSle, CFlagsT<unsigned int, 1>(0), CFlagsT<unsigned int, 1>(4));
        UpdateTouchCandidateFromBodyQueryResults(bestgrabcandidate[armidx], bodyquery);
        do {} while (0);
        do {} while (0);
    }
}
}}

namespace NRadEngine {
extern const float kHeadToHandRaySideOffset;
namespace NRadGame {
void CR14HandController::UpdateMeshHitsCast(const SPlayerState &playerstate, TTaskGroup *taskgroup, CPhId filterbybodyid)
{
    CThreadData<CTaskKernel, 0> taskkernel;
    CTaskScheduler &taskscheduler = taskkernel->Scheduler();
    tasks.RemoveAll();
    for (unsigned int armidx = 0; armidx < 2; ++armidx)
    {
        SR14DangerUtils::ER14BioDanger &armdanger = danger[armidx];
        armdanger = SR14DangerUtils::eBDNoDanger;
        SArmRayCollection &arminfo = armrays[armidx];
        for (unsigned int rayidx = 0; rayidx < 9; ++rayidx)
            arminfo.hits[rayidx] = SMeshHit();
    }

    CMemParmsT<unsigned __int64> parms(32, 0, CThreadData<CStackAllocator, 0>::Instance());
    CTable<CR14CreepyBioCS::MT *> creep(parms);
    CTable<CR14SpaceballCS::MT *> cysts(parms);
    unsigned int hascreep = gamespace->GlobalFindComponentSystemMT<CR14CreepyBioCS>(&creep);
    unsigned int hascysts = gamespace->GlobalFindComponentSystemMT<CR14SpaceballCS>(&cysts);

    for (unsigned int armidx = 0; armidx < 2; ++armidx)
    {
        const CTransfQS &handtransf = playerstate.handtransf[armidx];
        const SArmRayCollection &arminfo = armrays[armidx];
        for (unsigned int rayidx = 0; rayidx < 8; ++rayidx)
        {
            if (rayidx >= 3 && !hascreep && !hascysts)
                continue;
            float rayscale = rayidx < 3 ? grabradiusscale[armidx] : 1.0f;
            float maxraydist = (kTouchGrabDistance + kHandBackOffset) * rayscale;
            float originadjust = kTouchGrabDistance + kHandBackOffset - maxraydist;
            CRay localray = arminfo.rays[rayidx];
            localray.origin += localray.dir * originadjust * 0.5f;
            CRay worldray(localray.origin * handtransf, localray.dir * handtransf.R());
            STouchRayCastTask newtask;
            newtask.armidx = armidx;
            newtask.rayidx = rayidx;
            newtask.ray = worldray;
            newtask.gs = gamespace;
            newtask.filterbybodyid = filterbybodyid;
            newtask.maxraydist = maxraydist;
            newtask.types = (EGrabTarget)15;
            newtask.cangrab = rayidx < 3;
            newtask.canregrab = newtask.cangrab;
            {
                tasks.Grow();
                STouchRayCastTask &taskdata = tasks.GetLast();
                taskdata = newtask;
                taskdata.dynamic = 0;
                if (taskgroup)
                    taskscheduler.AddTask(Task_TouchRayCast, &taskdata, sizeof(STouchRayCastTask), taskgroup, 0, (unsigned int)-1, (unsigned int)-1, eTaskPriorityNormal, "<task>", 0x800000ff);
            }
            {
                tasks.Grow();
                STouchRayCastTask &taskdata = tasks.GetLast();
                taskdata = newtask;
                taskdata.dynamic = 1;
                if (taskgroup)
                    taskscheduler.AddTask(Task_TouchRayCast, &taskdata, sizeof(STouchRayCastTask), taskgroup, 0, (unsigned int)-1, (unsigned int)-1, eTaskPriorityNormal, "<task>", 0x800000ff);
            }
        }

        {
            C3Vector bodyout = playerstate.bodyrot.LeftMultUnitX();
            if (armidx == 1)
                bodyout *= -1.0f;
            C3Vector rayorigin = playerstate.headpos + bodyout * kHeadToHandRaySideOffset;
            C3Vector dir = playerstate.handtransf[armidx].T() - rayorigin;
            float mag = dir.Mag();
            C3Vector dirn = dir;
            if (mag != 0.0f)
                dirn *= 1.0f / mag;
            CRay r(rayorigin, dirn);
            STouchRayCastTask newtask;
            newtask.armidx = armidx;
            newtask.rayidx = 8;
            newtask.ray = r;
            newtask.gs = gamespace;
            newtask.filterbybodyid = filterbybodyid;
            newtask.maxraydist = mag;
            newtask.types = (EGrabTarget)34;
            newtask.cangrab = 1;
            newtask.canregrab = 0;
            {
                tasks.Grow();
                STouchRayCastTask &taskdata = tasks.GetLast();
                taskdata = newtask;
                taskdata.dynamic = 0;
                if (taskgroup)
                    taskscheduler.AddTask(Task_TouchRayCast, &taskdata, sizeof(STouchRayCastTask), taskgroup, 0, (unsigned int)-1, (unsigned int)-1, eTaskPriorityNormal, "<task>", 0x800000ff);
            }
            {
                tasks.Grow();
                STouchRayCastTask &taskdata = tasks.GetLast();
                taskdata = newtask;
                taskdata.dynamic = 1;
                if (taskgroup)
                    taskscheduler.AddTask(Task_TouchRayCast, &taskdata, sizeof(STouchRayCastTask), taskgroup, 0, (unsigned int)-1, (unsigned int)-1, eTaskPriorityNormal, "<task>", 0x800000ff);
            }
        }
    }

    if (!taskgroup)
    {
        for (unsigned __int64 i = 0, taskused = tasks.Used(); i < taskused; ++i)
        {
            STouchRayCastTask &taskdata = tasks[i];
            taskdata.Main();
        }
    }
}
}}

namespace NRadEngine {
extern const float kHCCreepDist;
extern const unsigned __int64 kOnlyGrabValidPalmDir;
namespace NRadGame {
void CR14HandController::UpdateMeshHitsCollate(const SPlayerState &playerstate)
{
    float dangerdist = kHCCreepDist;
    float mint[2];
    float mindot[2];
    unsigned int ignoreheadtohandray[2];
    for (unsigned int armidx = 0; armidx < 2; ++armidx)
    {
        SArmRayCollection &arminfo = armrays[armidx];
        arminfo.bestgrabidx = 0xffffffff;
        arminfo.bestdangeridx = 0xffffffff;
        mint[armidx] = FLT_MAX;
        mindot[armidx] = FLT_MAX;
        ignoreheadtohandray[armidx] = 0;
    }
    CR14StaticArtTouchInteractCS *staticartcs = gamespace->FindComponentSystemMT<CR14StaticArtTouchInteractCS>();
    CR14LevelTouchInteractCS *lvlcs = gamespace->FindComponentSystemMT<CR14LevelTouchInteractCS>();
    for (unsigned __int64 i = 0, taskused = tasks.Used(); i < taskused; ++i)
    {
        const STouchRayCastTask &task = tasks[i];
        if (!task.intersected)
            continue;
        unsigned int armidx = task.armidx;
        unsigned int rayidx = task.rayidx;
        SArmRayCollection &arminfo = armrays[armidx];
        unsigned int isheadtohandray = rayidx == 8 ? 1 : 0;
        if (isheadtohandray && ignoreheadtohandray[armidx])
            continue;
        CComponentHandle<CR14TouchInteractCS> hitti = task.distresult;
        if (!hitti.Valid())
            hitti = CR14TouchInteractQuery::HandleFromPhTarget(task.rayresult.phhitresult.phtarget, task.rayresult.HitStaticGeo(), staticartcs, lvlcs, task.types, hplayernav);
        const SMeshHit &newresult = task.rayresult;
        SMeshHit &currentresult = arminfo.hits[rayidx];
        float disttohand = newresult.phhitresult.toc;
        float currdisttohand = currentresult.gamespace != kEmptySymbol ? currentresult.phhitresult.toc : FLT_MAX;
        if (isheadtohandray)
        {
            disttohand = task.maxraydist - disttohand;
            if (currentresult.gamespace != kEmptySymbol)
                currdisttohand = task.maxraydist - currdisttohand;
        }
        if (currentresult.gamespace == kEmptySymbol || disttohand < currdisttohand)
        {
            currentresult = newresult;
            arminfo.rayhitobjects[rayidx] = hitti;
            if (task.cangrab && (task.canregrab || !IsHoldingObject(static_cast<EArm>(armidx))))
            {
                float displacement = disttohand - kHandBackOffset * grabradiusscale[armidx];
                float absdisplacement = CMath::Abs(displacement);
                float adjustedt = displacement < 0.0f ? 3.0f * absdisplacement : absdisplacement;
                if (isheadtohandray)
                    adjustedt = disttohand + 100.0f;
                CTransfQ worldtolevel;
                if (hitti.Valid())
                    hitti.GamespaceMT()->ComputeWorldToLevel(worldtolevel);
                C3Vector currentnml = currentresult.phhitresult.colnml;
                currentnml.Normalize();
                C3Vector handdirworld = playerstate.handtransf[armidx].R().LeftMultUnitX();
                if (armidx == 0)
                    handdirworld *= -1.0f;
                C3Vector handdir = handdirworld * worldtolevel.R();
                float handdot = currentnml.Dot(handdir);
                unsigned int isvalidangle = handdot < 0.0f ? 1 : 0;
                unsigned int isbestvalidangle = mindot[armidx] < 0.0f ? 1 : 0;
                unsigned int iscloser = adjustedt < mint[armidx] ? 1 : 0;
                if (hitti.Valid())
                {
                    if ((iscloser && isvalidangle) || (isvalidangle && !isbestvalidangle) || (iscloser && !isbestvalidangle))
                    {
                        mindot[armidx] = handdot;
                        mint[armidx] = adjustedt;
                        arminfo.bestgrabidx = rayidx;
                        if (!isheadtohandray && isvalidangle)
                            ignoreheadtohandray[armidx] = 1;
                    }
                }
            }
            SR14DangerUtils::ER14BioDanger &armdanger = danger[armidx];
            SR14DangerUtils::ER14BioDanger raydanger = SR14DangerUtils::QueryDanger(currentresult);
            if (SR14DangerUtils::AsDangerousAs(raydanger, armdanger) && currentresult.phhitresult.toc < dangerdist)
            {
                dangerdist = currentresult.phhitresult.toc;
                arminfo.bestdangeridx = rayidx;
                armdanger = raydanger;
            }
        }
    }
    if (kOnlyGrabValidPalmDir)
    {
        for (unsigned int armidx = 0; armidx < 2; ++armidx)
        {
            if (mindot[armidx] > 0.0f)
            {
                SArmRayCollection &arminfo = armrays[armidx];
                arminfo.bestgrabidx = 0xffffffff;
                mint[armidx] = FLT_MAX;
                mindot[armidx] = FLT_MAX;
            }
        }
    }
    for (unsigned int armidx = 0; armidx < 2; ++armidx)
    {
        SArmRayCollection &arminfo = armrays[armidx];
        SGrabAttachInfo &bestgrab = bestgrabcandidate[armidx];
        unsigned int bgidx = arminfo.bestgrabidx;
        if (!bestgrab.ti.Valid() && bgidx != 0xffffffff)
            UpdateTouchCandidateFromRayResults(bestgrab, arminfo.rayhitobjects[bgidx], arminfo.hits[bgidx]);
        SGrabAttachInfo &bestdanger = bestdangercandidate[armidx];
        unsigned int bdidx = arminfo.bestdangeridx;
        if (!bestdanger.ti.Valid() && bdidx != 0xffffffff)
            UpdateTouchCandidateFromRayResults(bestdanger, arminfo.rayhitobjects[bdidx], arminfo.hits[bdidx]);
        do {} while (0);
    }
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14HandController::UpdateGrabOffsets(float dt)
{
    for (unsigned int armidx = 0; armidx < 2; ++armidx)
    {
        const EArm arm = static_cast<EArm>(armidx);
        if (!IsHoldingObject(arm))
            continue;

        CSpinLocker l_(graboffsetlock[arm], 0, 1);
        unsigned __int64 highestpriorityindex = 0;
        CSimpleMap<unsigned int, SR14GrabOffset> &offsets = offsetmap[arm];
        for (unsigned __int64 offsetidx = 1; offsetidx < offsets.Used(); ++offsetidx)
        {
            if (offsets.GetValue(offsetidx).priority > offsets.GetValue(highestpriorityindex).priority)
                highestpriorityindex = offsetidx;
        }

        CComponentHandle<CR14TouchInteractCS> &obj = heldobjects[arm];
        unsigned int updatelatest = 0;
        SR14GrabOffset &offset = offsets.GetValue(highestpriorityindex);
        if (offset.id != currentgraboffsetid[arm])
        {
            currentgraboffsetid[arm] = offset.id;
            offset.lerpinfo.w = 0.0f;
            updatelatest = obj.ComponentSystem<CR14TouchInteractCS>()->CanPlayerCarryObject(obj.Component()) && offset.priority != SR14GrabOffset::eRestoreFromPause;
        }
        desiredobjecttohand[arm] = offset.transform;

        offset.lerpinfo.w += dt;
        float lerp = offset.lerpinfo.w / offset.lerpinfo.x;
        lerp = CMathUtil::accelstep_(lerp, 0.0f, offset.lerpinfo.y, offset.lerpinfo.x - offset.lerpinfo.z, offset.lerpinfo.x);
        attachobjecttohand[arm] = CTransfQ(C3Vector::Lerp(lerp, attachobjecttohand[arm].T(), desiredobjecttohand[arm].T()),
                                           CQuaternion::Slerp(lerp, attachobjecttohand[arm].R(), desiredobjecttohand[arm].R()), 1.0f);
        if (updatelatest)
        {
            latestobjecttohand[arm] = attachobjecttohand[arm];
            latestattachtohandworld[arm] = C3Vector::zero;
            latestattachtohandworldr[arm] = CQuaternion();
        }
    }
}
}
}

namespace NRadEngine {
extern const unsigned __int64 kEnableDriftedFromGrabSmoothFixup;
namespace NRadGame {
void CR14HandController::UpdateAttachedObjectsBeforePhysics(const SPlayerState &playerstate, float dt)
{
    for (unsigned int armidx = 0; armidx < 2; ++armidx)
    {
        const EArm arm = static_cast<EArm>(armidx);
        if (!IsHoldingObject(arm))
        {
            timesincedetach[arm] += dt;
            continue;
        }
        CComponentHandle<CR14TouchInteractCS> &hobj = heldobjects[armidx];
        CR14TouchInteractCS *hcs = hobj.ComponentSystem<CR14TouchInteractCS>();
        CPhBody *phbody = hcs->PhBody(hobj.Component());
        if (phbody && !phbody->Active())
            ForceReleaseHeldObject(arm, 0, 0);
        if (kEnableDriftedFromGrabSmoothFixup)
        {
            C3Vector realhandworldpos = playerstate.handtransf[arm].T();
            CTransfQ objtoworld;
            if (phbody)
                objtoworld = CTransfQ(phbody->PosImmediate(), phbody->OrientImmediate(), 1.0f);
            else
                objtoworld = hcs->ComputeLocalToWorldTransfQ(hobj.Component());
            C3Vector attachhandpos = CTransfQ::Combine(AttachObjectToHandTransform(arm).Inverse(), objtoworld).T();
            C3Vector latesthandpos = CTransfQ::Combine(LatestObjectToHandTransform(arm).Inverse(), objtoworld).T();
            C3Vector handmovement = realhandworldpos - latesthandpos;
            C3Vector latesttoattach = attachhandpos - latesthandpos;
            C3Vector allowedhandmovement = C3Vector::zero;
            if (latesttoattach.SquaredMag() > 0.0001f * 0.0001f)
                allowedhandmovement = C3Vector::ProjectionOnVector(handmovement, latesttoattach);
            if (allowedhandmovement.SquaredMag() < 0.0001f * 0.0001f || allowedhandmovement.Dot(latesttoattach) < 0.0f)
                allowedhandmovement = C3Vector::zero;
            if (allowedhandmovement != C3Vector::zero)
            {
                C3Vector newlatest = latesthandpos + allowedhandmovement;
                CTransfQ newhandworld(newlatest, playerstate.handtransf[arm].R(), 1.0f);
                CTransfQ prevlatest = latestobjecttohand[arm];
                latestobjecttohand[arm] = CTransfQ::CalcLocal(newhandworld, objtoworld);
                C3Vector newlatesthandpos = CTransfQ::Combine(LatestObjectToHandTransform(arm).Inverse(), objtoworld).T();
                if ((newlatesthandpos - attachhandpos).SquaredMag() > (latesthandpos - attachhandpos).SquaredMag())
                    latestobjecttohand[arm] = prevlatest;
            }

            if (phbody && latestattachtohandworld[arm].SquaredMag() > 0.0001f)
            {
                CTransfQ attachhandworld = CTransfQ::Combine(attachobjecttohand[arm].Inverse(), CTransfQ(phbody->PosImmediate(), phbody->OrientImmediate(), 1.0f));
                C3Vector curattachtohandworld = HandWorldTransform(arm).T() - attachhandworld.T();
                float latestattachtohandworldmag = latestattachtohandworld[arm].Mag();
                C3Vector latestdir = latestattachtohandworld[arm] * (1.0f / latestattachtohandworldmag);
                float projamt = curattachtohandworld.Dot(latestdir);
                if (projamt > 0.0f && projamt < latestattachtohandworldmag)
                    latestattachtohandworld[arm] = latestdir * projamt;
            }

            if (phbody && latestattachtohandworldr[arm].SquaredMag() > 0.0001f)
            {
                C3Vector allowablerotationaxis(0.0f);
                CQuaternion latesthandtoattach = latestattachtohandworldr[arm].Inverse();
                latesthandtoattach.ToAngleAxis(allowablerotationaxis);
                float allowableangle = allowablerotationaxis.Mag();
                allowablerotationaxis.Normalize();
                CTransfQ attachpoint = CTransfQ::Combine(attachobjecttohand[arm].Inverse(), CTransfQ(phbody->PosImmediate(), phbody->OrientImmediate(), 1.0f));
                CQuaternion curattachtohandworld = attachpoint.R().Inverse() * HandWorldTransform(arm).R();
                CQuaternion curtwist = curattachtohandworld.Twist(allowablerotationaxis);
                C3Vector curtwistangleaxis(0.0f);
                curtwist.ToAngleAxis(curtwistangleaxis);
                if (curtwistangleaxis.Mag() < allowableangle)
                    latestattachtohandworldr[arm] = curtwist;
            }
        }
        hcs->UpdateBeforePhysics(hobj.Component(), playerstate);
    }
    UpdateGrabOffsets(dt);
}
}}

namespace NRadEngine {
extern const unsigned __int64 kEnableDriftedFromGrabSmoothFixup;
namespace NRadGame {
void CR14HandController::UpdateAttachedObjectsAfterPhysics()
{
    for (unsigned int armidx = 0; armidx < 2; ++armidx)
    {
        const EArm arm = static_cast<EArm>(armidx);
        if (!IsHoldingObject(arm))
            continue;
        CComponentHandle<CR14TouchInteractCS> &hobj = heldobjects[armidx];
        CR14TouchInteractCS *hcs = hobj.ComponentSystem<CR14TouchInteractCS>();
        SCompactPoolHandle hcomp = hobj.Component();
        CPhBody *body = hcs->PhBody(hcomp);
        SR14ConstraintUtils::EAnchorBodyPart anchorbodypart = gamespace->GameMT<CR14Game>()->GameplayConstraintSolverMT()->AnchorBodyPart();
        if (body)
        {
            if (attachphsamplept[arm].type != CPhSamplePoint::eInvalid)
            {
                prevattachpt[arm] = curattachpt[arm];
                prevattachnml[arm] = curattachnml[arm];
                CTransfQ worldtoparent = hcs->ComputeWorldToParentTransfQ(hobj.Component());
                curattachpt[arm] = body->SamplePointToLoc(attachphsamplept[arm]) * worldtoparent;
                curattachnml[arm] = body->SamplePointToNorm(attachphsamplept[arm]).Normalized() * worldtoparent.R();
            }
            unsigned int isnotanchor = (unsigned int)anchorbodypart != (unsigned int)arm;
            unsigned int updatelatestattachonlyondetach = hcs->UpdateLatestAttachOnlyOnDetach(hcomp);
            if (kEnableDriftedFromGrabSmoothFixup && isnotanchor && !updatelatestattachonlyondetach)
            {
                CTransfQ newobjecttohand;
                CTransfQ handtrans = HandWorldTransform(arm);
                CTransfQ localtoworld(body->PosImmediate(), body->OrientImmediate(), 1.0f);
                newobjecttohand = handtrans.Inverse();
                newobjecttohand.Prepend(localtoworld);
                latestobjecttohand[arm] = newobjecttohand;
                CTransfQ attachhandworld = CTransfQ::Combine(attachobjecttohand[arm].Inverse(), localtoworld);
                latestattachtohandworld[arm] = HandWorldTransform(arm).T() - attachhandworld.T();
                latestattachtohandworldr[arm] = attachhandworld.R().Inverse() * HandWorldTransform(arm).R();
            }
        }
        else if (kEnableDriftedFromGrabSmoothFixup && (unsigned int)anchorbodypart != (unsigned int)arm)
        {
            CTransfQ parentworld = hcs->TransformWorldImmediate(hobj.Component());
            CTransfQ handtransworld = HandWorldTransform(arm);
            latestobjecttohand[arm] = CTransfQ::Combine(parentworld, handtransworld.Inverse());
        }
        hcs->UpdateAfterPhysics(hobj.Component());
    }
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14HandController::FindHoldableObjectNoVR(SGrabAttachInfo &holdable, EArm armidx, const SPlayerState &player, EGrabTarget types, CPhId filterbybodyid)
{
    holdable.ti.Invalidate();
    const unsigned __int64 kMaxRays = 64;
    CRay rays[kMaxRays];
    unsigned __int64 numrays;
    GenerateRaysNoVR(player, armidx, rays, numrays, kMaxRays, sweeppattern);
    do {} while (0);
    float mint = FLT_MAX;
    unsigned int usetouchcontrols = CGlobal<CR14Game>(nullptr)->UseTouchControls();
    for (unsigned __int64 i = 0; i < numrays; ++i)
    {
        float maxgrabdist = FLT_MAX;
        if (usetouchcontrols)
            maxgrabdist = (kTouchGrabDistance + kHandBackOffset) * grabradiusscale[armidx];
        else
            maxgrabdist = !IsHoldingObject(armidx) ? kArmLength : kLungeGrabDistance;

        SMeshHit tmprayresult;
        CComponentHandle<CR14TouchInteractCS> hobj = query->Query(rays[i], maxgrabdist, tmprayresult, types, filterbybodyid);
        if (!hobj.Valid())
            continue;
        if (tmprayresult.phhitresult.toc < mint)
        {
            holdable.ti = hobj;
            holdable.gamespace = tmprayresult.gamespace;
            holdable.bodytgt = tmprayresult.phhitresult.phtarget;
            holdable.samplept = tmprayresult.phhitresult.smplept;
            holdable.attachpt = tmprayresult.phhitresult.colpt;
            holdable.attachnml = tmprayresult.phhitresult.colnml;
            mint = tmprayresult.phhitresult.toc;
            do {} while (0);
        }
    }
    return holdable.ti.Valid();
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14HandController::UpdateHoldableAttach(EArm arm, SGrabAttachInfo &holdable)
{
    if (!holdable.ti.Valid())
        return;
    CR14TouchInteractCS::MT *hcs = holdable.ti.ComponentSystem<CR14TouchInteractCS>();
    CPhBody *body = holdable.bodytgt.ResolveBody();
    if (!body)
        body = hcs->PhBody(holdable.ti.Component());
    CTransfQ worldtoparent;
    CTransfQ holdabletrans;
    if (body)
    {
        if (body->EffectBody())
        {
            body->UpdateCachedMassProperties(0, 1, 1);
            body->UpdateCachedOrientation();
        }
        do {} while (0);
        worldtoparent = hcs->ComputeWorldToParentTransfQ(holdable.ti.Component());
        if (attachphsamplept[arm].type != CPhSamplePoint::eInvalid)
        {
            prevattachpt[arm] = body->SamplePointToLoc(attachphsamplept[arm]) * worldtoparent;
            curattachpt[arm] = prevattachpt[arm];
            prevattachnml[arm] = body->SamplePointToNorm(attachphsamplept[arm]).Normalized() * worldtoparent.R();
            curattachnml[arm] = prevattachnml[arm];
        }
        else
        {
            prevattachpt[arm] = holdable.attachpt;
            curattachpt[arm] = prevattachpt[arm];
            prevattachnml[arm] = holdable.attachnml;
            curattachnml[arm] = prevattachnml[arm];
        }
        holdabletrans.SetT(body->PosImmediate());
        holdabletrans.SetR(body->OrientImmediate());
        holdabletrans.Append(worldtoparent);
    }
    else
    {
        gamespace->GameMT()->GameSpaceMT(holdable.gamespace)->ComputeWorldToLevel(worldtoparent);
        prevattachpt[arm] = holdable.attachpt;
        curattachpt[arm] = prevattachpt[arm];
        prevattachnml[arm] = holdable.attachnml;
        curattachnml[arm] = prevattachnml[arm];
        holdabletrans = CTransfQ(holdable.attachpt, CQuaternion(), 1.0f);
    }
    CTransfQ handtrans = CTransfQ::Combine(HandWorldTransform(arm), worldtoparent);
    if (holdable.overrideattachobjecttohand)
    {
        CTransfQ holdableworld = CTransfQ::Combine(holdabletrans, worldtoparent.Inverse());
        CTransfQ handworld = HandWorldTransform(arm);
        attachobjecttohand[arm] = holdable.attachobjecttohand;
        latestobjecttohand[arm] = CTransfQ::Combine(holdableworld, handworld.Inverse());
        CTransfQ attachhandworld = CTransfQ::Combine(attachobjecttohand[arm].Inverse(), holdableworld);
        latestattachtohandworld[arm] = handworld.T() - attachhandworld.T();
        latestattachtohandworldr[arm] = attachhandworld.R().Inverse() * handworld.R();
    }
    else
    {
        CTransfQ attachhandtrans = handtrans;
        attachobjecttohand[arm] = CTransfQ::Combine(holdabletrans, attachhandtrans.Inverse());
        latestobjecttohand[arm] = attachobjecttohand[arm];
        latestattachtohandworld[arm] = C3Vector::zero;
        latestattachtohandworldr[arm] = CQuaternion();
    }
    CSimpleMap<unsigned int, SR14GrabOffset> &offsets = offsetmap[arm];
    for (unsigned __int64 offsetidx = 1; offsetidx < offsets.Used(); ++offsetidx)
        offsets.GetValue(offsetidx).lerpinfo.w = 0.0f;
}
}}

namespace NRadEngine {
extern const float kHandGrabDuration;
extern const float kThrowVelTimeWindow;
extern const float kHandGrabVelocityScalar;
extern const float kHandGrabMinAmplitude;
namespace NRadGame {
void CR14HandController::AttachToHoldable(EArm arm, SGrabAttachInfo& holdable, unsigned int immediate, unsigned int audio)
{
    if (!holdable.ti.Valid())
        return;
    CR14TouchInteractCS::MT* hcs = holdable.ti.ComponentSystem<CR14TouchInteractCS>();
    if (!hcs->CanBeGrabbed(holdable.ti.Component()))
        return;

    ReleaseHeldObject(arm, immediate);
    EArm otherarm = OtherArm(arm);
    if (IsHoldingObject(otherarm))
    {
        unsigned int sameobj;
        if (!CanHoldAtSameTime(holdable.ti, HoldableObject(otherarm), sameobj))
        {
            if (sameobj)
                ReleaseHeldObject(otherarm, immediate);
            armflags[otherarm].Set(0x4);
        }
    }

    SR14TouchInteractCI::STarget touchtarget;
    touchtarget.gamespace = holdable.gamespace;
    touchtarget.bodytgt = holdable.bodytgt;
    attachphsamplept[arm] = holdable.samplept;
    heldobjects[arm] = holdable.ti;
    armflags[arm].Set(0x2);
    armflags[arm].Clear(0x4);
    armflags[arm].Set(0x1);
    UpdateHoldableAttach(arm, holdable);
    heldtouchcandidate[arm] = holdable;

    if (immediate)
        hcs->AttachToHand(holdable.ti.Component(), arm, holdable.attachpt, holdable.attachnml, touchtarget, CComponentHandle<CR14PlayerNavCS>(hplayernav), audio);
    else
        hcs->DeferredAttachToHand(holdable.ti.Component(), arm, holdable.attachpt, holdable.attachnml, touchtarget, CComponentHandle<CR14PlayerNavCS>(hplayernav), audio);

    if (audio)
    {
        SR14RumbleData sdata;
        sdata.seconds = kHandGrabDuration;
        float handspeed = hplayernav.compsys->HandVelWorld(hplayernav.Component(), arm, kThrowVelTimeWindow, 0).Mag();
        float amplitude = CMath::Max(kHandGrabMinAmplitude, CMath::Saturate(handspeed * kHandGrabVelocityScalar));
        if (arm == eLeftArm)
            sdata.lefttouchmotor.amplitude = amplitude;
        else
            sdata.righttouchmotor.amplitude = amplitude;
        rumble.compsys->DeferredShake(rumble.Component(), sdata);
    }
}
}}

namespace NRadEngine { namespace NRadGame {

void CR14HandController::ReleaseHeldObject(EArm arm, unsigned int immediate)
{
    armflags[arm].Clear(0x4);
    armflags[arm].Clear(0x20);
    if (!IsHoldingObject(arm))
        return;

    CComponentHandle<CR14TouchInteractCS>& heldobject = heldobjects[arm];
    CR14TouchInteractCS::MT* hcs = heldobject.ComponentSystem<CR14TouchInteractCS>();
    EArm otherarm = OtherArm(arm);
    if (hcs->UpdateLatestAttachOnlyOnDetach(heldobject.Component()) && IsHoldingObject(otherarm) && HoldableObject(otherarm) == heldobject)
    {
        CTransfQ newobjecttohand;
        CTransfQ handtrans = HandWorldTransform(otherarm);
        CTransfQ localtoworld = hcs->ComputeLocalToWorldTransfQ(heldobject.Component());
        newobjecttohand = handtrans.Inverse();
        newobjecttohand.Prepend(localtoworld);
        latestobjecttohand[otherarm] = newobjecttohand;
        CTransfQ attachhandworld = CTransfQ::Combine(attachobjecttohand[otherarm].Inverse(), localtoworld);
        latestattachtohandworld[otherarm] = HandWorldTransform(otherarm).T() - attachhandworld.T();
        latestattachtohandworldr[otherarm] = attachhandworld.R().Inverse() * HandWorldTransform(otherarm).R();
    }

    prevheldbody[arm] = hcs->PhTarget(heldobject.Component());
    prevheldcanmove[arm] = hcs->CanPlayerMoveObject(heldobject.Component());
    handgraboffsetlocalondetach[arm] = AttachGrabOffsetLocal(arm);
    CTransfQ grablocal(handgraboffsetlocalondetach[arm], CQuaternion(), 1.0f);
    handposondetach[arm] = CTransfQ::Combine(grablocal, hcs->ComputeLocalToWorldTransfQ(heldobject.Component())).T();
    timesincedetach[arm] = 0.0f;
    if (immediate)
        hcs->DetachFromHand(heldobject.Component(), arm, attachobjecttohand[arm]);
    else
        hcs->DeferredDetachFromHand(heldobject.Component(), arm, attachobjecttohand[arm]);
    heldobject.Invalidate();
    armflags[arm].Clear(0x1);
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14HandController::CanHoldAtSameTime(CComponentHandle<CR14TouchInteractCS> obj1, CComponentHandle<CR14TouchInteractCS> obj2, unsigned int &sameobj)
{
    if (!obj1.Valid() || !obj2.Valid())
        return 0;

    CR14TouchInteractCS::MT *hcs1 = obj1.ComponentSystem<CR14TouchInteractCS>();
    CR14TouchInteractCS::MT *hcs2 = obj2.ComponentSystem<CR14TouchInteractCS>();
    SCompactPoolHandle hc1 = obj1.Component();
    SCompactPoolHandle hc2 = obj2.Component();
    unsigned int canmove1 = hcs1->CanPlayerMoveObject(obj1.Component());
    unsigned int canmove2 = hcs2->CanPlayerMoveObject(obj2.Component());
    unsigned int result = CanHoldAtSameTime(hcs1->PhTarget(hc1), canmove1, hcs2->PhTarget(hc2), canmove2, sameobj);
    if (sameobj && hcs1->SupportsTwoHandedGrab(hc1))
        result = 1;
    if (sameobj && !hcs1->CanPlayerMoveObject(hc1) && hcs1->UseDefaultUpdate(hc1))
        result = 1;
    return result;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14HandController::CanHoldAtSameTime(CPhTarget obj1, unsigned int canmove1, CPhTarget obj2, unsigned int canmove2, unsigned int &sameobj)
{
    const CPhBody *b1 = obj1.ResolveBody();
    const CPhBody *b2 = obj2.ResolveBody();
    unsigned int canhold = 1;
    sameobj = 0;
    if (!canmove1 && !canmove2)
    {
        sameobj = b1 == b2;
        canhold = 0;
    }
    else if (canmove1 && canmove2 && b1 && b2)
    {
        if (b1 == b2)
        {
            canhold = 0;
            sameobj = 1;
        }
        else
        {
            CTable<const CR14FutureCuttableCS::MT *> cuttables(CMemParmsT<unsigned __int64>(gamespace->NumGameSpaces(), 0, CThreadData<CStackAllocator, 0>::Instance()));
            gamespace->GlobalFindComponentSystemMT<CR14FutureCuttableCS>(&cuttables);
            for (unsigned __int64 i = 0; i < cuttables.Used(); ++i)
            {
                if (cuttables[i] && cuttables[i]->BodiesAreAttached(obj1, obj2))
                {
                    canhold = 0;
                    sameobj = 1;
                    break;
                }
            }
        }
    }
    return canhold;
}
}}

namespace NRadEngine {
extern const float kFixupFromDetachPosToTouchPosTime;
namespace NRadGame {
void CR14HandController::InitializeArmSweepRayPattern()
{
    sweeppattern.Reset();
    sweeppattern.Reserve(64);
    sweeppattern.SetExpansion(0);
    C3Vector out = C3Vector::unitx;
    C3Vector at = C3Vector::unitz;
    C3Vector up = C3Vector::unity;
    unsigned __int64 numoutsteps = 10;
    unsigned __int64 numupsteps = 2;
    sweeppattern.Grow(at);
    for (unsigned __int64 i = 1; i < numoutsteps; ++i)
    {
        C3Vector outdircurr = (at + (out - at) * ((float)i / (float)numoutsteps)).Normalized();
        C3Vector updircurr = (at + (up - at) * ((float)i / (float)(numoutsteps - 1))).Normalized();
        sweeppattern.Grow(outdircurr);
        for (unsigned __int64 k = 0; k < numupsteps; ++k)
        {
            float uppct = (float)(k + 1) / (float)numupsteps;
            C3Vector arm = (outdircurr + (updircurr - outdircurr) * uppct).Normalized();
            sweeppattern.Grow(arm);
            arm.y *= -1.0f;
            sweeppattern.Grow(arm);
        }
    }
    timesincedetach[eLeftArm] = kFixupFromDetachPosToTouchPosTime;
    timesincedetach[eRightArm] = kFixupFromDetachPosToTouchPosTime;
}
}}

namespace NRadEngine {
extern const float kHCCreepDist;
namespace NRadGame {
static C3Vector palmoffset(0.025f, -0.03f, -0.02f);
void CR14HandController::InitializeRayCollection()
{
    C3Vector fingerdir(-kTouchGrabDistance, 0.0f, 0.0f);
    const float spread = 0.05f;
    SArmRayCollection &leftrays = armrays[0];
    SArmRayCollection &rightrays = armrays[1];
    C3Vector mirror(-1.0f, 1.0f, 1.0f);
    leftrays.rays[0].FromN(C3Vector(kHandBackOffset, -spread, -spread) + palmoffset, fingerdir + palmoffset);
    leftrays.rays[1].FromN(C3Vector(kHandBackOffset, -spread, spread) + palmoffset, fingerdir + palmoffset);
    leftrays.rays[2].FromN(C3Vector(kHandBackOffset, spread, 0.0f) + palmoffset, fingerdir + palmoffset);
    leftrays.rays[3].FromN(palmoffset, palmoffset + C3Vector(0.0f, kHCCreepDist, 0.0f));
    leftrays.rays[4].FromN(palmoffset, palmoffset + C3Vector(0.0f, -kHCCreepDist, 0.0f));
    leftrays.rays[5].FromN(palmoffset, palmoffset + C3Vector(0.0f, 0.0f, kHCCreepDist));
    leftrays.rays[6].FromN(palmoffset, palmoffset + C3Vector(0.0f, 0.0f, -kHCCreepDist));
    leftrays.rays[7].FromN(palmoffset, palmoffset + C3Vector(kHCCreepDist, 0.0f, 0.0f));
    for (unsigned int i = 0; i < 3; ++i)
        rightrays.rays[i].FromN(leftrays.rays[i].origin * mirror, (fingerdir + palmoffset) * mirror);
    for (unsigned int i = 3; i < 8; ++i)
    {
        rightrays.rays[i] = CRay(palmoffset * mirror, leftrays.rays[i].dir * mirror);
        rightrays.rays[i].dir.Normalize();
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HandController::ReleaseObjectInGS(CncaGameSpace *gs)
{
    for (unsigned __int64 armidx = 0; armidx < 2; ++armidx)
    {
        const EArm arm = static_cast<EArm>(armidx);
        CComponentHandle<CR14TouchInteractCS> hobj = HoldableObject(arm);
        if (hobj.Valid())
        {
            CR14TouchInteractCS::MT *tics = hobj.ComponentSystem<CR14TouchInteractCS>();
            if (tics->TargetGameSpace(hobj.Component()) == gs->LevelName())
                ForceReleaseHeldObject(arm, 0, 0);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HandController::UpdatePreGrabSettings(float dt, unsigned int armidx)
{
    const EArm arm = static_cast<EArm>(armidx);
    if (ArmGrabInput(arm) > 4.76837158e-07f && !IsHoldingObject(arm))
    {
        SCompactPoolHandle closestbutton;
        float buttondistance;
        unsigned int foundbutton = CR14ButtonInteractCS::ClosestGrabbableButtonGlobal(static_cast<EArm>(armidx), gamespace, closestbutton, buttondistance);
        float newmaxtime = kPreGrabTime;
        if (foundbutton && buttondistance < kPreGrabTimeNearButtonDist)
            newmaxtime = kPreGrabTimeNearButton;
        float newgrabscale = 1.0f;
        if (foundbutton && buttondistance < kGrabRadiusScaleNearButtonDist)
            newgrabscale = kGrabRadiusScaleNearButton;

        if (pregrabtimer[armidx] < 1.1920929e-07f)
        {
            pregrabmaxtime[armidx] = newmaxtime;
            grabradiusscale[armidx] = newgrabscale;
        }
        else
        {
            if (kIsButtonPreGrabTimePermanent)
                pregrabmaxtime[armidx] = CMath::Min(newmaxtime, pregrabmaxtime[armidx]);
            else
                pregrabmaxtime[armidx] = newmaxtime;

            if (kIsButtonPreGrabRadiusPermanent)
                grabradiusscale[armidx] = CMath::Min(newgrabscale, grabradiusscale[armidx]);
            else
                grabradiusscale[armidx] = newgrabscale;
        }
        pregrabtimer[armidx] += dt;
    }
    else
    {
        pregrabtimer[armidx] = 0.0f;
        grabradiusscale[armidx] = 1.0f;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
int CR14HandController::Initialize(CncaGameSpace::MT *gs_)
{
    query = RAD_NEW(CR14TouchInteractQuery);
    RAD_CHECK_RETURN(query->Initialize(gs_));
    InitializeArmSweepRayPattern();
    InitializeRayCollection();
    tasks.Setup(CMemParmsT<unsigned __int64>(0x24, 0, CMemoryContext::CurrentPtr()));
    idcounter = 0;
    SR14GrabOffset baseoffset;
    baseoffset.priority = SR14GrabOffset::eBase;
    baseoffset.transform = CTransfQ::identity;
    for (unsigned __int64 i = 0; i < 2; ++i)
    {
        pregrabtimer[i] = 0.0f;
        pregrabmaxtime[i] = kPreGrabTime;
        armflags[i] = 0;
        heldobjects[i] = CComponentHandle<CR14TouchInteractCS>();
        prevheldbody[i] = CPhTarget(kEmptySymbol);
        prevheldcanmove[i] = 0;
        grabradiusscale[i] = 1.0f;
        offsetmap[i].Setup(CMemParmsT<unsigned __int64>(0x20, 0, CMemoryContext::CurrentPtr()));
        currentgraboffsetid[i] = 0xffffffff;
        baseoffset.arm = static_cast<EArm>(i);
        baseoffset.id = idcounter;
        idcounter = idcounter + 1;
        offsetmap[i].InsertSorted(baseoffset.id, baseoffset);
    }
    gamespace = gs_;
    return 0;
}
}}

namespace NRadEngine {
namespace NRadGame {
int CR14HandController::Shutdown()
{
    sweeppattern.Reset();
    RAD_DELETE(query);
    query = nullptr;
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HandController::UpdateBeginFrame()
{
    for (unsigned __int64 armidx = 0; armidx < 2; ++armidx)
    {
        armflags[armidx].Clear(0x1);
        if (IsHoldingObject(static_cast<EArm>(armidx)))
        {
            CComponentHandle<CR14TouchInteractCS> &obj = heldobjects[armidx];
            do {} while (0);
            CR14TouchInteractCS *hocs = obj.ComponentSystem<CR14TouchInteractCS>();
            do {} while (0);
            hocs->SetAttachedThisFrame(obj.Component(), 0);
        }
    }
}
}}

namespace NRadEngine {
extern const unsigned __int64 kEnablePalmBodyQuery;
void NRadGame::CR14HandController::UpdateBeforePhysicsBeforeRaycasts(const SPlayerState &playerstate_, float dt, TTaskGroup *taskgroup) {
    playerstate = playerstate_;
    for (unsigned int i = 0; i < 2; ++i) {
        bestgrabcandidate[i].ti.Invalidate();
        bestdangercandidate[i].ti.Invalidate();
    }
    if (kEnablePalmBodyQuery) UpdateQueryBodiesNearHands(playerstate_);
    UpdateMeshHitsCast(playerstate_, taskgroup, CPhId(0xffffffff));
}
}

namespace NRadEngine {
extern const unsigned __int64 kEnablePreGrabTimeLimit;
namespace NRadGame {

void CR14HandController::UpdateBeforePhysicsAfterRaycasts(const SPlayerState& playerstate_, float dt)
{
    static SR14ConstraintUtils::EAnchorBodyPart anchor = SR14ConstraintUtils::eHead;
    UpdateMeshHitsCollate(playerstate_);
    anchor = gamespace->GameMT<CR14Game>()->GameplayConstraintSolverMT()->AnchorBodyPart();
    unsigned int usetouchcontrols = CGlobal<CR14Game>(nullptr)->UseTouchControls();

    for (unsigned int armidx = 0; armidx < eArmCount; ++armidx)
    {
        EArm arm = static_cast<EArm>(armidx);
        if (playerstate.grabdigital[armidx] < 1.1920929e-07f)
        {
            armflags[arm].Clear(0x2);
            armflags[arm].Clear(0x4);
        }
        UpdatePreGrabSettings(dt, armidx);
        if (CanGrabObject(arm, 0))
        {
            SGrabAttachInfo bestgrab;
            if (usetouchcontrols)
                bestgrab = BestGrabObject(arm);
            else
                FindHoldableObjectNoVR(bestgrab, arm, playerstate, static_cast<EGrabTarget>(0xf), CPhId(0xffffffff));
            if (bestgrab.ti.Valid())
                AttachToHoldable(arm, bestgrab, 1, 1);
        }
        if (CanReleaseObject(arm))
            ReleaseHeldObject(arm, 1);
    }

    for (unsigned int armidx = 0; armidx < eArmCount; ++armidx)
    {
        EArm arm = static_cast<EArm>(armidx);
        unsigned int wantsgrab = armflags[arm].True(0x4);
        unsigned int otherarmfree = !IsHoldingObject(OtherArm(arm));
        if (wantsgrab && otherarmfree && usetouchcontrols && (IsHoldingObject(arm) || CanGrabObject(arm, 1)))
        {
            SGrabAttachInfo bestgrab = BestGrabObject(arm);
            if (bestgrab.ti.Valid())
            {
                CR14TouchInteractCS::MT* hcs1 = bestgrab.ti.ComponentSystem<CR14TouchInteractCS>();
                unsigned int sameobj;
                if (!CanHoldAtSameTime(hcs1->PhTarget(bestgrab.ti.Component()), hcs1->CanPlayerMoveObject(bestgrab.ti.Component()), prevheldbody[arm], prevheldcanmove[arm], sameobj))
                    AttachToHoldable(arm, bestgrab, 1, 1);
            }
        }
    }
    UpdateAttachedObjectsBeforePhysics(playerstate, dt);
}
}}

namespace NRadEngine {extern const unsigned __int64 kEnableHandSlideOnObject;
namespace NRadGame {

void CR14HandController::UpdateAfterPhysics()
{
    static SR14ConstraintUtils::EAnchorBodyPart anchor = SR14ConstraintUtils::eHead;
    anchor = gamespace->GameMT<CR14Game>()->GameplayConstraintSolverMT()->AnchorBodyPart();
    unsigned int usetouchcontrols = CGlobal<CR14Game>(nullptr)->UseTouchControls();

    for (unsigned int i = 0; i < eArmCount; ++i)
    {
        EArm arm = static_cast<EArm>(i);
        if (CanUpdateGrab(arm, anchor))
        {
            SGrabAttachInfo attachinfo;
            if (usetouchcontrols)
                attachinfo = BestGrabObject(arm);
            if (attachinfo.ti.Valid() && attachinfo.ti == heldobjects[i])
                UpdateHoldableAttach(arm, attachinfo);
        }
    }

    UpdateAttachedObjectsAfterPhysics();

    if (teleportobjframe == gamespace->FrameNumber())
    {
        for (unsigned int i = 0; i < eArmCount; ++i)
        {
            EArm arm = static_cast<EArm>(i);
            if (!IsHoldingMoveableObject(arm))
                continue;
            CComponentHandle<CR14TouchInteractCS> obj = HoldableObject(arm);
            if (!obj.Valid())
                continue;
            CComponentHandle<CPhysicsCS> physics;
            physics.Find(obj, kEmptySymbol);
            if (physics.Valid())
                physics.ComponentSystem<CPhysicsCS>()->DeferredSetWorldVelocity(physics.Component(), teleportobjvel);
            hplayernav.compsys->DeferredSetVelocity(hplayernav.Component(), teleportobjvel);
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {

void CR14HandController::OnGamespaceUnload(CncaGameSpace *gs) { ReleaseObjectInGS(gs); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14HandController::OnGamespaceDisabled(CncaGameSpace *gs) { ReleaseObjectInGS(gs); }
}}

namespace NRadEngine { namespace NRadGame {
void CR14HandController::ForceReleaseHeldObject(EArm arm, unsigned int simulatereleaseinput, unsigned int teleporting)
{
    armflags[arm].Clear(0x8);
    ReleaseHeldObject(arm, teleporting);
    if (simulatereleaseinput)
        armflags[arm].Clear(0x2);
}

unsigned int CR14HandController::ForceGrab(EArm arm, CPhId bodyid, unsigned int audio)
{
    if (IsHoldingObject(arm))
        ForceReleaseHeldObject(arm, 0, 0);

    SGrabAttachInfo bestobj;
    SMeshHit hit;
    unsigned int usetouchcontrols = CGlobal<CR14Game>(nullptr)->UseTouchControls();
    if (usetouchcontrols)
    {
        if (bodyid != CPhId(0xffffffff))
        {
            bestgrabcandidate[arm].ti.Invalidate();
            UpdateMeshHitsCast(playerstate, nullptr, bodyid);
            UpdateMeshHitsCollate(playerstate);
            bestobj = BestGrabObject(arm);
        }
        else
        {
            ForceReleaseHeldObject(arm, 1, 0);
        }
    }
    else
    {
        FindHoldableObjectNoVR(bestobj, arm, playerstate, static_cast<EGrabTarget>(0xf), bodyid);
    }

    if (bestobj.ti.Valid())
        AttachToHoldable(arm, bestobj, 0, audio);
    return bestobj.ti.Valid();
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HandController::DisableGripBreakUntilRelease(EArm arm) { armflags[arm].Set(0x20); }
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14HandController::ForceGrab(EArm arm, EGrabTarget types, unsigned int lock)
{
    if (IsHoldingObject(arm))
        ForceReleaseHeldObject(arm, 0, 0);

    SGrabAttachInfo tc;
    if ((types & 0x10) && bestdangercandidate[arm].ti.Valid())
        tc = BestDangerObject(arm);
    else
        tc = BestGrabObject(arm);

    if (tc.ti.Valid())
        AttachToHoldable(arm, tc, 0, 1);
    armflags[arm].SetTo(0x8, lock);
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14HandController::IsHoldingStaticObject(EArm arm) const
{
    CComponentHandle<CR14TouchInteractCS> obj = heldobjects[arm];
    if (!obj.Valid())
        return 0;
    CR14TouchInteractCS::MT* cs = obj.ComponentSystem<CR14TouchInteractCS>();
    if (cs)
        return !cs->CanPlayerMoveObject(obj.Component());
    return 0;
}
}}

namespace NRadEngine { namespace NRadGame {
const void CR14HandController::AttachSurfaceData(EArm arm, C3Vector &attachpt, C3Vector &attachnml, CPhTarget &bodytgt, CPhSamplePoint &samplept) const {
    attachpt = curattachpt[arm];
    attachnml = curattachnml[arm];
    const CR14TouchInteractCS::MT *cs = heldobjects[arm].ComponentSystem<CR14TouchInteractCS>();
    bodytgt = cs->Target(heldobjects[arm].Component()).bodytgt;
    samplept = attachphsamplept[arm];
}
}}

namespace NRadEngine { namespace NRadGame {
C3Vector CR14HandController::AttachedPosition(EArm arm) const
{
    if (!IsHoldingObject(arm))
        return C3Vector::zero;
    const CR14TouchInteractCS::MT *cs = heldobjects[arm].ComponentSystem<CR14TouchInteractCS>();
    do {} while (0);
    return curattachpt[arm] * cs->ComputeParentToWorldTransfQ(heldobjects[arm].Component());
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14HandController::HandWorldTransform(EArm arm) const
{
    const CR14PlayerNavCS::MT * playercs = static_cast<const CR14PlayerNavCS::MT *>(hplayernav.compsys);
    CTransfQS righthandtrans = playercs->FinalRightHandTransform(hplayernav.Component(), 1);
    CTransfQS lefthandtrans = playercs->FinalLeftHandTransform(hplayernav.Component(), 1);
    CTransfQS handtrans = (arm == eLeftArm) ? lefthandtrans : righthandtrans;
    return CTransfQ(handtrans.T(), handtrans.R(), handtrans.S().x);
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14HandController::AttachHandWorldTransform(EArm arm) const
{
    CTransfQ result(C3Vector(0.0f), CQuaternion(), 1.0f);
    if (!IsHoldingObject(arm))
        return result;
    const CR14TouchInteractCS::MT *cs = heldobjects[arm].ComponentSystem<CR14TouchInteractCS>();
    if (cs)
        result = CTransfQ::Combine(attachobjecttohand[arm].Inverse(), cs->ComputeLocalToWorldTransfQ(heldobjects[arm].Component()));
    else
        do {} while (0);
    return result;
}
}}

namespace NRadEngine { namespace NRadGame {
EArm CR14HandController::NewestAttachedHand() const
{
    if (!heldobjects[eLeftArm].Valid() && !heldobjects[eRightArm].Valid())
        return eLeftArm;

    if (heldobjects[eLeftArm].Valid() && heldobjects[eRightArm].Valid())
    {
        const CComponentHandle<CR14TouchInteractCS> & lobj = heldobjects[eLeftArm];
        const CComponentHandle<CR14TouchInteractCS> & robj = heldobjects[eRightArm];
        const CR14TouchInteractCS * lhocs = lobj.ComponentSystem<CR14TouchInteractCS>();
        SCompactPoolHandle lcomp = lobj.Component();
        if (lhocs->components.Get(lcomp).heldbyarm[eLeftArm] &&
            lhocs->components.Get(lcomp).heldbyarm[eRightArm])
            return lhocs->components.Get(lcomp).lastattachedarm;

        float ltime = lhocs->components.Get(lobj.Component()).holdingtime;
        const CR14TouchInteractCS * rhocs = robj.ComponentSystem<CR14TouchInteractCS>();
        float rtime = rhocs->components.Get(robj.Component()).holdingtime;
        return (ltime < rtime) ? eLeftArm : eRightArm;
    }

    return heldobjects[eLeftArm].Valid() ? eLeftArm : eRightArm;
}
}}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14HandController::CanGrabObject(EArm arm, unsigned int ignorereleased) const
{
    if (static_cast<CR14Game*>(static_cast<CncaGame*>(gamespace->GameMT()))->Multiplayer() || !kEnablePreGrabTimeLimit || pregrabtimer[arm] <= pregrabmaxtime[arm])
        return !IsHoldingObject(arm) && ArmGrabInput(arm) > 4.76837158e-07f && (armflags[arm].False(0x2) || ignorereleased) && armflags[arm].False(0x10);
    return 0;
}
}}
namespace NRadEngine { namespace NRadGame {

unsigned int CR14HandController::CanUpdateGrab(EArm arm, SR14ConstraintUtils::EAnchorBodyPart anchorpart) const
{
    unsigned int result = 0;
    result = kEnableHandSlideOnObject && IsHoldingObject(arm) && ArmGrabInput(arm) > 4.76837158e-07f && armflags[arm].False(0x10) &&
             static_cast<unsigned int>(anchorpart) != static_cast<unsigned int>(arm);
    return result;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14HandController::CanReleaseObject(EArm arm) const
{
    return armflags[arm].False(0x8) && IsHoldingObject(arm) && ArmGrabInput(arm) <= 4.76837158e-07f;
}
}}

namespace NRadEngine { namespace NRadGame {
unsigned int CR14HandController::GripBreakDisabled(EArm arm) const { return armflags[arm].True(0x20); }
}}

namespace NRadEngine { namespace NRadGame {
float CR14HandController::ArmGrabInput(EArm arm) const { return playerstate.grabdigital[arm]; }
}}

namespace NRadEngine { namespace NRadGame {
void CR14HandController::TeleportHeldObjectsToHands()
{
    teleportobjframe = gamespace->FrameNumber();
    teleportobjvel = hplayernav.compsys->Velocity(hplayernav.Component());

    for (unsigned int i = 0; i < eArmCount; ++i)
    {
        EArm arm = static_cast<EArm>(i);
        if (!IsHoldingMoveableObject(arm))
            continue;
        CComponentHandle<CR14TouchInteractCS> obj = HoldableObject(arm);
        if (!obj.Valid())
            continue;
        CComponentHandle<CR14ImpulseToHand2WayTouchTypeCS> impulse2way;
        impulse2way.Find(obj, kEmptySymbol);
        if (impulse2way.Valid())
        {
            CR14ImpulseToHand2WayTouchTypeCS::MT* impulse2waycs = impulse2way.ComponentSystem<CR14ImpulseToHand2WayTouchTypeCS>();
            SCompactPoolHandle impulse2waycomp = impulse2way.Component();
            if (impulse2waycs->AppliesHandRotation(impulse2waycomp))
                obj.ComponentSystem<CR14TouchInteractCS>()->OverrideUseOneToOneThisFrame(obj.Component());
            else
                obj.ComponentSystem<CR14TouchInteractCS>()->OverrideUseAlwaysMovePlayerThisFrame(obj.Component());
        }
    }
}
}}

namespace NRadEngine { namespace NRadGame {
void CR14HandController::SetPlayerNav(const CLocalComponentHandle<CR14PlayerNavCS> &handle) {
    hplayernav = handle;
    query->SetPlayerNav(handle);
}
}}
namespace NRadEngine { namespace NRadGame {
unsigned int CR14HandController::IsHoldingBody(EArm arm, CPhId bodyid) const
{
    CComponentHandle<CR14TouchInteractCS> obj = heldobjects[arm];
    if (!obj.Valid())
        return 0;
    const CR14TouchInteractCS::MT *hocs = obj.ComponentSystem<CR14TouchInteractCS>();
    do {} while (0);
    if (!hocs)
        return 0;
    return hocs->PhTarget(obj.Component()).Id() == bodyid;
}
}}

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14HandController::AttachObjectToHandTransform(EArm arm) const { return attachobjecttohand[arm]; }
}}

namespace NRadEngine { namespace NRadGame {
CTransfQ CR14HandController::LatestObjectToHandTransform(EArm arm) const
{
    if (!IsHoldingObject(arm))
        return CTransfQ(C3Vector(0.0f), CQuaternion(), 1.0f);
    return latestobjecttohand[arm];
}
}}

namespace NRadEngine {
C3Vector NRadGame::CR14HandController::LatestObjectAttachToHandWorld(EArm arm) const {
    if (!IsHoldingObject(arm)) return C3Vector(0.0f, 0.0f, 0.0f);
    return latestattachtohandworld[arm];
}
}

namespace NRadEngine {
CQuaternion NRadGame::CR14HandController::LatestObjectAttachToHandWorldRotation(EArm arm) const {
    if (!IsHoldingObject(arm)) return CQuaternion();
    return latestattachtohandworldr[arm];
}
}

namespace NRadEngine { namespace NRadGame {
void CR14HandController::AddObjectToHandTransform(SR14GrabOffset &offset)
{
    const EArm &arm = offset.arm;
    if (!IsHoldingObject(arm))
        return;

    CSpinLocker l_(graboffsetlock[arm], 0, 1);
    unsigned __int64 index = 0xffffffffffffffff;
    if (offset.id == 0xffffffff || !offsetmap[arm].FindKey(offset.id, index))
    {
        if (offsetmap[arm].Full())
        {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Arm grab offsets have reached max requests of %llu", offsetmap[arm].Max()); } while (0);
            return;
        }
        if (offset.id == 0xffffffff)
            offset.id = CSysThread::AtomicIncrementVariable32(reinterpret_cast<volatile RAD_LONG *>(&idcounter));
        offsetmap[arm].InsertSorted(offset.id, offset);
    }
    else
    {
        SR14GrabOffset &current = offsetmap[arm].GetValue(index);
        const float lerp = current.lerpinfo.w;
        current = offset;
        current.lerpinfo.w = lerp;
    }
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14HandController::RemoveObjectToHandTransform(SR14GrabOffset &offset)
{
    RAD_ASSERT(offset.Valid());
    if (offset.Valid())
    {
        CSpinLocker l_(graboffsetlock[offset.arm], 0, 1);
        CSimpleMap<unsigned int, SR14GrabOffset> &offsets = offsetmap[offset.arm];
        unsigned __int64 index = 0xffffffffffffffff;
        if (offsets.FindKey(offset.id, index))
            offsets.Remove(offsets.FindKey(offset.id));
    }
    offset.Invalidate();
}
}}

namespace NRadEngine {
namespace NRadGame {
void CR14HandController::RemoveAllObjectToHandTransforms(EArm arm)
{
    CSpinLocker l_(graboffsetlock[arm], 0, 1);
    offsetmap[arm].RemoveAll();
    SR14GrabOffset baseoffset;
    baseoffset.priority = SR14GrabOffset::eBase;
    baseoffset.transform = CTransfQ::identity;
    baseoffset.arm = arm;
    baseoffset.id = CSysThread::AtomicIncrementVariable32(reinterpret_cast<volatile RAD_LONG *>(&idcounter));
    offsetmap[arm].InsertSorted(baseoffset.id, baseoffset);
}
}}

namespace NRadEngine { namespace NRadGame {
C3Vector CR14HandController::AttachGrabOffsetLocal(EArm arm) const { return AttachObjectToHandTransform(arm).Inverse().T(); }
}}

namespace NRadEngine { namespace NRadGame {
C3Vector CR14HandController::ReferenceMotionWorld(EArm arm) const
{
    const CR14TouchInteractCS::MT *tics = heldobjects[arm].ComponentSystem<CR14TouchInteractCS>();
    SCompactPoolHandle ticomp = heldobjects[arm].Component();
    unsigned int canmoveobject = tics->CanPlayerMoveObject(ticomp);
    if (!canmoveobject)
    {
        C3Vector refmotion = curattachpt[arm] - prevattachpt[arm];
        return refmotion * tics->ComputeParentToWorldTransfQ(ticomp).R();
    }
    else
    {
        return C3Vector::zero;
    }
}
}}

namespace NRadEngine { namespace NRadGame {
CPhTarget CR14HandController::HoldableObjectBodyTarget(EArm arm) const {
    if (!IsHoldingObject(arm))
        return CPhTarget(kEmptySymbol, CPhId(), CPhId(), 0);
    const CComponentHandle<CR14TouchInteractCS> &obj = heldobjects[arm];
    const CR14TouchInteractCS::MT *hocs = obj.ComponentSystem<CR14TouchInteractCS>();
    return hocs->PhTarget(obj.Component());
}
}}

namespace NRadEngine { namespace NRadGame {
CPhBody *CR14HandController::HoldableObjectBody(EArm arm) const {
    if (!IsHoldingObject(arm))
        return 0;
    const CComponentHandle<CR14TouchInteractCS> &obj = heldobjects[arm];
    const CR14TouchInteractCS::MT *hocs = obj.ComponentSystem<CR14TouchInteractCS>();
    return hocs->PhBody(obj.Component());
}
}}

namespace NRadEngine {
NRadGame::SGrabAttachInfo NRadGame::CR14HandController::HeldGrabAttachInfo(EArm arm) const { return heldtouchcandidate[arm]; }
}
