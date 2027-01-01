#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif
#include "containers/cflags.h"
#include "essentials/csymbol.h"
namespace NRadEngine {
class CPhZone; class CPhBody; class CPhScript; class CPhCompound; class CPhForceField; class CPhSkeleton; class CPhPinConstraint;
class CPhRegionEvent; class CPhConstraintEvent; class CPhContact; class CPhInternalConstraints; class CPhDistanceConstraints;
class CPhShapeConstraints; class CPhPressureConstraints; class CPhItem;
template <class T> class CPhTable;
}
namespace NRadEngine {
class CPhId {
public:
    unsigned int id;
    CPhId(unsigned int = 0xffffffff);
    operator unsigned int() const;
    void Invalidate();
};
static_assert(sizeof(::NRadEngine::CPhId) == 4, "sizeof NRadEngine::CPhId");
}

namespace NRadEngine {
class CPhTarget {
public:
    ::NRadEngine::CSymbol64 type;
    ::NRadEngine::CPhId id;
    ::NRadEngine::CPhId zone;
    unsigned int tag;
    unsigned int useridx;
protected:
    void ValidateTag() const;
public:
    CPhTarget(::NRadEngine::CSymbol64 = ::NRadEngine::kEmptySymbol, ::NRadEngine::CPhId = 0xffffffff, ::NRadEngine::CPhId = 0xffffffff, unsigned int = 0);
    unsigned int HasTarget() const;
    ::NRadEngine::CSymbol64 Type() const;
    ::NRadEngine::CPhId Id() const;
    ::NRadEngine::CPhId Zone() const;
    unsigned int Tag() const;
    unsigned __int64 ToKey() const;
    static ::NRadEngine::CPhTarget FromKey(::NRadEngine::CPhId, ::NRadEngine::CSymbol64, unsigned __int64);
    unsigned int & UserIndex();
    unsigned int UserIndex() const;
    static __int64 Compare(const ::NRadEngine::CPhTarget &, const ::NRadEngine::CPhTarget &);
    unsigned int operator==(const ::NRadEngine::CPhTarget &) const;
    unsigned int operator!=(const ::NRadEngine::CPhTarget &) const;
    unsigned int operator>(const ::NRadEngine::CPhTarget &) const;
    unsigned int operator>=(const ::NRadEngine::CPhTarget &) const;
    unsigned int operator<(const ::NRadEngine::CPhTarget &) const;
    unsigned int operator<=(const ::NRadEngine::CPhTarget &) const;
    void SetType(::NRadEngine::CSymbol64);
    void SetId(::NRadEngine::CPhId);
    void SetZone(::NRadEngine::CPhId);
    void SetTag(unsigned int);
    void Reset();
    ::NRadEngine::CPhZone * ResolveZone() const;
    ::NRadEngine::CPhRegionEvent * ResolveRegionEvent() const;
    ::NRadEngine::CPhConstraintEvent * ResolveConstraintEvent() const;
    ::NRadEngine::CPhBody * ResolveBody() const;
    ::NRadEngine::CPhCompound * ResolveCompound() const;
    ::NRadEngine::CPhForceField * ResolveForceField() const;
    ::NRadEngine::CPhScript * ResolveScript() const;
    ::NRadEngine::CPhSkeleton * ResolveSkeleton() const;
    ::NRadEngine::CPhPinConstraint * ResolvePinConstraint() const;
    ::NRadEngine::CPhDistanceConstraints * ResolveDistanceConstraints() const;
    ::NRadEngine::CPhShapeConstraints * ResolveShapeConstraints() const;
    ::NRadEngine::CPhPressureConstraints * ResolvePressureConstraints() const;
    ::NRadEngine::CPhInternalConstraints * ResolveInternalConstraints() const;
    ::NRadEngine::CPhContact * ResolveContact() const;
    ::NRadEngine::CPhItem * ResolveItem() const;
    template <class T> T *Resolve(const ::NRadEngine::CPhTable<T> &) const;
    ::NRadEngine::CPhZone & TargetZone() const;
};
static_assert(sizeof(::NRadEngine::CPhTarget) == 24, "sizeof NRadEngine::CPhTarget");
}

namespace NRadEngine {
class CPhItem {
protected:
    static const ::NRadEngine::CSymbol64 type_;
public:
    ::NRadEngine::CPhTarget self;
    ::NRadEngine::CPhTarget controller;
    ::NRadEngine::CPhId next;
    ::NRadEngine::CFlagsT<unsigned int,1> status;
    CPhItem(::NRadEngine::CSymbol64);
    void Destruct_();
    unsigned int Alive() const;
    ::NRadEngine::CSymbol64 Type() const;
    ::NRadEngine::CPhId Id() const;
    ::NRadEngine::CPhId Zone() const;
    unsigned int Tag() const;
    unsigned int Active() const;
    unsigned int LocallyActive() const;
    void SetLocallyActive(unsigned int);
    unsigned int IsDestroying() const;
    void SetDestroying(unsigned int);
    const ::NRadEngine::CPhTarget & Controller() const;
    void SetController(const ::NRadEngine::CPhTarget &);
    ::NRadEngine::CPhZone & ItemZone() const;
    ::NRadEngine::CPhTarget Target() const;
    ::NRadEngine::CPhTarget & Self_();
    ::NRadEngine::CPhId & Next_();
};
static_assert(sizeof(::NRadEngine::CPhItem) == 56, "sizeof NRadEngine::CPhItem");
}

#include "essentials/cglobal.h"
#include "containers/ctable.h"
#include "essentials/cmemory.h"

namespace NRadEngine {

inline CPhId::CPhId(unsigned int v) : id(v) {}
inline CPhTarget::CPhTarget(CSymbol64 t, CPhId i, CPhId z, unsigned int tg) : type(t), id(i), zone(z), tag(tg), useridx(0xffffffff) { ValidateTag(); }
inline CSymbol64 CPhTarget::Type() const { return type; }
inline unsigned int CPhTarget::HasTarget() const { return id != 0xffffffff; }
inline CPhId::operator unsigned int() const { return id; }

template <class T> class CPhTable : public CTable<T> {
public:
    CPhId deadt;
    unsigned int livec;
    CPhTable(const CMemParmsT<unsigned __int64> &parms) : CTable<T>(parms), deadt(0xffffffff), livec(0) {}
    ~CPhTable() { RAD_ASSERT(livec == 0); deadt = CPhId(0xffffffff); }
    unsigned __int64 LiveCount() const { return livec; }
    unsigned __int64 DeadCount() const;
    T &AddItem(CPhId zone, unsigned int tag) {
        T *item;
        if (deadt == 0xffffffff) {
            this->Grow();
            const unsigned __int64 index = this->Last();
            item = this->GetEntry(index);
            CMemory::Construct<T>(item);
            item->Self_().SetId(CPhId((unsigned int)index));
        } else {
            item = this->GetEntry(deadt);
            const CPhId id = deadt;
            deadt = item->Next_();
            CMemory::Construct<T>(item);
            item->Self_().SetId(id);
            item->Next_() = CPhId(0xffffffff);
        }
        item->Self_().SetZone(zone);
        item->Self_().SetTag(tag);
        ++livec;
        return *item;
    }
    void RemoveItem(CPhId id) {
        T *item = this->GetEntry(id);
        if (item->Alive() && !item->IsDestroying()) {
            RAD_ASSERT(livec > 0);
            item->SetDestroying(1);
            --livec;
            item->Destruct_();
            item->SetDestroying(0);
            RAD_ASSERT(item->Next_() == 0xffffffff);
            if (id < this->Last()) {
                item->Next_() = deadt;
                deadt = id;
            } else {
                this->RemoveLast();
            }
        }
    }
    void Reset() {
        CTable<T>::Reset();
        deadt = CPhId(0xffffffff);
        livec = 0;
    }
    void Destruct_() {
        for (unsigned int i = 0; livec; ++i)
            RemoveItem(CPhId(i));
    }
};

template <class T> T *CPhTarget::Resolve(const CPhTable<T> &table) const {
    if (id.id >= table.Used())
        return 0;
    T *item = &table[id.id];
    return item->Alive() && item->self.tag == tag ? item : 0;
}

inline unsigned int CPhItem::Alive() const { return self.HasTarget(); }
inline unsigned int CPhItem::IsDestroying() const { return status.True(2); }
inline void CPhItem::SetDestroying(unsigned int on) { status.SetTo(2, on); }
inline unsigned int CPhItem::LocallyActive() const { return status.True(1); }

}
#ifndef RAD_ASSERT_MSG
#define RAD_ASSERT_MSG(cond, msg) ((void)0)
#endif
#ifndef PH_VALIDATE
#define PH_VALIDATE(x) RAD_ASSERT_MSG(NRadEngine::PhValidateR((x).SquaredMag()), "Physics Infinity or NaN!")
#endif
namespace NRadEngine {
inline unsigned int PhValidateR(float v) { return (reinterpret_cast<const unsigned int &>(v) & 0x7f800000) != 0x7f800000; }
}
namespace NRadEngine {
inline CPhTarget CPhItem::Target() const { return self; }
}

namespace NRadEngine {
inline __int64 CPhTarget::Compare(const CPhTarget &a, const CPhTarget &b) {
    return (((__int64)((__int64)a.type > (__int64)b.type) - (__int64)((__int64)a.type < (__int64)b.type)) * 4 +
            ((__int64)((unsigned int)a.id > (unsigned int)b.id) - (__int64)((unsigned int)a.id < (unsigned int)b.id)) * 2) +
           ((__int64)(a.tag > b.tag) - (__int64)(a.tag < b.tag));
}
}

namespace NRadEngine {
inline void CPhTarget::Reset() { id = CPhId(0xffffffff); }
}

namespace NRadEngine {
inline unsigned int CPhTarget::operator==(const CPhTarget &r) const {
    return Compare(*this, r) == 0;
}
}

namespace NRadEngine {
inline unsigned int CPhTarget::operator>(const CPhTarget &r) const { return Compare(*this, r) > 0; }
inline unsigned int CPhTarget::operator<(const CPhTarget &r) const { return Compare(*this, r) < 0; }
}

namespace NRadEngine {
inline CPhId CPhTarget::Id() const { return id; }
}

namespace NRadEngine {
inline void CPhItem::Destruct_() { self.Reset(); }
}

namespace NRadEngine {
inline CPhId CPhItem::Id() const { return self.Id(); }
}
namespace NRadEngine {
inline void CPhId::Invalidate() { id = 0xffffffff; }
}

#include "multicore/ctaskscheduler.h"
#include "threading/cthreaddata.h"
#ifdef LEQ_ANDROID
#include "leq_platform.h"
#endif
namespace NRadEngine {
template <class T>
void PhRunTask(const T &task, TTaskGroup *group, const char *name, ETaskPriority priority) {
    CThreadData<CTaskKernel, 0> kernel;
    if (kernel->MainCore()) {
        if (!CGlobal<CTaskScheduler>::Instance()->WriteTask(task, group, 0, ~0u, ~0u, priority, name, 0x800000ff).Valid()) {
            T(task).Main();
        }
    } else if (!kernel->WriteTask(task, group, 0, ~0u, ~0u, priority, name, 0x800000ff).Valid()) {
        T(task).Main();
    }
}
template <class T>
void PhMap(T &task, unsigned __int64 count, unsigned __int64 batch, const char *name) {
    CTaskScheduler *sched = CGlobal<CTaskScheduler>::Instance();
#ifdef LEQ_ANDROID
    // To hand up to 4 tiny pieces to other threads and to wait for them costs more than the pieces: in the station 100 times a frame, 80 to 99 % of the pieces below 3 us
    if (batch == 1 && count <= ::NLeq::gSmallMap && ::NLeq::TinyTask(name)) {
        for (unsigned int i = 0; i < (unsigned int)count; ++i)
            task.Main(i);
        return;
    }
#endif
    sched->Map(task, (unsigned int)count, (unsigned int)batch, name, 0x8000ffff);
}
template <class T>
void PhMapAsync(T &task, TTaskGroup *group, volatile RAD_LONG *index, unsigned __int64 count, unsigned __int64 batch, const char *name) {
    CTaskScheduler *sched = CGlobal<CTaskScheduler>::Instance();
    sched->MapAsync(task, group, index, (unsigned int)count, (unsigned int)batch, name, 0x8000ffff);
}
}

namespace NRadEngine {
inline unsigned int CPhTarget::Tag() const {
    ValidateTag();
    return tag;
}
inline unsigned int CPhItem::Tag() const { return self.Tag(); }
inline unsigned int &CPhTarget::UserIndex() { return useridx; }
inline void CPhTarget::SetTag(unsigned int t) {
    tag = t;
    ValidateTag();
}
inline CPhItem::CPhItem(CSymbol64 type) : self(type), status(1) {}
inline CPhTarget &CPhItem::Self_() { return self; }
}

namespace NRadEngine {
inline unsigned int CPhTarget::operator!=(const CPhTarget &r) const { return Compare(*this, r) != 0; }
}

namespace NRadEngine { inline CPhId CPhItem::Zone() const { return self.Zone(); } }

inline const ::NRadEngine::CPhTarget & NRadEngine::CPhItem::Controller() const { return controller; }
inline ::NRadEngine::CPhZone & NRadEngine::CPhItem::ItemZone() const { return self.TargetZone(); }
inline ::NRadEngine::CPhId & NRadEngine::CPhItem::Next_() { return next; }
inline void NRadEngine::CPhItem::SetController(const ::NRadEngine::CPhTarget &a0) { controller = a0; }
inline void NRadEngine::CPhTarget::SetId(::NRadEngine::CPhId a0) { id = a0; }
inline void NRadEngine::CPhTarget::SetZone(::NRadEngine::CPhId a0) { zone = a0; }
inline ::NRadEngine::CPhId NRadEngine::CPhTarget::Zone() const { return zone; }
