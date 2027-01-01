#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cmemparms.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/numerics/c34matrix.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cgeomath.h"
#include "engine/libs/physics/cphid.h"
#include "engine/libs/physics/data/cphdata.h"
#include <stddef.h>
namespace NRadEngine { class CPhTarget; }
namespace NRadEngine { class CPhJoint; }
namespace NRadEngine { class C34Matrix; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { struct SPhSkeletonData; }
namespace NRadEngine { class CTransfQ; }
namespace NRadEngine { class CAnimPose; }
namespace NRadEngine { class CAnimMask; }
namespace NRadEngine { template <class T0> class CPhTable; }
namespace NRadEngine { class CPhSkeleton; }
namespace NRadEngine { class CPhId; }
namespace NRadEngine {
class CPhSkeleton : public ::NRadEngine::CPhItem {
protected:
    static const ::NRadEngine::CSymbol64 type_;
public:
    ::NRadEngine::SPhSkeletonData data;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    unsigned int iters;
    float lod;
    volatile RAD_LONG taskcount;
    unsigned int iter_;
    ::NRadEngine::C3Vector skincom;
    ::NRadEngine::C34Matrix xform;
    ::NRadEngine::CTable<::NRadEngine::CPhTarget> bodies;
    ::NRadEngine::CTable<::NRadEngine::CPhTarget> fields;
    ::NRadEngine::CTable<::NRadEngine::CPhJoint> joints;
    ::NRadEngine::CTable<::NRadEngine::C34Matrix> xforms;
    ::NRadEngine::CTable<::NRadEngine::C34Matrix> pforms;
    ::NRadEngine::CTable<::NRadEngine::C34Matrix> deltas;
    ::NRadEngine::CTable<::NRadEngine::C34Matrix> sforms;
    ::NRadEngine::TTaskGroup group;
    ::NRadEngine::CGeoMath::SEigenBasis eigen;
protected:
    void Translate_(const ::NRadEngine::C3Vector &);
    void EndTaskChain();
    void ProjectPose();
    void ProjectAveraged();
    void FinalizeAveraged();
    void ProjectEven();
    void ProjectOdd();
    void NextIteration();
    void StartFrameContinuation();
public:
    static ::NRadEngine::CSymbol64 Type_();
    CPhSkeleton(::NRadEngine::CSymbol64 = type_);
    void Setup(const ::NRadEngine::SPhSkeletonData &, const ::NRadEngine::CTable<::NRadEngine::CPhTarget> &, const ::NRadEngine::CTransfQ &);
    void AddField(const ::NRadEngine::CPhTarget &);
    void Destruct_();
    void ClearSkinnedFields();
    void SetPotentialField();
    void StartFrame();
    void EndFrame();
    void StartEffectFrame();
    void WakeUp();
    void ComputePose();
    void FlattenPose();
    void ProjectConstraints(float);
    void ApplySoftSkinCorrection();
    void BlendSkinning();
    void PrepareSkinning();
    ::NRadEngine::CTable<::NRadEngine::CPhJoint> & Joints();
    const ::NRadEngine::CTable<::NRadEngine::CPhJoint> & Joints() const;
    const ::NRadEngine::CTable<::NRadEngine::C34Matrix> & JointMatrices() const;
    const ::NRadEngine::CTable<::NRadEngine::C34Matrix> & InvPrevMatrices() const;
    const ::NRadEngine::CTable<::NRadEngine::C34Matrix> & DeltaMatrices() const;
    const ::NRadEngine::CTable<::NRadEngine::C34Matrix> & SkinMatrices() const;
    const ::NRadEngine::CTable<::NRadEngine::CPhTarget> & Bodies() const;
    void PoseImmediate(::NRadEngine::CAnimPose &) const;
    unsigned __int64 JointIndex(::NRadEngine::CSymbol64) const;
    void SetIters(unsigned int);
    unsigned int Iters() const;
    void SetLodPercent(float);
    float LodPercent() const;
    unsigned int Simulates() const;
    unsigned int Masked() const;
    unsigned int Warped() const;
    unsigned int DetachDrivers() const;
    unsigned int ResolveSoft() const;
    unsigned int ResolveAveraged() const;
    unsigned int RigidMode() const;
    unsigned int WillShapeMatch() const;
    unsigned int UsesDriver() const;
    unsigned int SkinnedFull() const;
    unsigned int SkinnedEffect() const;
    unsigned int PotentialFull() const;
    unsigned int PotentialEffect() const;
    unsigned int SkinnedField() const;
    unsigned int PotentialField() const;
    unsigned int SoftSkinned() const;
    unsigned int HasSkinning() const;
    unsigned int HasSkinDeltas() const;
    unsigned int FullAnim() const;
    unsigned int Sleeping() const;
    void SetSimulates(unsigned int);
    void SetMasked(unsigned int);
    void SetDetachDrivers(unsigned int);
    void SetResolveSoft(unsigned int);
    void SetResolveAveraged(unsigned int);
    void SetRigidMode(unsigned int);
    void ClearHasSkinDeltas();
    void SetPose(const ::NRadEngine::CAnimPose &, const ::NRadEngine::CTransfQ &);
    void SetAnimMask(const ::NRadEngine::CAnimMask &);
    void SetOrigin(const ::NRadEngine::CTransfQ &);
    unsigned __int64 MemoryUsage() const;
    template <class TABLE> friend struct SPhTranslateTask;
    template <class TASK, unsigned __int64 COUNT, void (::NRadEngine::CPhSkeleton::*CONTINUATION)()> friend struct SPhJointTaskSpawn;
protected:
    template <class TASK, unsigned __int64 COUNT, void (::NRadEngine::CPhSkeleton::*CONTINUATION)()> void MulticoreProcessJoints(const char *);
    template <void (::NRadEngine::CPhSkeleton::*CONTINUATION)()> void CompleteTask();
};
}
static_assert(sizeof(::NRadEngine::CPhSkeleton) == 840, "sizeof NRadEngine::CPhSkeleton");
static_assert(offsetof(::NRadEngine::CPhSkeleton, data) == 56, "offsetof NRadEngine::CPhSkeleton::data");
static_assert(offsetof(::NRadEngine::CPhSkeleton, flags) == 232, "offsetof NRadEngine::CPhSkeleton::flags");
static_assert(offsetof(::NRadEngine::CPhSkeleton, iters) == 236, "offsetof NRadEngine::CPhSkeleton::iters");
static_assert(offsetof(::NRadEngine::CPhSkeleton, lod) == 240, "offsetof NRadEngine::CPhSkeleton::lod");
static_assert(offsetof(::NRadEngine::CPhSkeleton, taskcount) == 244, "offsetof NRadEngine::CPhSkeleton::taskcount");
static_assert(offsetof(::NRadEngine::CPhSkeleton, iter_) == 248, "offsetof NRadEngine::CPhSkeleton::iter_");
static_assert(offsetof(::NRadEngine::CPhSkeleton, skincom) == 252, "offsetof NRadEngine::CPhSkeleton::skincom");
static_assert(offsetof(::NRadEngine::CPhSkeleton, xform) == 264, "offsetof NRadEngine::CPhSkeleton::xform");
static_assert(offsetof(::NRadEngine::CPhSkeleton, bodies) == 312, "offsetof NRadEngine::CPhSkeleton::bodies");
static_assert(offsetof(::NRadEngine::CPhSkeleton, fields) == 368, "offsetof NRadEngine::CPhSkeleton::fields");
static_assert(offsetof(::NRadEngine::CPhSkeleton, joints) == 424, "offsetof NRadEngine::CPhSkeleton::joints");
static_assert(offsetof(::NRadEngine::CPhSkeleton, xforms) == 480, "offsetof NRadEngine::CPhSkeleton::xforms");
static_assert(offsetof(::NRadEngine::CPhSkeleton, pforms) == 536, "offsetof NRadEngine::CPhSkeleton::pforms");
static_assert(offsetof(::NRadEngine::CPhSkeleton, deltas) == 592, "offsetof NRadEngine::CPhSkeleton::deltas");
static_assert(offsetof(::NRadEngine::CPhSkeleton, sforms) == 648, "offsetof NRadEngine::CPhSkeleton::sforms");
static_assert(offsetof(::NRadEngine::CPhSkeleton, group) == 704, "offsetof NRadEngine::CPhSkeleton::group");
static_assert(offsetof(::NRadEngine::CPhSkeleton, eigen) == 712, "offsetof NRadEngine::CPhSkeleton::eigen");
namespace NRadEngine { inline CSymbol64 CPhSkeleton::Type_() { return type_; } }
namespace NRadEngine {
inline unsigned int CPhSkeleton::PotentialFull() const { return flags.True(0x400); }
inline unsigned int CPhSkeleton::PotentialEffect() const { return flags.True(0x800); }
inline unsigned int CPhSkeleton::Sleeping() const { return flags.True(0x40000); }
}

namespace NRadEngine {
inline unsigned int CPhSkeleton::WillShapeMatch() const { return RigidMode() && flags.True(0x80000); }
inline const CTable<C34Matrix> &CPhSkeleton::JointMatrices() const { return xforms; }
inline const CTable<C34Matrix> &CPhSkeleton::InvPrevMatrices() const { return pforms; }
inline const CTable<C34Matrix> &CPhSkeleton::SkinMatrices() const { return sforms; }
}

inline const ::NRadEngine::CTable<::NRadEngine::CPhTarget> & NRadEngine::CPhSkeleton::Bodies() const { return bodies; }
inline void NRadEngine::CPhSkeleton::ClearHasSkinDeltas() { flags.Clear(65536); }
inline unsigned int NRadEngine::CPhSkeleton::DetachDrivers() const { return flags.True(8); }
inline unsigned int NRadEngine::CPhSkeleton::FullAnim() const { return flags.True(131072); }
inline unsigned int NRadEngine::CPhSkeleton::HasSkinDeltas() const { return flags.True(65536); }
inline unsigned int NRadEngine::CPhSkeleton::HasSkinning() const { return flags.True(32768); }
inline ::NRadEngine::CTable<::NRadEngine::CPhJoint> & NRadEngine::CPhSkeleton::Joints() { return joints; }
inline float NRadEngine::CPhSkeleton::LodPercent() const { return lod; }
inline unsigned int NRadEngine::CPhSkeleton::Masked() const { return flags.True(2); }
inline unsigned int NRadEngine::CPhSkeleton::ResolveAveraged() const { return flags.True(32); }
inline unsigned int NRadEngine::CPhSkeleton::ResolveSoft() const { return flags.True(16); }
inline unsigned int NRadEngine::CPhSkeleton::RigidMode() const { return flags.True(64); }
inline void NRadEngine::CPhSkeleton::SetDetachDrivers(unsigned int a0) { flags.SetTo(8, a0); }
inline void NRadEngine::CPhSkeleton::SetIters(unsigned int a0) { iters = a0; }
inline void NRadEngine::CPhSkeleton::SetMasked(unsigned int a0) { flags.SetTo(2, a0); }
inline void NRadEngine::CPhSkeleton::SetResolveAveraged(unsigned int a0) { flags.SetTo(32, a0); }
inline void NRadEngine::CPhSkeleton::SetResolveSoft(unsigned int a0) { flags.SetTo(16, a0); }
inline void NRadEngine::CPhSkeleton::SetSimulates(unsigned int a0) { flags.SetTo(1, a0); }
inline unsigned int NRadEngine::CPhSkeleton::Simulates() const { return flags.True(1); }
inline unsigned int NRadEngine::CPhSkeleton::SkinnedFull() const { return flags.True(256); }
inline unsigned int NRadEngine::CPhSkeleton::SoftSkinned() const { return flags.True(16384); }
inline unsigned int NRadEngine::CPhSkeleton::UsesDriver() const { return flags.True(128); }

inline const ::NRadEngine::CTable<::NRadEngine::C34Matrix> & NRadEngine::CPhSkeleton::DeltaMatrices() const { return deltas; }
