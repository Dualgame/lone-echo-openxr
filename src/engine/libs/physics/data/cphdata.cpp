#include "error/errormacros.h"
#include "containers/ctable.h"
#include "engine/libs/physics/data/cphdata.h"
#include "physics/data/cphdata.h"
#include <new>
#include "essentials/cmemorycontext.h"
#include "essentials/cmemory.h"
#include "essentials/cstream.h"
#include "resource/cassetid.h"
#include "engine/libs/numerics/c3ivector.h"
#include "engine/libs/io/serialize.h"

namespace NRadEngine {
SPhBodyData::SPhBodyData() {
    Reset();
}
}

namespace NRadEngine {
void SPhBodyData::CloneFrom(const SPhBodyData &from) {
    geo.Reset();
    geo.full = from.geo.full;
    geo.sphere = from.geo.sphere;
    RAD_ASSERT(from.geo.FullIsDynamic() == false && from.geo.SphereIsDynamic() == false);
    geo.runtime = from.geo.runtime;
    name = from.name;
    fx = from.fx;
    physicsmaterial = from.physicsmaterial;
    flags0 = from.flags0;
    flags1 = from.flags1;
    flags2 = from.flags2;
    bodytype = from.bodytype;
    collmask = from.collmask;
    fricmask = from.fricmask;
    eventmask = from.eventmask;
    bodyset = from.bodyset;
    bsettype = from.bsettype;
    bsetmask = from.bsetmask;
    mass = from.mass;
    imass = from.imass;
    it = from.it;
    iit = from.iit;
    bounciness = from.bounciness;
    density = from.density;
    kforcefield = from.kforcefield;
    kmomentum = from.kmomentum;
    thickness = from.thickness;
    rigidcol = from.rigidcol;
    rigidimp = from.rigidimp;
    compimp = from.compimp;
    impk = from.impk;
    fork = from.fork;
    rigiditers = from.rigiditers;
    ldamp = from.ldamp;
    rdamp = from.rdamp;
    ddamp = from.ddamp;
    scdamp = from.scdamp;
    dcdamp = from.dcdamp;
    sfric = from.sfric;
    dfric = from.dfric;
    ffric = from.ffric;
    priority = from.priority;
    motiont = from.motiont;
    motiond = from.motiond;
    sleept = from.sleept;
    sleepd = from.sleepd;
    maxvisdelay = from.maxvisdelay;
    airresist = from.airresist;
    airfrict = from.airfrict;
    accmul = from.accmul;
    avrecov = from.avrecov;
    avrecovmax = from.avrecovmax;
    maxsweptdist = from.maxsweptdist;
    maxexpfactor = from.maxexpfactor;
    impactvel = from.impactvel;
    impactdel = from.impactdel;
    visiblerange = from.visiblerange;
    weakstrain = from.weakstrain;
    earlystrain = from.earlystrain;
    tetraradedge = from.tetraradedge;
    tetramaxvol = from.tetramaxvol;
    compoundloadp = from.compoundloadp;
    compoundthreshold = from.compoundthreshold;
    compoundmin = from.compoundmin;
    compoundlim = from.compoundlim;
    deformlow = from.deformlow;
    deformhigh = from.deformhigh;
    deformmax = from.deformmax;
    deformsmooth = from.deformsmooth;
    deformiters = from.deformiters;
    warprecovery = from.warprecovery;
    itershape = from.itershape;
    iterdist = from.iterdist;
    iterlongrange = from.iterlongrange;
    iterpin = from.iterpin;
    iterskin = from.iterskin;
    iterselfcoll = from.iterselfcoll;
    iterselfcollsub = from.iterselfcollsub;
    iterpress = from.iterpress;
    itertetras = from.itertetras;
    iterfields = from.iterfields;
    subiterfields = from.subiterfields;
    kextrigid = from.kextrigid;
    kintrigid = from.kintrigid;
    kpolarize = from.kpolarize;
    kselfcoll = from.kselfcoll;
    selfcollradius = from.selfcollradius;
    selfcollfric = from.selfcollfric;
    selfcollmax = from.selfcollmax;
    kpressure = from.kpressure;
    pressvol = from.pressvol;
    presscvg = from.presscvg;
    kshape = from.kshape;
    kbend = from.kbend;
    kextern = from.kextern;
    kfem = from.kfem;
    kjoint = from.kjoint;
    kpin = from.kpin;
    kskin = from.kskin;
    kfieldcoll = from.kfieldcoll;
    kfieldedge = from.kfieldedge;
    stretchpct = from.stretchpct;
    compresspct = from.compresspct;
    kdistlongrange = from.kdistlongrange;
    longrangepp = from.longrangepp;
    skindist = from.skindist;
    skindamp = from.skindamp;
    lodnear = from.lodnear;
    lodfar = from.lodfar;
    skinradcl = from.skinradcl;
    skindampcl = from.skindampcl;
    skinbackcl = from.skinbackcl;
    skinfrontcl = from.skinfrontcl;
    iters = from.iters;
    timescale = from.timescale;
    ksubstep = from.ksubstep;
    residx = from.residx;
    bodyxformidx = from.bodyxformidx;
    partxformidx = from.partxformidx;
    bonecount = from.bonecount;
    for (unsigned __int64 i = 0; i < eVisColorsCount; ++i)
        vcols[i] = from.vcols[i];
}
}

namespace NRadEngine {
void SPhBodyData::Reset()
{
    geo.ResetFull();
    geo.ResetSphere();
    geo.runtime.mode = 0;
    name = kEmptySymbol;
    fx = kEmptySymbol;
    physicsmaterial = CSoundSymbol(0u);
    flags0.Flags() = 0;
    flags0.Set(0xff830);
    flags1.Flags() = 0;
    flags1.Set(0x6000010);
    flags2.Flags() = 0;
    flags0.Clear(eInterfereMask);
    bodytype.Flags() = 0;
    collmask.Flags() = 0;
    fricmask.Flags() = 0;
    eventmask.Flags() = 0;
    bodyset = 0;
    bsettype.Flags() = 0;
    bsetmask.Flags() = 0;
    imass = 1.0f;
    mass = 1.0f;
    it = iit = C33Matrix(1, 0, 0, 0, 1, 0, 0, 0, 1);
    bounciness = 0.0f;
    density = 0.0f;
    kforcefield = 1.0f;
    kmomentum = 1.0f;
    thickness = 0.0f;
    rigidcol = 0.0f;
    rigidimp = 0.0f;
    compimp = 0.6f;
    impk = 1.0f;
    fork = 1.0f;
    rigiditers = 6;
    ldamp = 0.0f;
    rdamp = 0.0f;
    ddamp = 1.0f;
    scdamp = 0.0f;
    dcdamp = 0.0f;
    sfric = 0.9f;
    dfric = 1.1f;
    ffric = 0.4f;
    priority = 0.0f;
    motiont = 0.16f;
    motiond = 0x927c0;
    sleept = 0.2f;
    sleepd = 0xf4240;
    maxvisdelay = 3;
    airresist = 1.0f;
    airfrict = 0.0f;
    accmul = 1.0f;
    avrecov = 0.0f;
    avrecovmax = 500.0f;
    maxsweptdist = 20.0f;
    maxexpfactor = 10.0f;
    impactvel = 0.1f;
    impactdel = 0x186a0;
    visiblerange = 0.0f;
    earlystrain = 0.0f;
    weakstrain = 0.0f;
    tetraradedge = 2.0f;
    tetramaxvol = 0.0f;
    compoundloadp = 0.0f;
    compoundthreshold = 1.0f;
    compoundmin = 0.999999f;
    compoundlim = 1.0f;
    deformlow = 0.0f;
    deformhigh = 0.0f;
    deformmax = 0.0f;
    deformsmooth = 0.5f;
    deformiters = 1;
    warprecovery = 0.1f;
    itershape = 0;
    iterdist = 0;
    iterlongrange = 0;
    iterpin = 0;
    iterskin = 0;
    iterselfcoll = 0;
    iterselfcollsub = 0;
    iterpress = 0;
    itertetras = 0;
    iterfields = 1;
    subiterfields = 2;
    kextrigid = 1.0f;
    kintrigid = 1.0f;
    kpolarize = 0.0f;
    kselfcoll = 0.0f;
    selfcollradius = 0.0f;
    selfcollfric = 0.0f;
    selfcollmax = 0;
    kpressure = 1.0f;
    pressvol = 1.0f;
    presscvg = 1.0f;
    kshape = 1.0f;
    kbend = 1.0f;
    kextern = 1.0f;
    kfem = 1.0f;
    kjoint = 0.0f;
    kpin = 0.0f;
    kskin = 0.0f;
    kfieldcoll = 1.0f;
    kfieldedge = 1.0f;
    stretchpct = 0.0f;
    compresspct = 0.0f;
    kdistlongrange = 0.0f;
    longrangepp = 0;
    skindist = 0.0f;
    skindamp = 0.0f;
    lodnear = 0.1f;
    lodfar = 0.04f;
    skinradcl = kEmptySymbol;
    skindampcl = kEmptySymbol;
    skinbackcl = kEmptySymbol;
    skinfrontcl = kEmptySymbol;
    iters = 1;
    timescale = 1.0f;
    ksubstep = 1.0f;
    residx = 0xffffffff;
    bodyxformidx = 0xffffffff;
    partxformidx = 0xffffffff;
    bonecount = 0;
    vcols[eDynamicFillColor] = C4Vector(1.0f, 0.0f, 0.0f, 0.3f);
    vcols[eStaticFillColor] = C4Vector(0.2f, 0.4f, 0.7f, 0.3f);
    vcols[eDynamicPartsColor] = C4Vector(1.0f, 1.0f, 0.0f, 0.8f);
    vcols[eStaticPartsColor] = C4Vector(0.0f, 0.7f, 0.5f, 0.9f);
    vcols[eDynamicEdgesColor] = C4Vector(0.7f, 0.5f, 0.0f, 0.75f);
    vcols[eStaticEdgesColor] = C4Vector(0.1f, 0.6f, 0.8f, 0.75f);
    vcols[eDynamicConvEdgesColor] = C4Vector(1.0f, 0.8f, 0.4f, 1.0f);
    vcols[eStaticConvEdgesColor] = C4Vector(0.4f, 0.9f, 1.0f, 1.0f);
    vcols[eDynamicTextColor] = C4Vector(1.0f, 1.0f, 0.0f, 0.8f);
    vcols[eStaticTextColor] = C4Vector(0.4f, 0.4f, 0.5f, 0.8f);
    vcols[eCOMPartsColor] = C4Vector(0.5f, 0.5f, 0.5f, 1.0f);
    vcols[ePositionPartsColor] = C4Vector(1.0f, 1.0f, 1.0f, 1.0f);
    vcols[eBoundsColor] = C4Vector(1.0f, 0.8f, 0.8f, 0.2f);
    vcols[eVelocitiesColor] = C4Vector(1.0f, 1.0f, 0.0f, 1.0f);
    vcols[eEffectMovingFillColor] = C4Vector(1.0f, 0.0f, 0.0f, 0.3f);
    vcols[eEffectStillFillColor] = C4Vector(0.2f, 0.4f, 0.7f, 0.3f);
    flags0.Clear(0x1000000);
}
}

namespace NRadEngine {
SPhBodyData::EInterfereMode SPhBodyData::InterfereMode() const { return (EInterfereMode)(flags0.flags[0] & 3); }
}

namespace NRadEngine {
SPhBodyData::EDistMode SPhBodyData::DistMode() const { return (EDistMode)(flags0.flags[0] >> 30); }
}

namespace NRadEngine {
int SPhBodyData::AttachToStream(CStream &s)
{
    RAD_RETURN_ON_ERROR(geo.AttachToStream(s));
    RAD_RETURN_ON_ERROR(s.Read(1, &name));
    RAD_RETURN_ON_ERROR(s.Read(1, &fx));
    RAD_RETURN_ON_ERROR(s.Read(1, &physicsmaterial));
    RAD_RETURN_ON_ERROR(s.Read(1, &flags0));
    RAD_RETURN_ON_ERROR(s.Read(1, &flags1));
    RAD_RETURN_ON_ERROR(s.Read(1, &flags2));
    RAD_RETURN_ON_ERROR(s.Read(1, &bodytype));
    RAD_RETURN_ON_ERROR(s.Read(1, &collmask));
    RAD_RETURN_ON_ERROR(s.Read(1, &fricmask));
    RAD_RETURN_ON_ERROR(s.Read(1, &eventmask));
    RAD_RETURN_ON_ERROR(s.Read(1, &bodyset));
    RAD_RETURN_ON_ERROR(s.Read(1, &bsettype));
    RAD_RETURN_ON_ERROR(s.Read(1, &bsetmask));
    RAD_RETURN_ON_ERROR(s.Read(1, &mass));
    RAD_RETURN_ON_ERROR(s.Read(1, &imass));
    RAD_RETURN_ON_ERROR(s.Read(1, &it));
    RAD_RETURN_ON_ERROR(s.Read(1, &iit));
    RAD_RETURN_ON_ERROR(s.Read(1, &bounciness));
    RAD_RETURN_ON_ERROR(s.Read(1, &density));
    RAD_RETURN_ON_ERROR(s.Read(1, &kforcefield));
    RAD_RETURN_ON_ERROR(s.Read(1, &kmomentum));
    RAD_RETURN_ON_ERROR(s.Read(1, &thickness));
    RAD_RETURN_ON_ERROR(s.Read(1, &rigidcol));
    RAD_RETURN_ON_ERROR(s.Read(1, &rigidimp));
    RAD_RETURN_ON_ERROR(s.Read(1, &compimp));
    RAD_RETURN_ON_ERROR(s.Read(1, &impk));
    RAD_RETURN_ON_ERROR(s.Read(1, &fork));
    RAD_RETURN_ON_ERROR(s.Read(1, &rigiditers));
    RAD_RETURN_ON_ERROR(s.Read(1, &ldamp));
    RAD_RETURN_ON_ERROR(s.Read(1, &rdamp));
    RAD_RETURN_ON_ERROR(s.Read(1, &ddamp));
    RAD_RETURN_ON_ERROR(s.Read(1, &scdamp));
    RAD_RETURN_ON_ERROR(s.Read(1, &dcdamp));
    RAD_RETURN_ON_ERROR(s.Read(1, &sfric));
    RAD_RETURN_ON_ERROR(s.Read(1, &dfric));
    RAD_RETURN_ON_ERROR(s.Read(1, &ffric));
    RAD_RETURN_ON_ERROR(s.Read(1, &priority));
    RAD_RETURN_ON_ERROR(s.Read(1, &motiont));
    RAD_RETURN_ON_ERROR(s.Read(1, &motiond));
    RAD_RETURN_ON_ERROR(s.Read(1, &sleept));
    RAD_RETURN_ON_ERROR(s.Read(1, &sleepd));
    RAD_RETURN_ON_ERROR(s.Read(1, &maxvisdelay));
    RAD_RETURN_ON_ERROR(s.Read(1, &airresist));
    RAD_RETURN_ON_ERROR(s.Read(1, &airfrict));
    RAD_RETURN_ON_ERROR(s.Read(1, &accmul));
    RAD_RETURN_ON_ERROR(s.Read(1, &avrecov));
    RAD_RETURN_ON_ERROR(s.Read(1, &avrecovmax));
    RAD_RETURN_ON_ERROR(s.Read(1, &maxsweptdist));
    RAD_RETURN_ON_ERROR(s.Read(1, &maxexpfactor));
    RAD_RETURN_ON_ERROR(s.Read(1, &impactvel));
    RAD_RETURN_ON_ERROR(s.Read(1, &impactdel));
    RAD_RETURN_ON_ERROR(s.Read(1, &visiblerange));
    RAD_RETURN_ON_ERROR(s.Read(1, &weakstrain));
    RAD_RETURN_ON_ERROR(s.Read(1, &earlystrain));
    RAD_RETURN_ON_ERROR(s.Read(1, &tetraradedge));
    RAD_RETURN_ON_ERROR(s.Read(1, &tetramaxvol));
    RAD_RETURN_ON_ERROR(s.Read(1, &compoundloadp));
    RAD_RETURN_ON_ERROR(s.Read(1, &compoundthreshold));
    RAD_RETURN_ON_ERROR(s.Read(1, &compoundmin));
    RAD_RETURN_ON_ERROR(s.Read(1, &compoundlim));
    RAD_RETURN_ON_ERROR(s.Read(1, &deformlow));
    RAD_RETURN_ON_ERROR(s.Read(1, &deformhigh));
    RAD_RETURN_ON_ERROR(s.Read(1, &deformmax));
    RAD_RETURN_ON_ERROR(s.Read(1, &deformsmooth));
    RAD_RETURN_ON_ERROR(s.Read(1, &deformiters));
    RAD_RETURN_ON_ERROR(s.Read(1, &warprecovery));
    RAD_RETURN_ON_ERROR(s.Read(1, &itershape));
    RAD_RETURN_ON_ERROR(s.Read(1, &iterdist));
    RAD_RETURN_ON_ERROR(s.Read(1, &iterlongrange));
    RAD_RETURN_ON_ERROR(s.Read(1, &iterpin));
    RAD_RETURN_ON_ERROR(s.Read(1, &iterskin));
    RAD_RETURN_ON_ERROR(s.Read(1, &iterselfcoll));
    RAD_RETURN_ON_ERROR(s.Read(1, &iterselfcollsub));
    RAD_RETURN_ON_ERROR(s.Read(1, &iterpress));
    RAD_RETURN_ON_ERROR(s.Read(1, &itertetras));
    RAD_RETURN_ON_ERROR(s.Read(1, &iterfields));
    RAD_RETURN_ON_ERROR(s.Read(1, &subiterfields));
    RAD_RETURN_ON_ERROR(s.Read(1, &kextrigid));
    RAD_RETURN_ON_ERROR(s.Read(1, &kintrigid));
    RAD_RETURN_ON_ERROR(s.Read(1, &kpolarize));
    RAD_RETURN_ON_ERROR(s.Read(1, &kselfcoll));
    RAD_RETURN_ON_ERROR(s.Read(1, &selfcollradius));
    RAD_RETURN_ON_ERROR(s.Read(1, &selfcollfric));
    RAD_RETURN_ON_ERROR(s.Read(1, &selfcollmax));
    RAD_RETURN_ON_ERROR(s.Read(1, &kpressure));
    RAD_RETURN_ON_ERROR(s.Read(1, &pressvol));
    RAD_RETURN_ON_ERROR(s.Read(1, &presscvg));
    RAD_RETURN_ON_ERROR(s.Read(1, &kshape));
    RAD_RETURN_ON_ERROR(s.Read(1, &kbend));
    RAD_RETURN_ON_ERROR(s.Read(1, &kextern));
    RAD_RETURN_ON_ERROR(s.Read(1, &kfem));
    RAD_RETURN_ON_ERROR(s.Read(1, &kjoint));
    RAD_RETURN_ON_ERROR(s.Read(1, &kpin));
    RAD_RETURN_ON_ERROR(s.Read(1, &kskin));
    RAD_RETURN_ON_ERROR(s.Read(1, &kfieldcoll));
    RAD_RETURN_ON_ERROR(s.Read(1, &kfieldedge));
    RAD_RETURN_ON_ERROR(s.Read(1, &stretchpct));
    RAD_RETURN_ON_ERROR(s.Read(1, &compresspct));
    RAD_RETURN_ON_ERROR(s.Read(1, &kdistlongrange));
    RAD_RETURN_ON_ERROR(s.Read(1, &longrangepp));
    RAD_RETURN_ON_ERROR(s.Read(1, &skindist));
    RAD_RETURN_ON_ERROR(s.Read(1, &skindamp));
    RAD_RETURN_ON_ERROR(s.Read(1, &lodnear));
    RAD_RETURN_ON_ERROR(s.Read(1, &lodfar));
    RAD_RETURN_ON_ERROR(s.Read(1, &skinradcl));
    RAD_RETURN_ON_ERROR(s.Read(1, &skindampcl));
    RAD_RETURN_ON_ERROR(s.Read(1, &skinbackcl));
    RAD_RETURN_ON_ERROR(s.Read(1, &skinfrontcl));
    RAD_RETURN_ON_ERROR(s.Read(1, &iters));
    RAD_RETURN_ON_ERROR(s.Read(1, &timescale));
    RAD_RETURN_ON_ERROR(s.Read(1, &ksubstep));
    RAD_RETURN_ON_ERROR(s.Read(1, &residx));
    RAD_RETURN_ON_ERROR(s.Read(1, &bodyxformidx));
    RAD_RETURN_ON_ERROR(s.Read(1, &partxformidx));
    RAD_RETURN_ON_ERROR(s.Read(1, &bonecount));
    for (unsigned __int64 i = 0; i < 16; ++i)
        RAD_RETURN_ON_ERROR(s.Read(1, &vcols[i]));
    return 0;
}
}

namespace NRadEngine {
SPhBodyInstData::SPhBodyInstData() : transform(C3Vector(0.0f), CQuaternion(), 1.0f), velocity(0.0f), axis(0.0f) {
    Reset();
}
}

namespace NRadEngine {
inline int SPhBodyInstData::AttachToStream(CStream &s) {
    RAD_RETURN_ON_ERROR(s.Read(sizeof(transform), (char *)&transform, 1));
    RAD_RETURN_ON_ERROR(s.Read(1, &velocity));
    RAD_RETURN_ON_ERROR(s.Read(1, &axis));
    RAD_RETURN_ON_ERROR(s.Read(1, &angularvelocity));
    return 0;
}
int SPhBodyPackage::AttachToStream(CStream &s) {
    RAD_RETURN_ON_ERROR(data.AttachToStream(s));
    RAD_RETURN_ON_ERROR(inst.AttachToStream(s));
    RAD_RETURN_ON_ERROR(s.SetPos(CStream::eFromCurrent, sizeof(pad)));
    return 0;
}
}

namespace NRadEngine {
SPhSkeletonData::SPhSkeletonData()
    : joints(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , clusters(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , updateorder(CMemParmsT<unsigned __int64>(0, 32, CMemoryContext::CurrentPtr()))
    , type(0)
    , pad(0) {}
}

namespace NRadEngine {
void SPhSkeletonData::Reset()
{
    joints.Reset();
    clusters.Reset();
    updateorder.Reset();
}
}

namespace NRadEngine {
int SPhSkeletonData::AttachToStream(CStream &s)
{
    RAD_RETURN_ON_ERROR(joints.AttachToStream(s));
    RAD_RETURN_ON_ERROR(clusters.AttachToStream(s));
    RAD_RETURN_ON_ERROR(updateorder.AttachToStream(s));
    RAD_RETURN_ON_ERROR(s.Read(1, &type));
    return s.Read(1, &pad);
}
}

namespace NRadEngine {
SPhPinConstraintData::SAttachment::SAttachment()
    : idx(0xffffffff), first(0xffffffff), count(0), pad(0),
      offsets(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr())),
      stoffsets(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr())) {}
}

namespace NRadEngine {
inline void SPhPinConstraintData::SAttachment::Reset()
{
    offsets.Reset();
    stoffsets.Reset();
}
}

namespace NRadEngine {
int SPhPinConstraintData::SAttachment::AttachToStream(CStream &s)
{
    RAD_RETURN_ON_ERROR(s.Read(1, &idx));
    RAD_RETURN_ON_ERROR(s.Read(1, &first));
    RAD_RETURN_ON_ERROR(s.Read(1, &count));
    RAD_RETURN_ON_ERROR(s.Read(1, &pad));
    RAD_RETURN_ON_ERROR(offsets.AttachToStream(s));
    RAD_RETURN_ON_ERROR(stoffsets.AttachToStream(s));
    return 0;
}
}

namespace NRadEngine {
SPhPinConstraintData::SPhPinConstraintData()
    : flags(0), k(1.0f), name(kEmptySymbol), com(0.0f), breakingvel(0.0f), strainstart(0.0f), strainthreshold(0.0f) {}
}

namespace NRadEngine {
inline void SPhPinConstraintData::Reset()
{
    child.Reset();
    parent.Reset();
}
}

namespace NRadEngine {
int SPhPinConstraintData::AttachToStream(CStream &s)
{
    RAD_RETURN_ON_ERROR(s.Read(1, &flags));
    RAD_RETURN_ON_ERROR(s.Read(1, &k));
    RAD_RETURN_ON_ERROR(s.Read(1, &name));
    RAD_RETURN_ON_ERROR(child.AttachToStream(s));
    RAD_RETURN_ON_ERROR(parent.AttachToStream(s));
    RAD_RETURN_ON_ERROR(s.Read(1, &com));
    RAD_RETURN_ON_ERROR(s.Read(1, &breakingvel));
    RAD_RETURN_ON_ERROR(s.Read(1, &strainstart));
    return s.Read(1, &strainthreshold);
}
}

namespace NRadEngine {
SPhCompoundData::SPhCompoundData()
    : flags(0)
{
    Reset();
}
}

namespace NRadEngine {
void SPhCompoundData::Reset() {
    name = kEmptySymbol;
    fx = kEmptySymbol;
    flags = CFlagsT<unsigned int, 1>(0x48);
    detallp = 0.0f;
    connradius = 0.01f;
    connthreshold = 1.0f;
    shapek = 1.0f;
    loadp = 0.0f;
    threshold = 1.0f;
    strainmin = 0.999999f;
    strainlim = 1.0f;
    contidx = 0xffffffff;
    proxidx = 0xffffffff;
    residx = 0xffffffff;
    bodies.Reset();
    compounds.Reset();
    parts.Reset();
    ranges.Reset();
}
}

namespace NRadEngine {
int SPhCompoundData::AttachToStream(CStream &s)
{
    RAD_RETURN_ON_ERROR(s.Read(1, &name));
    RAD_RETURN_ON_ERROR(s.Read(1, &fx));
    RAD_RETURN_ON_ERROR(s.Read(1, &flags));
    RAD_RETURN_ON_ERROR(s.Read(1, &detallp));
    RAD_RETURN_ON_ERROR(s.Read(1, &connradius));
    RAD_RETURN_ON_ERROR(s.Read(1, &connthreshold));
    RAD_RETURN_ON_ERROR(s.Read(1, &shapek));
    RAD_RETURN_ON_ERROR(s.Read(1, &loadp));
    RAD_RETURN_ON_ERROR(s.Read(1, &threshold));
    RAD_RETURN_ON_ERROR(s.Read(1, &strainmin));
    RAD_RETURN_ON_ERROR(s.Read(1, &strainlim));
    RAD_RETURN_ON_ERROR(s.Read(1, &contidx));
    RAD_RETURN_ON_ERROR(s.Read(1, &proxidx));
    RAD_RETURN_ON_ERROR(s.Read(1, &residx));
    RAD_RETURN_ON_ERROR(bodies.AttachToStream(s));
    RAD_RETURN_ON_ERROR(compounds.AttachToStream(s));
    RAD_RETURN_ON_ERROR(parts.AttachToStream(s));
    RAD_RETURN_ON_ERROR(ranges.AttachToStream(s));
    return 0;
}
}

namespace NRadEngine {
SPhApplyForceData::SPhApplyForceData()
    : from(C3Vector::zero, 0.0f), to(C3Vector::zero, 0.0f), fstrength(0.0f), fdecay(2.0f), felapseds(0.034f), fpertang(0.0f), lin(0.0f, 0.0f, 0.0f), lstrength(0.05f, 1.5f), lpertang(1.2f),
      fieldtype(0), fieldmask(0), setfieldtype(0), setfieldmask(0), fieldset(0), flags(0xe), cellc_(0.0f, 0.0f, 0.0f), pad_(0) {}
}

namespace NRadEngine {
CPhData::CPhData() {
    Reset();
}
}

namespace NRadEngine {
CPhData::~CPhData() {
    Reset();
}
}

namespace NRadEngine {

void CPhData::Reset()
{
    bonecount = 0;
    fromlevel = 0;
    luascript = kEmptySymbol;
    for (unsigned __int64 i = 0; i < bodies.Used(); ++i)
        CMemory::Destruct(bodies.GetEntry(i));
    for (unsigned __int64 i = 0; i < skeletons.Used(); ++i)
        skeletons[i].Reset();
    for (unsigned __int64 i = 0; i < pinconstraints.Used(); ++i)
        pinconstraints[i].Reset();
    for (unsigned __int64 i = 0; i < compounds.Used(); ++i)
        compounds[i].Reset();
    bodies.Reset();
    events.Reset();
    scripts.Reset();
    assets.Reset();
    eventshapes.Reset();
    skeletons.Reset();
    pinconstraints.Reset();
    compounds.Reset();
    fields.Reset();
}
}

unsigned int NRadEngine::CPhData::BoneCount() const { return bonecount; }

namespace NRadEngine {
const unsigned int SPhJointData::kNone = 0xffffffff;
const unsigned int SPhJointData::kWorld = 0xfffffffe;
}

const ::NRadEngine::CTable<::NRadEngine::SPhBodyPackage> & NRadEngine::CPhData::Bodies() const { return bodies; }

const ::NRadEngine::CTable<::NRadEngine::SPhEventData> & NRadEngine::CPhData::Events() const { return events; }
const ::NRadEngine::CTable<::NRadEngine::SPhScriptData> & NRadEngine::CPhData::Scripts() const { return scripts; }
const ::NRadEngine::CTable<::NRadEngine::CAssetID> & NRadEngine::CPhData::Assets() const { return assets; }

const ::NRadEngine::CTable<::NRadEngine::SPhEventShapeData> & NRadEngine::CPhData::EventShapes() const { return eventshapes; }

const ::NRadEngine::CTable<::NRadEngine::SPhSkeletonData> & NRadEngine::CPhData::Skeletons() const { return skeletons; }

const ::NRadEngine::CTable<::NRadEngine::SPhPinConstraintData> & NRadEngine::CPhData::PinConstraints() const { return pinconstraints; }

const ::NRadEngine::CTable<::NRadEngine::SPhCompoundData> & NRadEngine::CPhData::Compounds() const { return compounds; }

const ::NRadEngine::CTable<::NRadEngine::SPhForceFieldData> & NRadEngine::CPhData::Fields() const { return fields; }

namespace NRadEngine {
int CPhData::AttachToStream(CStream &s)
{
    RAD_RETURN_ON_ERROR(NRadEngine::AttachToStream(s, bonecount, 0));
    RAD_RETURN_ON_ERROR(NRadEngine::AttachToStream(s, fromlevel, 0));
    RAD_RETURN_ON_ERROR(NRadEngine::AttachToStream(s, luascript, 0));
    RAD_RETURN_ON_ERROR(NRadEngine::AttachToStream(s, zone, 0));
    unsigned int numbodies = 0;
    RAD_RETURN_ON_ERROR(s.Read(sizeof(numbodies), (char *)&numbodies, 1));
    bodies.Grow((const SPhBodyPackage *)0, numbodies);
    for (unsigned __int64 idx = 0; idx < numbodies; ++idx) {
        CMemory::Construct<SPhBodyPackage>(bodies.GetEntry(idx));
        RAD_RETURN_ON_ERROR(bodies[idx].AttachToStream(s));
    }
    RAD_RETURN_ON_ERROR(events.AttachToStream(s));
    RAD_RETURN_ON_ERROR(scripts.AttachToStream(s));
    RAD_RETURN_ON_ERROR(assets.AttachToStream(s));
    RAD_RETURN_ON_ERROR(eventshapes.AttachToStream(s));
    unsigned int numskel = 0;
    RAD_RETURN_ON_ERROR(s.Read(sizeof(numskel), (char *)&numskel, 1));
    skeletons.Grow((const SPhSkeletonData *)0, numskel);
    for (unsigned __int64 idx = 0; idx < numskel; ++idx) {
        CMemory::Construct<SPhSkeletonData>(skeletons.GetEntry(idx));
        RAD_RETURN_ON_ERROR(skeletons[idx].AttachToStream(s));
    }
    unsigned int numpins = 0;
    RAD_RETURN_ON_ERROR(s.Read(sizeof(numpins), (char *)&numpins, 1));
    pinconstraints.Grow((const SPhPinConstraintData *)0, numpins);
    for (unsigned __int64 idx = 0; idx < numpins; ++idx) {
        CMemory::Construct<SPhPinConstraintData>(pinconstraints.GetEntry(idx));
        RAD_RETURN_ON_ERROR(pinconstraints[idx].AttachToStream(s));
    }
    unsigned int numcomp = 0;
    RAD_RETURN_ON_ERROR(s.Read(sizeof(numcomp), (char *)&numcomp, 1));
    compounds.Grow((const SPhCompoundData *)0, numcomp);
    for (unsigned __int64 idx = 0; idx < numcomp; ++idx) {
        CMemory::Construct<SPhCompoundData>(compounds.GetEntry(idx));
        RAD_RETURN_ON_ERROR(compounds[idx].AttachToStream(s));
    }
    RAD_RETURN_ON_ERROR(fields.AttachToStream(s));
    return 0;
}
}

namespace NRadEngine {
const char *SPhJointData::kParentSuffix = ".parent";
const char *SPhJointData::kChildSuffix = ".child";
}

namespace NRadEngine {
int SPhBodyData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, geo, RAD_SYM("geo")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, fx, RAD_SYM("fx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, physicsmaterial, RAD_SYM("physicsmaterial")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, flags0, RAD_SYM("flags0")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, flags1, RAD_SYM("flags1")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, flags2, RAD_SYM("flags2")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bodytype, RAD_SYM("bodytype")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, collmask, RAD_SYM("collmask")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, fricmask, RAD_SYM("fricmask")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, eventmask, RAD_SYM("eventmask")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bodyset, RAD_SYM("bodyset")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bsettype, RAD_SYM("bsettype")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bsetmask, RAD_SYM("bsetmask")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, mass, RAD_SYM("mass")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, imass, RAD_SYM("imass")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, it, RAD_SYM("it")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, iit, RAD_SYM("iit")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bounciness, RAD_SYM("bounciness")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, density, RAD_SYM("density")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, kforcefield, RAD_SYM("kforcefield")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, kmomentum, RAD_SYM("kmomentum")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, thickness, RAD_SYM("thickness")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, rigidcol, RAD_SYM("rigidcol")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, rigidimp, RAD_SYM("rigidimp")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, compimp, RAD_SYM("compimp")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, impk, RAD_SYM("impk")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, fork, RAD_SYM("fork")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, rigiditers, RAD_SYM("rigiditers")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, ldamp, RAD_SYM("ldamp")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, rdamp, RAD_SYM("rdamp")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, ddamp, RAD_SYM("ddamp")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, scdamp, RAD_SYM("scdamp")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, dcdamp, RAD_SYM("dcdamp")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, sfric, RAD_SYM("sfric")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, dfric, RAD_SYM("dfric")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, ffric, RAD_SYM("ffric")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, priority, RAD_SYM("priority")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, motiont, RAD_SYM("motiont")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, motiond, RAD_SYM("motiond")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, sleept, RAD_SYM("sleept")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, sleepd, RAD_SYM("sleepd")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, maxvisdelay, RAD_SYM("maxvisdelay")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, airresist, RAD_SYM("airresist")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, airfrict, RAD_SYM("airfrict")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, accmul, RAD_SYM("accmul")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, avrecov, RAD_SYM("avrecov")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, avrecovmax, RAD_SYM("avrecovmax")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, maxsweptdist, RAD_SYM("maxsweptdist")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, maxexpfactor, RAD_SYM("maxexpfactor")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, impactvel, RAD_SYM("impactvel")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, impactdel, RAD_SYM("impactdel")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, visiblerange, RAD_SYM("visiblerange")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, weakstrain, RAD_SYM("weakstrain")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, earlystrain, RAD_SYM("earlystrain")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, tetraradedge, RAD_SYM("tetraradedge")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, tetramaxvol, RAD_SYM("tetramaxvol")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, compoundloadp, RAD_SYM("compoundloadp")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, compoundthreshold, RAD_SYM("compoundthreshold")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, compoundmin, RAD_SYM("compoundmin")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, compoundlim, RAD_SYM("compoundlim")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, deformlow, RAD_SYM("deformlow")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, deformhigh, RAD_SYM("deformhigh")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, deformmax, RAD_SYM("deformmax")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, deformsmooth, RAD_SYM("deformsmooth")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, deformiters, RAD_SYM("deformiters")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, warprecovery, RAD_SYM("warprecovery")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, itershape, RAD_SYM("itershape")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, iterdist, RAD_SYM("iterdist")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, iterlongrange, RAD_SYM("iterlongrange")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, iterpin, RAD_SYM("iterpin")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, iterskin, RAD_SYM("iterskin")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, iterselfcoll, RAD_SYM("iterselfcoll")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, iterselfcollsub, RAD_SYM("iterselfcollsub")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, iterpress, RAD_SYM("iterpress")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, itertetras, RAD_SYM("itertetras")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, iterfields, RAD_SYM("iterfields")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, subiterfields, RAD_SYM("subiterfields")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, kextrigid, RAD_SYM("kextrigid")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, kintrigid, RAD_SYM("kintrigid")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, kpolarize, RAD_SYM("kpolarize")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, kselfcoll, RAD_SYM("kselfcoll")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, selfcollradius, RAD_SYM("selfcollradius")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, selfcollfric, RAD_SYM("selfcollfric")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, selfcollmax, RAD_SYM("selfcollmax")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, kpressure, RAD_SYM("kpressure")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, pressvol, RAD_SYM("pressvol")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, presscvg, RAD_SYM("presscvg")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, kshape, RAD_SYM("kshape")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, kbend, RAD_SYM("kbend")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, kextern, RAD_SYM("kextern")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, kfem, RAD_SYM("kfem")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, kjoint, RAD_SYM("kjoint")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, kpin, RAD_SYM("kpin")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, kskin, RAD_SYM("kskin")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, kfieldcoll, RAD_SYM("kfieldcoll")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, kfieldedge, RAD_SYM("kfieldedge")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, stretchpct, RAD_SYM("stretchpct")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, compresspct, RAD_SYM("compresspct")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, kdistlongrange, RAD_SYM("kdistlongrange")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, longrangepp, RAD_SYM("longrangepp")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, skindist, RAD_SYM("skindist")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, skindamp, RAD_SYM("skindamp")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, lodnear, RAD_SYM("lodnear")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, lodfar, RAD_SYM("lodfar")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, skinradcl, RAD_SYM("skinradcl")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, skindampcl, RAD_SYM("skindampcl")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, skinbackcl, RAD_SYM("skinbackcl")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, skinfrontcl, RAD_SYM("skinfrontcl")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, iters, RAD_SYM("iters")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, timescale, RAD_SYM("timescale")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, ksubstep, RAD_SYM("ksubstep")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, residx, RAD_SYM("residx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bodyxformidx, RAD_SYM("bodyxformidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, partxformidx, RAD_SYM("partxformidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bonecount, RAD_SYM("bonecount")));
    for (unsigned int i = 0; i < sizeof(vcols) / sizeof(vcols[0]); ++i)
        RAD_RETURN_ON_ERROR(SerializeItem(s, vcols[i], RAD_SYM("vcols[i]")));
    return 0;
}
int SPhBodyInstData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, transform, RAD_SYM("transform")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, velocity, RAD_SYM("velocity")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, axis, RAD_SYM("axis")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, angularvelocity, RAD_SYM("angularvelocity")));
    return 0;
}
int SPhBodyPackage::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, data, RAD_SYM("data")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, inst, RAD_SYM("inst")));
    RAD_RETURN_ON_ERROR(SerializePad(s, pad, "pad", __FILE__, __LINE__));
    return 0;
}
int SPhEventShapeData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, orientation, RAD_SYM("orientation")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, position, RAD_SYM("position")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, scale, RAD_SYM("scale")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, shape, RAD_SYM("shape")));
    RAD_RETURN_ON_ERROR(SerializePad(s, pad_, "pad_", __FILE__, __LINE__));
    return 0;
}
int SPhEventData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, eventid, RAD_SYM("eventid")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, eventtypeflags, RAD_SYM("eventtypeflags")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, numshapes, RAD_SYM("numshapes")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, firstshapeidx, RAD_SYM("firstshapeidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, propidx, RAD_SYM("propidx")));
    RAD_RETURN_ON_ERROR(SerializePad(s, pad0_, "pad0_", __FILE__, __LINE__));
    RAD_RETURN_ON_ERROR(SerializePad(s, pad1_, "pad1_", __FILE__, __LINE__));
    return 0;
}
int SPhScriptData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, nodeid, RAD_SYM("nodeid")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, flags, RAD_SYM("flags")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, atmevent, RAD_SYM("atmevent")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, atmpri, RAD_SYM("atmpri")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, atmfirstvol, RAD_SYM("atmfirstvol")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, atmvolcount, RAD_SYM("atmvolcount")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, airdensity, RAD_SYM("airdensity")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, airturb, RAD_SYM("airturb")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, windspeed, RAD_SYM("windspeed")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, winddir, RAD_SYM("winddir")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, windhdev, RAD_SYM("windhdev")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, windvdev, RAD_SYM("windvdev")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, windstr, RAD_SYM("windstr")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, windagt, RAD_SYM("windagt")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, waterlevel, RAD_SYM("waterlevel")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, waterdensity, RAD_SYM("waterdensity")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, waterturb, RAD_SYM("waterturb")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, shevent, RAD_SYM("shevent")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, shactv, RAD_SYM("shactv")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, shrng, RAD_SYM("shrng")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, shstr, RAD_SYM("shstr")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, shagitate, RAD_SYM("shagitate")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, spawnevent, RAD_SYM("spawnevent")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, firstasset, RAD_SYM("firstasset")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, assetcount, RAD_SYM("assetcount")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, firstspawnvol, RAD_SYM("firstspawnvol")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, spawnvolcount, RAD_SYM("spawnvolcount")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, spawnrate, RAD_SYM("spawnrate")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, maxalive, RAD_SYM("maxalive")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, duration, RAD_SYM("duration")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, velmin, RAD_SYM("velmin")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, velmax, RAD_SYM("velmax")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, angmin, RAD_SYM("angmin")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, angmax, RAD_SYM("angmax")));
    return 0;
}
int SPhClusterData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, bodyidx, RAD_SYM("bodyidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, firstbind, RAD_SYM("firstbind")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bindcount, RAD_SYM("bindcount")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, com, RAD_SYM("com")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, offset, RAD_SYM("offset")));
    return 0;
}
int SPhJointData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, parentidx, RAD_SYM("parentidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, overrideidx, RAD_SYM("overrideidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, driveridx, RAD_SYM("driveridx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, proxyidx, RAD_SYM("proxyidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, firstcluster, RAD_SYM("firstcluster")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, clustercount, RAD_SYM("clustercount")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, world, RAD_SYM("world")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, local, RAD_SYM("local")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, circles, RAD_SYM("circles")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, pegs, RAD_SYM("pegs")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, angles, RAD_SYM("angles")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, sfric, RAD_SYM("sfric")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, dfric, RAD_SYM("dfric")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, kbind, RAD_SYM("kbind")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, kt, RAD_SYM("kt")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, kr, RAD_SYM("kr")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, ks, RAD_SYM("ks")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, breakingvel, RAD_SYM("breakingvel")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, iterations, RAD_SYM("iterations")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, flags, RAD_SYM("flags")));
    return 0;
}
int SPhSkeletonData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, joints, RAD_SYM("joints")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, clusters, RAD_SYM("clusters")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, updateorder, RAD_SYM("updateorder")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, type, RAD_SYM("type")));
    RAD_RETURN_ON_ERROR(SerializePad(s, pad, "pad", __FILE__, __LINE__));
    return 0;
}
int SPhPinConstraintData::SAttachment::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, idx, RAD_SYM("idx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, first, RAD_SYM("first")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, count, RAD_SYM("count")));
    RAD_RETURN_ON_ERROR(SerializePad(s, pad, "pad", __FILE__, __LINE__));
    RAD_RETURN_ON_ERROR(SerializeItem(s, offsets, RAD_SYM("offsets")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, stoffsets, RAD_SYM("stoffsets")));
    return 0;
}
int SPhPinConstraintData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, flags, RAD_SYM("flags")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, k, RAD_SYM("k")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, child, RAD_SYM("child")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, parent, RAD_SYM("parent")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, com, RAD_SYM("com")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, breakingvel, RAD_SYM("breakingvel")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, strainstart, RAD_SYM("strainstart")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, strainthreshold, RAD_SYM("strainthreshold")));
    return 0;
}
int SPhCompoundData::SPartRef::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, body, RAD_SYM("body")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, part, RAD_SYM("part")));
    return 0;
}
int SPhCompoundData::SPartRange::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, start, RAD_SYM("start")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, count, RAD_SYM("count")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, qqinv, RAD_SYM("qqinv")));
    return 0;
}
int SPhCompoundData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, fx, RAD_SYM("fx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, flags, RAD_SYM("flags")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, detallp, RAD_SYM("detallp")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, connradius, RAD_SYM("connradius")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, connthreshold, RAD_SYM("connthreshold")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, shapek, RAD_SYM("shapek")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, loadp, RAD_SYM("loadp")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, threshold, RAD_SYM("threshold")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, strainmin, RAD_SYM("strainmin")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, strainlim, RAD_SYM("strainlim")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, contidx, RAD_SYM("contidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, proxidx, RAD_SYM("proxidx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, residx, RAD_SYM("residx")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, bodies, RAD_SYM("bodies")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, compounds, RAD_SYM("compounds")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, parts, RAD_SYM("parts")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, ranges, RAD_SYM("ranges")));
    return 0;
}
int SPhApplyForceData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, from, RAD_SYM("from")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, to, RAD_SYM("to")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, fstrength, RAD_SYM("fstrength")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, fdecay, RAD_SYM("fdecay")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, felapseds, RAD_SYM("felapseds")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, fpertang, RAD_SYM("fpertang")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, lin, RAD_SYM("lin")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, lstrength, RAD_SYM("lstrength")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, lpertang, RAD_SYM("lpertang")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, fieldtype, RAD_SYM("fieldtype")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, fieldmask, RAD_SYM("fieldmask")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, setfieldtype, RAD_SYM("setfieldtype")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, setfieldmask, RAD_SYM("setfieldmask")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, fieldset, RAD_SYM("fieldset")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, flags, RAD_SYM("flags")));
    RAD_RETURN_ON_ERROR(SerializePadSize(s, sizeof(cellc_), &cellc_, __FILE__, __LINE__));
    RAD_RETURN_ON_ERROR(SerializePadSize(s, sizeof(pad_), &pad_, __FILE__, __LINE__));
    return 0;
}
int SPhForceFieldData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, data, RAD_SYM("data")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, name, RAD_SYM("name")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, localfrom, RAD_SYM("localfrom")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, localto, RAD_SYM("localto")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, owneridxfrom, RAD_SYM("owneridxfrom")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, owneridxto, RAD_SYM("owneridxto")));
    return 0;
}
int SPhZoneData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, size, RAD_SYM("size")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, boundscellsize, RAD_SYM("BoundsCellSize")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, featurescellsize, RAD_SYM("FeaturesCellSize")));
    RAD_RETURN_ON_ERROR(SerializePad(s, pad_, "pad_", __FILE__, __LINE__));
    return 0;
}
}

#ifndef LEQ_ANDROID  // the PC linker dropped it: no user, and it calls functions that src/ does not have
namespace NRadEngine {
int CPhData::Serialize(CSerializer &s) {
    RAD_RETURN_ON_ERROR(SerializeItem(s, bonecount, RAD_SYM("bonecount")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, fromlevel, RAD_SYM("fromlevel")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, luascript, RAD_SYM("luascript")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, zone, RAD_SYM("zone")));
    unsigned int numbodies = 0;
    if (s.SerializeMode() == 1)
        numbodies = (unsigned int)bodies.Used();
    RAD_RETURN_ON_ERROR(SerializeItem(s, numbodies, RAD_SYM("numbodies")));
    if (s.SerializeMode() == 0) {
        bodies.Grow((const SPhBodyPackage *)0, numbodies);
        for (unsigned __int64 idx = 0; idx < numbodies; ++idx)
            CMemory::Construct<SPhBodyPackage>(bodies.GetEntry(idx));
    }
    for (unsigned __int64 idx = 0; idx < numbodies; ++idx)
        RAD_RETURN_ON_ERROR(SerializeItem(s, bodies[idx], RAD_SYM("bodies[idx]")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, events, RAD_SYM("events")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, scripts, RAD_SYM("scripts")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, assets, RAD_SYM("assets")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, eventshapes, RAD_SYM("eventshapes")));
    unsigned int numskel = 0;
    if (s.SerializeMode() == 1)
        numskel = (unsigned int)skeletons.Used();
    RAD_RETURN_ON_ERROR(SerializeItem(s, numskel, RAD_SYM("numskel")));
    if (s.SerializeMode() == 0) {
        skeletons.Grow((const SPhSkeletonData *)0, numskel);
        for (unsigned __int64 idx = 0; idx < numskel; ++idx)
            CMemory::Construct<SPhSkeletonData>(skeletons.GetEntry(idx));
    }
    for (unsigned __int64 idx = 0; idx < numskel; ++idx)
        RAD_RETURN_ON_ERROR(SerializeItem(s, skeletons[idx], RAD_SYM("skeletons[idx]")));
    unsigned int numpins = 0;
    if (s.SerializeMode() == 1)
        numpins = (unsigned int)pinconstraints.Used();
    RAD_RETURN_ON_ERROR(SerializeItem(s, numpins, RAD_SYM("numpins")));
    if (s.SerializeMode() == 0) {
        pinconstraints.Grow((const SPhPinConstraintData *)0, numpins);
        for (unsigned __int64 idx = 0; idx < numpins; ++idx)
            CMemory::Construct<SPhPinConstraintData>(pinconstraints.GetEntry(idx));
    }
    for (unsigned __int64 idx = 0; idx < numpins; ++idx)
        RAD_RETURN_ON_ERROR(SerializeItem(s, pinconstraints[idx], RAD_SYM("pinconstraints[idx]")));
    unsigned int numcomp = 0;
    if (s.SerializeMode() == 1)
        numcomp = (unsigned int)compounds.Used();
    RAD_RETURN_ON_ERROR(SerializeItem(s, numcomp, RAD_SYM("numcomp")));
    if (s.SerializeMode() == 0) {
        compounds.Grow((const SPhCompoundData *)0, numcomp);
        for (unsigned __int64 idx = 0; idx < numcomp; ++idx)
            CMemory::Construct<SPhCompoundData>(compounds.GetEntry(idx));
    }
    for (unsigned __int64 idx = 0; idx < numcomp; ++idx)
        RAD_RETURN_ON_ERROR(SerializeItem(s, compounds[idx], RAD_SYM("compounds[idx]")));
    RAD_RETURN_ON_ERROR(SerializeItem(s, fields, RAD_SYM("fields")));
    return 0;
}
}
#endif
