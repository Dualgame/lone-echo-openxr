#pragma once
#include "physics/cphid.h"

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/cset.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/containers/ctablext.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/numerics/c34matrix.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cbox.h"
#include "engine/libs/numerics/ckdop.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphatmosphere.h"
#include "engine/libs/physics/cphpairs.h"
#include "engine/libs/gs/cgmaterialfx.h"
#include "engine/libs/physics/cphgeo.h"
#include "engine/libs/physics/data/cphdata.h"
#include "engine/libs/physics/cphzonegrids.h"
#include "engine/libs/physics/cphcompound.h"
#include "engine/libs/physics/cphdistanceconstraints.h"
#include "engine/libs/physics/cphshapeconstraints.h"
#include "engine/libs/physics/cphpressureconstraints.h"
#include "engine/libs/physics/cphregionevent.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/cphnarrowphase.h"
#include "engine/libs/physics/cphscript.h"
#include "engine/libs/physics/cpheventdb.h"
#include "engine/libs/containers/ccallback.h"
#include "engine/libs/physics/cphconstraintevent.h"
#include "engine/libs/physics/cphcontact.h"
#include "engine/libs/physics/cphforcefield.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/physics/cphpagedpool.h"
#include "engine/libs/physics/cphparticle.h"
#include "engine/libs/physics/cphpinconstraint.h"
#include "engine/libs/physics/cphskeleton.h"
#include "engine/libs/physics/cphspherecollcand.h"
#include "engine/libs/physics/phevents.h"
#include "engine/libs/profile/ctimer.h"
#include "engine/libs/threading/cmutex.h"
#include "engine/libs/threading/creentrantmutex.h"
#include <stddef.h>
#ifndef RADX_PMEM
#define RADX_PMEM
struct __pmem8 { void *a; }; struct __pmem16 { void *a, *b; }; struct __pmem24 { void *a, *b, *c; };
#endif
namespace NRadEngine { template <class T0, class T1> class CCallback; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { struct SPhApplyForceData; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { class CPhFrameRecord; }
namespace NRadEngine { class CPhId; }
namespace NRadEngine { class CPhBroadPhase; }
namespace NRadEngine { class CPhMidPhase; }
namespace NRadEngine { class CPhNarrowPhase; }
namespace NRadEngine { struct SPhApplyForceDataX; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { struct SPhDeltaParms; }
namespace NRadEngine { struct SPhEdgeDeltaParms; }
namespace NRadEngine { struct SPhConstraintEventRecord; }
namespace NRadEngine { struct SPhQueryCollisionRequest; }
namespace NRadEngine { class CPhZoneGrids; }
namespace NRadEngine { class CTransfQS; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CBox; }
namespace NRadEngine { class CPhAtmosphere; }
namespace NRadEngine { template <class T0> class CPhTable; }
namespace NRadEngine { class CPhCompound; }
namespace NRadEngine { class CPhForceField; }
namespace NRadEngine { class CPhScript; }
namespace NRadEngine { class CPhRegionEvent; }
namespace NRadEngine { class CPhConstraintEvent; }
namespace NRadEngine { class CPhSkeleton; }
namespace NRadEngine { class CPhPinConstraint; }
namespace NRadEngine { class CPhDistanceConstraints; }
namespace NRadEngine { class CPhShapeConstraints; }
namespace NRadEngine { class CPhPressureConstraints; }
namespace NRadEngine { class CPhSamplePoint; }
namespace NRadEngine { class CStackAllocator; }
namespace NRadEngine { class CPhContact; }
namespace NRadEngine { class CMutex; }
namespace NRadEngine { struct SPhZoneMemoryUsage; }
namespace NRadEngine { class CPhZone; }
typedef ::NRadEngine::CCallback<::NRadEngine::CPhBody const &,unsigned int> NRadEngine_CCallback_NRadEngine_CPhBody_const_unsigned_int;
namespace NRadEngine {
}
static_assert(sizeof(::NRadEngine_CCallback_NRadEngine_CPhBody_const_unsigned_int) == 16, "sizeof NRadEngine_CCallback_NRadEngine_CPhBody_const_unsigned_int");
static_assert(offsetof(::NRadEngine_CCallback_NRadEngine_CPhBody_const_unsigned_int, self) == 0, "offsetof NRadEngine_CCallback_NRadEngine_CPhBody_const_unsigned_int::self");
static_assert(offsetof(::NRadEngine_CCallback_NRadEngine_CPhBody_const_unsigned_int, fn) == 8, "offsetof NRadEngine_CCallback_NRadEngine_CPhBody_const_unsigned_int::fn");
namespace NRadEngine {
struct SPhQueryCollisionRequest {
public:
    ::NRadEngine::C3Vector from;
    ::NRadEngine::C3Vector to;
    ::NRadEngine::CPhId btmpl;
    unsigned int pad;
    ::NRadEngine::CTable<::NRadEngine::C3Vector> btmplto;
    ::NRadEngine::CFlagsT<unsigned int,1> bodytype;
    ::NRadEngine::CFlagsT<unsigned int,1> bodymask;
    unsigned int bodyset;
    ::NRadEngine::CFlagsT<unsigned int,1> bsettype;
    ::NRadEngine::CFlagsT<unsigned int,1> bsetmask;
    struct {
    public:
        unsigned int dynamics : 1;
        unsigned int statics : 1;
        unsigned int statcomp : 1;
        unsigned int effects : 1;
        unsigned int useproxy : 1;
        unsigned int unused : 27;
    } opts;
    ::NRadEngine::CCallback<::NRadEngine::CPhBody const &,unsigned int> rayproc;
    ::NRadEngine::CPhId hit;
    float toc;
    ::NRadEngine::C3Vector poc;
    ::NRadEngine::C3Vector nor;
    ::NRadEngine::CPhSamplePoint hpt;
    ::NRadEngine::CPhId sbodyid_;
    SPhQueryCollisionRequest(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
};
}
static_assert(sizeof(::NRadEngine::SPhQueryCollisionRequest) == 184, "sizeof NRadEngine::SPhQueryCollisionRequest");
static_assert(offsetof(::NRadEngine::SPhQueryCollisionRequest, from) == 0, "offsetof NRadEngine::SPhQueryCollisionRequest::from");
static_assert(offsetof(::NRadEngine::SPhQueryCollisionRequest, to) == 12, "offsetof NRadEngine::SPhQueryCollisionRequest::to");
static_assert(offsetof(::NRadEngine::SPhQueryCollisionRequest, btmpl) == 24, "offsetof NRadEngine::SPhQueryCollisionRequest::btmpl");
static_assert(offsetof(::NRadEngine::SPhQueryCollisionRequest, pad) == 28, "offsetof NRadEngine::SPhQueryCollisionRequest::pad");
static_assert(offsetof(::NRadEngine::SPhQueryCollisionRequest, btmplto) == 32, "offsetof NRadEngine::SPhQueryCollisionRequest::btmplto");
static_assert(offsetof(::NRadEngine::SPhQueryCollisionRequest, bodytype) == 88, "offsetof NRadEngine::SPhQueryCollisionRequest::bodytype");
static_assert(offsetof(::NRadEngine::SPhQueryCollisionRequest, bodymask) == 92, "offsetof NRadEngine::SPhQueryCollisionRequest::bodymask");
static_assert(offsetof(::NRadEngine::SPhQueryCollisionRequest, bodyset) == 96, "offsetof NRadEngine::SPhQueryCollisionRequest::bodyset");
static_assert(offsetof(::NRadEngine::SPhQueryCollisionRequest, bsettype) == 100, "offsetof NRadEngine::SPhQueryCollisionRequest::bsettype");
static_assert(offsetof(::NRadEngine::SPhQueryCollisionRequest, bsetmask) == 104, "offsetof NRadEngine::SPhQueryCollisionRequest::bsetmask");
static_assert(offsetof(::NRadEngine::SPhQueryCollisionRequest, opts) == 108, "offsetof NRadEngine::SPhQueryCollisionRequest::opts");
static_assert(offsetof(::NRadEngine::SPhQueryCollisionRequest, rayproc) == 112, "offsetof NRadEngine::SPhQueryCollisionRequest::rayproc");
static_assert(offsetof(::NRadEngine::SPhQueryCollisionRequest, hit) == 128, "offsetof NRadEngine::SPhQueryCollisionRequest::hit");
static_assert(offsetof(::NRadEngine::SPhQueryCollisionRequest, toc) == 132, "offsetof NRadEngine::SPhQueryCollisionRequest::toc");
static_assert(offsetof(::NRadEngine::SPhQueryCollisionRequest, poc) == 136, "offsetof NRadEngine::SPhQueryCollisionRequest::poc");
static_assert(offsetof(::NRadEngine::SPhQueryCollisionRequest, nor) == 148, "offsetof NRadEngine::SPhQueryCollisionRequest::nor");
static_assert(offsetof(::NRadEngine::SPhQueryCollisionRequest, hpt) == 160, "offsetof NRadEngine::SPhQueryCollisionRequest::hpt");
static_assert(offsetof(::NRadEngine::SPhQueryCollisionRequest, sbodyid_) == 180, "offsetof NRadEngine::SPhQueryCollisionRequest::sbodyid_");
namespace NRadEngine {
struct SPhApplyForceDataX {
public:
    ::NRadEngine::SPhApplyForceData fd;
    ::NRadEngine::CSphere foto;
    float foes;
    float frem;
    ::NRadEngine::CPhTarget exclude;
    SPhApplyForceDataX(const ::NRadEngine::SPhApplyForceData &, const ::NRadEngine::CPhTarget &);
};
}
static_assert(sizeof(::NRadEngine::SPhApplyForceDataX) == 160, "sizeof NRadEngine::SPhApplyForceDataX");
static_assert(offsetof(::NRadEngine::SPhApplyForceDataX, fd) == 0, "offsetof NRadEngine::SPhApplyForceDataX::fd");
static_assert(offsetof(::NRadEngine::SPhApplyForceDataX, foto) == 112, "offsetof NRadEngine::SPhApplyForceDataX::foto");
static_assert(offsetof(::NRadEngine::SPhApplyForceDataX, foes) == 128, "offsetof NRadEngine::SPhApplyForceDataX::foes");
static_assert(offsetof(::NRadEngine::SPhApplyForceDataX, frem) == 132, "offsetof NRadEngine::SPhApplyForceDataX::frem");
static_assert(offsetof(::NRadEngine::SPhApplyForceDataX, exclude) == 136, "offsetof NRadEngine::SPhApplyForceDataX::exclude");
namespace NRadEngine {
class CPhZone : public ::NRadEngine::CPhItem {
protected:
    static const ::NRadEngine::CSymbol64 type_;
public:
    ::NRadEngine::TTaskGroup idpgroup;
    ::NRadEngine::TTaskGroup intgroup;
    ::NRadEngine::TTaskGroup effgroup;
    ::NRadEngine::TTaskGroup hitgroup;
    ::NRadEngine::TTaskGroup othgroup;
    ::NRadEngine::TTaskGroup bodgroup;
    ::NRadEngine::CStackAllocator stackalloc;
    ::NRadEngine::CAllocator * mspace;
    ::NRadEngine::CPhPagedPool pages0;
    ::NRadEngine::CPhPagedPool pages1;
    float boundscs;
    float featcs;
    ::NRadEngine::CTransfQS trs;
    ::NRadEngine::CTransfQS goaltrs;
    ::NRadEngine::CBox goaltrsclip;
    ::NRadEngine::C34Matrix trsdelta;
    unsigned __int64 siter;
    unsigned __int64 eriter;
    unsigned __int64 seiter;
    unsigned __int64 reiter;
    unsigned __int64 oiter;
    unsigned __int64 eiter1;
    unsigned __int64 initer;
    unsigned __int64 ouiter;
    ::NRadEngine::C3Vector accels;
    ::NRadEngine::C3Vector forces;
    float maxsweptdist;
    float maxexpfactor;
    struct {
    public:
        unsigned __int64 advances : 1;
        unsigned __int64 hasadvanced : 1;
        unsigned __int64 insimulation : 1;
        unsigned __int64 locked : 1;
        unsigned __int64 bodiesawake : 1;
        unsigned __int64 fullvalidate : 1;
        unsigned __int64 emergency1evts : 1;
        unsigned __int64 nofriction : 1;
        unsigned __int64 novdamping : 1;
        unsigned __int64 norigicoll : 1;
        unsigned __int64 nomotionth : 1;
        unsigned __int64 nocoscache : 1;
        unsigned __int64 nosubstep : 1;
        unsigned __int64 noawakeifv : 1;
        unsigned __int64 nosweptbounds : 1;
        unsigned __int64 nospawners : 1;
        unsigned __int64 onlydrivers : 1;
        unsigned __int64 disablevisability : 1;
        unsigned __int64 unitmass : 1;
        unsigned __int64 softcoll : 1;
        unsigned __int64 emergency1 : 1;
        unsigned __int64 postsolver : 1;
        unsigned __int64 effesolver : 1;
        unsigned __int64 hasgoaltrs : 1;
        unsigned __int64 useposgoal : 1;
        unsigned __int64 useperfactv : 1;
        unsigned __int64 usebodymatfx : 1;
        unsigned __int64 unused : 37;
    } opts1;
    struct {
    public:
        unsigned __int64 placementvalidationscheduled : 1;
        unsigned __int64 clothrecoveryscheduled : 1;
        unsigned __int64 visshading : 1;
        unsigned __int64 viscachedrig : 1;
        unsigned __int64 visbfilter : 8;
        unsigned __int64 visbasic : 1;
        unsigned __int64 visbodymem : 1;
        unsigned __int64 viscompounds : 1;
        unsigned __int64 viscompoundsatt : 1;
        unsigned __int64 viscompoundsconn : 1;
        unsigned __int64 visdistfieldspos : 1;
        unsigned __int64 visdistfieldsneg : 1;
        unsigned __int64 visdistfieldsvec : 1;
        unsigned __int64 visdistfieldscol : 1;
        unsigned __int64 visforcefields : 1;
        unsigned __int64 visscripts : 1;
        unsigned __int64 visappliedforces : 1;
        unsigned __int64 visinactive : 1;
        unsigned __int64 visonlyawake : 1;
        unsigned __int64 visvels : 1;
        unsigned __int64 visselfcoll : 1;
        unsigned __int64 vistnorms : 1;
        unsigned __int64 vistris : 1;
        unsigned __int64 vistriedges : 1;
        unsigned __int64 visedges : 1;
        unsigned __int64 visenorms : 1;
        unsigned __int64 visindices : 1;
        unsigned __int64 visevents : 3;
        unsigned __int64 visconstraints : 1;
        unsigned __int64 visstats : 1;
        unsigned __int64 visonlystats : 1;
        unsigned __int64 visexclusive : 1;
        unsigned __int64 visbroadphase : 1;
        unsigned __int64 vismidphase : 1;
        unsigned __int64 visnarrowphase : 1;
        unsigned __int64 visfailedbodies : 1;
        unsigned __int64 visatmosphere : 1;
        unsigned __int64 viswater : 1;
        unsigned __int64 visforcevis : 1;
        unsigned __int64 visfastalloc : 1;
        unsigned __int64 vissparsegrids : 4;
        unsigned __int64 visfperf : 4;
        unsigned __int64 sphvislevel : 4;
        unsigned __int64 unused : 3;
    } opts2;
    ::NRadEngine::CPhTable<::NRadEngine::CPhBody> bodies;
    ::NRadEngine::CPhTable<::NRadEngine::CPhCompound> compounds;
    ::NRadEngine::CPhTable<::NRadEngine::CPhForceField> forcefields;
    ::NRadEngine::CPhTable<::NRadEngine::CPhScript> scripts;
    ::NRadEngine::CPhTable<::NRadEngine::CPhRegionEvent> revnts;
    ::NRadEngine::CPhTable<::NRadEngine::CPhConstraintEvent> xevnts;
    ::NRadEngine::CPhTable<::NRadEngine::CPhSkeleton> skeletons;
    ::NRadEngine::CPhTable<::NRadEngine::CPhPinConstraint> pins;
    ::NRadEngine::CPhTable<::NRadEngine::CPhDistanceConstraints> distct;
    ::NRadEngine::CPhTable<::NRadEngine::CPhShapeConstraints> shapect;
    ::NRadEngine::CPhTable<::NRadEngine::CPhPressureConstraints> pressurect;
    ::NRadEngine::CPhTable<::NRadEngine::CPhContact> conts;
    ::NRadEngine::CTable<unsigned short> hcont;
    ::NRadEngine::CPhEventDB eventdb;
    ::NRadEngine::CPhAtmosphere atmos;
    ::NRadEngine::C3Vector campos;
    ::NRadEngine::CPhPairs bodyexcl;
    ::NRadEngine::CPhPairs bodyfail;
    ::NRadEngine::CPhZoneGrids grids;
    ::NRadEngine::CSet<unsigned short,::NRadEngine::CTable> largerevnts;
    float timescale;
    unsigned int steptime;
    unsigned __int64 zoneus;
    unsigned __int64 beats;
    unsigned __int64 subbodies;
    unsigned __int64 tfixedus;
    unsigned __int64 elapsedus;
    float elapseds;
    float elapseds_;
    unsigned __int64 dynelapsedus;
    float dynelapseds;
    float dynelapseds_;
    float timeratio;
    float timeratio_;
    float nphase;
    ::NRadEngine::C3Vector translated;
    ::NRadEngine::CTable<::NRadEngine::CPhFrameRecord> fdata;
    unsigned __int64 advstepsms;
    unsigned __int64 rbatchct;
    unsigned __int64 rqueryct;
    unsigned __int64 rquerydms;
    unsigned __int64 tbatchct;
    unsigned __int64 tqueryct;
    unsigned __int64 tquerydms;
    ::NRadEngine::CPhId bstatic;
    ::NRadEngine::CPhId bstaticend;
    ::NRadEngine::CPhId bstamul;
    ::NRadEngine::CPhId bstamulend;
    ::NRadEngine::CPhId stacmpd;
    ::NRadEngine::CPhId stacmpdend;
    ::NRadEngine::CPhId dynamic;
    ::NRadEngine::CPhId dynamicend;
    ::NRadEngine::CPhId earfail;
    ::NRadEngine::CPhId earfailend;
    ::NRadEngine::CPhId spheffe;
    ::NRadEngine::CPhId spheffeend;
    ::NRadEngine::CPhId sofeffe;
    ::NRadEngine::CPhId sofeffeend;
    ::NRadEngine::CPhId hitdetc;
    ::NRadEngine::CPhId hitdetcend;
    ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> actv;
    ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> earl;
    ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> slep;
    ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> rcmp;
    ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> effs;
    ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> effr;
    ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> effc;
    ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> effh;
    ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> dsec;
    ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> atch;
    ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> extf;
    ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> ffld;
    ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> fcln;
    ::NRadEngine::CMutex mtx;
    ::NRadEngine::CMutex rcmpmtx;
    ::NRadEngine::CPhBroadPhase * broad;
    ::NRadEngine::CPhMidPhase * mid;
    ::NRadEngine::CPhNarrowPhase * narrow;
    ::NRadEngine::CPhBroadPhase * efbroad;
    ::NRadEngine::CPhMidPhase * efmid;
    ::NRadEngine::CPhNarrowPhase * efnarrow;
    unsigned __int64 gspasscount;
    ::NRadEngine::CPhPagedTable<::NRadEngine::CPhSphereCollCand> sphcands[65];
    ::NRadEngine::CPhPagedTable<::NRadEngine::SPhFieldCand> gsfields;
    ::NRadEngine::CTable<::NRadEngine::SPhApplyForceDataX> applyfs;
    ::NRadEngine::CSimpleTable<unsigned int> ccref_;
    ::NRadEngine::CSimpleTable<float> cctoc_;
    ::NRadEngine::CSimpleTable<unsigned int> ccsub_;
    ::NRadEngine::CSimpleTable<unsigned int> ccrbi_;
    unsigned int ptag_;
    unsigned int rtag_;
    unsigned int stag_;
    enum EQueryMode : int { eNoQuery = 0, eTemplateQuery = 1 };
    ::NRadEngine::CPhZone::EQueryMode querym_;
    ::NRadEngine::CTimer timer_;
    unsigned __int64 iter_;
    unsigned __int64 itercount_;
    unsigned __int64 clothrecoviters_;
    ::NRadEngine::CPhTarget xrecover_;
    ::NRadEngine::CPhPairs bodyemr1_;
    ::NRadEngine::CPhTarget plbody_;
    ::NRadEngine::CPhTarget hlbody_;
    ::NRadEngine::CPhSamplePoint plsmpl_;
    ::NRadEngine::CPhSamplePoint hlsmpl_;
    unsigned int hlmarker_;
    ::NRadEngine::C3Vector hlmarkedp_;
    ::NRadEngine::CPhTarget hlskel_;
    unsigned __int64 lasttrum_;
    ::NRadEngine::CReentrantMutex phlock;
    unsigned int presolverhitdetectionconstraints;
    ::NRadEngine::SPad<4> pad_;
protected:
    void NextBeat();
    void EnableAllocTracking();
    void DisableAllocTracking();
    void PrepareToAdvanceSimulation();
    void AdvanceScripts();
    void AdvanceForceFields();
    void AdvanceTransientFields();
    friend class CPhBody;
    void PrepareStaticMultibodies();
    void PrepareBodyTables();
    void PrepareCompoundTables();
    void PrepareFieldTables();
    void ReleaseIDTables();
    void ValidateBodyTables();
    void EvaluateForExtremeRecovery(::NRadEngine::CPhBody &, unsigned __int64 &);
    void ExtremeRecovery();
    unsigned int AddToClassifiedTable(::NRadEngine::CPhBody &, ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> &);
    unsigned int CanBeDependent(const ::NRadEngine::CPhBody &) const;
    void AddToIndependentSubset(unsigned int, unsigned int, float);
    void RemoveFromIndependentSubset(unsigned int);
    void ValidateIndependentSubset(unsigned __int64, ::NRadEngine::CPhId, unsigned int);
    void ValidateIndependentSubset();
    unsigned int ConstraintsAreUnique();
    void UpdatePerformanceActivation();
    void CollectClassifiedBodies();
    void CollectClassifiedCompounds();
    void CollectClassifiedEffectBodies();
    unsigned int InPostSolver() const;
    unsigned int InFullSolver() const;
    unsigned int InEarlyFailureSolver() const;
    unsigned int InSphereEffectSolver() const;
    unsigned int InSoftEffectSolver() const;
    unsigned int BodyInRightPhase(const ::NRadEngine::CPhBody &) const;
    unsigned int BodyInRightSolver(const ::NRadEngine::CPhBody &) const;
    void SetInFullSolver();
    void SetInEarlyFailureSolver();
    void SetInSphereEffectSolver();
    void SetInSoftEffectSolver();
    void ResetTimeRatio(float &);
    void RestoreTimeRatio(float);
    void IntegrateAndDamp(unsigned int);
    void RestrictSweptBounds(unsigned int);
    void MotionConstraints();
    void InternalConstraints(float);
    void ExternalConstraints(float);
    void FullInternalConstraints(float);
    void SkinConstraints(float);
    void UpdateRigidCOMs();
    void ProcessPartAccumulators();
    void SoftSkinCorrection();
    void MoveToTime(float, unsigned int, unsigned int);
    void CompoundConstraints(float, unsigned int);
    void InternalExternalConstraintsFU(float);
    void InternalExternalConstraintsEF(float);
    void InternalExternalConstraints(float);
    void CustomExternalConstraints(float, ::NRadEngine::SPhCustomConstraintEventRecord::EType);
    void HitDetectionBodyConstraints();
    void EffectCompoundConstraints(float);
    void EffectBodiesConstraints(float);
    void SphereEffectCollisions();
    void SphereEffectFullCollisions();
    void SphereEffectEmergencyCollisions();
    void SphereEffectContactSolver();
    void SphereEffectStep();
    void StepFields();
    void SphereEffectStepFields();
    void EffectBodiesMotionClip(const ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> *);
    void EffectBodiesMotionClip();
    void EffectBodiesForceFields();
    void PrepareCollisionSet();
    void ReleaseCollisionSet();
    unsigned int MustEval(const ::NRadEngine::SPhDeltaParms &) const;
    unsigned int MustEval(const ::NRadEngine::SPhEdgeDeltaParms &) const;
    void EvaluateCollisionSet(unsigned int, unsigned int);
#ifdef LEQ_ANDROID
    void WarpJumpsFromRest();
    void ReportBroken(const char *);
#endif
    unsigned int CollisionsInSet() const;
    unsigned int FindEarliestCollisionInSet() const;
    void GenerateIndependentSet();
    void ResolveIndependentSet();
    void WakeUpBody(::NRadEngine::CPhBody &);
    void WakeUpConnectedRefs(::NRadEngine::CPhBody &);
    void WakeUpContacts();
    void MaintainSweptHulls(const ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> *);
    void VoxelizeSweptHulls();
    void ResetDiscoverPhases();
    void ResetEarlyFailureDiscoverPhases();
    unsigned int DiscoverConstraints(unsigned int, unsigned int);
    unsigned int DiscoverEarlyFailureConstraints();
public:
    enum ECollisionMode : int { eNormal = 0, eEmergency1 = 1 };
protected:
    unsigned int CollisionIterations(unsigned __int64, ::NRadEngine::CPhZone::ECollisionMode, unsigned int, unsigned int);
    void SecondaryCollisionResolution(::NRadEngine::CPhZone::ECollisionMode, unsigned int &, unsigned int, unsigned int);
    void ExcludeWeakBodies();
    void ExcludeEarlyFailureBodies();
    void ExcludeFailedBodies(unsigned int &);
    void PlacementValidation();
    void ReportEmergency1Candidates();
    void Solver();
    void PostSolver();
    void EarlyFailureSolver();
    void SoftEffectSolver();
    void SphereEffectSolver();
    void ExternalSolverEvent();
    void FinalizeEarly();
    void FinalizeLate(unsigned int);
    void ProcessCompounds();
    void EvaluateDeferredCompounds();
    void ProcessScriptRefs(const ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> &, unsigned __int64, unsigned __int64);
    void ProcessScriptRefs(const ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> &);
    void ProcessScriptRefs();
    void ProcessAllScriptRefs();
    void ProcessBodyEventPair(::NRadEngine::CPhBody *, unsigned short);
    void ProcessGeometricEvents();
    void SendCollisionEvent(unsigned short);
    void SendSeparationEvent(unsigned short);
    void ProcessFullContacts();
    void ProcessSphereEffectContacts();
    void ProcessCollisionEvents();
    void ProcessConstraintEvent(::NRadEngine::SPhConstraintEventRecord &);
    void ProcessConstraintEvents();
    void RecordConstraintEventRecord(::NRadEngine::SPhConstraintEventRecord &);
    void GlobalSolverFields(unsigned int);
    void PrepareIntegrateAndDamp();
    void EvaluateFailedBodies();
    void BeginSkeletonsFrame();
    void EndSkeletonsFrame();
    void BeginSkeletonsEffectFrame();
    void PackedSphereEffectsSweptHulls();
    void PackedSphereEffectsQuery();
    void PackedSphereEffectsDynamics();
    void PackedSphereEffectsFields();
    void PackedSphereEffectsIndSet();
    void PackedSphereEffectsBroadPhase();
    void ProcessEvents();
    void ProcessVisibility(::NRadEngine::CPhBody &, const ::NRadEngine::C3Vector &, float);
    void ProcessVisibility(const ::NRadEngine::CTable<::NRadEngine::CPhTarget> &);
    void PrepareContactDamping(unsigned __int64, const ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> &);
    void ApplyDampingToContacts(const ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> &);
    void ApplyContactDamping();
    void AdvanceBodies();
    void AdvanceSimulation();
    void SetHasAdvanced(unsigned int);
    void SetInSimulation(unsigned int);
    void SetIsLocked(unsigned int);
    void CreateQueryBodyOfInterest(unsigned __int64, ::NRadEngine::SPhQueryCollisionRequest &, unsigned int, unsigned int, unsigned int);
    void DeleteQueryBodyOfInterest(::NRadEngine::SPhQueryCollisionRequest &);
    void DiscoverQueryConstraints(unsigned int, unsigned int, unsigned int);
    void CollisionQuery(::NRadEngine::CTableXT<::NRadEngine::SPhQueryCollisionRequest> &, unsigned int, unsigned int, unsigned int);
    void RayQuery(::NRadEngine::SPhQueryCollisionRequest &, ::NRadEngine::CPhId);
    float ForceToParticles(::NRadEngine::CPhBody &, const ::NRadEngine::SPhApplyForceData &, unsigned int);
    void ForceToStatics(::NRadEngine::CPhBody &, const ::NRadEngine::SPhApplyForceData &);
    void DiscoverFieldCollisionConstraints(unsigned int);
    void ProjectHostAttachmentConstraints(float);
    void ProjectHardInternalExternalConstraints(float);
    void CreateBoundsBody(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
public:
    void TranslateContents(const ::NRadEngine::C3Vector &);
protected:
    void Setup_(float, float);
public:
    friend class CPhSkeleton;
    friend struct SPhBodyMoveToTimeTask;
    friend struct SPhVxGlobalSolverField;
    friend struct SPhBodyAdvanceTask;
    friend struct SPhBodyBoundsTask;
    friend struct SPhBodyInternalTask;
    friend struct SPhRigidBodyCOMsTask;
    friend struct SPhDeltaParms;
    friend struct SPhEdgeDeltaParms;
    friend struct SPhEvalCollisionsTask;
    friend class CPhPinConstraint;
    friend class CPhScript;
    friend class CPhSystem;
    friend struct SPhBodyEventQuery;
    static ::NRadEngine::CSymbol64 Type_();
    CPhZone(::NRadEngine::CSymbol64 = type_);
    void Destruct_();
    void Setup(float, float, ::NRadEngine::CAllocator *);
    void SetGridsWriteLocked(unsigned int);
    ::NRadEngine::CPhZoneGrids & Grids();
    ::NRadEngine::CSet<unsigned short,::NRadEngine::CTable> & LargeRegionEvents();
    unsigned int IsReady() const;
    void Validate() const;
    unsigned int Advances() const;
    void SetAdvances(unsigned int);
    unsigned int HasAdvanced() const;
    unsigned int InSimulation() const;
    unsigned int IsLocked() const;
    unsigned __int64 ZoneClock() const;
    unsigned __int64 Beats() const;
    float TimeScale() const;
    void SetTimeScale(float);
    unsigned int PerformanceActivation() const;
    void SetPerformanceActivation(unsigned int);
    unsigned int FullPlacementValidation() const;
    void SetFullPlacementValidation(unsigned int);
    unsigned int ReportEmergency1Collisions() const;
    void SetReportEmergency1Collisions(unsigned int);
    unsigned int BodiesCannotSleep() const;
    void SetBodiesCannotSleep(unsigned int);
    unsigned int FrictionDisabled() const;
    void SetFrictionDisabled(unsigned int);
    unsigned int DampingDisabled() const;
    void SetDampingDisabled(unsigned int);
    unsigned int RigidCollisionsDisabled() const;
    void SetRigidCollisionsDisabled(unsigned int);
    unsigned int MotionThresholdDisabled() const;
    void SetMotionThresholdDisabled(unsigned int);
    unsigned int ConstraintCacheDisabled() const;
    void SetConstraintCacheDisabled(unsigned int);
    unsigned int SubstepsDisabled() const;
    void SetSubstepsDisabled(unsigned int);
    unsigned int AwakeIfVisibleDisabled() const;
    void SetAwakeIfVisibleDisabled(unsigned int);
    unsigned int RestrictSweptBoundsDisabled() const;
    void SetRestrictSweptBoundsDisabled(unsigned int);
    unsigned int SpawnersDisabled() const;
    void SetSpawnersDisabled(unsigned int);
    unsigned int NonDriversDisabled() const;
    void SetNonDriversDisabled(unsigned int);
    unsigned int VisibilityDisabled() const;
    void SetVisibilityDisabled(unsigned int);
    unsigned int ForceUnitMass() const;
    void SetForceUnitMass(unsigned int);
    unsigned int BodiesUseGoalPos() const;
    void SetBodiesUseGoalPos(unsigned int);
    unsigned int UseBodyMaterialEffects() const;
    void SetUseBodyMaterialEffects(unsigned int);
    unsigned __int64 SolverIterations() const;
    void SetSolverIterations(unsigned __int64);
    unsigned __int64 EarlyFailureIterations() const;
    void SetEarlyFailureIterations(unsigned __int64);
    unsigned __int64 SoftEffectSolverIterations() const;
    void SetSoftEffectSolverIterations(unsigned __int64);
    unsigned __int64 SphereEffectSolverIterations() const;
    void SetSphereEffectSolverIterations(unsigned __int64);
    unsigned __int64 MaxOuterIterations() const;
    void SetMaxOuterIterations(unsigned __int64);
    unsigned __int64 MaxOuterEmergency1Iterations() const;
    void SetMaxOuterEmergency1Iterations(unsigned __int64);
    unsigned __int64 MaxInnerCollisionIterations() const;
    void SetMaxInnerCollisionIterations(unsigned __int64);
    unsigned __int64 MaxOuterCollisionIterations() const;
    void SetMaxOuterCollisionIterations(unsigned __int64);
    void SetRunPreSolverHitDetectionConstraints(unsigned int);
    float BoundsCellSize() const;
    const ::NRadEngine::CTransfQS & Transf() const;
    const ::NRadEngine::CTransfQS & TransfGoal() const;
    ::NRadEngine::CTransfQ TransfQ() const;
    ::NRadEngine::CTransfQ TransfQGoal() const;
    void SetTransf(const ::NRadEngine::CTransfQS &);
    void SetTransfGoal(const ::NRadEngine::CTransfQS &);
    void SetTransfQ(const ::NRadEngine::CTransfQ &);
    void SetTransfQGoal(const ::NRadEngine::CTransfQ &);
    ::NRadEngine::CBox TransfGoalClip() const;
    void SetTransfGoalClip(const ::NRadEngine::CBox &);
    const ::NRadEngine::C3Vector & NetAcceleration() const;
    const ::NRadEngine::C3Vector & NetForce() const;
    ::NRadEngine::C3Vector CombinedNetAcceleration() const;
    ::NRadEngine::C3Vector CombinedNetAccelerationScene() const;
    void SetNetAcceleration(const ::NRadEngine::C3Vector &);
    void AddToNetAcceleration(const ::NRadEngine::C3Vector &);
    void SetNetForce(const ::NRadEngine::C3Vector &);
    void AddToNetForce(const ::NRadEngine::C3Vector &);
    const ::NRadEngine::CPhAtmosphere & Atmosphere() const;
    ::NRadEngine::CPhAtmosphere & Atmosphere();
    ::NRadEngine::C3Vector WindAt(const ::NRadEngine::C3Vector &);
    float MaxSweptDistance() const;
    void SetMaxSweptDistance(float);
    float MaxExpansionFactor() const;
    void SetMaxExpansionFactor(float);
    unsigned int EvaluateEffectBodiesCanCollide(const ::NRadEngine::CPhBody &, const ::NRadEngine::CPhBody &, unsigned short);
    unsigned int EvaluateRayCanCollide(::NRadEngine::SPhQueryCollisionRequest &, const ::NRadEngine::CPhBody &);
    unsigned int EvaluateBodiesCanCollide(const ::NRadEngine::CPhBody &, const ::NRadEngine::CPhBody &, unsigned short);
    unsigned int EvaluateCanForceField(const ::NRadEngine::SPhApplyForceData &, const ::NRadEngine::CPhBody &, unsigned int);
    ::NRadEngine::CPhId CreateBody();
    void DeleteBody(::NRadEngine::CPhId);
    unsigned __int64 LiveBodies() const;
    unsigned __int64 DeadBodies() const;
    unsigned __int64 MultibodyCount() const;
    unsigned __int64 VirtualIndex(::NRadEngine::CPhId, unsigned short) const;
    const ::NRadEngine::CPhBody & Body(::NRadEngine::CPhId) const;
    ::NRadEngine::CPhBody & Body(::NRadEngine::CPhId);
    ::NRadEngine::CPhBody * BodyIfAlive(::NRadEngine::CPhId);
    const ::NRadEngine::CPhTable<::NRadEngine::CPhBody> & Bodies() const;
    void ResetHysteresisAllBodies();
    ::NRadEngine::CPhId CreateCompound();
    void DeleteCompound(::NRadEngine::CPhId);
    unsigned __int64 LiveCompounds() const;
    unsigned __int64 DeadCompounds() const;
    const ::NRadEngine::CPhCompound & Compound(::NRadEngine::CPhId) const;
    ::NRadEngine::CPhCompound & Compound(::NRadEngine::CPhId);
    const ::NRadEngine::CPhTable<::NRadEngine::CPhCompound> & Compounds() const;
    ::NRadEngine::CPhId CreateForceField();
    void DeleteForceField(::NRadEngine::CPhId);
    unsigned __int64 LiveForceFields() const;
    unsigned __int64 DeadForceFields() const;
    const ::NRadEngine::CPhForceField & ForceField(::NRadEngine::CPhId) const;
    ::NRadEngine::CPhForceField & ForceField(::NRadEngine::CPhId);
    const ::NRadEngine::CPhTable<::NRadEngine::CPhForceField> & ForceFields() const;
    ::NRadEngine::CPhId CreateScript();
    void DeleteScript(::NRadEngine::CPhId);
    unsigned __int64 LiveScripts() const;
    unsigned __int64 DeadScripts() const;
    const ::NRadEngine::CPhScript & Script(::NRadEngine::CPhId) const;
    ::NRadEngine::CPhScript & Script(::NRadEngine::CPhId);
    const ::NRadEngine::CPhTable<::NRadEngine::CPhScript> & Scripts() const;
    ::NRadEngine::CPhId CreateRegionEvent();
    void DeleteRegionEvent(::NRadEngine::CPhId);
    void ForceRegionExitEvents();
    unsigned __int64 LiveRegionEvents() const;
    unsigned __int64 DeadRegionEvents() const;
    const ::NRadEngine::CPhRegionEvent & RegionEvent(::NRadEngine::CPhId) const;
    ::NRadEngine::CPhRegionEvent & RegionEvent(::NRadEngine::CPhId);
    const ::NRadEngine::CPhTable<::NRadEngine::CPhRegionEvent> & RegionEvents() const;
    ::NRadEngine::CPhId CreateConstraintEvent();
    void DeleteConstraintEvent(::NRadEngine::CPhId);
    unsigned __int64 LiveConstraintEvents() const;
    unsigned __int64 DeadConstraintEvents() const;
    const ::NRadEngine::CPhConstraintEvent & ConstraintEvent(::NRadEngine::CPhId) const;
    ::NRadEngine::CPhConstraintEvent & ConstraintEvent(::NRadEngine::CPhId);
    const ::NRadEngine::CPhTable<::NRadEngine::CPhConstraintEvent> & ConstraintEvents() const;
    ::NRadEngine::CPhId CreateSkeleton();
    void DeleteSkeleton(::NRadEngine::CPhId);
    unsigned __int64 LiveSkeletons() const;
    unsigned __int64 DeadSkeletons() const;
    const ::NRadEngine::CPhSkeleton & Skeleton(::NRadEngine::CPhId) const;
    ::NRadEngine::CPhSkeleton & Skeleton(::NRadEngine::CPhId);
    const ::NRadEngine::CPhTable<::NRadEngine::CPhSkeleton> & Skeletons() const;
    ::NRadEngine::CPhId CreatePinConstraint();
    void DeletePinConstraint(::NRadEngine::CPhId);
    unsigned __int64 LivePinConstraints() const;
    unsigned __int64 DeadPinConstraints() const;
    const ::NRadEngine::CPhPinConstraint & PinConstraint(::NRadEngine::CPhId) const;
    ::NRadEngine::CPhPinConstraint & PinConstraint(::NRadEngine::CPhId);
    const ::NRadEngine::CPhTable<::NRadEngine::CPhPinConstraint> & PinConstraints() const;
    ::NRadEngine::CPhId CreateDistanceConstraints();
    void DeleteDistanceConstraints(::NRadEngine::CPhId);
    unsigned __int64 LiveDistanceConstraints() const;
    unsigned __int64 DeadDistanceConstraints() const;
    const ::NRadEngine::CPhDistanceConstraints & DistanceConstraints(::NRadEngine::CPhId) const;
    ::NRadEngine::CPhDistanceConstraints & DistanceConstraints(::NRadEngine::CPhId);
    const ::NRadEngine::CPhTable<::NRadEngine::CPhDistanceConstraints> & DistanceConstraintsTable() const;
    ::NRadEngine::CPhId CreateShapeConstraints();
    void DeleteShapeConstraints(::NRadEngine::CPhId);
    unsigned __int64 LiveShapeConstraints() const;
    unsigned __int64 DeadShapeConstraints() const;
    const ::NRadEngine::CPhShapeConstraints & ShapeConstraints(::NRadEngine::CPhId) const;
    ::NRadEngine::CPhShapeConstraints & ShapeConstraints(::NRadEngine::CPhId);
    const ::NRadEngine::CPhTable<::NRadEngine::CPhShapeConstraints> & ShapeConstraintsTable() const;
    ::NRadEngine::CPhId CreatePressureConstraints();
    void DeletePressureConstraints(::NRadEngine::CPhId);
    unsigned __int64 LivePressureConstraints() const;
    unsigned __int64 DeadPressureConstraints() const;
    const ::NRadEngine::CPhPressureConstraints & PressureConstraints(::NRadEngine::CPhId) const;
    ::NRadEngine::CPhPressureConstraints & PressureConstraints(::NRadEngine::CPhId);
    const ::NRadEngine::CPhTable<::NRadEngine::CPhPressureConstraints> & PressureConstraintsTable() const;
protected:
    ::NRadEngine::CPhId CreateContact(const ::NRadEngine::CPhBody &, const ::NRadEngine::CPhBody &);
    void DeleteContact(::NRadEngine::CPhId);
public:
    void RecordContact(unsigned short, unsigned short, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float, const ::NRadEngine::CPhSamplePoint &, const ::NRadEngine::CPhSamplePoint &);
    ::NRadEngine::CAllocator * Allocator() const;
    ::NRadEngine::CStackAllocator * StackAllocator();
    unsigned __int64 LiveContacts() const;
    unsigned __int64 DeadContacts() const;
    const ::NRadEngine::CPhContact & Contact(::NRadEngine::CPhId) const;
    ::NRadEngine::CPhContact & Contact(::NRadEngine::CPhId);
    const ::NRadEngine::CPhTable<::NRadEngine::CPhContact> & ContactsTable() const;
    unsigned int HasExclusionRecord(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &) const;
    unsigned int HasRecoverableExclusionRecord(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &) const;
    void AddExclusionRecord(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &);
    void AddUniqueExclusionRecord(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &);
    void AddRecoverableExclusionRecord(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &, float, unsigned short);
    void AddUniqueRecoverableExclusionRecord(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &, float, unsigned short);
    void RemoveExclusionRecord(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &);
    enum EBounds : int { eBottomBound = 1, eTopBound = 2, eLeftBound = 4, eRightBound = 8, eBackBound = 16, eFrontBound = 32, eAllBounds = 255 };
    void CreateBoundsBodies(const ::NRadEngine::CBox &, ::NRadEngine::CPhZone::EBounds);
    void FireGeometricEvents(::NRadEngine::CPhBody &);
    void QueryCollisionsParticle(::NRadEngine::CTableXT<::NRadEngine::SPhQueryCollisionRequest> &);
    void QueryCollisionsTemplate(::NRadEngine::CTableXT<::NRadEngine::SPhQueryCollisionRequest> &, unsigned int, unsigned int, unsigned int);
    void QueryCollisionParticle(::NRadEngine::SPhQueryCollisionRequest &);
    void QueryCollisionParticle(::NRadEngine::SPhQueryCollisionRequest &, ::NRadEngine::CPhId);
    void QueryCollisionTemplate(::NRadEngine::SPhQueryCollisionRequest &, unsigned int, unsigned int, unsigned int);
    ::NRadEngine::CPhRegionEvent * RaycastRegionEvents(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float &, ::NRadEngine::CCallback<::NRadEngine::CPhRegionEvent &,unsigned int> *);
    enum EQueryGrids : int { eQueryStatic = 1, eQueryDynamic = 2, eQuerySleeping = 4, eQueryEffect = 8, eQueryStaDyn = 3, eQueryStaSle = 5, eQueryStaEff = 9, eQueryDynSle = 6, eQueryDynEff = 10, eQuerySleEff = 12, eQueryStaDynSle = 7, eQueryStaDynEff = 11, eQueryStaSleEff = 13, eQueryDynSleEff = 14, eQueryAll = 15 };
    void ApplyForceToBody(const ::NRadEngine::SPhApplyForceData &, ::NRadEngine::CPhBody &);
    void ApplyForce_(::NRadEngine::SPhApplyForceData &);
    void ApplyForce(const ::NRadEngine::SPhApplyForceData &, const ::NRadEngine::CPhTarget &);
    void BeginTranslateContents(const ::NRadEngine::C3Vector &);
    void EndTranslateContents();
    const ::NRadEngine::C3Vector & ContentsTranslation() const;
    void SetContentsTranslation(const ::NRadEngine::C3Vector &);
    unsigned int PTag() const;
    void NextPTag();
    void SetPTagReset();
    unsigned int RTag_() const;
    void NextRTag();
    unsigned int STag_() const;
    void NextSTag();
    const ::NRadEngine::CTable<::NRadEngine::CPhFrameRecord> & FrameRecords() const;
    ::NRadEngine::CTable<::NRadEngine::CPhFrameRecord> & FrameRecords();
    void ResetFastAllocatorPeaks();
    unsigned __int64 FixedTimeStep() const;
    void SetFixedTimeStep(unsigned __int64);
    unsigned __int64 LastAdvanceGapMS() const;
    unsigned __int64 OutOfStepRayQueries() const;
    unsigned __int64 OutOfStepRayBatches() const;
    unsigned __int64 OutOfStepRayQueriesdMS() const;
    unsigned __int64 OutOfStepTemplateQueries() const;
    unsigned __int64 OutOfStepTemplateBatches() const;
    unsigned __int64 OutOfStepTemplateQueriesdMS() const;
    float LastElapsedS() const;
    float LastElapsedSInv() const;
    float LastDynElapsedS() const;
    float LastDynElapsedSInv() const;
    float TimeRatio() const;
    float TimeRatioInv() const;
    float SubstepCurrentElapseds() const;
    float SubstepCurrentElapsedsInv() const;
    float SubstepTimeRatio() const;
    float SubstepTimeRatioInv() const;
    unsigned __int64 Iter() const;
    unsigned __int64 IterCount() const;
    float InvIterCount() const;
    float NormalizedPhase() const;
    ::NRadEngine::CMutex & GenericMutex();
    const ::NRadEngine::CPhTarget & PrelightedBody() const;
    void SetPrelightedBody(const ::NRadEngine::CPhTarget &);
    const ::NRadEngine::CPhSamplePoint & PrelightedBodySample() const;
    void SetPrelightedBodySample(const ::NRadEngine::CPhSamplePoint &);
    const ::NRadEngine::CPhTarget & HighlightedBody() const;
    void SetHighlightedBody(const ::NRadEngine::CPhTarget &);
    const ::NRadEngine::CPhSamplePoint & HighlightedBodySample() const;
    void SetHighlightedBodySample(const ::NRadEngine::CPhSamplePoint &);
    unsigned int UseHLMarker() const;
    void SetUseHLMarker(unsigned int);
    const ::NRadEngine::C3Vector & HLMarker() const;
    void SetHLMarker(const ::NRadEngine::C3Vector &);
    const ::NRadEngine::CPhTarget & HighlightedSkeleton() const;
    void SetHighlightedSkeleton(const ::NRadEngine::CPhTarget &);
    void ScheduleValidation();
    void ScheduleClothRecovery(unsigned int);
    unsigned int VisShading() const;
    void SetVisShading(unsigned int);
    unsigned int VisCachedRigid() const;
    void SetVisCachedRigid(unsigned int);
    unsigned int VisBasic() const;
    void SetVisBasic(unsigned int);
    unsigned int VisBodyMem() const;
    void SetVisBodyMem(unsigned int);
    unsigned __int64 VisFilter() const;
    void SetVisFilter(unsigned __int64);
    unsigned int VisCompounds() const;
    void SetVisCompounds(unsigned int);
    unsigned int VisCompoundsAttachments() const;
    void SetVisCompoundsAttachments(unsigned int);
    unsigned int VisCompoundsConnections() const;
    void SetVisCompoundsConnections(unsigned int);
    unsigned int VisDistanceFieldsPos() const;
    void SetVisDistanceFieldsPos(unsigned int);
    unsigned int VisDistanceFieldsNeg() const;
    void SetVisDistanceFieldsNeg(unsigned int);
    unsigned int VisDistanceFieldsVectors() const;
    void SetVisDistanceFieldsVectors(unsigned int);
    unsigned int VisDistanceFieldCollisions() const;
    void SetVisDistanceFieldCollisions(unsigned int);
    unsigned int VisForceFields() const;
    void SetVisForceFields(unsigned int);
    unsigned int VisScripts() const;
    void SetVisScripts(unsigned int);
    unsigned int VisAppliedForces() const;
    void SetVisAppliedForces(unsigned int);
    unsigned int VisOnlyAwake() const;
    void SetVisOnlyAwake(unsigned int);
    unsigned int VisInactive() const;
    void SetVisInactive(unsigned int);
    unsigned int VisVelocities() const;
    void SetVisVelocities(unsigned int);
    unsigned int VisSelfCollision() const;
    void SetVisSelfCollision(unsigned int);
    unsigned int VisEdges() const;
    void SetVisEdges(unsigned int);
    unsigned int VisTriangles() const;
    void SetVisTriangles(unsigned int);
    unsigned int VisTriangleEdges() const;
    void SetVisTriangleEdges(unsigned int);
    unsigned int VisTriangleNormals() const;
    void SetVisTriangleNormals(unsigned int);
    unsigned int VisEdgeNormals() const;
    void SetVisEdgeNormals(unsigned int);
    unsigned int VisIndices() const;
    void SetVisIndices(unsigned int);
    unsigned __int64 VisEvents() const;
    void SetVisEvents(unsigned __int64);
    unsigned int VisConstraints() const;
    void SetVisConstraints(unsigned int);
    unsigned int VisStats() const;
    void SetVisStats(unsigned int);
    unsigned int VisOnlyStats() const;
    void SetVisOnlyStats(unsigned int);
    unsigned int VisExclusive() const;
    void SetVisExclusive(unsigned int);
    unsigned int VisBroadPhase() const;
    void SetVisBroadPhase(unsigned int);
    unsigned int VisMidPhase() const;
    void SetVisMidPhase(unsigned int);
    unsigned int VisNarrowPhase() const;
    void SetVisNarrowPhase(unsigned int);
    unsigned int VisFailedBodies() const;
    void SetVisFailedBodies(unsigned int);
    unsigned int VisAtmosphere() const;
    void SetVisAtmosphere(unsigned int);
    unsigned int VisWater() const;
    void SetVisWater(unsigned int);
    unsigned int VisForceVis() const;
    void SetVisForceVis(unsigned int);
    unsigned int VisFastAllocator() const;
    void SetVisFastAllocator(unsigned int);
    unsigned __int64 VisSparseGrids() const;
    const char * VisSparseGridsName(unsigned __int64) const;
    void SetVisSparseGrids(unsigned __int64);
    unsigned __int64 VisFPerf() const;
    const char * VisFPerfName(unsigned __int64) const;
    void SetVisFPerf(unsigned __int64);
    unsigned __int64 SphereVisLevel() const;
    void SetSphereVisLevel(unsigned __int64);
    void MTLock();
    void MTUnlock();
    void MemoryUsage(::NRadEngine::SPhZoneMemoryUsage &);
protected:
    template <class T0> void TranslateContents(const T0 &, unsigned __int64, const ::NRadEngine::C3Vector &);
public:
    template <class T0> void TriangleQuery(const ::NRadEngine::CKDop<3> &, T0 &, ::NRadEngine::CPhZone::EQueryGrids, ::NRadEngine::CFlagsT<unsigned int,1>, ::NRadEngine::CFlagsT<unsigned int,1>);
    template <class T0> void BodyQuery(const ::NRadEngine::CKDop<3> &, T0 &, ::NRadEngine::CPhZone::EQueryGrids, ::NRadEngine::CFlagsT<unsigned int,1>, ::NRadEngine::CFlagsT<unsigned int,1>);
};
}
static_assert(sizeof(::NRadEngine::CPhZone) == 7216, "sizeof NRadEngine::CPhZone");
static_assert(offsetof(::NRadEngine::CPhZone, idpgroup) == 56, "offsetof NRadEngine::CPhZone::idpgroup");
static_assert(offsetof(::NRadEngine::CPhZone, intgroup) == 64, "offsetof NRadEngine::CPhZone::intgroup");
static_assert(offsetof(::NRadEngine::CPhZone, effgroup) == 72, "offsetof NRadEngine::CPhZone::effgroup");
static_assert(offsetof(::NRadEngine::CPhZone, hitgroup) == 80, "offsetof NRadEngine::CPhZone::hitgroup");
static_assert(offsetof(::NRadEngine::CPhZone, othgroup) == 88, "offsetof NRadEngine::CPhZone::othgroup");
static_assert(offsetof(::NRadEngine::CPhZone, bodgroup) == 96, "offsetof NRadEngine::CPhZone::bodgroup");
static_assert(offsetof(::NRadEngine::CPhZone, stackalloc) == 104, "offsetof NRadEngine::CPhZone::stackalloc");
static_assert(offsetof(::NRadEngine::CPhZone, mspace) == 184, "offsetof NRadEngine::CPhZone::mspace");
static_assert(offsetof(::NRadEngine::CPhZone, pages0) == 192, "offsetof NRadEngine::CPhZone::pages0");
static_assert(offsetof(::NRadEngine::CPhZone, pages1) == 248, "offsetof NRadEngine::CPhZone::pages1");
static_assert(offsetof(::NRadEngine::CPhZone, boundscs) == 304, "offsetof NRadEngine::CPhZone::boundscs");
static_assert(offsetof(::NRadEngine::CPhZone, featcs) == 308, "offsetof NRadEngine::CPhZone::featcs");
static_assert(offsetof(::NRadEngine::CPhZone, trs) == 312, "offsetof NRadEngine::CPhZone::trs");
static_assert(offsetof(::NRadEngine::CPhZone, goaltrs) == 360, "offsetof NRadEngine::CPhZone::goaltrs");
static_assert(offsetof(::NRadEngine::CPhZone, goaltrsclip) == 408, "offsetof NRadEngine::CPhZone::goaltrsclip");
static_assert(offsetof(::NRadEngine::CPhZone, trsdelta) == 432, "offsetof NRadEngine::CPhZone::trsdelta");
static_assert(offsetof(::NRadEngine::CPhZone, siter) == 480, "offsetof NRadEngine::CPhZone::siter");
static_assert(offsetof(::NRadEngine::CPhZone, eriter) == 488, "offsetof NRadEngine::CPhZone::eriter");
static_assert(offsetof(::NRadEngine::CPhZone, seiter) == 496, "offsetof NRadEngine::CPhZone::seiter");
static_assert(offsetof(::NRadEngine::CPhZone, reiter) == 504, "offsetof NRadEngine::CPhZone::reiter");
static_assert(offsetof(::NRadEngine::CPhZone, oiter) == 512, "offsetof NRadEngine::CPhZone::oiter");
static_assert(offsetof(::NRadEngine::CPhZone, eiter1) == 520, "offsetof NRadEngine::CPhZone::eiter1");
static_assert(offsetof(::NRadEngine::CPhZone, initer) == 528, "offsetof NRadEngine::CPhZone::initer");
static_assert(offsetof(::NRadEngine::CPhZone, ouiter) == 536, "offsetof NRadEngine::CPhZone::ouiter");
static_assert(offsetof(::NRadEngine::CPhZone, accels) == 544, "offsetof NRadEngine::CPhZone::accels");
static_assert(offsetof(::NRadEngine::CPhZone, forces) == 556, "offsetof NRadEngine::CPhZone::forces");
static_assert(offsetof(::NRadEngine::CPhZone, maxsweptdist) == 568, "offsetof NRadEngine::CPhZone::maxsweptdist");
static_assert(offsetof(::NRadEngine::CPhZone, maxexpfactor) == 572, "offsetof NRadEngine::CPhZone::maxexpfactor");
static_assert(offsetof(::NRadEngine::CPhZone, opts1) == 576, "offsetof NRadEngine::CPhZone::opts1");
static_assert(offsetof(::NRadEngine::CPhZone, opts2) == 584, "offsetof NRadEngine::CPhZone::opts2");
static_assert(offsetof(::NRadEngine::CPhZone, bodies) == 592, "offsetof NRadEngine::CPhZone::bodies");
static_assert(offsetof(::NRadEngine::CPhZone, compounds) == 656, "offsetof NRadEngine::CPhZone::compounds");
static_assert(offsetof(::NRadEngine::CPhZone, forcefields) == 720, "offsetof NRadEngine::CPhZone::forcefields");
static_assert(offsetof(::NRadEngine::CPhZone, scripts) == 784, "offsetof NRadEngine::CPhZone::scripts");
static_assert(offsetof(::NRadEngine::CPhZone, revnts) == 848, "offsetof NRadEngine::CPhZone::revnts");
static_assert(offsetof(::NRadEngine::CPhZone, xevnts) == 912, "offsetof NRadEngine::CPhZone::xevnts");
static_assert(offsetof(::NRadEngine::CPhZone, skeletons) == 976, "offsetof NRadEngine::CPhZone::skeletons");
static_assert(offsetof(::NRadEngine::CPhZone, pins) == 1040, "offsetof NRadEngine::CPhZone::pins");
static_assert(offsetof(::NRadEngine::CPhZone, distct) == 1104, "offsetof NRadEngine::CPhZone::distct");
static_assert(offsetof(::NRadEngine::CPhZone, shapect) == 1168, "offsetof NRadEngine::CPhZone::shapect");
static_assert(offsetof(::NRadEngine::CPhZone, pressurect) == 1232, "offsetof NRadEngine::CPhZone::pressurect");
static_assert(offsetof(::NRadEngine::CPhZone, conts) == 1296, "offsetof NRadEngine::CPhZone::conts");
static_assert(offsetof(::NRadEngine::CPhZone, hcont) == 1360, "offsetof NRadEngine::CPhZone::hcont");
static_assert(offsetof(::NRadEngine::CPhZone, eventdb) == 1416, "offsetof NRadEngine::CPhZone::eventdb");
static_assert(offsetof(::NRadEngine::CPhZone, atmos) == 1832, "offsetof NRadEngine::CPhZone::atmos");
static_assert(offsetof(::NRadEngine::CPhZone, campos) == 2348, "offsetof NRadEngine::CPhZone::campos");
static_assert(offsetof(::NRadEngine::CPhZone, bodyexcl) == 2360, "offsetof NRadEngine::CPhZone::bodyexcl");
static_assert(offsetof(::NRadEngine::CPhZone, bodyfail) == 2488, "offsetof NRadEngine::CPhZone::bodyfail");
static_assert(offsetof(::NRadEngine::CPhZone, grids) == 2616, "offsetof NRadEngine::CPhZone::grids");
static_assert(offsetof(::NRadEngine::CPhZone, largerevnts) == 2664, "offsetof NRadEngine::CPhZone::largerevnts");
static_assert(offsetof(::NRadEngine::CPhZone, timescale) == 2720, "offsetof NRadEngine::CPhZone::timescale");
static_assert(offsetof(::NRadEngine::CPhZone, steptime) == 2724, "offsetof NRadEngine::CPhZone::steptime");
static_assert(offsetof(::NRadEngine::CPhZone, zoneus) == 2728, "offsetof NRadEngine::CPhZone::zoneus");
static_assert(offsetof(::NRadEngine::CPhZone, beats) == 2736, "offsetof NRadEngine::CPhZone::beats");
static_assert(offsetof(::NRadEngine::CPhZone, subbodies) == 2744, "offsetof NRadEngine::CPhZone::subbodies");
static_assert(offsetof(::NRadEngine::CPhZone, tfixedus) == 2752, "offsetof NRadEngine::CPhZone::tfixedus");
static_assert(offsetof(::NRadEngine::CPhZone, elapsedus) == 2760, "offsetof NRadEngine::CPhZone::elapsedus");
static_assert(offsetof(::NRadEngine::CPhZone, elapseds) == 2768, "offsetof NRadEngine::CPhZone::elapseds");
static_assert(offsetof(::NRadEngine::CPhZone, elapseds_) == 2772, "offsetof NRadEngine::CPhZone::elapseds_");
static_assert(offsetof(::NRadEngine::CPhZone, dynelapsedus) == 2776, "offsetof NRadEngine::CPhZone::dynelapsedus");
static_assert(offsetof(::NRadEngine::CPhZone, dynelapseds) == 2784, "offsetof NRadEngine::CPhZone::dynelapseds");
static_assert(offsetof(::NRadEngine::CPhZone, dynelapseds_) == 2788, "offsetof NRadEngine::CPhZone::dynelapseds_");
static_assert(offsetof(::NRadEngine::CPhZone, timeratio) == 2792, "offsetof NRadEngine::CPhZone::timeratio");
static_assert(offsetof(::NRadEngine::CPhZone, timeratio_) == 2796, "offsetof NRadEngine::CPhZone::timeratio_");
static_assert(offsetof(::NRadEngine::CPhZone, nphase) == 2800, "offsetof NRadEngine::CPhZone::nphase");
static_assert(offsetof(::NRadEngine::CPhZone, translated) == 2804, "offsetof NRadEngine::CPhZone::translated");
static_assert(offsetof(::NRadEngine::CPhZone, fdata) == 2816, "offsetof NRadEngine::CPhZone::fdata");
static_assert(offsetof(::NRadEngine::CPhZone, advstepsms) == 2872, "offsetof NRadEngine::CPhZone::advstepsms");
static_assert(offsetof(::NRadEngine::CPhZone, rbatchct) == 2880, "offsetof NRadEngine::CPhZone::rbatchct");
static_assert(offsetof(::NRadEngine::CPhZone, rqueryct) == 2888, "offsetof NRadEngine::CPhZone::rqueryct");
static_assert(offsetof(::NRadEngine::CPhZone, rquerydms) == 2896, "offsetof NRadEngine::CPhZone::rquerydms");
static_assert(offsetof(::NRadEngine::CPhZone, tbatchct) == 2904, "offsetof NRadEngine::CPhZone::tbatchct");
static_assert(offsetof(::NRadEngine::CPhZone, tqueryct) == 2912, "offsetof NRadEngine::CPhZone::tqueryct");
static_assert(offsetof(::NRadEngine::CPhZone, tquerydms) == 2920, "offsetof NRadEngine::CPhZone::tquerydms");
static_assert(offsetof(::NRadEngine::CPhZone, bstatic) == 2928, "offsetof NRadEngine::CPhZone::bstatic");
static_assert(offsetof(::NRadEngine::CPhZone, bstaticend) == 2932, "offsetof NRadEngine::CPhZone::bstaticend");
static_assert(offsetof(::NRadEngine::CPhZone, bstamul) == 2936, "offsetof NRadEngine::CPhZone::bstamul");
static_assert(offsetof(::NRadEngine::CPhZone, bstamulend) == 2940, "offsetof NRadEngine::CPhZone::bstamulend");
static_assert(offsetof(::NRadEngine::CPhZone, stacmpd) == 2944, "offsetof NRadEngine::CPhZone::stacmpd");
static_assert(offsetof(::NRadEngine::CPhZone, stacmpdend) == 2948, "offsetof NRadEngine::CPhZone::stacmpdend");
static_assert(offsetof(::NRadEngine::CPhZone, dynamic) == 2952, "offsetof NRadEngine::CPhZone::dynamic");
static_assert(offsetof(::NRadEngine::CPhZone, dynamicend) == 2956, "offsetof NRadEngine::CPhZone::dynamicend");
static_assert(offsetof(::NRadEngine::CPhZone, earfail) == 2960, "offsetof NRadEngine::CPhZone::earfail");
static_assert(offsetof(::NRadEngine::CPhZone, earfailend) == 2964, "offsetof NRadEngine::CPhZone::earfailend");
static_assert(offsetof(::NRadEngine::CPhZone, spheffe) == 2968, "offsetof NRadEngine::CPhZone::spheffe");
static_assert(offsetof(::NRadEngine::CPhZone, spheffeend) == 2972, "offsetof NRadEngine::CPhZone::spheffeend");
static_assert(offsetof(::NRadEngine::CPhZone, sofeffe) == 2976, "offsetof NRadEngine::CPhZone::sofeffe");
static_assert(offsetof(::NRadEngine::CPhZone, sofeffeend) == 2980, "offsetof NRadEngine::CPhZone::sofeffeend");
static_assert(offsetof(::NRadEngine::CPhZone, hitdetc) == 2984, "offsetof NRadEngine::CPhZone::hitdetc");
static_assert(offsetof(::NRadEngine::CPhZone, hitdetcend) == 2988, "offsetof NRadEngine::CPhZone::hitdetcend");
static_assert(offsetof(::NRadEngine::CPhZone, actv) == 2992, "offsetof NRadEngine::CPhZone::actv");
static_assert(offsetof(::NRadEngine::CPhZone, earl) == 3024, "offsetof NRadEngine::CPhZone::earl");
static_assert(offsetof(::NRadEngine::CPhZone, slep) == 3056, "offsetof NRadEngine::CPhZone::slep");
static_assert(offsetof(::NRadEngine::CPhZone, rcmp) == 3088, "offsetof NRadEngine::CPhZone::rcmp");
static_assert(offsetof(::NRadEngine::CPhZone, effs) == 3120, "offsetof NRadEngine::CPhZone::effs");
static_assert(offsetof(::NRadEngine::CPhZone, effr) == 3152, "offsetof NRadEngine::CPhZone::effr");
static_assert(offsetof(::NRadEngine::CPhZone, effc) == 3184, "offsetof NRadEngine::CPhZone::effc");
static_assert(offsetof(::NRadEngine::CPhZone, effh) == 3216, "offsetof NRadEngine::CPhZone::effh");
static_assert(offsetof(::NRadEngine::CPhZone, dsec) == 3248, "offsetof NRadEngine::CPhZone::dsec");
static_assert(offsetof(::NRadEngine::CPhZone, atch) == 3280, "offsetof NRadEngine::CPhZone::atch");
static_assert(offsetof(::NRadEngine::CPhZone, extf) == 3312, "offsetof NRadEngine::CPhZone::extf");
static_assert(offsetof(::NRadEngine::CPhZone, ffld) == 3344, "offsetof NRadEngine::CPhZone::ffld");
static_assert(offsetof(::NRadEngine::CPhZone, fcln) == 3376, "offsetof NRadEngine::CPhZone::fcln");
static_assert(offsetof(::NRadEngine::CPhZone, mtx) == 3408, "offsetof NRadEngine::CPhZone::mtx");
static_assert(offsetof(::NRadEngine::CPhZone, rcmpmtx) == 3416, "offsetof NRadEngine::CPhZone::rcmpmtx");
static_assert(offsetof(::NRadEngine::CPhZone, broad) == 3424, "offsetof NRadEngine::CPhZone::broad");
static_assert(offsetof(::NRadEngine::CPhZone, mid) == 3432, "offsetof NRadEngine::CPhZone::mid");
static_assert(offsetof(::NRadEngine::CPhZone, narrow) == 3440, "offsetof NRadEngine::CPhZone::narrow");
static_assert(offsetof(::NRadEngine::CPhZone, efbroad) == 3448, "offsetof NRadEngine::CPhZone::efbroad");
static_assert(offsetof(::NRadEngine::CPhZone, efmid) == 3456, "offsetof NRadEngine::CPhZone::efmid");
static_assert(offsetof(::NRadEngine::CPhZone, efnarrow) == 3464, "offsetof NRadEngine::CPhZone::efnarrow");
static_assert(offsetof(::NRadEngine::CPhZone, gspasscount) == 3472, "offsetof NRadEngine::CPhZone::gspasscount");
static_assert(offsetof(::NRadEngine::CPhZone, sphcands) == 3480, "offsetof NRadEngine::CPhZone::sphcands");
static_assert(offsetof(::NRadEngine::CPhZone, gsfields) == 6600, "offsetof NRadEngine::CPhZone::gsfields");
static_assert(offsetof(::NRadEngine::CPhZone, applyfs) == 6648, "offsetof NRadEngine::CPhZone::applyfs");
static_assert(offsetof(::NRadEngine::CPhZone, ccref_) == 6704, "offsetof NRadEngine::CPhZone::ccref_");
static_assert(offsetof(::NRadEngine::CPhZone, cctoc_) == 6736, "offsetof NRadEngine::CPhZone::cctoc_");
static_assert(offsetof(::NRadEngine::CPhZone, ccsub_) == 6768, "offsetof NRadEngine::CPhZone::ccsub_");
static_assert(offsetof(::NRadEngine::CPhZone, ccrbi_) == 6800, "offsetof NRadEngine::CPhZone::ccrbi_");
static_assert(offsetof(::NRadEngine::CPhZone, ptag_) == 6832, "offsetof NRadEngine::CPhZone::ptag_");
static_assert(offsetof(::NRadEngine::CPhZone, rtag_) == 6836, "offsetof NRadEngine::CPhZone::rtag_");
static_assert(offsetof(::NRadEngine::CPhZone, stag_) == 6840, "offsetof NRadEngine::CPhZone::stag_");
static_assert(offsetof(::NRadEngine::CPhZone, querym_) == 6844, "offsetof NRadEngine::CPhZone::querym_");
static_assert(offsetof(::NRadEngine::CPhZone, timer_) == 6848, "offsetof NRadEngine::CPhZone::timer_");
static_assert(offsetof(::NRadEngine::CPhZone, iter_) == 6880, "offsetof NRadEngine::CPhZone::iter_");
static_assert(offsetof(::NRadEngine::CPhZone, itercount_) == 6888, "offsetof NRadEngine::CPhZone::itercount_");
static_assert(offsetof(::NRadEngine::CPhZone, clothrecoviters_) == 6896, "offsetof NRadEngine::CPhZone::clothrecoviters_");
static_assert(offsetof(::NRadEngine::CPhZone, xrecover_) == 6904, "offsetof NRadEngine::CPhZone::xrecover_");
static_assert(offsetof(::NRadEngine::CPhZone, bodyemr1_) == 6928, "offsetof NRadEngine::CPhZone::bodyemr1_");
static_assert(offsetof(::NRadEngine::CPhZone, plbody_) == 7056, "offsetof NRadEngine::CPhZone::plbody_");
static_assert(offsetof(::NRadEngine::CPhZone, hlbody_) == 7080, "offsetof NRadEngine::CPhZone::hlbody_");
static_assert(offsetof(::NRadEngine::CPhZone, plsmpl_) == 7104, "offsetof NRadEngine::CPhZone::plsmpl_");
static_assert(offsetof(::NRadEngine::CPhZone, hlsmpl_) == 7124, "offsetof NRadEngine::CPhZone::hlsmpl_");
static_assert(offsetof(::NRadEngine::CPhZone, hlmarker_) == 7144, "offsetof NRadEngine::CPhZone::hlmarker_");
static_assert(offsetof(::NRadEngine::CPhZone, hlmarkedp_) == 7148, "offsetof NRadEngine::CPhZone::hlmarkedp_");
static_assert(offsetof(::NRadEngine::CPhZone, hlskel_) == 7160, "offsetof NRadEngine::CPhZone::hlskel_");
static_assert(offsetof(::NRadEngine::CPhZone, lasttrum_) == 7184, "offsetof NRadEngine::CPhZone::lasttrum_");
static_assert(offsetof(::NRadEngine::CPhZone, phlock) == 7192, "offsetof NRadEngine::CPhZone::phlock");
static_assert(offsetof(::NRadEngine::CPhZone, presolverhitdetectionconstraints) == 7208, "offsetof NRadEngine::CPhZone::presolverhitdetectionconstraints");
static_assert(offsetof(::NRadEngine::CPhZone, pad_) == 7212, "offsetof NRadEngine::CPhZone::pad_");
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
namespace NRadEngine {
inline SPhQueryCollisionRequest::SPhQueryCollisionRequest(const C3Vector &from, const C3Vector &to)
    : from(from), to(to), btmpl(0xffffffff), btmplto(CMemParmsT<unsigned __int64>(0, 0x40)), bodytype(0), bodymask(0), bodyset(0), bsettype(0), bsetmask(0),
      rayproc(0), hit(0xffffffff), toc(HUGE_VALF), poc(0.0f), nor(0.0f), hpt(0xffffffff, CPhSamplePoint::eInvalid, 0.0f, 0.0f, 0.0f), sbodyid_(0xffffffff) {
    opts.useproxy = 1;
    opts.statcomp = 1;
    opts.statics = 1;
    opts.dynamics = 1;
    opts.effects = 0;
}
}
namespace NRadEngine {

inline unsigned int CPhZone::InSimulation() const { return opts1.insimulation; }
inline unsigned int CPhZone::IsLocked() const { return opts1.locked; }
inline const CPhTable<CPhBody> &CPhZone::Bodies() const { return bodies; }
inline const CPhTable<CPhCompound> &CPhZone::Compounds() const { return compounds; }
inline const CPhTable<CPhForceField> &CPhZone::ForceFields() const { return forcefields; }
inline const CPhTable<CPhScript> &CPhZone::Scripts() const { return scripts; }
inline const CPhTable<CPhRegionEvent> &CPhZone::RegionEvents() const { return revnts; }
inline const CPhTable<CPhConstraintEvent> &CPhZone::ConstraintEvents() const { return xevnts; }
inline const CPhTable<CPhSkeleton> &CPhZone::Skeletons() const { return skeletons; }
inline const CPhTable<CPhPinConstraint> &CPhZone::PinConstraints() const { return pins; }
inline const CPhTable<CPhContact> &CPhZone::ContactsTable() const { return conts; }
inline const CPhTable<CPhDistanceConstraints> &CPhZone::DistanceConstraintsTable() const { return distct; }
inline const CPhTable<CPhShapeConstraints> &CPhZone::ShapeConstraintsTable() const { return shapect; }
inline const CPhTable<CPhPressureConstraints> &CPhZone::PressureConstraintsTable() const { return pressurect; }
inline CSymbol64 CPhZone::Type_() { return type_; }
inline CPhBody *CPhZone::BodyIfAlive(CPhId id) {
    if (bodies[id].Alive())
        return &bodies[id];
    return 0;
}
inline const CPhBody &CPhZone::Body(CPhId id) const { RAD_ASSERT(bodies[id].Alive()); return bodies[id]; }
inline CPhCompound &CPhZone::Compound(CPhId id) { RAD_ASSERT(compounds[id].Alive()); return compounds[id]; }
inline CPhBody &CPhZone::Body(CPhId id) { RAD_ASSERT(bodies[id].Alive()); return bodies[id]; }
inline CPhPressureConstraints &CPhZone::PressureConstraints(CPhId id) { RAD_ASSERT(pressurect[id].Alive()); return pressurect[id]; }
inline CStackAllocator *CPhZone::StackAllocator() { return &stackalloc; }
inline CPhZoneGrids &CPhZone::Grids() { return grids; }
inline unsigned int CPhZone::SubstepsDisabled() const { return opts1.nosubstep; }
inline unsigned int CPhZone::SpawnersDisabled() const { return opts1.nospawners; }
inline float CPhZone::TimeRatioInv() const { return timeratio_; }
inline float CPhZone::SubstepTimeRatioInv() const {
    return opts1.nosubstep ? timeratio_ : timeratio_ * itercount_ / (iter_ + 1);
}
inline float CPhZone::SubstepTimeRatio() const {
    return opts1.nosubstep ? timeratio : timeratio * (iter_ + 1) / itercount_;
}

}
namespace NRadEngine {
inline unsigned int CPhZone::BodiesCannotSleep() const { return opts1.bodiesawake; }
inline unsigned __int64 CPhZone::LiveBodies() const { return bodies.livec; }
inline unsigned __int64 CPhZone::MultibodyCount() const { return bodies.Used() + subbodies; }
inline unsigned int CPhZone::PerformanceActivation() const { return opts1.useperfactv; }
}
namespace NRadEngine {
inline unsigned int CPhZone::InPostSolver() const { return opts1.postsolver; }
inline unsigned int CPhZone::BodyInRightPhase(const CPhBody &body) const {
    return (body.EarlyFailure() || body.SoftEffect() || body.HitDetectionBody()) == (opts1.postsolver != 0);
}
inline unsigned int CPhZone::BodyInRightSolver(const CPhBody &body) const {
    return body.EffectBody() == (unsigned int)(opts1.effesolver != 0) && BodyInRightPhase(body);
}
inline unsigned int CPhZone::MustEval(const SPhDeltaParms &p) const {
    RAD_ASSERT(ptag_ > 0);
    const unsigned __int64 last = ptag_ - 1;
    return (ptag_ & 0x80000000) || (p.ptx && p.ptx->ptag >= last) || (p.t0x && p.t0x->ptag >= last) || (p.t1x && p.t1x->ptag >= last) ||
           (p.t2x && p.t2x->ptag >= last);
}
inline unsigned int CPhZone::MustEval(const SPhEdgeDeltaParms &e) const {
    RAD_ASSERT(ptag_ > 0);
    const unsigned __int64 last = ptag_ - 1;
    return (ptag_ & 0x80000000) || (e.ep0x && e.ep0x->ptag >= last) || (e.ep1x && e.ep1x->ptag >= last) || (e.fp0x && e.fp0x->ptag >= last) ||
           (e.fp1x && e.fp1x->ptag >= last);
}
}
namespace NRadEngine {
inline unsigned int CPhZone::InFullSolver() const { return !opts1.postsolver && !opts1.effesolver; }
inline unsigned int CPhZone::InEarlyFailureSolver() const { return opts1.postsolver && !opts1.effesolver; }
inline unsigned int CPhZone::InSphereEffectSolver() const { return !opts1.postsolver && opts1.effesolver; }
inline unsigned int CPhZone::InSoftEffectSolver() const { return opts1.postsolver && opts1.effesolver; }
inline void CPhZone::SetInEarlyFailureSolver() {
    opts1.postsolver = 1;
    opts1.effesolver = 0;
}
inline void CPhZone::SetInSphereEffectSolver() {
    opts1.postsolver = 0;
    opts1.effesolver = 1;
}
inline void CPhZone::SetInSoftEffectSolver() {
    opts1.postsolver = 1;
    opts1.effesolver = 1;
}
inline void CPhZone::SetHasAdvanced(unsigned int advanced) { opts1.hasadvanced = advanced; }
inline void CPhZone::SetInSimulation(unsigned int insimulation) { opts1.insimulation = insimulation; }
inline void CPhZone::SetIsLocked(unsigned int locked) { opts1.locked = locked; }
inline unsigned int CPhZone::DampingDisabled() const { return opts1.novdamping; }
inline unsigned int CPhZone::RTag_() const { return rtag_; }
inline void CPhZone::NextRTag() {
    if (++rtag_ == 0)
        rtag_ = 1;
}
inline unsigned int CPhZone::STag_() const { return stag_; }
inline unsigned int CPhZone::ReportEmergency1Collisions() const { return opts1.emergency1evts; }
inline float CPhZone::TimeRatio() const { return timeratio; }
extern const unsigned __int64 kPhZoneStackMemory;
}

namespace NRadEngine {
inline void CPhZone::MTLock() { phlock.Lock(); }
inline CPhForceField &CPhZone::ForceField(CPhId id) { RAD_ASSERT(forcefields[id].Alive()); return forcefields[id]; }
inline void CPhZone::MTUnlock() { phlock.Unlock(); }
}

namespace NRadEngine {
inline CAllocator *CPhZone::Allocator() const { return mspace; }
inline unsigned int CPhZone::FrictionDisabled() const { return opts1.nofriction; }
inline unsigned int CPhZone::UseBodyMaterialEffects() const { return opts1.usebodymatfx; }
inline unsigned int CPhZone::NonDriversDisabled() const { return opts1.onlydrivers; }
inline unsigned int CPhZone::RestrictSweptBoundsDisabled() const { return opts1.nosweptbounds; }
inline float CPhZone::MaxExpansionFactor() const { return maxexpfactor; }
inline unsigned __int64 CPhZone::ZoneClock() const { return zoneus; }
inline float CPhZone::MaxSweptDistance() const { return maxsweptdist; }
inline unsigned int CPhBody::LodAllowSimulate() const { RAD_ASSERT(Alive()); return ActvPercent() > 0.0f; }
}

namespace NRadEngine {
inline float CPhBody::MaxSweptMotion() const { return CMath::Min(MaxSweptDistance(), ItemZone().MaxSweptDistance()); }
}

namespace NRadEngine {
inline CPhDistanceConstraints &CPhZone::DistanceConstraints(CPhId id) { RAD_ASSERT(distct[id].Alive()); return distct[id]; }
}

namespace NRadEngine {
inline unsigned int CPhZone::HasExclusionRecord(const CPhTarget &a, const CPhTarget &b) const { return bodyexcl.HasPair(a, b, 0xffff); }
inline unsigned int CPhZone::HasRecoverableExclusionRecord(const CPhTarget &a, const CPhTarget &b) const { return bodyfail.HasPair(a, b, 0xffff); }
inline void CPhZone::RemoveExclusionRecord(const CPhTarget &a, const CPhTarget &b) { bodyexcl.RemovePair(a, b, 0xffff); }
inline void CPhZone::AddUniqueExclusionRecord(const CPhTarget &a, const CPhTarget &b) {
    if (!HasExclusionRecord(a, b))
        bodyexcl.AddPair(a, b, 0xffff, 0.0f);
}
inline void CPhZone::AddUniqueRecoverableExclusionRecord(const CPhTarget &a, const CPhTarget &b, float dist, unsigned short ssb) {
    if (!bodyfail.HasPair(a, b, ssb))
        bodyfail.AddPair(a, b, ssb, dist);
}
inline CPhRegionEvent &CPhZone::RegionEvent(CPhId id) { RAD_ASSERT(revnts[id].Alive()); return revnts[id]; }
inline CPhScript &CPhZone::Script(CPhId id) { RAD_ASSERT(scripts[id].Alive()); return scripts[id]; }
inline CPhSkeleton &CPhZone::Skeleton(CPhId id) { RAD_ASSERT(skeletons[id].Alive()); return skeletons[id]; }
inline CPhContact &CPhZone::Contact(CPhId id) { RAD_ASSERT(conts[id].Alive()); return conts[id]; }
inline unsigned int CPhZone::RigidCollisionsDisabled() const { return opts1.norigicoll; }
inline void CPhZone::NextPTag() { ptag_ = (ptag_ & 0x7fffffff) + 1; }
inline void CPhZone::SetPTagReset() { ptag_ |= 0x80000000; }
inline unsigned int CPhZone::FullPlacementValidation() const { return opts1.fullvalidate; }
}

namespace NRadEngine {
inline CPhShapeConstraints &CPhZone::ShapeConstraints(CPhId id) { RAD_ASSERT(shapect[id].Alive()); return shapect[id]; }
inline unsigned int CPhZone::ForceUnitMass() const { return opts1.unitmass; }
inline unsigned int CPhZone::MotionThresholdDisabled() const { return opts1.nomotionth; }
}

namespace NRadEngine {
inline void CPhZone::AddExclusionRecord(const CPhTarget &a, const CPhTarget &b) { bodyexcl.AddPair(a, b, 0xffff, 0.0f); }
}

namespace NRadEngine {
inline const CTransfQS &CPhZone::Transf() const { return trs; }
inline unsigned int CPhZone::BodiesUseGoalPos() const { return opts1.useposgoal; }
inline unsigned __int64 CPhZone::SolverIterations() const { return siter; }
inline float CPhZone::TimeScale() const { return timescale; }
inline unsigned int CPhZone::PTag() const { return ptag_ & 0x7fffffff; }
inline float CPhZone::SubstepCurrentElapsedsInv() const { return opts1.nosubstep ? elapseds_ : elapseds_ * itercount_ / (iter_ + 1); }
}
inline unsigned __int64 NRadEngine::CPhZone::Iter() const { return iter_; }
inline unsigned __int64 NRadEngine::CPhZone::IterCount() const { return itercount_; }
inline unsigned __int64 NRadEngine::CPhZone::MaxInnerCollisionIterations() const { return initer; }
namespace NRadEngine {
inline unsigned int CPhZone::HasAdvanced() const { return opts1.hasadvanced; }
}

namespace NRadEngine {
inline unsigned int CPhZone::VisibilityDisabled() const { return opts1.disablevisability; }
inline void CPhBody::ResetVoxelizedBounds(CSparseGrid &grid) {
    if (rbounds != 0xffff) {
        grid.DeleteRecord(rbounds);
        rbounds = 0xffff;
    }
}
}

inline float NRadEngine::CPhZone::BoundsCellSize() const { return boundscs; }

inline const ::NRadEngine::C3Vector &NRadEngine::CPhZone::ContentsTranslation() const { return translated; }

inline float NRadEngine::CPhZone::LastElapsedS() const { return elapseds; }

namespace NRadEngine {
inline void CPhZone::SetTransf(const CTransfQS &t) { goaltrs = t; trs = goaltrs; opts1.hasgoaltrs = 0; }
inline void CPhZone::SetTransfGoal(const CTransfQS &t) { goaltrs = t; opts1.hasgoaltrs = 1; }
}

namespace NRadEngine {
inline void CPhZone::SetSubstepsDisabled(unsigned int disabled) { opts1.nosubstep = disabled; }
inline void CPhZone::SetMaxSweptDistance(float dist) { maxsweptdist = dist; }
inline void CPhZone::SetRunPreSolverHitDetectionConstraints(unsigned int) { presolverhitdetectionconstraints = 1; }
}

namespace NRadEngine { inline unsigned int CPhZone::Advances() const { return (unsigned int)opts1.advances; } }

namespace NRadEngine {
inline CSet<unsigned short, CTable> &CPhZone::LargeRegionEvents() { return largerevnts; }
}

#include <math.h>
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/cphcompound.h"
namespace NRadEngine {
inline unsigned int CPhZone::EvaluateEffectBodiesCanCollide(const CPhBody &ba, const CPhBody &bb, unsigned short ssb)
{
    RAD_ASSERT(ba.Id() != bb.Id());
    RAD_ASSERT(ba.Alive() && bb.Alive());
    RAD_ASSERT(ba.Active() && ba.EffectBody() && ba.Collides());
    if (!bb.Active() || !bb.Collides() || !bb.EffectCollision())
        return 0;
    if (bb.DynamicMode()) {
        if (!(bb.EffectBody() ? ba.EffectCollision() : ba.DynamicCollision()))
            return 0;
    } else if (!ba.StaticCollision()) {
        return 0;
    }
    if ((ba.PackedSphereEffect() && !bb.EffectCollision()) || (bb.PackedSphereEffect() && !ba.EffectCollision()))
        return 0;
    CPhCompound *root = ba.Root();
    if (root && root == bb.Root())
        return 0;
    if (bb.StaticMode() && ba.SoftEffect()) {
        CPhCompound *parent = bb.Compound();
        if (parent && parent->Attachments()[bb.CompoundAttachIndex()].sthresh != INFINITY)
            return 0;
    }
    const CFlagsT<unsigned int, 1> *amask, *bmask, *aexcl, *bexcl;
    if (ba.BodySet() == bb.BodySet() && ba.BodySet()) {
        amask = &ba.BodySetColType();
        bmask = &bb.BodySetColType();
        aexcl = &ba.BodySetColExclude();
        bexcl = &bb.BodySetColExclude();
    } else {
        amask = &ba.BodyType();
        bmask = &bb.BodyType();
        aexcl = &ba.ColExclude();
        bexcl = &bb.ColExclude();
    }
    if (!CGeoMath::Interferes(*amask, *bmask, *aexcl, *bexcl))
        return 0;
    if (bodyexcl.HasPair(ba.Target(), bb.Target(), ssb))
        return 0;
    if (bodyfail.HasPair(ba.Target(), bb.Target(), ssb))
        return 0;
    return 1;
}
}

namespace NRadEngine {
inline SPhApplyForceDataX::SPhApplyForceDataX(const SPhApplyForceData &data, const CPhTarget &exclude_)
    : fd(data), foto(data.to), foes(data.felapseds), frem(data.felapseds), exclude(exclude_) {}
inline unsigned __int64 CPhZone::MaxOuterIterations() const { return oiter; }
inline unsigned __int64 CPhZone::MaxOuterCollisionIterations() const { return ouiter; }
}

namespace NRadEngine {
inline void CPhZone::SetVisBasic(unsigned int on) { opts2.visbasic = on; }
}

inline void NRadEngine::CPhZone::DisableAllocTracking() {}
inline void NRadEngine::CPhZone::EnableAllocTracking() {}
inline unsigned __int64 NRadEngine::CPhZone::LiveCompounds() const { return forcefields.LiveCount(); }
inline unsigned __int64 NRadEngine::CPhZone::LiveScripts() const { return revnts.LiveCount(); }
