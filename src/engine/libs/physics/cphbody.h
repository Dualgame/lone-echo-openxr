#pragma once
#ifdef LEQ_ANDROID
#include "leq_platform.h"
#endif
#include "engine/libs/numerics/srbftypes.h"
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include "physics/cphgeo.h"

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/csparsegrid.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgmaterialfx.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/numerics/c33matrix.h"
#include "engine/libs/numerics/c34matrix.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cgeomath.h"
#include "engine/libs/numerics/ckdop.h"
#include "engine/libs/numerics/cplane.h"
#include "engine/libs/numerics/cquaternion.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/physics/cphcompound.h"
#include "engine/libs/physics/cphcontact.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/physics/cphpagedpool.h"
#include "engine/libs/physics/data/cphdata.h"
#include "engine/libs/threading/cmutex.h"
#include "engine/libs/threading/cspinlockptr.h"
#include <stddef.h>
#ifdef LEQ_ANDROID
namespace NLeq { void ZeroPages(void *memory, size_t size); }
#endif
namespace NRadEngine { class CPhParticle; }
namespace NRadEngine { class CPhParticleQ; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CPhParticleX; }
namespace NRadEngine { class CPhTriangleX; }
namespace NRadEngine { struct SPhTriTaggedDOP; }
namespace NRadEngine { struct SPhFeaTaggedDOP; }
namespace NRadEngine { struct SPhSkinAttr; }
namespace NRadEngine { class CSparseGrid; }
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { struct SPhAttachHost; }
namespace NRadEngine { class CPresence; }
namespace NRadEngine { struct SPhSefCnd; }
namespace NRadEngine { class CPhZone; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CVxAddress; }
namespace NRadEngine { struct SPhDeltaParms; }
namespace NRadEngine { struct SPhEdgeDeltaParms; }
namespace NRadEngine { class C33Matrix; }
namespace NRadEngine { class CPhEdge; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { class CPlane; }
namespace NRadEngine { struct SPhParticleA; }
namespace NRadEngine { class CPhCtCollision; }
namespace NRadEngine { class CPhCtEdgeCollision; }
namespace NRadEngine { struct SPhConstraintEventRecord; }
namespace NRadEngine { class CPhSamplePoint; }
namespace NRadEngine { class CBox; }
namespace NRadEngine { class CPhId; }
namespace NRadEngine { class CPhTriangle; }
namespace NRadEngine { class CPhAtmosphere; }
namespace NRadEngine { struct SPhMomentaTask; }
namespace NRadEngine { struct SPhBodyData; }
namespace NRadEngine { struct SPhBodyInstData; }
namespace NRadEngine { class CQuaternion; }
namespace NRadEngine { class CPhGeo; }
namespace NRadEngine { class CGMaterialFX; }
namespace NRadEngine { class CPhCompound; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class C4Vector; }
namespace NRadEngine { class C34Matrix; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class COBB; }
namespace NRadEngine { struct SPhBodyMemoryUsage; }
namespace NRadEngine { template <class T0> class CPhTable; }
namespace NRadEngine {
struct SPhAttachHost {
public:
    ::NRadEngine::CSymbol64 name;
    ::NRadEngine::CPhTarget hostbody;
    unsigned short hostidx;
    unsigned short localidx;
    unsigned short clusteridx;
    ::NRadEngine::SPad<2> pad0;
};
}
static_assert(sizeof(::NRadEngine::SPhAttachHost) == 40, "sizeof NRadEngine::SPhAttachHost");
static_assert(offsetof(::NRadEngine::SPhAttachHost, name) == 0, "offsetof NRadEngine::SPhAttachHost::name");
static_assert(offsetof(::NRadEngine::SPhAttachHost, hostbody) == 8, "offsetof NRadEngine::SPhAttachHost::hostbody");
static_assert(offsetof(::NRadEngine::SPhAttachHost, hostidx) == 32, "offsetof NRadEngine::SPhAttachHost::hostidx");
static_assert(offsetof(::NRadEngine::SPhAttachHost, localidx) == 34, "offsetof NRadEngine::SPhAttachHost::localidx");
static_assert(offsetof(::NRadEngine::SPhAttachHost, clusteridx) == 36, "offsetof NRadEngine::SPhAttachHost::clusteridx");
static_assert(offsetof(::NRadEngine::SPhAttachHost, pad0) == 38, "offsetof NRadEngine::SPhAttachHost::pad0");
namespace NRadEngine {
struct SPhEffPartColl {
public:
    unsigned short hit;
    unsigned short htf;
    unsigned short clf;
    unsigned short pad0;
    float toc;
    ::NRadEngine::C3Vector poc;
    ::NRadEngine::C3Vector nrm;
    ::NRadEngine::C3Vector clv;
    __int64 sid;
    SPhEffPartColl();
};
}
static_assert(sizeof(::NRadEngine::SPhEffPartColl) == 56, "sizeof NRadEngine::SPhEffPartColl");
static_assert(offsetof(::NRadEngine::SPhEffPartColl, hit) == 0, "offsetof NRadEngine::SPhEffPartColl::hit");
static_assert(offsetof(::NRadEngine::SPhEffPartColl, htf) == 2, "offsetof NRadEngine::SPhEffPartColl::htf");
static_assert(offsetof(::NRadEngine::SPhEffPartColl, clf) == 4, "offsetof NRadEngine::SPhEffPartColl::clf");
static_assert(offsetof(::NRadEngine::SPhEffPartColl, pad0) == 6, "offsetof NRadEngine::SPhEffPartColl::pad0");
static_assert(offsetof(::NRadEngine::SPhEffPartColl, toc) == 8, "offsetof NRadEngine::SPhEffPartColl::toc");
static_assert(offsetof(::NRadEngine::SPhEffPartColl, poc) == 12, "offsetof NRadEngine::SPhEffPartColl::poc");
static_assert(offsetof(::NRadEngine::SPhEffPartColl, nrm) == 24, "offsetof NRadEngine::SPhEffPartColl::nrm");
static_assert(offsetof(::NRadEngine::SPhEffPartColl, clv) == 36, "offsetof NRadEngine::SPhEffPartColl::clv");
static_assert(offsetof(::NRadEngine::SPhEffPartColl, sid) == 48, "offsetof NRadEngine::SPhEffPartColl::sid");
namespace NRadEngine {
struct SPhSkinAttr {
public:
    float radius;
    float damping;
    float backing;
    float fronting;
};
}
static_assert(sizeof(::NRadEngine::SPhSkinAttr) == 16, "sizeof NRadEngine::SPhSkinAttr");
static_assert(offsetof(::NRadEngine::SPhSkinAttr, radius) == 0, "offsetof NRadEngine::SPhSkinAttr::radius");
static_assert(offsetof(::NRadEngine::SPhSkinAttr, damping) == 4, "offsetof NRadEngine::SPhSkinAttr::damping");
static_assert(offsetof(::NRadEngine::SPhSkinAttr, backing) == 8, "offsetof NRadEngine::SPhSkinAttr::backing");
static_assert(offsetof(::NRadEngine::SPhSkinAttr, fronting) == 12, "offsetof NRadEngine::SPhSkinAttr::fronting");
namespace NRadEngine {
struct SPhBodyMemoryUsage {
public:
    unsigned __int64 geo;
    unsigned __int64 particle;
    unsigned __int64 dop;
    unsigned __int64 grid;
    unsigned __int64 extra;
};
}
static_assert(sizeof(::NRadEngine::SPhBodyMemoryUsage) == 40, "sizeof NRadEngine::SPhBodyMemoryUsage");
static_assert(offsetof(::NRadEngine::SPhBodyMemoryUsage, geo) == 0, "offsetof NRadEngine::SPhBodyMemoryUsage::geo");
static_assert(offsetof(::NRadEngine::SPhBodyMemoryUsage, particle) == 8, "offsetof NRadEngine::SPhBodyMemoryUsage::particle");
static_assert(offsetof(::NRadEngine::SPhBodyMemoryUsage, dop) == 16, "offsetof NRadEngine::SPhBodyMemoryUsage::dop");
static_assert(offsetof(::NRadEngine::SPhBodyMemoryUsage, grid) == 24, "offsetof NRadEngine::SPhBodyMemoryUsage::grid");
static_assert(offsetof(::NRadEngine::SPhBodyMemoryUsage, extra) == 32, "offsetof NRadEngine::SPhBodyMemoryUsage::extra");
namespace NRadEngine {
struct SPhSefCnd {
public:
    ::NRadEngine::CPhTarget t;
    unsigned short ssb;
    unsigned short pad_[3];
};
}
static_assert(sizeof(::NRadEngine::SPhSefCnd) == 32, "sizeof NRadEngine::SPhSefCnd");
static_assert(offsetof(::NRadEngine::SPhSefCnd, t) == 0, "offsetof NRadEngine::SPhSefCnd::t");
static_assert(offsetof(::NRadEngine::SPhSefCnd, ssb) == 24, "offsetof NRadEngine::SPhSefCnd::ssb");
static_assert(offsetof(::NRadEngine::SPhSefCnd, pad_) == 26, "offsetof NRadEngine::SPhSefCnd::pad_");
namespace NRadEngine {
struct SPhSefIdx {
public:
    unsigned short b;
    unsigned short ssb;
};
}
static_assert(sizeof(::NRadEngine::SPhSefIdx) == 4, "sizeof NRadEngine::SPhSefIdx");
static_assert(offsetof(::NRadEngine::SPhSefIdx, b) == 0, "offsetof NRadEngine::SPhSefIdx::b");
static_assert(offsetof(::NRadEngine::SPhSefIdx, ssb) == 2, "offsetof NRadEngine::SPhSefIdx::ssb");
namespace NRadEngine {
class CPhBody : public ::NRadEngine::CPhItem {
protected:
    static const ::NRadEngine::CSymbol64 type_;
public:
    enum EBodyClass : int { eClassUninitialized = 0, eClassStatic = 1, eClassStaticMultibody = 2, eClassStaticCompound = 3, eClassDynamic = 4, eClassSphereEffect = 5, eClassEarlyFailure = 6, eClassSoftEffect = 7, eClassHitDetection = 8 };
    ::NRadEngine::SPhBodyData data;
    ::NRadEngine::CPhId prev;
    ::NRadEngine::CPhId next;
    unsigned __int64 bodyclass;
    ::NRadEngine::CPhTarget compound;
    unsigned short compoundi;
    unsigned short rbounds;
    unsigned int numcons;
    float skinoverblend;
    float longrangeretract;
    ::NRadEngine::CSymbol64 skinoverradcl;
    ::NRadEngine::CSymbol64 skinoverbackcl;
    ::NRadEngine::CSymbol64 skinoverfrontcl;
    ::NRadEngine::CPhTarget skel;
    char *itmem;
    unsigned __int64 itmemsize;
    ::NRadEngine::CMemBlock itfixedmem;
    ::NRadEngine::CTable<::NRadEngine::CPhParticle> particles;
    ::NRadEngine::CTable<::NRadEngine::CPhParticleQ> particleqs;
    ::NRadEngine::CTable<::NRadEngine::C3Vector> pvelvects;
    ::NRadEngine::CTable<::NRadEngine::C3Vector> predvelvects;
    ::NRadEngine::CTable<::NRadEngine::C3Vector> prevvelvects;
    ::NRadEngine::CTable<::NRadEngine::C3Vector> pvelcorrs;
    ::NRadEngine::CTable<::NRadEngine::CPhParticleX> pclextras;
    ::NRadEngine::CTable<::NRadEngine::C3Vector> offsets;
    ::NRadEngine::CTable<::NRadEngine::CPhTriangleX> trixt;
    ::NRadEngine::CTable<RAD_LONG> trilocks;
    ::NRadEngine::CTable<::NRadEngine::SPhTriTaggedDOP> ttridops;
    ::NRadEngine::CTable<::NRadEngine::SPhFeaTaggedDOP> tpardops;
    ::NRadEngine::CTable<::NRadEngine::SPhFeaTaggedDOP> tedgdops;
    ::NRadEngine::CTable<RAD_LONG> ttridoplocks;
    ::NRadEngine::CTable<::NRadEngine::CPhParticle> skinparts;
    ::NRadEngine::CTable<::NRadEngine::SPhSkinAttr> skinattrs;
    float goalelapseds;
    unsigned int fgready;
    ::NRadEngine::CTable<::NRadEngine::CSparseGrid *> fgrids;
    ::NRadEngine::CSpinLockPtr gridslock;
    ::NRadEngine::TTaskGroup gridsgroup_;
    ::NRadEngine::CTable<::NRadEngine::CPhTarget> conbods;
    ::NRadEngine::CTable<::NRadEngine::CPhTarget> extcons;
    ::NRadEngine::CTable<::NRadEngine::CPhTarget> consevts;
    ::NRadEngine::CTable<unsigned int> locmodeidx;
    ::NRadEngine::CTable<::NRadEngine::SPhAttachHost> attachhosts;
    ::NRadEngine::CPhId ctedge;
    ::NRadEngine::CPhId ctopposite;
    ::NRadEngine::CPhId ctshapematch;
    ::NRadEngine::CPhId ctbend;
    ::NRadEngine::CPhId ctfem;
    ::NRadEngine::CPhId ctfemplus;
    ::NRadEngine::CPhId ctclusters;
    ::NRadEngine::CPhId ctpressure;
    float ctstrength;
    float attachctk;
    ::NRadEngine::C3Vector avelcor;
    ::NRadEngine::C3Vector velcorq;
    ::NRadEngine::C3Vector comp;
    ::NRadEngine::C3Vector comq;
    ::NRadEngine::C3Vector comv;
    ::NRadEngine::C3Vector comvq;
    ::NRadEngine::C3Vector compartp;
    ::NRadEngine::C3Vector compartq;
    ::NRadEngine::C3Vector replacecom;
    ::NRadEngine::C3Vector replacelvel;
    ::NRadEngine::C3Vector replaceavel;
    ::NRadEngine::CQuaternion replaceori;
    ::NRadEngine::C34Matrix geotoworld;
    ::NRadEngine::C34Matrix qgeotoworld;
    ::NRadEngine::C33Matrix it;
    ::NRadEngine::C33Matrix iit;
    float vol;
    ::NRadEngine::CTransfQ transform;
    ::NRadEngine::CKDop<3> dop;
    ::NRadEngine::CKDop<3> qdop;
    ::NRadEngine::CKDop<3> pdop;
    float intmotion;
    float volstrain;
    float linstrain;
    float bendstrain;
    float goalscale;
    float defrate;
    float shapemul;
    float femmul;
    float clustmul;
    float distmul;
    float pressuremul;
    float volumemul;
    ::NRadEngine::C3Vector forces;
    ::NRadEngine::C3Vector accels;
    ::NRadEngine::C3Vector accelover;
    ::NRadEngine::C3Vector lastaccel;
    ::NRadEngine::C3Vector dpos;
    ::NRadEngine::C3Vector qdpos;
    ::NRadEngine::CQuaternion drot;
    ::NRadEngine::CQuaternion goalorient;
    ::NRadEngine::CQuaternion qorient;
    ::NRadEngine::CQuaternion orient;
    float perfenable;
    float prevtimescale;
    float xfric;
    float sfric;
    float dfric;
    float ffric;
    ::NRadEngine::CTransfQ inertiafreemotion;
    ::NRadEngine::CPhTarget scriptref;
    ::NRadEngine::CPhTarget atmref;
    ::NRadEngine::CGeoMath::SEigenBasis eigen;
    float visarea;
    float lodpercent;
    ::NRadEngine::CPresence * context;
    unsigned __int64 icontext;
    unsigned __int64 pidx;
    unsigned __int64 sleep;
    unsigned __int64 sleepready;
    unsigned __int64 motionready;
    ::NRadEngine::CGMaterialFX fx;
    ::NRadEngine::CPhContact::SData stacont;
    float stacont_;
    ::NRadEngine::CPhContact::SData dyncont;
    float dyncont_;
    ::NRadEngine::CFlagsT<unsigned int,1> stamask;
    ::NRadEngine::CFlagsT<unsigned int,1> dynmask;
    ::NRadEngine::CVxAddress seqf_;
    ::NRadEngine::CVxAddress seqt_;
    ::NRadEngine::CTable<::NRadEngine::SPhSefCnd> sefcnd_;
    ::NRadEngine::CTable<unsigned short> sefhash_;
    ::NRadEngine::CMutex gsmtx;
    unsigned __int64 gspasscount;
    ::NRadEngine::CPhPagedTable<::NRadEngine::SPhSefIdx> sphcands_;
    ::NRadEngine::CPhPagedTable<unsigned short> gsfield_;
    ::NRadEngine::C3Vector ivl_;
    ::NRadEngine::C3Vector iva_;
    ::NRadEngine::C3Vector vlin_;
    ::NRadEngine::C3Vector vang_;
    ::NRadEngine::C3Vector lvel_;
    ::NRadEngine::C3Vector avel_;
    ::NRadEngine::C34Matrix dfmap_;
    ::NRadEngine::C34Matrix dfinvmap_;
    unsigned int visupdate_;
    unsigned int forcestatic;
    ::NRadEngine::C3Vector neta_;
    ::NRadEngine::C3Vector netf_;
    ::NRadEngine::TTaskGroup group_;
    float dmass_;
    float dimass_;
    float inviters_;
    float accths_;
    unsigned int rtag_;
    unsigned int stag_;
    unsigned int rctag_;
    unsigned int rcrfi_;
    float rcrft_;
    ::NRadEngine::SPad<4> pad2;
    unsigned __int64 actvt_;
    unsigned __int64 actvi_;
    unsigned __int64 scrref_;
    unsigned __int64 smbbase_;
    unsigned __int64 qreci_;
    unsigned int qboi_;
    ::NRadEngine::CPhId proxy_;
    ::NRadEngine::CPhId master_;
    unsigned int fromsolver_;
    unsigned int nowakeup_;
    unsigned int settingup_;
    ::NRadEngine::CPhZone * zone_;
    void *origqs_;
    void ProcessBody(unsigned short, unsigned short);
    void ProcessVoxel(::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress);
    unsigned int Voxel(::NRadEngine::CSparseGrid &, ::NRadEngine::CVxAddress);
    enum EAccumMode : int { eAccumPosition = 0, eAccumVelocity = 1 };
protected:
    void UpdateClass(unsigned int);
    static unsigned int CollidedStatic(::NRadEngine::SPhDeltaParms &);
    static unsigned int CollidedDynamic(::NRadEngine::SPhDeltaParms &);
    static unsigned int Collided(::NRadEngine::SPhDeltaParms &);
    static unsigned int Collided(::NRadEngine::SPhEdgeDeltaParms &);
    unsigned int TestMotionThreshold(float);
    void StopMotion();
    float StepImpulseRotWeight(float, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float, ::NRadEngine::C33Matrix &);
    void ApplyStepImpulse(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float, float, unsigned int, const ::NRadEngine::C33Matrix &, const ::NRadEngine::C3Vector &);
    void SetInfiniteMass();
    void RestoreMass();
    float EdgeConvexity(const ::NRadEngine::CPhEdge &, float);
    unsigned int EdgeIsConvex(const ::NRadEngine::CPhEdge &, float);
    unsigned int EdgeIsAcute(const ::NRadEngine::CPhEdge &, float);
    void BeginContactDamping();
    void EndContactDamping();
    static unsigned int BodiesDoContactDamping(::NRadEngine::CPhBody &, ::NRadEngine::CPhBody &);
    static void ApplyContactDamping(::NRadEngine::CPhBody &, ::NRadEngine::CPhBody &);
    void AccumulateParticleUnderwater(const ::NRadEngine::CPlane &);
    void CalculateAcceleration(const ::NRadEngine::C3Vector &);
    void CalculateAccelerationInAir(const ::NRadEngine::C3Vector &);
    float ApplyParticleAccelerations(float, const ::NRadEngine::C3Vector &);
    void ApplyPendingDeformation();
    void Integrate();
    void DampAndPredict();
    void ProjectFieldConstraints();
    void ProjectLimitConstraints(float);
    void ProjectLongRangeDistConstraintsRange(float, unsigned __int64, unsigned __int64);
    void ProjectLongRangeDistConstraints();
    void ProjectSelfCollConstraints(float);
    unsigned int HasSkinConstraints();
    void ProjectSkinConstraints(float);
    void ProjectSimpleSkinConstraints();
    ::NRadEngine::SPhParticleA * AllocAccumulators();
    void ClearAccumulators(::NRadEngine::SPhParticleA *);
    void FreeAccumulators(::NRadEngine::SPhParticleA *);
    float FinalizeAccumulators(::NRadEngine::SPhParticleA *, ::NRadEngine::CPhBody::EAccumMode);
    void FinalizeConstraintsAccumulatorsRange(unsigned __int64, unsigned __int64, float &);
    float FinalizeConstraintsAccumulators();
    float FinalizeConstraintsAccumulators(float);
    void FinalizeConstraintsAccumulatorsIntoVelocity();
    void AddConstraintsAccumulatorsIntoVelocity();
    unsigned int HasInternalConstraints();
    void RestrictPinnedParticles(float);
    void ProjectAttachmentPoints(float);
    void RestrictSweptBounds(unsigned int);
    void ApplySkinnedFrameChange();
    void ProjectInternalConstraints(float);
public:
    void BeginSubstep(float);
protected:
    unsigned int EffectSphereAddCandidate(::NRadEngine::CPhBody &, unsigned short, unsigned int);
    void EffectSphereBroadSearch();
    void EffectSphereGenerateCandidates();
    void EffectSphereDynamicsSearch();
    void EffectSphereEffectsFields();
    void EffectSphereUpdateTensors();
    void EffectSphereUpdateDFTransform();
    void EffectSphereEnterCollisionState();
    void EffectSphereLerpParticles(float);
    void EffectSphereSubstep();
    void EffectSphereStep();
    void ProjectMotionConstraints();
    void MaintainSweptHull();
    void VoxelizeSweptHull();
    static float EvaluateCollision(::NRadEngine::SPhDeltaParms &);
    static float EvaluateCollision(::NRadEngine::SPhEdgeDeltaParms &);
    static unsigned int EvaluateIndependentCollision(::NRadEngine::SPhDeltaParms &, ::NRadEngine::CPhCtCollision &, unsigned int);
    static unsigned int EvaluateIndependentCollision(::NRadEngine::SPhEdgeDeltaParms &, ::NRadEngine::CPhCtEdgeCollision &, unsigned int);
    static void ProjectCollision(::NRadEngine::SPhDeltaParms &, ::NRadEngine::CPhCtCollision &);
    static void ProjectCollision(::NRadEngine::SPhEdgeDeltaParms &, ::NRadEngine::CPhCtEdgeCollision &);
    void Finalize(unsigned int);
    void ProcessConstraintEvent(::NRadEngine::SPhConstraintEventRecord &);
    void WakeUpContacts();
    static unsigned int PlaneCrossNPF(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    static unsigned int NonPenetrationFilters(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float, unsigned int);
    void SetAngularVelocity(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float);
public:
    void SetAngularVelocity(const ::NRadEngine::C3Vector &);
protected:
    void Translate_(const ::NRadEngine::C3Vector &);
    void ApplyParticleImpulse_(unsigned __int64, const ::NRadEngine::C3Vector &);
    void ApplyTriangleImpulse_(unsigned __int64, unsigned __int64, unsigned __int64, const ::NRadEngine::C3Vector &, float, float, float);
    void ApplyEdgeImpulse_(unsigned __int64, unsigned __int64, const ::NRadEngine::C3Vector &, float, float);
    void ApplySoftImpulse_(const ::NRadEngine::CPhSamplePoint &, const ::NRadEngine::C3Vector &);
    void ApplyRigidImpulse_(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float, const ::NRadEngine::C3Vector &, const ::NRadEngine::C33Matrix &);
    void ApplyRigidImpulse_(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    void ApplyCompoundImpulse_(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    ::NRadEngine::CKDop<3> EffectSphereHull_();
    ::NRadEngine::CKDop<3> StaticMultibodyHull_(unsigned short) const;
    ::NRadEngine::CKDop<3> Hull_(unsigned short);
    static unsigned int BodiesIntersect_(const ::NRadEngine::CPhBody &, const ::NRadEngine::CPhBody &, unsigned short, unsigned int);
    void VoxelizeBoundsInto(::NRadEngine::CSparseGrid &, const ::NRadEngine::CKDop<3> &, unsigned int);
    void VoxelizeBoundsInto(::NRadEngine::CSparseGrid &, unsigned int);
    void ResetVoxelizedBounds(::NRadEngine::CSparseGrid &);
    void ResetVoxelizedBounds();
    void VoxelizeBounds();
    unsigned int VoxelizeBoundsHeartbeat(unsigned __int64);
    void ComputeTriDOP(unsigned __int64, unsigned int);
    void ComputeParDOP(unsigned __int64, unsigned int);
    void ComputeEdgDOP(unsigned __int64, unsigned int);
    void ClearAllFeatureDOPs();
    ::NRadEngine::CBox TriBox(unsigned __int64);
    unsigned __int64 TrianglesPerGrid() const;
    void TrianglesPerGrid(unsigned __int64 &, unsigned __int64 &, unsigned __int64 &) const;
    void PrepareGrids();
    void ResetGrids();
    void UpdateGridsData(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, const ::NRadEngine::C3Vector &);
    void UpdateGridsData(unsigned int);
    void ValidateAccessToGrids(unsigned int);
    void WipeGrids();
    void TranslateGrids(const ::NRadEngine::C3Vector &);
    static ::NRadEngine::CPhId CreateProxyBody(::NRadEngine::CPhZone &, ::NRadEngine::CPhId, unsigned int);
    void SwitchToSphereEffect();
    void AirToParticle(unsigned __int64, ::NRadEngine::CPhZone &, ::NRadEngine::C3Vector, const ::NRadEngine::CPlane &);
    void AirToParticles(const ::NRadEngine::C3Vector &, const ::NRadEngine::CPlane &);
    void AirToTriangle_(::NRadEngine::CPhZone &, const ::NRadEngine::CPhTriangle &, const ::NRadEngine::C3Vector &, float, const ::NRadEngine::C3Vector &, float);
    void AirToTriangle(unsigned __int64, ::NRadEngine::CPhZone &, const ::NRadEngine::C3Vector &, const ::NRadEngine::CPlane &);
    void AirToTriangles(const ::NRadEngine::C3Vector &, const ::NRadEngine::CPlane &);
    void ApplyAirEffects();
public:
    ::NRadEngine::CPhAtmosphere & Atmosphere() const;
protected:
    void MomentaTransfersRange(::NRadEngine::SPhMomentaTask *);
    void MomentaTransfers();
    void SetDynamicMode_();
    void SetStaticMode_();
    void SetEffectBody_();
    void BeAwake_(unsigned int, unsigned int);
    void WarpRecover_();
    void ResetFixedTables();
    void ResetExpandingTables();
    void PrepareFixedTables();
    ::NRadEngine::C3Vector SamplePointToLoc_(const ::NRadEngine::CPhSamplePoint &, const ::NRadEngine::CGeoMath::SVectors &) const;
public:
    static ::NRadEngine::CSymbol64 Type_();
    CPhBody(::NRadEngine::CSymbol64 = type_);
    void Destruct_();
    void ResetTransientData();
    void DestroyInternalConstraints();
    void Reset();
    ::NRadEngine::CSymbol64 Name() const;
    void SetName(::NRadEngine::CSymbol64);
    unsigned int IsReady() const;
    void SetupBeforeSync(const ::NRadEngine::SPhBodyData *);
    void SetupAsync(const ::NRadEngine::SPhBodyData *, const ::NRadEngine::SPhBodyInstData &, unsigned int);
    void SetupAfterSync(unsigned int);
    void Setup(const ::NRadEngine::SPhBodyData *, const ::NRadEngine::SPhBodyInstData &, unsigned int);
    void Setup(::NRadEngine::CSymbol64);
    void Setup(unsigned int, unsigned int, ::NRadEngine::CSymbol64);
    void Setup(const ::NRadEngine::CPhBody &, const ::NRadEngine::C3Vector &, const ::NRadEngine::CQuaternion &);
    void SetupParticle(::NRadEngine::CSymbol64, unsigned int);
    void SetupBox(::NRadEngine::C3Vector, ::NRadEngine::C3Vector, ::NRadEngine::CSymbol64, unsigned int);
    void SetupQuad(::NRadEngine::C3Vector *, ::NRadEngine::CSymbol64, unsigned int);
    void SetupTriangle(::NRadEngine::C3Vector *, ::NRadEngine::CSymbol64, unsigned int);
    const ::NRadEngine::SPhBodyData & BodyData() const;
    ::NRadEngine::SPhBodyData & BodyData();
    const ::NRadEngine::CPhGeo & Geo() const;
    ::NRadEngine::CPhGeo & Geo_();
    const ::NRadEngine::CGMaterialFX & Fx() const;
    ::NRadEngine::CPhCompound * Compound() const;
    ::NRadEngine::CPhCompound * Root() const;
    unsigned short CompoundAttachIndex() const;
    void Detach(unsigned int);
    void DetachLocalMode(::NRadEngine::CSymbol64);
    static void Link(::NRadEngine::CPhTarget, ::NRadEngine::CPhTarget, ::NRadEngine::CPhTarget);
    static void Unlink(::NRadEngine::CPhTarget, ::NRadEngine::CPhTarget, ::NRadEngine::CPhTarget);
    unsigned int BodyResourceIndex() const;
    unsigned int HasBones() const;
    ::NRadEngine::SPhBodyData::EInterfereMode InterfereMode() const;
    void SetInterfereMode(::NRadEngine::SPhBodyData::EInterfereMode);
    ::NRadEngine::SPhBodyData::EDistMode DistMode() const;
    void SetDistMode(::NRadEngine::SPhBodyData::EDistMode);
    unsigned int StaticMode() const;
    unsigned int StaticMultibody() const;
    unsigned int DynamicMode() const;
    unsigned int EffectBody() const;
    unsigned int HitDetectionBody() const;
    unsigned int Hidden() const;
    unsigned int Visible() const;
    float ActvPercent() const;
    unsigned int LodAllowSimulate() const;
    unsigned int HasConnectedBodies() const;
    void SetLocallyActive(unsigned int, unsigned int);
    unsigned int Active() const;
    unsigned int Integrates() const;
    unsigned int ReduceForces() const;
    unsigned int HasInertiaFreeMotion() const;
    const ::NRadEngine::CTransfQ & InertiaFreeMotion() const;
    unsigned int Collides() const;
    unsigned int WeakCollision() const;
    unsigned int WeakCollisionTriggered() const;
    unsigned int EarlyFailure() const;
    unsigned int ParticleCollision() const;
    unsigned int EdgeCollision() const;
    unsigned int TriangleCollision() const;
    unsigned int StaticCollision() const;
    unsigned int DynamicCollision() const;
    unsigned int EffectCollision() const;
    unsigned int QueryCollision() const;
    unsigned int VisibleToEvents() const;
    unsigned int FrictionOverride() const;
    unsigned int EnableSubstepping() const;
    unsigned int LodEnabled() const;
    unsigned int ExternalLodEnabled() const;
    unsigned int VisDeactivation() const;
    unsigned int VisEncourageSleeping() const;
    unsigned int DestroyOnDetach() const;
    unsigned int AutomaticStrain() const;
    unsigned int StaticCollisionEvents() const;
    unsigned int DynamicCollisionEvents() const;
    unsigned int EffectCollisionEvents() const;
    unsigned int FeelAccel() const;
    unsigned int FeelForces() const;
    unsigned int CannotSleep() const;
    unsigned int StartsAsleep() const;
    unsigned int Primary() const;
    unsigned int PrimaryCandidate() const;
    unsigned int Deforms() const;
    unsigned int Warped() const;
    unsigned int FeelsZoneMotion() const;
    unsigned int AwakeIfVisible() const;
    float VisibleRange() const;
    unsigned int LastAwakeIfVisibleResult() const;
    unsigned int LastWithinFrustumResult() const;
    unsigned int InternalConstraintsEnabled() const;
    unsigned int ConstraintsEnabled() const;
    unsigned int EncouragedToSleep() const;
    unsigned int EdgeConstraints() const;
    unsigned int OppositeConstraints() const;
    unsigned int LongRangeConstraints() const;
    unsigned int SelfCollConstraints() const;
    unsigned int PressureConstraints() const;
    unsigned int ShapeMatchingConstraints() const;
    unsigned int BendingConstraints() const;
    unsigned int ExtConstraints() const;
    unsigned int FEMConstraints() const;
    unsigned int FEMPlusConstraints() const;
    unsigned int JointConstraints() const;
    unsigned int PinConstraints() const;
    unsigned int SkinConstraints() const;
    unsigned int IsSkinned() const;
    unsigned int SoftEffect() const;
    unsigned int PackedSphereEffect() const;
    unsigned int Iterations() const;
    void SetIntegrates(unsigned int);
    void SetReduceForces(unsigned int);
    void SetInertiaFreeMotion(const ::NRadEngine::CTransfQ &);
    void SetCollides(unsigned int);
    void SetScheduleShapeRecovery(unsigned int);
    void SetLocalCollision(unsigned int);
    void SetWeakCollision(unsigned int);
    void SetEarlyFailure(unsigned int);
    void SetParticleCollision(unsigned int);
    void SetEdgeCollision(unsigned int);
    void SetTriangleCollision(unsigned int);
    void SetStaticCollision(unsigned int);
    void SetDynamicCollision(unsigned int);
    void SetEffectCollision(unsigned int);
    void SetQueryCollision(unsigned int);
    void SetVisibleToEvents(unsigned int);
    void SetFrictionOverride(unsigned int);
    void SetSubsteppingEnabled(unsigned int);
    void SetLodEnabled(unsigned int);
    void SetExternalLodEnabled(unsigned int);
    void SetVisDeactivation(unsigned int);
    void SetVisEncourageSleeping(unsigned int);
    void SetDestroyOnDetach(unsigned int);
    void SetAutomaticStrain(unsigned int);
    void SetStaticCollisionEvents(unsigned int);
    void SetDynamicCollisionEvents(unsigned int);
    void SetEffectCollisionEvents(unsigned int);
    void SetFeelAccel(unsigned int);
    void SetFeelForces(unsigned int);
    void SetCannotSleep(unsigned int);
    void SetStartsAsleep(unsigned int);
    void SetPrimary(unsigned int);
    void SetPrimaryCandidate(unsigned int);
    void SetDeforms(unsigned int);
    void SetWarped(unsigned int, const ::NRadEngine::C3Vector *);
    void SetSkinningRecovery();
    void SetClearVelocity();
    void SetForceSkinDamping();
    void SkinQs();
    void CollapseQs(::NRadEngine::C3Vector);
    void CollapseQs(::NRadEngine::C3Vector *);
    void ClearWarped();
    void SetFeelsZoneMotion(unsigned int);
    void SetHidden(unsigned int);
    void SetVisibility(unsigned int);
    void SetDisableFromCompound(unsigned int);
    void SetLodPercent(float);
    void SetVisibleRange(float);
    void SetLastAwakeIfVisibleResult(unsigned int);
    void SetLastWithinFrustumResult(unsigned int);
    void SetInternalConstraintsEnabled(unsigned int);
    void SetConstraintsEnabled(unsigned int);
    void SetEdgeConstraints(unsigned int);
    void SetOppositeConstraints(unsigned int);
    void SetLongRangeConstraints(unsigned int);
    void SetSelfCollConstraints(unsigned int);
    void SetPressureConstraints(unsigned int);
    void SetShapeMatchingConstraints(unsigned int);
    void SetBendingConstraints(unsigned int);
    void SetFEMConstraints(unsigned int);
    void SetFEMPlusConstraints(unsigned int);
    void SetExtConstraints(unsigned int);
    void SetJointConstraints(unsigned int);
    void SetPinConstraints(unsigned int);
    void SetSkinConstraints(unsigned int);
    unsigned int AttachToHost(::NRadEngine::CSymbol64, ::NRadEngine::CPhTarget);
    unsigned int AttachToHost(::NRadEngine::CPhTarget);
    unsigned int AttachPointBound(::NRadEngine::CSymbol64) const;
    void DetachFromHost(::NRadEngine::CSymbol64);
    void DetachFromAll();
    void SetIterations(unsigned int);
    unsigned int Visualized() const;
    unsigned int VisAlways() const;
    unsigned int Shaded() const;
    unsigned int SmoothShaded() const;
    unsigned int VisIndices() const;
    const ::NRadEngine::C4Vector & VisColor(::NRadEngine::SPhBodyData::EVisColors) const;
    void SetVisualized(unsigned int);
    void SetVisAlways(unsigned int);
    void SetShaded(unsigned int);
    void SetSmoothShaded(unsigned int);
    void SetVisIndices(unsigned int);
    void SetVisColor(::NRadEngine::SPhBodyData::EVisColors, const ::NRadEngine::C4Vector &);
    unsigned int GenerateTetrahedra();
    unsigned int CanGenerateParticles();
    unsigned int CanMergeCoplanarFaces();
    float MinRadiusEdgeRatio();
    float MaxTetraVolume();
    void SetGenerateTetrahedra(unsigned int);
    void SetCanGenerateParticles(unsigned int);
    void SetCanMergeCoplanarFaces(unsigned int);
    void SetMinRadiusEdgeRatio(float);
    void SetMaxTetraVolume(float);
    const ::NRadEngine::CFlagsT<unsigned int,1> & BodyType() const;
    ::NRadEngine::CFlagsT<unsigned int,1> & BodyType();
    const ::NRadEngine::CFlagsT<unsigned int,1> & ColExclude() const;
    ::NRadEngine::CFlagsT<unsigned int,1> & ColExclude();
    const ::NRadEngine::CFlagsT<unsigned int,1> & FriExclude() const;
    ::NRadEngine::CFlagsT<unsigned int,1> & FriExclude();
    const ::NRadEngine::CFlagsT<unsigned int,1> & EventMask() const;
    ::NRadEngine::CFlagsT<unsigned int,1> & EventMask();
    unsigned int BodySet() const;
    void SetBodySet(unsigned int);
    const ::NRadEngine::CFlagsT<unsigned int,1> & BodySetColType() const;
    ::NRadEngine::CFlagsT<unsigned int,1> & BodySetColType();
    const ::NRadEngine::CFlagsT<unsigned int,1> & BodySetColExclude() const;
    ::NRadEngine::CFlagsT<unsigned int,1> & BodySetColExclude();
    float Mass() const;
    float InverseMass() const;
    float Thickness() const;
    float DefMass() const;
    float DefInverseMass() const;
    float Bounciness() const;
    float Density() const;
    float ImpulseStrength() const;
    float ForceStrength() const;
    float RigidCollision() const;
    float RigidImpulses() const;
    float CompoundImpulses() const;
    unsigned int RigidIters() const;
    float DeformLow() const;
    float DeformHigh() const;
    float DeformMax() const;
    float DeformSmooth() const;
    unsigned int DeformIters() const;
    float WeakStrain() const;
    float EarlyStrain() const;
    float LastConstraintStrain() const;
    float LinearDamping() const;
    float RotationDamping() const;
    float DeviationDamping() const;
    float StaticContactDamping() const;
    float DynamicContactDamping() const;
    float StaticFriction() const;
    float DynamicFriction() const;
    float FieldFriction() const;
    float Priority() const;
    float MotionThreshold() const;
    unsigned int MotionDelay() const;
    unsigned int PositionalMotionConstraints() const;
    float SleepThreshold() const;
    unsigned int SleepDelay() const;
    float AirResistance() const;
    float AirFriction() const;
    float AngularVelocityRecovery() const;
    float AngularVelocityRecoveryMax() const;
    float MaxSweptDistance() const;
    float MaxSweptMotion() const;
    float MaxExpansionFactor() const;
    float ImpactVelocity() const;
    unsigned int ImpactDelay() const;
    void SetMass(float, unsigned int);
    void SetThickness(float);
    void SetBounciness(float);
    void SetImpulseStrength(float);
    void SetForceStrength(float);
    void SetRigidCollision(float);
    void SetRigidImpulses(float);
    void SetCompoundImpulses(float);
    void SetRigidIters(unsigned int);
    void SetDeformLow(float);
    void SetDeformHigh(float);
    void SetDeformMax(float);
    void SetDeformSmooth(float);
    void SetDeformIters(unsigned int);
    void SetWeakStrain(float);
    void SetEarlyStrain(float);
    void SetLinearDamping(float);
    void SetRotationDamping(float);
    void SetDeviationDamping(float);
    void SetStaticContactDamping(float);
    void SetDynamicContactDamping(float);
    void SetFrictionMultiplier(float);
    void SetStaticFriction(float);
    void SetDynamicFriction(float);
    void SetFieldFriction(float);
    void SetPriority(float);
    void SetMotionThreshold(float);
    void SetMotionDelay(unsigned int);
    void SetPositionalMotionConstraints(unsigned int);
    void SetSleepThreshold(float);
    void SetSleepDelay(unsigned int);
    void SetAirResistance(float);
    void SetAirFriction(float);
    void SetAngularVelocityRecovery(float);
    void SetAngularVelocityRecoveryMax(float);
    void SetMaxSweptDistance(float);
    void SetMaxExpansionFactor(float);
    void SetImpactVelocity(float);
    void SetImpactDelay(unsigned int);
    void SetForceEnableAllImpactEvents(unsigned int);
    unsigned int ForceEnableAllImpactEvents() const;
    void SetFrictionHack(unsigned int);
    unsigned int FrictionHack() const;
    void SetExtremeValidation(unsigned int);
    unsigned int ExtremeValidation() const;
    float InternalConstraintStrength() const;
    float AttachmentConstraintStrength() const;
    float EdgeConstraintsK() const;
    float OppositeConstraintsK() const;
    float LongRangeConstraintsK() const;
    float LongRangeConstraintsRetract() const;
    float SelfCollConstraintsK() const;
    unsigned int SelfCollConstraintsIterations() const;
    unsigned int SelfCollConstraintsSubIterations() const;
    unsigned int SelfCollMaxNeighbors() const;
    float SelfCollFriction() const;
    float PolarizationK() const;
    float Pressure() const;
    float PressureConvergence() const;
    float PressureConstraintsK() const;
    float ShapeMatchingConstraintsK() const;
    float BendingConstraintsK() const;
    float ExtConstraintsK() const;
    float FEMConstraintsK() const;
    float FEMPlusConstraintsK() const;
    float JointConstraintsK() const;
    float PinConstraintsK() const;
    float SkinConstraintsK() const;
    void SetInternalConstraintStrength(float);
    void SetAttachmentConstraintStrength(float);
    void SetEdgeConstraintsK(float);
    void SetOppositeConstraintsK(float);
    void SetLongRangeConstraintsK(float);
    void SetLongRangeConstraintsRetract(float);
    void SetLongRangeConstraintsRetractPercent(float);
    void SetSelfCollConstraintsK(float);
    void SetSelfCollConstraintsIterations(unsigned int);
    void SetSelfCollConstraintsSubIterations(unsigned int);
    void SetSelfCollMaxNeighbors(unsigned int);
    void SetSelfCollFriction(float);
    void SetPolarizationK(float);
    void SetPressure(float);
    void SetPressureConvergence(float);
    void SetPressureConstraintsK(float);
    void SetShapeMatchingConstraintsK(float);
    void SetBendingConstraintsK(float);
    void SetExtConstraintsK(float);
    void SetFEMConstraintsK(float);
    void SetFEMPlusConstraintsK(float);
    void SetJointConstraintsK(float);
    void SetPinConstraintsK(float);
    void SetSkinConstraintsK(float);
    unsigned int FeelsForceFields() const;
    void SetFeelsForceFields(unsigned int);
    unsigned int ForceFieldCollision() const;
    void SetForceFieldCollision(unsigned int);
    unsigned int ForceFieldCollisionIterations() const;
    void SetForceFieldCollisionIterations(unsigned int);
    unsigned int ForceFieldCollisionSubIterations() const;
    void SetForceFieldCollisionSubIterations(unsigned int);
    void SetSkeleton(const ::NRadEngine::CPhTarget &);
    ::NRadEngine::CPhTarget Skeleton() const;
    void SetStaticMode();
    void SetDynamicMode();
    void SetEffectBody();
    void Touch();
    unsigned int HasMotion() const;
    unsigned int Asleep() const;
    unsigned __int64 AsleepSince() const;
    unsigned int CanGoToSleep() const;
    void GoToSleep(unsigned int);
    void GoToSleepDeferred();
    void WakeUp(unsigned int);
    void WakeUp_(unsigned int);
    void WakeUpDeferred();
    void ResetMotion();
    void ResetHysteresis(unsigned int);
    unsigned __int64 SleepHysteresis() const;
    unsigned __int64 MotionHysteresis() const;
    const ::NRadEngine::C3Vector & FrozenOffset(unsigned __int64) const;
    ::NRadEngine::CTable<::NRadEngine::C3Vector> & FrozenOffsets();
    const ::NRadEngine::CTable<::NRadEngine::C3Vector> & FrozenOffsets() const;
    unsigned __int64 NumParticles() const;
    unsigned __int64 NumTriangles() const;
    unsigned __int64 NumSurfaceTriangles() const;
    unsigned __int64 StaticMultibodyBaseIndex() const;
    unsigned short StaticMultibodyParticle(unsigned __int64) const;
    unsigned short StaticMultibodyEdge(unsigned __int64) const;
    unsigned short StaticMultibodyTriangle(unsigned __int64) const;
    void Accumulate(const ::NRadEngine::C3Vector &, unsigned __int64);
    void Accumulate(const ::NRadEngine::C3Vector &, unsigned __int64, float);
    void AccumulateWithSkin(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, unsigned __int64, float);
    void AccumulateNoMutex(const ::NRadEngine::C3Vector &, unsigned __int64);
    void AccumulateNoMutex(const ::NRadEngine::C3Vector &, unsigned __int64, float);
    ::NRadEngine::CGeoMath::SVectors DefRange() const;
    ::NRadEngine::CGeoMath::SVectors QRange() const;
    ::NRadEngine::CGeoMath::SVectors PRange() const;
    ::NRadEngine::CGeoMath::SVectors SkinRange() const;
    ::NRadEngine::CGeoMath::SLerpVectors LerpRange(float) const;
    ::NRadEngine::CGeoMath::SVectors VelRange() const;
    ::NRadEngine::CGeoMath::SVectors OffRange() const;
    ::NRadEngine::CGeoMath::SVectors FrozenOffRange() const;
    ::NRadEngine::CGeoMath::STriangles<unsigned int> TriRange() const;
    ::NRadEngine::CGeoMath::STriangles<unsigned int> BTriRange() const;
    void SetStaticTransform(const ::NRadEngine::CTransfQ &);
    ::NRadEngine::C3Vector PosImmediate() const;
    ::NRadEngine::C3Vector PosDelta() const;
    ::NRadEngine::C3Vector PosGoal() const;
    void MoveImmediate(const ::NRadEngine::C3Vector &, unsigned int, unsigned int, unsigned int);
    void OffsetParticles_(const ::NRadEngine::C3Vector &, unsigned int);
    void MoveGoal(const ::NRadEngine::C3Vector &);
    void SetPosImmediate(const ::NRadEngine::C3Vector &, unsigned int, unsigned int, unsigned int);
    void SetPosGoal(const ::NRadEngine::C3Vector &);
    ::NRadEngine::C3Vector COMImmediate() const;
    ::NRadEngine::C3Vector COMPrevious() const;
    ::NRadEngine::C3Vector COMGoal() const;
    ::NRadEngine::C3Vector COMOffset() const;
    void SetCOMImmediate(const ::NRadEngine::C3Vector &, unsigned int, unsigned int, unsigned int);
    void SetCOMGoal(const ::NRadEngine::C3Vector &);
    void ReloadAt(const ::NRadEngine::C3Vector &, const ::NRadEngine::CQuaternion &);
    ::NRadEngine::CFlagsT<unsigned int,1> & StaticContactMask();
    ::NRadEngine::CFlagsT<unsigned int,1> StaticContactMask() const;
    float StaticContactPressure() const;
    unsigned int HasStaticContact() const;
    ::NRadEngine::C3Vector StaticContactPoint() const;
    ::NRadEngine::C3Vector StaticContactSupportPoint() const;
    ::NRadEngine::C3Vector StaticContactNormal() const;
    ::NRadEngine::C3Vector StaticContactClosingVel() const;
    float StaticContactImpactSpeed() const;
    ::NRadEngine::C3Vector StaticContactImpactVel() const;
    ::NRadEngine::CFlagsT<unsigned int,1> & DynamicContactMask();
    ::NRadEngine::CFlagsT<unsigned int,1> DynamicContactMask() const;
    float DynamicContactPressure() const;
    unsigned int HasDynamicContact() const;
    ::NRadEngine::C3Vector DynamicContactPoint() const;
    ::NRadEngine::C3Vector DynamicContactSupportPoint() const;
    ::NRadEngine::C3Vector DynamicContactNormal() const;
    ::NRadEngine::C3Vector DynamicContactClosingVel() const;
    float DynamicContactImpactSpeed() const;
    ::NRadEngine::C3Vector DynamicContactImpactVel() const;
    float ContactPressure() const;
    unsigned int HasContact() const;
    ::NRadEngine::C3Vector ContactPoint() const;
    ::NRadEngine::C3Vector ContactSupportPoint() const;
    ::NRadEngine::C3Vector ContactNormal() const;
    ::NRadEngine::C3Vector ContactClosingVel() const;
    float ContactImpactSpeed() const;
    ::NRadEngine::C3Vector ContactImpactVel() const;
    ::NRadEngine::C3Vector Velocity() const;
    ::NRadEngine::C3Vector PrevVelocity() const;
    ::NRadEngine::C3Vector AngularVelocity() const;
    ::NRadEngine::C3Vector LastVelocityCorrection() const;
    void ClearVelocity();
    void SetVelocity(const ::NRadEngine::C3Vector &, unsigned int);
    void OffsetVelocity(const ::NRadEngine::C3Vector &, unsigned int);
    void SetAngLinVelocity(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float);
    void OffsetAngularVelocity(const ::NRadEngine::C3Vector &);
    unsigned int GetAngLinVelRelative(const ::NRadEngine::C3Vector &, ::NRadEngine::C3Vector &, ::NRadEngine::C3Vector &) const;
    void SetAngLinVelRelative(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float);
    ::NRadEngine::CQuaternion OrientImmediate() const;
    ::NRadEngine::CQuaternion OrientPrevious() const;
    ::NRadEngine::CQuaternion OrientDelta() const;
    ::NRadEngine::CQuaternion OrientGoal() const;
    void RotateImmediate(const ::NRadEngine::CQuaternion &, unsigned int, unsigned int, unsigned int);
    void Rotate(const ::NRadEngine::CQuaternion &);
    void SetOrientImmediate(const ::NRadEngine::CQuaternion &, unsigned int, unsigned int, unsigned int);
    void SetOrientGoal(const ::NRadEngine::CQuaternion &);
    void ReplaceRigidFrameDeferred(::NRadEngine::C3Vector, ::NRadEngine::CQuaternion, ::NRadEngine::C3Vector, ::NRadEngine::C3Vector);
    ::NRadEngine::CTransfQ & ParentTransform();
    const ::NRadEngine::CTransfQ & ParentTransform() const;
    void PerParticleNormals(::NRadEngine::CSimpleTable<::NRadEngine::C3Vector> &) const;
    void PerParticleNormals(::NRadEngine::CSimpleTable<::NRadEngine::C3Vector> &, const ::NRadEngine::CTable<::NRadEngine::C3Vector> &, const ::NRadEngine::CTable<::NRadEngine::CPhTriangle> &) const;
    void Revert();
    void FreezeConstraints();
    void FreezeToAttachPoints();
    void AbsoluteFreeze();
    void Freeze(unsigned int);
    void RecoverSkinning();
    ::NRadEngine::CTransfQ Frame() const;
    ::NRadEngine::CTransfQ PosFrame() const;
    unsigned int ComputeParticleFrame(unsigned __int64, ::NRadEngine::C34Matrix &) const;
    ::NRadEngine::C3Vector ComputeSampleNormal(const ::NRadEngine::CPhSamplePoint &) const;
    unsigned int ComputeSampleOrient(const ::NRadEngine::CPhSamplePoint &, ::NRadEngine::CQuaternion &, ::NRadEngine::CGeoMath::SEigenBasis &) const;
    unsigned int ComputeSampleFrame(const ::NRadEngine::CPhSamplePoint &, ::NRadEngine::C34Matrix &) const;
    unsigned int FrameToSampleRelative(const ::NRadEngine::CPhSamplePoint &, ::NRadEngine::C34Matrix &, ::NRadEngine::CGeoMath::SEigenBasis &) const;
    unsigned int SampleRelativeToFrame(const ::NRadEngine::CPhSamplePoint &, ::NRadEngine::C34Matrix &, ::NRadEngine::CGeoMath::SEigenBasis &) const;
    unsigned int ComputeGeoAttachFrame(unsigned __int64, ::NRadEngine::C34Matrix &) const;
    unsigned int ComputeGeoAttachFrame(::NRadEngine::CSymbol64, ::NRadEngine::C34Matrix &) const;
    unsigned int ComputeGeoAttachRigidPlacement(::NRadEngine::C34Matrix &, ::NRadEngine::C3Vector &) const;
    unsigned int ComputeAttachFrame(unsigned __int64, ::NRadEngine::C34Matrix &) const;
    unsigned int ComputeAttachFrame(::NRadEngine::CSymbol64, ::NRadEngine::C34Matrix &) const;
    unsigned int ComputeAttachRigidPlacement(::NRadEngine::C34Matrix &) const;
    const ::NRadEngine::C33Matrix & InertiaTensor() const;
    const ::NRadEngine::C33Matrix & InverseInertiaTensor() const;
    float Volume() const;
    ::NRadEngine::CKDop<3> Hull(unsigned short) const;
    ::NRadEngine::CBox Bounds() const;
    ::NRadEngine::CSphere BoundingSphere() const;
    ::NRadEngine::CSphere DefBoundingSphere() const;
    ::NRadEngine::CBox ComputedBounds() const;
    unsigned int HasTriDOP(unsigned __int64, unsigned int) const;
    unsigned int HasParDOP(unsigned __int64, unsigned int) const;
    unsigned int HasEdgDOP(unsigned __int64, unsigned int) const;
    const ::NRadEngine::CKDop<3> & TriDOP(unsigned __int64, unsigned int);
    const ::NRadEngine::CKDop<3> & ParDOP(unsigned __int64, unsigned int);
    const ::NRadEngine::CKDop<3> & EdgDOP(unsigned __int64, unsigned int);
    float ScaleImmediate() const;
    float ScaleImmediate(const ::NRadEngine::C3Vector &) const;
    float GoalScale() const;
    void SetScaleImmediate(float, unsigned int, unsigned int);
    void SetGoalScale(float, unsigned int);
    ::NRadEngine::CQuaternion Polarization() const;
    void RotatePolarization(const ::NRadEngine::CQuaternion &);
    void SetPolarization(const ::NRadEngine::CQuaternion &, unsigned int);
    float StrainVolumetric() const;
    float StrainLinear() const;
    float StrainLinear(const ::NRadEngine::C3Vector &) const;
    float StrainBending() const;
    float DeformationRate() const;
    float ShapeMul() const;
    void SetShapeMul(float);
    float FEMMul() const;
    void SetFEMMul(float);
    float ClustMul() const;
    void SetClustMul(float);
    float DistMul() const;
    void SetDistMul(float);
    float PressureMul() const;
    void SetPressureMul(float);
    float VolumeMul() const;
    void SetVolumeMul(float);
    void AccumulateCompoundStrain(float);
    void ProcessCompoundStrain(float);
    ::NRadEngine::CTable<::NRadEngine::CPhParticle> & Particles();
    const ::NRadEngine::CTable<::NRadEngine::CPhParticle> & Particles() const;
    ::NRadEngine::CTable<::NRadEngine::CPhParticleQ> & ParticleQs();
    const ::NRadEngine::CTable<::NRadEngine::CPhParticleQ> & ParticleQs() const;
    void SetParticleIndex(unsigned __int64);
    unsigned __int64 ParticleIndex() const;
    ::NRadEngine::C3Vector ParticleImmediate(unsigned __int64) const;
    ::NRadEngine::C3Vector ParticleGoal(unsigned __int64) const;
    void SetParticleImmediate(const ::NRadEngine::C3Vector &, unsigned __int64, unsigned int, unsigned int, unsigned int);
    void SetParticleGoal(const ::NRadEngine::C3Vector &, unsigned __int64);
    void SetCachedFrame(const ::NRadEngine::C3Vector &, const ::NRadEngine::CQuaternion &, unsigned int);
    void ShapeMatch(float, unsigned int);
    void ShapeMatch(const ::NRadEngine::C3Vector &, const ::NRadEngine::CQuaternion &, float, unsigned int);
    const ::NRadEngine::CTable<::NRadEngine::CPhTriangleX> & ExtTriangles() const;
    const ::NRadEngine::CTable<::NRadEngine::SPhAttachHost> & AttachHosts() const;
    void UpdateCachedMassProperties(unsigned int, unsigned int, unsigned int);
    void UpdateRigidBindings();
    void UpdateCachedWorldTransform();
    void UpdateCachedHull();
    void UpdateCachedPosition();
    void UpdateCachedOrientation();
    void UpdateCachedFrame();
    void UpdateCachedVolume();
    void UpdateCachedStrain();
    void UpdateCachedVelocity();
    void UpdateCachedVelocity(const ::NRadEngine::C3Vector &);
    void UpdateCachedData(unsigned int);
    unsigned int SetupGridsDataHeartbeat(unsigned __int64);
    unsigned int SetupCachedHullHeartbeat(unsigned __int64);
    void RefreshScriptRef();
    void StoreSkinningTransform(::NRadEngine::C4Vector *, unsigned __int64, ::NRadEngine::C34Matrix, const ::NRadEngine::C34Matrix &);
    void AddSkinnedParticleJoint(::NRadEngine::C4Vector *, unsigned __int64, unsigned __int64, unsigned __int64);
    ::NRadEngine::C3Vector ComputeParticleNormal(unsigned __int64) const;
    void PrepareParticleSkinning(unsigned __int64, ::NRadEngine::C34Matrix &) const;
    void PrepareParticleOrient(unsigned __int64, ::NRadEngine::C34Matrix &, float) const;
    void PrepareParticleSkinningEdges(::NRadEngine::C34Matrix *);
    void PrepareParticleSkinningTriangles(::NRadEngine::C34Matrix *);
    void ComputeActiveParticleSkinning(::NRadEngine::C4Vector *, const ::NRadEngine::C34Matrix &);
    void ComputeSkinnedParticleSkinning(::NRadEngine::C4Vector *, const ::NRadEngine::C34Matrix &);
    void ComputeRigidParticleSkinning(::NRadEngine::C4Vector *);
    void ComputeParticleSkinning(::NRadEngine::C4Vector *, const ::NRadEngine::C34Matrix &);
    void ComputeAnchorSkinning(::NRadEngine::C4Vector *, const ::NRadEngine::C34Matrix &);
    void ComputeClusterSkinning(::NRadEngine::C4Vector *, const ::NRadEngine::C34Matrix &);
    void ComputeBodySkinning(::NRadEngine::C4Vector *, const ::NRadEngine::C34Matrix &);
    void ModifySkinAttrs(float, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    void CommitSkinAttrs(::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64, ::NRadEngine::CSymbol64);
    void UpdateSkinningInfo(::NRadEngine::C4Vector *, const ::NRadEngine::C34Matrix &);
    unsigned int UpdateSkinRadiusModifierByName(::NRadEngine::CSymbol64, float);
    unsigned int UpdateSkinRadiusModifierByIndex(unsigned __int64, float);
    void UpdateSkinAttrs();
    void SetGoalElapsed(float);
    float LocalTimeScale() const;
    void SetLocalTimeScale(float);
    float TimeScale() const;
    float PrevTimeScale() const;
    const ::NRadEngine::C3Vector & NetForce() const;
    void SetNetForce(const ::NRadEngine::C3Vector &);
    void AddToNetForce(const ::NRadEngine::C3Vector &);
    const ::NRadEngine::C3Vector & NetAccel() const;
    void SetNetAccel(const ::NRadEngine::C3Vector &);
    void AddToNetAccel(const ::NRadEngine::C3Vector &);
    unsigned int UseOverrideAccel() const;
    void SetUseOverrideAccel(unsigned int);
    unsigned int UseShapeOverride() const;
    void SetUseShapeOverride(unsigned int);
    void PrepareShapeOverride();
    const ::NRadEngine::C3Vector & OverrideAccel() const;
    void SetOverrideAccel(const ::NRadEngine::C3Vector &);
    const ::NRadEngine::C3Vector & LastAccel() const;
    void SetLastAccel(const ::NRadEngine::C3Vector &);
    ::NRadEngine::CTable<::NRadEngine::C3Vector> & ParticleVelocities();
    const ::NRadEngine::CTable<::NRadEngine::C3Vector> & ParticleVelocities() const;
    const ::NRadEngine::CTable<::NRadEngine::C3Vector> & PrevParticleVelocities() const;
    const ::NRadEngine::CTable<::NRadEngine::CPhTarget> & ConstraintBodies() const;
    const ::NRadEngine::CTable<::NRadEngine::CPhTarget> & ExternalConstraints() const;
    const ::NRadEngine::CTable<::NRadEngine::CPhTarget> & ConsEvents() const;
    unsigned int Interferes(const ::NRadEngine::CSphere &) const;
    unsigned int Interferes(const ::NRadEngine::COBB &) const;
    unsigned int Interferes(const ::NRadEngine::CBox &) const;
    unsigned int ApplySoftImpulse(const ::NRadEngine::CPhSamplePoint &, const ::NRadEngine::C3Vector &);
    unsigned int ApplyRigidImpulse(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    unsigned int ApplyImpulse(const ::NRadEngine::C3Vector &, const ::NRadEngine::CPhSamplePoint &, const ::NRadEngine::C3Vector &);
    unsigned int ApplyBlast(::NRadEngine::C3Vector);
    void ApplyFrameChange(const ::NRadEngine::C34Matrix &, float, float);
    ::NRadEngine::C3Vector SamplePointToLoc(const ::NRadEngine::CPhSamplePoint &) const;
    ::NRadEngine::C3Vector SamplePointToGeoLoc(const ::NRadEngine::CPhSamplePoint &) const;
    ::NRadEngine::C3Vector TriangleNormal(unsigned int) const;
    ::NRadEngine::C3Vector SamplePointToNorm(const ::NRadEngine::CPhSamplePoint &) const;
    ::NRadEngine::C3Vector SupportMap(const ::NRadEngine::C3Vector &) const;
    ::NRadEngine::C3Vector ProjectedSupportMap(const ::NRadEngine::C3Vector &) const;
    float SupportDistance(const ::NRadEngine::C3Vector &) const;
    ::NRadEngine::CPresence * Context() const;
    void SetContext(::NRadEngine::CPresence *);
    unsigned __int64 IntContext() const;
    void SetIntContext(unsigned __int64);
    void IncrConstraints(const ::NRadEngine::CPhTarget &);
    void DecrConstraints(const ::NRadEngine::CPhTarget &);
    unsigned int Constraints() const;
    void AddConstraintEvent(const ::NRadEngine::CPhTarget &);
    void RemoveConstraintEvent(const ::NRadEngine::CPhTarget &);
    void RemoveAllConstraintEvents();
    void ForceExitEvents();
    void ReplaceOrExitEvents(const ::NRadEngine::CPhBody &);
    void TakeGeoSnapshot(::NRadEngine::CTable<::NRadEngine::C3Vector> &, ::NRadEngine::CTable<::NRadEngine::C3Vector> &);
    void GoToTimeT_(float);
    static unsigned int BodiesIntersect(const ::NRadEngine::CPhBody &, const ::NRadEngine::CPhBody &, unsigned int, unsigned short);
    unsigned int QueryBodyOfInterest() const;
    void SetQueryBodyOfInterest();
    void ClearQueryBodyOfInterest();
    void SetSettingUp(unsigned int);
    unsigned int RTag_() const;
    unsigned int & RTag_();
    void SetCompound(const ::NRadEngine::CPhCompound &, unsigned short);
    const ::NRadEngine::CTable<::NRadEngine::CSparseGrid *> & Grids() const;
    unsigned __int64 MemoryUsage() const;
    void MemoryUsage(::NRadEngine::SPhBodyMemoryUsage &) const;
protected:
    template <class T0> void Translate_(T0 &, const ::NRadEngine::C3Vector &);
    template <class TABLE> friend struct SPhTranslateTask;
    friend class CPhSkeleton;
    friend class CPhScript;
    friend class CPhBodyReadParticles;
    friend class CPhCompound;
    friend class CPhMidPhase;
    friend class CPhZone;
    friend struct SPhVxRayQuery;
    friend struct SPhSphereEffectHullsTask;
    friend struct SPhContactDampingTask;
    friend struct SPhBodyBoundsTask;
    friend struct SPhBodyMoveToTimeTask;
    friend struct SPhBodyAdvanceTask;
    friend struct SPhVxGlobalSolverField;
    friend struct SPhBodyIDPTask;
    friend struct SPhBodyRSBTask;
    friend struct SPhBodyMotionTask;
    friend struct SPhBodyInternalTask;
    friend struct SPhHitDetectionBodyTask;
    friend struct SPhSphereEffectStepTask;
    friend struct SPhEffectMotionTask;
    friend struct SPhEvalCollisionsTask;
    friend struct SPhResCollisionsTask;
    friend struct SPhBodySweptHullTask;
    friend struct SPhBodyFinalizeTask;
    friend struct SPhSphereEffectSearchTask;
    friend struct SPhProjectBodyHostAttachmentTask;
    friend struct SPhUpdateTriTask;
    friend struct SPhVxEffSphereDynamics;
    friend struct SPhAirParticlesTask;
    friend struct SPhAirTrianglesTask;
    friend struct SPhMomentaTask;
    friend struct SPhVxEffSphereBroad;
    friend struct SPhLongRangeTask;
    friend struct SPhSkinCollQuery;
    friend struct SPhEdgeDeltaParms;
    friend struct SPhDeltaParms;
    friend struct SPhSphereEffectsDynamicsTask;
    friend struct SPhProjectBodyHardConstraintsTask;
    friend struct SPhNarrowUpdateDOPsTask;
    friend class CPhSphereCollCand;
    friend struct SPhApplyContactDampingTask;
};
}
static_assert(sizeof(::NRadEngine::CPhBody) == 4272, "sizeof NRadEngine::CPhBody");
static_assert(offsetof(::NRadEngine::CPhBody, data) == 56, "offsetof NRadEngine::CPhBody::data");
static_assert(offsetof(::NRadEngine::CPhBody, prev) == 888, "offsetof NRadEngine::CPhBody::prev");
static_assert(offsetof(::NRadEngine::CPhBody, next) == 892, "offsetof NRadEngine::CPhBody::next");
static_assert(offsetof(::NRadEngine::CPhBody, bodyclass) == 896, "offsetof NRadEngine::CPhBody::bodyclass");
static_assert(offsetof(::NRadEngine::CPhBody, compound) == 904, "offsetof NRadEngine::CPhBody::compound");
static_assert(offsetof(::NRadEngine::CPhBody, compoundi) == 928, "offsetof NRadEngine::CPhBody::compoundi");
static_assert(offsetof(::NRadEngine::CPhBody, rbounds) == 930, "offsetof NRadEngine::CPhBody::rbounds");
static_assert(offsetof(::NRadEngine::CPhBody, numcons) == 932, "offsetof NRadEngine::CPhBody::numcons");
static_assert(offsetof(::NRadEngine::CPhBody, skinoverblend) == 936, "offsetof NRadEngine::CPhBody::skinoverblend");
static_assert(offsetof(::NRadEngine::CPhBody, longrangeretract) == 940, "offsetof NRadEngine::CPhBody::longrangeretract");
static_assert(offsetof(::NRadEngine::CPhBody, skinoverradcl) == 944, "offsetof NRadEngine::CPhBody::skinoverradcl");
static_assert(offsetof(::NRadEngine::CPhBody, skinoverbackcl) == 952, "offsetof NRadEngine::CPhBody::skinoverbackcl");
static_assert(offsetof(::NRadEngine::CPhBody, skinoverfrontcl) == 960, "offsetof NRadEngine::CPhBody::skinoverfrontcl");
static_assert(offsetof(::NRadEngine::CPhBody, skel) == 968, "offsetof NRadEngine::CPhBody::skel");
static_assert(offsetof(::NRadEngine::CPhBody, itmem) == 992, "offsetof NRadEngine::CPhBody::itmem");
static_assert(offsetof(::NRadEngine::CPhBody, itmemsize) == 1000, "offsetof NRadEngine::CPhBody::itmemsize");
static_assert(offsetof(::NRadEngine::CPhBody, itfixedmem) == 1008, "offsetof NRadEngine::CPhBody::itfixedmem");
static_assert(offsetof(::NRadEngine::CPhBody, particles) == 1032, "offsetof NRadEngine::CPhBody::particles");
static_assert(offsetof(::NRadEngine::CPhBody, particleqs) == 1088, "offsetof NRadEngine::CPhBody::particleqs");
static_assert(offsetof(::NRadEngine::CPhBody, pvelvects) == 1144, "offsetof NRadEngine::CPhBody::pvelvects");
static_assert(offsetof(::NRadEngine::CPhBody, predvelvects) == 1200, "offsetof NRadEngine::CPhBody::predvelvects");
static_assert(offsetof(::NRadEngine::CPhBody, prevvelvects) == 1256, "offsetof NRadEngine::CPhBody::prevvelvects");
static_assert(offsetof(::NRadEngine::CPhBody, pvelcorrs) == 1312, "offsetof NRadEngine::CPhBody::pvelcorrs");
static_assert(offsetof(::NRadEngine::CPhBody, pclextras) == 1368, "offsetof NRadEngine::CPhBody::pclextras");
static_assert(offsetof(::NRadEngine::CPhBody, offsets) == 1424, "offsetof NRadEngine::CPhBody::offsets");
static_assert(offsetof(::NRadEngine::CPhBody, trixt) == 1480, "offsetof NRadEngine::CPhBody::trixt");
static_assert(offsetof(::NRadEngine::CPhBody, trilocks) == 1536, "offsetof NRadEngine::CPhBody::trilocks");
static_assert(offsetof(::NRadEngine::CPhBody, ttridops) == 1592, "offsetof NRadEngine::CPhBody::ttridops");
static_assert(offsetof(::NRadEngine::CPhBody, tpardops) == 1648, "offsetof NRadEngine::CPhBody::tpardops");
static_assert(offsetof(::NRadEngine::CPhBody, tedgdops) == 1704, "offsetof NRadEngine::CPhBody::tedgdops");
static_assert(offsetof(::NRadEngine::CPhBody, ttridoplocks) == 1760, "offsetof NRadEngine::CPhBody::ttridoplocks");
static_assert(offsetof(::NRadEngine::CPhBody, skinparts) == 1816, "offsetof NRadEngine::CPhBody::skinparts");
static_assert(offsetof(::NRadEngine::CPhBody, skinattrs) == 1872, "offsetof NRadEngine::CPhBody::skinattrs");
static_assert(offsetof(::NRadEngine::CPhBody, goalelapseds) == 1928, "offsetof NRadEngine::CPhBody::goalelapseds");
static_assert(offsetof(::NRadEngine::CPhBody, fgready) == 1932, "offsetof NRadEngine::CPhBody::fgready");
static_assert(offsetof(::NRadEngine::CPhBody, fgrids) == 1936, "offsetof NRadEngine::CPhBody::fgrids");
static_assert(offsetof(::NRadEngine::CPhBody, gridslock) == 1992, "offsetof NRadEngine::CPhBody::gridslock");
static_assert(offsetof(::NRadEngine::CPhBody, gridsgroup_) == 2008, "offsetof NRadEngine::CPhBody::gridsgroup_");
static_assert(offsetof(::NRadEngine::CPhBody, conbods) == 2016, "offsetof NRadEngine::CPhBody::conbods");
static_assert(offsetof(::NRadEngine::CPhBody, extcons) == 2072, "offsetof NRadEngine::CPhBody::extcons");
static_assert(offsetof(::NRadEngine::CPhBody, consevts) == 2128, "offsetof NRadEngine::CPhBody::consevts");
static_assert(offsetof(::NRadEngine::CPhBody, locmodeidx) == 2184, "offsetof NRadEngine::CPhBody::locmodeidx");
static_assert(offsetof(::NRadEngine::CPhBody, attachhosts) == 2240, "offsetof NRadEngine::CPhBody::attachhosts");
static_assert(offsetof(::NRadEngine::CPhBody, ctedge) == 2296, "offsetof NRadEngine::CPhBody::ctedge");
static_assert(offsetof(::NRadEngine::CPhBody, ctopposite) == 2300, "offsetof NRadEngine::CPhBody::ctopposite");
static_assert(offsetof(::NRadEngine::CPhBody, ctshapematch) == 2304, "offsetof NRadEngine::CPhBody::ctshapematch");
static_assert(offsetof(::NRadEngine::CPhBody, ctbend) == 2308, "offsetof NRadEngine::CPhBody::ctbend");
static_assert(offsetof(::NRadEngine::CPhBody, ctfem) == 2312, "offsetof NRadEngine::CPhBody::ctfem");
static_assert(offsetof(::NRadEngine::CPhBody, ctfemplus) == 2316, "offsetof NRadEngine::CPhBody::ctfemplus");
static_assert(offsetof(::NRadEngine::CPhBody, ctclusters) == 2320, "offsetof NRadEngine::CPhBody::ctclusters");
static_assert(offsetof(::NRadEngine::CPhBody, ctpressure) == 2324, "offsetof NRadEngine::CPhBody::ctpressure");
static_assert(offsetof(::NRadEngine::CPhBody, ctstrength) == 2328, "offsetof NRadEngine::CPhBody::ctstrength");
static_assert(offsetof(::NRadEngine::CPhBody, attachctk) == 2332, "offsetof NRadEngine::CPhBody::attachctk");
static_assert(offsetof(::NRadEngine::CPhBody, avelcor) == 2336, "offsetof NRadEngine::CPhBody::avelcor");
static_assert(offsetof(::NRadEngine::CPhBody, velcorq) == 2348, "offsetof NRadEngine::CPhBody::velcorq");
static_assert(offsetof(::NRadEngine::CPhBody, comp) == 2360, "offsetof NRadEngine::CPhBody::comp");
static_assert(offsetof(::NRadEngine::CPhBody, comq) == 2372, "offsetof NRadEngine::CPhBody::comq");
static_assert(offsetof(::NRadEngine::CPhBody, comv) == 2384, "offsetof NRadEngine::CPhBody::comv");
static_assert(offsetof(::NRadEngine::CPhBody, comvq) == 2396, "offsetof NRadEngine::CPhBody::comvq");
static_assert(offsetof(::NRadEngine::CPhBody, compartp) == 2408, "offsetof NRadEngine::CPhBody::compartp");
static_assert(offsetof(::NRadEngine::CPhBody, compartq) == 2420, "offsetof NRadEngine::CPhBody::compartq");
static_assert(offsetof(::NRadEngine::CPhBody, replacecom) == 2432, "offsetof NRadEngine::CPhBody::replacecom");
static_assert(offsetof(::NRadEngine::CPhBody, replacelvel) == 2444, "offsetof NRadEngine::CPhBody::replacelvel");
static_assert(offsetof(::NRadEngine::CPhBody, replaceavel) == 2456, "offsetof NRadEngine::CPhBody::replaceavel");
static_assert(offsetof(::NRadEngine::CPhBody, replaceori) == 2468, "offsetof NRadEngine::CPhBody::replaceori");
static_assert(offsetof(::NRadEngine::CPhBody, geotoworld) == 2484, "offsetof NRadEngine::CPhBody::geotoworld");
static_assert(offsetof(::NRadEngine::CPhBody, qgeotoworld) == 2532, "offsetof NRadEngine::CPhBody::qgeotoworld");
static_assert(offsetof(::NRadEngine::CPhBody, it) == 2580, "offsetof NRadEngine::CPhBody::it");
static_assert(offsetof(::NRadEngine::CPhBody, iit) == 2616, "offsetof NRadEngine::CPhBody::iit");
static_assert(offsetof(::NRadEngine::CPhBody, vol) == 2652, "offsetof NRadEngine::CPhBody::vol");
static_assert(offsetof(::NRadEngine::CPhBody, transform) == 2656, "offsetof NRadEngine::CPhBody::transform");
static_assert(offsetof(::NRadEngine::CPhBody, dop) == 2688, "offsetof NRadEngine::CPhBody::dop");
static_assert(offsetof(::NRadEngine::CPhBody, qdop) == 2760, "offsetof NRadEngine::CPhBody::qdop");
static_assert(offsetof(::NRadEngine::CPhBody, pdop) == 2832, "offsetof NRadEngine::CPhBody::pdop");
static_assert(offsetof(::NRadEngine::CPhBody, intmotion) == 2904, "offsetof NRadEngine::CPhBody::intmotion");
static_assert(offsetof(::NRadEngine::CPhBody, volstrain) == 2908, "offsetof NRadEngine::CPhBody::volstrain");
static_assert(offsetof(::NRadEngine::CPhBody, linstrain) == 2912, "offsetof NRadEngine::CPhBody::linstrain");
static_assert(offsetof(::NRadEngine::CPhBody, bendstrain) == 2916, "offsetof NRadEngine::CPhBody::bendstrain");
static_assert(offsetof(::NRadEngine::CPhBody, goalscale) == 2920, "offsetof NRadEngine::CPhBody::goalscale");
static_assert(offsetof(::NRadEngine::CPhBody, defrate) == 2924, "offsetof NRadEngine::CPhBody::defrate");
static_assert(offsetof(::NRadEngine::CPhBody, shapemul) == 2928, "offsetof NRadEngine::CPhBody::shapemul");
static_assert(offsetof(::NRadEngine::CPhBody, femmul) == 2932, "offsetof NRadEngine::CPhBody::femmul");
static_assert(offsetof(::NRadEngine::CPhBody, clustmul) == 2936, "offsetof NRadEngine::CPhBody::clustmul");
static_assert(offsetof(::NRadEngine::CPhBody, distmul) == 2940, "offsetof NRadEngine::CPhBody::distmul");
static_assert(offsetof(::NRadEngine::CPhBody, pressuremul) == 2944, "offsetof NRadEngine::CPhBody::pressuremul");
static_assert(offsetof(::NRadEngine::CPhBody, volumemul) == 2948, "offsetof NRadEngine::CPhBody::volumemul");
static_assert(offsetof(::NRadEngine::CPhBody, forces) == 2952, "offsetof NRadEngine::CPhBody::forces");
static_assert(offsetof(::NRadEngine::CPhBody, accels) == 2964, "offsetof NRadEngine::CPhBody::accels");
static_assert(offsetof(::NRadEngine::CPhBody, accelover) == 2976, "offsetof NRadEngine::CPhBody::accelover");
static_assert(offsetof(::NRadEngine::CPhBody, lastaccel) == 2988, "offsetof NRadEngine::CPhBody::lastaccel");
static_assert(offsetof(::NRadEngine::CPhBody, dpos) == 3000, "offsetof NRadEngine::CPhBody::dpos");
static_assert(offsetof(::NRadEngine::CPhBody, qdpos) == 3012, "offsetof NRadEngine::CPhBody::qdpos");
static_assert(offsetof(::NRadEngine::CPhBody, drot) == 3024, "offsetof NRadEngine::CPhBody::drot");
static_assert(offsetof(::NRadEngine::CPhBody, goalorient) == 3040, "offsetof NRadEngine::CPhBody::goalorient");
static_assert(offsetof(::NRadEngine::CPhBody, qorient) == 3056, "offsetof NRadEngine::CPhBody::qorient");
static_assert(offsetof(::NRadEngine::CPhBody, orient) == 3072, "offsetof NRadEngine::CPhBody::orient");
static_assert(offsetof(::NRadEngine::CPhBody, perfenable) == 3088, "offsetof NRadEngine::CPhBody::perfenable");
static_assert(offsetof(::NRadEngine::CPhBody, prevtimescale) == 3092, "offsetof NRadEngine::CPhBody::prevtimescale");
static_assert(offsetof(::NRadEngine::CPhBody, xfric) == 3096, "offsetof NRadEngine::CPhBody::xfric");
static_assert(offsetof(::NRadEngine::CPhBody, sfric) == 3100, "offsetof NRadEngine::CPhBody::sfric");
static_assert(offsetof(::NRadEngine::CPhBody, dfric) == 3104, "offsetof NRadEngine::CPhBody::dfric");
static_assert(offsetof(::NRadEngine::CPhBody, ffric) == 3108, "offsetof NRadEngine::CPhBody::ffric");
static_assert(offsetof(::NRadEngine::CPhBody, inertiafreemotion) == 3112, "offsetof NRadEngine::CPhBody::inertiafreemotion");
static_assert(offsetof(::NRadEngine::CPhBody, scriptref) == 3144, "offsetof NRadEngine::CPhBody::scriptref");
static_assert(offsetof(::NRadEngine::CPhBody, atmref) == 3168, "offsetof NRadEngine::CPhBody::atmref");
static_assert(offsetof(::NRadEngine::CPhBody, eigen) == 3192, "offsetof NRadEngine::CPhBody::eigen");
static_assert(offsetof(::NRadEngine::CPhBody, visarea) == 3320, "offsetof NRadEngine::CPhBody::visarea");
static_assert(offsetof(::NRadEngine::CPhBody, lodpercent) == 3324, "offsetof NRadEngine::CPhBody::lodpercent");
static_assert(offsetof(::NRadEngine::CPhBody, context) == 3328, "offsetof NRadEngine::CPhBody::context");
static_assert(offsetof(::NRadEngine::CPhBody, icontext) == 3336, "offsetof NRadEngine::CPhBody::icontext");
static_assert(offsetof(::NRadEngine::CPhBody, pidx) == 3344, "offsetof NRadEngine::CPhBody::pidx");
static_assert(offsetof(::NRadEngine::CPhBody, sleep) == 3352, "offsetof NRadEngine::CPhBody::sleep");
static_assert(offsetof(::NRadEngine::CPhBody, sleepready) == 3360, "offsetof NRadEngine::CPhBody::sleepready");
static_assert(offsetof(::NRadEngine::CPhBody, motionready) == 3368, "offsetof NRadEngine::CPhBody::motionready");
static_assert(offsetof(::NRadEngine::CPhBody, fx) == 3376, "offsetof NRadEngine::CPhBody::fx");
static_assert(offsetof(::NRadEngine::CPhBody, stacont) == 3600, "offsetof NRadEngine::CPhBody::stacont");
static_assert(offsetof(::NRadEngine::CPhBody, stacont_) == 3636, "offsetof NRadEngine::CPhBody::stacont_");
static_assert(offsetof(::NRadEngine::CPhBody, dyncont) == 3640, "offsetof NRadEngine::CPhBody::dyncont");
static_assert(offsetof(::NRadEngine::CPhBody, dyncont_) == 3676, "offsetof NRadEngine::CPhBody::dyncont_");
static_assert(offsetof(::NRadEngine::CPhBody, stamask) == 3680, "offsetof NRadEngine::CPhBody::stamask");
static_assert(offsetof(::NRadEngine::CPhBody, dynmask) == 3684, "offsetof NRadEngine::CPhBody::dynmask");
static_assert(offsetof(::NRadEngine::CPhBody, seqf_) == 3688, "offsetof NRadEngine::CPhBody::seqf_");
static_assert(offsetof(::NRadEngine::CPhBody, seqt_) == 3704, "offsetof NRadEngine::CPhBody::seqt_");
static_assert(offsetof(::NRadEngine::CPhBody, sefcnd_) == 3720, "offsetof NRadEngine::CPhBody::sefcnd_");
static_assert(offsetof(::NRadEngine::CPhBody, sefhash_) == 3776, "offsetof NRadEngine::CPhBody::sefhash_");
static_assert(offsetof(::NRadEngine::CPhBody, gsmtx) == 3832, "offsetof NRadEngine::CPhBody::gsmtx");
static_assert(offsetof(::NRadEngine::CPhBody, gspasscount) == 3840, "offsetof NRadEngine::CPhBody::gspasscount");
static_assert(offsetof(::NRadEngine::CPhBody, sphcands_) == 3848, "offsetof NRadEngine::CPhBody::sphcands_");
static_assert(offsetof(::NRadEngine::CPhBody, gsfield_) == 3896, "offsetof NRadEngine::CPhBody::gsfield_");
static_assert(offsetof(::NRadEngine::CPhBody, ivl_) == 3944, "offsetof NRadEngine::CPhBody::ivl_");
static_assert(offsetof(::NRadEngine::CPhBody, iva_) == 3956, "offsetof NRadEngine::CPhBody::iva_");
static_assert(offsetof(::NRadEngine::CPhBody, vlin_) == 3968, "offsetof NRadEngine::CPhBody::vlin_");
static_assert(offsetof(::NRadEngine::CPhBody, vang_) == 3980, "offsetof NRadEngine::CPhBody::vang_");
static_assert(offsetof(::NRadEngine::CPhBody, lvel_) == 3992, "offsetof NRadEngine::CPhBody::lvel_");
static_assert(offsetof(::NRadEngine::CPhBody, avel_) == 4004, "offsetof NRadEngine::CPhBody::avel_");
static_assert(offsetof(::NRadEngine::CPhBody, dfmap_) == 4016, "offsetof NRadEngine::CPhBody::dfmap_");
static_assert(offsetof(::NRadEngine::CPhBody, dfinvmap_) == 4064, "offsetof NRadEngine::CPhBody::dfinvmap_");
static_assert(offsetof(::NRadEngine::CPhBody, visupdate_) == 4112, "offsetof NRadEngine::CPhBody::visupdate_");
static_assert(offsetof(::NRadEngine::CPhBody, forcestatic) == 4116, "offsetof NRadEngine::CPhBody::forcestatic");
static_assert(offsetof(::NRadEngine::CPhBody, neta_) == 4120, "offsetof NRadEngine::CPhBody::neta_");
static_assert(offsetof(::NRadEngine::CPhBody, netf_) == 4132, "offsetof NRadEngine::CPhBody::netf_");
static_assert(offsetof(::NRadEngine::CPhBody, group_) == 4144, "offsetof NRadEngine::CPhBody::group_");
static_assert(offsetof(::NRadEngine::CPhBody, dmass_) == 4152, "offsetof NRadEngine::CPhBody::dmass_");
static_assert(offsetof(::NRadEngine::CPhBody, dimass_) == 4156, "offsetof NRadEngine::CPhBody::dimass_");
static_assert(offsetof(::NRadEngine::CPhBody, inviters_) == 4160, "offsetof NRadEngine::CPhBody::inviters_");
static_assert(offsetof(::NRadEngine::CPhBody, accths_) == 4164, "offsetof NRadEngine::CPhBody::accths_");
static_assert(offsetof(::NRadEngine::CPhBody, rtag_) == 4168, "offsetof NRadEngine::CPhBody::rtag_");
static_assert(offsetof(::NRadEngine::CPhBody, stag_) == 4172, "offsetof NRadEngine::CPhBody::stag_");
static_assert(offsetof(::NRadEngine::CPhBody, rctag_) == 4176, "offsetof NRadEngine::CPhBody::rctag_");
static_assert(offsetof(::NRadEngine::CPhBody, rcrfi_) == 4180, "offsetof NRadEngine::CPhBody::rcrfi_");
static_assert(offsetof(::NRadEngine::CPhBody, rcrft_) == 4184, "offsetof NRadEngine::CPhBody::rcrft_");
static_assert(offsetof(::NRadEngine::CPhBody, pad2) == 4188, "offsetof NRadEngine::CPhBody::pad2");
static_assert(offsetof(::NRadEngine::CPhBody, actvt_) == 4192, "offsetof NRadEngine::CPhBody::actvt_");
static_assert(offsetof(::NRadEngine::CPhBody, actvi_) == 4200, "offsetof NRadEngine::CPhBody::actvi_");
static_assert(offsetof(::NRadEngine::CPhBody, scrref_) == 4208, "offsetof NRadEngine::CPhBody::scrref_");
static_assert(offsetof(::NRadEngine::CPhBody, smbbase_) == 4216, "offsetof NRadEngine::CPhBody::smbbase_");
static_assert(offsetof(::NRadEngine::CPhBody, qreci_) == 4224, "offsetof NRadEngine::CPhBody::qreci_");
static_assert(offsetof(::NRadEngine::CPhBody, qboi_) == 4232, "offsetof NRadEngine::CPhBody::qboi_");
static_assert(offsetof(::NRadEngine::CPhBody, proxy_) == 4236, "offsetof NRadEngine::CPhBody::proxy_");
static_assert(offsetof(::NRadEngine::CPhBody, master_) == 4240, "offsetof NRadEngine::CPhBody::master_");
static_assert(offsetof(::NRadEngine::CPhBody, fromsolver_) == 4244, "offsetof NRadEngine::CPhBody::fromsolver_");
static_assert(offsetof(::NRadEngine::CPhBody, nowakeup_) == 4248, "offsetof NRadEngine::CPhBody::nowakeup_");
static_assert(offsetof(::NRadEngine::CPhBody, settingup_) == 4252, "offsetof NRadEngine::CPhBody::settingup_");
static_assert(offsetof(::NRadEngine::CPhBody, zone_) == 4256, "offsetof NRadEngine::CPhBody::zone_");
static_assert(offsetof(::NRadEngine::CPhBody, origqs_) == 4264, "offsetof NRadEngine::CPhBody::origqs_");
namespace NRadEngine {
class CPhBodyReadParticles {
public:
    const ::NRadEngine::CPhBody * owner;
    CPhBodyReadParticles(const ::NRadEngine::CPhBody &);
    ~CPhBodyReadParticles();
    const ::NRadEngine::CTable<::NRadEngine::CPhParticle> & Particles() const;
    const ::NRadEngine::CTable<::NRadEngine::CPhParticleQ> & ParticleQs() const;
    const ::NRadEngine::CPhParticle & Particle(unsigned __int64) const;
    const ::NRadEngine::CPhParticleQ & ParticleQ(unsigned __int64) const;
};
}
static_assert(sizeof(::NRadEngine::CPhBodyReadParticles) == 8, "sizeof NRadEngine::CPhBodyReadParticles");
static_assert(offsetof(::NRadEngine::CPhBodyReadParticles, owner) == 0, "offsetof NRadEngine::CPhBodyReadParticles::owner");
namespace NRadEngine {
class CPhBodyParticles {
public:
    ::NRadEngine::CPhBody * owner;
    CPhBodyParticles(::NRadEngine::CPhBody &);
    ~CPhBodyParticles();
    ::NRadEngine::CTable<::NRadEngine::CPhParticle> & Particles() const;
    ::NRadEngine::CTable<::NRadEngine::CPhParticleQ> & ParticleQs() const;
    ::NRadEngine::CPhParticle & Particle(unsigned __int64) const;
    ::NRadEngine::CPhParticleQ & ParticleQ(unsigned __int64) const;
};
}
static_assert(sizeof(::NRadEngine::CPhBodyParticles) == 8, "sizeof NRadEngine::CPhBodyParticles");
static_assert(offsetof(::NRadEngine::CPhBodyParticles, owner) == 0, "offsetof NRadEngine::CPhBodyParticles::owner");
namespace NRadEngine {
struct SPhDeltaParms {
public:
    ::NRadEngine::CPhZone * zone;
    ::NRadEngine::CPhBody * pbody;
    ::NRadEngine::CPhBody * tbody;
    ::NRadEngine::CPhTriangle * tri;
    unsigned int tid;
    unsigned int pid;
    float dq;
    unsigned int cstatic : 1;
    unsigned int foundatoc : 1;
    unsigned int unused : 30;
    float mp;
    float mt;
    float mp_;
    float mt_;
    unsigned int psoft;
    unsigned int tsoft;
    ::NRadEngine::CPhParticleX * ptx;
    ::NRadEngine::CPhParticleX * t0x;
    ::NRadEngine::CPhParticleX * t1x;
    ::NRadEngine::CPhParticleX * t2x;
    ::NRadEngine::C3Vector ivp;
    ::NRadEngine::C3Vector ivt0;
    ::NRadEngine::C3Vector ivt1;
    ::NRadEngine::C3Vector ivt2;
    float toc;
    ::NRadEngine::C3Vector poc;
    ::NRadEngine::C3Vector nrm;
    ::NRadEngine::C3Vector tt0;
    ::NRadEngine::C3Vector tt1;
    ::NRadEngine::C3Vector tt2;
    ::NRadEngine::C3Vector ptv;
    ::NRadEngine::C3Vector t0v;
    ::NRadEngine::C3Vector t1v;
    ::NRadEngine::C3Vector t2v;
    ::NRadEngine::C3Vector vpv;
    ::NRadEngine::C3Vector rvel;
    float u;
    float v;
    float w;
    float swr;
    float sws;
    ::NRadEngine::CPlane cplane;
    ::NRadEngine::C3Vector ponp;
    ::NRadEngine::C33Matrix piit;
    ::NRadEngine::C33Matrix tiit;
    ::NRadEngine::C3Vector avgpoc;
    ::NRadEngine::C3Vector avgnrm;
    ::NRadEngine::C3Vector avgclv;
    float avgsum;
    float ftoc;
    float fu;
    float fv;
    float fw;
    static unsigned int CollisionAtT(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float);
    void Construct(::NRadEngine::CPhZone *, const ::NRadEngine::CPhCtCollision &);
    unsigned int Collision(double);
    void PrepareResolutionData();
    void Resolve();
    ::NRadEngine::C3Vector ClosingVelocity() const;
    ::NRadEngine::C3Vector InitialClosingVelocity() const;
    void RecordCollision();
    float LowestTimeBound(unsigned int) const;
};
}
static_assert(sizeof(::NRadEngine::SPhDeltaParms) == 464, "sizeof NRadEngine::SPhDeltaParms");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, zone) == 0, "offsetof NRadEngine::SPhDeltaParms::zone");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, pbody) == 8, "offsetof NRadEngine::SPhDeltaParms::pbody");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, tbody) == 16, "offsetof NRadEngine::SPhDeltaParms::tbody");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, tri) == 24, "offsetof NRadEngine::SPhDeltaParms::tri");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, tid) == 32, "offsetof NRadEngine::SPhDeltaParms::tid");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, pid) == 36, "offsetof NRadEngine::SPhDeltaParms::pid");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, dq) == 40, "offsetof NRadEngine::SPhDeltaParms::dq");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, mp) == 48, "offsetof NRadEngine::SPhDeltaParms::mp");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, mt) == 52, "offsetof NRadEngine::SPhDeltaParms::mt");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, mp_) == 56, "offsetof NRadEngine::SPhDeltaParms::mp_");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, mt_) == 60, "offsetof NRadEngine::SPhDeltaParms::mt_");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, psoft) == 64, "offsetof NRadEngine::SPhDeltaParms::psoft");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, tsoft) == 68, "offsetof NRadEngine::SPhDeltaParms::tsoft");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, ptx) == 72, "offsetof NRadEngine::SPhDeltaParms::ptx");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, t0x) == 80, "offsetof NRadEngine::SPhDeltaParms::t0x");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, t1x) == 88, "offsetof NRadEngine::SPhDeltaParms::t1x");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, t2x) == 96, "offsetof NRadEngine::SPhDeltaParms::t2x");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, ivp) == 104, "offsetof NRadEngine::SPhDeltaParms::ivp");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, ivt0) == 116, "offsetof NRadEngine::SPhDeltaParms::ivt0");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, ivt1) == 128, "offsetof NRadEngine::SPhDeltaParms::ivt1");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, ivt2) == 140, "offsetof NRadEngine::SPhDeltaParms::ivt2");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, toc) == 152, "offsetof NRadEngine::SPhDeltaParms::toc");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, poc) == 156, "offsetof NRadEngine::SPhDeltaParms::poc");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, nrm) == 168, "offsetof NRadEngine::SPhDeltaParms::nrm");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, tt0) == 180, "offsetof NRadEngine::SPhDeltaParms::tt0");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, tt1) == 192, "offsetof NRadEngine::SPhDeltaParms::tt1");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, tt2) == 204, "offsetof NRadEngine::SPhDeltaParms::tt2");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, ptv) == 216, "offsetof NRadEngine::SPhDeltaParms::ptv");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, t0v) == 228, "offsetof NRadEngine::SPhDeltaParms::t0v");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, t1v) == 240, "offsetof NRadEngine::SPhDeltaParms::t1v");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, t2v) == 252, "offsetof NRadEngine::SPhDeltaParms::t2v");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, vpv) == 264, "offsetof NRadEngine::SPhDeltaParms::vpv");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, rvel) == 276, "offsetof NRadEngine::SPhDeltaParms::rvel");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, u) == 288, "offsetof NRadEngine::SPhDeltaParms::u");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, v) == 292, "offsetof NRadEngine::SPhDeltaParms::v");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, w) == 296, "offsetof NRadEngine::SPhDeltaParms::w");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, swr) == 300, "offsetof NRadEngine::SPhDeltaParms::swr");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, sws) == 304, "offsetof NRadEngine::SPhDeltaParms::sws");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, cplane) == 308, "offsetof NRadEngine::SPhDeltaParms::cplane");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, ponp) == 324, "offsetof NRadEngine::SPhDeltaParms::ponp");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, piit) == 336, "offsetof NRadEngine::SPhDeltaParms::piit");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, tiit) == 372, "offsetof NRadEngine::SPhDeltaParms::tiit");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, avgpoc) == 408, "offsetof NRadEngine::SPhDeltaParms::avgpoc");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, avgnrm) == 420, "offsetof NRadEngine::SPhDeltaParms::avgnrm");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, avgclv) == 432, "offsetof NRadEngine::SPhDeltaParms::avgclv");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, avgsum) == 444, "offsetof NRadEngine::SPhDeltaParms::avgsum");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, ftoc) == 448, "offsetof NRadEngine::SPhDeltaParms::ftoc");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, fu) == 452, "offsetof NRadEngine::SPhDeltaParms::fu");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, fv) == 456, "offsetof NRadEngine::SPhDeltaParms::fv");
static_assert(offsetof(::NRadEngine::SPhDeltaParms, fw) == 460, "offsetof NRadEngine::SPhDeltaParms::fw");
namespace NRadEngine {
struct SPhEdgeDeltaParms {
public:
    ::NRadEngine::CPhZone * zone;
    ::NRadEngine::CPhBody * ebody;
    ::NRadEngine::CPhEdge * eedge;
    ::NRadEngine::CPhTriangle * etri0;
    ::NRadEngine::CPhTriangle * etri1;
    ::NRadEngine::CPhBody * fbody;
    ::NRadEngine::CPhEdge * fedge;
    ::NRadEngine::CPhTriangle * ftri0;
    ::NRadEngine::CPhTriangle * ftri1;
    float me;
    float mf;
    float me_;
    float mf_;
    ::NRadEngine::CPhParticleX * ep0x;
    ::NRadEngine::CPhParticleX * ep1x;
    ::NRadEngine::CPhParticleX * fp0x;
    ::NRadEngine::CPhParticleX * fp1x;
    unsigned int esoft : 1;
    unsigned int fsoft : 1;
    unsigned int foundatoc : 1;
    unsigned int unused : 29;
    ::NRadEngine::C3Vector ive0;
    ::NRadEngine::C3Vector ive1;
    ::NRadEngine::C3Vector ivf0;
    ::NRadEngine::C3Vector ivf1;
    float toc;
    ::NRadEngine::C3Vector poc;
    ::NRadEngine::C3Vector nrm;
    ::NRadEngine::C3Vector ee0;
    ::NRadEngine::C3Vector ee1;
    ::NRadEngine::C3Vector ff0;
    ::NRadEngine::C3Vector ff1;
    ::NRadEngine::C3Vector e0v;
    ::NRadEngine::C3Vector e1v;
    ::NRadEngine::C3Vector f0v;
    ::NRadEngine::C3Vector f1v;
    ::NRadEngine::C3Vector evpv;
    ::NRadEngine::C3Vector fvpv;
    ::NRadEngine::C3Vector rvel;
    float ew;
    float fw;
    float swr;
    float sws;
    ::NRadEngine::C3Vector ep;
    ::NRadEngine::C3Vector fp;
    ::NRadEngine::C33Matrix eiit;
    ::NRadEngine::C33Matrix fiit;
    ::NRadEngine::C3Vector avgpoc;
    ::NRadEngine::C3Vector avgnrm;
    ::NRadEngine::C3Vector avgclv;
    float avgsum;
    float ftoc;
    float few;
    float ffw;
    static unsigned int CollisionAtT(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float);
    void Construct(::NRadEngine::CPhZone *, const ::NRadEngine::CPhCtEdgeCollision &);
    unsigned int Collision(double);
    void PrepareResolutionData();
    void Resolve();
    void ComputeSeparationNormal();
    ::NRadEngine::C3Vector ClosingVelocity() const;
    ::NRadEngine::C3Vector InitialClosingVelocity() const;
    void RecordCollision();
    float LowestTimeBound(unsigned int) const;
};
}
static_assert(sizeof(::NRadEngine::SPhEdgeDeltaParms) == 496, "sizeof NRadEngine::SPhEdgeDeltaParms");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, zone) == 0, "offsetof NRadEngine::SPhEdgeDeltaParms::zone");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, ebody) == 8, "offsetof NRadEngine::SPhEdgeDeltaParms::ebody");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, eedge) == 16, "offsetof NRadEngine::SPhEdgeDeltaParms::eedge");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, etri0) == 24, "offsetof NRadEngine::SPhEdgeDeltaParms::etri0");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, etri1) == 32, "offsetof NRadEngine::SPhEdgeDeltaParms::etri1");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, fbody) == 40, "offsetof NRadEngine::SPhEdgeDeltaParms::fbody");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, fedge) == 48, "offsetof NRadEngine::SPhEdgeDeltaParms::fedge");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, ftri0) == 56, "offsetof NRadEngine::SPhEdgeDeltaParms::ftri0");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, ftri1) == 64, "offsetof NRadEngine::SPhEdgeDeltaParms::ftri1");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, me) == 72, "offsetof NRadEngine::SPhEdgeDeltaParms::me");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, mf) == 76, "offsetof NRadEngine::SPhEdgeDeltaParms::mf");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, me_) == 80, "offsetof NRadEngine::SPhEdgeDeltaParms::me_");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, mf_) == 84, "offsetof NRadEngine::SPhEdgeDeltaParms::mf_");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, ep0x) == 88, "offsetof NRadEngine::SPhEdgeDeltaParms::ep0x");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, ep1x) == 96, "offsetof NRadEngine::SPhEdgeDeltaParms::ep1x");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, fp0x) == 104, "offsetof NRadEngine::SPhEdgeDeltaParms::fp0x");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, fp1x) == 112, "offsetof NRadEngine::SPhEdgeDeltaParms::fp1x");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, ive0) == 124, "offsetof NRadEngine::SPhEdgeDeltaParms::ive0");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, ive1) == 136, "offsetof NRadEngine::SPhEdgeDeltaParms::ive1");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, ivf0) == 148, "offsetof NRadEngine::SPhEdgeDeltaParms::ivf0");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, ivf1) == 160, "offsetof NRadEngine::SPhEdgeDeltaParms::ivf1");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, toc) == 172, "offsetof NRadEngine::SPhEdgeDeltaParms::toc");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, poc) == 176, "offsetof NRadEngine::SPhEdgeDeltaParms::poc");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, nrm) == 188, "offsetof NRadEngine::SPhEdgeDeltaParms::nrm");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, ee0) == 200, "offsetof NRadEngine::SPhEdgeDeltaParms::ee0");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, ee1) == 212, "offsetof NRadEngine::SPhEdgeDeltaParms::ee1");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, ff0) == 224, "offsetof NRadEngine::SPhEdgeDeltaParms::ff0");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, ff1) == 236, "offsetof NRadEngine::SPhEdgeDeltaParms::ff1");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, e0v) == 248, "offsetof NRadEngine::SPhEdgeDeltaParms::e0v");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, e1v) == 260, "offsetof NRadEngine::SPhEdgeDeltaParms::e1v");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, f0v) == 272, "offsetof NRadEngine::SPhEdgeDeltaParms::f0v");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, f1v) == 284, "offsetof NRadEngine::SPhEdgeDeltaParms::f1v");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, evpv) == 296, "offsetof NRadEngine::SPhEdgeDeltaParms::evpv");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, fvpv) == 308, "offsetof NRadEngine::SPhEdgeDeltaParms::fvpv");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, rvel) == 320, "offsetof NRadEngine::SPhEdgeDeltaParms::rvel");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, ew) == 332, "offsetof NRadEngine::SPhEdgeDeltaParms::ew");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, fw) == 336, "offsetof NRadEngine::SPhEdgeDeltaParms::fw");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, swr) == 340, "offsetof NRadEngine::SPhEdgeDeltaParms::swr");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, sws) == 344, "offsetof NRadEngine::SPhEdgeDeltaParms::sws");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, ep) == 348, "offsetof NRadEngine::SPhEdgeDeltaParms::ep");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, fp) == 360, "offsetof NRadEngine::SPhEdgeDeltaParms::fp");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, eiit) == 372, "offsetof NRadEngine::SPhEdgeDeltaParms::eiit");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, fiit) == 408, "offsetof NRadEngine::SPhEdgeDeltaParms::fiit");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, avgpoc) == 444, "offsetof NRadEngine::SPhEdgeDeltaParms::avgpoc");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, avgnrm) == 456, "offsetof NRadEngine::SPhEdgeDeltaParms::avgnrm");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, avgclv) == 468, "offsetof NRadEngine::SPhEdgeDeltaParms::avgclv");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, avgsum) == 480, "offsetof NRadEngine::SPhEdgeDeltaParms::avgsum");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, ftoc) == 484, "offsetof NRadEngine::SPhEdgeDeltaParms::ftoc");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, few) == 488, "offsetof NRadEngine::SPhEdgeDeltaParms::few");
static_assert(offsetof(::NRadEngine::SPhEdgeDeltaParms, ffw) == 492, "offsetof NRadEngine::SPhEdgeDeltaParms::ffw");
namespace NRadEngine {
struct SPhSearchParms {
public:
    ::NRadEngine::C3Vector p0;
    ::NRadEngine::C3Vector v0;
    ::NRadEngine::C3Vector p1;
    ::NRadEngine::C3Vector v1;
    ::NRadEngine::C3Vector p2;
    ::NRadEngine::C3Vector v2;
    ::NRadEngine::C3Vector p3;
    ::NRadEngine::C3Vector v3;
    double c0;
    double c1;
    double c2;
    double c3;
    double r[3];
    SPhSearchParms();
    SPhSearchParms(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &);
    SPhSearchParms(const ::NRadEngine::C3Vector *, const ::NRadEngine::C3Vector *);
    void TimesOfCoplanarity();
};
}
static_assert(sizeof(::NRadEngine::SPhSearchParms) == 152, "sizeof NRadEngine::SPhSearchParms");
static_assert(offsetof(::NRadEngine::SPhSearchParms, p0) == 0, "offsetof NRadEngine::SPhSearchParms::p0");
static_assert(offsetof(::NRadEngine::SPhSearchParms, v0) == 12, "offsetof NRadEngine::SPhSearchParms::v0");
static_assert(offsetof(::NRadEngine::SPhSearchParms, p1) == 24, "offsetof NRadEngine::SPhSearchParms::p1");
static_assert(offsetof(::NRadEngine::SPhSearchParms, v1) == 36, "offsetof NRadEngine::SPhSearchParms::v1");
static_assert(offsetof(::NRadEngine::SPhSearchParms, p2) == 48, "offsetof NRadEngine::SPhSearchParms::p2");
static_assert(offsetof(::NRadEngine::SPhSearchParms, v2) == 60, "offsetof NRadEngine::SPhSearchParms::v2");
static_assert(offsetof(::NRadEngine::SPhSearchParms, p3) == 72, "offsetof NRadEngine::SPhSearchParms::p3");
static_assert(offsetof(::NRadEngine::SPhSearchParms, v3) == 84, "offsetof NRadEngine::SPhSearchParms::v3");
static_assert(offsetof(::NRadEngine::SPhSearchParms, c0) == 96, "offsetof NRadEngine::SPhSearchParms::c0");
static_assert(offsetof(::NRadEngine::SPhSearchParms, c1) == 104, "offsetof NRadEngine::SPhSearchParms::c1");
static_assert(offsetof(::NRadEngine::SPhSearchParms, c2) == 112, "offsetof NRadEngine::SPhSearchParms::c2");
static_assert(offsetof(::NRadEngine::SPhSearchParms, c3) == 120, "offsetof NRadEngine::SPhSearchParms::c3");
static_assert(offsetof(::NRadEngine::SPhSearchParms, r) == 128, "offsetof NRadEngine::SPhSearchParms::r");
namespace NRadEngine {

inline CSymbol64 CPhBody::Type_() { return type_; }
inline unsigned int CPhBody::PackedSphereEffect() const { return EffectBody() && Geo().HasSphere() && Geo().Sphere().sphradius > 0.0f; }
inline void CPhBody::SetDisableFromCompound(unsigned int on) { data.flags2.SetTo(0x200, on); }

}
namespace NRadEngine {
struct SPhFeaTaggedDOP {
public:
    unsigned int tag;
    ::NRadEngine::CKDop<3> dop;
    SPhFeaTaggedDOP();
};
static_assert(sizeof(::NRadEngine::SPhFeaTaggedDOP) == 76, "sizeof NRadEngine::SPhFeaTaggedDOP");
}

namespace NRadEngine {
struct SPhTriTaggedDOP {
public:
    unsigned int tag;
    ::NRadEngine::CKDop<3> dop;
    ::NRadEngine::CSphere f;
    ::NRadEngine::CSphere t;
    SPhTriTaggedDOP();
};
static_assert(sizeof(::NRadEngine::SPhTriTaggedDOP) == 108, "sizeof NRadEngine::SPhTriTaggedDOP");
}
namespace NRadEngine {
inline void CPhBody::ResetMotion() {
    if (!settingup_) {
        motionready = 0;
        fgready = 0;
    }
}
}

namespace NRadEngine {
inline unsigned int CPhBody::Asleep() const { return sleep != 0; }
}

namespace NRadEngine {
inline C3Vector CPhBody::COMImmediate() const { return comp; }
}

namespace NRadEngine {
inline C3Vector CPhBody::Velocity() const { return comv; }
}

namespace NRadEngine {
inline void CPhBody::WakeUpDeferred() {
    data.Touch();
    ResetMotion();
}
}

namespace NRadEngine {
inline void CPhBody::SetPosGoal(const C3Vector &pos) {
    PH_VALIDATE(p);
    WakeUpDeferred();
    dpos += pos - PosGoal();
}
}

namespace NRadEngine {
inline void CPhBody::WakeUp(unsigned int deep) { BeAwake_(1, deep); }
}

namespace NRadEngine {
inline unsigned __int64 CPhBody::IntContext() const { return icontext; }
}

namespace NRadEngine {
inline float CPhBody::Priority() const { return data.priority; }
}

namespace NRadEngine {
inline void CPhBody::SetPosImmediate(const C3Vector &pos, unsigned int a, unsigned int b, unsigned int c) {
    MoveImmediate(pos - PosGoal(), a, b, c);
}
}
namespace NRadEngine {
inline void CPhBody::SetOrientGoal(const CQuaternion &ori) {
    PH_VALIDATE(ori);
    WakeUpDeferred();
    drot = ori * orient.Conjugate();
    drot.Normalize();
}
}
namespace NRadEngine {

}
namespace NRadEngine {
inline CSphere CPhBody::BoundingSphere() const {
    CSphere s(comp, 0.0f);
    for (unsigned __int64 i = 0; i < particles.Used(); ++i) {
        float d = (particles[i].p - s.c).SquaredMag();
        if (d > s.r)
            s.r = d;
    }
    s.r = CMath::Sqrt(s.r);
    if (Geo().sphere)
        s.r += Geo().sphere->sphradius;
    return s;
}
}
namespace NRadEngine {

}
namespace NRadEngine {
inline CBox CPhBody::ComputedBounds() const {
    CBox bounds(COMImmediate(), COMImmediate());
    C3Vector margin(0.001f);
    for (unsigned __int64 i = 0; i < particles.Used(); ++i) {
        const CPhParticle &p = particles[i];
        bounds.b = C3Vector::Min(bounds.b, p.p);
        bounds.t = C3Vector::Max(bounds.t, p.p);
    }
    return CBox(bounds.b - margin, bounds.t + margin);
}
}
namespace NRadEngine {

}

namespace NRadEngine {
inline float CPhBody::DefMass() const { return dmass_; }
inline float CPhBody::StaticContactDamping() const { return data.scdamp; }
inline float CPhBody::DynamicContactDamping() const { return data.dcdamp; }
inline unsigned int CPhBody::SelfCollConstraints() const { return data.flags1.True(0x2000); }
inline float CPhBody::SelfCollConstraintsK() const { return data.kselfcoll; }
}
namespace NRadEngine {
inline C3Vector CPhBody::PosDelta() const { return dpos; }
}

namespace NRadEngine {
inline void CPhBody::ResetHysteresis(unsigned int deep) {
    if (!settingup_) {
        ResetMotion();
        WakeUp(deep);
    }
}
}

namespace NRadEngine {
inline void CPhBody::SetIntegrates(unsigned int on) { data.flags0.SetTo(0x800, on); }
}

namespace NRadEngine {
inline C3Vector CPhBody::COMGoal() const { return COMImmediate() + PosDelta(); }
}

namespace NRadEngine {
inline float CPhBody::ExtConstraintsK() const { return data.kextern; }
}
namespace NRadEngine {
inline unsigned int CPhBody::DynamicMode() const { return data.flags0.False(4); }
}

namespace NRadEngine {
inline float CPhBody::DefInverseMass() const { return dimass_; }
inline void CPhBody::ApplyParticleImpulse_(unsigned __int64 p, const C3Vector &im) { pvelvects[p] += im; }
inline void CPhBody::ApplyEdgeImpulse_(unsigned __int64 e0, unsigned __int64 e1, const C3Vector &im, float ew, float ew_) {
    const C3Vector im0 = im * ew;
    const C3Vector im1 = im * ew_;
    pvelvects[e0] += im0;
    pvelvects[e1] += im1;
}
inline float CPhBody::ForceStrength() const { return data.fork; }
inline CPhBodyReadParticles::CPhBodyReadParticles(const CPhBody &body) : owner(&body) {}
inline CPhBodyReadParticles::~CPhBodyReadParticles() {}
inline const CTable<CPhParticle> &CPhBodyReadParticles::Particles() const { return owner->particles; }
}

namespace NRadEngine {
inline const CPhGeo & CPhBody::Geo() const { return data.geo; }
inline unsigned int CPhBody::ParticleCollision() const { return data.flags0.True(0x2000); }
inline unsigned int CPhBody::EdgeCollision() const { return data.flags0.True(0x4000); }
inline unsigned int CPhBody::TriangleCollision() const { return data.flags0.True(0x8000); }
}
namespace NRadEngine {
inline void CPhBody::SetCollides(unsigned int on) {
    data.flags0.SetTo(0x1000, on);
    if (PackedSphereEffect())
        seqt_ = seqf_ = CVxAddress();
}
inline unsigned int CPhBody::Collides() const { return data.flags0.True(0x1000); }
inline unsigned int CPhBody::EffectCollision() const { return data.flags0.True(0x40000); }
inline unsigned int CPhBody::EarlyFailure() const { return data.flags0.True(0x20000000); }
inline unsigned int CPhBody::HitDetectionBody() const { return data.flags1.True(0x40000); }
inline unsigned int CPhBody::ConstraintsEnabled() const { return data.flags2.False_(23); }
inline unsigned int CPhBody::SoftEffect() const { return EffectBody() && (!Geo().HasSphere() || Geo().Sphere().sphradius == 0.0f); }
inline float CPhBody::EarlyStrain() const { return data.earlystrain; }
inline float CPhBody::WeakStrain() const { return data.weakstrain; }
inline unsigned int CPhBody::WeakCollision() const { return data.flags1.True(0x10000); }
inline unsigned int CPhBody::StaticMultibody() const { return StaticMode() && Geo().HasFull() && Geo().Full().subbodies.Used(); }
inline void CPhBody::SetSkinningRecovery() { data.flags2.Set(0x80000000u); }
inline void CPhBody::SetIntContext(unsigned __int64 context) { icontext = context; }
inline SPhBodyData::EInterfereMode CPhBody::InterfereMode() const { return data.InterfereMode(); }
inline const CTable<CPhTarget> &CPhBody::ExternalConstraints() const { return extcons; }
}
namespace NRadEngine {
inline unsigned int CPhBody::EffectBody() const { return data.flags0.True(8); }
inline unsigned int CPhBody::InternalConstraintsEnabled() const { return data.flags2.False(0x808000); }
inline unsigned int CPhBody::Iterations() const { return data.iters; }
inline float CPhBody::RigidCollision() const { return data.rigidcol; }
inline CPhTarget CPhBody::Skeleton() const { return skel; }
inline unsigned __int64 CPhBody::MotionHysteresis() const { return motionready; }
inline unsigned __int64 CPhBody::NumParticles() const { RAD_ASSERT(particles.Used() == particleqs.Used()); return particles.Used(); }
}
namespace NRadEngine {
inline unsigned int CPhBody::RTag_() const { return rtag_; }
inline unsigned int &CPhBody::RTag_() { return rtag_; }
inline unsigned int CPhBody::VisibleToEvents() const { return data.flags1.True(0x200000); }
inline CKDop<3> CPhBody::Hull(unsigned short ssb) const {
    RAD_ASSERT(ssb != 0xffff);
    return StaticMultibody() ? StaticMultibodyHull_(ssb) : dop;
}
inline void CPhBody::SetSkeleton(const CPhTarget &target) {
    skel = target;
    if (HasSkinConstraints())
        UpdateSkinAttrs();
}
inline void CPhBody::IncrConstraints(const CPhTarget &target) {
    ++numcons;
    extcons.Grow(target);
}
inline C3Vector CPhBody::ParticleImmediate(unsigned __int64 idx) const {
    if (idx >= particles.Used())
        return PosImmediate();
    return particles[idx].p;
}
}

namespace NRadEngine {
inline SPhSearchParms::SPhSearchParms(const C3Vector &a0, const C3Vector &a1, const C3Vector &a2, const C3Vector &a3, const C3Vector &b0, const C3Vector &b1,
                                      const C3Vector &b2, const C3Vector &b3) {
    p0 = b0;
    p1 = b1;
    p2 = b2;
    p3 = b3;
    v0 = a0 - b0;
    v1 = a1 - b1;
    v2 = a2 - b2;
    v3 = a3 - b3;
}
inline unsigned int CPhBody::Warped() const { return data.flags0.True(0x2000000); }
inline unsigned int CPhBody::StaticMode() const { return data.flags0.True(4); }
inline unsigned int CPhBody::PinConstraints() const { return data.flags2.True(0x400); }
inline unsigned int CPhBody::LongRangeConstraints() const { return data.flags1.True(0x4000); }
inline float CPhBody::PinConstraintsK() const { return data.kpin; }
inline float CPhBody::LongRangeConstraintsK() const { return data.kdistlongrange; }
inline CPhGeo &CPhBody::Geo_() { return data.geo; }
inline CGeoMath::SVectors CPhBody::PRange() const {
    return NumParticles() ? CGeoMath::SVectors(&particles[0].p.x, sizeof(CPhParticle), NumParticles()) : CGeoMath::SVectors(0, 0, 0);
}
inline CGeoMath::SVectors CPhBody::SkinRange() const {
    return skinparts.Used() ? CGeoMath::SVectors(&skinparts[0].p.x, sizeof(CPhParticle), skinparts.Used()) : CGeoMath::SVectors(0, 0, 0);
}
inline CGeoMath::SVectors CPhBody::QRange() const {
    return NumParticles() ? CGeoMath::SVectors(&particleqs[0].q.x, sizeof(CPhParticleQ), NumParticles()) : CGeoMath::SVectors(0, 0, 0);
}
inline CGeoMath::SVectors CPhBody::VelRange() const {
    return NumParticles() ? CGeoMath::SVectors(&pvelvects[0].x, sizeof(C3Vector), NumParticles()) : CGeoMath::SVectors(0, 0, 0);
}
inline void CPhBody::SetVelocity(const C3Vector &v, unsigned int q) { OffsetVelocity(v - Velocity(), q); }
inline void CPhBody::SetAngularVelocity(const C3Vector &v) { OffsetAngularVelocity(v - AngularVelocity()); }
inline unsigned __int64 CPhBody::NumSurfaceTriangles() const { return Geo().HasFull() ? Geo().Full().btrisn : 0; }
inline unsigned __int64 CPhBody::StaticMultibodyBaseIndex() const { return smbbase_; }
inline unsigned int CPhBody::HasTriDOP(unsigned __int64 i, unsigned int tag) const {
    RAD_ASSERT(DynamicMode() || stag_ != 0);
    const SPhTriTaggedDOP &tagged = ttridops[i];
    return StaticMode() ? tagged.tag == stag_ : tagged.tag == tag;
}
inline unsigned int CPhBody::HasParDOP(unsigned __int64 i, unsigned int tag) const {
    RAD_ASSERT(DynamicMode() || stag_ != 0);
    const SPhFeaTaggedDOP &tagged = tpardops[i];
    return StaticMode() ? tagged.tag == stag_ : tagged.tag == tag;
}
inline unsigned int CPhBody::HasEdgDOP(unsigned __int64 i, unsigned int tag) const {
    RAD_ASSERT(DynamicMode() || stag_ != 0);
    const SPhFeaTaggedDOP &tagged = tedgdops[i];
    return StaticMode() ? tagged.tag == stag_ : tagged.tag == tag;
}
inline const CKDop<3> &CPhBody::TriDOP(unsigned __int64 i, unsigned int tag) {
    if (!HasTriDOP(i, tag))
        ComputeTriDOP(i, tag);
    return ttridops[i].dop;
}
inline void CPhBody::WipeGrids() {
    for (unsigned __int64 i = 0; i < fgrids.Used(); ++i)
        fgrids[i]->Wipe();
}
inline void CPhBody::ClearAllFeatureDOPs() {
    stag_ = 0;
#ifdef LEQ_ANDROID
    if (ttridops.Used()) ::NLeq::ZeroPages(ttridops.GetEntry(0), ttridops.Used() * sizeof(SPhTriTaggedDOP));  // see PrepareFixedTables
    if (tpardops.Used()) ::NLeq::ZeroPages(tpardops.GetEntry(0), tpardops.Used() * sizeof(SPhFeaTaggedDOP));
    if (tedgdops.Used()) ::NLeq::ZeroPages(tedgdops.GetEntry(0), tedgdops.Used() * sizeof(SPhFeaTaggedDOP));
#else
    ttridops.ZeroAllUsed();
    tpardops.ZeroAllUsed();
    tedgdops.ZeroAllUsed();
#endif
}
inline unsigned __int64 CPhBody::TrianglesPerGrid() const {
    const unsigned __int64 grids = fgrids.Used();
    if (grids == 0 || !Geo().HasFull())
        return 0;
    const unsigned __int64 tris = Geo().Full().btrisn;
    unsigned __int64 pergrid = (tris + grids - 1) / grids;
    if ((grids - 1) * pergrid > tris)
        --pergrid;
    return pergrid;
}
inline void CPhBody::TrianglesPerGrid(unsigned __int64 &ngrids, unsigned __int64 &pergrid, unsigned __int64 &leftover) const {
    RAD_ASSERT(fgrids.Used() != 0);
    RAD_ASSERT(Geo().Full().btrisn >= ngrids * tpergrid);
    ngrids = fgrids.Used() - 1;
    pergrid = TrianglesPerGrid();
    leftover = Geo().Full().btrisn - ngrids * pergrid;
}
}

namespace NRadEngine {
inline unsigned int CPhBody::SkinConstraints() const { return data.flags1.True(0x400); }
inline unsigned int CPhBody::ExtConstraints() const { return data.flags1.True(0x40); }
inline float CPhBody::SkinConstraintsK() const { return data.kskin; }
inline void CPhBody::VoxelizeBoundsInto(CSparseGrid &grid, unsigned int fulldop) { VoxelizeBoundsInto(grid, dop, fulldop); }
inline float CPhBody::MaxExpansionFactor() const { return data.maxexpfactor; }
inline float CPhBody::MaxSweptDistance() const { return data.maxsweptdist; }
inline unsigned int CPhBody::StaticCollision() const { return data.flags0.True(0x10000); }
inline unsigned int CPhBody::DynamicCollision() const { return data.flags0.True(0x20000); }
}

namespace NRadEngine {
inline void CPhBody::SetName(CSymbol64 name) { data.name = name; }
}

namespace NRadEngine {
inline float CPhBody::AirResistance() const { return data.airresist; }
inline float CPhBody::AirFriction() const { return data.airfrict; }
inline unsigned int CPhBody::FeelForces() const { return data.flags0.True(0x20); }
}

namespace NRadEngine {
inline C3Vector CPhBody::PosImmediate() const { return COMImmediate() - COMOffset() * GoalScale() * orient; }
inline CTransfQ CPhBody::Frame() const { return CTransfQ(comp, orient, goalscale); }
inline CTransfQ CPhBody::PosFrame() const { return CTransfQ(PosImmediate(), orient, goalscale); }
}

namespace NRadEngine {
inline float CPhBody::InverseMass() const { return data.imass; }
inline void CPhBody::Accumulate(const C3Vector &offset, unsigned __int64 i) {
    PH_VALIDATE(offset);
    CPhParticleX &px = pclextras[i];
#ifdef LEQ_ANDROID
    for (unsigned int tries = 0; !px.mutex.Lock();)
        ::NLeq::WaitABit(tries);
#else
    while (!px.mutex.Lock()) {}
#endif
    px.pan += 1.0f;
    px.pa += offset;
    px.mutex.Unlock();
}
}

namespace NRadEngine {
inline void CPhBody::Accumulate(const C3Vector &offset, unsigned __int64 i, float k) {
    CPhParticleX &px = pclextras[i];
#ifdef LEQ_ANDROID
    for (unsigned int tries = 0; !px.mutex.Lock();)
        ::NLeq::WaitABit(tries);
#else
    while (!px.mutex.Lock()) {}
#endif
    PH_VALIDATE(offset);
    px.pan += k;
    px.pa += k * offset;
    px.mutex.Unlock();
}
inline void CPhBody::AccumulateWithSkin(const C3Vector &offset, const C3Vector &skin, unsigned __int64 i, float k) {
    CPhParticleX &px = pclextras[i];
#ifdef LEQ_ANDROID
    for (unsigned int tries = 0; !px.mutex.Lock();)
        ::NLeq::WaitABit(tries);
#else
    while (!px.mutex.Lock()) {}
#endif
    PH_VALIDATE(offset);
    px.pan += k;
    px.pa += k * offset;
    skinparts[i].p += k * skin;
    px.mutex.Unlock();
}
}

namespace NRadEngine {
inline CGeoMath::SVectors CPhBody::OffRange() const {
    return NumParticles() ? CGeoMath::SVectors(&Geo().ParticleOffsets()[0].x, sizeof(C3Vector), NumParticles()) : CGeoMath::SVectors(0, 0, 0);
}
inline float CPhBody::Mass() const { return data.mass; }
inline unsigned int CPhBody::MotionDelay() const { return data.motiond; }
inline unsigned int CPhBody::StartsAsleep() const { return data.flags0.True(0x80); }
inline unsigned int CPhBody::HasMotion() const { return DynamicMode() && motionready <= MotionDelay(); }
inline unsigned int CPhBody::AutomaticStrain() const { return data.flags2.True(2); }
inline unsigned int CPhBody::DestroyOnDetach() const { return data.flags2.True(1); }
}

inline NRadEngine::C3Vector NRadEngine::CPhBody::COMOffset() const { return Geo().CenterOfMass(); }

namespace NRadEngine {
inline const CFlagsT<unsigned int, 1> &CPhBody::BodyType() const { return data.bodytype; }
inline const CFlagsT<unsigned int, 1> &CPhBody::ColExclude() const { return data.collmask; }
inline const CFlagsT<unsigned int, 1> &CPhBody::EventMask() const { return data.eventmask; }
inline unsigned int CPhBody::BodySet() const { return data.bodyset; }
inline const CFlagsT<unsigned int, 1> &CPhBody::BodySetColType() const { return data.bsettype; }
inline const CFlagsT<unsigned int, 1> &CPhBody::BodySetColExclude() const { return data.bsetmask; }
inline unsigned int CPhBody::CannotSleep() const { return data.flags0.True(0x40); }
inline unsigned int CPhBody::QueryCollision() const { return data.flags0.True(0x80000); }
inline unsigned int CPhBody::QueryBodyOfInterest() const { return qboi_; }
inline unsigned int CPhBody::FeelsForceFields() const { return data.flags0.True(0x100); }
inline unsigned int CPhBody::ForceFieldCollision() const { return data.flags0.True(0x200); }
inline unsigned int CPhBody::StaticCollisionEvents() const { return data.flags2.True(4); }
inline unsigned int CPhBody::DynamicCollisionEvents() const { return data.flags2.True(8); }
inline unsigned int CPhBody::EffectCollisionEvents() const { return data.flags2.True(0x10); }
inline CPhCompound *CPhBody::Compound() const { return compound.ResolveCompound(); }
inline CPhCompound *CPhBody::Root() const {
    CPhCompound *parent = Compound();
    return !parent ? 0 : parent->Root();
}
inline float CPhBody::ImpactVelocity() const { return data.impactvel; }
inline unsigned int CPhBody::ImpactDelay() const { return data.impactdel; }
inline unsigned int CPhBody::ForceEnableAllImpactEvents() const { return data.flags2.True(0x1000); }
inline CFlagsT<unsigned int, 1> &CPhBody::EventMask() { return data.eventmask; }
inline CFlagsT<unsigned int, 1> &CPhBody::BodyType() { return data.bodytype; }
}

namespace NRadEngine {
inline unsigned int CPhBody::HasInertiaFreeMotion() const { return data.flags2.True(0x40000); }
inline unsigned int CPhBody::ReduceForces() const { return data.flags2.True(0x20); }
inline unsigned int CPhBody::FeelAccel() const { return data.flags0.True(0x10); }
inline float CPhBody::MotionThreshold() const { return data.motiont; }
inline unsigned int CPhBody::PositionalMotionConstraints() const { return data.flags2.True(0x2000); }
inline unsigned int CPhBody::UseShapeOverride() const { return data.flags2.True(0x200000); }
inline float CPhBody::FieldFriction() const { return ffric; }
inline const C33Matrix &CPhBody::InertiaTensor() const { return it; }
inline unsigned int CPhBody::Hidden() const { return data.flags2.True(0x20000); }
inline void CPhBody::WakeUp_(unsigned int contacts) { BeAwake_(0, contacts); }
inline CQuaternion CPhBody::OrientImmediate() const { return orient; }
inline float CPhBody::GoalScale() const { return goalscale; }
inline unsigned short CPhBody::CompoundAttachIndex() const { return compoundi; }
inline unsigned int CPhBody::IsSkinned() const { return Geo().HasFull() && Geo().Full().partj.Used(); }
inline float CPhBody::CompoundImpulses() const { return data.compimp; }
inline float CPhBody::ImpulseStrength() const { return data.impk; }
inline float CPhBody::RigidImpulses() const { return data.rigidimp; }
inline CBox CPhBody::Bounds() const { return dop.Bounds(); }
inline float CPhBody::Volume() const { return vol; }
inline float CPhBody::Density() const {
    const float vol_ = Volume();
    return vol_ > 1.1920929e-07f ? Mass() / vol_ : data.density;
}
inline void CPhBody::CollapseQs(C3Vector v) {
    compartq = v;
    comq = compartq;
    for (unsigned __int64 i = 0; i < particleqs.Used(); ++i)
        particleqs[i].q = v;
}
inline void CPhBody::CollapseQs(C3Vector *v) { CollapseQs(v ? *v : compartq); }
inline void CPhBody::UpdateCachedWorldTransform() {
    ToRotation_(orient, geotoworld);
    geotoworld.Row3() = PosImmediate();
}
inline void CPhBody::ApplyRigidImpulse_(const C3Vector &at, const C3Vector &im) { ApplyRigidImpulse_(at, im, DefInverseMass(), comp, InverseInertiaTensor()); }
inline CPhSamplePoint SPhAttachPoint::SamplePoint() const { return CPhSamplePoint(triangle, CPhSamplePoint::eTriangle, u, v, w); }
inline unsigned __int64 CPhBody::NumTriangles() const { return Geo().HasFull() ? Geo().Full().triangles.Used() : 0; }
inline C3Vector SPhDeltaParms::ClosingVelocity() const { return ptv - (t0v * u + t1v * v + t2v * w); }
inline CGeoMath::SLerpVectors CPhBody::LerpRange(float t) const { return CGeoMath::SLerpVectors(t, QRange(), PRange()); }
inline CGeoMath::STriangles<unsigned int> CPhBody::TriRange() const {
    return NumTriangles() ? CGeoMath::STriangles<unsigned int>(&Geo().Full().triangles.mem.ptr[0].p0, sizeof(CPhTriangle), NumTriangles())
                          : CGeoMath::STriangles<unsigned int>(0, 0, 0);
}
}

namespace NRadEngine {
inline CFlagsT<unsigned int, 1> &CPhBody::ColExclude() { return data.collmask; }
inline void CPhBody::SetPriority(float p) { data.priority = p; }
inline void CPhBody::SetBounciness(float b) { data.bounciness = b; }
inline void CPhBody::SetDynamicCollision(unsigned int on) {
    data.flags0.SetTo(0x20000, on);
    if (PackedSphereEffect())
        seqt_ = seqf_ = CVxAddress();
}
inline void CPhBody::SetEffectCollision(unsigned int on) {
    data.flags0.SetTo(0x40000, on);
    if (PackedSphereEffect())
        seqt_ = seqf_ = CVxAddress();
}
inline void CPhBody::SetForceFieldCollision(unsigned int on) { data.flags0.SetTo(0x200, on); }
inline void CPhBody::SetFeelsForceFields(unsigned int on) { data.flags0.SetTo(0x100, on); }
inline void CPhBody::SetDynamicFriction(float f) {
    data.dfric = f;
    dfric = f * xfric;
}
inline void CPhBody::SetStaticFriction(float f) {
    RAD_ASSERT(f >= 0.0f);
    data.sfric = f;
    sfric = f * xfric;
}
inline void CPhBody::SetPolarization(const CQuaternion &ori, unsigned int wakeup) {
    PH_VALIDATE(ori);
    if (wakeup)
        WakeUpDeferred();
    goalorient = ori;
}
inline CPhBodyParticles::CPhBodyParticles(CPhBody &body) : owner(&body) {}
inline CPhBodyParticles::~CPhBodyParticles() {}
inline CTable<CPhParticleQ> &CPhBodyParticles::ParticleQs() const { return owner->particleqs; }
}

namespace NRadEngine {
inline CSymbol64 CPhBody::Name() const { return data.name; }
inline unsigned int CPhBody::Integrates() const { return data.flags0.True(0x800); }
inline unsigned int CPhBody::Primary() const { return data.flags0.True(0x8000000); }
inline unsigned int CPhBody::PrimaryCandidate() const { return data.flags0.True(0x10000000); }
inline void CPhBody::SetPrimary(unsigned int on) { data.flags0.SetTo(0x8000000, on); }
inline void CPhBody::SetQueryCollision(unsigned int on) { data.flags0.SetTo(0x80000, on); }
inline void CPhBody::SetVisibleToEvents(unsigned int on) { data.flags1.SetTo(0x200000, on); }
inline CQuaternion CPhBody::OrientGoal() const { return drot * orient; }
}

namespace NRadEngine {
inline C3Vector CPhBody::PosGoal() const { return COMImmediate() - COMOffset() * GoalScale() * (drot * orient) + PosDelta(); }
inline C3Vector CPhBody::ParticleGoal(unsigned __int64 idx) const { return ParticleImmediate(idx) + PosDelta(); }
inline void CPhBody::SetParticleGoal(const C3Vector &p, unsigned __int64 idx) {
    WakeUpDeferred();
    dpos = p - ParticleImmediate(idx);
}
}

namespace NRadEngine {
inline float CPhBody::Bounciness() const { return data.bounciness; }
inline float CPhBody::LocalTimeScale() const { return data.timescale; }
inline float CPhBody::AngularVelocityRecoveryMax() const { return data.avrecovmax; }
inline float CPhBody::LinearDamping() const { return data.ldamp; }
inline float CPhBody::RotationDamping() const { return data.rdamp; }
inline float CPhBody::DeviationDamping() const { return data.ddamp; }
inline float CPhBody::AngularVelocityRecovery() const { return data.avrecov; }
inline unsigned int CPhBody::Deforms() const { return data.flags0.True(0x400); }
inline unsigned int CPhBody::FrictionOverride() const { return data.flags0.True(0x100000); }
inline unsigned int CPhBody::FrictionHack() const { return data.flags2.True(0x20000000); }
inline const CFlagsT<unsigned int, 1> &CPhBody::FriExclude() const { return data.fricmask; }
inline C3Vector SPhDeltaParms::InitialClosingVelocity() const { return ivp - (ivt0 * u + ivt1 * v + ivt2 * w); }
inline C3Vector SPhEdgeDeltaParms::InitialClosingVelocity() const { return ive0 * (1.0f - ew) + ive1 * ew - (ivf0 * (1.0f - fw) + ivf1 * fw); }
}
namespace NRadEngine {
inline unsigned int CPhBody::WeakCollisionTriggered() const { return data.flags2.True(0x1000000); }
inline unsigned int CPhBody::FeelsZoneMotion() const { return data.flags1.True(0x1000000); }
inline unsigned int CPhBody::UseOverrideAccel() const { return data.flags2.True(0x80000); }
}

namespace NRadEngine {
inline unsigned int CPhBody::VisDeactivation() const { return data.flags1.True(0x800); }
inline unsigned int CPhBody::Visible() const { return data.flags1.True(0x80000000); }
inline unsigned int CPhBody::LodEnabled() const { return data.flags1.True(0x80000); }
inline unsigned int CPhBody::SleepDelay() const { return data.sleepd; }
inline CGeoMath::SVectors CPhBody::DefRange() const {
    return NumParticles() ? CGeoMath::SVectors(&Geo().Particles()[0].p.x, sizeof(CPhParticle), NumParticles()) : CGeoMath::SVectors(0, 0, 0);
}
}

namespace NRadEngine {
inline void CPhBody::SetAngLinVelocity(const C3Vector &angular, const C3Vector &linear, float strength) { SetAngularVelocity(angular, COMImmediate(), linear, strength); }
inline void CPhBody::SetInertiaFreeMotion(const CTransfQ &motion) {
    if (!Warped() && DynamicMode()) {
        data.flags2.Set(0x40000);
        inertiafreemotion = motion;
    }
}
}

#include "engine/libs/containers/cmemblock.h"
namespace NRadEngine {
inline void CPhBody::SetLinearDamping(float d) { RAD_ASSERT(d >= 0.0f && d <= 1.0f); data.ldamp = d; }
inline void CPhBody::SetRotationDamping(float d) { RAD_ASSERT(d >= 0.0f && d <= 1.0f); data.rdamp = d; }
inline void CPhBody::SetDeviationDamping(float d) { RAD_ASSERT(d >= 0.0f && d <= 1.0f); data.ddamp = d; }
inline void CPhBody::SetImpactVelocity(float v) { data.impactvel = v; }
}

inline NRadEngine::CPhParticle &NRadEngine::CPhBodyParticles::Particle(unsigned __int64 i) const { return owner->particles[i]; }

namespace NRadEngine {
inline CGeoMath::SVectors CPhBody::FrozenOffRange() const {
    return NumParticles() ? CGeoMath::SVectors(&offsets[0].x, sizeof(C3Vector), NumParticles()) : CGeoMath::SVectors(0, 0, 0);
}
}

inline void NRadEngine::CPhBody::SetAirResistance(float a) { data.airresist = a; }
inline void NRadEngine::CPhBody::SetSleepThreshold(float t) { data.sleept = t; }
inline void NRadEngine::CPhBody::SetMotionThreshold(float t) { data.motiont = t; }
inline void NRadEngine::CPhBody::SetRigidImpulses(float r) { data.rigidimp = CMath::Saturate(r); }

namespace NRadEngine {
inline void CPhBody::SetCannotSleep(unsigned int on) { data.flags0.SetTo(0x40, on); }
inline void CPhBody::SetParticleCollision(unsigned int on) { data.flags0.SetTo(0x2000, on); }
inline void CPhBody::SetEdgeCollision(unsigned int on) { data.flags0.SetTo(0x4000, on); }
inline void CPhBody::SetTriangleCollision(unsigned int on) { data.flags0.SetTo(0x8000, on); }
inline void CPhBody::SetExtConstraintsK(float k) { RAD_ASSERT(k >= 0.0f && k <= 1.0f); data.kextern = k; }
inline void CPhBody::SetMass(float m, unsigned int dynamicpair) {
    RAD_ASSERT(m > 0.0f && m < kRealInf);
    if (DynamicMode()) {
        data.mass = m;
        data.imass = 1.0f / m;
        if (dynamicpair) {
            dmass_ = data.mass;
            dimass_ = data.imass;
        }
    } else if (dynamicpair) {
        dmass_ = m;
        dimass_ = 1.0f / m;
    }
}
}
namespace NRadEngine {
inline unsigned int CPhBody::RigidIters() const { return data.rigiditers; }
}

namespace NRadEngine {
inline unsigned int CPhBody::HasBones() const { return data.bonecount != 0; }
inline void CPhBody::SetBodySet(unsigned int set) { data.bodyset = set; }
}

namespace NRadEngine {
inline void CPhBody::SetCOMImmediate(const C3Vector &pos, unsigned int a, unsigned int b, unsigned int c) { MoveImmediate(pos - COMGoal(), a, b, c); }
inline unsigned int CPhBody::AwakeIfVisible() const { return data.visiblerange > 0.0f; }
inline void CPhBody::SetLastWithinFrustumResult(unsigned int b) { data.flags2.SetTo(0x100000, b); }
inline void CPhBody::SetLastAwakeIfVisibleResult(unsigned int b) { data.flags1.SetTo(0x20000, b); }
inline unsigned int CPhBody::ExternalLodEnabled() const { return data.flags1.True(0x100000); }
inline float CPhBody::VisibleRange() const { return data.visiblerange; }
inline void CPhBody::SetLodPercent(float percent)
{
    lodpercent = CMath::Saturate(percent);
    if (lodpercent == 0.0f)
        SetSkinningRecovery();
}
inline unsigned int CPhBody::LastAwakeIfVisibleResult() const { return data.flags1.True(0x20000); }
inline unsigned int CPhBody::LastWithinFrustumResult() const { return data.flags2.True(0x100000); }
}

inline const NRadEngine::CPhParticle &NRadEngine::CPhBodyReadParticles::Particle(unsigned __int64 i) const { return owner->particles[i]; }

namespace NRadEngine {
inline void CPhBody::SetLocalTimeScale(float s) { data.timescale = CMath::Max(0.001f, s); }
}

#include "multicore/ctaskkernel.h"
#include "physics/cphpoly3.h"
#include "threading/cthreaddata.h"
namespace NRadEngine {
inline void SPhSearchParms::TimesOfCoplanarity() {
    C3Vector v10 = v1 - v0;
    C3Vector v20 = v2 - v0;
    C3Vector v30 = v3 - v0;
    C3Vector p10 = p1 - p0;
    C3Vector p20 = p2 - p0;
    C3Vector p30 = p3 - p0;
    C3Vector v20xv30 = C3Vector::Cross(v20, v30);
    C3Vector p20xv10 = C3Vector::Cross(p20, v10);
    C3Vector p30xv20 = C3Vector::Cross(p30, v20);
    C3Vector p10xp20 = C3Vector::Cross(p10, p20);
    c3 = C3Vector::Dot(v10, v20xv30);
    c2 = C3Vector::Dot(p10, v20xv30) - C3Vector::Dot(v30, p20xv10) - C3Vector::Dot(v10, p30xv20);
    c1 = C3Vector::Dot(v30, p10xp20) - C3Vector::Dot(p10, p30xv20) - C3Vector::Dot(p30, p20xv10);
    c0 = C3Vector::Dot(p30, p10xp20);
    double csum = CMath::Abs(c0) + CMath::Abs(c1) + CMath::Abs(c2) + CMath::Abs(c3);
    if (csum > 7.1054273576010019e-15) {
        csum = 4.0 / csum;
        c0 *= csum;
        c1 *= csum;
        c2 *= csum;
        c3 *= csum;
    }
    CPhPoly3 poly(0.0, 1.0);
    poly.ComputeRoots(c0, c1, c2, c3);
    unsigned __int64 r10 = poly.r[1] < poly.r[0];
    unsigned __int64 r20 = poly.r[2] < poly.r[0];
    unsigned __int64 r21 = poly.r[2] < poly.r[1];
    r[r10 + r20] = poly.r[0];
    r[!r10 + r21] = poly.r[1];
    r[!r20 + !r21] = poly.r[2];
}
inline float SPhEdgeDeltaParms::LowestTimeBound(unsigned int tag) const {
    float t = INFINITY;
    if (ebody->DynamicMode()) {
        if (!esoft) {
            if (ebody->rctag_ == tag && t > ebody->rcrft_)
                t = ebody->rcrft_;
        } else {
            if (ep0x->rtag == tag && t > ep0x->crft)
                t = ep0x->crft;
            if (ep1x->rtag == tag && t > ep1x->crft)
                t = ep1x->crft;
        }
    }
    if (fbody->DynamicMode()) {
        if (!fsoft) {
            if (fbody->rctag_ == tag && t > fbody->rcrft_)
                t = fbody->rcrft_;
        } else {
            if (fp0x->rtag == tag && t > fp0x->crft)
                t = fp0x->crft;
            if (fp1x->rtag == tag && t > fp1x->crft)
                t = fp1x->crft;
        }
    }
    return t;
}
inline unsigned int CPhBody::BodiesDoContactDamping(CPhBody &a, CPhBody &b) {
    if (!a.Active() || !b.Active() || a.Asleep() || b.Asleep())
        return 0;
    if (a.DynamicMode()) {
        if (a.DynamicContactDamping() > 0.0f && b.DynamicMode())
            return 1;
        if (a.StaticContactDamping() > 0.0f && b.StaticMode())
            return 1;
    }
    if (b.DynamicMode()) {
        if (b.DynamicContactDamping() > 0.0f && a.DynamicMode())
            return 1;
        if (b.StaticContactDamping() > 0.0f && a.StaticMode())
            return 1;
    }
    return 0;
}
inline void CPhBody::ValidateAccessToGrids(unsigned int fulldop) {
#ifdef LEQ_ANDROID
    for (unsigned int tries = 0; !gridslock->AttemptLock(); ::NLeq::WaitABit(tries)) {
#else
    while (!gridslock->AttemptLock()) {
#endif
        if (gridsgroup_.value != 0) {
            CThreadData<CTaskKernel, 0> kernel;
            kernel->ExecuteTask(&gridsgroup_);
        }
    }
    if (!fgready)
        UpdateGridsData(fulldop);
    RAD_ASSERT(fgready);
    gridslock->Unlock();
}
inline float CPhBody::StaticContactPressure() const { return stacont_; }
inline float CPhBody::DynamicContactPressure() const { return dyncont_; }
inline float CPhBody::ContactPressure() const { return StaticContactPressure() + DynamicContactPressure(); }
inline unsigned int CPhBody::HasContact() const { return ContactPressure() > FLT_EPSILON; }
inline C3Vector CPhBody::ContactClosingVel() const {
    return HasContact() ? (stacont.clv + dyncont.clv) / ContactPressure() : C3Vector(0.0f);
}
inline C3Vector CPhBody::ContactImpactVel() const {
    C3Vector nrm = ContactNormal();
    return C3Vector::Dot(ContactClosingVel(), nrm) * nrm;
}
inline void CPhBody::UpdateCachedHull() {
    if (!settingup_) {
        dop = StaticMultibody() ? CKDop<3>() : Hull_((unsigned short)-1);
        qdop = pdop = dop;
        VoxelizeBounds();
    }
}
inline void CPhBody::DecrConstraints(const CPhTarget &cons) {
    RAD_ASSERT(numcons > 0);
    --numcons;
    for (unsigned __int64 i = 0; i < extcons.Used(); ++i) {
        if (extcons[i] == cons) {
            extcons[i] = extcons.GetLast();
            extcons.RemoveLast();
            break;
        }
    }
}
inline C3Vector CPhBody::SupportMap(const C3Vector &axis) const {
    C3Vector support = COMImmediate();
    float maxd = -INFINITY;
    for (unsigned __int64 i = 0; i < particles.Used(); ++i) {
        const C3Vector &p = particles[i].p;
        float d = C3Vector::Dot(axis, p);
        if (d > maxd) {
            maxd = d;
            support = p;
        }
    }
    return support;
}
inline void CPhBody::SetParticleImmediate(const C3Vector &p, unsigned __int64 idx, unsigned int a, unsigned int b, unsigned int c) {
    MoveImmediate(p - ParticleGoal(idx), a, b, c);
}
}

#include "engine/libs/containers/cmemparms.h"
#include <math.h>
namespace NRadEngine {
inline CPhBody::CPhBody(CSymbol64 type)
    : CPhItem(type), bodyclass(0), compoundi(0xffff), rbounds(0xffff), numcons(0), skinoverblend(0.0f), longrangeretract(0.0f), skinoverradcl(kEmptySymbol),
      skinoverbackcl(kEmptySymbol), skinoverfrontcl(kEmptySymbol), itmem(0), itmemsize(0), particles(CMemParmsT<unsigned __int64>(0, 0)),
      particleqs(CMemParmsT<unsigned __int64>(0, 0)), pvelvects(CMemParmsT<unsigned __int64>(0, 0)), predvelvects(CMemParmsT<unsigned __int64>(0, 0)),
      prevvelvects(CMemParmsT<unsigned __int64>(0, 0)), pvelcorrs(CMemParmsT<unsigned __int64>(0, 0)), pclextras(CMemParmsT<unsigned __int64>(0, 0)),
      offsets(CMemParmsT<unsigned __int64>(0, 0)), trixt(CMemParmsT<unsigned __int64>(0, 0)), trilocks(CMemParmsT<unsigned __int64>(0, 0x20)),
      ttridops(CMemParmsT<unsigned __int64>(0, 0)), tpardops(CMemParmsT<unsigned __int64>(0, 0)), tedgdops(CMemParmsT<unsigned __int64>(0, 0)),
      ttridoplocks(CMemParmsT<unsigned __int64>(0, 0x20)), skinparts(CMemParmsT<unsigned __int64>(0, 0)), skinattrs(CMemParmsT<unsigned __int64>(0, 0)),
      goalelapseds(HUGE_VALF), fgready(0), fgrids(CMemParmsT<unsigned __int64>(0, 8)), conbods(CMemParmsT<unsigned __int64>(0, 8)),
      extcons(CMemParmsT<unsigned __int64>(0, 8)), consevts(CMemParmsT<unsigned __int64>(0, 0x20)), locmodeidx(CMemParmsT<unsigned __int64>(0, 0)),
      attachhosts(CMemParmsT<unsigned __int64>(0, 0x10)), ctstrength(1.0f), attachctk(1.0f), it(0.0f), iit(0.0f), vol(0.0f), intmotion(0.0f),
      volstrain(0.0f), linstrain(0.0f), bendstrain(0.0f), goalscale(1.0f), defrate(0.0f), shapemul(1.0f), femmul(1.0f), clustmul(1.0f), distmul(1.0f),
      pressuremul(1.0f), volumemul(1.0f), perfenable(1.0f), prevtimescale(1.0f), xfric(1.0f), sfric(0.0f), dfric(0.0f), ffric(0.0f), visarea(0.0f),
      lodpercent(1.0f), context(0), icontext(0xffffffffffffffff), pidx(0xffffffffffffffff), sleep(0), sleepready(0), motionready(0), stacont(),
      stacont_(0.0f), dyncont(), dyncont_(0.0f), stamask(0), dynmask(0), sefcnd_(CMemParmsT<unsigned __int64>(0, 0x40)),
      sefhash_(CMemParmsT<unsigned __int64>(0, 0x20)), visupdate_(0), forcestatic(0), dmass_(0.0f), dimass_(0.0f), inviters_(0.0f), accths_(0.0f), rtag_(0),
      stag_(0), actvt_(0), actvi_(0xffffffffffffffff), scrref_(0), smbbase_(0xffffffffffffffff), qreci_(0xffffffffffffffff), qboi_(0), fromsolver_(0),
      nowakeup_(0), settingup_(0), zone_(0), origqs_(0) {}
}

namespace NRadEngine {
inline C3Vector SPhEdgeDeltaParms::ClosingVelocity() const { return e0v * (1.0f - ew) + e1v * ew - (f0v * (1.0f - fw) + f1v * fw); }
}

namespace NRadEngine {
inline void SPhDeltaParms::RecordCollision() {
    if (toc < ftoc) {
        fu = u;
        fv = v;
        fw = w;
        ftoc = toc;
    }
}
inline void SPhEdgeDeltaParms::RecordCollision() {
    if (toc < ftoc) {
        few = ew;
        ffw = fw;
        ftoc = toc;
    }
}
inline unsigned int CPhBody::Collided(SPhDeltaParms &p) { return p.cstatic ? CollidedStatic(p) : CollidedDynamic(p); }
inline C3Vector CPhBody::ContactNormal() const { return (stacont.nrm + dyncont.nrm).NormalizedOrZero(); }
}

namespace NRadEngine {
inline unsigned int CPhBody::JointConstraints() const { return data.flags1.True(0x200); }
}

namespace NRadEngine {
inline float CPhBody::JointConstraintsK() const { return data.kjoint; }
}

namespace NRadEngine {
inline void CPhBody::ClearVelocity() {
    CMemory::Zero(pvelvects.Get(), pvelvects.Used() * sizeof(C3Vector));
    comv = C3Vector(0.0f, 0.0f, 0.0f);
    comvq = C3Vector(0.0f, 0.0f, 0.0f);
    lastaccel = C3Vector(0.0f, 0.0f, 0.0f);
}
}

#include "engine/libs/containers/csparsegrid.h"
namespace NRadEngine {
inline void CPhBody::TranslateGrids(const C3Vector &offset) {
    for (unsigned __int64 i = 0; i < fgrids.Used(); ++i)
        fgrids[i]->TranslateGrid(offset);
}
}

namespace NRadEngine {
inline void CPhBody::SetStaticCollision(unsigned int on) {
    data.flags0.SetTo(0x10000, on);
    if (PackedSphereEffect()) { seqt_ = seqf_ = CVxAddress(); }
}
}

inline const ::NRadEngine::CTable<::NRadEngine::SPhAttachHost> & NRadEngine::CPhBody::AttachHosts() const { return attachhosts; }
inline ::NRadEngine::SPhBodyData & NRadEngine::CPhBody::BodyData() { return data; }
inline const ::NRadEngine::SPhBodyData & NRadEngine::CPhBody::BodyData() const { return data; }
inline ::NRadEngine::C3Vector NRadEngine::CPhBody::COMPrevious() const { return comq; }
inline unsigned int NRadEngine::CPhBody::Constraints() const { return numcons; }
inline ::NRadEngine::CPresence * NRadEngine::CPhBody::Context() const { return context; }
inline float NRadEngine::CPhBody::DynamicFriction() const { return dfric; }
inline const ::NRadEngine::C3Vector & NRadEngine::CPhBody::FrozenOffset(unsigned __int64 a0) const { return offsets[a0]; }
inline const ::NRadEngine::CGMaterialFX & NRadEngine::CPhBody::Fx() const { return fx; }
inline const ::NRadEngine::CTable<::NRadEngine::CSparseGrid *> & NRadEngine::CPhBody::Grids() const { return fgrids; }
inline float NRadEngine::CPhBody::InternalConstraintStrength() const { return ctstrength; }
inline const ::NRadEngine::C33Matrix & NRadEngine::CPhBody::InverseInertiaTensor() const { return iit; }
inline ::NRadEngine::CQuaternion NRadEngine::CPhBody::OrientPrevious() const { return qorient; }
inline unsigned __int64 NRadEngine::CPhBody::ParticleIndex() const { return pidx; }
inline ::NRadEngine::CTable<::NRadEngine::C3Vector> & NRadEngine::CPhBody::ParticleVelocities() { return pvelvects; }
inline ::NRadEngine::CTable<::NRadEngine::CPhParticle> & NRadEngine::CPhBody::Particles() { return particles; }
inline const ::NRadEngine::CTable<::NRadEngine::CPhParticle> & NRadEngine::CPhBody::Particles() const { return particles; }
inline ::NRadEngine::CQuaternion NRadEngine::CPhBody::Polarization() const { return goalorient; }
inline const ::NRadEngine::CTable<::NRadEngine::C3Vector> & NRadEngine::CPhBody::PrevParticleVelocities() const { return prevvelvects; }
inline float NRadEngine::CPhBody::PrevTimeScale() const { return prevtimescale; }
inline ::NRadEngine::C3Vector NRadEngine::CPhBody::PrevVelocity() const { return comvq; }
inline void NRadEngine::CPhBody::RemoveAllConstraintEvents() { consevts.Reset(); }
inline void NRadEngine::CPhBody::SetAttachmentConstraintStrength(float a0) { attachctk = a0; }
inline void NRadEngine::CPhBody::SetContext(::NRadEngine::CPresence *a0) { context = a0; }
inline void NRadEngine::CPhBody::SetInternalConstraintStrength(float a0) { ctstrength = a0; }
inline void NRadEngine::CPhBody::SetLongRangeConstraintsRetract(float a0) { longrangeretract = a0; }
inline unsigned __int64 NRadEngine::CPhBody::SleepHysteresis() const { return sleepready; }
inline float NRadEngine::CPhBody::StaticFriction() const { return sfric; }
inline float NRadEngine::CPhBody::StrainBending() const { return bendstrain; }
inline float NRadEngine::CPhBody::StrainVolumetric() const { return volstrain; }
inline void NRadEngine::CPhBody::Touch() { data.Touch(); }
inline float NRadEngine::CPhBody::VolumeMul() const { return volumemul; }

namespace NRadEngine {
inline float SPhDeltaParms::LowestTimeBound(unsigned int tag) const
{
    float t = INFINITY;
    if (pbody->DynamicMode()) {
        if (!psoft) {
            if (pbody->rctag_ == tag && t > pbody->rcrft_)
                t = pbody->rcrft_;
        } else {
            if (ptx->rtag == tag && t > ptx->crft)
                t = ptx->crft;
        }
    }
    if (tbody->DynamicMode()) {
        if (!tsoft) {
            if (tbody->rctag_ == tag && t > tbody->rcrft_)
                t = tbody->rcrft_;
        } else {
            if (t0x->rtag == tag && t > t0x->crft)
                t = t0x->crft;
            if (t1x->rtag == tag && t > t1x->crft)
                t = t1x->crft;
            if (t2x->rtag == tag && t > t2x->crft)
                t = t2x->crft;
        }
    }
    return t;
}
}
namespace NRadEngine {
inline void CPhBody::ApplyTriangleImpulse_(unsigned __int64 t0, unsigned __int64 t1, unsigned __int64 t2, const C3Vector &im, float u, float v, float w) {
    C3Vector im0 = im * u;
    C3Vector im1 = im * v;
    C3Vector im2 = im * w;
    pvelvects[t0] += im0;
    pvelvects[t1] += im1;
    pvelvects[t2] += im2;
}
}
namespace NRadEngine {
inline void CPhBody::SetCOMGoal(const C3Vector &p) {
    PH_VALIDATE(p);
    WakeUpDeferred();
    dpos += p - COMGoal();
}
}

inline const ::NRadEngine::CTable<::NRadEngine::CPhParticleQ> & NRadEngine::CPhBody::ParticleQs() const { return particleqs; }
inline ::NRadEngine::CTable<::NRadEngine::CPhParticleQ> & NRadEngine::CPhBody::ParticleQs() { return particleqs; }
