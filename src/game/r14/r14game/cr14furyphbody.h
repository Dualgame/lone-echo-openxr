#pragma once

#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c33matrix.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/cgeomath.h"
#include "engine/libs/numerics/ckdop.h"
#include "engine/libs/numerics/cplane.h"
#include "engine/libs/physics/cphid.h"
#include <stddef.h>
namespace NRadEngine { namespace NRadGame { class CR14FuryPhZone; }}
namespace NRadEngine { namespace NRadGame { class CR14FuryPhBody; }}
namespace NRadEngine { class CPhTriangle; }
namespace NRadEngine { class CPhParticleX; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { namespace NRadGame { class CR14FuryPhCtCollision; }}
namespace NRadEngine { class CPhEdge; }
namespace NRadEngine { namespace NRadGame { class CR14FuryPhCtEdgeCollision; }}
namespace NRadEngine { class CPhZone; }
namespace NRadEngine { struct SPhTriTaggedDOP; }
namespace NRadEngine { struct SPhFeaTaggedDOP; }
namespace NRadEngine { class CPhBody; }
namespace NRadEngine { class CPhId; }
namespace NRadEngine { class CSparseGrid; }
namespace NRadEngine { class CPhGeo; }
namespace NRadEngine { namespace NRadGame { struct SR14FuryPhDeltaParms; }}
namespace NRadEngine { namespace NRadGame { struct SR14FuryPhEdgeDeltaParms; }}
namespace NRadEngine { class C33Matrix; }
namespace NRadEngine { namespace NRadGame {
struct SR14FuryPhDeltaParms {
public:
    ::NRadEngine::NRadGame::CR14FuryPhZone * zone;
    ::NRadEngine::NRadGame::CR14FuryPhBody * pbody;
    ::NRadEngine::NRadGame::CR14FuryPhBody * tbody;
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
    void Construct(::NRadEngine::NRadGame::CR14FuryPhZone *, const ::NRadEngine::NRadGame::CR14FuryPhCtCollision &);
    unsigned int Collision(double);
    void PrepareResolutionData();
    void Resolve();
    ::NRadEngine::C3Vector ClosingVelocity() const;
    ::NRadEngine::C3Vector InitialClosingVelocity() const;
    void RecordCollision();
    float LowestTimeBound(unsigned int) const;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms) == 464, "sizeof NRadEngine::NRadGame::SR14FuryPhDeltaParms");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, zone) == 0, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::zone");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, pbody) == 8, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::pbody");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, tbody) == 16, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::tbody");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, tri) == 24, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::tri");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, tid) == 32, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::tid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, pid) == 36, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::pid");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, dq) == 40, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::dq");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, mp) == 48, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::mp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, mt) == 52, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::mt");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, mp_) == 56, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::mp_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, mt_) == 60, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::mt_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, psoft) == 64, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::psoft");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, tsoft) == 68, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::tsoft");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, ptx) == 72, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::ptx");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, t0x) == 80, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::t0x");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, t1x) == 88, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::t1x");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, t2x) == 96, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::t2x");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, ivp) == 104, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::ivp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, ivt0) == 116, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::ivt0");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, ivt1) == 128, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::ivt1");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, ivt2) == 140, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::ivt2");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, toc) == 152, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::toc");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, poc) == 156, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::poc");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, nrm) == 168, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::nrm");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, tt0) == 180, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::tt0");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, tt1) == 192, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::tt1");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, tt2) == 204, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::tt2");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, ptv) == 216, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::ptv");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, t0v) == 228, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::t0v");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, t1v) == 240, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::t1v");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, t2v) == 252, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::t2v");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, vpv) == 264, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::vpv");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, rvel) == 276, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::rvel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, u) == 288, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::u");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, v) == 292, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::v");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, w) == 296, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::w");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, swr) == 300, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::swr");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, sws) == 304, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::sws");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, cplane) == 308, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::cplane");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, ponp) == 324, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::ponp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, piit) == 336, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::piit");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, tiit) == 372, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::tiit");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, avgpoc) == 408, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::avgpoc");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, avgnrm) == 420, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::avgnrm");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, avgclv) == 432, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::avgclv");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, avgsum) == 444, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::avgsum");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, ftoc) == 448, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::ftoc");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, fu) == 452, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::fu");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, fv) == 456, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::fv");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhDeltaParms, fw) == 460, "offsetof NRadEngine::NRadGame::SR14FuryPhDeltaParms::fw");
namespace NRadEngine { namespace NRadGame {
struct SR14FuryPhEdgeDeltaParms {
public:
    ::NRadEngine::NRadGame::CR14FuryPhZone * zone;
    ::NRadEngine::NRadGame::CR14FuryPhBody * ebody;
    ::NRadEngine::CPhEdge * eedge;
    ::NRadEngine::CPhTriangle * etri0;
    ::NRadEngine::CPhTriangle * etri1;
    ::NRadEngine::NRadGame::CR14FuryPhBody * fbody;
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
    void Construct(::NRadEngine::NRadGame::CR14FuryPhZone *, const ::NRadEngine::NRadGame::CR14FuryPhCtEdgeCollision &);
    unsigned int Collision(double);
    void PrepareResolutionData();
    void Resolve();
    void ComputeSeparationNormal();
    ::NRadEngine::C3Vector ClosingVelocity() const;
    ::NRadEngine::C3Vector InitialClosingVelocity() const;
    void RecordCollision();
    float LowestTimeBound(unsigned int) const;
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms) == 496, "sizeof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, zone) == 0, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::zone");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, ebody) == 8, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::ebody");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, eedge) == 16, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::eedge");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, etri0) == 24, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::etri0");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, etri1) == 32, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::etri1");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, fbody) == 40, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::fbody");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, fedge) == 48, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::fedge");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, ftri0) == 56, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::ftri0");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, ftri1) == 64, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::ftri1");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, me) == 72, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::me");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, mf) == 76, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::mf");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, me_) == 80, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::me_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, mf_) == 84, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::mf_");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, ep0x) == 88, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::ep0x");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, ep1x) == 96, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::ep1x");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, fp0x) == 104, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::fp0x");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, fp1x) == 112, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::fp1x");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, ive0) == 124, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::ive0");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, ive1) == 136, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::ive1");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, ivf0) == 148, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::ivf0");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, ivf1) == 160, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::ivf1");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, toc) == 172, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::toc");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, poc) == 176, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::poc");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, nrm) == 188, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::nrm");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, ee0) == 200, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::ee0");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, ee1) == 212, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::ee1");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, ff0) == 224, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::ff0");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, ff1) == 236, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::ff1");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, e0v) == 248, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::e0v");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, e1v) == 260, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::e1v");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, f0v) == 272, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::f0v");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, f1v) == 284, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::f1v");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, evpv) == 296, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::evpv");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, fvpv) == 308, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::fvpv");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, rvel) == 320, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::rvel");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, ew) == 332, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::ew");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, fw) == 336, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::fw");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, swr) == 340, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::swr");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, sws) == 344, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::sws");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, ep) == 348, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::ep");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, fp) == 360, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::fp");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, eiit) == 372, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::eiit");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, fiit) == 408, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::fiit");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, avgpoc) == 444, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::avgpoc");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, avgnrm) == 456, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::avgnrm");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, avgclv) == 468, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::avgclv");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, avgsum) == 480, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::avgsum");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, ftoc) == 484, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::ftoc");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, few) == 488, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::few");
static_assert(offsetof(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms, ffw) == 492, "offsetof NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms::ffw");
namespace NRadEngine { namespace NRadGame {
class CR14FuryPhBody {
public:
    ::NRadEngine::NRadGame::CR14FuryPhZone * zone;
    ::NRadEngine::CPhZone * originalzone;
    ::NRadEngine::CPhId id;
    ::NRadEngine::CPhId originalzoneid;
    ::NRadEngine::CTable<::NRadEngine::C3Vector> particleqs;
    ::NRadEngine::CTable<::NRadEngine::C3Vector> particleps;
    ::NRadEngine::CTable<::NRadEngine::SPhTriTaggedDOP> ttridops;
    ::NRadEngine::CTable<::NRadEngine::SPhFeaTaggedDOP> tpardops;
    ::NRadEngine::CTable<::NRadEngine::SPhFeaTaggedDOP> tedgdops;
    ::NRadEngine::CTable<RAD_LONG> trilocks;
    ::NRadEngine::CTable<RAD_LONG> ttridoplocks;
    ::NRadEngine::C3Vector comq;
    ::NRadEngine::C3Vector comp;
    ::NRadEngine::CKDop<3> dop;
    ::NRadEngine::CKDop<3> qdop;
    ::NRadEngine::CKDop<3> pdop;
    unsigned short rbounds;
    ::NRadEngine::SPad<6> pad2_;
    ::NRadEngine::CTable<::NRadEngine::C3Vector> pvelvects;
    ::NRadEngine::CTable<::NRadEngine::CPhParticleX> pclextras;
    ::NRadEngine::CPhParticleX * ptx;
    ::NRadEngine::CPhParticleX * t0x;
    ::NRadEngine::CPhParticleX * t1x;
    ::NRadEngine::CPhParticleX * t2x;
    ::NRadEngine::C3Vector ivp;
    ::NRadEngine::C3Vector ivt0;
    ::NRadEngine::C3Vector ivt1;
    ::NRadEngine::C3Vector ivt2;
    unsigned int rtag_;
    unsigned int stag_;
    unsigned int rctag_;
    unsigned int rcrfi_;
    float rcrft_;
    ::NRadEngine::SPad<4> pad2;
    CR14FuryPhBody();
    void Initialize(::NRadEngine::NRadGame::CR14FuryPhZone *, ::NRadEngine::CPhBody *);
    ::NRadEngine::CPhId Id();
    unsigned int Active();
    ::NRadEngine::CGeoMath::SVectors QRange() const;
    ::NRadEngine::CGeoMath::SVectors PRange() const;
    ::NRadEngine::CGeoMath::SLerpVectors LerpRange(float) const;
    ::NRadEngine::CKDop<3> Hull() const;
    ::NRadEngine::CKDop<3> Hull_() const;
    float PolarizationK() const;
    void MaintainSweptHull();
    void VoxelizeSweptHull();
    void VoxelizeBoundsInto(::NRadEngine::CSparseGrid &, const ::NRadEngine::CKDop<3> &, unsigned int);
    unsigned int HasTriDOP(unsigned __int64, unsigned int) const;
    unsigned int HasParDOP(unsigned __int64, unsigned int) const;
    unsigned int HasEdgDOP(unsigned __int64, unsigned int) const;
    void ComputeTriDOP(unsigned __int64, unsigned int);
    void ComputeParDOP(unsigned __int64, unsigned int);
    void ComputeEdgDOP(unsigned __int64, unsigned int);
    unsigned __int64 NumSurfaceTriangles() const;
    const ::NRadEngine::CPhGeo & Geo() const;
    static float EvaluateCollision(::NRadEngine::NRadGame::SR14FuryPhDeltaParms &);
    static float EvaluateCollision(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms &);
    static unsigned int CollidedDynamic(::NRadEngine::NRadGame::SR14FuryPhDeltaParms &);
    static unsigned int Collided(::NRadEngine::NRadGame::SR14FuryPhDeltaParms &);
    static unsigned int Collided(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms &);
    static void ProjectCollision(::NRadEngine::NRadGame::SR14FuryPhDeltaParms &, ::NRadEngine::NRadGame::CR14FuryPhCtCollision &);
    static void ProjectCollision(::NRadEngine::NRadGame::SR14FuryPhEdgeDeltaParms &, ::NRadEngine::NRadGame::CR14FuryPhCtEdgeCollision &);
    float StepImpulseRotWeight(float, const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float, ::NRadEngine::C33Matrix &);
    void ApplyStepImpulse(const ::NRadEngine::C3Vector &, const ::NRadEngine::C3Vector &, float, float, unsigned int, const ::NRadEngine::C33Matrix &, const ::NRadEngine::C3Vector &);
    template <class T0> int Inspect(T0 &);
};
}}
static_assert(sizeof(::NRadEngine::NRadGame::CR14FuryPhBody) == 880, "sizeof NRadEngine::NRadGame::CR14FuryPhBody");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, zone) == 0, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::zone");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, originalzone) == 8, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::originalzone");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, id) == 16, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::id");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, originalzoneid) == 20, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::originalzoneid");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, particleqs) == 24, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::particleqs");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, particleps) == 80, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::particleps");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, ttridops) == 136, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::ttridops");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, tpardops) == 192, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::tpardops");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, tedgdops) == 248, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::tedgdops");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, trilocks) == 304, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::trilocks");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, ttridoplocks) == 360, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::ttridoplocks");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, comq) == 416, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::comq");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, comp) == 428, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::comp");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, dop) == 440, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::dop");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, qdop) == 512, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::qdop");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, pdop) == 584, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::pdop");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, rbounds) == 656, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::rbounds");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, pad2_) == 658, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::pad2_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, pvelvects) == 664, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::pvelvects");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, pclextras) == 720, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::pclextras");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, ptx) == 776, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::ptx");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, t0x) == 784, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::t0x");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, t1x) == 792, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::t1x");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, t2x) == 800, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::t2x");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, ivp) == 808, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::ivp");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, ivt0) == 820, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::ivt0");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, ivt1) == 832, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::ivt1");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, ivt2) == 844, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::ivt2");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, rtag_) == 856, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::rtag_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, stag_) == 860, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::stag_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, rctag_) == 864, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::rctag_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, rcrfi_) == 868, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::rcrfi_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, rcrft_) == 872, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::rcrft_");
static_assert(offsetof(::NRadEngine::NRadGame::CR14FuryPhBody, pad2) == 876, "offsetof NRadEngine::NRadGame::CR14FuryPhBody::pad2");
#include "engine/libs/physics/cphgeo.h"
namespace NRadEngine { namespace NRadGame {
inline unsigned __int64 CR14FuryPhBody::NumSurfaceTriangles() const { return Geo().HasFull() ? Geo().Full().btrisn : 0; }
}}

namespace NRadEngine { namespace NRadGame {
inline C3Vector SR14FuryPhDeltaParms::InitialClosingVelocity() const { return ivp - (ivt0 * u + ivt1 * v + ivt2 * w); }
inline C3Vector SR14FuryPhEdgeDeltaParms::InitialClosingVelocity() const { return ive0 * (1.0f - ew) + ive1 * ew - (ivf0 * (1.0f - fw) + ivf1 * fw); }
}}

#include "engine/libs/numerics/cgeomath.h"
namespace NRadEngine { namespace NRadGame {
inline C3Vector SR14FuryPhDeltaParms::ClosingVelocity() const { return ptv - (t0v * u + t1v * v + t2v * w); }
inline C3Vector SR14FuryPhEdgeDeltaParms::ClosingVelocity() const { return e0v * (1.0f - ew) + e1v * ew - (f0v * (1.0f - fw) + f1v * fw); }
inline CGeoMath::SVectors CR14FuryPhBody::QRange() const {
    const unsigned __int64 used = particleqs.Used();
    return used > 0 ? CGeoMath::SVectors(&particleqs[0].x, sizeof(C3Vector), used) : CGeoMath::SVectors(0, 0, 0);
}
inline CGeoMath::SVectors CR14FuryPhBody::PRange() const {
    const unsigned __int64 used = particleps.Used();
    return used > 0 ? CGeoMath::SVectors(&particleps[0].x, sizeof(C3Vector), used) : CGeoMath::SVectors(0, 0, 0);
}
}}

#include "engine/libs/physics/cphbody.h"
namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14FuryPhBody::HasTriDOP(unsigned __int64 idx, unsigned int tag) const { const SPhTriTaggedDOP &dop = ttridops[idx]; return dop.tag == tag; }
}}

namespace NRadEngine { namespace NRadGame {
inline unsigned int CR14FuryPhBody::HasParDOP(unsigned __int64 i, unsigned int tag) const { const SPhFeaTaggedDOP &dop = tpardops[i]; return dop.tag == tag; }
inline unsigned int CR14FuryPhBody::HasEdgDOP(unsigned __int64 i, unsigned int tag) const { const SPhFeaTaggedDOP &dop = tedgdops[i]; return dop.tag == tag; }
} }

namespace NRadEngine { namespace NRadGame {
inline void SR14FuryPhDeltaParms::RecordCollision() {
    if (toc < ftoc) {
        fu = u;
        fv = v;
        fw = w;
        ftoc = toc;
    }
}
inline void SR14FuryPhEdgeDeltaParms::RecordCollision() {
    if (toc < ftoc) {
        few = ew;
        ffw = fw;
        ftoc = toc;
    }
}
}}

#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/physics/cphbody.h"
#include "engine/libs/physics/cphparticle.h"
inline NRadEngine::NRadGame::CR14FuryPhBody::CR14FuryPhBody() : comq(0.0f), comp(0.0f), ivp(0.0f), ivt0(0.0f), ivt1(0.0f), ivt2(0.0f) {}

inline unsigned int NRadEngine::NRadGame::CR14FuryPhBody::Active() { return 1; }
