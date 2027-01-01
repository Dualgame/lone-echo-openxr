#pragma once

#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/physics/cphpagedpool.h"
#include <stddef.h>
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { struct SPhFieldCand; }
namespace NRadEngine { class CPhSphereCollCand; }
namespace NRadEngine { class CPhZone; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine { class CPlane; }
namespace NRadEngine { struct SPhSphereContactInfo; }
namespace NRadEngine { class CPhPagedPool; }
namespace NRadEngine {
struct SPhEffUniContact {
public:
    ::NRadEngine::CPhBody * b;
    ::NRadEngine::C3Vector local;
    ::NRadEngine::C3Vector implin;
    ::NRadEngine::C3Vector impang;
    float momlin;
    float momang;
    ::NRadEngine::C3Vector dir;
    float dist;
    ::NRadEngine::C3Vector offset;
    float percent;
    float k;
    float imps;
    float df;
    ::NRadEngine::C3Vector fricdist;
    ::NRadEngine::C3Vector linfric;
    ::NRadEngine::C3Vector angfric;
    unsigned int triangle;
    SPhEffUniContact(::NRadEngine::CPhBody *, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float, const ::NRadEngine::C3Vector &, float, float, unsigned int);
    void Project();
    float LinearMomentum() const;
    float AngularMomentum() const;
    float Momentum() const;
};
}
static_assert(sizeof(::NRadEngine::SPhEffUniContact) == 136, "sizeof NRadEngine::SPhEffUniContact");
static_assert(offsetof(::NRadEngine::SPhEffUniContact, b) == 0, "offsetof NRadEngine::SPhEffUniContact::b");
static_assert(offsetof(::NRadEngine::SPhEffUniContact, local) == 8, "offsetof NRadEngine::SPhEffUniContact::local");
static_assert(offsetof(::NRadEngine::SPhEffUniContact, implin) == 20, "offsetof NRadEngine::SPhEffUniContact::implin");
static_assert(offsetof(::NRadEngine::SPhEffUniContact, impang) == 32, "offsetof NRadEngine::SPhEffUniContact::impang");
static_assert(offsetof(::NRadEngine::SPhEffUniContact, momlin) == 44, "offsetof NRadEngine::SPhEffUniContact::momlin");
static_assert(offsetof(::NRadEngine::SPhEffUniContact, momang) == 48, "offsetof NRadEngine::SPhEffUniContact::momang");
static_assert(offsetof(::NRadEngine::SPhEffUniContact, dir) == 52, "offsetof NRadEngine::SPhEffUniContact::dir");
static_assert(offsetof(::NRadEngine::SPhEffUniContact, dist) == 64, "offsetof NRadEngine::SPhEffUniContact::dist");
static_assert(offsetof(::NRadEngine::SPhEffUniContact, offset) == 68, "offsetof NRadEngine::SPhEffUniContact::offset");
static_assert(offsetof(::NRadEngine::SPhEffUniContact, percent) == 80, "offsetof NRadEngine::SPhEffUniContact::percent");
static_assert(offsetof(::NRadEngine::SPhEffUniContact, k) == 84, "offsetof NRadEngine::SPhEffUniContact::k");
static_assert(offsetof(::NRadEngine::SPhEffUniContact, imps) == 88, "offsetof NRadEngine::SPhEffUniContact::imps");
static_assert(offsetof(::NRadEngine::SPhEffUniContact, df) == 92, "offsetof NRadEngine::SPhEffUniContact::df");
static_assert(offsetof(::NRadEngine::SPhEffUniContact, fricdist) == 96, "offsetof NRadEngine::SPhEffUniContact::fricdist");
static_assert(offsetof(::NRadEngine::SPhEffUniContact, linfric) == 108, "offsetof NRadEngine::SPhEffUniContact::linfric");
static_assert(offsetof(::NRadEngine::SPhEffUniContact, angfric) == 120, "offsetof NRadEngine::SPhEffUniContact::angfric");
static_assert(offsetof(::NRadEngine::SPhEffUniContact, triangle) == 132, "offsetof NRadEngine::SPhEffUniContact::triangle");
namespace NRadEngine {
struct SPhEffBdrContact {
public:
    ::NRadEngine::CPhBody * b0;
    ::NRadEngine::CPhBody * b1;
    ::NRadEngine::C3Vector local0;
    ::NRadEngine::C3Vector local1;
    ::NRadEngine::C3Vector implin0;
    ::NRadEngine::C3Vector implin1;
    ::NRadEngine::C3Vector impang0;
    ::NRadEngine::C3Vector impang1;
    float momlin;
    float momang;
    ::NRadEngine::C3Vector dir;
    float dist;
    ::NRadEngine::C3Vector offset;
    float percent;
    float k;
    float imps;
    float df;
    ::NRadEngine::C3Vector fricdist;
    ::NRadEngine::C3Vector linfric0;
    ::NRadEngine::C3Vector linfric1;
    ::NRadEngine::C3Vector angfric0;
    ::NRadEngine::C3Vector angfric1;
    SPhEffBdrContact(::NRadEngine::CPhBody *, ::NRadEngine::CPhBody *, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float, const ::NRadEngine::C3Vector &, float, float);
    void Project();
    float LinearMomentum() const;
    float AngularMomentum() const;
    float Momentum() const;
};
}
static_assert(sizeof(::NRadEngine::SPhEffBdrContact) == 200, "sizeof NRadEngine::SPhEffBdrContact");
static_assert(offsetof(::NRadEngine::SPhEffBdrContact, b0) == 0, "offsetof NRadEngine::SPhEffBdrContact::b0");
static_assert(offsetof(::NRadEngine::SPhEffBdrContact, b1) == 8, "offsetof NRadEngine::SPhEffBdrContact::b1");
static_assert(offsetof(::NRadEngine::SPhEffBdrContact, local0) == 16, "offsetof NRadEngine::SPhEffBdrContact::local0");
static_assert(offsetof(::NRadEngine::SPhEffBdrContact, local1) == 28, "offsetof NRadEngine::SPhEffBdrContact::local1");
static_assert(offsetof(::NRadEngine::SPhEffBdrContact, implin0) == 40, "offsetof NRadEngine::SPhEffBdrContact::implin0");
static_assert(offsetof(::NRadEngine::SPhEffBdrContact, implin1) == 52, "offsetof NRadEngine::SPhEffBdrContact::implin1");
static_assert(offsetof(::NRadEngine::SPhEffBdrContact, impang0) == 64, "offsetof NRadEngine::SPhEffBdrContact::impang0");
static_assert(offsetof(::NRadEngine::SPhEffBdrContact, impang1) == 76, "offsetof NRadEngine::SPhEffBdrContact::impang1");
static_assert(offsetof(::NRadEngine::SPhEffBdrContact, momlin) == 88, "offsetof NRadEngine::SPhEffBdrContact::momlin");
static_assert(offsetof(::NRadEngine::SPhEffBdrContact, momang) == 92, "offsetof NRadEngine::SPhEffBdrContact::momang");
static_assert(offsetof(::NRadEngine::SPhEffBdrContact, dir) == 96, "offsetof NRadEngine::SPhEffBdrContact::dir");
static_assert(offsetof(::NRadEngine::SPhEffBdrContact, dist) == 108, "offsetof NRadEngine::SPhEffBdrContact::dist");
static_assert(offsetof(::NRadEngine::SPhEffBdrContact, offset) == 112, "offsetof NRadEngine::SPhEffBdrContact::offset");
static_assert(offsetof(::NRadEngine::SPhEffBdrContact, percent) == 124, "offsetof NRadEngine::SPhEffBdrContact::percent");
static_assert(offsetof(::NRadEngine::SPhEffBdrContact, k) == 128, "offsetof NRadEngine::SPhEffBdrContact::k");
static_assert(offsetof(::NRadEngine::SPhEffBdrContact, imps) == 132, "offsetof NRadEngine::SPhEffBdrContact::imps");
static_assert(offsetof(::NRadEngine::SPhEffBdrContact, df) == 136, "offsetof NRadEngine::SPhEffBdrContact::df");
static_assert(offsetof(::NRadEngine::SPhEffBdrContact, fricdist) == 140, "offsetof NRadEngine::SPhEffBdrContact::fricdist");
static_assert(offsetof(::NRadEngine::SPhEffBdrContact, linfric0) == 152, "offsetof NRadEngine::SPhEffBdrContact::linfric0");
static_assert(offsetof(::NRadEngine::SPhEffBdrContact, linfric1) == 164, "offsetof NRadEngine::SPhEffBdrContact::linfric1");
static_assert(offsetof(::NRadEngine::SPhEffBdrContact, angfric0) == 176, "offsetof NRadEngine::SPhEffBdrContact::angfric0");
static_assert(offsetof(::NRadEngine::SPhEffBdrContact, angfric1) == 188, "offsetof NRadEngine::SPhEffBdrContact::angfric1");
namespace NRadEngine {
struct SPhSphereContactInfo {
public:
    ::NRadEngine::C3Vector avgpoc;
    ::NRadEngine::C3Vector avgnrm;
    ::NRadEngine::C3Vector avgclv;
    float avgsum;
    unsigned int tri;
};
}
static_assert(sizeof(::NRadEngine::SPhSphereContactInfo) == 44, "sizeof NRadEngine::SPhSphereContactInfo");
static_assert(offsetof(::NRadEngine::SPhSphereContactInfo, avgpoc) == 0, "offsetof NRadEngine::SPhSphereContactInfo::avgpoc");
static_assert(offsetof(::NRadEngine::SPhSphereContactInfo, avgnrm) == 12, "offsetof NRadEngine::SPhSphereContactInfo::avgnrm");
static_assert(offsetof(::NRadEngine::SPhSphereContactInfo, avgclv) == 24, "offsetof NRadEngine::SPhSphereContactInfo::avgclv");
static_assert(offsetof(::NRadEngine::SPhSphereContactInfo, avgsum) == 36, "offsetof NRadEngine::SPhSphereContactInfo::avgsum");
static_assert(offsetof(::NRadEngine::SPhSphereContactInfo, tri) == 40, "offsetof NRadEngine::SPhSphereContactInfo::tri");
namespace NRadEngine {
class CPhSphereCollCand {
public:
    ::NRadEngine::CPhBody * owner;
    union {
    public:
        ::NRadEngine::CPhBody * body;
        ::NRadEngine::SPhFieldCand * field;
    } against;
    ::NRadEngine::CPhSphereCollCand * dependents[2];
    unsigned int depcount;
    unsigned int waitcount;
    volatile RAD_LONG dependencies;
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    ::NRadEngine::CPhPagedTable<unsigned short> tris;
    ::NRadEngine::CPhPagedTable<::NRadEngine::SPhEffUniContact> uniconts;
    ::NRadEngine::CPhPagedTable<::NRadEngine::SPhEffBdrContact> bdrconts;
    ::NRadEngine::SPhSphereContactInfo info;
    unsigned short t0;
    unsigned short tc;
protected:
    void EvaluateFieldParticleStatic(::NRadEngine::CPhBody *, ::NRadEngine::SPhFieldCand *, unsigned __int64);
    void EvaluateEffectContact(::NRadEngine::CPhZone *, ::NRadEngine::CPhBody *, ::NRadEngine::CPhBody *, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float, float);
    unsigned int EvaluateEffectSphere(::NRadEngine::CPhBody *, ::NRadEngine::CPhBody *, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float);
    unsigned int EvaluateEffectParticle(::NRadEngine::CPhBody *, ::NRadEngine::CPhBody *, unsigned __int64);
    unsigned int EvaluateEffectTree(::NRadEngine::CPhBody *, ::NRadEngine::CPhBody *, const ::NRadEngine::CSphere &, unsigned __int64, unsigned __int64);
    void EvaluateStaticTriangle(unsigned __int64, unsigned __int64);
    void EvaluateStaticTree(unsigned __int64, const ::NRadEngine::C3Vector *, const ::NRadEngine::CPlane &, unsigned __int64);
    void EvaluateField();
    void EvaluateEffect();
    void EvaluateStatic();
public:
    CPhSphereCollCand(::NRadEngine::CPhBody *, ::NRadEngine::CPhBody *, unsigned short, unsigned short);
    CPhSphereCollCand(::NRadEngine::CPhBody *, ::NRadEngine::SPhFieldCand *);
    void InitializeTriangles();
    void AddDependent(::NRadEngine::CPhSphereCollCand *);
    void Evaluate();
    void Project(unsigned int);
    unsigned int Resolves() const;
    unsigned int StaticCollision() const;
    unsigned int FieldCollision() const;
    unsigned __int64 ContactCount() const;
    const ::NRadEngine::SPhSphereContactInfo & Info() const;
    ::NRadEngine::CPhBody * Owner() const;
    ::NRadEngine::CPhBody * AgainstBody() const;
};
}
static_assert(sizeof(::NRadEngine::CPhSphereCollCand) == 240, "sizeof NRadEngine::CPhSphereCollCand");
static_assert(offsetof(::NRadEngine::CPhSphereCollCand, owner) == 0, "offsetof NRadEngine::CPhSphereCollCand::owner");
static_assert(offsetof(::NRadEngine::CPhSphereCollCand, against) == 8, "offsetof NRadEngine::CPhSphereCollCand::against");
static_assert(offsetof(::NRadEngine::CPhSphereCollCand, dependents) == 16, "offsetof NRadEngine::CPhSphereCollCand::dependents");
static_assert(offsetof(::NRadEngine::CPhSphereCollCand, depcount) == 32, "offsetof NRadEngine::CPhSphereCollCand::depcount");
static_assert(offsetof(::NRadEngine::CPhSphereCollCand, waitcount) == 36, "offsetof NRadEngine::CPhSphereCollCand::waitcount");
static_assert(offsetof(::NRadEngine::CPhSphereCollCand, dependencies) == 40, "offsetof NRadEngine::CPhSphereCollCand::dependencies");
static_assert(offsetof(::NRadEngine::CPhSphereCollCand, flags) == 44, "offsetof NRadEngine::CPhSphereCollCand::flags");
static_assert(offsetof(::NRadEngine::CPhSphereCollCand, tris) == 48, "offsetof NRadEngine::CPhSphereCollCand::tris");
static_assert(offsetof(::NRadEngine::CPhSphereCollCand, uniconts) == 96, "offsetof NRadEngine::CPhSphereCollCand::uniconts");
static_assert(offsetof(::NRadEngine::CPhSphereCollCand, bdrconts) == 144, "offsetof NRadEngine::CPhSphereCollCand::bdrconts");
static_assert(offsetof(::NRadEngine::CPhSphereCollCand, info) == 192, "offsetof NRadEngine::CPhSphereCollCand::info");
static_assert(offsetof(::NRadEngine::CPhSphereCollCand, t0) == 236, "offsetof NRadEngine::CPhSphereCollCand::t0");
static_assert(offsetof(::NRadEngine::CPhSphereCollCand, tc) == 238, "offsetof NRadEngine::CPhSphereCollCand::tc");
namespace NRadEngine {
class CPhUniqueSet {
public:
    struct SEntry {
    public:
        unsigned int value;
        unsigned int next;
    };
    ::NRadEngine::CSimpleTable<unsigned int> hash;
    ::NRadEngine::CPhPagedTable<::NRadEngine::CPhUniqueSet::SEntry> entries;
protected:
    unsigned int AddHash(unsigned int, unsigned short);
public:
    CPhUniqueSet(::NRadEngine::CPhPagedPool *);
    ~CPhUniqueSet();
    unsigned int Add(unsigned short, unsigned short);
    unsigned int Add(unsigned int);
};
}
static_assert(sizeof(::NRadEngine::CPhUniqueSet) == 80, "sizeof NRadEngine::CPhUniqueSet");
static_assert(offsetof(::NRadEngine::CPhUniqueSet, hash) == 0, "offsetof NRadEngine::CPhUniqueSet::hash");
static_assert(offsetof(::NRadEngine::CPhUniqueSet, entries) == 32, "offsetof NRadEngine::CPhUniqueSet::entries");
static_assert(sizeof(::NRadEngine::CPhUniqueSet::SEntry) == 8, "sizeof NRadEngine::CPhUniqueSet::SEntry");
static_assert(offsetof(::NRadEngine::CPhUniqueSet::SEntry, value) == 0, "offsetof NRadEngine::CPhUniqueSet::SEntry::value");
static_assert(offsetof(::NRadEngine::CPhUniqueSet::SEntry, next) == 4, "offsetof NRadEngine::CPhUniqueSet::SEntry::next");
#include "engine/libs/physics/cphpagedpool.h"
namespace NRadEngine {
template <> inline void CPhPagedTable<unsigned short>::Reset() {
    root = 0;
    lastp = 0;
    pages = 0;
    used = 0;
    tag = pool ? pool->Tag() : (unsigned __int64)-1;
}
template <> inline void CPhPagedTable<unsigned short>::Reset(CPhPagedPool *newpool) {
    pool = newpool;
    Reset();
}
}

#include "engine/libs/physics/cphforcefield.h"
namespace NRadEngine {
inline CPhBody *CPhSphereCollCand::AgainstBody() const { return FieldCollision() ? against.field->owner : against.body; }
}

namespace NRadEngine {
inline float SPhEffUniContact::LinearMomentum() const { return momlin * percent; }
inline float SPhEffBdrContact::LinearMomentum() const { return momlin * percent; }
}

inline unsigned int NRadEngine::CPhSphereCollCand::FieldCollision() const { return flags.True(4); }
inline const ::NRadEngine::SPhSphereContactInfo & NRadEngine::CPhSphereCollCand::Info() const { return info; }
inline ::NRadEngine::CPhBody * NRadEngine::CPhSphereCollCand::Owner() const { return owner; }
