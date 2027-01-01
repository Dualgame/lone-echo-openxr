#ifdef LEQ_ANDROID
#include <algorithm>
#include <vector>
#endif

#ifndef RAD_ASSERT_MSG
#define RAD_ASSERT_MSG(cond, msg) ((void)0)
#endif
#ifdef LEQ_ANDROID
#include "leq_platform.h"
#endif
#include "engine/libs/physics/cphzone.h"
#include "engine/libs/events/ceventdb.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/events/ceventdb_impl.h"
namespace NRadEngine {
const CSymbol64 CPhZone::type_ = RAD_SYM("physics|cphzone");
}

#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cbox.h"
#include "engine/libs/numerics/cray.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/physics/cphpagedpool.h"
#include "engine/libs/physics/cphparticle.h"
#include <stddef.h>
#include "physics/cphzone.h"
#include "containers/cstackallocator.h"
#include "physics/cphbody.h"
#include "physics/cphid.h"
#include "multicore/ctaskscheduler.h"
#include "essentials/cglobal.h"
#include "physics/cphbroadphase.h"
#include "physics/cphmidphase.h"
#include "physics/cphnarrowphase.h"
#include "physics/cphforcefield.h"
#include "physics/cphskeleton.h"
#include "physics/cphsystem.h"
#include "physics/cphframerecord.h"
#include "containers/cstackallocator.h"
#include "gs/cgrenderer.h"
#include "numerics/c34matrix.h"
#include "numerics/c44matrix.h"
#include "physics/cphpinconstraint.h"
#include <float.h>
#include "engine/libs/containers/cbitmap.h"
#include "engine/libs/containers/cstackallocator.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/numerics/crandom.h"
#include "engine/libs/containers/csparsegrid.h"
#include "engine/libs/numerics/cgeomath.h"
#include <math.h>
#include "physics/cphspherecollcand.h"
#include "physics/cphcompound.h"
#include "physics/cphcontact.h"
#include "physics/phevents.h"
#include "containers/csparsegrid_internal2.h"
#include "essentials/callocatorselect.h"
#include "gs/cgs.h"
#include "physics/cphpairs.h"
#include "physics/cphregionevent.h"
namespace NRadEngine { class CPhZone; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { template <class T0> class CStreamTable; }
namespace NRadEngine { class CPhEdge; }
namespace NRadEngine { class CPhParticle; }
namespace NRadEngine { class CPhId; }
namespace NRadEngine { class CPhSkeleton; }
namespace NRadEngine { class CPhSphereCollCand; }
namespace NRadEngine { class CSparseGrid; }
namespace NRadEngine { class CVxAddress; }
namespace NRadEngine { struct SPhFieldCand; }
namespace NRadEngine { struct SPhApplyForceData; }
namespace NRadEngine { class CBitMap; }
namespace NRadEngine { struct SPhEffCandInitTask; }
namespace NRadEngine { struct SPhQueryCollisionRequest; }
namespace NRadEngine { struct SPhVxRayQueryX; }
namespace NRadEngine { class CRay; }
namespace NRadEngine { template <class T0, class T1> class CCallback; }
namespace NRadEngine { class CPhRegionEvent; }
namespace NRadEngine {
struct SExtremeQuery {
public:
    ::NRadEngine::CPhZone * zone;
    ::NRadEngine::CPhBody * sbdy;
    const ::NRadEngine::CStreamTable<::NRadEngine::CPhEdge> * edges;
    const ::NRadEngine::CTable<::NRadEngine::CPhParticle> * partps;
    unsigned int bedgesn;
    unsigned int found;
    void Triangle(const ::NRadEngine::CPhBody &, unsigned short);
};
}
static_assert(sizeof(::NRadEngine::SExtremeQuery) == 40, "sizeof NRadEngine::SExtremeQuery");
static_assert(offsetof(::NRadEngine::SExtremeQuery, zone) == 0, "offsetof NRadEngine::SExtremeQuery::zone");
static_assert(offsetof(::NRadEngine::SExtremeQuery, sbdy) == 8, "offsetof NRadEngine::SExtremeQuery::sbdy");
static_assert(offsetof(::NRadEngine::SExtremeQuery, edges) == 16, "offsetof NRadEngine::SExtremeQuery::edges");
static_assert(offsetof(::NRadEngine::SExtremeQuery, partps) == 24, "offsetof NRadEngine::SExtremeQuery::partps");
static_assert(offsetof(::NRadEngine::SExtremeQuery, bedgesn) == 32, "offsetof NRadEngine::SExtremeQuery::bedgesn");
static_assert(offsetof(::NRadEngine::SExtremeQuery, found) == 36, "offsetof NRadEngine::SExtremeQuery::found");
namespace NRadEngine {
struct SPhBodyIDPTask {
public:
    ::NRadEngine::CPhZone * zone;
    unsigned int postsolver;
    unsigned int pad_;
    void Main(unsigned __int64);
};
}
static_assert(sizeof(::NRadEngine::SPhBodyIDPTask) == 16, "sizeof NRadEngine::SPhBodyIDPTask");
static_assert(offsetof(::NRadEngine::SPhBodyIDPTask, zone) == 0, "offsetof NRadEngine::SPhBodyIDPTask::zone");
static_assert(offsetof(::NRadEngine::SPhBodyIDPTask, postsolver) == 8, "offsetof NRadEngine::SPhBodyIDPTask::postsolver");
static_assert(offsetof(::NRadEngine::SPhBodyIDPTask, pad_) == 12, "offsetof NRadEngine::SPhBodyIDPTask::pad_");
namespace NRadEngine {
struct SPhBodyRSBTask {
public:
    ::NRadEngine::CPhZone * zone;
    const ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> * ids;
    unsigned __int64 warn;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhBodyRSBTask) == 24, "sizeof NRadEngine::SPhBodyRSBTask");
static_assert(offsetof(::NRadEngine::SPhBodyRSBTask, zone) == 0, "offsetof NRadEngine::SPhBodyRSBTask::zone");
static_assert(offsetof(::NRadEngine::SPhBodyRSBTask, ids) == 8, "offsetof NRadEngine::SPhBodyRSBTask::ids");
static_assert(offsetof(::NRadEngine::SPhBodyRSBTask, warn) == 16, "offsetof NRadEngine::SPhBodyRSBTask::warn");
namespace NRadEngine {
struct SPhBodyMotionTask {
public:
    ::NRadEngine::CPhZone * zone;
    const ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> * ids;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhBodyMotionTask) == 16, "sizeof NRadEngine::SPhBodyMotionTask");
static_assert(offsetof(::NRadEngine::SPhBodyMotionTask, zone) == 0, "offsetof NRadEngine::SPhBodyMotionTask::zone");
static_assert(offsetof(::NRadEngine::SPhBodyMotionTask, ids) == 8, "offsetof NRadEngine::SPhBodyMotionTask::ids");
namespace NRadEngine {
struct SPhBodyMoveToTimeTask {
public:
    ::NRadEngine::CPhZone * zone;
    const ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> * idx;
    float timescale;
    unsigned short warped;
    unsigned short unwarped;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhBodyMoveToTimeTask) == 24, "sizeof NRadEngine::SPhBodyMoveToTimeTask");
static_assert(offsetof(::NRadEngine::SPhBodyMoveToTimeTask, zone) == 0, "offsetof NRadEngine::SPhBodyMoveToTimeTask::zone");
static_assert(offsetof(::NRadEngine::SPhBodyMoveToTimeTask, idx) == 8, "offsetof NRadEngine::SPhBodyMoveToTimeTask::idx");
static_assert(offsetof(::NRadEngine::SPhBodyMoveToTimeTask, timescale) == 16, "offsetof NRadEngine::SPhBodyMoveToTimeTask::timescale");
static_assert(offsetof(::NRadEngine::SPhBodyMoveToTimeTask, warped) == 20, "offsetof NRadEngine::SPhBodyMoveToTimeTask::warped");
static_assert(offsetof(::NRadEngine::SPhBodyMoveToTimeTask, unwarped) == 22, "offsetof NRadEngine::SPhBodyMoveToTimeTask::unwarped");
namespace NRadEngine {
struct SPhBodyInternalTask {
public:
    ::NRadEngine::CPhZone * zone;
    const ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> * ids;
    float inviter;
    unsigned int pad_;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhBodyInternalTask) == 24, "sizeof NRadEngine::SPhBodyInternalTask");
static_assert(offsetof(::NRadEngine::SPhBodyInternalTask, zone) == 0, "offsetof NRadEngine::SPhBodyInternalTask::zone");
static_assert(offsetof(::NRadEngine::SPhBodyInternalTask, ids) == 8, "offsetof NRadEngine::SPhBodyInternalTask::ids");
static_assert(offsetof(::NRadEngine::SPhBodyInternalTask, inviter) == 16, "offsetof NRadEngine::SPhBodyInternalTask::inviter");
static_assert(offsetof(::NRadEngine::SPhBodyInternalTask, pad_) == 20, "offsetof NRadEngine::SPhBodyInternalTask::pad_");
namespace NRadEngine {
struct SPhExtSkeletonTask {
public:
    ::NRadEngine::CPhZone * zone;
    ::NRadEngine::CSimpleTable<::NRadEngine::CPhSkeleton *> * skels;
    float inviter;
    unsigned int mode;
    void SetupProcessing();
    void CleanupProcessing();
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhExtSkeletonTask) == 24, "sizeof NRadEngine::SPhExtSkeletonTask");
static_assert(offsetof(::NRadEngine::SPhExtSkeletonTask, zone) == 0, "offsetof NRadEngine::SPhExtSkeletonTask::zone");
static_assert(offsetof(::NRadEngine::SPhExtSkeletonTask, skels) == 8, "offsetof NRadEngine::SPhExtSkeletonTask::skels");
static_assert(offsetof(::NRadEngine::SPhExtSkeletonTask, inviter) == 16, "offsetof NRadEngine::SPhExtSkeletonTask::inviter");
static_assert(offsetof(::NRadEngine::SPhExtSkeletonTask, mode) == 20, "offsetof NRadEngine::SPhExtSkeletonTask::mode");
namespace NRadEngine {
struct SPhPinTask {
public:
    ::NRadEngine::CPhZone * zone;
    float inviter;
    unsigned int pad0;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhPinTask) == 16, "sizeof NRadEngine::SPhPinTask");
static_assert(offsetof(::NRadEngine::SPhPinTask, zone) == 0, "offsetof NRadEngine::SPhPinTask::zone");
static_assert(offsetof(::NRadEngine::SPhPinTask, inviter) == 8, "offsetof NRadEngine::SPhPinTask::inviter");
static_assert(offsetof(::NRadEngine::SPhPinTask, pad0) == 12, "offsetof NRadEngine::SPhPinTask::pad0");
namespace NRadEngine {
struct SPhBodyCompoundTask {
public:
    ::NRadEngine::CPhZone * zone;
    float inviter;
    unsigned int mode;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhBodyCompoundTask) == 16, "sizeof NRadEngine::SPhBodyCompoundTask");
static_assert(offsetof(::NRadEngine::SPhBodyCompoundTask, zone) == 0, "offsetof NRadEngine::SPhBodyCompoundTask::zone");
static_assert(offsetof(::NRadEngine::SPhBodyCompoundTask, inviter) == 8, "offsetof NRadEngine::SPhBodyCompoundTask::inviter");
static_assert(offsetof(::NRadEngine::SPhBodyCompoundTask, mode) == 12, "offsetof NRadEngine::SPhBodyCompoundTask::mode");
namespace NRadEngine {
struct SPhRigidBodyCOMsTask {
public:
    ::NRadEngine::CPhZone * zone;
    const ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> * ids;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhRigidBodyCOMsTask) == 16, "sizeof NRadEngine::SPhRigidBodyCOMsTask");
static_assert(offsetof(::NRadEngine::SPhRigidBodyCOMsTask, zone) == 0, "offsetof NRadEngine::SPhRigidBodyCOMsTask::zone");
static_assert(offsetof(::NRadEngine::SPhRigidBodyCOMsTask, ids) == 8, "offsetof NRadEngine::SPhRigidBodyCOMsTask::ids");
namespace NRadEngine {
struct SPhFinalizeAccumTask {
public:
    ::NRadEngine::CPhZone * zone;
    const ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> * ids;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhFinalizeAccumTask) == 16, "sizeof NRadEngine::SPhFinalizeAccumTask");
static_assert(offsetof(::NRadEngine::SPhFinalizeAccumTask, zone) == 0, "offsetof NRadEngine::SPhFinalizeAccumTask::zone");
static_assert(offsetof(::NRadEngine::SPhFinalizeAccumTask, ids) == 8, "offsetof NRadEngine::SPhFinalizeAccumTask::ids");
namespace NRadEngine {
struct SPhHitDetectionBodyTask {
public:
    ::NRadEngine::CPhZone * zone;
    const ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> * bidx;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhHitDetectionBodyTask) == 16, "sizeof NRadEngine::SPhHitDetectionBodyTask");
static_assert(offsetof(::NRadEngine::SPhHitDetectionBodyTask, zone) == 0, "offsetof NRadEngine::SPhHitDetectionBodyTask::zone");
static_assert(offsetof(::NRadEngine::SPhHitDetectionBodyTask, bidx) == 8, "offsetof NRadEngine::SPhHitDetectionBodyTask::bidx");
namespace NRadEngine {
struct SPhEvaluateCandSphereEffectTask {
public:
    ::NRadEngine::CPhPagedTable<::NRadEngine::CPhSphereCollCand> * cands;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhEvaluateCandSphereEffectTask) == 8, "sizeof NRadEngine::SPhEvaluateCandSphereEffectTask");
static_assert(offsetof(::NRadEngine::SPhEvaluateCandSphereEffectTask, cands) == 0, "offsetof NRadEngine::SPhEvaluateCandSphereEffectTask::cands");
namespace NRadEngine {
struct SPhProjectCandSphereEffectTask {
public:
    ::NRadEngine::CPhPagedTable<::NRadEngine::CPhSphereCollCand> * cands;
    unsigned int events;
    unsigned int pad_;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhProjectCandSphereEffectTask) == 16, "sizeof NRadEngine::SPhProjectCandSphereEffectTask");
static_assert(offsetof(::NRadEngine::SPhProjectCandSphereEffectTask, cands) == 0, "offsetof NRadEngine::SPhProjectCandSphereEffectTask::cands");
static_assert(offsetof(::NRadEngine::SPhProjectCandSphereEffectTask, events) == 8, "offsetof NRadEngine::SPhProjectCandSphereEffectTask::events");
static_assert(offsetof(::NRadEngine::SPhProjectCandSphereEffectTask, pad_) == 12, "offsetof NRadEngine::SPhProjectCandSphereEffectTask::pad_");
namespace NRadEngine {
struct SPhSphereEffectStepTask {
public:
    ::NRadEngine::CPhZone * zone;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhSphereEffectStepTask) == 8, "sizeof NRadEngine::SPhSphereEffectStepTask");
static_assert(offsetof(::NRadEngine::SPhSphereEffectStepTask, zone) == 0, "offsetof NRadEngine::SPhSphereEffectStepTask::zone");
namespace NRadEngine {
struct SPhFieldStepTask {
public:
    ::NRadEngine::CPhZone * z;
    float t;
    float pad_;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhFieldStepTask) == 16, "sizeof NRadEngine::SPhFieldStepTask");
static_assert(offsetof(::NRadEngine::SPhFieldStepTask, z) == 0, "offsetof NRadEngine::SPhFieldStepTask::z");
static_assert(offsetof(::NRadEngine::SPhFieldStepTask, t) == 8, "offsetof NRadEngine::SPhFieldStepTask::t");
static_assert(offsetof(::NRadEngine::SPhFieldStepTask, pad_) == 12, "offsetof NRadEngine::SPhFieldStepTask::pad_");
namespace NRadEngine {
struct SPhEffectMotionTask {
public:
    ::NRadEngine::CPhZone * zone;
    const ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> * bidx;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhEffectMotionTask) == 16, "sizeof NRadEngine::SPhEffectMotionTask");
static_assert(offsetof(::NRadEngine::SPhEffectMotionTask, zone) == 0, "offsetof NRadEngine::SPhEffectMotionTask::zone");
static_assert(offsetof(::NRadEngine::SPhEffectMotionTask, bidx) == 8, "offsetof NRadEngine::SPhEffectMotionTask::bidx");
namespace NRadEngine {
struct SPhEvalCollisionsTask {
public:
    ::NRadEngine::CPhZone * zone;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhEvalCollisionsTask) == 8, "sizeof NRadEngine::SPhEvalCollisionsTask");
static_assert(offsetof(::NRadEngine::SPhEvalCollisionsTask, zone) == 0, "offsetof NRadEngine::SPhEvalCollisionsTask::zone");
namespace NRadEngine {
struct SPhResCollisionsTask {
public:
    ::NRadEngine::CPhZone * zone;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhResCollisionsTask) == 8, "sizeof NRadEngine::SPhResCollisionsTask");
static_assert(offsetof(::NRadEngine::SPhResCollisionsTask, zone) == 0, "offsetof NRadEngine::SPhResCollisionsTask::zone");
namespace NRadEngine {
struct SPhBodySweptHullTask {
public:
    ::NRadEngine::CPhZone * zone;
    const ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> * ids;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhBodySweptHullTask) == 16, "sizeof NRadEngine::SPhBodySweptHullTask");
static_assert(offsetof(::NRadEngine::SPhBodySweptHullTask, zone) == 0, "offsetof NRadEngine::SPhBodySweptHullTask::zone");
static_assert(offsetof(::NRadEngine::SPhBodySweptHullTask, ids) == 8, "offsetof NRadEngine::SPhBodySweptHullTask::ids");
namespace NRadEngine {
struct SPhBodyBoundsTask {
public:
    ::NRadEngine::CPhZone * zone;
    ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> * ids;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhBodyBoundsTask) == 16, "sizeof NRadEngine::SPhBodyBoundsTask");
static_assert(offsetof(::NRadEngine::SPhBodyBoundsTask, zone) == 0, "offsetof NRadEngine::SPhBodyBoundsTask::zone");
static_assert(offsetof(::NRadEngine::SPhBodyBoundsTask, ids) == 8, "offsetof NRadEngine::SPhBodyBoundsTask::ids");
namespace NRadEngine {
struct SPhBodyFinalizeTask {
public:
    ::NRadEngine::CPhZone * zone;
    const ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> * ids0;
    const ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> * ids1;
    unsigned int clearvels;
    unsigned int pad_;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhBodyFinalizeTask) == 32, "sizeof NRadEngine::SPhBodyFinalizeTask");
static_assert(offsetof(::NRadEngine::SPhBodyFinalizeTask, zone) == 0, "offsetof NRadEngine::SPhBodyFinalizeTask::zone");
static_assert(offsetof(::NRadEngine::SPhBodyFinalizeTask, ids0) == 8, "offsetof NRadEngine::SPhBodyFinalizeTask::ids0");
static_assert(offsetof(::NRadEngine::SPhBodyFinalizeTask, ids1) == 16, "offsetof NRadEngine::SPhBodyFinalizeTask::ids1");
static_assert(offsetof(::NRadEngine::SPhBodyFinalizeTask, clearvels) == 24, "offsetof NRadEngine::SPhBodyFinalizeTask::clearvels");
static_assert(offsetof(::NRadEngine::SPhBodyFinalizeTask, pad_) == 28, "offsetof NRadEngine::SPhBodyFinalizeTask::pad_");
namespace NRadEngine {
struct SPhProcessScriptRefTask {
public:
    ::NRadEngine::CPhBody * body;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhProcessScriptRefTask) == 8, "sizeof NRadEngine::SPhProcessScriptRefTask");
static_assert(offsetof(::NRadEngine::SPhProcessScriptRefTask, body) == 0, "offsetof NRadEngine::SPhProcessScriptRefTask::body");
namespace NRadEngine {
struct SPhBodyEventQuery {
public:
    ::NRadEngine::CPhZone * self;
    ::NRadEngine::CPhBody * body;
    SPhBodyEventQuery(::NRadEngine::CPhZone *, ::NRadEngine::CPhBody *);
    unsigned int Voxel(::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress, unsigned short, unsigned short);
};
}
static_assert(sizeof(::NRadEngine::SPhBodyEventQuery) == 16, "sizeof NRadEngine::SPhBodyEventQuery");
static_assert(offsetof(::NRadEngine::SPhBodyEventQuery, self) == 0, "offsetof NRadEngine::SPhBodyEventQuery::self");
static_assert(offsetof(::NRadEngine::SPhBodyEventQuery, body) == 8, "offsetof NRadEngine::SPhBodyEventQuery::body");
namespace NRadEngine {
struct SPhSkeletonStartFrameTask {
public:
    ::NRadEngine::CPhZone * zone;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhSkeletonStartFrameTask) == 8, "sizeof NRadEngine::SPhSkeletonStartFrameTask");
static_assert(offsetof(::NRadEngine::SPhSkeletonStartFrameTask, zone) == 0, "offsetof NRadEngine::SPhSkeletonStartFrameTask::zone");
namespace NRadEngine {
struct SPhSkeletonEndFrameTask {
public:
    ::NRadEngine::CPhZone * zone;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhSkeletonEndFrameTask) == 8, "sizeof NRadEngine::SPhSkeletonEndFrameTask");
static_assert(offsetof(::NRadEngine::SPhSkeletonEndFrameTask, zone) == 0, "offsetof NRadEngine::SPhSkeletonEndFrameTask::zone");
namespace NRadEngine {
struct SPhSkeletonStartEffectFrameTask {
public:
    ::NRadEngine::CPhZone * zone;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhSkeletonStartEffectFrameTask) == 8, "sizeof NRadEngine::SPhSkeletonStartEffectFrameTask");
static_assert(offsetof(::NRadEngine::SPhSkeletonStartEffectFrameTask, zone) == 0, "offsetof NRadEngine::SPhSkeletonStartEffectFrameTask::zone");
namespace NRadEngine {
struct SPhVxGlobalSolverField {
public:
    ::NRadEngine::CPhZone * zone;
    ::NRadEngine::CPhTarget ftarg;
    ::NRadEngine::SPhFieldCand * field;
    ::NRadEngine::SPhApplyForceData * data;
    ::NRadEngine::CBitMap * bitmap;
    ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> wakeup;
    unsigned short fieldidx;
    unsigned short rejectionfield;
    unsigned int dynamics;
    unsigned int sleeping;
    unsigned int effects;
    unsigned int ProcessToken(::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress, unsigned short, unsigned short);
    void ProcessVoxel(::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress);
    unsigned int Voxel(::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress);
};
}
static_assert(sizeof(::NRadEngine::SPhVxGlobalSolverField) == 104, "sizeof NRadEngine::SPhVxGlobalSolverField");
static_assert(offsetof(::NRadEngine::SPhVxGlobalSolverField, zone) == 0, "offsetof NRadEngine::SPhVxGlobalSolverField::zone");
static_assert(offsetof(::NRadEngine::SPhVxGlobalSolverField, ftarg) == 8, "offsetof NRadEngine::SPhVxGlobalSolverField::ftarg");
static_assert(offsetof(::NRadEngine::SPhVxGlobalSolverField, field) == 32, "offsetof NRadEngine::SPhVxGlobalSolverField::field");
static_assert(offsetof(::NRadEngine::SPhVxGlobalSolverField, data) == 40, "offsetof NRadEngine::SPhVxGlobalSolverField::data");
static_assert(offsetof(::NRadEngine::SPhVxGlobalSolverField, bitmap) == 48, "offsetof NRadEngine::SPhVxGlobalSolverField::bitmap");
static_assert(offsetof(::NRadEngine::SPhVxGlobalSolverField, wakeup) == 56, "offsetof NRadEngine::SPhVxGlobalSolverField::wakeup");
static_assert(offsetof(::NRadEngine::SPhVxGlobalSolverField, fieldidx) == 88, "offsetof NRadEngine::SPhVxGlobalSolverField::fieldidx");
static_assert(offsetof(::NRadEngine::SPhVxGlobalSolverField, rejectionfield) == 90, "offsetof NRadEngine::SPhVxGlobalSolverField::rejectionfield");
static_assert(offsetof(::NRadEngine::SPhVxGlobalSolverField, dynamics) == 92, "offsetof NRadEngine::SPhVxGlobalSolverField::dynamics");
static_assert(offsetof(::NRadEngine::SPhVxGlobalSolverField, sleeping) == 96, "offsetof NRadEngine::SPhVxGlobalSolverField::sleeping");
static_assert(offsetof(::NRadEngine::SPhVxGlobalSolverField, effects) == 100, "offsetof NRadEngine::SPhVxGlobalSolverField::effects");
namespace NRadEngine {
struct SPhSphereEffectHullsTask {
public:
    ::NRadEngine::CPhZone * zone;
    unsigned __int64 from;
    unsigned __int64 count;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhSphereEffectHullsTask) == 24, "sizeof NRadEngine::SPhSphereEffectHullsTask");
static_assert(offsetof(::NRadEngine::SPhSphereEffectHullsTask, zone) == 0, "offsetof NRadEngine::SPhSphereEffectHullsTask::zone");
static_assert(offsetof(::NRadEngine::SPhSphereEffectHullsTask, from) == 8, "offsetof NRadEngine::SPhSphereEffectHullsTask::from");
static_assert(offsetof(::NRadEngine::SPhSphereEffectHullsTask, count) == 16, "offsetof NRadEngine::SPhSphereEffectHullsTask::count");
namespace NRadEngine {
struct SPhSphereEffectSearchTask {
public:
    ::NRadEngine::CPhZone * zone;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhSphereEffectSearchTask) == 8, "sizeof NRadEngine::SPhSphereEffectSearchTask");
static_assert(offsetof(::NRadEngine::SPhSphereEffectSearchTask, zone) == 0, "offsetof NRadEngine::SPhSphereEffectSearchTask::zone");
namespace NRadEngine {
struct SPhSphereEffectsDynamicsTask {
public:
    ::NRadEngine::CPhZone * zone;
    unsigned __int64 from;
    unsigned __int64 count;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhSphereEffectsDynamicsTask) == 24, "sizeof NRadEngine::SPhSphereEffectsDynamicsTask");
static_assert(offsetof(::NRadEngine::SPhSphereEffectsDynamicsTask, zone) == 0, "offsetof NRadEngine::SPhSphereEffectsDynamicsTask::zone");
static_assert(offsetof(::NRadEngine::SPhSphereEffectsDynamicsTask, from) == 8, "offsetof NRadEngine::SPhSphereEffectsDynamicsTask::from");
static_assert(offsetof(::NRadEngine::SPhSphereEffectsDynamicsTask, count) == 16, "offsetof NRadEngine::SPhSphereEffectsDynamicsTask::count");
namespace NRadEngine {
struct SPhEffCandInitTask {
public:
    ::NRadEngine::CPhSphereCollCand * cand;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhEffCandInitTask) == 8, "sizeof NRadEngine::SPhEffCandInitTask");
static_assert(offsetof(::NRadEngine::SPhEffCandInitTask, cand) == 0, "offsetof NRadEngine::SPhEffCandInitTask::cand");
namespace NRadEngine {
struct SPhEffCandInitTaskSpawn {
public:
    ::NRadEngine::CPhZone * zone;
    unsigned int first;
    unsigned int count;
    ::NRadEngine::CPhPagedTable<::NRadEngine::SPhEffCandInitTask> * cands;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhEffCandInitTaskSpawn) == 24, "sizeof NRadEngine::SPhEffCandInitTaskSpawn");
static_assert(offsetof(::NRadEngine::SPhEffCandInitTaskSpawn, zone) == 0, "offsetof NRadEngine::SPhEffCandInitTaskSpawn::zone");
static_assert(offsetof(::NRadEngine::SPhEffCandInitTaskSpawn, first) == 8, "offsetof NRadEngine::SPhEffCandInitTaskSpawn::first");
static_assert(offsetof(::NRadEngine::SPhEffCandInitTaskSpawn, count) == 12, "offsetof NRadEngine::SPhEffCandInitTaskSpawn::count");
static_assert(offsetof(::NRadEngine::SPhEffCandInitTaskSpawn, cands) == 16, "offsetof NRadEngine::SPhEffCandInitTaskSpawn::cands");
namespace NRadEngine {
struct SPhContactDampingTask {
public:
    ::NRadEngine::CPhBody * body;
    unsigned __int64 phase;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhContactDampingTask) == 16, "sizeof NRadEngine::SPhContactDampingTask");
static_assert(offsetof(::NRadEngine::SPhContactDampingTask, body) == 0, "offsetof NRadEngine::SPhContactDampingTask::body");
static_assert(offsetof(::NRadEngine::SPhContactDampingTask, phase) == 8, "offsetof NRadEngine::SPhContactDampingTask::phase");
namespace NRadEngine {
struct SPhContactDampingTaskSpawn {
public:
    ::NRadEngine::CPhZone * zone;
    const ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> * dampbods;
    unsigned __int64 from;
    unsigned __int64 count;
    unsigned __int64 phase;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhContactDampingTaskSpawn) == 40, "sizeof NRadEngine::SPhContactDampingTaskSpawn");
static_assert(offsetof(::NRadEngine::SPhContactDampingTaskSpawn, zone) == 0, "offsetof NRadEngine::SPhContactDampingTaskSpawn::zone");
static_assert(offsetof(::NRadEngine::SPhContactDampingTaskSpawn, dampbods) == 8, "offsetof NRadEngine::SPhContactDampingTaskSpawn::dampbods");
static_assert(offsetof(::NRadEngine::SPhContactDampingTaskSpawn, from) == 16, "offsetof NRadEngine::SPhContactDampingTaskSpawn::from");
static_assert(offsetof(::NRadEngine::SPhContactDampingTaskSpawn, count) == 24, "offsetof NRadEngine::SPhContactDampingTaskSpawn::count");
static_assert(offsetof(::NRadEngine::SPhContactDampingTaskSpawn, phase) == 32, "offsetof NRadEngine::SPhContactDampingTaskSpawn::phase");
namespace NRadEngine {
struct SPhApplyContactDampingTask {
public:
    ::NRadEngine::CPhBody * b0;
    ::NRadEngine::CPhBody * b1;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhApplyContactDampingTask) == 16, "sizeof NRadEngine::SPhApplyContactDampingTask");
static_assert(offsetof(::NRadEngine::SPhApplyContactDampingTask, b0) == 0, "offsetof NRadEngine::SPhApplyContactDampingTask::b0");
static_assert(offsetof(::NRadEngine::SPhApplyContactDampingTask, b1) == 8, "offsetof NRadEngine::SPhApplyContactDampingTask::b1");
namespace NRadEngine {
struct SPhApplyContactDampingTaskSpawn {
public:
    ::NRadEngine::CPhZone * zone;
    const ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> * dampconts;
    unsigned __int64 from;
    unsigned __int64 count;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SPhApplyContactDampingTaskSpawn) == 32, "sizeof NRadEngine::SPhApplyContactDampingTaskSpawn");
static_assert(offsetof(::NRadEngine::SPhApplyContactDampingTaskSpawn, zone) == 0, "offsetof NRadEngine::SPhApplyContactDampingTaskSpawn::zone");
static_assert(offsetof(::NRadEngine::SPhApplyContactDampingTaskSpawn, dampconts) == 8, "offsetof NRadEngine::SPhApplyContactDampingTaskSpawn::dampconts");
static_assert(offsetof(::NRadEngine::SPhApplyContactDampingTaskSpawn, from) == 16, "offsetof NRadEngine::SPhApplyContactDampingTaskSpawn::from");
static_assert(offsetof(::NRadEngine::SPhApplyContactDampingTaskSpawn, count) == 24, "offsetof NRadEngine::SPhApplyContactDampingTaskSpawn::count");
namespace NRadEngine {
struct SPhBodyAdvanceTask {
public:
    ::NRadEngine::CPhZone * zone;
    ::NRadEngine::C3Vector campos;
    float viewscale;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhBodyAdvanceTask) == 24, "sizeof NRadEngine::SPhBodyAdvanceTask");
static_assert(offsetof(::NRadEngine::SPhBodyAdvanceTask, zone) == 0, "offsetof NRadEngine::SPhBodyAdvanceTask::zone");
static_assert(offsetof(::NRadEngine::SPhBodyAdvanceTask, campos) == 8, "offsetof NRadEngine::SPhBodyAdvanceTask::campos");
static_assert(offsetof(::NRadEngine::SPhBodyAdvanceTask, viewscale) == 20, "offsetof NRadEngine::SPhBodyAdvanceTask::viewscale");
namespace NRadEngine {
struct SPhVxRayQueryX {
public:
    ::NRadEngine::CPhId id;
    ::NRadEngine::CBox aabb;
    ::NRadEngine::CPhId hit;
    float toc;
    ::NRadEngine::C3Vector poc;
    ::NRadEngine::C3Vector nor;
    unsigned int feature;
    ::NRadEngine::CPhSamplePoint::EFeatureType type;
    unsigned short ssb;
    unsigned short pad_;
};
}
static_assert(sizeof(::NRadEngine::SPhVxRayQueryX) == 72, "sizeof NRadEngine::SPhVxRayQueryX");
static_assert(offsetof(::NRadEngine::SPhVxRayQueryX, id) == 0, "offsetof NRadEngine::SPhVxRayQueryX::id");
static_assert(offsetof(::NRadEngine::SPhVxRayQueryX, aabb) == 4, "offsetof NRadEngine::SPhVxRayQueryX::aabb");
static_assert(offsetof(::NRadEngine::SPhVxRayQueryX, hit) == 28, "offsetof NRadEngine::SPhVxRayQueryX::hit");
static_assert(offsetof(::NRadEngine::SPhVxRayQueryX, toc) == 32, "offsetof NRadEngine::SPhVxRayQueryX::toc");
static_assert(offsetof(::NRadEngine::SPhVxRayQueryX, poc) == 36, "offsetof NRadEngine::SPhVxRayQueryX::poc");
static_assert(offsetof(::NRadEngine::SPhVxRayQueryX, nor) == 48, "offsetof NRadEngine::SPhVxRayQueryX::nor");
static_assert(offsetof(::NRadEngine::SPhVxRayQueryX, feature) == 60, "offsetof NRadEngine::SPhVxRayQueryX::feature");
static_assert(offsetof(::NRadEngine::SPhVxRayQueryX, type) == 64, "offsetof NRadEngine::SPhVxRayQueryX::type");
static_assert(offsetof(::NRadEngine::SPhVxRayQueryX, ssb) == 68, "offsetof NRadEngine::SPhVxRayQueryX::ssb");
static_assert(offsetof(::NRadEngine::SPhVxRayQueryX, pad_) == 70, "offsetof NRadEngine::SPhVxRayQueryX::pad_");
namespace NRadEngine {
struct SPhVxRayQuery {
public:
    ::NRadEngine::CPhZone * zone;
    ::NRadEngine::CBitMap * bitmap;
    ::NRadEngine::CRay ray;
    ::NRadEngine::SPhQueryCollisionRequest * req;
    ::NRadEngine::CSimpleTable<::NRadEngine::SPhVxRayQueryX> * cands;
    ::NRadEngine::CBox cellbox;
    SPhVxRayQuery(::NRadEngine::CPhZone *, ::NRadEngine::CBitMap *, const ::NRadEngine::CRay &, ::NRadEngine::SPhQueryCollisionRequest *, ::NRadEngine::CSimpleTable<::NRadEngine::SPhVxRayQueryX> *);
    void RayEffectSphere(::NRadEngine::CPhBody &, unsigned __int64, ::NRadEngine::SPhVxRayQueryX &);
    void RayEffectTriangle(::NRadEngine::CPhBody &, unsigned __int64, ::NRadEngine::SPhVxRayQueryX &);
    void RayEffect(::NRadEngine::CPhBody &, ::NRadEngine::SPhVxRayQueryX &);
    void RayTriangle(::NRadEngine::CPhBody &, unsigned __int64);
    void RayCell(::NRadEngine::CPhBody &, ::NRadEngine::CSparseGrid &, unsigned int);
    void ProcessBody(::NRadEngine::CVxAddress, ::NRadEngine::SPhVxRayQueryX &);
    unsigned int Voxel(::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress);
};
}
static_assert(sizeof(::NRadEngine::SPhVxRayQuery) == 80, "sizeof NRadEngine::SPhVxRayQuery");
static_assert(offsetof(::NRadEngine::SPhVxRayQuery, zone) == 0, "offsetof NRadEngine::SPhVxRayQuery::zone");
static_assert(offsetof(::NRadEngine::SPhVxRayQuery, bitmap) == 8, "offsetof NRadEngine::SPhVxRayQuery::bitmap");
static_assert(offsetof(::NRadEngine::SPhVxRayQuery, ray) == 16, "offsetof NRadEngine::SPhVxRayQuery::ray");
static_assert(offsetof(::NRadEngine::SPhVxRayQuery, req) == 40, "offsetof NRadEngine::SPhVxRayQuery::req");
static_assert(offsetof(::NRadEngine::SPhVxRayQuery, cands) == 48, "offsetof NRadEngine::SPhVxRayQuery::cands");
static_assert(offsetof(::NRadEngine::SPhVxRayQuery, cellbox) == 56, "offsetof NRadEngine::SPhVxRayQuery::cellbox");
namespace NRadEngine {
struct SRayQueryBroadPhase {
public:
    ::NRadEngine::CPhZone * zone;
    ::NRadEngine::CBitMap * bitmap;
    ::NRadEngine::CRay ray;
    ::NRadEngine::SPhQueryCollisionRequest * req;
    ::NRadEngine::CSimpleTable<::NRadEngine::SPhVxRayQueryX> * cands;
    ::NRadEngine::CPhId bodyid;
    unsigned int pad_;
    SRayQueryBroadPhase(::NRadEngine::CPhZone *, ::NRadEngine::CBitMap *, const ::NRadEngine::CRay &, ::NRadEngine::SPhQueryCollisionRequest *, ::NRadEngine::CSimpleTable<::NRadEngine::SPhVxRayQueryX> *, ::NRadEngine::CPhId);
    void ProcessBody(::NRadEngine::CVxAddress, unsigned short, unsigned short);
    void ProcessVoxel(::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress);
    unsigned int Voxel(::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress);
};
}
static_assert(sizeof(::NRadEngine::SRayQueryBroadPhase) == 64, "sizeof NRadEngine::SRayQueryBroadPhase");
static_assert(offsetof(::NRadEngine::SRayQueryBroadPhase, zone) == 0, "offsetof NRadEngine::SRayQueryBroadPhase::zone");
static_assert(offsetof(::NRadEngine::SRayQueryBroadPhase, bitmap) == 8, "offsetof NRadEngine::SRayQueryBroadPhase::bitmap");
static_assert(offsetof(::NRadEngine::SRayQueryBroadPhase, ray) == 16, "offsetof NRadEngine::SRayQueryBroadPhase::ray");
static_assert(offsetof(::NRadEngine::SRayQueryBroadPhase, req) == 40, "offsetof NRadEngine::SRayQueryBroadPhase::req");
static_assert(offsetof(::NRadEngine::SRayQueryBroadPhase, cands) == 48, "offsetof NRadEngine::SRayQueryBroadPhase::cands");
static_assert(offsetof(::NRadEngine::SRayQueryBroadPhase, bodyid) == 56, "offsetof NRadEngine::SRayQueryBroadPhase::bodyid");
static_assert(offsetof(::NRadEngine::SRayQueryBroadPhase, pad_) == 60, "offsetof NRadEngine::SRayQueryBroadPhase::pad_");
namespace NRadEngine {
struct SPhProjectBodyHostAttachmentTask {
public:
    ::NRadEngine::CPhZone * zone;
    const ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> * ids;
    float inviter;
    unsigned int pad_;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhProjectBodyHostAttachmentTask) == 24, "sizeof NRadEngine::SPhProjectBodyHostAttachmentTask");
static_assert(offsetof(::NRadEngine::SPhProjectBodyHostAttachmentTask, zone) == 0, "offsetof NRadEngine::SPhProjectBodyHostAttachmentTask::zone");
static_assert(offsetof(::NRadEngine::SPhProjectBodyHostAttachmentTask, ids) == 8, "offsetof NRadEngine::SPhProjectBodyHostAttachmentTask::ids");
static_assert(offsetof(::NRadEngine::SPhProjectBodyHostAttachmentTask, inviter) == 16, "offsetof NRadEngine::SPhProjectBodyHostAttachmentTask::inviter");
static_assert(offsetof(::NRadEngine::SPhProjectBodyHostAttachmentTask, pad_) == 20, "offsetof NRadEngine::SPhProjectBodyHostAttachmentTask::pad_");
namespace NRadEngine {
struct SPhProjectBodyHardConstraintsTask {
public:
    ::NRadEngine::CPhZone * zone;
    const ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> * ids;
    float inviter;
    unsigned int pad_;
    void Main(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::SPhProjectBodyHardConstraintsTask) == 24, "sizeof NRadEngine::SPhProjectBodyHardConstraintsTask");
static_assert(offsetof(::NRadEngine::SPhProjectBodyHardConstraintsTask, zone) == 0, "offsetof NRadEngine::SPhProjectBodyHardConstraintsTask::zone");
static_assert(offsetof(::NRadEngine::SPhProjectBodyHardConstraintsTask, ids) == 8, "offsetof NRadEngine::SPhProjectBodyHardConstraintsTask::ids");
static_assert(offsetof(::NRadEngine::SPhProjectBodyHardConstraintsTask, inviter) == 16, "offsetof NRadEngine::SPhProjectBodyHardConstraintsTask::inviter");
static_assert(offsetof(::NRadEngine::SPhProjectBodyHardConstraintsTask, pad_) == 20, "offsetof NRadEngine::SPhProjectBodyHardConstraintsTask::pad_");
namespace NRadEngine {
struct SPhZoneScriptQuery {
public:
    ::NRadEngine::CPhZone * zone;
    float priority;
    ::NRadEngine::C3Vector at;
    ::NRadEngine::CPhTarget scriptref;
    unsigned int Voxel(::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress, unsigned short, unsigned short);
};
}
static_assert(sizeof(::NRadEngine::SPhZoneScriptQuery) == 48, "sizeof NRadEngine::SPhZoneScriptQuery");
static_assert(offsetof(::NRadEngine::SPhZoneScriptQuery, zone) == 0, "offsetof NRadEngine::SPhZoneScriptQuery::zone");
static_assert(offsetof(::NRadEngine::SPhZoneScriptQuery, priority) == 8, "offsetof NRadEngine::SPhZoneScriptQuery::priority");
static_assert(offsetof(::NRadEngine::SPhZoneScriptQuery, at) == 12, "offsetof NRadEngine::SPhZoneScriptQuery::at");
static_assert(offsetof(::NRadEngine::SPhZoneScriptQuery, scriptref) == 24, "offsetof NRadEngine::SPhZoneScriptQuery::scriptref");
namespace NRadEngine {
struct SPhRegionEventRaycast {
public:
    ::NRadEngine::CPhZone * self;
    ::NRadEngine::CCallback<::NRadEngine::CPhRegionEvent &,unsigned int> * filter;
    ::NRadEngine::CBitMap * bitmap;
    ::NRadEngine::C3Vector q;
    ::NRadEngine::C3Vector p;
    float *t;
    ::NRadEngine::CPhRegionEvent * pevt;
    unsigned int Voxel(::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress, unsigned short, unsigned short);
};
}
static_assert(sizeof(::NRadEngine::SPhRegionEventRaycast) == 64, "sizeof NRadEngine::SPhRegionEventRaycast");
static_assert(offsetof(::NRadEngine::SPhRegionEventRaycast, self) == 0, "offsetof NRadEngine::SPhRegionEventRaycast::self");
static_assert(offsetof(::NRadEngine::SPhRegionEventRaycast, filter) == 8, "offsetof NRadEngine::SPhRegionEventRaycast::filter");
static_assert(offsetof(::NRadEngine::SPhRegionEventRaycast, bitmap) == 16, "offsetof NRadEngine::SPhRegionEventRaycast::bitmap");
static_assert(offsetof(::NRadEngine::SPhRegionEventRaycast, q) == 24, "offsetof NRadEngine::SPhRegionEventRaycast::q");
static_assert(offsetof(::NRadEngine::SPhRegionEventRaycast, p) == 36, "offsetof NRadEngine::SPhRegionEventRaycast::p");
static_assert(offsetof(::NRadEngine::SPhRegionEventRaycast, t) == 48, "offsetof NRadEngine::SPhRegionEventRaycast::t");
static_assert(offsetof(::NRadEngine::SPhRegionEventRaycast, pevt) == 56, "offsetof NRadEngine::SPhRegionEventRaycast::pevt");

#include "physics/cphbody.h"
#include "physics/cphcompound.h"
#include "physics/cphforcefield.h"
#include "physics/cphpinconstraint.h"
#include "physics/cphregionevent.h"
#include "physics/cphscript.h"
#include "physics/cphskeleton.h"
#include "engine/libs/threading/clocker.h"
#include "engine/libs/threading/creentrantmutex.h"
#include "engine/libs/physics/cphzone_trianglequery.h"
#include "engine/libs/numerics/cgeomath_impl.h"
namespace NRadEngine {
template <class TABLE> struct SPhTranslateTask {
    const TABLE *items;
    unsigned __int64 from;
    unsigned __int64 count;
    C3Vector offset;
    SPad<4> pad;

    void Main() {
        for (unsigned __int64 i = from, end = from + count; i < end; ++i)
            if ((*items)[i].Alive())
                (*items)[i].Translate_(offset);
    }
};
}

namespace NRadEngine {
inline void CPhZone::SetInFullSolver()
{
    opts1.postsolver = 0;
    opts1.effesolver = 0;
}

inline void CPhZone::NextBeat()
{
    if (++beats == 0)
        beats = 7;
}

inline void CPhZone::NextSTag()
{
    ++stag_;
    if (stag_ == 0 || stag_ > 0x7ffffffe)
        stag_ = 1;
}

void CPhZone::PrepareToAdvanceSimulation()
{
    SetInFullSolver();
    for (unsigned __int64 i = 0; i < skeletons.Used(); ++i) {
        CPhSkeleton &item = skeletons[i];
        if (item.CPhItem::Active())
            item.flags.Set(0x40000);
    }

    if (CGlobal<CGRenderer>::Valid()) {
        C34Matrix tosceneinv;
        trs.ToMatrixInverse(tosceneinv);
        campos = (CGlobal<CGRenderer>::Instance()->GetViewInv(0, (ERenderView)2) * C44Matrix(tosceneinv)).Row3AsVec3();
    } else {
        campos = C3Vector(0.0f);
    }

    fdata.Insert(0, CPhFrameRecord(), 1);
    if (fdata.Used() > 1)
        fdata.RemoveLast();
    if (timer_.SavedMilliSeconds())
        advstepsms = timer_.DeltaMilliSeconds();
    CPhFrameRecord &frec = fdata[0];
    frec = CPhFrameRecord();
    timer_.millisecs = CTimer::MilliSeconds();

    CPhSystem &sys_ = *CGlobal<CPhSystem>::Instance();
    elapseds = sys_.Elapsed();
    elapseds_ = sys_.ElapsedInv();
    frec.elapsed = sys_.ElapsedUs();
    frec.dynelapsed = sys_.DynElapsedUs();
    dynelapseds = sys_.DynElapsed();
    dynelapseds_ = sys_.DynElapsedInv();
    timeratio = CMath::Max(elapseds * dynelapseds_, 1.0f);
    timeratio_ = CMath::Min(dynelapseds * elapseds_, 1.0f);
    NextBeat();
    frec.beatn = beats;
    elapsedus = sys_.ElapsedUs();
    dynelapsedus = sys_.DynElapsedUs();
    zoneus += elapsedus;
    nphase = (float)(zoneus % 1000000) / 1000000.0f;
    ptag_ = 1;
    pages1.Reset(0x1000);
    atmos.AdvanceSimulation();
    NextSTag();
    xrecover_.Reset();
}
}

namespace NRadEngine {
void CPhZone::AdvanceScripts()
{
    for (unsigned __int64 i = 0; i < scripts.Used(); ++i) {
        CPhScript &script = scripts[i];
        if (script.CPhItem::Active())
            script.AdvanceSimulation();
    }
}
}

namespace NRadEngine {
void CPhZone::AdvanceForceFields()
{
    for (unsigned __int64 i = 0; i < forcefields.Used(); ++i) {
        CPhForceField &ff = forcefields[i];
        if (!ff.Active())
            continue;
        ff.Update();
        if (ff.AsForceField())
            ffld.Grow(ff.Id());
        if (ff.AsCollision())
            fcln.Grow(ff.Id());
    }
}
}

namespace NRadEngine {
void CPhZone::AdvanceTransientFields()
{
    unsigned __int64 used = applyfs.Used();
    if (used == 0)
        return;
    unsigned __int64 i = used;
    while (i--) {
        SPhApplyForceDataX &d = applyfs[i];
        if (d.frem <= FLT_EPSILON) {
            --used;
            applyfs[i] = applyfs[used];
            continue;
        }
        d.fd.felapseds = CMath::Min(d.fd.felapseds, elapseds);
        d.frem -= d.fd.felapseds;
        if (d.fd.flags.True(0x20)) {
            const float t = 1.0f - d.frem / d.foes;
            d.fd.to.c = C3Vector::Lerp(t, d.fd.from.c, d.foto.c);
            d.fd.to.r = CMath::Lerp(t, d.fd.from.r, d.foto.r);
        }
    }
    applyfs.SetUsed(used, 0);
}
}

namespace NRadEngine {
void CPhZone::PrepareStaticMultibodies() {
    unsigned __int64 base = 0;
    for (CPhId id = bstamul; id.id != 0xffffffff; ) {
        CPhBody &body = bodies[id.id];
        body.smbbase_ = base;
        base += body.data.geo.full->subbodies.Used() - 1;
        id = body.next;
    }
}
}

namespace NRadEngine {
void CPhZone::PrepareBodyTables()
{
    const unsigned __int64 count = bodies.LiveCount();
    if (count == 0)
        return;
    actv.AllocTemp(stackalloc, count);
    earl.AllocTemp(stackalloc, count);
    slep.AllocTemp(stackalloc, count);
    effs.AllocTemp(stackalloc, count);
    effr.AllocTemp(stackalloc, count);
    effh.AllocTemp(stackalloc, count);
    dsec.AllocTemp(stackalloc, count);
    atch.AllocTemp(stackalloc, count);
    extf.AllocTemp(stackalloc, count);
}
}

namespace NRadEngine {
inline void CPhZone::PrepareCompoundTables()
{
    const unsigned __int64 cmpcount = compounds.LiveCount();
    if (cmpcount) {
        rcmp.AllocTemp(stackalloc, cmpcount);
        effc.AllocTemp(stackalloc, cmpcount);
    }
}
}

namespace NRadEngine {
inline void CPhZone::PrepareFieldTables()
{
    const unsigned __int64 fldcount = forcefields.LiveCount();
    if (fldcount) {
        ffld.AllocTemp(stackalloc, fldcount);
        fcln.AllocTemp(stackalloc, fldcount);
    }
}
}

namespace NRadEngine {
static inline void FreeTempIDs(CSimpleTable<CPhId> &ids, CStackAllocator &stack)
{
    stack.FreeAligned(ids.data);
    ids.allocator = nullptr;
    ids.data = nullptr;
    ids.n = 0;
    ids.max = 0;
}

void CPhZone::ReleaseIDTables()
{
    FreeTempIDs(ffld, stackalloc);
    FreeTempIDs(fcln, stackalloc);
    FreeTempIDs(effc, stackalloc);
    FreeTempIDs(rcmp, stackalloc);
    FreeTempIDs(extf, stackalloc);
    FreeTempIDs(atch, stackalloc);
    FreeTempIDs(dsec, stackalloc);
    FreeTempIDs(effh, stackalloc);
    FreeTempIDs(effr, stackalloc);
    FreeTempIDs(effs, stackalloc);
    FreeTempIDs(slep, stackalloc);
    FreeTempIDs(earl, stackalloc);
    FreeTempIDs(actv, stackalloc);
}
}

namespace NRadEngine {
inline void CPhZone::EvaluateForExtremeRecovery(CPhBody &body, unsigned __int64 &oldest)
{
    if (body.data.flags2.True(0x2000000) && !body.EarlyFailure() && body.Collides()) {
        RAD_ASSERT(body.DynamicMode() && body.Asleep() == false && body.EffectBody() == false);
        unsigned __int64 lasttime = body.smbbase_;
        if (lasttime == (unsigned __int64)-1)
            lasttime = 0;
        RAD_ASSERT(lasttime < beats);
        if (beats - lasttime >= 20 && lasttime < oldest) {
            oldest = lasttime;
            xrecover_ = body.Target();
        }
    }
}
}

namespace NRadEngine {
void SExtremeQuery::Triangle(const CPhBody &body, unsigned short t)
{
    if (found || !zone->EvaluateBodiesCanCollide(*sbdy, body, 0xffff))
        return;
    const SPhGeoFull &full = body.Geo().Full();
    const CPhTriangle &tri = full.triangles[t];
    const C3Vector &t0 = body.Particles()[tri.p0].p;
    const C3Vector &t1 = body.Particles()[tri.p1].p;
    const C3Vector &t2 = body.Particles()[tri.p2].p;
    C3Vector nrm(false);
    C3Vector ponp(false);
    for (unsigned int i = 0; i < bedgesn; ++i) {
        const CPhEdge &edge = (*edges)[i];
        const C3Vector &e0 = (*partps)[edge.p0].p;
        const C3Vector &e1 = (*partps)[edge.p1].p;
        float toc;
        __int64 planeside;
        if (CGeoMath::TriangleCollision(e0, e1, 1e-4f, t0, t1, t2, ponp, nrm, toc, planeside, 1))
            found = 1;
    }
}
}

namespace NRadEngine {
void CPhZone::ExtremeRecovery()
{
    CPhBody * body = xrecover_.ResolveBody();
    if (!body)
        return;
    body->smbbase_ = beats;
    if ((body->data.flags0.flags[0] & 0x2000000c) != 0 || body->Asleep())
        return;
    SExtremeQuery query;
    query.zone = this;
    query.sbdy = body;
    query.edges = &body->data.geo.full->edges;
    query.partps = &body->particles;
    query.bedgesn = body->data.geo.full->bedgesn;
    query.found = 0;
    TriangleQuery(body->Hull(0xffff), query, eQueryStatic, 0, 0);
    if (query.found)
        body->SetWarped(1, 0);
}
}

namespace NRadEngine {
unsigned int CPhZone::AddToClassifiedTable(CPhBody &body, CSimpleTable<CPhId> &table)
{
    RAD_ASSERT(body.Active() && body.DynamicMode());
    RAD_ASSERT(table[i] != uint32(body.Id()));
    if (IsLocked() && body.actvt_ != beats) {
        body.actvt_ = beats;
        body.actvi_ = table.Used();
        table.Grow(body.Id());
        return 1;
    }
    return 0;
}
}

namespace NRadEngine {
inline unsigned int CPhZone::CanBeDependent(const CPhBody &body) const
{
    return body.DynamicMode() && (querym_ != eTemplateQuery || body.qboi_);
}

void CPhZone::AddToIndependentSubset(unsigned int irbi, unsigned int iref, float toc)
{
    if (iref & 0x80000000) {
        SPhEdgeDeltaParms &e = narrow->ceprm[iref & 0x7fffffff];
        if (CanBeDependent(*e.ebody)) {
            if (e.esoft) {
                if (e.ep0x->rtag == rtag_)
                    RemoveFromIndependentSubset(e.ep0x->crfi);
                if (e.ep1x->rtag == rtag_)
                    RemoveFromIndependentSubset(e.ep1x->crfi);
            } else if (e.ebody->rctag_ == rtag_) {
                RemoveFromIndependentSubset(e.ebody->rcrfi_);
            }
        }
        if (CanBeDependent(*e.fbody)) {
            if (e.fsoft) {
                if (e.fp0x->rtag == rtag_)
                    RemoveFromIndependentSubset(e.fp0x->crfi);
                if (e.fp1x->rtag == rtag_)
                    RemoveFromIndependentSubset(e.fp1x->crfi);
            } else if (e.fbody->rctag_ == rtag_) {
                RemoveFromIndependentSubset(e.fbody->rcrfi_);
            }
        }
        if (CanBeDependent(*e.ebody)) {
            if (e.esoft) {
                e.ep0x->rtag = e.ep1x->rtag = rtag_;
                e.ep0x->crfi = e.ep1x->crfi = (unsigned int)ccsub_.Used();
                e.ep0x->crft = e.ep1x->crft = toc;
            } else {
                e.ebody->rctag_ = rtag_;
                e.ebody->rcrfi_ = (unsigned int)ccsub_.Used();
                e.ebody->rcrft_ = toc;
            }
        }
        if (CanBeDependent(*e.fbody)) {
            if (e.fsoft) {
                e.fp0x->rtag = e.fp1x->rtag = rtag_;
                e.fp0x->crfi = e.fp1x->crfi = (unsigned int)ccsub_.Used();
                e.fp0x->crft = e.fp1x->crft = toc;
            } else {
                e.fbody->rctag_ = rtag_;
                e.fbody->rcrfi_ = (unsigned int)ccsub_.Used();
                e.fbody->rcrft_ = toc;
            }
        }
    } else {
        SPhDeltaParms &p = narrow->cpprm[iref];
        if (CanBeDependent(*p.pbody)) {
            if (p.psoft) {
                if (p.ptx->rtag == rtag_)
                    RemoveFromIndependentSubset(p.ptx->crfi);
            } else if (p.pbody->rctag_ == rtag_) {
                RemoveFromIndependentSubset(p.pbody->rcrfi_);
            }
        }
        if (CanBeDependent(*p.tbody)) {
            if (p.tsoft) {
                if (p.t0x->rtag == rtag_)
                    RemoveFromIndependentSubset(p.t0x->crfi);
                if (p.t1x->rtag == rtag_)
                    RemoveFromIndependentSubset(p.t1x->crfi);
                if (p.t2x->rtag == rtag_)
                    RemoveFromIndependentSubset(p.t2x->crfi);
            } else if (p.tbody->rctag_ == rtag_) {
                RemoveFromIndependentSubset(p.tbody->rcrfi_);
            }
        }
        if (CanBeDependent(*p.pbody)) {
            if (p.psoft) {
                p.ptx->rtag = rtag_;
                p.ptx->crfi = (unsigned int)ccsub_.Used();
                p.ptx->crft = toc;
            } else {
                p.pbody->rctag_ = rtag_;
                p.pbody->rcrfi_ = (unsigned int)ccsub_.Used();
                p.pbody->rcrft_ = toc;
            }
        }
        if (CanBeDependent(*p.tbody)) {
            if (p.tsoft) {
                p.t0x->rtag = p.t1x->rtag = p.t2x->rtag = rtag_;
                p.t0x->crfi = p.t1x->crfi = p.t2x->crfi = (unsigned int)ccsub_.Used();
                p.t0x->crft = p.t1x->crft = p.t2x->crft = toc;
            } else {
                p.tbody->rctag_ = rtag_;
                p.tbody->rcrfi_ = (unsigned int)ccsub_.Used();
                p.tbody->rcrft_ = toc;
            }
        }
    }
    ccrbi_.Grow(irbi);
    ccsub_.Grow(iref);
}
}

namespace NRadEngine {
void CPhZone::RemoveFromIndependentSubset(unsigned int ci)
{
    unsigned int iref = ccsub_[ci];
    unsigned int irbi = ccrbi_[ci];
    if (iref & 0x80000000) {
        SPhEdgeDeltaParms &e = narrow->ceprm[iref & 0x7fffffff];
        if (e.ep0x)
            e.ep0x->rtag = 0;
        if (e.ep1x)
            e.ep1x->rtag = 0;
        if (e.fp0x)
            e.fp0x->rtag = 0;
        if (e.fp1x)
            e.fp1x->rtag = 0;
        e.ebody->rctag_ = e.fbody->rctag_ = 0;
    } else {
        SPhDeltaParms &p = narrow->cpprm[iref];
        if (p.ptx)
            p.ptx->rtag = 0;
        if (p.t0x)
            p.t0x->rtag = 0;
        if (p.t1x)
            p.t1x->rtag = 0;
        if (p.t2x)
            p.t2x->rtag = 0;
        p.pbody->rctag_ = p.tbody->rctag_ = 0;
    }
    const unsigned int lasti = (unsigned int)ccsub_.Used() - 1;
    if (ci < lasti) {
        iref = ccsub_[lasti];
        irbi = ccrbi_[lasti];
        if (iref & 0x80000000) {
            SPhEdgeDeltaParms &e = narrow->ceprm[iref & 0x7fffffff];
            if (CanBeDependent(*e.ebody)) {
                if (!e.esoft) {
                    if (e.ebody->rcrfi_ == lasti)
                        e.ebody->rcrfi_ = ci;
                } else {
                    e.ep0x->crfi = e.ep1x->crfi = ci;
                }
            }
            if (CanBeDependent(*e.fbody)) {
                if (!e.fsoft) {
                    if (e.fbody->rcrfi_ == lasti)
                        e.fbody->rcrfi_ = ci;
                } else {
                    e.fp0x->crfi = e.fp1x->crfi = ci;
                }
            }
        } else {
            SPhDeltaParms &p = narrow->cpprm[iref];
            if (CanBeDependent(*p.pbody)) {
                if (!p.psoft) {
                    if (p.pbody->rcrfi_ == lasti)
                        p.pbody->rcrfi_ = ci;
                } else {
                    p.ptx->crfi = ci;
                }
            }
            if (CanBeDependent(*p.tbody)) {
                if (!p.tsoft) {
                    if (p.tbody->rcrfi_ == lasti)
                        p.tbody->rcrfi_ = ci;
                } else {
                    p.t0x->crfi = p.t1x->crfi = p.t2x->crfi = ci;
                }
            }
        }
        ccsub_[ci] = iref;
        ccrbi_[ci] = irbi;
    }
    ccsub_.RemoveLast();
    ccrbi_.RemoveLast();
}
}

namespace NRadEngine {
void CPhZone::UpdatePerformanceActivation()
{
    if (!PerformanceActivation())
        return;
    CPhId softmodify[33];
    const unsigned int fastenough = steptime < 33000;
    const unsigned __int64 softmax = fastenough ? 8 : 32;
    unsigned __int64 softmodused = 0;
    float softdist[33];
    CPhId blist[] = { sofeffe, earfail };
    for (unsigned __int64 lidx = 0; lidx < 2; ++lidx) {
        for (CPhId iter = blist[lidx]; iter != 0xffffffff; iter = bodies[iter].next) {
            CPhBody &body = bodies[iter];
            if (fastenough && body.perfenable == 1.0f)
                continue;
            float dist = (campos - body.comp).SquaredMag();
            if (dist < 25.0f) {
                body.perfenable = CMath::Min(1.0f, body.perfenable + 0.2f);
                continue;
            }
            if (!fastenough && body.perfenable <= -0.2f)
                continue;
            unsigned __int64 cur = softmodused;
            softmodify[cur] = iter;
            softdist[cur] = dist;
            if (softmodused < softmax)
                ++softmodused;
            while (cur > 0) {
                if (fastenough ? softdist[cur] < softdist[cur - 1] : softdist[cur] > softdist[cur - 1])
                {
                    swap(softmodify[cur], softmodify[cur - 1]);
                    swap(softdist[cur], softdist[cur - 1]);
                    --cur;
                }
                else
                    break;
            }
        }
    }
    for (unsigned __int64 i = 0; i < softmodused; ++i) {
        CPhBody &body = bodies[softmodify[i]];
        body.perfenable = fastenough ? CMath::Min(1.0f, body.perfenable + 0.1f) : CMath::Max(-0.2f, body.perfenable - 0.1f);
        if (body.perfenable <= -0.2f)
            body.SetSkinningRecovery();
    }
    for (unsigned __int64 i = 0; i < skeletons.Used(); ++i) {
        CPhSkeleton &skel = skeletons[i];
        if (!skel.Alive() || skel.data.type != 1)
            continue;
        unsigned int hasbodies = 0;
        for (unsigned __int64 bidx = 0; bidx < skel.bodies.Used(); ++bidx) {
            CPhBody *b = skel.bodies[bidx].ResolveBody();
            if (b && (b->EarlyFailure() || b->SoftEffect()) && !b->HitDetectionBody())
                hasbodies = hasbodies || b->perfenable > -0.2f;
        }
        for (unsigned __int64 fidx = 0; fidx < skel.fields.Used(); ++fidx) {
            CPhForceField *f = skel.fields[fidx].ResolveForceField();
            if (f && f->ResolveAsCollision())
                f->opts.disabledforperformance = !hasbodies;
        }
    }
}
}

namespace NRadEngine {

void CPhZone::CollectClassifiedBodies()
{
    CSimpleTable<CPhId> *tables[] = { &actv, &earl };
    CPhId iterstart[] = { dynamic, earfail };
    xrecover_.Reset();
    unsigned __int64 oldest = beats;
    for (unsigned __int64 i = 0; i < 2; ++i) {
        CPhId iter = iterstart[i];
        CSimpleTable<CPhId> &table = *tables[i];
        while (iter != 0xffffffff) {
            CPhBody &body = bodies[iter];
            iter = body.next;
            if (!body.Active())
                continue;
            if (!body.data.Touched() && !BodiesCannotSleep()) {
                body.GoToSleep(1);
            } else {
                body.WakeUp(0);
                if (body.data.Touched())
                    body.ResetMotion();
            }
            body.data.ClearTouched();
            if (!body.Asleep()) {
                if (AddToClassifiedTable(body, table) && i == 0) {
                    if (body.ConstraintsEnabled() && body.attachhosts.Used() && body.AttachmentConstraintStrength() != 0.0f)
                        atch.Grow(body.Id());
                    const CTable<CPhTarget> &constraints = body.ExternalConstraints();
                    for (CPhTarget t : constraints) {
                        if (t.Type() == CPhSkeleton::Type_()) {
                            const CPhSkeleton *s = t.ResolveSkeleton();
                            if (s && s->CPhItem::Active()) {
                                extf.Grow(body.Id());
                                break;
                            }
                        } else if (t.Type() == CPhPinConstraint::Type_()) {
                            const CPhPinConstraint *p = t.ResolvePinConstraint();
                            if (p && p->CPhItem::Active()) {
                                extf.Grow(body.Id());
                                break;
                            }
                        }
                    }
                }
                EvaluateForExtremeRecovery(body, oldest);
            } else {
                slep.Grow(CPhId((unsigned int)i));
            }
            if (body.Collides() && body.EffectCollision())
                dsec.Grow(body.Id());
            body.gsfield_.Reset(&pages1);
        }
    }
}
}

namespace NRadEngine {
void CPhZone::CollectClassifiedCompounds()
{
    for (unsigned __int64 i = 0; i < compounds.Used(); ++i) {
        CPhCompound &comp = compounds[i];
        if (comp.Active() && comp.DynamicMode() && comp.IsRoot()) {
            comp.ResetSimulationStepData();
            comp.GoToSleep();
            if (!comp.Asleep())
                comp.ForceAwake_(0);
            if (!comp.EffectCompound())
                rcmp.Grow(CPhId((unsigned int)i));
            else
                effc.Grow(CPhId((unsigned int)i));
        }
    }
}
}

namespace NRadEngine {
void CPhZone::CollectClassifiedEffectBodies()
{
    CSimpleTable<CPhId> *tables[] = { &effr, &effs, &effh };
    const CPhId iterstart[] = { spheffe, sofeffe, hitdetc };
    for (unsigned __int64 i = 0; i < 3; ++i) {
        CPhId iter = iterstart[i];
        CSimpleTable<CPhId> &table = *tables[i];
        while (iter != 0xffffffff) {
            CPhBody &body = bodies[iter];
            iter = body.next;
            if (!body.Active())
                continue;
            if (body.data.Touched() || body.CannotSleep() || BodiesCannotSleep()) {
                body.ResetMotion();
                body.data.ClearTouched();
            }
            if (body.HitDetectionBody() || body.HasMotion())
                AddToClassifiedTable(body, table);
            if (body.PackedSphereEffect())
                body.sphcands_.Reset(&pages1);
            body.gsfield_.Reset(&pages1);
        }
    }
}
}

namespace NRadEngine {
void SPhBodyIDPTask::Main(unsigned __int64 i) {
    const CSimpleTable<CPhId> *tables[] = {&zone->earl, &zone->effs, &zone->actv, &zone->effr};
    CPhBody *body = 0;
    for (unsigned __int64 t = 0; t < 4; ++t) {
        const unsigned __int64 used = tables[t]->Used();
        if (i < used) {
            body = &zone->bodies[(*tables[t])[i]];
            break;
        }
        i -= used;
    }
    RAD_ASSERT(body != 0);
        if (postsolver)
        body->gsfield_.Reset(&zone->pages1);
    body->Integrate();
    body->DampAndPredict();
}
}

namespace NRadEngine {
inline void SPhBodyRSBTask::Main(unsigned int i) {
    CPhBody *body = &zone->bodies[(*ids)[i]];
    body->RestrictSweptBounds((unsigned int)warn);
}
}

namespace NRadEngine {
void CPhZone::RestrictSweptBounds(unsigned int warn)
{
    SPhBodyRSBTask task = { this, InSoftEffectSolver() ? &effs : InSphereEffectSolver() ? &effr : &actv, warn };
    PhMap(task, task.ids->Used(), 1, "ph|zone|rsb");
}
}

namespace NRadEngine {
inline void CPhZone::IntegrateAndDamp(unsigned int postsolver)
{
    forces = C3Vector(0.0f);
    SPhBodyIDPTask task = { this, postsolver };
    PhMap(task, (postsolver ? 0 : actv.Used() + effr.Used()) + earl.Used() + effs.Used(), 1, "ph|zone|idp");
}
}

namespace NRadEngine {
inline void SPhBodyMotionTask::Main(unsigned int i) {
    CPhBody *body = &zone->bodies[(*ids)[i]];
    body->ProjectMotionConstraints();
    body->GoToTimeT_(zone->TimeRatioInv());
}
}

namespace NRadEngine {
inline void CPhZone::MotionConstraints()
{
    SPhBodyMotionTask task = { this, &actv };
    PhMap(task, actv.Used(), 1, "ph|zone|motion");
}
}

namespace NRadEngine {
void SPhBodyMoveToTimeTask::Main(unsigned int b)
{
    CPhBody &body = zone->bodies[(*idx)[b]];
    if (body.Warped() ? warped : unwarped) {
        if (zone->BodyInRightSolver(body)) {
            for (unsigned __int64 i = 0, used = body.particles.Used(); i < used; ++i) {
                C3Vector &p = body.particles[i].p;
                p = CMath::Lerp(timescale, body.particleqs[i].q, p);
            }
        }
    }
}
}

namespace NRadEngine {
inline void CPhZone::MoveToTime(float ts, unsigned int warped, unsigned int unwarped)
{
    const CSimpleTable<CPhId> &bidx = InSoftEffectSolver() ? effs : actv;
    SPhBodyMoveToTimeTask task = { this, &bidx, ts, (unsigned short)warped, (unsigned short)unwarped };
    PhMap(task, bidx.Used(), 1, "ph|zone|movetotime");
}
}

namespace NRadEngine {
void SPhBodyInternalTask::Main(unsigned int i) {
    CPhBody *body = &zone->bodies[(*ids)[i]];
    RAD_ASSERT(body->PackedSphereEffect() == false);
    if (body->HasInternalConstraints() && zone->BodyInRightSolver(*body) && (zone->InPostSolver() || !body->Skeleton().ResolveSkeleton())) {
        const unsigned __int64 iters = body->Iterations();
        const float iiter = 1.0f / iters;
        const float inviters = inviter * iiter;
        body->BeginSubstep(inviter);
        if (body->InternalConstraintsEnabled()) {
            for (unsigned __int64 k = 0; k < iters; ++k)
                body->ProjectInternalConstraints(inviters);
        }
        if (body->SoftEffect()) {
            body->ProjectFieldConstraints();
            body->ProjectLimitConstraints(inviter);
        }
    }
}
}

namespace NRadEngine {
inline void CPhZone::InternalConstraints(float inviter)
{
    const CSimpleTable<CPhId> &bidx = InSoftEffectSolver() ? effs : actv;
    SPhBodyInternalTask task = { this, &bidx, inviter };
    PhMap(task, bidx.Used(), 1, "ph|zone|intern");
}
}

namespace NRadEngine {
void SPhExtSkeletonTask::SetupProcessing()
{
    const unsigned __int64 used = zone->skeletons.Used();
    if (used == 0)
        return;
    skels->AllocTemp(*zone->StackAllocator(), used);
    for (unsigned __int64 i = 0; i < used; ++i) {
        CPhSkeleton &skel = zone->skeletons[i];
        if (skel.CPhItem::Active() && !skel.Sleeping() && skel.SkinnedFull())
            skels->Grow(&skel);
    }
}
}

namespace NRadEngine {
void SPhExtSkeletonTask::Main(unsigned int idx) {
    CPhSkeleton &skel = *(*skels)[idx];
    unsigned __int64 jiters = skel.data.joints.GetLast().iterations;
    if (skel.data.type == 1 || zone->iter_ >= zone->itercount_ - jiters || jiters == 0) {
        switch (mode) {
        case 0:
            if (skel.data.type != 1)
                skel.ProjectConstraints(inviter);
            break;
        case 1:
            if (skel.data.type == 1)
                skel.ProjectConstraints(inviter);
            break;
        case 2:
            if (skel.flags.True(1) && skel.data.type == 1 && skel.flags.True(1 << 14) &&
                (skel.flags.Flags() & 0x80040) != 0x80040)
                skel.ApplySoftSkinCorrection();
            break;
        }
    }
}
}

namespace NRadEngine {
inline void SPhPinTask::Main(unsigned int i) {
    CPhPinConstraint &pin = zone->pins[i];
    if (pin.Active())
        pin.Apply(inviter);
}
}

namespace NRadEngine {
void CPhZone::ExternalConstraints(float inviter)
{
    volatile RAD_LONG skelindex = 0;
    CSimpleTable<CPhSkeleton *> skeletons_;
    SPhExtSkeletonTask skeltask = { this, &skeletons_, inviter, 0 };
    skeltask.SetupProcessing();
    PhMapAsync(skeltask, &intgroup, &skelindex, skeletons_.Used(), 1, "ph|zone|skeleton");
    volatile RAD_LONG pinindex = 0;
    SPhPinTask pintask = { this, inviter };
    PhMapAsync(pintask, &intgroup, &pinindex, pins.Used(), 1, "ph|zone|pinconstr");
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&intgroup, eTaskGroupSyncGroupOnly, "[CPhZone::ExternalConstraints]");
    if (skeletons_.Used())
        skeletons_.FreeTemp();
}
}

namespace NRadEngine {
inline void SPhBodyCompoundTask::Main(unsigned int i) {
    CPhCompound &comp = zone->compounds[zone->rcmp[i]];
    if (comp.Active() && !comp.Asleep()) {
        if ((comp.LocalMode() && mode == 1) || (!comp.LocalMode() && mode == 0))
            comp.ProjectInternalConstraints(inviter);
    }
}
}

namespace NRadEngine {
void CPhZone::FullInternalConstraints(float inviter)
{
    volatile RAD_LONG skelindex = 0;
    CSimpleTable<CPhSkeleton *> skeletons_;
    SPhExtSkeletonTask skeltask = { this, &skeletons_, inviter, 1 };
    skeltask.SetupProcessing();
    PhMapAsync(skeltask, &intgroup, &skelindex, skeletons_.Used(), 1, "ph|zone|skeleton");
    volatile RAD_LONG bodindex = 0;
    const CSimpleTable<CPhId> &bidx = InSoftEffectSolver() ? effs : actv;
    SPhBodyInternalTask task = { this, &bidx, inviter };
    PhMapAsync(task, &intgroup, &bodindex, bidx.Used(), 1, "ph|zone|internfull");
    SPhBodyCompoundTask ctask = { this, inviter, 0 };
    PhMap(ctask, rcmp.Used(), 1, "ph|zone|comp_intern");
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&intgroup, eTaskGroupSyncGroupOnly, "[CPhZone::FullInternalConstraints]");
    if (skeletons_.Used())
        skeletons_.FreeTemp();
}
}

namespace NRadEngine {
inline void SPhRigidBodyCOMsTask::Main(unsigned int i) {
    CPhBody *body = &zone->bodies[(*ids)[i]];
    if (zone->BodyInRightSolver(*body) && body->RigidCollision() != 0.0f && body->PolarizationK() != 1.0f)
        body->UpdateCachedMassProperties(0, 1, 0);
}
}

namespace NRadEngine {
void CPhZone::UpdateRigidCOMs()
{
    if (RigidCollisionsDisabled())
        return;
    const CSimpleTable<CPhId> &bidx = InSoftEffectSolver() ? effs : actv;
    SPhRigidBodyCOMsTask task = { this, &bidx };
    PhMap(task, bidx.Used(), 1, "ph|zone|mass_props");
}
}

namespace NRadEngine {
inline void CPhZone::CompoundConstraints(float inviter, unsigned int mode)
{
    SPhBodyCompoundTask task = { this, inviter, mode };
    PhMap(task, rcmp.Used(), 1, "ph|zone|comp_intern");
}
}

namespace NRadEngine {
void SPhFinalizeAccumTask::Main(unsigned int i) {
    CPhBody *body = &zone->bodies[(*ids)[i]];
    float max2 = 0.0f;
    for (unsigned __int64 pidx = 0; pidx < body->NumParticles(); ++pidx) {
        CPhParticleX &px = body->pclextras[pidx];
        if (px.pan != 0.0f) {
            CPhParticle &pt = body->particles[pidx];
            const C3Vector delta = px.pa / px.pan;
            pt.p += delta;
            max2 = CMath::Max(max2, delta.SquaredMag());
        }
        px.pan = 0.0f;
        px.pa = C3Vector(0.0f);
    }
    body->intmotion = CMath::Max(body->intmotion, CMath::Sqrt(max2));
}
}

namespace NRadEngine {
void CPhZone::SoftSkinCorrection()
{
    CSimpleTable<CPhSkeleton *> skeletons_;
    SPhExtSkeletonTask skeltask = { this, &skeletons_, 0.0f, 2 };
    skeltask.SetupProcessing();
    PhMap(skeltask, skeletons_.Used(), 1, "ph|zone|softskincorr");
    if (skeletons_.Used())
        skeletons_.FreeTemp();
}
}

namespace NRadEngine {

void CPhZone::InternalExternalConstraintsFU(float inviter)
{
    CustomExternalConstraints(inviter, SPhCustomConstraintEventRecord::eBeforeInternalConstraints);
    FullInternalConstraints(inviter);
    CustomExternalConstraints(inviter, SPhCustomConstraintEventRecord::eBeforeExternalConstraints);
    CompoundConstraints(inviter, 1);
    if (extf.Used()) {
        ExternalConstraints(inviter);
        SPhFinalizeAccumTask task = { this, &extf };
        PhMap(task, extf.Used(), 1, "ph|zone|finpartaccum");
    }
    SoftSkinCorrection();
    ProjectHostAttachmentConstraints(inviter);
    ProjectHardInternalExternalConstraints(inviter);
    MoveToTime(TimeRatio(), 1, 0);
    UpdateRigidCOMs();
    CustomExternalConstraints(inviter, SPhCustomConstraintEventRecord::eBeforeCollision);
}
}

namespace NRadEngine {
void CPhZone::InternalExternalConstraintsEF(float inviter)
{
    InternalConstraints(inviter);
    ProjectHardInternalExternalConstraints(inviter);
    UpdateRigidCOMs();
}
}

namespace NRadEngine {
inline void CPhZone::InternalExternalConstraints(float inviter)
{
    if (InFullSolver())
        InternalExternalConstraintsFU(inviter);
    else
        InternalExternalConstraintsEF(inviter);
}
}

namespace NRadEngine {
inline void CPhZone::CustomExternalConstraints(float inviter, SPhCustomConstraintEventRecord::EType type)
{
    SPhCustomConstraintEventRecord().Send(type, Id(), inviter);
}
}

namespace NRadEngine {
void SPhHitDetectionBodyTask::Main(unsigned int i) {
    CPhBody *body = &zone->bodies[(*bidx)[i]];
    RAD_ASSERT(body->HitDetectionBody());
    RAD_ASSERT(body->EarlyFailure() == false);
    body->ProjectSimpleSkinConstraints();
    body->dop = body->Hull_(0xffff);
    body->pdop = body->dop;
    body->qdop = body->pdop;
}
}

namespace NRadEngine {
inline void CPhZone::HitDetectionBodyConstraints()
{
    SPhHitDetectionBodyTask task = { this, &effh };
    PhMap(task, task.bidx->Used(), 1, "ph|zone|hit_intern");
}
}

namespace NRadEngine {
void CPhZone::EffectBodiesConstraints(float inviter)
{
    InternalConstraints(inviter);
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&effgroup, eTaskGroupSyncGroupOnly, "[CPhZone::EffectBodiesConstraints]");
    StepFields();
}
}

namespace NRadEngine {
inline void SPhEvaluateCandSphereEffectTask::Main(unsigned int i) { cands->Get(i).Evaluate(); }
inline void SPhProjectCandSphereEffectTask::Main(unsigned int i) { cands->Get(i).Project(events); }
inline void SPhSphereEffectStepTask::Main(unsigned int i) { zone->bodies[zone->effr[i]].EffectSphereStep(); }
}

namespace NRadEngine {
void SPhFieldStepTask::Main(unsigned int i) {
    SPhFieldCand *field = &z->gsfields.Get(i);
    field->frameto.T() = CMath::Lerp(t, field->framefrom.T(), field->frameto.T());
    field->frameto.R() = CQuaternion::Slerp(t, field->framefrom.R(), field->frameto.R());
    field->invframedelta = CTransfQ::Combine(field->frameto.Inverse(), field->framefrom);
    field->from.c = CMath::Lerp(t, field->fromprev, field->from.c);
    field->to.c = CMath::Lerp(t, field->toprev, field->to.c);
    field->UpdateCachedData();
}
}

namespace NRadEngine {
void CPhZone::SphereEffectCollisions()
{
    pages0.Reset(0x1000);
    volatile RAD_LONG index[65];
    for (unsigned __int64 i = 0; i < gspasscount; ++i) {
        if (i == 64) {
            CPhPagedTableAccess<CPhSphereCollCand> access(sphcands[i]);
            while (access.Next())
                access.Current().Evaluate();
        } else {
            SPhEvaluateCandSphereEffectTask task = { &sphcands[i] };
            PhMapAsync(task, &effgroup, &index[i], task.cands->Used(), 1, "ph|zone|effr_eval");
        }
        if (opts1.emergency1 && i < 64) {
            CThreadData<CTaskKernel, 0> kernel;
            kernel->SyncOnGroup(&effgroup, eTaskGroupSyncGroupOnly, "[CPhZone::SphereEffectCollisions]");
        }
    }
    if (!opts1.emergency1) {
        CThreadData<CTaskKernel, 0> kernel;
        kernel->SyncOnGroup(&effgroup, eTaskGroupSyncGroupOnly, "[CPhZone::SphereEffectCollisions]");
    }
}
}

namespace NRadEngine {
inline void CPhZone::SphereEffectFullCollisions()
{
    SphereEffectCollisions();
}
}

namespace NRadEngine {
void CPhZone::SphereEffectContactSolver()
{
    for (unsigned __int64 i = 0; i < 3; ++i) {
        const unsigned int events = 1;
        SPhProjectCandSphereEffectTask task = { &sphcands[0], events };
        PhMap(task, task.cands->Used(), 1, "ph|zone|effr_project_spawn");
        CThreadData<CTaskKernel, 0> kernel;
        kernel->SyncOnGroup(&effgroup, eTaskGroupSyncGroupOnly, "[CPhZone::SphereEffectContactSolver]");
        if (gspasscount == 64) {
            CPhPagedTableAccess<CPhSphereCollCand> access(sphcands[64]);
            while (access.Next())
                access.Current().Project(events);
        }
    }
}
}

namespace NRadEngine {
inline void CPhZone::SphereEffectStep()
{
    SPhSphereEffectStepTask task = { this };
    PhMap(task, effr.Used(), 1, "ph|zone|effr_stp");
}
}

namespace NRadEngine {
void CPhZone::StepFields()
{
    if (iter_ + 1 == itercount_ || SubstepsDisabled())
        return;
    SPhFieldStepTask task;
    task.z = this;
    task.t = (iter_ + 2.0f) / (iter_ + 1.0f);
    PhMap(task, gsfields.Used(), 1, "ph|zone|step_fields");
}
}

namespace NRadEngine {
inline void CPhZone::SphereEffectStepFields()
{
    StepFields();
}
}

namespace NRadEngine {
inline void SPhEffectMotionTask::Main(unsigned int i) {
    CPhBody &body = zone->bodies[(*bidx)[i]];
    body.ProjectMotionConstraints();
}
}

namespace NRadEngine {
void CPhZone::EffectBodiesMotionClip(const CSimpleTable<CPhId> *bidx)
{
    SPhEffectMotionTask task;
    task.zone = this;
    task.bidx = bidx;
    PhMap(task, bidx->Used(), 1, "ph|zone|eff_motion");
}
}
namespace NRadEngine {
void CPhZone::EffectBodiesMotionClip()
{
    if (InSphereEffectSolver())
        EffectBodiesMotionClip(&effr);
    else
        EffectBodiesMotionClip(&effs);
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&effgroup, eTaskGroupSyncGroupOnly, "[CPhZone::EffectBodiesMotionClip]");
}
}

namespace NRadEngine {
unsigned int CPhZone::EvaluateRayCanCollide(SPhQueryCollisionRequest &req, const CPhBody &body)
{
    if (!body.Active() || !body.QueryCollision())
        return 0;
    const CFlagsT<unsigned int, 1> *btype;
    const CFlagsT<unsigned int, 1> *rtype;
    const CFlagsT<unsigned int, 1> *bmask;
    const CFlagsT<unsigned int, 1> *rmask;
    if (body.BodySet() == req.bodyset && body.BodySet()) {
        btype = &body.BodySetColType();
        rtype = &req.bsettype;
        bmask = &body.BodySetColExclude();
        rmask = &req.bsetmask;
    } else {
        btype = &body.BodyType();
        rtype = &req.bodytype;
        bmask = &body.ColExclude();
        rmask = &req.bodymask;
    }
    return CGeoMath::Interferes(*btype, *rtype, *bmask, *rmask);
}
}

namespace NRadEngine {
unsigned int CPhZone::EvaluateBodiesCanCollide(const CPhBody &ba, const CPhBody &bb, unsigned short ssb)
{
    if (!ba.Active() || !bb.Active())
        return 0;
    if (ba.DynamicMode() && bb.DynamicMode() && (ba.EarlyFailure() || bb.EarlyFailure()))
        return 0;
    CPhCompound *root = ba.Root();
    if (root && root == bb.Root())
        return 0;
    const unsigned int qa = ba.QueryBodyOfInterest();
    const unsigned int sa = ba.StaticMode();
    const unsigned int ea = ba.EffectBody();
    const unsigned int da = !qa && !sa && !ea;
    const unsigned int qb = bb.QueryBodyOfInterest();
    const unsigned int sb = bb.StaticMode();
    const unsigned int eb = bb.EffectBody();
    const unsigned int db = !qb && !sb && !eb;
    if (querym_ == eNoQuery) {
        if (!ba.Collides() || !bb.Collides())
            return 0;
    } else if (qa == qb || (qa && ba.qreci_ == 0xffffffffffffffff) || (qb && bb.qreci_ == 0xffffffffffffffff)) {
        return 0;
    }
    if ((qa && !bb.QueryCollision()) || (qb && !ba.QueryCollision()) || (sa && !bb.StaticCollision()) || (sb && !ba.StaticCollision()) ||
        (ea && !bb.EffectCollision()) || (eb && !ba.EffectCollision()) || (da && !bb.DynamicCollision()) || (db && !ba.DynamicCollision()))
        return 0;
    if (qa && (bb.PackedSphereEffect() || bb.SoftEffect()))
        return 0;
    if (qb && (ba.PackedSphereEffect() || ba.SoftEffect()))
        return 0;
    const CFlagsT<unsigned int, 1> *atype;
    const CFlagsT<unsigned int, 1> *btype;
    const CFlagsT<unsigned int, 1> *amask;
    const CFlagsT<unsigned int, 1> *bmask;
    if (ba.BodySet() == bb.BodySet() && ba.BodySet()) {
        if (ba.data.flags2.True(0x8000000) || bb.data.flags2.True(0x8000000))
            return 0;
        atype = &ba.BodySetColType();
        btype = &bb.BodySetColType();
        amask = &ba.BodySetColExclude();
        bmask = &bb.BodySetColExclude();
    } else {
        atype = &ba.BodyType();
        btype = &bb.BodyType();
        amask = &ba.ColExclude();
        bmask = &bb.ColExclude();
    }
    if (!CGeoMath::Interferes(*atype, *btype, *amask, *bmask))
        return 0;
    if (HasExclusionRecord(ba.Target(), bb.Target()))
        return 0;
    if (bodyfail.HasPair(ba.Target(), bb.Target(), ssb))
        return 0;
    return 1;
}
}

namespace NRadEngine {
unsigned int CPhZone::EvaluateCanForceField(const SPhApplyForceData &data, const CPhBody &body, unsigned int collision)
{
    if (!body.Active() || !(collision ? body.ForceFieldCollision() : body.FeelsForceFields()))
        return 0;
    if (body.StaticMode() && (data.flags.False(4) || data.flags.True(0x10)))
        return 0;
    if (body.DynamicMode() && !body.EffectBody() && data.flags.False(2))
        return 0;
    if (data.flags.True(0x100) && (body.EarlyFailure() || body.SoftEffect()))
        return 0;
    if (body.DynamicMode() && body.EffectBody() && data.flags.False(8))
        return 0;
    const CFlagsT<unsigned int, 1> *btype;
    const CFlagsT<unsigned int, 1> *ftype;
    const CFlagsT<unsigned int, 1> *bmask;
    const CFlagsT<unsigned int, 1> *fmask;
    if (body.BodySet() == data.fieldset && body.BodySet()) {
        btype = &body.BodySetColType();
        ftype = &data.setfieldtype;
        bmask = &body.BodySetColExclude();
        fmask = &data.setfieldmask;
    } else {
        btype = &body.BodyType();
        ftype = &data.fieldtype;
        bmask = &body.ColExclude();
        fmask = &data.fieldmask;
    }
    if (!CGeoMath::Interferes(*btype, *ftype, *bmask, *fmask))
        return 0;
    return 1;
}
}

namespace NRadEngine {
void CPhZone::PrepareCollisionSet()
{
    const unsigned __int64 used = narrow->colls.Used() + narrow->eclls.Used();
    if (used == 0)
        return;
    ccref_.AllocTemp(stackalloc, used);
    cctoc_.AllocTemp(stackalloc, used);
    ccsub_.AllocTemp(stackalloc, used);
    ccrbi_.AllocTemp(stackalloc, used);
    ccref_.SetUsed(used);
    cctoc_.SetUsed(used);
    for (unsigned __int64 i = 0; i < narrow->colls.Used(); ++i)
        ccref_[i] = (unsigned int)i;
    const unsigned __int64 ebase = narrow->colls.Used();
    for (unsigned __int64 i = ebase; i < used; ++i) {
        const unsigned int iref = (unsigned int)(i - ebase) | 0x80000000;
        ccref_[i] = iref;
    }
}
}

namespace NRadEngine {
void CPhZone::ReleaseCollisionSet()
{
    const unsigned __int64 used = narrow->colls.Used() + narrow->eclls.Used();
    if (used == 0)
        return;
    ccrbi_.FreeTemp(stackalloc);
    ccsub_.FreeTemp(stackalloc);
    cctoc_.FreeTemp(stackalloc);
    ccref_.FreeTemp(stackalloc);
}
}

namespace NRadEngine {
void SPhEvalCollisionsTask::Main(unsigned int i) {
    const unsigned int iref = zone->ccref_[i];
    if (iref & 0x80000000) {
        SPhEdgeDeltaParms &e = zone->narrow->ceprm[iref & ~0x80000000];
        if (zone->MustEval(e))
            zone->cctoc_[i] = CPhBody::EvaluateCollision(e);
        else
            zone->cctoc_[i] = HUGE_VALF;
    } else {
        SPhDeltaParms &p = zone->narrow->cpprm[iref];
        if (zone->MustEval(p))
            zone->cctoc_[i] = CPhBody::EvaluateCollision(p);
        else
            zone->cctoc_[i] = HUGE_VALF;
    }
}
}

namespace NRadEngine {
inline void CPhZone::EvaluateCollisionSet(unsigned int warn, unsigned int reset)
{
    (void)warn;
    const unsigned __int64 used = ccref_.Used();
    if (used == 0)
        return;
    if (reset)
        SetPTagReset();
    SPhEvalCollisionsTask task = { this };
    PhMap(task, used, 4, "ph|zone|eval_coll_set");
}
}

namespace NRadEngine {
void CPhZone::GenerateIndependentSet()
{
    ccsub_.RemoveAll();
    ccrbi_.RemoveAll();
    const unsigned __int64 used = ccref_.Used();
    if (used == 0)
        return;
    NextRTag();
    for (unsigned __int64 i = 0; i < used; ++i) {
#ifdef LEQ_ANDROID
        if (i + 8 < used) {  // the records of a pair are 500 bytes and lie anywhere: most of the time of this loop was waiting for memory
            const unsigned int ahead = ccref_[i + 8];
            const char *r = ahead & 0x80000000 ? (const char *)&narrow->ceprm[ahead & 0x7fffffff] : (const char *)&narrow->cpprm[ahead];
            __builtin_prefetch(r);
            __builtin_prefetch(r + 64);
        }
#endif
        const float toc = cctoc_[i];
        if (toc == HUGE_VALF) {
            ccref_[i] = 0xffffffff;
        } else {
            const unsigned int iref = ccref_[i];
            float bound;
            if (iref & 0x80000000) {
                const SPhEdgeDeltaParms &e = narrow->ceprm[iref & 0x7fffffff];
                bound = e.LowestTimeBound(rtag_);
            } else {
                const SPhDeltaParms &p = narrow->cpprm[iref];
                bound = p.LowestTimeBound(rtag_);
            }
            if (toc < bound)
                AddToIndependentSubset((unsigned int)i, iref, toc);
        }
    }
    for (unsigned __int64 i = 0; i < ccrbi_.Used(); ++i)
        ccref_[ccrbi_[i]] = 0xffffffff;
    unsigned __int64 i = ccref_.Used();
    while (i > 0) {
        --i;
        if (ccref_[i] == 0xffffffff) {
            const unsigned __int64 last = ccref_.Used() - 1;
            if (i < last)
                ccref_[i] = ccref_[last];
            ccref_.RemoveLast();
            cctoc_.RemoveLast();
        }
    }
    ccrbi_.RemoveAll();
}
}

namespace NRadEngine {
inline void SPhResCollisionsTask::Main(unsigned int i) {
    const unsigned int iref = zone->ccsub_[i];
    if (iref & 0x80000000) {
        CPhCtEdgeCollision &c = zone->narrow->eclls[iref & ~0x80000000];
        SPhEdgeDeltaParms &e = zone->narrow->ceprm[iref & ~0x80000000];
        CPhBody::ProjectCollision(e, c);
    } else {
        CPhCtCollision &c = zone->narrow->colls[iref];
        SPhDeltaParms &p = zone->narrow->cpprm[iref];
        CPhBody::ProjectCollision(p, c);
    }
}
}

namespace NRadEngine {
inline void CPhZone::ResolveIndependentSet()
{
    const unsigned __int64 used = ccsub_.Used();
    if (used == 0)
        return;
    SPhResCollisionsTask task = { this };
    PhMap(task, used, 1, "ph|zone|res_indep_set");
}
}

namespace NRadEngine {
inline void CPhZone::WakeUpContacts()
{
    RAD_ASSERT(body.Active() && body.DynamicMode());
    for (unsigned __int64 i = 0; i < actv.Used(); ++i) {
        CPhBody &body = bodies[actv[i]];
        if (!body.EarlyFailure())
            body.WakeUpContacts();
    }
}
}

namespace NRadEngine {
inline void SPhBodySweptHullTask::Main(unsigned int i) {
    CPhBody *body = &zone->bodies[(*ids)[i]];
    body->MaintainSweptHull();
}
}

namespace NRadEngine {
inline void CPhZone::MaintainSweptHulls(const CSimpleTable<CPhId> *bidx)
{
    SPhBodySweptHullTask task = { this, bidx };
    PhMap(task, bidx->Used(), 1, "ph|zone|hull");
}
}

namespace NRadEngine {
void CPhZone::VoxelizeSweptHulls()
{
    for (unsigned __int64 i = 0; i < actv.Used(); ++i) {
        CPhBody &body = bodies[actv[i]];
        if (body.Collides() && BodyInRightSolver(body))
            body.VoxelizeSweptHull();
    }
}
}

namespace NRadEngine {
inline void CPhZone::ResetDiscoverPhases()
{
    broad->FrameReset();
    mid->FrameReset();
    narrow->FrameReset();
    efbroad->FrameReset();
    efmid->FrameReset();
    efnarrow->FrameReset();
}
}

namespace NRadEngine {
unsigned int CPhZone::DiscoverConstraints(unsigned int wakeup, unsigned int preliminary)
{
    MaintainSweptHulls(&actv);
    VoxelizeSweptHulls();
    const unsigned __int64 cbefore = narrow->colls.Used() + narrow->eclls.Used();
    broad->SetSearchSwept(1);
    broad->SetSearchDynamicBodies(1);
    broad->SetSearchStaticBodies(1);
    broad->SetSearchHitDetectionBodies(0);
    broad->SetSearchEarlyFailureBodies(0);
    broad->SetSearchFindAsleep(wakeup);
    broad->SetSearchWakeup(wakeup);
    broad->SetSearchPreliminary(preliminary);
    broad->Search();
    mid->Search();
    narrow->Search();
    return narrow->colls.Used() + narrow->eclls.Used() > cbefore;
}
}

namespace NRadEngine {
unsigned int CPhZone::DiscoverEarlyFailureConstraints()
{
    const ::NRadEngine::CSimpleTable<::NRadEngine::CPhId> *bidx = &actv;
    SPhBodySweptHullTask task;
    task.zone = this;
    task.ids = bidx;
    ::NRadEngine::CGlobal<::NRadEngine::CTaskScheduler, 0>::Instance()->Map(task, (unsigned int)bidx->Used(), 1, "ph|zone|hull", 0x8000ffff);
    VoxelizeSweptHulls();
    unsigned __int64 cbefore = narrow->colls.Used() + narrow->eclls.Used();
    broad->swept = 1;
    broad->dynamics = 0;
    broad->statics = 1;
    broad->hitdetect = 0;
    broad->earlyfail = 1;
    broad->findasleep = 0;
    broad->wakeup = 0;
    broad->Search();
    mid->Search();
    narrow->Search();
    unsigned __int64 cafter = narrow->colls.Used() + narrow->eclls.Used();
    return (unsigned int)(cafter > cbefore);
}
}

namespace NRadEngine {
inline unsigned int CPhZone::CollisionIterations(unsigned __int64 iters, ECollisionMode mode, unsigned int rigidonly, unsigned int reset)
{
    switch (mode) {
    case eNormal:
        opts1.softcoll = !rigidonly;
        opts1.emergency1 = 0;
        break;
    case eEmergency1:
        opts1.softcoll = 1;
        opts1.emergency1 = 1;
        break;
    }
    unsigned int done = 0;
    for (unsigned __int64 i = 0; i < iters && !done; ++i) {
        PrepareCollisionSet();
        NextPTag();
        unsigned int resolved = 0;
        do {
            EvaluateCollisionSet(i > 0, reset && i == 0);
            GenerateIndependentSet();
            if (ccsub_.Used() > 0) {
                ResolveIndependentSet();
                resolved = 1;
            }
        } while (ccsub_.Used());
        done = !resolved;
        ReleaseCollisionSet();
    }
    opts1.softcoll = 1;
    opts1.emergency1 = 0;
    return done;
}
}

namespace NRadEngine {
inline void CPhZone::SecondaryCollisionResolution(ECollisionMode mode, unsigned int &resolved, unsigned int reset, unsigned int wakeup)
{
    unsigned __int64 iters = mode == eEmergency1 ? eiter1 : oiter;
    do {
        unsigned int found;
        do {
            found = 0;
            resolved = CollisionIterations(ouiter, mode, 0, reset);
            if (resolved)
                found = InFullSolver() ? DiscoverConstraints(wakeup, 0) : DiscoverEarlyFailureConstraints();
        } while (resolved && found);
    } while (!resolved && --iters);
}
}

namespace NRadEngine {
void CPhZone::ExcludeWeakBodies()
{
    for (unsigned __int64 i = 0; i < narrow->colls.Used(); ++i) {
        const CPhCtCollision &c = narrow->colls[i];
        CPhBody *b0 = &bodies[c.bp];
        CPhBody *b1 = &bodies[c.bt];
        unsigned int b0fail = b0->WeakCollision() && b0->intmotion > b0->WeakStrain();
        unsigned int b1fail = b1->WeakCollision() && b1->intmotion > b1->WeakStrain();
        if (b0->DynamicMode() && b0fail)
            b0->data.flags2.Set(0x1000000);
        if (b1->DynamicMode() && b1fail)
            b1->data.flags2.Set(0x1000000);
        unsigned short ssb = 0xffff;
        if (b0->StaticMultibody())
            ssb = b0->StaticMultibodyParticle(c.p);
        if (b1->StaticMultibody())
            ssb = b1->StaticMultibodyTriangle(c.t);
        if (b0fail || b1fail) {
            CPhTarget t0 = b0->Target();
            CPhTarget t1 = b1->Target();
            if (!bodyfail.HasPair(t0, t1, ssb))
                bodyfail.AddPair(t0, t1, ssb, 0.0f);
        }
    }
    for (unsigned __int64 i = 0; i < narrow->eclls.Used(); ++i) {
        const CPhCtEdgeCollision &c = narrow->eclls[i];
        CPhBody *b0 = &bodies[c.be];
        CPhBody *b1 = &bodies[c.bf];
        unsigned int b0fail = b0->WeakCollision() && b0->intmotion > b0->WeakStrain();
        unsigned int b1fail = b1->WeakCollision() && b1->intmotion > b1->WeakStrain();
        if (b0->DynamicMode() && b0fail)
            b0->data.flags2.Set(0x1000000);
        if (b1->DynamicMode() && b1fail)
            b1->data.flags2.Set(0x1000000);
        unsigned short ssb = 0xffff;
        if (b0->StaticMultibody())
            ssb = b0->StaticMultibodyEdge(c.e);
        if (b1->StaticMultibody())
            ssb = b1->StaticMultibodyEdge(c.f);
        if (b0fail || b1fail) {
            CPhTarget t0 = b0->Target();
            CPhTarget t1 = b1->Target();
            if (!bodyfail.HasPair(t0, t1, ssb))
                bodyfail.AddPair(t0, t1, ssb, 0.0f);
        }
    }
}
}

namespace NRadEngine {
void CPhZone::ExcludeEarlyFailureBodies()
{
    for (unsigned __int64 i = 0; i < narrow->colls.Used(); ++i) {
        const CPhCtCollision &c = narrow->colls[i];
        CPhBody *b0 = &bodies[c.bp];
        CPhBody *b1 = &bodies[c.bt];
        unsigned int b0fail = b0->EarlyFailure() && b0->intmotion > b0->EarlyStrain();
        unsigned int b1fail = b1->EarlyFailure() && b1->intmotion > b1->EarlyStrain();
        unsigned short ssb = 0xffff;
        if (b0->StaticMultibody())
            ssb = b0->StaticMultibodyParticle(c.p);
        if (b1->StaticMultibody())
            ssb = b1->StaticMultibodyTriangle(c.t);
        if (b0fail || b1fail) {
            CPhTarget t0 = b0->Target();
            CPhTarget t1 = b1->Target();
            if (!bodyfail.HasPair(t0, t1, ssb))
                bodyfail.AddPair(t0, t1, ssb, 0.0f);
        }
    }
    for (unsigned __int64 i = 0; i < narrow->eclls.Used(); ++i) {
        const CPhCtEdgeCollision &c = narrow->eclls[i];
        CPhBody *b0 = &bodies[c.be];
        CPhBody *b1 = &bodies[c.bf];
        unsigned int b0fail = b0->EarlyFailure() && b0->intmotion > b0->EarlyStrain();
        unsigned int b1fail = b1->EarlyFailure() && b1->intmotion > b1->EarlyStrain();
        unsigned short ssb = 0xffff;
        if (b0->StaticMultibody())
            ssb = b0->StaticMultibodyEdge(c.e);
        if (b1->StaticMultibody())
            ssb = b1->StaticMultibodyEdge(c.f);
        if (b0fail || b1fail) {
            CPhTarget t0 = b0->Target();
            CPhTarget t1 = b1->Target();
            if (!bodyfail.HasPair(t0, t1, ssb))
                bodyfail.AddPair(t0, t1, ssb, 0.0f);
        }
    }
}
}

namespace NRadEngine {
void CPhZone::ExcludeFailedBodies(unsigned int &resolved)
{
    if (InFullSolver())
        DiscoverConstraints(0, 0);
    else
        DiscoverEarlyFailureConstraints();
    PrepareCollisionSet();
    EvaluateCollisionSet(0, 0);
    resolved = 1;
    CPhTarget b0;
    CPhTarget b1;
    for (unsigned __int64 i = 0; i < ccref_.Used(); ++i) {
        const float toc = cctoc_[i];
        if (toc == HUGE_VALF)
            continue;
        const unsigned int iref = ccref_[i];
        resolved = 0;
        unsigned short ssb = 0xffff;
        CPhBody *body0;
        CPhBody *body1;
        if (iref & 0x80000000) {
            if (!MustEval(narrow->ceprm[iref & ~0x80000000]))
                continue;
            const CPhCtEdgeCollision &c = narrow->eclls[iref & ~0x80000000];
            body0 = &bodies[c.be];
            body1 = &bodies[c.bf];
            b0 = body0->Target();
            b1 = body1->Target();
            if (body0->StaticMultibody())
                ssb = body0->StaticMultibodyEdge(c.e);
            if (body1->StaticMultibody())
                ssb = body1->StaticMultibodyEdge(c.f);
        } else {
            if (!MustEval(narrow->cpprm[iref]))
                continue;
            const CPhCtCollision &c = narrow->colls[iref];
            body0 = &bodies[c.bp];
            body1 = &bodies[c.bt];
            b0 = body0->Target();
            b1 = body1->Target();
            if (body0->StaticMultibody())
                ssb = body0->StaticMultibodyParticle(c.p);
            if (body1->StaticMultibody())
                ssb = body1->StaticMultibodyTriangle(c.t);
        }
        if (body1->StaticMode() && body0->DynamicMode())
            CMemory::Copy(body0->particles.GetString(), body0->particleqs.GetString(), body0->particles.Size());
        if (body0->StaticMode() && body1->DynamicMode())
            CMemory::Copy(body1->particles.GetString(), body1->particleqs.GetString(), body1->particles.Size());
        if (!bodyfail.HasPair(b0, b1, ssb)) {
            if (body0->DynamicMode() && body1->DynamicMode())
                bodyfail.AddPair(b0, b1, ssb, 0.0f);
            if (InFullSolver()) {
                SPhSeparatedEventRecord event;
                event.collider = b0;
                event.collidee = b1;
                event.Send(SPhSeparatedEventRecord::eCollisionFailure);
                event.Flip();
                event.Send(SPhSeparatedEventRecord::eCollisionFailure);
            }
        }
    }
    ReleaseCollisionSet();
}
}

namespace NRadEngine {
void CPhZone::PlacementValidation()
{
    if (opts2.placementvalidationscheduled)
        opts2.placementvalidationscheduled = 0;
    else if (!FullPlacementValidation())
        return;
    CPhBroadPhase search(*this);
    search.SetSearchSwept(0);
    search.SetSearchDynamicBodies(1);
    search.SetSearchStaticBodies(1);
    search.SetSearchEarlyFailureBodies(0);
    search.SetSearchFindAsleep(1);
    search.SetSearchWakeup(0);
    search.SearchOutsideOfTimeStep(1);
    for (unsigned __int64 i = 0; i < search.output.Used(); ++i) {
        const CPhIntersectingPair &pair = search.output[i];
        CPhBody &b0 = Body(pair.b0);
        CPhBody &b1 = Body(pair.b1);
        const unsigned short ssb = pair.ssb;
        const CPhTarget t0 = b0.Target();
        const CPhTarget t1 = b1.Target();
        if (bodyfail.HasPair(t0, t1, ssb))
            continue;
        if (CPhBody::BodiesIntersect(b0, b1, !FullPlacementValidation(), ssb)) {
            bodyfail.AddPair(t0, t1, ssb, 0.0f);
            SPhSeparatedEventRecord event;
            event.collider = t0;
            event.collidee = t1;
            event.Send(SPhSeparatedEventRecord::eCollisionFailure);
        }
    }
}
}

namespace NRadEngine {
void CPhZone::ReportEmergency1Candidates()
{
    if (!ReportEmergency1Collisions())
        return;
    PrepareCollisionSet();
    EvaluateCollisionSet(0, 0);
    bodyemr1_.Setup();
    CPhTarget b0;
    CPhTarget b1;
    for (unsigned __int64 i = 0; i < ccref_.Used(); ++i) {
        const float toc = cctoc_[i];
        if (toc == HUGE_VALF)
            continue;
        const unsigned int iref = ccref_[i];
        if (iref & 0x80000000) {
            const CPhCtEdgeCollision &c = narrow->eclls[iref & ~0x80000000];
            b0 = bodies[c.be].Target();
            b1 = bodies[c.bf].Target();
        } else {
            const CPhCtCollision &c = narrow->colls[iref];
            b0 = bodies[c.bp].Target();
            b1 = bodies[c.bt].Target();
        }
        if (!bodyemr1_.HasPair(b0, b1, 0xffff)) {
            bodyemr1_.AddPair(b0, b1, 0xffff, 0.0f);
            SPhSeparatedEventRecord event;
            event.collider = b0;
            event.collidee = b1;
            event.Send(SPhSeparatedEventRecord::eEmergency1Reached);
        }
    }
    ReleaseCollisionSet();
}
}

namespace NRadEngine {
inline void CPhZone::ResetTimeRatio(float &ratio)
{
    ratio = timeratio;
    timeratio = timeratio_ = 1.0f;
}
inline void CPhZone::RestoreTimeRatio(float ratio)
{
    timeratio = ratio;
    timeratio_ = 1.0f / ratio;
}
#ifdef LEQ_ANDROID
}
namespace NLeq { int gRestJump = 1; }  // test command "set restjump": 0 off, 2 only log
namespace NRadEngine {
// An animation that starts puts the bodies of its skeleton from their place of rest into its first pose, in one step. The physics takes that for a flight and works
// out all that is on the way: at the opening of the pod 1.5 m in 28 ms, 20000 pairs of corners and edges in place of 1500, 60 ms. Such a body is marked as one that
// a script teleports. Called when the joints have moved the bodies and before the search for collisions. Only bodies without a simulation of their own that stood still: not hands, not things that fly
void CPhZone::ReportBroken(const char *when) {  // a body with coordinates that are no numbers never comes back: say once which and when
    static std::vector<unsigned> known;
    for (unsigned __int64 i = 0; i < bodies.Used() && known.size() < 32; ++i) {
        CPhBody &b = bodies[i];
        if (b.Asleep() || !b.particles.Used())
            continue;
        const C3Vector sum = b.particles[0].p + b.particles[b.particles.Used() - 1].p + b.comp;
        if (sum.x + sum.y + sum.z == sum.x + sum.y + sum.z || std::find(known.begin(), known.end(), (unsigned)i) != known.end())
            continue;
        known.push_back((unsigned)i);
        const CSymbol64 name = b.Name();
        ::NLeq::Log("physics: body %llx (%u, %u corners) is broken %s, step %llu, corner now %f %f %f, before %f %f %f, turn %f %f %f %f, mass %f, step %f s", *(const unsigned long long *)&name, (unsigned)i,
                    (unsigned)b.particles.Used(), when, (unsigned long long)iter_, b.particles[0].p.x, b.particles[0].p.y, b.particles[0].p.z, b.particleqs[0].q.x, b.particleqs[0].q.y,
                    b.particleqs[0].q.z, b.orient.x, b.orient.y, b.orient.z, b.orient.w, b.data.mass, elapseds);
    }
}
void CPhZone::WarpJumpsFromRest() {
    for (unsigned __int64 i = 0; ::NLeq::gRestJump && i < bodies.Used(); ++i) {
        CPhBody &b = bodies[i];
        if (b.Asleep() || b.Warped() || !b.DynamicMode() || b.Integrates())
            continue;
        float way = 0, before = 0;
        for (unsigned __int64 k = 0; k < b.particles.Used(); ++k) {
            way = CMath::Max(way, (b.particles[k].p - b.particleqs[k].q).SquaredMag());
            before = CMath::Max(before, b.prevvelvects[k].SquaredMag());
        }
        if (way < 0.6f * 0.6f)
            continue;
        way = CMath::Sqrt(way);
        before = CMath::Sqrt(before) * elapseds;
        const bool rest = before * 4 < way && way > 15.0f * elapseds;
        static int lines;
        if (lines < 200 && ++lines) {
            const CSymbol64 name = b.Name();
            ::NLeq::Log("physics: body %llx (%u, %u corners, integrates %u) %s, %.2f m in this step, %.2f m in the last, was at %.1f %.1f %.1f", *(const unsigned long long *)&name, (unsigned)i,
                        (unsigned)b.particles.Used(), b.Integrates(), rest ? "jumps from rest" : "is fast", way, before, b.comq.x, b.comq.y, b.comq.z);
        }
        if (!rest || ::NLeq::gRestJump == 2)
            continue;
        b.UpdateCachedMassProperties(0, 1, 0);
        const C3Vector com = b.comp;
        b.SetWarped(1, &com);
    }
}
#endif
void CPhZone::Solver()
{
    SPhCustomConstraintEventRecord().Send(SPhCustomConstraintEventRecord::eBeforeSolver, Id(), 0.0f);
    SetInFullSolver();
    itercount_ = siter;
#ifdef LEQ_ANDROID
    ReportBroken("before the solver");
#endif
    const unsigned int rigid = !RigidCollisionsDisabled();
    const float inviter = 1.0f / itercount_;
    fdata[0].status = 0;
    if (!opts1.nocoscache)
        narrow->RestoreCache();
    narrow->ResetCache();
    RestrictSweptBounds(0);
    DiscoverFieldCollisionConstraints(1);
    for (iter_ = 0; iter_ < itercount_; ++iter_) {
        if (iter_ == 2) {
            RestrictSweptBounds(1);
            DiscoverConstraints(1, 1);
        }
        InternalExternalConstraints(inviter);
#ifdef LEQ_ANDROID
        if (::NLeq::gRestJump == 2)
            ReportBroken("by the joints");
#endif
#ifdef LEQ_ANDROID
        if (iter_ == 0)
            WarpJumpsFromRest();
#endif
        CollisionIterations(initer, eNormal, rigid, 1);
#ifdef LEQ_ANDROID
        if (::NLeq::gRestJump == 2)
            ReportBroken("by the collisions");
#endif
    }
    ExcludeWeakBodies();
    RestrictSweptBounds(1);
    CollisionIterations(initer, eNormal, 0, 1);
    ++iter_;
    MotionConstraints();
    float ratio;
    ResetTimeRatio(ratio);
    unsigned int resolved = 0;
    SecondaryCollisionResolution(eNormal, resolved, 1, 1);
    SPhCustomConstraintEventRecord().Send(SPhCustomConstraintEventRecord::eAfterSecondaryCollisionResolution, Id(), 0.0f);
    if (!resolved) {
        ReportEmergency1Candidates();
        SecondaryCollisionResolution(eEmergency1, resolved, 0, 0);
        if (!resolved) {
            unsigned int excluded;
            ExcludeFailedBodies(excluded);
        }
    }
    RestoreTimeRatio(ratio);
#ifdef LEQ_ANDROID
    if (narrow->colls.Used() + narrow->eclls.Used() > 6000) {  // usual are 500 to 2500: such a frame is a spike, say who it was
        float most = 0;
        unsigned __int64 who = 0;
        for (unsigned __int64 i = 0; i < bodies.Used(); ++i)
            for (unsigned __int64 k = 0; k < bodies[i].particles.Used() && !bodies[i].Asleep(); ++k) {
                const float way = (bodies[i].particles[k].p - bodies[i].particleqs[k].q).SquaredMag();
                if (way > most)
                    most = way, who = i;
            }
        const CSymbol64 name = bodies[who].Name();
        const C3Vector at = bodies[who].comq;
        ::NLeq::Log("physics: %u pairs of corners and %u of edges; the fastest body is %llx, %.2f m in this step, at %.1f %.1f %.1f, warped %u", (unsigned)narrow->colls.Used(),
                    (unsigned)narrow->eclls.Used(), *(const unsigned long long *)&name, CMath::Sqrt(most), at.x, at.y, at.z, bodies[who].Warped());
    }
#endif
    if (!opts1.nocoscache)
        narrow->SaveCache();
}
}

namespace NRadEngine {
void CPhZone::EarlyFailureSolver()
{
    SetInEarlyFailureSolver();
    itercount_ = eriter;
    ::NRadEngine::swap(broad, efbroad);
    ::NRadEngine::swap(mid, efmid);
    ::NRadEngine::swap(narrow, efnarrow);
    actv.Swap(earl);
    const float inviter = 1.0f / itercount_;
    RestrictSweptBounds(0);
    DiscoverEarlyFailureConstraints();
    DiscoverFieldCollisionConstraints(1);
    for (iter_ = 0; iter_ < itercount_; ++iter_) {
        InternalExternalConstraints(inviter);
        CollisionIterations(initer, eNormal, 0, 1);
    }
    ExcludeEarlyFailureBodies();
    RestrictSweptBounds(1);
    CollisionIterations(initer, eNormal, 0, 1);
    ++iter_;
    MotionConstraints();
    float savedtr;
    ResetTimeRatio(savedtr);
    unsigned int resolved = 0;
    SecondaryCollisionResolution(eNormal, resolved, 1, 0);
    if (!resolved)
        SecondaryCollisionResolution(eEmergency1, resolved, 0, 0);
    RestoreTimeRatio(savedtr);
    ::NRadEngine::swap(broad, efbroad);
    ::NRadEngine::swap(mid, efmid);
    ::NRadEngine::swap(narrow, efnarrow);
    actv.Swap(earl);
}
}

namespace NRadEngine {
void CPhZone::SoftEffectSolver()
{
    SetInSoftEffectSolver();
    itercount_ = seiter;
    const float inviter = 1.0f / static_cast<float>(itercount_);
    RestrictSweptBounds(0);
    DiscoverFieldCollisionConstraints(0);
    for (iter_ = 0; iter_ < itercount_; ++iter_)
        EffectBodiesConstraints(inviter);
    EffectBodiesMotionClip();
}
}

namespace NRadEngine {

void CPhZone::SphereEffectSolver()
{
    itercount_ = reiter;
    SetInSphereEffectSolver();
    broad->NextFeatureTag();
    RestrictSweptBounds(0);
    gspasscount = 0;
    for (unsigned __int64 i = 0; i < 65; ++i)
        sphcands[i].Reset(&pages1);
    PackedSphereEffectsBroadPhase();
    for (iter_ = 0; iter_ < itercount_; ++iter_) {
        SphereEffectStep();
        SphereEffectFullCollisions();
        SphereEffectContactSolver();
        SphereEffectStepFields();
    }
    SphereEffectStep();
}
}

namespace NRadEngine {
inline void CPhZone::ExternalSolverEvent()
{
    SPhExternalSolverEventRecord().Send(Id());
}
}

namespace NRadEngine {
void SPhBodyBoundsTask::Main()
{
    for (unsigned __int64 i = 0; i < ids->Used(); ++i) {
        const CPhId id = (*ids)[i];
        CPhBody &body = zone->bodies[id];
        if (zone->BodyInRightPhase(body) && body.QueryCollision())
            body.VoxelizeBounds();
    }
}
}

namespace NRadEngine {
inline void SPhBodyFinalizeTask::Main(unsigned int i) {
    const unsigned __int64 used0 = ids0->Used();
    const CPhId &id = i < used0 ? (*ids0)[i] : (*ids1)[i - used0];
    CPhBody *body = &zone->bodies[id];
    body->Finalize(clearvels);
}
}

namespace NRadEngine {
void CPhZone::FinalizeEarly()
{
    SetInFullSolver();
    {
        SPhBodyFinalizeTask task = { this, &actv, &effr };
        PhMap(task, actv.Used() + effr.Used(), 1, "ph|zone|fin_earl");
    }
    SPhBodyBoundsTask btask;
    btask.zone = this;
    const unsigned int threadsafe = Allocator()->ThreadSafe();
    Allocator()->SetThreadSafe(1);
    if (actv.Used()) {
        btask.ids = &actv;
        PhRunTask(btask, &idpgroup, "ph|zone|bounds", eTaskPriorityNormal);
    }
    if (effr.Used()) {
        btask.ids = &effr;
        PhRunTask(btask, &idpgroup, "ph|zone|sph_bounds", eTaskPriorityNormal);
    }
    if (actv.Used() + effr.Used()) {
        CThreadData<CTaskKernel, 0> kernel;
        kernel->SyncOnGroup(&idpgroup, eTaskGroupSyncGroupOnly, "[CPhZone::FinalizeEarly] voxelization");
    }
    Allocator()->SetThreadSafe(threadsafe);
}
}

namespace NRadEngine {
void CPhZone::FinalizeLate(unsigned int clearvels)
{
    SetInEarlyFailureSolver();
    {
        SPhBodyFinalizeTask task = { this, &earl, &effs, clearvels };
        PhMap(task, earl.Used() + effs.Used(), 1, "ph|zone|fin_late");
    }
    SPhBodyBoundsTask btask;
    btask.zone = this;
    const unsigned int threadsafe = Allocator()->ThreadSafe();
    Allocator()->SetThreadSafe(1);
    if (earl.Used()) {
        btask.ids = &earl;
        PhRunTask(btask, &idpgroup, "ph|zone|early_bounds", eTaskPriorityNormal);
    }
    if (effs.Used()) {
        btask.ids = &effs;
        PhRunTask(btask, &idpgroup, "ph|zone|soft_bounds", eTaskPriorityNormal);
    }
    if (earl.Used() + effs.Used()) {
        CThreadData<CTaskKernel, 0> kernel;
        kernel->SyncOnGroup(&idpgroup, eTaskGroupSyncGroupOnly, "[CPhZone::FinalizeLate] cloth voxelization");
    }
    if (effh.Used()) {
        {
            CThreadData<CTaskKernel, 0> kernel;
            kernel->SyncOnGroup(&hitgroup, eTaskGroupSyncGroupOnly, "[CPhZone::FinalizeLate] wait for hit detect bodies to complete");
        }
        btask.ids = &effh;
        PhRunTask(btask, &idpgroup, "ph|zone|hit_bounds", eTaskPriorityNormal);
        CThreadData<CTaskKernel, 0> kernel;
        kernel->SyncOnGroup(&idpgroup, eTaskGroupSyncGroupOnly, "[CPhZone::FinalizeLate] hit detection bodies voxelization");
    }
    Allocator()->SetThreadSafe(threadsafe);
    for (unsigned __int64 i = 0; i < forcefields.Used(); ++i) {
        CPhForceField &ff = forcefields[i];
        if (ff.Active())
            ff.Finalize();
    }
}
}

namespace NRadEngine {
void CPhZone::ProcessCompounds()
{
    for (unsigned __int64 i = 0; i < compounds.Used(); ++i) {
        CPhCompound &comp = compounds[i];
        if (comp.Active() && comp.IsRoot() && (comp.MustEvaluate() || (comp.DynamicMode() && !comp.Asleep()))) {
            comp.ProcessStrain(dynelapseds, 1);
            if (!comp.LocalMode()) {
                comp.ResetSimulationStepData();
                comp.ComputeFrame();
            }
        }
    }
}
}

namespace NRadEngine {
void CPhZone::EvaluateDeferredCompounds()
{
    for (unsigned __int64 i = 0; i < compounds.Used(); ++i) {
        CPhCompound &comp = compounds[i];
        if (comp.CPhItem::Active() && comp.MustEvaluate()) {
            comp.DeferredEvaluation();
            compounds[i].DeferredFinalization();
        }
    }
}
}
namespace NRadEngine {
inline SPhBodyEventQuery::SPhBodyEventQuery(CPhZone *zone, CPhBody *b) : self(zone), body(b) {}
}

namespace NRadEngine {
inline unsigned int SPhBodyEventQuery::Voxel(CSparseGrid &, CVxAddress, unsigned short owner, unsigned short)
{
    self->ProcessBodyEventPair(body, owner);
    return 1;
}
}

namespace NRadEngine {
void CPhZone::ProcessBodyEventPair(CPhBody *body, unsigned short evtid)
{
    CPhRegionEvent &evt = RegionEvent(CPhId(evtid));
    if (!evt.Active())
        return;
    const CPhTarget target = body->Target();
    if (!CGeoMath::Interferes(body->BodyType(), evt.EventType(), body->EventMask(), evt.BodyMask()))
        return;
    if (evt.cand.Used() == 0 || !(evt.cand.GetLast() == target)) {
        if (evt.BodyInterferes(*body))
            evt.cand.Grow(target);
    }
}
}

namespace NRadEngine {

void CPhZone::ProcessGeometricEvents()
{
    if (revnts.Used() == 0)
        return;
    CSparseGrid &grid = Grids().BoundsEvent();
    for (unsigned __int64 i = 0; i < actv.Used(); ++i) {
        CPhBody &body = bodies[actv[i]];
        if (body.Active() && body.VisibleToEvents()) {
            SPhBodyEventQuery query(this, &body);
            grid.Query(body.Hull(0xffff), query);
            for (unsigned __int64 j = 0; j < largerevnts.Used(); ++j)
                ProcessBodyEventPair(&body, largerevnts[j]);
        }
    }
    for (unsigned __int64 i = 0; i < earl.Used(); ++i) {
        CPhBody &body = bodies[earl[i]];
        if (body.Active() && body.VisibleToEvents()) {
            SPhBodyEventQuery query(this, &body);
            grid.Query(body.Hull(0xffff), query);
            for (unsigned __int64 j = 0; j < largerevnts.Used(); ++j)
                ProcessBodyEventPair(&body, largerevnts[j]);
        }
    }
    for (unsigned __int64 i = 0; i < effs.Used(); ++i) {
        CPhBody &body = bodies[effs[i]];
        if (body.Active() && body.VisibleToEvents()) {
            SPhBodyEventQuery query(this, &body);
            grid.Query(body.Hull(0xffff), query);
            for (unsigned __int64 j = 0; j < largerevnts.Used(); ++j)
                ProcessBodyEventPair(&body, largerevnts[j]);
        }
    }
    for (unsigned __int64 i = 0; i < effr.Used(); ++i) {
        CPhBody &body = bodies[effr[i]];
        if (body.Active() && body.VisibleToEvents()) {
            SPhBodyEventQuery query(this, &body);
            grid.Query(body.Hull(0xffff), query);
            for (unsigned __int64 j = 0; j < largerevnts.Used(); ++j)
                ProcessBodyEventPair(&body, largerevnts[j]);
        }
    }
    for (unsigned __int64 i = 0; i < revnts.Used(); ++i) {
        CPhRegionEvent &evt = revnts[i];
        if (evt.Active())
            evt.GenerateEvents();
    }
}
}

namespace NRadEngine {
void CPhZone::SendCollisionEvent(unsigned short i)
{
    CPhContact &c = conts[i];
    const CPhBody *b0 = c.Body(0).ResolveBody();
    const CPhBody *b1 = c.Body(1).ResolveBody();
    if (!b0 || !b1)
        return;
    const unsigned int first = c.First();
    const unsigned int impact = c.ImpactSpeed() > CMath::Min(b0->ImpactVelocity(), b1->ImpactVelocity()) && c.impactdelay == 0;
    if (impact)
        c.impactdelay = CMath::Max(b0->ImpactDelay(), b1->ImpactDelay());
    if (!impact && !first && !b0->ForceEnableAllImpactEvents() && !b1->ForceEnableAllImpactEvents())
        return;
    const unsigned int send0 = (b0->StaticCollisionEvents() && b1->StaticMode()) || (b0->DynamicCollisionEvents() && b1->DynamicMode());
    const unsigned int send1 = (b1->StaticCollisionEvents() && b0->StaticMode()) || (b1->DynamicCollisionEvents() && b0->DynamicMode());
    SPhCollisionEventRecord evt;
    evt.contact = c.Target();
    if (send0) {
        evt.bodyidx = 0;
        if (b0->ForceEnableAllImpactEvents() || (impact && c.ImpactSpeed() > b0->ImpactVelocity()))
            evt.Send(SPhCollisionEventRecord::eCollision);
        if (first)
            evt.Send(SPhCollisionEventRecord::eContact);
    }
    if (send1) {
        evt.bodyidx = 1;
        if (b1->ForceEnableAllImpactEvents() || (impact && c.ImpactSpeed() > b1->ImpactVelocity()))
            evt.Send(SPhCollisionEventRecord::eCollision);
        if (first)
            evt.Send(SPhCollisionEventRecord::eContact);
    }
}
}

namespace NRadEngine {
void CPhZone::SendSeparationEvent(unsigned short i)
{
    CPhContact &cont = conts[i];
    SPhSeparatedEventRecord evt;
    evt.collider = cont.Body(0);
    evt.collidee = cont.Body(1);
    CPhBody *b0 = evt.collider.ResolveBody();
    CPhBody *b1 = evt.collidee.ResolveBody();
    if (!b0 || !b1)
        return;
    const unsigned int send0 = (b0->StaticCollisionEvents() && b1->StaticMode()) ||
                               (b0->DynamicCollisionEvents() && b1->DynamicMode() && !b1->EffectBody()) ||
                               (b0->EffectCollisionEvents() && b1->DynamicMode() && b1->EffectBody());
    const unsigned int send1 = (b1->StaticCollisionEvents() && b0->StaticMode()) ||
                               (b1->DynamicCollisionEvents() && b0->DynamicMode() && !b0->EffectBody()) ||
                               (b1->EffectCollisionEvents() && b0->DynamicMode() && b0->EffectBody());
    if (send0)
        evt.Send(SPhSeparatedEventRecord::eSeparated);
    if (send1) {
        evt.Flip();
        evt.Send(SPhSeparatedEventRecord::eSeparated);
    }
}
}

namespace NRadEngine {
void CPhZone::ProcessFullContacts()
{
    for (unsigned __int64 i = 0; i < narrow->colls.Used(); ++i) {
        const SPhDeltaParms &p = narrow->cpprm[i];
        if (p.avgsum > FLT_EPSILON) {
            const CPhCtCollision &c = narrow->colls[i];
            RecordContact(c.bp, c.bt, p.avgpoc, p.avgnrm, p.avgclv, p.avgsum, CPhSamplePoint(c.p, CPhSamplePoint::eParticle, 0.0f, 0.0f, 0.0f),
                          CPhSamplePoint(c.t, CPhSamplePoint::eTriangle, p.fu, p.fv, p.fw));
        }
    }
    for (unsigned __int64 i = 0; i < narrow->eclls.Used(); ++i) {
        const SPhEdgeDeltaParms &e = narrow->ceprm[i];
        if (e.avgsum > FLT_EPSILON) {
            const CPhCtEdgeCollision &c = narrow->eclls[i];
            RecordContact(c.be, c.bf, e.avgpoc, e.avgnrm, e.avgclv, e.avgsum, CPhSamplePoint(c.e, CPhSamplePoint::eEdge, e.few, 0.0f, 0.0f),
                          CPhSamplePoint(c.f, CPhSamplePoint::eEdge, e.ffw, 0.0f, 0.0f));
        }
    }
}
}

namespace NRadEngine {
void CPhZone::ProcessSphereEffectContacts()
{
    for (unsigned __int64 i = 0; i < gspasscount; ++i) {
        CPhPagedTableAccess<CPhSphereCollCand> access(sphcands[i]);
        while (access.Next()) {
            const CPhSphereCollCand &cand = access.Current();
            const SPhSphereContactInfo &info = cand.Info();
            if (info.avgsum == 0.0f)
                continue;
            CPhBody *owner = cand.Owner();
            CPhBody *against = cand.AgainstBody();
            if (!against)
                continue;
            if (against->PackedSphereEffect() && owner->HasMotion() && !against->HasMotion())
                against->motionready = against->MotionDelay() - 1;
            RecordContact((unsigned short)(unsigned int)cand.Owner()->Id(), (unsigned short)(unsigned int)against->Id(), info.avgpoc, info.avgnrm, info.avgclv,
                          info.avgsum, CPhSamplePoint(0xffffffff, CPhSamplePoint::eInvalid, 0.0f, 0.0f, 0.0f),
                          info.tri == 0xffffffff ? CPhSamplePoint(0xffffffff, CPhSamplePoint::eInvalid, 0.0f, 0.0f, 0.0f)
                                                 : CPhSamplePoint(info.tri, CPhSamplePoint::eTriangle, 1.0f / 3.0f, 1.0f / 3.0f, 1.0f / 3.0f));
        }
    }
}
}

namespace NRadEngine {
void CPhZone::ProcessCollisionEvents()
{
    NextRTag();
    SPhCustomConstraintEventRecord().Send(SPhCustomConstraintEventRecord::eBeforeProcessContacts, Id(), 0.0f);
    ProcessFullContacts();
    ProcessSphereEffectContacts();
    for (unsigned short i = 0; i < conts.Used(); ++i) {
        CPhContact &c = conts[i];
        if (!c.Alive())
            continue;
        c.impactdelay = c.impactdelay > dynelapsedus ? c.impactdelay - dynelapsedus : 0;
        if (c.frametag == rtag_) {
            SendCollisionEvent(i);
        } else {
            if (c.Active()) {
                SendSeparationEvent(i);
                c.SetLocallyActive(0);
            }
            if (c.impactdelay == 0)
                DeleteContact(CPhId(i));
        }
    }
}
}

namespace NRadEngine {
void CPhZone::ProcessConstraintEvent(SPhConstraintEventRecord &rec)
{
    switch (rec.type) {
    case SPhConstraintEventRecord::ePinConstraintChildBreak: {
        CPhPinConstraint &pin = *rec.skeleton.ResolvePinConstraint();
        CPhBody *child = pin.Child().ResolveBody();
        CPhBody *parent = pin.Parent().ResolveBody();
        child->ProcessConstraintEvent(rec);
        if (parent) {
            SPhConstraintEventRecord prec;
            prec.jointidx = 0xffffffff;
            prec.jointname = rec.jointname;
            prec.skeleton = rec.skeleton;
            prec.type = SPhConstraintEventRecord::ePinConstraintParentBreak;
            parent->ProcessConstraintEvent(prec);
        }
        break;
    }
    }
}
}

namespace NRadEngine {
void CPhZone::ProcessConstraintEvents()
{
    CTable<SPhConstraintEventRecord> events;
    eventdb.ConstraintRecords().Swap(events);
    for (unsigned __int64 i = 0, used = events.Used(); i < used; ++i)
        ProcessConstraintEvent(events[i]);
}
}

namespace NRadEngine {
void CPhZone::RecordConstraintEventRecord(SPhConstraintEventRecord &cer) { eventdb.RecordConstraintEvent(cer); }
}

namespace NRadEngine {
void CPhZone::PrepareIntegrateAndDamp()
{
    UpdatePerformanceActivation();
    CollectClassifiedBodies();
    CollectClassifiedCompounds();
    CollectClassifiedEffectBodies();
    WakeUpContacts();
    IntegrateAndDamp(0);
}
}

namespace NRadEngine {
void CPhZone::EvaluateFailedBodies()
{
    CPhTarget a;
    CPhTarget b;
    for (unsigned __int64 i = 0; i < bodyfail.Used(); ++i) {
        unsigned short ssb;
        float dist;
        if (bodyfail.GetPair(i, a, b, ssb, dist)) {
            CPhBody *ba = a.Type() == CPhBody::Type_() ? a.ResolveBody() : 0;
            CPhBody *bb = b.Type() == CPhBody::Type_() ? b.ResolveBody() : 0;
            CPhForceField *fa = a.Type() == CPhForceField::Type_() ? a.ResolveForceField() : 0;
            CPhForceField *fb = b.Type() == CPhForceField::Type_() ? b.ResolveForceField() : 0;
            unsigned int removepair = 1;
            if (fa || fb) {
                CPhForceField *field = fa ? fa : fb;
                CPhBody *body = fa ? bb : ba;
                if (body) {
                    CKDop<3> fdop(field->Data().from);
                    fdop.Unite(field->Data().to);
                    fdop.Stretch(dist);
                    if (fdop.Intersects(body->qdop))
                        removepair = 0;
                }
            }
            if (ba && bb && ba->data.flags2.False(0x80000000) && bb->data.flags2.False(0x80000000)) {
                CKDop<3> da = ba->qdop;
                CKDop<3> db = bb->qdop;
                if (ba->StaticMultibody())
                    da = ba->Hull_(ssb);
                if (bb->StaticMultibody())
                    db = bb->Hull_(ssb);
                da.Stretch(dist);
                if (da.Intersects(db))
                    removepair = 0;
            }
            if (removepair)
                bodyfail.RemovePair(a, b, ssb);
        }
    }
}
}

namespace NRadEngine {
inline void SPhSkeletonStartFrameTask::Main(unsigned int i) {
    CPhSkeleton &skel = zone->skeletons[i];
    if (skel.Active())
        skel.StartFrame();
}
}

namespace NRadEngine {
void CPhZone::BeginSkeletonsFrame() {
    for (unsigned __int64 i = 0; i < skeletons.Used(); ++i) {
        if (skeletons[i].Active())
            skeletons[i].ClearSkinnedFields();
    }
    for (unsigned __int64 i = 0; i < forcefields.Used(); ++i) {
        CPhForceField &ff = forcefields[i];
        if (ff.CPhItem::Active() && ff.opts.enabled && !ff.opts.disabledforperformance)
            forcefields[i].StartFrame();
    }
    SPhSkeletonStartFrameTask task;
    task.zone = this;
    CGlobal<CTaskScheduler>::Instance()->Map(task, (unsigned int)skeletons.Used(), 1, "ph|zone|skel_startframe", 0x8000ffff);
}
}

namespace NRadEngine {
inline void SPhSkeletonEndFrameTask::Main(unsigned int i) {
    CPhSkeleton &skel = zone->skeletons[i];
    if (skel.Active() && !skel.Sleeping())
        skel.EndFrame();
}
}

namespace NRadEngine {
inline void CPhZone::EndSkeletonsFrame()
{
    SPhSkeletonEndFrameTask task = { this };
    PhMap(task, skeletons.Used(), 1, "ph|zone|skel_endframe");
}
}

namespace NRadEngine {
inline void SPhSkeletonStartEffectFrameTask::Main(unsigned int i) {
    CPhSkeleton &skel = zone->skeletons[i];
    if (skel.Active() && skel.data.type == 1 && (skel.PotentialEffect() || skel.PotentialFull()))
        skel.StartEffectFrame();
}
}

namespace NRadEngine {
inline void CPhZone::BeginSkeletonsEffectFrame()
{
    SPhSkeletonStartEffectFrameTask task = { this };
    PhMap(task, skeletons.Used(), 1, "ph|zone|skel_starteff");
}
}

namespace NRadEngine {
unsigned int SPhVxGlobalSolverField::ProcessToken(CSparseGrid &grid, CVxAddress addr, unsigned short owner, unsigned short feature)
{
    CPhBody &body = zone->Body(owner);
    if (bitmap->True(owner))
        return 1;
    bitmap->Set(owner);
    if (!zone->BodyInRightSolver(body))
        return 1;
    if (!body.ForceFieldCollision())
        return 1;
    if (!zone->EvaluateCanForceField(*data, body, 1))
        return 1;
    if (zone->HasExclusionRecord(body.Target(), ftarg))
        return 1;
    if (zone->HasRecoverableExclusionRecord(body.Target(), ftarg))
        return 1;
    if (rejectionfield && !body.EarlyFailure())
        return 1;
    if (!body.dop.Intersects(field->hull))
        return 1;
    body.data.Touch();
    wakeup.Grow(CPhId(owner));
    if (body.actvt_ == zone->beats) {
        while (!body.gsmtx.Lock()) {
        }
        if (!body.gsfield_.Valid())
            body.gsfield_.Reset();
        body.gsfield_.Grow(fieldidx);
        body.gsmtx.Unlock();
    }
    return 1;
}
}

namespace NRadEngine {
void SPhVxGlobalSolverField::ProcessVoxel(CSparseGrid &grid, CVxAddress addr)
{
    const unsigned int cell = grid.FindCell(addr);
    if (cell == 0xffffffff)
        return;
    unsigned int token = grid.Cells()[cell].token;
    while (token != 0xffffffff) {
        const CVxToken &tk = grid.Tokens()[token];
        ProcessToken(grid, addr, tk.owner, tk.feature);
        token = tk.nextincell;
    }
}
}

namespace NRadEngine {
unsigned int SPhVxGlobalSolverField::Voxel(CSparseGrid &, CVxAddress addr)
{
    if (dynamics) {
        ProcessVoxel(zone->grids.BoundsDynamic(), addr);
        if (sleeping)
            ProcessVoxel(zone->grids.BoundsSleeping(), addr);
    }
    if (effects)
        ProcessVoxel(zone->grids.BoundsEffect(), addr);
    return 1;
}
}

namespace NRadEngine {
void CPhZone::GlobalSolverFields(unsigned int sleeping)
{
    gsfields.Reset(&pages1);
    for (unsigned __int64 i = 0; i < forcefields.Used(); ++i) {
        CPhForceField &ff = forcefields[i];
        ff.Update();
        if (!ff.Alive() || !ff.Active() || (!ff.ResolveAsCollision() && !ff.RejectionField()))
            continue;
        if (ff.data.flags.False(opts1.effesolver ? 8 : 2))
            continue;
        const unsigned int idx = (unsigned int)gsfields.Used();
        SPhFieldCand &cand = gsfields.Grow((const SPhFieldCand *)0);
        cand.framefrom = ff.FramePrev();
        cand.frameto = ff.Frame();
        cand.fromprev = ff.fromprev;
        cand.toprev = ff.toprev;
        cand.from = ff.data.from;
        cand.to = ff.data.to;
        cand.owner = ff.OwnerBody().ResolveBody();
        cand.hull.Invalidate();
        cand.hull.Unite(cand.to);
        cand.hull.Unite(cand.from);
        cand.hull.Unite(cand.toprev);
        cand.hull.Unite(cand.fromprev);
        cand.hull.Stretch(0.02f);
        if (!SubstepsDisabled()) {
            const float t = 1.0f / itercount_;
            cand.to.c = CMath::Lerp(t, cand.toprev, cand.to.c);
            cand.from.c = CMath::Lerp(t, cand.fromprev, cand.from.c);
            cand.frameto.T() = CMath::Lerp(t, cand.framefrom.T(), cand.frameto.T());
            cand.frameto.R() = CQuaternion::Slerp(t, cand.framefrom.R(), cand.frameto.R());
        }
        cand.UpdateCachedData();
        cand.invframedelta = CTransfQ::Combine(cand.frameto.Inverse(), cand.framefrom);
        CBitMap bitmap(CThreadData<CStackAllocator, 0>::Instance(), MultibodyCount());
        SPhVxGlobalSolverField search;
        search.zone = this;
        search.ftarg = ff.Target();
        search.field = &cand;
        search.data = &ff.data;
        search.bitmap = &bitmap;
        search.fieldidx = (unsigned short)idx;
        search.rejectionfield = !ff.AsCollision() && ff.RejectionField();
        CSparseGrid &grid = opts1.effesolver ? grids.BoundsEffect() : grids.BoundsDynamic();
        search.dynamics = !opts1.effesolver;
        search.sleeping = sleeping;
        search.effects = opts1.effesolver ? 1 : 0;
        search.wakeup.AllocTemp(stackalloc, bodies.LiveCount());
        grid.VoxelsX(cand.hull, search);
        for (unsigned __int64 j = 0; j < search.wakeup.Used(); ++j)
            Body(search.wakeup[j]).WakeUp(0);
        search.wakeup.FreeTemp(stackalloc);
    }
}
}

namespace NRadEngine {
void SPhSphereEffectHullsTask::Main()
{
    for (unsigned __int64 i = from, end = from + count; i < end; ++i) {
        CPhBody &body = zone->bodies[zone->effr[i]];
        for (unsigned __int64 pidx = 0; pidx < body.particles.Used(); ++pidx)
            body.particles[pidx].p += body.pvelcorrs[pidx] * zone->elapseds;
        if (body.Collides())
            body.MaintainSweptHull();
    }
}
}

namespace NRadEngine {
void CPhZone::PackedSphereEffectsSweptHulls()
{
    SPhSphereEffectHullsTask task = { this, 0, 32 };
    const unsigned __int64 tasks = effr.Used() / 32;
    const unsigned __int64 leftover = effr.Used() - tasks * 32;
    for (unsigned __int64 i = 0; i < tasks; ++i) {
        task.from = i * 32;
        PhRunTask(task, &effgroup, "ph|zone|sph_hulls", eTaskPriorityNormal);
    }
    if (leftover) {
        task.from = tasks * 32;
        task.count = leftover;
        task.Main();
    }
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&effgroup, eTaskGroupSyncGroupOnly, "[CPhZone::PackedSphereEffectsSweptHulls]");
    for (unsigned __int64 i = 0; i < effr.Used(); ++i) {
        CPhBody &body = bodies[effr[i]];
        if (body.Collides())
            body.VoxelizeBoundsInto(grids.BoundsEffect(), body.dop, 0);
    }
}
}

namespace NRadEngine {
inline void SPhSphereEffectSearchTask::Main(unsigned int i) {
    CPhBody &body = zone->bodies[zone->effr[i]];
    body.EffectSphereBroadSearch();
    body.EffectSphereGenerateCandidates();
}
}

namespace NRadEngine {
inline void CPhZone::PackedSphereEffectsQuery()
{
    SPhSphereEffectSearchTask task = { this };
    const unsigned int threadsafe = mspace->ThreadSafe();
    mspace->SetThreadSafe(1);
    PhMap(task, effr.Used(), 1, "ph|zone|sph_query");
    mspace->SetThreadSafe(threadsafe);
}
}

namespace NRadEngine {
inline void SPhSphereEffectsDynamicsTask::Main()
{
    for (unsigned __int64 i = from, end = from + count; i < end; ++i)
        zone->bodies[zone->dsec[i]].EffectSphereDynamicsSearch();
}
void CPhZone::PackedSphereEffectsDynamics()
{
    if (!dsec.Used())
        return;
    SPhSphereEffectsDynamicsTask task = { this, 0, 8 };
    const unsigned __int64 tasks = dsec.Used() / 8;
    const unsigned __int64 leftover = dsec.Used() - tasks * 8;
    for (unsigned __int64 i = 0; i < tasks; ++i) {
        task.from = i * 8;
        PhRunTask(task, &effgroup, "ph|zone|sph_dyns", eTaskPriorityNormal);
    }
    if (leftover) {
        task.from = tasks * 8;
        task.count = leftover;
        task.Main();
    }
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&effgroup, eTaskGroupSyncGroupOnly, "[CPhZone::PackedSphereEffectsDynamics]");
}
}

namespace NRadEngine {
inline void CPhZone::PackedSphereEffectsFields()
{
    GlobalSolverFields(0);
}
}

namespace NRadEngine {
inline void SPhEffCandInitTask::Main() { cand->InitializeTriangles(); }
void SPhEffCandInitTaskSpawn::Main()
{
    CPhPagedTableAccess<SPhEffCandInitTask> access(*cands);
    access.SetBefore(first);
    for (unsigned int i = 0; i < count && access.Next(); ++i)
        PhRunTask(access.Current(), &zone->effgroup, "ph|zone|sph_ind_init", eTaskPriorityNormal);
}
}

namespace NRadEngine {
void CPhZone::PackedSphereEffectsIndSet()
{
    unsigned __int64 bcount = effr.Used();
    if (bcount == 0)
        return;
    CThreadData<CStackAllocator, 0> alloc;
    CSimpleTable<unsigned __int64> btag;
    CSimpleTable<CPhSphereCollCand *> bcands;
    btag.AllocTemp(*alloc, bcount);
    btag.SetUsed(bcount);
    CMemory::Fill(&btag[0], 0, btag.Size());
    bcands.AllocTemp(*alloc, bcount * 64);
    bcands.SetUsed(bcount * 64);
    CMemory::Fill(&bcands[0], 0, bcands.Size());
    pages0.Reset(0x1000);
    CPhPagedTable<SPhEffCandInitTask> tasks(&pages0);
    CPhPagedTable<SPhEffCandInitTaskSpawn> spawners(&pages0);
    SPhEffCandInitTaskSpawn spawn;
    spawn.zone = this;
    spawn.first = 0;
    spawn.count = 0;
    spawn.cands = &tasks;
    for (unsigned __int64 i = 0; i < bcount; ++i) {
        CPhBody *body = &bodies[effr[i]];
        if (!body->Collides())
            continue;
        CPhPagedTableAccess<unsigned short> fiter(body->gsfield_);
        while (fiter.Next()) {
            SPhFieldCand *field = &gsfields.Get(fiter.Current());
            unsigned __int64 tag = ~btag[i];
            unsigned __int64 pass = tag == 0 ? 64 : LeastSignificantBit(tag);
            tag = MaskLeastSignificantBit(tag);
            btag[i] |= tag;
            gspasscount = CMath::Max<unsigned __int64>(gspasscount, pass + 1);
            CPhSphereCollCand *cand = &sphcands[pass].Grow(CPhSphereCollCand(body, field));
            if (pass < 64)
                bcands[i * 64 + pass] = cand;
        }
        CPhPagedTableAccess<SPhSefIdx> iter(body->sphcands_);
        while (iter.Next()) {
            CPhBody *against = &bodies[iter.Current().b];
            const unsigned short ssb = iter.Current().ssb;
            unsigned __int64 idx = 0xffffffffffffffff;
            if (against->PackedSphereEffect() && against->HasMotion()) {
                idx = against->actvi_;
                if (!against->EffectSphereAddCandidate(*body, 0xffff, 1) || body->actvi_ < idx) {
                    if ((unsigned short)body->Id() > (unsigned short)against->Id())
                        continue;
                }
            }
            unsigned __int64 tag = btag[i];
            if (idx != 0xffffffffffffffff)
                tag |= btag[idx];
            tag = ~tag;
            unsigned __int64 pass = tag == 0 ? 64 : LeastSignificantBit(tag);
            tag = MaskLeastSignificantBit(tag);
            btag[i] |= tag;
            gspasscount = CMath::Max<unsigned __int64>(gspasscount, pass + 1);
            if (idx != 0xffffffffffffffff)
                btag[idx] |= tag;
            unsigned short t0 = 0;
            unsigned short tc = 0xffff;
            if (against->StaticMultibody()) {
                const SPhSubBody &sb = against->Geo().Full().subbodies[ssb];
                t0 = sb.t0;
                tc = t0 + sb.tc;
            }
            SPhEffCandInitTask task;
            task.cand = &sphcands[pass].Grow(CPhSphereCollCand(body, against, t0, tc));
            if (pass < 64) {
                bcands[i * 64 + pass] = task.cand;
                if (idx != 0xffffffffffffffff)
                    bcands[idx * 64 + pass] = task.cand;
            }
            if (!against->PackedSphereEffect()) {
                tasks.Grow(task);
                if (++spawn.count == 32) {
                    spawners.Grow(spawn);
                    PhRunTask(spawn, &effgroup, "ph|zone|sph_ind_init_spawn", eTaskPriorityNormal);
                    spawn.first += spawn.count;
                    spawn.count = 0;
                }
            }
        }
    }
    if (spawn.count)
        PhRunTask(spawn, &effgroup, "ph|zone|sph_ind_init_spawn", eTaskPriorityNormal);
    for (unsigned __int64 i = 0; i < bcount; ++i) {
        CPhSphereCollCand *prevcand = 0;
        for (unsigned __int64 j = 0; j < 64; ++j) {
            CPhSphereCollCand *cand = bcands[i * 64 + j];
            if (cand) {
                if (prevcand)
                    prevcand->AddDependent(cand);
                prevcand = cand;
            }
        }
    }
    bcands.FreeTemp(*alloc);
    btag.FreeTemp(*alloc);
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&effgroup, eTaskGroupSyncGroupOnly, "[CPhZone::PackedSphereEffectsIndSet]");
}
}

namespace NRadEngine {
inline void CPhZone::PackedSphereEffectsBroadPhase()
{
    PackedSphereEffectsSweptHulls();
    PackedSphereEffectsQuery();
    PackedSphereEffectsDynamics();
    PackedSphereEffectsFields();
    PackedSphereEffectsIndSet();
}
}

namespace NRadEngine {
inline unsigned int CPhZone::AwakeIfVisibleDisabled() const { return opts1.noawakeifv; }

void CPhZone::ProcessVisibility(CPhBody &body, const C3Vector &campos_, float viewscale)
{
    if (!body.Alive() || !body.DynamicMode())
        return;
    body.SetLastWithinFrustumResult(body.Visible());
    if (!body.Visible())
        body.visarea = 0.0f;
    else if (body.AwakeIfVisible() || (body.LodEnabled() && !body.ExternalLodEnabled()))
    {
        const CPhBodyReadParticles particles(body);
        C3Vector com = body.COMImmediate();
        C3Vector look = com - campos_;
        float lookmag = look.Mag();
        if (lookmag < FLT_EPSILON)
            body.visarea = 1.0f;
        else
        {
            float ilookmag = 1.0f / lookmag;
            look *= ilookmag;
            viewscale *= ilookmag;
            viewscale *= viewscale;
            float radius2 = 0.0f;
            if (body.data.flags2.True(0x80))
            {
                for (unsigned __int64 i = 0, used = body.NumParticles(); i < used; ++i)
                {
                    C3Vector delta = particles.Particle(i).p - campos_;
                    C3Vector offset = delta - C3Vector::Dot(delta, look) * look;
                    radius2 = CMath::Max(radius2, offset.SquaredMag());
                }
            }
            else
            {
                C3Vector diagonal = body.Bounds().Diagonal();
                radius2 = 0.25f * C3Vector::Dot(diagonal, diagonal);
            }
            body.visarea = 3.14159274f * radius2 * viewscale;
        }
        if (body.LodEnabled() && !body.ExternalLodEnabled())
            body.SetLodPercent(CMath::UnlerpSaturate(body.visarea * 100.0f, body.data.lodfar, body.data.lodnear));
    }
    if (body.Active() && body.AwakeIfVisible() && !AwakeIfVisibleDisabled())
    {
        body.SetLastAwakeIfVisibleResult(body.visarea > body.VisibleRange() * 0.01f);
        if (!body.EncouragedToSleep())
        {
            body.Touch();
            if (body.PackedSphereEffect())
                body.ResetMotion();
        }
    }
}
}

namespace NRadEngine {
void CPhZone::ProcessVisibility(const CTable<CPhTarget> &targets)
{
    float viewscale;
    CGlobal<CGRenderer> renderer(0);
    if (renderer) {
        const C44Matrix proj = renderer->GetProj(0, eRenderViewMono);
        viewscale = CMath::Max(CMath::Abs(proj.a0), CMath::Abs(proj.b1));
    } else {
        viewscale = 1.0f;
    }
    for (unsigned __int64 i = 0; i < targets.Used(); ++i) {
        CPhBody *body = targets[i].ResolveBody();
        if (body)
            ProcessVisibility(*body, campos, viewscale);
    }
}
}

namespace NRadEngine {
inline void SPhContactDampingTask::Main()
{
    switch (phase) {
    case 0:
        body->BeginContactDamping();
        break;
    case 1:
        body->EndContactDamping();
        break;
    }
}
void SPhContactDampingTaskSpawn::Main()
{
    SPhContactDampingTask task = { 0, phase };
    for (unsigned __int64 i = from, end = from + count; i < end; ++i) {
        task.body = &zone->bodies[(*dampbods)[i]];
        PhRunTask(task, &zone->idpgroup, "ph|zone|phase_contact_damp", eTaskPriorityNormal);
    }
}
}

namespace NRadEngine {
void CPhZone::PrepareContactDamping(unsigned __int64 phase, const CSimpleTable<CPhId> &dampbods)
{
    RAD_ASSERT(dampbods.Used());
    SPhContactDampingTaskSpawn task = { this, &dampbods, 0, 64, phase };
    const unsigned __int64 tasks = dampbods.Used() / 64;
    const unsigned __int64 leftover = dampbods.Used() - tasks * 64;
    for (unsigned __int64 i = 0; i < tasks; ++i) {
        task.from = i * 64;
        PhRunTask(task, &idpgroup, "ph|zone|phase_contact_damp_spawn", eTaskPriorityNormal);
    }
    if (leftover) {
        task.from = tasks * 64;
        task.count = leftover;
        task.Main();
    }
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&idpgroup, eTaskGroupSyncGroupOnly, "[CPhZone::PrepareContactDamping]");
}
}

namespace NRadEngine {
inline void SPhApplyContactDampingTask::Main() { CPhBody::ApplyContactDamping(*b0, *b1); }
}

namespace NRadEngine {
void SPhApplyContactDampingTaskSpawn::Main()
{
    SPhApplyContactDampingTask task = { 0, 0 };
    for (unsigned __int64 i = from, end = from + count; i < end; ++i) {
        CPhContact &cont = zone->conts[(*dampconts)[i]];
        task.b0 = cont.Body(0).ResolveBody();
        task.b1 = cont.Body(1).ResolveBody();
        PhRunTask(task, &zone->idpgroup, "ph|zone|apply_contact_damp", eTaskPriorityNormal);
    }
}
}

namespace NRadEngine {
void CPhZone::ApplyDampingToContacts(const CSimpleTable<CPhId> &dampconts)
{
    SPhApplyContactDampingTaskSpawn task = { this, &dampconts, 0, 16 };
    const unsigned __int64 tasks = dampconts.Used() / 16;
    const unsigned __int64 leftover = dampconts.Used() - tasks * 16;
    for (unsigned __int64 i = 0; i < tasks; ++i) {
        task.from = i * 16;
        PhRunTask(task, &idpgroup, "ph|zone|apply_contact_damp_spawn", eTaskPriorityNormal);
    }
    if (leftover) {
        task.from = tasks * 16;
        task.count = leftover;
        task.Main();
    }
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&idpgroup, eTaskGroupSyncGroupOnly, "[CPhZone::ApplyDampingToContacts]");
}
}
namespace NRadEngine {
void CPhZone::ApplyContactDamping()
{
    if (DampingDisabled())
        return;
    const unsigned __int64 used = bodies.Used();
    if (used == 0 || conts.Used() == 0)
        return;
    NextRTag();
    CSimpleTable<CPhId> dampconts;
    CSimpleTable<CPhId> dampbods;
    dampconts.AllocTemp(stackalloc, conts.Used());
    dampbods.AllocTemp(stackalloc, used);
    for (unsigned __int64 i = 0; i < conts.Used(); ++i) {
        const CPhContact &cont = conts[i];
        if (!cont.Active())
            continue;
        CPhBody *b0 = cont.Body(0).ResolveBody();
        CPhBody *b1 = cont.Body(1).ResolveBody();
        if (!b0 || !b1)
            continue;
        if (!CPhBody::BodiesDoContactDamping(*b0, *b1))
            continue;
        dampconts.Grow(cont.Id());
        if (b0->DynamicMode() && b0->RTag_() != RTag_()) {
            b0->RTag_() = RTag_();
            dampbods.Grow(b0->Id());
        }
        if (b1->DynamicMode() && b1->RTag_() != RTag_()) {
            b1->RTag_() = RTag_();
            dampbods.Grow(b1->Id());
        }
    }
    if (dampconts.Used()) {
        PrepareContactDamping(0, dampbods);
        ApplyDampingToContacts(dampconts);
        PrepareContactDamping(1, dampbods);
    }
    dampbods.FreeTemp(stackalloc);
    dampconts.FreeTemp(stackalloc);
}
}
namespace NRadEngine {
void SPhBodyAdvanceTask::Main(unsigned int index)
{
    CPhBody *body = &zone->bodies[index];
    body->data.flags2.Clear(0x1000000);
    if (!body->CPhItem::Active() || (!body->Compound() && body->StaticMode()))
        return;
    unsigned int active = body->Active();
    if (active && body->FeelsForceFields()) {
        for (unsigned __int64 i = 0; i < zone->applyfs.Used(); ++i) {
            SPhApplyForceDataX &field = zone->applyfs[i];
            CPhBody *excluded = field.exclude.ResolveBody();
            if (excluded == body)
                continue;
            zone->ApplyForceToBody(field.fd, *body);
        }
        for (unsigned __int64 i = 0; i < zone->ffld.Used(); ++i) {
            CPhForceField &field = zone->forcefields[zone->ffld[i]];
            if (field.ExcludedBody() == body->Target())
                continue;
            if (zone->HasExclusionRecord(body->Target(), field.Target()))
                continue;
            if (zone->HasRecoverableExclusionRecord(body->Target(), field.Target()))
                continue;
            SPhApplyForceData data = field.Data();
            data.felapseds = zone->elapseds;
            zone->ApplyForceToBody(data, *body);
        }
    }
    if (body->StaticMode())
        return;
    const CPhSystem &sys = CPhSystem::CurrentSystem();
    C33Matrix trsm;
    zone->trs.ToMatrixInverse(trsm);
    CPhScript *script = body->scriptref.ResolveScript();
    if (script && script->HasFrameGoal()) {
        C33Matrix local;
        script->ShakerFrame().ToMatrixInverse(local);
        trsm = local * trsm;
    }
    body->neta_ = (body->UseOverrideAccel() ? body->accelover : sys.NetAcceleration() + zone->accels) * trsm * body->data.accmul;
    body->netf_ = zone->forces + sys.NetForce() * trsm;
    unsigned int updatescriptref = !zone->HasAdvanced();
    unsigned int updatevisibility = 0;
    unsigned int updatedeformation = active && body->Deforms();
    if (body->visupdate_-- == 0) {
        body->visupdate_ = CThreadData<CRandom, 0>()->uint32_() % (body->data.maxvisdelay + 1);
        updatevisibility = 1;
        updatescriptref |= active;
    }
    unsigned int updateatmos = active && body->AirResistance() > 0.0f && body->Integrates() && !body->Asleep()
                                     && (!body->PackedSphereEffect() || body->HasMotion()) && !body->EncouragedToSleep();
    unsigned int updatemoment = active && (body->FeelsZoneMotion() || body->HasInertiaFreeMotion()) && body->data.kmomentum != 0.0f
                                      && !body->EncouragedToSleep()
                                      && ((zone->opts1.hasgoaltrs && body->Bounds().Intersects(zone->goaltrsclip)) || (script && script->CanShake())
                                          || body->HasInertiaFreeMotion());
    if (updatedeformation)
        body->ApplyPendingDeformation();
    if (updateatmos)
        body->ApplyAirEffects();
    if (updatemoment)
        body->MomentaTransfers();
    if (updatescriptref) {
        body->scrref_ = zone->beats;
        body->RefreshScriptRef();
    }
    if (updatevisibility)
        zone->ProcessVisibility(*body, campos, viewscale);
}
}

namespace NRadEngine {
void CPhZone::AdvanceBodies()
{
    if (bodies.Used() == 0)
        return;
    CThreadData<CStackAllocator, 0> alloc;
    const unsigned __int64 cmpcount = compounds.LiveCount();
    if (cmpcount)
        rcmp.AllocTemp(*alloc, cmpcount);
    float viewscale;
    CGlobal<CGRenderer> renderer(0);
    if (renderer) {
        const C44Matrix proj = renderer->GetProj(0, (ERenderView)2);
        viewscale = CMath::Max(CMath::Abs(proj.a0), CMath::Abs(proj.b1));
    } else {
        viewscale = 1.0f;
    }
    if (opts1.hasgoaltrs) {
        CTransfQ delta = CTransfQ::Combine(CTransfQ(trs), CTransfQ(goaltrs).Inverse());
        if (0.0f > delta.R().w)
            delta.SetR(CQuaternion(-delta.R()));
        delta.ToMatrix(trsdelta);
        trs = goaltrs;
    } else {
        trsdelta = C34Matrix();
    }
    NextRTag();
    SPhBodyAdvanceTask task = { this, campos, viewscale };
    PhMap(task, bodies.Used(), 1, "ph|zone|advancebody");
    for (unsigned __int64 i = 0; i < rcmp.Used(); ++i) {
        CPhCompound &comp = compounds[rcmp[i]];
        RAD_ASSERT(!comp.StaticMode());
        RAD_ASSERT(comp.Root() == &comp);
        comp.ProcessStrain(elapseds, 0);
    }
    rcmp.FreeTemp(*alloc);
}
}

namespace NRadEngine {
void CPhZone::PostSolver()
{
    unsigned __int64 iters = opts2.clothrecoveryscheduled ? (clothrecoviters_ == 0 ? 3 : clothrecoviters_) : 1;
    unsigned int cleared = 0;
    if (opts2.clothrecoveryscheduled) {
        elapseds = CGlobal<CPhSystem>::Instance()->FixedTimeStep() * 0.000001f;
        dynelapseds = elapseds;
        dynelapseds_ = elapseds_ = 1.0f / elapseds;
        timeratio = timeratio_ = 1.0f;
    }
    while (iters--) {
        EarlyFailureSolver();
        SoftEffectSolver();
        FinalizeLate(opts2.clothrecoveryscheduled ? iters == 0 : 0);
        if (iters) {
            if (!cleared) {
                for (unsigned __int64 i = 0; i < skeletons.Used(); ++i) {
                    CPhSkeleton &skel = skeletons[i];
                    if (skel.Active() && skel.data.type == 1 && skel.PotentialEffect())
                        skel.ClearHasSkinDeltas();
                }
                cleared = 1;
            }
            IntegrateAndDamp(1);
            efbroad->FrameReset();
            efmid->FrameReset();
            efnarrow->FrameReset();
        }
    }
    opts2.clothrecoveryscheduled = 0;
    clothrecoviters_ = 0;
}
}

namespace NRadEngine {

void CPhZone::AdvanceSimulation()
{
    steptime = (unsigned int)CGS::FrameTimeBeforeSync();
    CAllocatorSelect s_(mspace);
    SetInSimulation(1);
    PrepareToAdvanceSimulation();
    PrepareFieldTables();
    AdvanceForceFields();
    AdvanceTransientFields();
    AdvanceScripts();
    AdvanceBodies();
    ApplyContactDamping();
    SetIsLocked(1);
    PrepareBodyTables();
    PrepareCompoundTables();
    PrepareIntegrateAndDamp();
    if (presolverhitdetectionconstraints) {
        BeginSkeletonsEffectFrame();
        HitDetectionBodyConstraints();
    }
    BeginSkeletonsFrame();
    EvaluateFailedBodies();
    ResetDiscoverPhases();
    Solver();
    SphereEffectSolver();
    PlacementValidation();
    FinalizeEarly();
    EndSkeletonsFrame();
    SetIsLocked(0);
    ExtremeRecovery();
    ProcessCollisionEvents();
    SetIsLocked(1);
    SetInSimulation(0);
    CGlobal<CPhSystem>::Instance()->EventDB().FireDeferred();
    ExternalSolverEvent();
    SetInSimulation(1);
    BeginSkeletonsEffectFrame();
    HitDetectionBodyConstraints();
    PostSolver();
    SetIsLocked(0);
}
}

namespace NRadEngine {
void CPhZone::ProcessEvents()
{
    CAllocatorSelect memsel_(mspace);
    SetInFullSolver();
    ProcessGeometricEvents();
    ProcessConstraintEvents();
    ReleaseIDTables();
    ProcessCompounds();
    EvaluateDeferredCompounds();
    CPhFrameRecord &frec = fdata[0];
    frec.duration = timer_.DeltaMilliSeconds();
    frec.duration -= CMath::Min(frec.externalms, frec.duration);
    timer_.RememberMilliSeconds();
    SetHasAdvanced(1);
    SetInSimulation(0);
}
}
namespace NRadEngine {

inline SPhVxRayQuery::SPhVxRayQuery(CPhZone *zone_, CBitMap *bitmap_, const CRay &ray_, SPhQueryCollisionRequest *req_,
                                    CSimpleTable<SPhVxRayQueryX> *cands_)
    : zone(zone_), bitmap(bitmap_), ray(ray_), req(req_), cands(cands_) { RAD_ASSERT(cands->Used() > 0);}
}

namespace NRadEngine {
void SPhVxRayQuery::RayEffectSphere(CPhBody &body, unsigned __int64 i, SPhVxRayQueryX &cand)
{
    const C3Vector &p = body.particles[i].p;
    const float r2 = CMath::Square(body.Geo().Sphere().sphradius);
    float toc;
    const C3Vector c = CGeoMath::ClosestPointOnSegment(req->from, req->to, p, toc);
    if (toc < cand.toc && (p - c).SquaredMag() < r2) {
        cand.hit = body.Id();
        cand.toc = toc;
        cand.poc = p;
        cand.nor = (req->from - p).Normalized();
        cand.feature = (unsigned int)i;
        cand.type = CPhSamplePoint::eParticle;
    }
}
}

namespace NRadEngine {
void SPhVxRayQuery::RayEffectTriangle(CPhBody &body, unsigned __int64 i, SPhVxRayQueryX &cand)
{
    const CPhTriangle &tri = body.Geo().Full().triangles[i];
    C3Vector poc(false);
    C3Vector nrm(false);
    float toc;
    __int64 planeside;
    if (CGeoMath::TriangleCollision(req->from, req->to, 1e-4f, body.particles[tri.p0].p, body.particles[tri.p1].p, body.particles[tri.p2].p, poc, nrm,
                                    toc, planeside, 0) &&
        toc < cand.toc) {
        cand.hit = body.Id();
        cand.toc = toc;
        cand.poc = poc;
        cand.nor = nrm;
        cand.feature = (unsigned int)i;
        cand.type = CPhSamplePoint::eTriangle;
    }
}
}

namespace NRadEngine {
void SPhVxRayQuery::RayEffect(CPhBody &body, SPhVxRayQueryX &x) {
    if (body.PackedSphereEffect()) {
        for (unsigned __int64 i = 0; i < body.particles.iused; ++i)
            RayEffectSphere(body, i, x);
    } else {
        unsigned __int64 n = body.data.geo.full->btrisn;
        for (unsigned __int64 i = 0; i < n; ++i)
            RayEffectTriangle(body, i, x);
    }
}
}

namespace NRadEngine {
inline void SPhVxRayQuery::RayTriangle(CPhBody &body, unsigned __int64 i)
{
    const CPhTriangleX &tx = body.trixt[i];
    C3Vector poc(false);
    C3Vector nrm(false);
    float toc;
    __int64 planeside;
    if (CGeoMath::TriangleCollision(req->from, req->to, 1e-4f, tx.t0 + zone->translated, tx.t1 + zone->translated, tx.t2 + zone->translated, poc, nrm, toc,
                                    planeside, 0) &&
        toc < req->toc && cellbox.Encloses(poc)) {
        req->hit = body.Id();
        req->toc = toc;
        req->poc = poc;
        req->nor = nrm;
        req->hpt.feature = (unsigned int)i;
        req->hpt.type = CPhSamplePoint::eTriangle;
    }
}
void SPhVxRayQuery::RayCell(CPhBody &body, CSparseGrid &grid, unsigned int cell)
{
    const CVxCell &vxcell = grid.Cells()[cell];
    unsigned int token = vxcell.token;
    RAD_ASSERT(token != 0xffffffff);
    while (token != 0xffffffff) {
        const CVxToken &tk = grid.Tokens()[token];
        RayTriangle(body, tk.feature);
        token = tk.nextincell;
    }
}
}

namespace NRadEngine {
void SPhVxRayQuery::ProcessBody(CVxAddress addr, SPhVxRayQueryX &cand)
{
    CPhBody &body = zone->Body(cand.id);
    if (body.EffectBody()) {
        if (bitmap->False(cand.id)) {
            RayEffect(body, cand);
            bitmap->Set(cand.id);
        }
        if (cand.hit != 0xffffffff && cand.toc < req->toc && cellbox.Encloses(cand.poc)) {
            req->hit = body.Id();
            req->toc = cand.toc;
            req->poc = cand.poc;
            req->nor = cand.nor;
            req->hpt.feature = cand.feature;
            req->hpt.type = cand.type;
        }
    } else {
        body.ValidateAccessToGrids(zone->STag_());
        if (cand.ssb == 0xffff) {
            for (unsigned __int64 i = 0; i < body.fgrids.Used(); ++i) {
                CSparseGrid &bgrid = *body.fgrids[i];
                const unsigned int cell = bgrid.FindCell(addr);
                if (cell != 0xffffffff)
                    RayCell(body, bgrid, cell);
            }
        } else {
            CSparseGrid &bgrid = *body.fgrids[cand.ssb];
            const unsigned int cell = bgrid.FindCell(addr);
            if (cell != 0xffffffff)
                RayCell(body, bgrid, cell);
        }
    }
}
}

namespace NRadEngine {
unsigned int SPhVxRayQuery::Voxel(CSparseGrid &grid, CVxAddress addr)
{
    RAD_ASSERT(req->hit == (NRadEngine::uint32(-1)));
    cellbox = grid.CellBox(addr);
    cellbox.Stretch(7.62939453e-06f);
    for (unsigned __int64 i = 0; i < cands->Used(); ++i) {
        SPhVxRayQueryX &cand = (*cands)[i];
        if (CBox::Intersection(cellbox, cand.aabb).NotEmpty())
            ProcessBody(addr, cand);
    }
    return req->hit == 0xffffffff;
}
}
namespace NRadEngine {
inline SRayQueryBroadPhase::SRayQueryBroadPhase(CPhZone *zone_, CBitMap *bitmap_, const CRay &ray_, SPhQueryCollisionRequest *req_,
                                                CSimpleTable<SPhVxRayQueryX> *cands_, CPhId bodyid_)
    : zone(zone_), bitmap(bitmap_), ray(ray_), req(req_), cands(cands_), bodyid(bodyid_) { RAD_ASSERT(cands->Used() == 0);}
}

namespace NRadEngine {
void SRayQueryBroadPhase::ProcessBody(CVxAddress addr, unsigned short id, unsigned short ssb)
{
    (void)addr;
    if (bodyid != 0xffffffff && bodyid != id)
        return;
    CPhBody &body = zone->Body(id);
    unsigned __int64 bitidx = id;
    if (ssb && ssb != 0xffff)
        bitidx = body.smbbase_ + zone->Bodies().Used() + ssb - 1;
    if (bitmap->True(bitidx))
        return;
    bitmap->Set(bitidx);
    if (body.StaticMode() && !req->opts.statics && !body.Compound())
        return;
    if (!zone->EvaluateRayCanCollide(*req, body))
        return;
    if (req->rayproc.Valid() && !req->rayproc(body))
        return;
    const CBox bounds = body.Hull(ssb).Bounds();
    float t0;
    float t1;
    if (ray.Intersects(bounds, t0, t1)) {
        cands->Grow();
        SPhVxRayQueryX &x = cands->GetLast();
        x.id = id;
        x.aabb = bounds;
        x.hit = CPhId(0xffffffff);
        x.toc = HUGE_VALF;
        x.ssb = ssb;
    }
}
}

namespace NRadEngine {
void SRayQueryBroadPhase::ProcessVoxel(CSparseGrid &grid, CVxAddress addr)
{
    const unsigned int cellidx = grid.FindCell(addr);
    if (cellidx == 0xffffffff)
        return;
    const CVxCell &cell = grid.Cells()[cellidx];
    unsigned int token = cell.token;
    while (token != 0xffffffff) {
        const CVxToken &tk = grid.Tokens()[token];
        ProcessBody(cell.addr, tk.owner, tk.feature);
        token = tk.nextincell;
    }
}
}

namespace NRadEngine {
unsigned int SRayQueryBroadPhase::Voxel(CSparseGrid &grid, CVxAddress addr)
{
    (void)grid;
    if (req->opts.statics || req->opts.statcomp)
        ProcessVoxel(zone->grids.BoundsStatic(), addr);
    if (req->opts.dynamics) {
        ProcessVoxel(zone->grids.BoundsDynamic(), addr);
        ProcessVoxel(zone->grids.BoundsSleeping(), addr);
    }
    if (req->opts.effects)
        ProcessVoxel(zone->grids.BoundsEffect(), addr);
    return 1;
}
}

namespace NRadEngine {

void CPhZone::RayQuery(SPhQueryCollisionRequest &req, CPhId bodyid)
{
    req.hit = 0xffffffff;
    req.toc = HUGE_VALF;
    req.poc = req.to;
    req.hpt = CPhSamplePoint(0xffffffff, CPhSamplePoint::eInvalid, 0.0f, 0.0f, 0.0f);
    const unsigned __int64 livebodies = LiveBodies();
    if (livebodies == 0) {
        RAD_ASSERT(bodyid == (unsigned int)-1);
        return;
    }

    CRay ray(req.from, req.to - req.from);
    CThreadData<CStackAllocator, 0> alloc;
    CBitMap bitmap(CThreadData<CStackAllocator, 0>::Instance(), MultibodyCount());
    CSimpleTable<SPhVxRayQueryX> cands;
    cands.AllocTemp(*alloc, MultibodyCount());

    if (bodyid == 0xffffffff || Body(bodyid).StaticMultibody()) {
        SRayQueryBroadPhase rqbroad(this, &bitmap, ray, &req, &cands, bodyid);
        grids.BoundsDynamic().VoxelsX(rqbroad.ray, rqbroad);
    } else {
        CPhBody &body = Body(bodyid);
        if (body.Active() && EvaluateRayCanCollide(req, body)) {
            cands.Grow();
            SPhVxRayQueryX &cand = cands.GetLast();
            cand.id = bodyid;
            cand.aabb = CBox(-HUGE_VALF, HUGE_VALF);
            cand.hit = 0xffffffff;
            cand.toc = HUGE_VALF;
            cand.ssb = 0xffff;
        }
    }

    if (cands.Used()) {
        bitmap.ClearAll();
        CSparseGrid &grid = *bodies[cands[0].id].fgrids[0];
        SPhVxRayQuery rqnarr(this, &bitmap, ray, &req, &cands);
        grid.VoxelsX(rqnarr.ray, rqnarr);
    }

    if (req.hit != 0xffffffff) {
        if (req.hpt.type == CPhSamplePoint::eTriangle) {
            const CPhBody &bhit = bodies[req.hit];
            RAD_ASSERT(bhit.Active());
            const CPhTriangle &tri = bhit.Geo().Full().triangles[req.hpt.feature];
            const C3Vector &t0 = bhit.particles[tri.p0].p;
            const C3Vector &t1 = bhit.particles[tri.p1].p;
            const C3Vector &t2 = bhit.particles[tri.p2].p;
            CGeoMath::Barycentrics(req.poc, t0, t1, t2, req.hpt.u, req.hpt.v, req.hpt.w);
        }
    } else {
        req.toc = 1.0f;
    }
    cands.FreeTemp(*alloc);
}
}

namespace NRadEngine {
inline void CPhZone::DiscoverFieldCollisionConstraints(unsigned int first) { GlobalSolverFields(first); }
}

namespace NRadEngine {
inline void SPhProjectBodyHostAttachmentTask::Main(unsigned int i) {
    CPhBody *body = &zone->bodies[(*ids)[i]];
    body->ProjectAttachmentPoints(inviter);
}
}

namespace NRadEngine {
inline void CPhZone::ProjectHostAttachmentConstraints(float inviter)
{
    RAD_ASSERT(InFullSolver());
    SPhProjectBodyHostAttachmentTask task = { this, &atch, inviter };
    PhMap(task, atch.Used(), 1, "ph|zone|host_attachments");
}
}

namespace NRadEngine {
inline void SPhProjectBodyHardConstraintsTask::Main(unsigned int i) {
    CPhBody *body = &zone->bodies[(*ids)[i]];
    const unsigned __int64 iterfields = body->data.iterfields;
    if (iterfields == 0 || zone->iter_ >= zone->itercount_ - iterfields) {
        body->ProjectFieldConstraints();
        body->ProjectLimitConstraints(inviter);
    }
}
}

namespace NRadEngine {
void CPhZone::ProjectHardInternalExternalConstraints(float inviter)
{
    RAD_ASSERT(InFullSolver() || InEarlyFailureSolver() || InSoftEffectSolver());
    const CSimpleTable<CPhId> &bidx = InSoftEffectSolver() ? effs : actv;
    {
        SPhProjectBodyHardConstraintsTask task = { this, &bidx, inviter };
        PhMap(task, bidx.Used(), 1, "ph|zone|coll_fields");
    }
    StepFields();
}
}

namespace NRadEngine {
void CPhZone::Setup_(float boundscell, float featcell)
{
    boundscs = boundscell;
    featcs = featcell;
    goaltrsclip = CBox(C3Vector(-HUGE_VALF), C3Vector(HUGE_VALF));
    trsdelta = C34Matrix();
    translated = C3Vector(0.0f);
    tquerydms = 0;
    tqueryct = 0;
    rquerydms = 0;
    rqueryct = 0;
    tbatchct = 0;
    rbatchct = 0;
    timer_ = CTimer();
    CAllocatorSelect memsel_(mspace);
    grids.Setup(boundscs);
    broad = RAD_NEW_IN_(*mspace, CPhBroadPhase)(*this);
    mid = RAD_NEW_IN_(*mspace, CPhMidPhase)(*this, broad);
    narrow = RAD_NEW_IN_(*mspace, CPhNarrowPhase)(*this, broad, mid);
    efbroad = RAD_NEW_IN_(*mspace, CPhBroadPhase)(*this);
    efmid = RAD_NEW_IN_(*mspace, CPhMidPhase)(*this, efbroad);
    efnarrow = RAD_NEW_IN_(*mspace, CPhNarrowPhase)(*this, efbroad, efmid);
    SetHasAdvanced(0);
}
}

namespace NRadEngine {
CPhZone::CPhZone(CSymbol64 type)
    : CPhItem(type), idpgroup(0), intgroup(0), effgroup(0), hitgroup(0), othgroup(0), bodgroup(0), stackalloc(), mspace(0), pages0(), pages1(), boundscs(0.0f), featcs(0.0f), trs(), goaltrs(),
      goaltrsclip(), trsdelta(), siter(6), eriter(8), seiter(3), reiter(3), oiter(4), eiter1(4), initer(2), ouiter(3), accels(), forces(), maxsweptdist(20.0f), maxexpfactor(10.0f),
      bodies(CMemParmsT<unsigned __int64>(0, 128)), compounds(CMemParmsT<unsigned __int64>(0, 128)), forcefields(CMemParmsT<unsigned __int64>(0, 128)),
      scripts(CMemParmsT<unsigned __int64>(0, 128)), revnts(CMemParmsT<unsigned __int64>(0, 128)), xevnts(CMemParmsT<unsigned __int64>(0, 128)),
      skeletons(CMemParmsT<unsigned __int64>(0, 128)), pins(CMemParmsT<unsigned __int64>(0, 128)), distct(CMemParmsT<unsigned __int64>(0, 128)),
      shapect(CMemParmsT<unsigned __int64>(0, 128)), pressurect(CMemParmsT<unsigned __int64>(0, 128)), conts(CMemParmsT<unsigned __int64>(0, 4096)),
      hcont(CMemParmsT<unsigned __int64>(0, 1)), eventdb(), atmos(), campos(), bodyexcl(), bodyfail(), grids(), largerevnts(), timescale(1.0f), steptime(0), zoneus(1), beats(7), subbodies(0),
      tfixedus(0), elapsedus(0), elapseds(0.0f), elapseds_(0.0f), dynelapseds(0.0f), dynelapseds_(0.0f), timeratio(1.0f), timeratio_(1.0f), nphase(0.0f), translated(),
      fdata(CMemParmsT<unsigned __int64>(2, 0)), advstepsms(0), rqueryct(0), rquerydms(0), tqueryct(0), tquerydms(0), mtx(), rcmpmtx(), broad(0), mid(0), narrow(0), efbroad(0), efmid(0), efnarrow(0),
      gspasscount(0), gsfields(0), applyfs(CMemParmsT<unsigned __int64>(0, 256)), ptag_(1), rtag_(0), stag_(1), querym_(eNoQuery), timer_(), iter_(0), itercount_(0), xrecover_(), bodyemr1_(),
      plbody_(), hlbody_(), plsmpl_(), hlsmpl_(), hlmarker_(0), hlmarkedp_(), hlskel_(), lasttrum_(0), phlock(), presolverhitdetectionconstraints(0), pad_() {
    CMemory::Fill(&opts1, 0, sizeof(opts1));
    CMemory::Fill(&opts2, 0, sizeof(opts2));
    opts1.advances = 1;
    opts2.viswater = 1;
    opts2.visfailedbodies = 1;
    opts2.viscachedrig = 1;
    opts2.vistris = 1;
    opts1.usebodymatfx = 1;
    opts1.useperfactv = 1;
    opts2.visbfilter = 0xff;
    fdata.Grow(CPhFrameRecord());
}
}

namespace NRadEngine {
void CPhZone::Destruct_()
{
    CLockerT<CReentrantMutex> _l(phlock, 1);
    ForceRegionExitEvents();
    CAllocatorSelect memsel_(mspace ? mspace : &CMemoryContext::Current());
    char *stackmem = stackalloc.Memory();
    if (stackmem) {
        stackalloc.Shutdown();
        mspace->Free(stackmem);
    }
    bodyexcl.Destruct_();
    bodyfail.Destruct_();
    bodies.Destruct_();
    compounds.Destruct_();
    forcefields.Destruct_();
    scripts.Destruct_();
    xevnts.Destruct_();
    revnts.Destruct_();
    skeletons.Destruct_();
    pins.Destruct_();
    distct.Destruct_();
    shapect.Destruct_();
    pressurect.Destruct_();
    conts.Destruct_();
    RAD_DELETE(efnarrow);
    efnarrow = 0;
    RAD_DELETE(efmid);
    efmid = 0;
    RAD_DELETE(efbroad);
    efbroad = 0;
    RAD_DELETE(narrow);
    narrow = 0;
    RAD_DELETE(mid);
    mid = 0;
    RAD_DELETE(broad);
    broad = 0;
    grids.Reset();
    bodies.Reset();
    compounds.Reset();
    forcefields.Reset();
    scripts.Reset();
    revnts.Reset();
    xevnts.Reset();
    skeletons.Reset();
    pins.Reset();
    distct.Reset();
    shapect.Reset();
    pressurect.Reset();
    conts.Reset();
    hcont.Reset();
    eventdb.Destruct_();
    fdata.Reset();
    largerevnts.Reset();
    atmos = CPhAtmosphere();
    applyfs.Reset();
    ptag_ = 1;
    rtag_ = 0;
    stag_ = 1;
    querym_ = eNoQuery;
    hlskel_ = CPhTarget();
    hlbody_ = hlskel_;
    plbody_ = hlbody_;
    bodyemr1_.Destruct_();
    pages0.Destruct_();
    pages1.Destruct_();
    CMemory::Destruct(&phlock);
    CPhItem::Destruct_();
    mspace = 0;
}
}

namespace NRadEngine {
void CPhZone::Setup(float boundscell, float featcell, CAllocator *allocator)
{
    zoneus = 1;
    beats = 7;
    advstepsms = 0;
    mspace = allocator;
    mspace->SetThreadSafe(0);
    void *stackmem = mspace->Alloc(kPhZoneStackMemory);
    stackalloc.Init(stackmem, mspace, mspace, kPhZoneStackMemory, "Current.PhysicsZoneStack", 0x2000);
    pages0.Construct_(0x1000000, 0x1000, allocator);
    pages1.Construct_(0x2000000, 0x1000, allocator);
    bodies.Reserve(4000);
    bodyexcl.Setup();
    bodyfail.Setup();
    hcont.Reset(0x10000, 0);
    hcont.SetUsed(0x10000, 0);
    CMemory::Fill(hcont.GetEntry(0), 0xff, 0x10000 * sizeof(unsigned short));
    Setup_(boundscell, featcell);
}
}
namespace NRadEngine {
CPhId CPhZone::CreateBody()
{
    CAllocatorSelect memsel_(mspace);
    CPhSystem &sys_ = CPhSystem::CurrentSystem();
    CPhBody &item = bodies.AddItem(Id(), sys_.AllocateUniqueTag());
    item.CPhItem::SetLocallyActive(0);
    return item.Id();
}
}

namespace NRadEngine {
void CPhZone::DeleteBody(CPhId id)
{
    CAllocatorSelect memsel_(mspace);
    CPhBody &body = bodies[id];
    if (body.Active()) {
        CPhCompound *parent = body.Compound();
        if (parent)
            parent->SetMustEvaluate();
    }
    bodies.RemoveItem(id);
}
}

namespace NRadEngine {
CPhId CPhZone::CreateCompound()
{
    CAllocatorSelect memsel_(mspace);
    CPhSystem &sys_ = CPhSystem::CurrentSystem();
    CPhCompound &item = compounds.AddItem(Id(), sys_.AllocateUniqueTag());
    return item.Id();
}
}

namespace NRadEngine {
void CPhZone::DeleteCompound(CPhId id)
{
    CAllocatorSelect memsel_(mspace);
    CPhCompound &comp = compounds[id];
    if (comp.Active()) {
        CPhCompound *parent = comp.Compound();
        if (parent)
            parent->SetMustEvaluate();
    }
    compounds.RemoveItem(id);
}
}

namespace NRadEngine {
CPhId CPhZone::CreateForceField()
{
    CAllocatorSelect memsel_(mspace);
    CPhSystem &sys_ = CPhSystem::CurrentSystem();
    CPhForceField &item = forcefields.AddItem(Id(), sys_.AllocateUniqueTag());
    return item.Id();
}
}

namespace NRadEngine {
void CPhZone::DeleteForceField(CPhId id)
{
    CAllocatorSelect memsel_(mspace);
    forcefields.RemoveItem(id);
}
}

namespace NRadEngine {
CPhId CPhZone::CreateScript()
{
    CAllocatorSelect memsel_(mspace);
    CPhSystem &sys_ = CPhSystem::CurrentSystem();
    CPhScript &item = scripts.AddItem(Id(), sys_.AllocateUniqueTag());
    return item.Id();
}
}

namespace NRadEngine {
void CPhZone::DeleteScript(CPhId id) {
    CAllocatorSelect memsel_(mspace);
    scripts.RemoveItem(id);
}
}

namespace NRadEngine {
CPhId CPhZone::CreateRegionEvent()
{
    CAllocatorSelect memsel_(mspace);
    CPhSystem &sys_ = CPhSystem::CurrentSystem();
    CPhRegionEvent &item = revnts.AddItem(Id(), sys_.AllocateUniqueTag());
    return item.Id();
}
}

namespace NRadEngine {
void CPhZone::DeleteRegionEvent(CPhId id)
{
    CAllocatorSelect memsel_(mspace);
    CPhRegionEvent &evt = revnts[id];
    if (evt.Alive() && evt.Active())
        evt.ForceExitEvents();
    revnts.RemoveItem(id);
}
}

namespace NRadEngine {
void CPhZone::ForceRegionExitEvents()
{
    for (unsigned __int64 i = revnts.Used(); i-- > 0;) {
        CPhRegionEvent &evt = revnts[i];
        if (evt.Alive() && evt.Active())
            evt.ForceExitEvents();
    }
}
}

namespace NRadEngine {
CPhId CPhZone::CreateSkeleton()
{
    CAllocatorSelect memsel_(mspace);
    CPhSystem &sys_ = CPhSystem::CurrentSystem();
    CPhSkeleton &item = skeletons.AddItem(Id(), sys_.AllocateUniqueTag());
    return item.Id();
}
}

namespace NRadEngine {
void CPhZone::DeleteSkeleton(CPhId id) {
    CAllocatorSelect memsel_(mspace);
    skeletons.RemoveItem(id);
}
}

namespace NRadEngine {
CPhId CPhZone::CreatePinConstraint()
{
    CAllocatorSelect memsel_(mspace);
    CPhSystem &sys_ = CPhSystem::CurrentSystem();
    CPhPinConstraint &item = pins.AddItem(Id(), sys_.AllocateUniqueTag());
    return item.Id();
}
}

namespace NRadEngine {
void CPhZone::DeletePinConstraint(CPhId id) {
    CAllocatorSelect memsel_(mspace);
    pins.RemoveItem(id);
}
}

namespace NRadEngine {
CPhId CPhZone::CreateDistanceConstraints()
{
    CAllocatorSelect memsel_(mspace);
    CPhSystem &sys_ = CPhSystem::CurrentSystem();
    CPhDistanceConstraints &item = distct.AddItem(Id(), sys_.AllocateUniqueTag());
    return item.Id();
}
}

namespace NRadEngine {
void CPhZone::DeleteDistanceConstraints(CPhId id)
{
    CAllocatorSelect memsel_(mspace);
    distct.RemoveItem(id);
}
}

namespace NRadEngine {
CPhId CPhZone::CreateShapeConstraints()
{
    CAllocatorSelect memsel_(mspace);
    CPhSystem &sys_ = CPhSystem::CurrentSystem();
    CPhShapeConstraints &item = shapect.AddItem(Id(), sys_.AllocateUniqueTag());
    return item.Id();
}
}

namespace NRadEngine {
void CPhZone::DeleteShapeConstraints(CPhId id)
{
    CAllocatorSelect memsel_(mspace);
    shapect.RemoveItem(id);
}
}

namespace NRadEngine {
CPhId CPhZone::CreatePressureConstraints()
{
    CAllocatorSelect memsel_(mspace);
    CPhSystem &sys_ = CPhSystem::CurrentSystem();
    CPhPressureConstraints &item = pressurect.AddItem(Id(), sys_.AllocateUniqueTag());
    return item.Id();
}
}

namespace NRadEngine {
void CPhZone::DeletePressureConstraints(CPhId id)
{
    CAllocatorSelect memsel_(mspace);
    pressurect.RemoveItem(id);
}
}

namespace NRadEngine {
CPhId CPhZone::CreateContact(const CPhBody &b0, const CPhBody &b1)
{
    CAllocatorSelect memsel_(mspace);
    if (b0.Id().id > b1.Id().id)
        return CreateContact(b1, b0);
    const unsigned short hashk = CPhContact::HashKey(b0.Target(), b1.Target());
    unsigned short i = hcont[hashk];
    while (i != 0xffff) {
        CPhContact &entry = conts[i];
        if (entry.Body(0) == b0.Target() && entry.Body(1) == b1.Target()) {
            if (entry.frametag == rtag_) {
                entry.SetBump(0);
                return entry.Id();
            }
            entry.frametag = rtag_;
            entry.SetFirst(!entry.LocallyActive());
            entry.SetBump(1);
            entry.SetLocallyActive(1);
            return entry.Id();
        }
        i = entry.next;
    }
    CPhSystem &sys_ = CPhSystem::CurrentSystem();
    CPhContact &cont = conts.AddItem(Id(), sys_.AllocateUniqueTag());
    cont.Initialize(b0, b1, rtag_);
    cont.next = hcont[hashk];
    hcont[hashk] = (unsigned short)cont.Id().id;
    return cont.Id();
}
}

namespace NRadEngine {
void CPhZone::RecordContact(unsigned short b0, unsigned short b1, const C3Vector &avgpoc, const C3Vector &avgnrm, const C3Vector &avgclv, float avgsum,
                            const CPhSamplePoint &p0, const CPhSamplePoint &p1)
{
    if (b0 > b1) {
        RecordContact(b1, b0, avgpoc, -avgnrm, -avgclv, avgsum, p1, p0);
        return;
    }
    CPhBody &body0 = bodies[b0];
    CPhBody &body1 = bodies[b1];
    CPhContact &c = Contact(CreateContact(body0, body1));
    if (c.Bump()) {
        c.prev.poc = c.cur.poc;
        c.prev.nrm = c.cur.nrm;
        c.prev.clv = c.cur.clv;
        c.avg.poc = avgpoc;
        c.avg.nrm = avgnrm;
        c.avg.clv = avgclv;
        c.sum = avgsum;
        c.p[0] = p0;
        c.p[1] = p1;
    } else {
        c.avg.poc += avgpoc;
        c.avg.nrm += avgnrm;
        c.avg.clv += avgclv;
        c.sum += avgsum;
        if (c.p[0].type >= 3)
            c.p[0] = p0;
        if (c.p[1].type >= 3)
            c.p[1] = p1;
    }
    if (c.sum > FLT_EPSILON) {
        const float isum = 1.0f / c.sum;
        c.cur.poc = c.avg.poc * isum;
        c.cur.nrm = c.avg.nrm.NormalizedOrZero();
        c.cur.clv = c.avg.clv * isum;
    }
    if (body0.DynamicMode()) {
        if (body1.StaticMode()) {
            if (CGeoMath::Interferes(body1.BodyType(), body0.stamask)) {
                body0.stacont.poc += avgpoc;
                body0.stacont.nrm += avgnrm;
                body0.stacont.clv += avgclv;
                body0.stacont_ += avgsum;
            }
        } else if (CGeoMath::Interferes(body1.BodyType(), body0.dynmask)) {
            body0.dyncont.poc += avgpoc;
            body0.dyncont.nrm += avgnrm;
            body0.dyncont.clv += avgclv;
            body0.dyncont_ += avgsum;
        }
    }
    if (body1.DynamicMode()) {
        if (body0.StaticMode()) {
            if (CGeoMath::Interferes(body0.BodyType(), body1.stamask)) {
                body1.stacont.poc += avgpoc;
                body1.stacont.nrm -= avgnrm;
                body1.stacont.clv -= avgclv;
                body1.stacont_ += avgsum;
            }
        } else if (CGeoMath::Interferes(body0.BodyType(), body1.dynmask)) {
            body1.dyncont.poc += avgpoc;
            body1.dyncont.nrm -= avgnrm;
            body1.dyncont.clv -= avgclv;
            body1.dyncont_ += avgsum;
        }
    }
}
}

namespace NRadEngine {
void CPhZone::DeleteContact(CPhId id)
{
    CAllocatorSelect memsel_(mspace);
    CPhContact &cont = Contact(id);
    const unsigned short hashk = cont.HashKey();
    unsigned short prev = 0xffff;
    unsigned short i = hcont[hashk];
    while (i != 0xffff) {
        CPhContact &entry = conts[i];
        if (entry.Body(0) == cont.Body(0) && entry.Body(1) == cont.Body(1)) {
            if (prev == 0xffff)
                hcont[hashk] = entry.next;
            else
                conts[prev].next = entry.next;
            break;
        }
        prev = i;
        i = entry.next;
    }
    conts.RemoveItem(id);
}
}
namespace NRadEngine {
void CPhZone::QueryCollisionParticle(SPhQueryCollisionRequest &req) { RayQuery(req, CPhId()); }
}
namespace NRadEngine {
void CPhZone::QueryCollisionParticle(SPhQueryCollisionRequest &req, CPhId bodyid) { RayQuery(req, bodyid); }
}

namespace NRadEngine {
static C3Vector ForceImpulse(const C3Vector &at, const SPhApplyForceData &field, float invmass, float elapseds, float k)
{
    C3Vector dir(false);
    float range;
    const C3Vector span = field.to.c - field.from.c;
    if (field.flags.True(1) || span.Mag() < 2.38418579e-07f) {
        float w;
        const C3Vector closest = CGeoMath::ClosestPointOnSegment(field.from.c, field.to.c, at, w);
        dir = at - closest;
        range = CMath::Lerp(w, field.from.r, field.to.r);
    } else {
        dir = field.to.c - field.from.c;
        if (field.flags.True(0x80))
            range = INFINITY;
        else
            range = (field.to.c - field.from.c).Mag() + field.to.r;
    }
    const float bmag = CMath::Max(dir.Mag(), 0.001f);
    if (bmag > range)
        return C3Vector(0.0f);
    float strength = CMath::Abs(field.fstrength) * k * invmass * elapseds;
    if (field.fdecay > 2.38418579e-07f) {
        const float fdecayover = bmag / range;
        strength -= strength * CMath::Pow(fdecayover, 1.0f / field.fdecay);
    }
    if (strength < 2.38418579e-07f)
        return C3Vector(0.0f);
    const float linmag = field.lin.Mag();
    const float lmag = linmag * field.lstrength.Value();
    C3Vector bforce = dir * (1.0f / bmag);
    C3Vector lforce = lmag > 2.38418579e-07f ? field.lin * (1.0f / linmag) : C3Vector(0.0f);
    if (field.fpertang > 0.0f) {
        CQuaternion rot(0.0f, 1.0f, 0.0f, 0.0f);
        if (bforce.z + 1.0f > FLT_EPSILON)
            rot = CQuaternion(C3Vector(0.0f, 0.0f, 1.0f), bforce.Normalized());
        bforce = CThreadData<CRandom, 0>()->C3Vector_(field.fpertang) * rot;
    }
    if (field.lpertang > 0.0f && lmag > 2.38418579e-07f) {
        CQuaternion rot(0.0f, 1.0f, 0.0f, 0.0f);
        if (lforce.z + 1.0f > FLT_EPSILON)
            rot = CQuaternion(C3Vector(0.0f, 0.0f, 1.0f), lforce);
        lforce = CThreadData<CRandom, 0>()->C3Vector_(field.lpertang) * rot;
    }
    return (bforce + lforce * lmag) * strength * CMath::Sign(field.fstrength);
}
}

namespace NRadEngine {
float CPhZone::ForceToParticles(CPhBody &body, const SPhApplyForceData &data, unsigned int accumulate)
{
    C3Vector accum(0.0f);
    float count = 0.0f;
    SPhFieldCand cand;
    cand.from = data.from;
    cand.to = data.to;
    if (!body.Geo().FullMode()) {
        const float r = body.Geo().Sphere().sphradius;
        cand.from.r += r;
        cand.to.r += r;
    }
    cand.UpdateCachedData();
    const float timescale_ = 1.0f / body.TimeScale();
    const float elapsed_ = 1.0f / data.felapseds;
    for (unsigned __int64 i = 0; i < body.particles.Used(); ++i) {
        const C3Vector &q = body.particles[i].p;
        C3Vector p = q;
        if (!data.flags.True(0x80) && !cand.RejectPoint(p))
            continue;
        C3Vector f(0.0f);
        if (data.flags.True(0x10)) {
            C3Vector dir = p - q;
            const float curmag = dir.Mag();
            if (curmag > FLT_EPSILON) {
                const float imag = 1.0f / curmag;
                dir *= imag;
                const float dirdot = C3Vector::Dot(body.pvelvects[i], dir);
                const float goalmag = (curmag - 0.02f) * elapsed_ - dirdot;
                if (goalmag > 0.0f)
                    f = dir * goalmag;
            }
        } else {
            const float elapseds = data.flags.False(0x100) ? data.felapseds * timescale_ : 1.0f;
            const float invmass = data.flags.True(0x40) ? 1.0f : body.DefInverseMass();
            const float k = body.ForceStrength();
            f = ForceImpulse(body.particles[i].p, data, invmass, elapseds, k);
        }
        f *= body.data.kforcefield;
        RAD_ASSERT_MSG(f.SquaredMag() >= 0.0f, "Physics Infinity or NaN!");
        if (accumulate) {
            if (data.flags.False(0x100)) {
                body.pvelvects[i] += f;
            } else {
                const float goalmag = f.Mag();
                if (goalmag > FLT_EPSILON) {
                    const C3Vector dir = f / goalmag;
                    const float curmag = C3Vector::Dot(body.pvelvects[i], dir);
                    if (curmag < goalmag)
                        body.pvelvects[i] += dir * (goalmag - curmag);
                }
            }
        } else {
            body.pvelvects[i] = f;
            accum += f;
            count += 1.0f;
        }
    }
    if (!accumulate && count > 0.0f) {
        accum *= 1.0f / count;
        return accum.Mag();
    }
    return 0.0f;
}
}

namespace NRadEngine {
void CPhZone::ForceToStatics(CPhBody &body, const SPhApplyForceData &data)
{
    CPhCompound *compound = body.Compound();
    CPhCompound *root = compound->Root();
    while (!root->mtx.Lock()) {
    }
    if (root->rtag_ != rtag_) {
        root->rtag_ = rtag_;
        root->ClearAccumulators();
        while (!rcmpmtx.Lock()) {
        }
        rcmp.Grow(root->Id());
        rcmpmtx.Unlock();
    }
    SPhAttachment &att = compound->attach[body.compoundi];
    att.devacc_ += ForceToParticles(body, data, 0) * data.felapseds;
    att.devcnt_ += 1.0f;
    root->mtx.Unlock();
}
}

namespace NRadEngine {
void CPhZone::ApplyForceToBody(const SPhApplyForceData &data, CPhBody &body)
{
    if (!EvaluateCanForceField(data, body, 0))
        return;
    const CBox bounds = CGeoMath::BoundsOfSweptSphere(data.from, data.to);
    if (!bounds.Intersects(body.Bounds()))
        return;
    if (body.DynamicMode()) {
        body.Touch();
        ForceToParticles(body, data, 1);
    } else if (body.Compound()) {
        ForceToStatics(body, data);
    }
}
}

namespace NRadEngine {
void CPhZone::ApplyForce(const SPhApplyForceData &data, const CPhTarget &exclude) {
    if (data.felapseds > 1.1920929e-07f)
        applyfs.Grow(SPhApplyForceDataX(data, exclude));
}
}

namespace NRadEngine {
template <class T0>
void CPhZone::TranslateContents(const T0 &items, unsigned __int64 batch, const C3Vector &offset)
{
    SPhTranslateTask<T0> task = { &items, 0, batch, offset };
    const unsigned __int64 tasks = items.Used() / batch;
    const unsigned __int64 leftover = items.Used() - tasks * batch;
    for (unsigned __int64 i = 0; i < tasks; ++i) {
        task.from = i * batch;
        PhRunTask(task, &othgroup, "ph|zone|translate", eTaskPriorityNormal);
    }
    if (leftover) {
        task.from = tasks * batch;
        task.count = leftover;
        PhRunTask(task, &othgroup, "ph|zone|translate", eTaskPriorityNormal);
    }
}
}

namespace NRadEngine {
void CPhZone::BeginTranslateContents(const C3Vector &offset)
{
    NextSTag();
    translated += offset;
    grids.Translate(offset);
    TranslateContents(bodies, 46, offset);
    TranslateContents(compounds, 2048, offset);
    TranslateContents(revnts, 64, offset);
    TranslateContents(skeletons, 32, offset);
    TranslateContents(pins, 256, offset);
    TranslateContents(forcefields, 256, offset);
    TranslateContents(scripts, 2048, offset);
    for (unsigned __int64 i = 0; i < applyfs.Used(); ++i) {
        SPhApplyForceDataX &d = applyfs[i];
        d.fd.from.c += offset;
        d.fd.to.c += offset;
        d.foto.c += offset;
    }
}
}

namespace NRadEngine {
void CPhZone::EndTranslateContents() {
    CThreadData<CTaskKernel, 0> kernel;
    kernel->SyncOnGroup(&othgroup, eTaskGroupSyncGroupOnly, "[CPhZone::TranslateContents]");
}
}

namespace NRadEngine {
const char *kPhVisSparseGridsNames[7] = {"None", "Static Bounds", "Dynamic Bounds", "Sleeping Bounds", "Effect Bounds", "Event Bounds", "Script Bounds"};
const char *kPhVisPerFNames[8] = {"None", "Features", "Timings", "Sphere Effects", "Collisions (Full)", "Collisions (Early Failure)", "Dynamic Allocations", "Memory"};
const char *kPhVisEvtClassification[4] = {"None", "Level", "Gameplay Splines", "Gameplay Encounter"};
}

namespace NRadEngine {
#pragma inline_depth(0)
void StandIn_cphzone(void *p, const C3Vector &from, const C3Vector &to) { new (p) SPhQueryCollisionRequest(from, to); }
#pragma inline_depth()
}
