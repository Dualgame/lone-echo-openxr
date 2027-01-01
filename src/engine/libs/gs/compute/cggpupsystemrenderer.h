#pragma once
#ifndef RAD_ASSERT
#define RAD_ASSERT(cond) do { } while (0)
#endif

#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/cflags.h"
#include "engine/libs/containers/cfreelist.h"
#include "engine/libs/containers/csimpletable.h"
#include "engine/libs/containers/ctable.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/gs/cgbuffer.h"
#include "engine/libs/gs/cgdyninstancerenderer.h"
#include "engine/libs/gs/cgengineuniforms.h"
#include "engine/libs/gs/cgpermutationtable.h"
#include "engine/libs/gs/cgrawindexbuffer.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "engine/libs/gs/cgstagingtexture.h"
#include "engine/libs/gs/cgstandaloneshader.h"
#include "engine/libs/gs/data/sggpupsysdata.h"
#include "engine/libs/gs/gstypes_win7.h"
#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/numerics/cbox.h"
#include "engine/libs/numerics/halfvectors.h"
#include "engine/libs/threading/cspinlockptr.h"
#include <stddef.h>
namespace NRadEngine { struct SGGPUPSysForce; }
namespace NRadEngine { struct SGGPUPSystemConstants; }
namespace NRadEngine { class CGGPUPSystem; }
namespace NRadEngine { struct SGBufferInput; }
namespace NRadEngine { class CGLightInstance; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine { template <class T0> class CGStandaloneShader; }
namespace NRadEngine { struct SGComputeShader; }
namespace NRadEngine { class CSymbol64; }
namespace NRadEngine { class CArchive; }
namespace NRadEngine { struct SGVertexShader; }
namespace NRadEngine { class CMemBlock; }
namespace NRadEngine { struct SGHullShader; }
namespace NRadEngine { struct SGDomainShader; }
namespace NRadEngine { struct SGPixelShader; }
namespace NRadEngine { struct SGThreadContext; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { class CQuantizer; }
namespace NRadEngine { class C2Vector; }
namespace NRadEngine { struct SRenderContext; }
namespace NRadEngine { enum EUpdateFrequency : int; }
namespace NRadEngine {
struct SGGPUPSysForcePacked {
public:
    ::NRadEngine::C3Vector pos;
    ::NRadEngine::C3HVector direction;
    unsigned short radius;
    unsigned short killradius;
    unsigned short magnitude;
    unsigned short forcetype;
    unsigned short mask;
    SGGPUPSysForcePacked() : pos(0.0f), radius(0), killradius(0), magnitude(0), forcetype(0), mask(0) {}
    SGGPUPSysForcePacked(const SGGPUPSysForce &force)
    {
        C3Vector endpos = force.endpos;
        if (CMath::FuzzyCmpEQ((force.pos - endpos).SquaredMag(), 0.0f, 9.99999905e-09f))
            endpos.y += 9.99999975e-05f;
        pos = force.pos;
        direction = C3HVector(endpos - force.pos);
        radius = CHalf(force.radius).Raw();
        killradius = CHalf(force.killradius).Raw();
        magnitude = CHalf(force.magnitude).Raw();
        forcetype = (unsigned short)force.forcetype;
        mask = (unsigned short)(1 << force.filterid);
    }
};
}
static_assert(sizeof(::NRadEngine::SGGPUPSysForcePacked) == 28, "sizeof NRadEngine::SGGPUPSysForcePacked");
static_assert(offsetof(::NRadEngine::SGGPUPSysForcePacked, pos) == 0, "offsetof NRadEngine::SGGPUPSysForcePacked::pos");
static_assert(offsetof(::NRadEngine::SGGPUPSysForcePacked, direction) == 12, "offsetof NRadEngine::SGGPUPSysForcePacked::direction");
static_assert(offsetof(::NRadEngine::SGGPUPSysForcePacked, radius) == 18, "offsetof NRadEngine::SGGPUPSysForcePacked::radius");
static_assert(offsetof(::NRadEngine::SGGPUPSysForcePacked, killradius) == 20, "offsetof NRadEngine::SGGPUPSysForcePacked::killradius");
static_assert(offsetof(::NRadEngine::SGGPUPSysForcePacked, magnitude) == 22, "offsetof NRadEngine::SGGPUPSysForcePacked::magnitude");
static_assert(offsetof(::NRadEngine::SGGPUPSysForcePacked, forcetype) == 24, "offsetof NRadEngine::SGGPUPSysForcePacked::forcetype");
static_assert(offsetof(::NRadEngine::SGGPUPSysForcePacked, mask) == 26, "offsetof NRadEngine::SGGPUPSysForcePacked::mask");
namespace NRadEngine {
struct SGGPUPSystemConstants {
public:
    ::NRadEngine::CFlagsT<unsigned int,1> flags;
    float speed;
    unsigned int blocklistidx;
    unsigned int emitcount;
    unsigned int maxusedblocks_maxemitters;
    unsigned int viewportmask;
    ::NRadEngine::SGGPUPSys3InterpParam color;
    ::NRadEngine::SGGPUPSysInterpParam alpha;
    ::NRadEngine::SGGPUPSys3InterpParam force;
    ::NRadEngine::SGGPUPSysInterpParam drag;
    ::NRadEngine::SGGPUPSysInterpParam noisespeed;
    ::NRadEngine::SGGPUPSysInterpParam noiseamt;
    ::NRadEngine::C3Vector noisefrequency;
    ::NRadEngine::C3Vector noiseamplitude;
    ::NRadEngine::C3Vector noiseoffset;
    ::NRadEngine::C3Vector noiseoffsetvar;
    float deathchance;
    float depththreshold;
    ::NRadEngine::SGGPUPSysForcePacked locforces[5];
    unsigned short gforcemagscale;
    unsigned short gforcemask;
    unsigned int randseed;
    unsigned int emittershape;
    ::NRadEngine::C4Vector emittertexmul;
    ::NRadEngine::C4Vector emittertexadd;
    ::NRadEngine::C3Vector pos;
    ::NRadEngine::C3Vector lastpos;
    ::NRadEngine::C3Vector basisx;
    ::NRadEngine::C3Vector lastbasisx;
    ::NRadEngine::C3Vector basisz;
    ::NRadEngine::C3Vector lastbasisz;
    ::NRadEngine::C3Vector emittervel;
    ::NRadEngine::C3Vector initveldir;
    float initspeed;
    float initspeedvar;
    float velocityinherit;
    float velocityinheritvar;
    float minangle;
    float maxangle;
    ::NRadEngine::C3Vector emitouterrad;
    ::NRadEngine::C3Vector emitinnerrad;
    ::NRadEngine::C3Vector emitoffs;
    ::NRadEngine::C3Vector lastemitoffs;
    float emissionuniformity;
    float particlelife;
    float particlelifevariance;
    float bounciness;
    float bouncinessvariance;
    float maxworldspacesz;
    float velocitystretchscale;
    float filterconst;
    ::NRadEngine::C4Vector colortint;
    ::NRadEngine::C4Vector initcolor;
    unsigned int lightgroup;
    float minpixelsize;
    ::NRadEngine::C3Vector irradsampleoffs;
    ::NRadEngine::C3Vector rotaxis;
    float rotaxisvar;
    ::NRadEngine::C2Vector angleminmax;
    float spin;
    float spinvar;
    ::NRadEngine::SGGPUPSysInterpParam scale;
    ::NRadEngine::C3Vector systemscale;
    ::NRadEngine::C3Vector pivotpoint;
    ::NRadEngine::SGGPUPSysInterpParam spindamp;
    unsigned int billboardmode_rotationaxis;
    float distfadeslope;
    float distfadeoffs;
    float distfadeamt;
    float nearfadeslope;
    float nearfadeoffs;
    float nearfadeamt;
    float edgefadeslope;
    float edgefadeoffs;
    ::NRadEngine::SGGPUPSys2InterpParam spritesize;
    float bspritevelstretch;
    ::NRadEngine::C2Vector texboundscale;
    ::NRadEngine::C2Vector texboundoffs;
    ::NRadEngine::SGGPUPSys2InterpParam spriteuvscale;
    ::NRadEngine::SGGPUPSys2InterpParam spriteuvoffs;
    ::NRadEngine::SGGPUPSysInterpParam spriteuvrot;
    ::NRadEngine::SGGPUPSys2InterpParam flowmapscale;
    ::NRadEngine::SGGPUPSys2InterpParam flowmapoffs;
    ::NRadEngine::SGGPUPSysInterpParam flowmaprot;
    ::NRadEngine::SGGPUPSysInterpParam flowmapintensity;
    unsigned int flipbookrows_cols;
    unsigned int numflipbooks_numshapeverts;
    unsigned int firstfbpagemax_min;
    float flipbookspeed;
    float flipbookspeedvar;
    float softscale;
    float normcurvature;
    ::NRadEngine::SGGPUPSysInterpParam normintensity;
    float roughness;
    float glossiness;
    ::NRadEngine::SGGPUPSysInterpParam specintensity;
    ::NRadEngine::SGGPUPSysInterpParam emissiveintensity;
    float targettessres;
    float maxtessf;
    ::NRadEngine::C4Vector diffusemapmul;
    ::NRadEngine::C4Vector diffusemapadd;
    ::NRadEngine::C4Vector normalmapmul;
    ::NRadEngine::C4Vector normalmapadd;
    ::NRadEngine::C4Vector specularmapmul;
    ::NRadEngine::C4Vector specularmapadd;
    ::NRadEngine::C4Vector emissivemapmul;
    ::NRadEngine::C4Vector emissivemapadd;
    ::NRadEngine::C4Vector flowmapmul;
    ::NRadEngine::C4Vector flowmapadd;
    SGGPUPSystemConstants() : flags(0), speed(1.0f), blocklistidx(0xffffffff), emitcount(0), maxusedblocks_maxemitters(0), noisefrequency(0.0f), noiseamplitude(0.0f), noiseoffset(0.0f), noiseoffsetvar(0.0f), deathchance(0.0f), depththreshold(0.0f), randseed(0), emittershape(0), emittertexmul(0.0f), emittertexadd(0.0f), pos(0.0f), lastpos(0.0f), basisx(0.0f), lastbasisx(0.0f), basisz(0.0f), lastbasisz(0.0f), emittervel(0.0f), initveldir(0.0f), initspeed(0.0f), initspeedvar(0.0f), velocityinherit(0.0f), velocityinheritvar(0.0f), minangle(0.0f), maxangle(0.0f), emitouterrad(0.0f), emitinnerrad(0.0f), emitoffs(0.0f), lastemitoffs(0.0f), emissionuniformity(0.0f), particlelife(0.0f), particlelifevariance(0.0f), bounciness(0.0f), bouncinessvariance(0.0f), maxworldspacesz(0.0f), velocitystretchscale(0.0f), filterconst(0.0f), colortint(0.0f), initcolor(0.0f), lightgroup(1), minpixelsize(0.0f), irradsampleoffs(0.0f), rotaxis(0.0f), rotaxisvar(0.0f), angleminmax(0.0f), spin(0.0f), spinvar(0.0f), systemscale(0.0f), pivotpoint(0.0f), billboardmode_rotationaxis(0), distfadeslope(0.0f), distfadeoffs(0.0f), nearfadeslope(0.0f), nearfadeoffs(0.0f), bspritevelstretch(0.0f), texboundscale(0.0f), texboundoffs(0.0f), flipbookrows_cols(0), numflipbooks_numshapeverts(0), firstfbpagemax_min(0), flipbookspeed(0.0f), flipbookspeedvar(0.0f), softscale(0.0f), normcurvature(0.0f), roughness(0.0f), glossiness(0.0f), targettessres(0.0f), maxtessf(0.0f), diffusemapmul(0.0f), diffusemapadd(0.0f), normalmapmul(0.0f), normalmapadd(0.0f), specularmapmul(0.0f), specularmapadd(0.0f), emissivemapmul(0.0f), emissivemapadd(0.0f), flowmapmul(0.0f), flowmapadd(0.0f) {}
};
}
static_assert(sizeof(::NRadEngine::SGGPUPSystemConstants) == 1168, "sizeof NRadEngine::SGGPUPSystemConstants");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, flags) == 0, "offsetof NRadEngine::SGGPUPSystemConstants::flags");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, speed) == 4, "offsetof NRadEngine::SGGPUPSystemConstants::speed");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, blocklistidx) == 8, "offsetof NRadEngine::SGGPUPSystemConstants::blocklistidx");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, emitcount) == 12, "offsetof NRadEngine::SGGPUPSystemConstants::emitcount");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, maxusedblocks_maxemitters) == 16, "offsetof NRadEngine::SGGPUPSystemConstants::maxusedblocks_maxemitters");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, viewportmask) == 20, "offsetof NRadEngine::SGGPUPSystemConstants::viewportmask");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, color) == 24, "offsetof NRadEngine::SGGPUPSystemConstants::color");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, alpha) == 60, "offsetof NRadEngine::SGGPUPSystemConstants::alpha");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, force) == 72, "offsetof NRadEngine::SGGPUPSystemConstants::force");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, drag) == 108, "offsetof NRadEngine::SGGPUPSystemConstants::drag");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, noisespeed) == 120, "offsetof NRadEngine::SGGPUPSystemConstants::noisespeed");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, noiseamt) == 132, "offsetof NRadEngine::SGGPUPSystemConstants::noiseamt");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, noisefrequency) == 144, "offsetof NRadEngine::SGGPUPSystemConstants::noisefrequency");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, noiseamplitude) == 156, "offsetof NRadEngine::SGGPUPSystemConstants::noiseamplitude");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, noiseoffset) == 168, "offsetof NRadEngine::SGGPUPSystemConstants::noiseoffset");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, noiseoffsetvar) == 180, "offsetof NRadEngine::SGGPUPSystemConstants::noiseoffsetvar");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, deathchance) == 192, "offsetof NRadEngine::SGGPUPSystemConstants::deathchance");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, depththreshold) == 196, "offsetof NRadEngine::SGGPUPSystemConstants::depththreshold");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, locforces) == 200, "offsetof NRadEngine::SGGPUPSystemConstants::locforces");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, gforcemagscale) == 340, "offsetof NRadEngine::SGGPUPSystemConstants::gforcemagscale");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, gforcemask) == 342, "offsetof NRadEngine::SGGPUPSystemConstants::gforcemask");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, randseed) == 344, "offsetof NRadEngine::SGGPUPSystemConstants::randseed");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, emittershape) == 348, "offsetof NRadEngine::SGGPUPSystemConstants::emittershape");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, emittertexmul) == 352, "offsetof NRadEngine::SGGPUPSystemConstants::emittertexmul");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, emittertexadd) == 368, "offsetof NRadEngine::SGGPUPSystemConstants::emittertexadd");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, pos) == 384, "offsetof NRadEngine::SGGPUPSystemConstants::pos");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, lastpos) == 396, "offsetof NRadEngine::SGGPUPSystemConstants::lastpos");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, basisx) == 408, "offsetof NRadEngine::SGGPUPSystemConstants::basisx");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, lastbasisx) == 420, "offsetof NRadEngine::SGGPUPSystemConstants::lastbasisx");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, basisz) == 432, "offsetof NRadEngine::SGGPUPSystemConstants::basisz");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, lastbasisz) == 444, "offsetof NRadEngine::SGGPUPSystemConstants::lastbasisz");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, emittervel) == 456, "offsetof NRadEngine::SGGPUPSystemConstants::emittervel");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, initveldir) == 468, "offsetof NRadEngine::SGGPUPSystemConstants::initveldir");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, initspeed) == 480, "offsetof NRadEngine::SGGPUPSystemConstants::initspeed");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, initspeedvar) == 484, "offsetof NRadEngine::SGGPUPSystemConstants::initspeedvar");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, velocityinherit) == 488, "offsetof NRadEngine::SGGPUPSystemConstants::velocityinherit");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, velocityinheritvar) == 492, "offsetof NRadEngine::SGGPUPSystemConstants::velocityinheritvar");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, minangle) == 496, "offsetof NRadEngine::SGGPUPSystemConstants::minangle");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, maxangle) == 500, "offsetof NRadEngine::SGGPUPSystemConstants::maxangle");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, emitouterrad) == 504, "offsetof NRadEngine::SGGPUPSystemConstants::emitouterrad");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, emitinnerrad) == 516, "offsetof NRadEngine::SGGPUPSystemConstants::emitinnerrad");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, emitoffs) == 528, "offsetof NRadEngine::SGGPUPSystemConstants::emitoffs");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, lastemitoffs) == 540, "offsetof NRadEngine::SGGPUPSystemConstants::lastemitoffs");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, emissionuniformity) == 552, "offsetof NRadEngine::SGGPUPSystemConstants::emissionuniformity");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, particlelife) == 556, "offsetof NRadEngine::SGGPUPSystemConstants::particlelife");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, particlelifevariance) == 560, "offsetof NRadEngine::SGGPUPSystemConstants::particlelifevariance");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, bounciness) == 564, "offsetof NRadEngine::SGGPUPSystemConstants::bounciness");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, bouncinessvariance) == 568, "offsetof NRadEngine::SGGPUPSystemConstants::bouncinessvariance");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, maxworldspacesz) == 572, "offsetof NRadEngine::SGGPUPSystemConstants::maxworldspacesz");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, velocitystretchscale) == 576, "offsetof NRadEngine::SGGPUPSystemConstants::velocitystretchscale");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, filterconst) == 580, "offsetof NRadEngine::SGGPUPSystemConstants::filterconst");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, colortint) == 584, "offsetof NRadEngine::SGGPUPSystemConstants::colortint");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, initcolor) == 600, "offsetof NRadEngine::SGGPUPSystemConstants::initcolor");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, lightgroup) == 616, "offsetof NRadEngine::SGGPUPSystemConstants::lightgroup");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, minpixelsize) == 620, "offsetof NRadEngine::SGGPUPSystemConstants::minpixelsize");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, irradsampleoffs) == 624, "offsetof NRadEngine::SGGPUPSystemConstants::irradsampleoffs");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, rotaxis) == 636, "offsetof NRadEngine::SGGPUPSystemConstants::rotaxis");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, rotaxisvar) == 648, "offsetof NRadEngine::SGGPUPSystemConstants::rotaxisvar");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, angleminmax) == 652, "offsetof NRadEngine::SGGPUPSystemConstants::angleminmax");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, spin) == 660, "offsetof NRadEngine::SGGPUPSystemConstants::spin");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, spinvar) == 664, "offsetof NRadEngine::SGGPUPSystemConstants::spinvar");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, scale) == 668, "offsetof NRadEngine::SGGPUPSystemConstants::scale");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, systemscale) == 680, "offsetof NRadEngine::SGGPUPSystemConstants::systemscale");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, pivotpoint) == 692, "offsetof NRadEngine::SGGPUPSystemConstants::pivotpoint");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, spindamp) == 704, "offsetof NRadEngine::SGGPUPSystemConstants::spindamp");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, billboardmode_rotationaxis) == 716, "offsetof NRadEngine::SGGPUPSystemConstants::billboardmode_rotationaxis");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, distfadeslope) == 720, "offsetof NRadEngine::SGGPUPSystemConstants::distfadeslope");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, distfadeoffs) == 724, "offsetof NRadEngine::SGGPUPSystemConstants::distfadeoffs");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, distfadeamt) == 728, "offsetof NRadEngine::SGGPUPSystemConstants::distfadeamt");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, nearfadeslope) == 732, "offsetof NRadEngine::SGGPUPSystemConstants::nearfadeslope");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, nearfadeoffs) == 736, "offsetof NRadEngine::SGGPUPSystemConstants::nearfadeoffs");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, nearfadeamt) == 740, "offsetof NRadEngine::SGGPUPSystemConstants::nearfadeamt");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, edgefadeslope) == 744, "offsetof NRadEngine::SGGPUPSystemConstants::edgefadeslope");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, edgefadeoffs) == 748, "offsetof NRadEngine::SGGPUPSystemConstants::edgefadeoffs");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, spritesize) == 752, "offsetof NRadEngine::SGGPUPSystemConstants::spritesize");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, bspritevelstretch) == 776, "offsetof NRadEngine::SGGPUPSystemConstants::bspritevelstretch");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, texboundscale) == 780, "offsetof NRadEngine::SGGPUPSystemConstants::texboundscale");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, texboundoffs) == 788, "offsetof NRadEngine::SGGPUPSystemConstants::texboundoffs");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, spriteuvscale) == 796, "offsetof NRadEngine::SGGPUPSystemConstants::spriteuvscale");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, spriteuvoffs) == 820, "offsetof NRadEngine::SGGPUPSystemConstants::spriteuvoffs");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, spriteuvrot) == 844, "offsetof NRadEngine::SGGPUPSystemConstants::spriteuvrot");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, flowmapscale) == 856, "offsetof NRadEngine::SGGPUPSystemConstants::flowmapscale");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, flowmapoffs) == 880, "offsetof NRadEngine::SGGPUPSystemConstants::flowmapoffs");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, flowmaprot) == 904, "offsetof NRadEngine::SGGPUPSystemConstants::flowmaprot");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, flowmapintensity) == 916, "offsetof NRadEngine::SGGPUPSystemConstants::flowmapintensity");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, flipbookrows_cols) == 928, "offsetof NRadEngine::SGGPUPSystemConstants::flipbookrows_cols");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, numflipbooks_numshapeverts) == 932, "offsetof NRadEngine::SGGPUPSystemConstants::numflipbooks_numshapeverts");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, firstfbpagemax_min) == 936, "offsetof NRadEngine::SGGPUPSystemConstants::firstfbpagemax_min");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, flipbookspeed) == 940, "offsetof NRadEngine::SGGPUPSystemConstants::flipbookspeed");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, flipbookspeedvar) == 944, "offsetof NRadEngine::SGGPUPSystemConstants::flipbookspeedvar");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, softscale) == 948, "offsetof NRadEngine::SGGPUPSystemConstants::softscale");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, normcurvature) == 952, "offsetof NRadEngine::SGGPUPSystemConstants::normcurvature");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, normintensity) == 956, "offsetof NRadEngine::SGGPUPSystemConstants::normintensity");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, roughness) == 968, "offsetof NRadEngine::SGGPUPSystemConstants::roughness");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, glossiness) == 972, "offsetof NRadEngine::SGGPUPSystemConstants::glossiness");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, specintensity) == 976, "offsetof NRadEngine::SGGPUPSystemConstants::specintensity");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, emissiveintensity) == 988, "offsetof NRadEngine::SGGPUPSystemConstants::emissiveintensity");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, targettessres) == 1000, "offsetof NRadEngine::SGGPUPSystemConstants::targettessres");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, maxtessf) == 1004, "offsetof NRadEngine::SGGPUPSystemConstants::maxtessf");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, diffusemapmul) == 1008, "offsetof NRadEngine::SGGPUPSystemConstants::diffusemapmul");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, diffusemapadd) == 1024, "offsetof NRadEngine::SGGPUPSystemConstants::diffusemapadd");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, normalmapmul) == 1040, "offsetof NRadEngine::SGGPUPSystemConstants::normalmapmul");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, normalmapadd) == 1056, "offsetof NRadEngine::SGGPUPSystemConstants::normalmapadd");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, specularmapmul) == 1072, "offsetof NRadEngine::SGGPUPSystemConstants::specularmapmul");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, specularmapadd) == 1088, "offsetof NRadEngine::SGGPUPSystemConstants::specularmapadd");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, emissivemapmul) == 1104, "offsetof NRadEngine::SGGPUPSystemConstants::emissivemapmul");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, emissivemapadd) == 1120, "offsetof NRadEngine::SGGPUPSystemConstants::emissivemapadd");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, flowmapmul) == 1136, "offsetof NRadEngine::SGGPUPSystemConstants::flowmapmul");
static_assert(offsetof(::NRadEngine::SGGPUPSystemConstants, flowmapadd) == 1152, "offsetof NRadEngine::SGGPUPSystemConstants::flowmapadd");
namespace NRadEngine {
class CGGPUParticleConstantState {
public:
    struct SState {
    public:
        ::NRadEngine::CSymbol64 effectname;
        ::NRadEngine::CSymbol64 systemname;
        unsigned __int64 guid = 0xffffffffffffffff;
        float timer = 0.0f;
        ::NRadEngine::CFlagsT<unsigned int,1> flags;
    };
    ::NRadEngine::CGBuffer sbconstants;
    ::NRadEngine::CSimpleTable<::NRadEngine::SGGPUPSystemConstants> psysconstants;
    ::NRadEngine::CSimpleTable<::NRadEngine::CGGPUParticleConstantState::SState> psysconstantstate;
    ::NRadEngine::CFreeListT<unsigned int> freeconstants;
    ::NRadEngine::CFreeListT<unsigned int> freeblocklists;
    unsigned int maxsystems = 0;
    unsigned int nextguid = 0;
    unsigned int logdelay = 0;
    unsigned int newcount = 0;
    ~CGGPUParticleConstantState();
    void Initialize(unsigned int, unsigned int);
    void Shutdown();
    unsigned __int64 AddOrUpdateSystem(::NRadEngine::CGGPUPSystem &, unsigned int);
    unsigned int ConstantsIDValid(unsigned __int64) const;
    unsigned int InUse(unsigned __int64) const;
    unsigned int CheckForSystemInit(unsigned __int64);
    void KillParticles(unsigned __int64, unsigned int);
    void HideParticles(unsigned __int64, unsigned int);
    void Update(float);
    void UploadToGPU();
    void ClearKillFlags();
    const ::NRadEngine::SGBufferInput & ConstantInputBuffer() const;
    const ::NRadEngine::SGGPUPSystemConstants & Constants(unsigned __int64) const;
    ::NRadEngine::SGGPUPSystemConstants & Constants(unsigned __int64);
    unsigned __int64 Used() const;
    unsigned __int64 LastUsed() const;
    unsigned __int64 MaxCount() const;
};
}
static_assert(sizeof(::NRadEngine::CGGPUParticleConstantState) == 272, "sizeof NRadEngine::CGGPUParticleConstantState");
static_assert(offsetof(::NRadEngine::CGGPUParticleConstantState, sbconstants) == 0, "offsetof NRadEngine::CGGPUParticleConstantState::sbconstants");
static_assert(offsetof(::NRadEngine::CGGPUParticleConstantState, psysconstants) == 48, "offsetof NRadEngine::CGGPUParticleConstantState::psysconstants");
static_assert(offsetof(::NRadEngine::CGGPUParticleConstantState, psysconstantstate) == 80, "offsetof NRadEngine::CGGPUParticleConstantState::psysconstantstate");
static_assert(offsetof(::NRadEngine::CGGPUParticleConstantState, freeconstants) == 112, "offsetof NRadEngine::CGGPUParticleConstantState::freeconstants");
static_assert(offsetof(::NRadEngine::CGGPUParticleConstantState, freeblocklists) == 184, "offsetof NRadEngine::CGGPUParticleConstantState::freeblocklists");
static_assert(offsetof(::NRadEngine::CGGPUParticleConstantState, maxsystems) == 256, "offsetof NRadEngine::CGGPUParticleConstantState::maxsystems");
static_assert(offsetof(::NRadEngine::CGGPUParticleConstantState, nextguid) == 260, "offsetof NRadEngine::CGGPUParticleConstantState::nextguid");
static_assert(offsetof(::NRadEngine::CGGPUParticleConstantState, logdelay) == 264, "offsetof NRadEngine::CGGPUParticleConstantState::logdelay");
static_assert(offsetof(::NRadEngine::CGGPUParticleConstantState, newcount) == 268, "offsetof NRadEngine::CGGPUParticleConstantState::newcount");
static_assert(sizeof(::NRadEngine::CGGPUParticleConstantState::SState) == 32, "sizeof NRadEngine::CGGPUParticleConstantState::SState");
static_assert(offsetof(::NRadEngine::CGGPUParticleConstantState::SState, effectname) == 0, "offsetof NRadEngine::CGGPUParticleConstantState::SState::effectname");
static_assert(offsetof(::NRadEngine::CGGPUParticleConstantState::SState, systemname) == 8, "offsetof NRadEngine::CGGPUParticleConstantState::SState::systemname");
static_assert(offsetof(::NRadEngine::CGGPUParticleConstantState::SState, guid) == 16, "offsetof NRadEngine::CGGPUParticleConstantState::SState::guid");
static_assert(offsetof(::NRadEngine::CGGPUParticleConstantState::SState, timer) == 24, "offsetof NRadEngine::CGGPUParticleConstantState::SState::timer");
static_assert(offsetof(::NRadEngine::CGGPUParticleConstantState::SState, flags) == 28, "offsetof NRadEngine::CGGPUParticleConstantState::SState::flags");
namespace NRadEngine {
class CGGPUPSystemRenderer {
protected:
    static const unsigned int kMaxWarmUpsPerFrame;
public:
    struct SArgsBufferOut {
    public:
        ::NRadEngine::SGIndirectArgs args;
        ::NRadEngine::SGBufferOutput output;
    };
    struct SParticleType {
    public:
        ::NRadEngine::CTable<::NRadEngine::CGGPUPSystem *> instances;
        ::NRadEngine::CTable<::NRadEngine::CGGPUPSystem *> emitlist;
        ::NRadEngine::CTable<::NRadEngine::CGGPUPSystem *> subemitlist;
        ::NRadEngine::CFixedTable<::NRadEngine::CGGPUPSystem *,16> warmups;
        ::NRadEngine::CGGPUParticleConstantState constants;
        ::NRadEngine::CGBuffer pbuffer;
        ::NRadEngine::CGBuffer blockheaderbuff;
        ::NRadEngine::CGBuffer freeblockbuff;
        ::NRadEngine::CGBuffer usedblockbuff;
        ::NRadEngine::CGBuffer blocklistbuff;
        ::NRadEngine::CGBuffer pcountbuff;
        ::NRadEngine::CGBuffer pcountcopybuff;
        ::NRadEngine::CGBuffer subemitterbuff;
        ::NRadEngine::SGTextureData quantizertexture;
        ::NRadEngine::CGStagingTexture stagingtextures;
        ::NRadEngine::SGIndirectArgs updateargs;
        unsigned int maxparticles;
        unsigned int numquantizers;
        unsigned int enabled;
        ::NRadEngine::SPad<4> _pad0;
    };
    struct SUpdateSubConstants {
        static const ::NRadEngine::EUpdateFrequency frequency = eUpdatePerDraw;
        ::NRadEngine::C44Matrix k_supertosub;
        unsigned int k_systemidx;
        unsigned int k_supersystemidx;
        float k_elapsed;
    };
    struct SMeshDrawCallData {
    public:
        unsigned int lookupidx;
        unsigned int indexstart;
        unsigned int indexcount;
    };
    struct SMergeSortSlot {
    public:
        unsigned int indexoffset;
        unsigned int countidx;
        unsigned int threadgroups;
        unsigned int numsortpasses;
        unsigned int descending;
    };
    struct SParticleType;
    struct SArgsBufferIn {
    public:
        ::NRadEngine::SGIndirectArgs args;
        ::NRadEngine::SGBufferInput input;
    };
    struct SArgsBufferOut;
    ::NRadEngine::SGParticleConfig config;
    ::NRadEngine::CSpinLockPtr spinlock;
    ::NRadEngine::CGGPUPSystemRenderer::SParticleType ptypes[4];
    ::NRadEngine::CTable<::NRadEngine::CGLightInstance *> lights;
    ::NRadEngine::CTable<::NRadEngine::SGGPUPSysForce *> globalforces;
    ::NRadEngine::CSimpleTable<::NRadEngine::CTable<::NRadEngine::CGGPUPSystem *> > sortedbsprites;
    ::NRadEngine::CSimpleTable<::NRadEngine::CTable<::NRadEngine::CGGPUPSystem *> > sortedribbons;
    ::NRadEngine::CSimpleTable<::NRadEngine::CGGPUPSystemRenderer::SMeshDrawCallData> meshdrawcalldata;
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> computeshaders[44];
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGVertexShader> vertexshaders[8];
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGHullShader> hullshaders[2];
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGDomainShader> domainshaders[2];
    ::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> pixelshaders[10];
    ::NRadEngine::CGBuffer globalforcebuff;
    unsigned __int64 forcebuffercount;
    ::NRadEngine::CGBuffer globalforceidxbuff;
    ::NRadEngine::CGBuffer globalforcegridbuff;
    ::NRadEngine::CGBuffer binpforcecbuffer;
    ::NRadEngine::CBox forcegridaabb;
    ::NRadEngine::CGGPUPSystemRenderer::SArgsBufferOut pspritedrawargs;
    ::NRadEngine::CGBuffer tempdrawargs;
    ::NRadEngine::CGBuffer bspritebuff;
    ::NRadEngine::CGGPUPSystemRenderer::SArgsBufferOut bspriteargs[2];
    ::NRadEngine::CGRawIndexBuffer bspriteindexbuff;
    ::NRadEngine::CGDynInstanceRenderer meshrender;
    ::NRadEngine::CGBuffer meshpbuff;
    ::NRadEngine::CGBuffer meshinstbuff;
    ::NRadEngine::CGBuffer meshprevxformbuff;
    ::NRadEngine::CGBuffer meshindexbuff[2];
    ::NRadEngine::CGBuffer meshgibuff;
    ::NRadEngine::CGBuffer meshinstcountbuff;
    ::NRadEngine::CGBuffer meshdrawcalldatabuff;
    ::NRadEngine::CGGPUPSystemRenderer::SArgsBufferOut meshargs;
    ::NRadEngine::CGGPUPSystemRenderer::SArgsBufferOut meshdrawargs;
    ::NRadEngine::CGBuffer ribbonpbuff;
    ::NRadEngine::CGBuffer ribbonidxoffsbuff;
    ::NRadEngine::CGBuffer ribbonidxcountbuff;
    ::NRadEngine::CGBuffer ribbonidxbuffs[2];
    ::NRadEngine::CGBuffer ribbonsortkeybuffs[2];
    ::NRadEngine::CGBuffer ribbonvertbuff;
    ::NRadEngine::CGGPUPSystemRenderer::SArgsBufferOut ribbonargs;
    ::NRadEngine::CGGPUPSystemRenderer::SArgsBufferOut ribbondrawargs[2];
    ::NRadEngine::CGBuffer pspritebuffer;
    ::NRadEngine::CGBuffer updateblockcbuffer;
    ::NRadEngine::CGBuffer updatecbuffer;
    ::NRadEngine::CGBuffer emitcbuffer;
    ::NRadEngine::CGBuffer emitbspritecbuffer;
    ::NRadEngine::CGBuffer updatebspritecbuffer;
    ::NRadEngine::CGBuffer bspriteglobalcbuffer;
    ::NRadEngine::CGBuffer bspritedrawcbuffer;
    ::NRadEngine::CGBuffer pspritecbuffer;
    ::NRadEngine::CGBuffer meshemitcbuffer;
    ::NRadEngine::CGBuffer meshupdatecbuffer;
    ::NRadEngine::CGBuffer meshargcbuffer;
    ::NRadEngine::CGBuffer meshviscbuffer;
    ::NRadEngine::CGBuffer meshgicbuffer;
    ::NRadEngine::CGBuffer mergesortcbuffer;
    ::NRadEngine::CGBuffer meshinstcbuffer;
    ::NRadEngine::CGBuffer ribbonemitcbuffer;
    ::NRadEngine::CGBuffer ribbonupdatecbuffer;
    ::NRadEngine::CGBuffer ribbonvertcbuffer;
    ::NRadEngine::CGBuffer ribbondrawcbuffer;
    ::NRadEngine::CGEngineUniforms<::NRadEngine::CGGPUPSystemRenderer::SUpdateSubConstants> updatesubconsts;
    ::NRadEngine::CGPermutationTable permtable;
    float elapsedtime = 0.0f;
    unsigned int disabled = 1;
    unsigned int pause = 0;
    unsigned short clearbuffers = 0;
    unsigned short systemssorted = 0;
    unsigned int nummeshdrawcalls = 0;
    unsigned int randseed = 0;
    unsigned int numhiresbsprites = 0;
    unsigned int numloresbsprites = 0;
    unsigned int numhiresribbons = 0;
    unsigned int numloresribbons = 0;
    unsigned int updatefenceval = 0;
    unsigned int renderfenceval = 0;
    ::NRadEngine::SGGPUFence updatefence;
    ::NRadEngine::SGGPUFence renderfence;
    ::NRadEngine::CGSComputeContext cctxt;
    ::NRadEngine::C3Vector leveloffset;
    ::NRadEngine::C3Vector particleoffset;
    unsigned int logdelay = 0;
    unsigned int dumpcountdown = 0xffffffff;
    unsigned __int64 dumpfilesuffix = 0;
protected:
    unsigned int IsRenderDisabled() const;
    void InitParticleType(::NRadEngine::CGGPUPSystemRenderer::SParticleType &, unsigned int, unsigned int, unsigned int, ::NRadEngine::CAllocator &, const char *);
    void CreateArgsBufferOut(::NRadEngine::CGGPUPSystemRenderer::SArgsBufferOut &, ::NRadEngine::CAllocator &, unsigned int, const char *);
    void CreateArgsBufferIn(::NRadEngine::CGGPUPSystemRenderer::SArgsBufferIn &, ::NRadEngine::CAllocator &, unsigned int, const char *);
    void DestroyArgsBufferOut(::NRadEngine::CGGPUPSystemRenderer::SArgsBufferOut &);
    void DestroyArgsBufferIn(::NRadEngine::CGGPUPSystemRenderer::SArgsBufferIn &);
    int LoadShaders(::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> *, unsigned int, const ::NRadEngine::CSymbol64[], ::NRadEngine::CAllocator &, ::NRadEngine::CArchive *);
    int LoadShaders(::NRadEngine::CGStandaloneShader<::NRadEngine::SGVertexShader> *, const ::NRadEngine::CMemBlock * *, unsigned int, const ::NRadEngine::CSymbol64[], ::NRadEngine::CAllocator &, ::NRadEngine::CArchive *);
    int LoadShaders(::NRadEngine::CGStandaloneShader<::NRadEngine::SGHullShader> *, unsigned int, const ::NRadEngine::CSymbol64[], ::NRadEngine::CAllocator &, ::NRadEngine::CArchive *);
    int LoadShaders(::NRadEngine::CGStandaloneShader<::NRadEngine::SGDomainShader> *, const ::NRadEngine::CMemBlock * *, unsigned int, const ::NRadEngine::CSymbol64[], ::NRadEngine::CAllocator &, ::NRadEngine::CArchive *);
    int LoadShaders(::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> *, unsigned int, const ::NRadEngine::CSymbol64[], const ::NRadEngine::CMemBlock * *, ::NRadEngine::CAllocator &, ::NRadEngine::CArchive *);
    static void MapPSInputSemantics(const ::NRadEngine::CMemBlock * *, const ::NRadEngine::CMemBlock * *);
    void DestroyShaders(::NRadEngine::CGStandaloneShader<::NRadEngine::SGComputeShader> *, unsigned int);
    void DestroyShaders(::NRadEngine::CGStandaloneShader<::NRadEngine::SGVertexShader> *, unsigned int);
    void DestroyShaders(::NRadEngine::CGStandaloneShader<::NRadEngine::SGHullShader> *, unsigned int);
    void DestroyShaders(::NRadEngine::CGStandaloneShader<::NRadEngine::SGDomainShader> *, unsigned int);
    void DestroyShaders(::NRadEngine::CGStandaloneShader<::NRadEngine::SGPixelShader> *, unsigned int);
    unsigned int InitMeshSortTable(::NRadEngine::CSimpleTable<::NRadEngine::CGGPUPSystemRenderer::SMergeSortSlot> &, const ::NRadEngine::CTable<::NRadEngine::CGGPUPSystem *> &);
    unsigned int InitRibbonSortTable(::NRadEngine::CSimpleTable<::NRadEngine::CGGPUPSystemRenderer::SMergeSortSlot> &, const ::NRadEngine::CTable<::NRadEngine::CGGPUPSystem *> &);
    void ComputeSimulation();
    void ComputeClearBuffers();
    void ComputeUpdateBlocks1();
    void ComputeUpdateBlocks2();
    void ComputeUpdateBlockLists1();
    void ComputeUpdateBlockLists2();
    void ComputeUpdate();
    void ComputeEmission(::NRadEngine::CGGPUPSystemRenderer::SParticleType &);
    void ComputeEmissionBSprite();
    void ComputeEmissionMesh();
    void ComputeEmissionRibbons();
    void ComputeSubEmission();
    void ComputeWarmUps(::NRadEngine::CGGPUPSystemRenderer::SParticleType &);
    void ComputeWarmUpsBSprite();
    void ComputeWarmUpsMesh();
    void ComputeUpdateBillboardSprites();
    void ComputeUpdateMeshParticles();
    void ComputeUpdateRibbons();
    void ComputeUpdateRibbons2();
    void ComputeUpdateRibbonIndirectArgs();
    void ComputeSortRibbons(::NRadEngine::CSimpleTable<::NRadEngine::CGGPUPSystemRenderer::SMergeSortSlot> &, unsigned int);
    void ComputeBinParticleForces();
    void RenderUpdatePointSprites(::NRadEngine::SGThreadContext &, unsigned __int64);
    void RenderUpdateMeshInstances(::NRadEngine::SGThreadContext &, ::NRadEngine::CGGPUPSystemRenderer::SParticleType &, const ::NRadEngine::C3Vector &, unsigned int);
    void RenderCalcMeshGI(::NRadEngine::SGThreadContext &, ::NRadEngine::CGGPUPSystemRenderer::SParticleType &);
    void RenderCullMeshParticles(::NRadEngine::SGThreadContext &, ::NRadEngine::CGGPUPSystemRenderer::SParticleType &, unsigned int, const unsigned int *const, const ::NRadEngine::C44Matrix *const);
    void RenderUpdateMeshDrawArgs(::NRadEngine::SGThreadContext &, ::NRadEngine::CGGPUPSystemRenderer::SParticleType &);
    void RenderSortMeshInstances(::NRadEngine::SGThreadContext &, ::NRadEngine::CGGPUPSystemRenderer::SParticleType &, const ::NRadEngine::CSimpleTable<::NRadEngine::CGGPUPSystemRenderer::SMergeSortSlot> &, unsigned int, unsigned int);
    void RenderUpdateRibbonVerts(::NRadEngine::SGThreadContext &, ::NRadEngine::CGGPUPSystemRenderer::SParticleType &, unsigned __int64);
    void FillGPUMemFromQuantizer(void *, const ::NRadEngine::CQuantizer *);
    void CopyQuantizerData(::NRadEngine::CGGPUPSystem &, ::NRadEngine::CGGPUPSystemRenderer::SParticleType &);
    void UpdateMeshDrawData();
    void UpdateGlobalForces();
    const ::NRadEngine::SGComputeShader & GetComputeShader(unsigned int);
    const ::NRadEngine::SGVertexShader & GetVertexShader(unsigned int);
    const ::NRadEngine::SGHullShader & GetHullShader(unsigned int);
    const ::NRadEngine::SGDomainShader & GetDomainShader(unsigned int);
    const ::NRadEngine::SGPixelShader & GetPixelShader(unsigned int);
    const ::NRadEngine::SGVertexShader & GetBSpriteVS(unsigned int, unsigned int, unsigned int);
    const ::NRadEngine::SGPixelShader & GetBSpritePS(unsigned int, unsigned int, unsigned int);
    const ::NRadEngine::SGComputeShader & GetMeshSortCS(unsigned int, unsigned int, unsigned int);
    const ::NRadEngine::SGComputeShader & GetRibbonSortCS(unsigned int, unsigned int);
public:
    ~CGGPUPSystemRenderer() {}
    int Initialize();
    int Shutdown();
    void ClearBuffers();
    unsigned int AddPSystem(::NRadEngine::CGGPUPSystem &);
    unsigned int RemovePSystem(::NRadEngine::CGGPUPSystem &);
    void AddLight(::NRadEngine::CGLightInstance *);
    void AddForce(::NRadEngine::SGGPUPSysForce *);
    void OnSimulation(float);
    void OnSimulationAfter();
    void UploadConstants();
    void UpdateFinished();
    void BeginRender(::NRadEngine::SGThreadContext &);
    void EndRender(::NRadEngine::SGThreadContext &);
    void RenderPointSprites(::NRadEngine::SGThreadContext &, ::NRadEngine::C2Vector, unsigned __int64);
    void RenderBillboardSprites(unsigned __int64, ::NRadEngine::SGThreadContext &, unsigned int);
    void RenderRibbons(unsigned __int64, ::NRadEngine::SGThreadContext &, unsigned int);
#ifdef LEQ_ANDROID
    unsigned int DrawsLowRes() const;  // particles of the half-size layer
#endif
    void RenderMeshes(const ::NRadEngine::SRenderContext &) const;
    void RenderMeshShadows(const ::NRadEngine::SRenderContext &, const ::NRadEngine::CGLightInstance &) const;
    void RenderMeshCascadeShadows(const ::NRadEngine::SRenderContext &) const;
    void RenderPrepareInstanceBuffers(::NRadEngine::SGThreadContext &, unsigned int, const unsigned int *const, const ::NRadEngine::C44Matrix *const, const ::NRadEngine::C3Vector &);
    void RenderUpdateInstanceBuffers(::NRadEngine::SGThreadContext &, const ::NRadEngine::C3Vector &);
    void KillParticles(::NRadEngine::CGGPUPSystem &);
    void ReseedRandom();
    void Pause(unsigned int);
    void SetLevelOffset(const ::NRadEngine::C3Vector &);
    void TranslateLevel(const ::NRadEngine::C3Vector &);
    unsigned int Paused() const;
    const ::NRadEngine::C3Vector & LevelOffset() const;
    const ::NRadEngine::C3Vector & ParticleOffset() const;
};
}
static_assert(sizeof(::NRadEngine::CGGPUPSystemRenderer::SUpdateSubConstants) == 76, "sizeof ::NRadEngine::CGGPUPSystemRenderer::SUpdateSubConstants");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SUpdateSubConstants, k_supertosub) == 0, "offsetof ::NRadEngine::CGGPUPSystemRenderer::SUpdateSubConstants::k_supertosub");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SUpdateSubConstants, k_systemidx) == 64, "offsetof ::NRadEngine::CGGPUPSystemRenderer::SUpdateSubConstants::k_systemidx");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SUpdateSubConstants, k_supersystemidx) == 68, "offsetof ::NRadEngine::CGGPUPSystemRenderer::SUpdateSubConstants::k_supersystemidx");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SUpdateSubConstants, k_elapsed) == 72, "offsetof ::NRadEngine::CGGPUPSystemRenderer::SUpdateSubConstants::k_elapsed");
static_assert(sizeof(::NRadEngine::CGGPUPSystemRenderer) == 9400, "sizeof NRadEngine::CGGPUPSystemRenderer");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, config) == 0, "offsetof NRadEngine::CGGPUPSystemRenderer::config");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, spinlock) == 40, "offsetof NRadEngine::CGGPUPSystemRenderer::spinlock");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, ptypes) == 56, "offsetof NRadEngine::CGGPUPSystemRenderer::ptypes");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, lights) == 4216, "offsetof NRadEngine::CGGPUPSystemRenderer::lights");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, globalforces) == 4272, "offsetof NRadEngine::CGGPUPSystemRenderer::globalforces");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, sortedbsprites) == 4328, "offsetof NRadEngine::CGGPUPSystemRenderer::sortedbsprites");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, sortedribbons) == 4360, "offsetof NRadEngine::CGGPUPSystemRenderer::sortedribbons");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, meshdrawcalldata) == 4392, "offsetof NRadEngine::CGGPUPSystemRenderer::meshdrawcalldata");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, computeshaders) == 4424, "offsetof NRadEngine::CGGPUPSystemRenderer::computeshaders");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, vertexshaders) == 5832, "offsetof NRadEngine::CGGPUPSystemRenderer::vertexshaders");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, hullshaders) == 6216, "offsetof NRadEngine::CGGPUPSystemRenderer::hullshaders");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, domainshaders) == 6280, "offsetof NRadEngine::CGGPUPSystemRenderer::domainshaders");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, pixelshaders) == 6344, "offsetof NRadEngine::CGGPUPSystemRenderer::pixelshaders");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, globalforcebuff) == 6664, "offsetof NRadEngine::CGGPUPSystemRenderer::globalforcebuff");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, forcebuffercount) == 6712, "offsetof NRadEngine::CGGPUPSystemRenderer::forcebuffercount");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, globalforceidxbuff) == 6720, "offsetof NRadEngine::CGGPUPSystemRenderer::globalforceidxbuff");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, globalforcegridbuff) == 6768, "offsetof NRadEngine::CGGPUPSystemRenderer::globalforcegridbuff");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, binpforcecbuffer) == 6816, "offsetof NRadEngine::CGGPUPSystemRenderer::binpforcecbuffer");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, forcegridaabb) == 6864, "offsetof NRadEngine::CGGPUPSystemRenderer::forcegridaabb");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, pspritedrawargs) == 6888, "offsetof NRadEngine::CGGPUPSystemRenderer::pspritedrawargs");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, tempdrawargs) == 6904, "offsetof NRadEngine::CGGPUPSystemRenderer::tempdrawargs");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, bspritebuff) == 6952, "offsetof NRadEngine::CGGPUPSystemRenderer::bspritebuff");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, bspriteargs) == 7000, "offsetof NRadEngine::CGGPUPSystemRenderer::bspriteargs");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, bspriteindexbuff) == 7032, "offsetof NRadEngine::CGGPUPSystemRenderer::bspriteindexbuff");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, meshrender) == 7080, "offsetof NRadEngine::CGGPUPSystemRenderer::meshrender");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, meshpbuff) == 7344, "offsetof NRadEngine::CGGPUPSystemRenderer::meshpbuff");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, meshinstbuff) == 7392, "offsetof NRadEngine::CGGPUPSystemRenderer::meshinstbuff");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, meshprevxformbuff) == 7440, "offsetof NRadEngine::CGGPUPSystemRenderer::meshprevxformbuff");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, meshindexbuff) == 7488, "offsetof NRadEngine::CGGPUPSystemRenderer::meshindexbuff");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, meshgibuff) == 7584, "offsetof NRadEngine::CGGPUPSystemRenderer::meshgibuff");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, meshinstcountbuff) == 7632, "offsetof NRadEngine::CGGPUPSystemRenderer::meshinstcountbuff");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, meshdrawcalldatabuff) == 7680, "offsetof NRadEngine::CGGPUPSystemRenderer::meshdrawcalldatabuff");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, meshargs) == 7728, "offsetof NRadEngine::CGGPUPSystemRenderer::meshargs");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, meshdrawargs) == 7744, "offsetof NRadEngine::CGGPUPSystemRenderer::meshdrawargs");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, ribbonpbuff) == 7760, "offsetof NRadEngine::CGGPUPSystemRenderer::ribbonpbuff");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, ribbonidxoffsbuff) == 7808, "offsetof NRadEngine::CGGPUPSystemRenderer::ribbonidxoffsbuff");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, ribbonidxcountbuff) == 7856, "offsetof NRadEngine::CGGPUPSystemRenderer::ribbonidxcountbuff");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, ribbonidxbuffs) == 7904, "offsetof NRadEngine::CGGPUPSystemRenderer::ribbonidxbuffs");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, ribbonsortkeybuffs) == 8000, "offsetof NRadEngine::CGGPUPSystemRenderer::ribbonsortkeybuffs");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, ribbonvertbuff) == 8096, "offsetof NRadEngine::CGGPUPSystemRenderer::ribbonvertbuff");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, ribbonargs) == 8144, "offsetof NRadEngine::CGGPUPSystemRenderer::ribbonargs");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, ribbondrawargs) == 8160, "offsetof NRadEngine::CGGPUPSystemRenderer::ribbondrawargs");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, pspritebuffer) == 8192, "offsetof NRadEngine::CGGPUPSystemRenderer::pspritebuffer");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, updateblockcbuffer) == 8240, "offsetof NRadEngine::CGGPUPSystemRenderer::updateblockcbuffer");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, updatecbuffer) == 8288, "offsetof NRadEngine::CGGPUPSystemRenderer::updatecbuffer");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, emitcbuffer) == 8336, "offsetof NRadEngine::CGGPUPSystemRenderer::emitcbuffer");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, emitbspritecbuffer) == 8384, "offsetof NRadEngine::CGGPUPSystemRenderer::emitbspritecbuffer");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, updatebspritecbuffer) == 8432, "offsetof NRadEngine::CGGPUPSystemRenderer::updatebspritecbuffer");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, bspriteglobalcbuffer) == 8480, "offsetof NRadEngine::CGGPUPSystemRenderer::bspriteglobalcbuffer");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, bspritedrawcbuffer) == 8528, "offsetof NRadEngine::CGGPUPSystemRenderer::bspritedrawcbuffer");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, pspritecbuffer) == 8576, "offsetof NRadEngine::CGGPUPSystemRenderer::pspritecbuffer");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, meshemitcbuffer) == 8624, "offsetof NRadEngine::CGGPUPSystemRenderer::meshemitcbuffer");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, meshupdatecbuffer) == 8672, "offsetof NRadEngine::CGGPUPSystemRenderer::meshupdatecbuffer");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, meshargcbuffer) == 8720, "offsetof NRadEngine::CGGPUPSystemRenderer::meshargcbuffer");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, meshviscbuffer) == 8768, "offsetof NRadEngine::CGGPUPSystemRenderer::meshviscbuffer");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, meshgicbuffer) == 8816, "offsetof NRadEngine::CGGPUPSystemRenderer::meshgicbuffer");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, mergesortcbuffer) == 8864, "offsetof NRadEngine::CGGPUPSystemRenderer::mergesortcbuffer");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, meshinstcbuffer) == 8912, "offsetof NRadEngine::CGGPUPSystemRenderer::meshinstcbuffer");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, ribbonemitcbuffer) == 8960, "offsetof NRadEngine::CGGPUPSystemRenderer::ribbonemitcbuffer");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, ribbonupdatecbuffer) == 9008, "offsetof NRadEngine::CGGPUPSystemRenderer::ribbonupdatecbuffer");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, ribbonvertcbuffer) == 9056, "offsetof NRadEngine::CGGPUPSystemRenderer::ribbonvertcbuffer");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, ribbondrawcbuffer) == 9104, "offsetof NRadEngine::CGGPUPSystemRenderer::ribbondrawcbuffer");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, updatesubconsts) == 9152, "offsetof NRadEngine::CGGPUPSystemRenderer::updatesubconsts");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, permtable) == 9280, "offsetof NRadEngine::CGGPUPSystemRenderer::permtable");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, elapsedtime) == 9296, "offsetof NRadEngine::CGGPUPSystemRenderer::elapsedtime");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, disabled) == 9300, "offsetof NRadEngine::CGGPUPSystemRenderer::disabled");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, pause) == 9304, "offsetof NRadEngine::CGGPUPSystemRenderer::pause");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, clearbuffers) == 9308, "offsetof NRadEngine::CGGPUPSystemRenderer::clearbuffers");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, systemssorted) == 9310, "offsetof NRadEngine::CGGPUPSystemRenderer::systemssorted");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, nummeshdrawcalls) == 9312, "offsetof NRadEngine::CGGPUPSystemRenderer::nummeshdrawcalls");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, randseed) == 9316, "offsetof NRadEngine::CGGPUPSystemRenderer::randseed");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, numhiresbsprites) == 9320, "offsetof NRadEngine::CGGPUPSystemRenderer::numhiresbsprites");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, numloresbsprites) == 9324, "offsetof NRadEngine::CGGPUPSystemRenderer::numloresbsprites");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, numhiresribbons) == 9328, "offsetof NRadEngine::CGGPUPSystemRenderer::numhiresribbons");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, numloresribbons) == 9332, "offsetof NRadEngine::CGGPUPSystemRenderer::numloresribbons");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, updatefenceval) == 9336, "offsetof NRadEngine::CGGPUPSystemRenderer::updatefenceval");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, renderfenceval) == 9340, "offsetof NRadEngine::CGGPUPSystemRenderer::renderfenceval");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, updatefence) == 9344, "offsetof NRadEngine::CGGPUPSystemRenderer::updatefence");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, renderfence) == 9348, "offsetof NRadEngine::CGGPUPSystemRenderer::renderfence");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, cctxt) == 9352, "offsetof NRadEngine::CGGPUPSystemRenderer::cctxt");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, leveloffset) == 9360, "offsetof NRadEngine::CGGPUPSystemRenderer::leveloffset");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, particleoffset) == 9372, "offsetof NRadEngine::CGGPUPSystemRenderer::particleoffset");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, logdelay) == 9384, "offsetof NRadEngine::CGGPUPSystemRenderer::logdelay");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, dumpcountdown) == 9388, "offsetof NRadEngine::CGGPUPSystemRenderer::dumpcountdown");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer, dumpfilesuffix) == 9392, "offsetof NRadEngine::CGGPUPSystemRenderer::dumpfilesuffix");
static_assert(sizeof(::NRadEngine::CGGPUPSystemRenderer::SParticleType) == 1040, "sizeof NRadEngine::CGGPUPSystemRenderer::SParticleType");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SParticleType, instances) == 0, "offsetof NRadEngine::CGGPUPSystemRenderer::SParticleType::instances");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SParticleType, emitlist) == 56, "offsetof NRadEngine::CGGPUPSystemRenderer::SParticleType::emitlist");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SParticleType, subemitlist) == 112, "offsetof NRadEngine::CGGPUPSystemRenderer::SParticleType::subemitlist");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SParticleType, warmups) == 168, "offsetof NRadEngine::CGGPUPSystemRenderer::SParticleType::warmups");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SParticleType, constants) == 304, "offsetof NRadEngine::CGGPUPSystemRenderer::SParticleType::constants");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SParticleType, pbuffer) == 576, "offsetof NRadEngine::CGGPUPSystemRenderer::SParticleType::pbuffer");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SParticleType, blockheaderbuff) == 624, "offsetof NRadEngine::CGGPUPSystemRenderer::SParticleType::blockheaderbuff");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SParticleType, freeblockbuff) == 672, "offsetof NRadEngine::CGGPUPSystemRenderer::SParticleType::freeblockbuff");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SParticleType, usedblockbuff) == 720, "offsetof NRadEngine::CGGPUPSystemRenderer::SParticleType::usedblockbuff");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SParticleType, blocklistbuff) == 768, "offsetof NRadEngine::CGGPUPSystemRenderer::SParticleType::blocklistbuff");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SParticleType, pcountbuff) == 816, "offsetof NRadEngine::CGGPUPSystemRenderer::SParticleType::pcountbuff");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SParticleType, pcountcopybuff) == 864, "offsetof NRadEngine::CGGPUPSystemRenderer::SParticleType::pcountcopybuff");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SParticleType, subemitterbuff) == 912, "offsetof NRadEngine::CGGPUPSystemRenderer::SParticleType::subemitterbuff");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SParticleType, quantizertexture) == 960, "offsetof NRadEngine::CGGPUPSystemRenderer::SParticleType::quantizertexture");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SParticleType, stagingtextures) == 968, "offsetof NRadEngine::CGGPUPSystemRenderer::SParticleType::stagingtextures");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SParticleType, updateargs) == 1016, "offsetof NRadEngine::CGGPUPSystemRenderer::SParticleType::updateargs");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SParticleType, maxparticles) == 1024, "offsetof NRadEngine::CGGPUPSystemRenderer::SParticleType::maxparticles");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SParticleType, numquantizers) == 1028, "offsetof NRadEngine::CGGPUPSystemRenderer::SParticleType::numquantizers");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SParticleType, enabled) == 1032, "offsetof NRadEngine::CGGPUPSystemRenderer::SParticleType::enabled");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SParticleType, _pad0) == 1036, "offsetof NRadEngine::CGGPUPSystemRenderer::SParticleType::_pad0");
static_assert(sizeof(::NRadEngine::CGGPUPSystemRenderer::SArgsBufferOut) == 16, "sizeof NRadEngine::CGGPUPSystemRenderer::SArgsBufferOut");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SArgsBufferOut, args) == 0, "offsetof NRadEngine::CGGPUPSystemRenderer::SArgsBufferOut::args");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SArgsBufferOut, output) == 8, "offsetof NRadEngine::CGGPUPSystemRenderer::SArgsBufferOut::output");
static_assert(sizeof(::NRadEngine::CGGPUPSystemRenderer::SArgsBufferIn) == 16, "sizeof NRadEngine::CGGPUPSystemRenderer::SArgsBufferIn");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SArgsBufferIn, args) == 0, "offsetof NRadEngine::CGGPUPSystemRenderer::SArgsBufferIn::args");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SArgsBufferIn, input) == 8, "offsetof NRadEngine::CGGPUPSystemRenderer::SArgsBufferIn::input");
static_assert(sizeof(::NRadEngine::CGGPUPSystemRenderer::SMergeSortSlot) == 20, "sizeof NRadEngine::CGGPUPSystemRenderer::SMergeSortSlot");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SMergeSortSlot, indexoffset) == 0, "offsetof NRadEngine::CGGPUPSystemRenderer::SMergeSortSlot::indexoffset");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SMergeSortSlot, countidx) == 4, "offsetof NRadEngine::CGGPUPSystemRenderer::SMergeSortSlot::countidx");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SMergeSortSlot, threadgroups) == 8, "offsetof NRadEngine::CGGPUPSystemRenderer::SMergeSortSlot::threadgroups");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SMergeSortSlot, numsortpasses) == 12, "offsetof NRadEngine::CGGPUPSystemRenderer::SMergeSortSlot::numsortpasses");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SMergeSortSlot, descending) == 16, "offsetof NRadEngine::CGGPUPSystemRenderer::SMergeSortSlot::descending");
static_assert(sizeof(::NRadEngine::CGGPUPSystemRenderer::SMeshDrawCallData) == 12, "sizeof NRadEngine::CGGPUPSystemRenderer::SMeshDrawCallData");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SMeshDrawCallData, lookupidx) == 0, "offsetof NRadEngine::CGGPUPSystemRenderer::SMeshDrawCallData::lookupidx");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SMeshDrawCallData, indexstart) == 4, "offsetof NRadEngine::CGGPUPSystemRenderer::SMeshDrawCallData::indexstart");
static_assert(offsetof(::NRadEngine::CGGPUPSystemRenderer::SMeshDrawCallData, indexcount) == 8, "offsetof NRadEngine::CGGPUPSystemRenderer::SMeshDrawCallData::indexcount");

namespace NRadEngine {
inline const SGBufferInput &CGGPUParticleConstantState::ConstantInputBuffer() const { return sbconstants.BufferInput(); }
inline SGGPUPSystemConstants &CGGPUParticleConstantState::Constants(unsigned __int64 id) { RAD_ASSERT(ConstantsIDValid(id)); return psysconstants[(unsigned int)id]; }
inline const SGComputeShader &CGGPUPSystemRenderer::GetComputeShader(unsigned int idx) { RAD_ASSERT(idx < eNumComputeShaders); return computeshaders[idx].Shader(); }
inline const SGVertexShader &CGGPUPSystemRenderer::GetVertexShader(unsigned int idx) { RAD_ASSERT(idx < eNumVertexShaders); return vertexshaders[idx].Shader(); }
inline const SGPixelShader &CGGPUPSystemRenderer::GetPixelShader(unsigned int idx) { RAD_ASSERT(idx < eNumPixelShaders); return pixelshaders[idx].Shader(); }
inline unsigned int CGGPUPSystemRenderer::Paused() const { return pause; }
inline const SGComputeShader &CGGPUPSystemRenderer::GetMeshSortCS(unsigned int pass, unsigned int oddpasses, unsigned int descending) {
    return GetComputeShader((((pass == 0) & oddpasses) << 1 | descending | (pass ? 4 : 0)) + 28);
}
inline const SGComputeShader &CGGPUPSystemRenderer::GetRibbonSortCS(unsigned int firstpass, unsigned int oddpasses) {
    const unsigned int idx = ((oddpasses & firstpass) + 37) | (!firstpass << 1);
    return GetComputeShader(idx);
}
}

#include "engine/libs/gs/cgstandaloneshader.h"
namespace NRadEngine {
inline const SGHullShader &CGGPUPSystemRenderer::GetHullShader(unsigned int idx) { RAD_ASSERT(idx < eNumHullShaders); return hullshaders[idx].Shader(); }
inline const SGDomainShader &CGGPUPSystemRenderer::GetDomainShader(unsigned int idx) { RAD_ASSERT(idx < eNumDomainShaders); return domainshaders[idx].Shader(); }
inline const SGVertexShader &CGGPUPSystemRenderer::GetBSpriteVS(unsigned int tess, unsigned int spec, unsigned int flowmap) {
    unsigned int idx = (flowmap | (spec << 1) | (tess << 2)) + 1;
    return GetVertexShader(idx);
}
inline const SGPixelShader &CGGPUPSystemRenderer::GetBSpritePS(unsigned int spec, unsigned int emissive, unsigned int flowmap) {
    unsigned int idx = (flowmap | (emissive << 1) | (spec << 2)) + 1;
    return GetPixelShader(idx);
}
}

namespace NRadEngine {
inline void CGGPUPSystemRenderer::TranslateLevel(const C3Vector &offset) {
    particleoffset += offset;
    leveloffset += offset;
}
}

namespace NRadEngine {
inline const C3Vector &CGGPUPSystemRenderer::ParticleOffset() const { return particleoffset; }
}

#include "engine/libs/gs/data/sggpupsysdata.h"
#include "engine/libs/numerics/cmath.h"
namespace NRadEngine {
}

namespace NRadEngine {
inline CGGPUParticleConstantState::~CGGPUParticleConstantState() { Shutdown(); }
}

namespace NRadEngine {
inline void CGGPUPSystemRenderer::Pause(unsigned int pause) { this->pause = pause; }
}

#include "engine/libs/essentials/csymbol64.h"
