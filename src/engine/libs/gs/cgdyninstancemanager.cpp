#ifdef LEQ_ANDROID
#include "leq_lod.h"
#endif
#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/c44matrix.h"
#include "engine/libs/numerics/c4ivector.h"
#include "engine/libs/numerics/c4vector.h"
#include "engine/libs/numerics/halfvectors.h"
#include <stddef.h>
#include "numerics/cbox.h"
#include "gs/cgdyninstancemanager.h"
#ifdef LEQ_ANDROID
#include "leq_simplify.h"
#endif
#include "essentials/csymbol64.h"
#include "gs/cglevelcache.h"
#include "numerics/cmath.h"
#include "gs/cgvisibility.h"
#include "numerics/c44matrix.h"
#include "gs/cgrenderer.h"
#include "error/cerrmsg.h"
#include "threading/cspinlocker.h"
#include "engine/libs/gs/cgdynamicinstanceinstance.h"
#include "engine/libs/gs/cgdynamicinstanceresource.h"
#include "engine/libs/gs/cgdyninstancerenderer.h"
#include "engine/libs/numerics/csphere.h"
#include "engine/libs/numerics/ctransf.h"
#include "engine/libs/essentials/safecast.h"
#include "gs/cgcomputebarrier.h"
#include "gs/cgmesh.h"
#include "gs/cgrawinterface.h"
#include "gs/cgsurfacemanager.h"
#include "gs/cgstandaloneshader.h"
#include "gs/cgmeshlistresource.h"
#include "gs/data/cgmeshlistdata.h"
#include "gs/data/cgrenderparams.h"
#include "gs/cgrenderconfig.h"
#include "essentials/safecast.h"
#include "essentials/callocatorselect.h"
#include "essentials/cmemorycontext.h"
#include "error/errormacros.h"
#include "simd/intrin.h"
#include "multicore/ctaskkernel.h"
#include "multicore/ctaskscheduler.h"
#include "threading/cthreaddata.h"
#include <float.h>
#include "gs/cgscene.h"
#include "gs/cgreflectionprobes.h"
#include "gs/cfrustumculler.h"
#include "archive/carchive.h"
#include "gs/cgengineresources.h"
#include "gs/cglightmaps.h"
#include "gs/cgdrawdataset.h"
#include "gs/cgbuffer.h"
#include "gs/cgrenderuniformscontext.h"
#include "gs/compute/cgcomputelighting.h"
#include "containers/cfixedtable.h"
namespace NRadEngine { class CGDynInstanceManager; }
namespace NRadEngine { class CSphere; }
namespace NRadEngine {
struct SInstanceGIConstants {
public:
    ::NRadEngine::C44Matrix k_irradiancemtx[32];
    ::NRadEngine::C4Vector k_irradiancehalfdims[32];
    ::NRadEngine::C4iVector k_irradiancevolindices[32];
    unsigned int k_shadowbakemask;
    unsigned int k_numirradiancetextures;
    unsigned int k_inputcount;
    unsigned int k_passidx;
};
}
static_assert(sizeof(::NRadEngine::SInstanceGIConstants) == 3088, "sizeof NRadEngine::SInstanceGIConstants");
static_assert(offsetof(::NRadEngine::SInstanceGIConstants, k_irradiancemtx) == 0, "offsetof NRadEngine::SInstanceGIConstants::k_irradiancemtx");
static_assert(offsetof(::NRadEngine::SInstanceGIConstants, k_irradiancehalfdims) == 2048, "offsetof NRadEngine::SInstanceGIConstants::k_irradiancehalfdims");
static_assert(offsetof(::NRadEngine::SInstanceGIConstants, k_irradiancevolindices) == 2560, "offsetof NRadEngine::SInstanceGIConstants::k_irradiancevolindices");
static_assert(offsetof(::NRadEngine::SInstanceGIConstants, k_shadowbakemask) == 3072, "offsetof NRadEngine::SInstanceGIConstants::k_shadowbakemask");
static_assert(offsetof(::NRadEngine::SInstanceGIConstants, k_numirradiancetextures) == 3076, "offsetof NRadEngine::SInstanceGIConstants::k_numirradiancetextures");
static_assert(offsetof(::NRadEngine::SInstanceGIConstants, k_inputcount) == 3080, "offsetof NRadEngine::SInstanceGIConstants::k_inputcount");
static_assert(offsetof(::NRadEngine::SInstanceGIConstants, k_passidx) == 3084, "offsetof NRadEngine::SInstanceGIConstants::k_passidx");
namespace NRadEngine {
struct SVisConstants {
public:
    ::NRadEngine::C44Matrix k_viewmtx;
    ::NRadEngine::C4Vector k_frustumplanes[6];
    ::NRadEngine::C3Vector k_campos;
    unsigned int k_numthreads;
    unsigned int k_visidx;
    unsigned int k_vpidx;
    unsigned int k_numvisbuffers;
    unsigned int k_numviewports;
    unsigned int k_numregions;
    unsigned int k_visvpmask;
};
}
static_assert(sizeof(::NRadEngine::SVisConstants) == 200, "sizeof NRadEngine::SVisConstants");
static_assert(offsetof(::NRadEngine::SVisConstants, k_viewmtx) == 0, "offsetof NRadEngine::SVisConstants::k_viewmtx");
static_assert(offsetof(::NRadEngine::SVisConstants, k_frustumplanes) == 64, "offsetof NRadEngine::SVisConstants::k_frustumplanes");
static_assert(offsetof(::NRadEngine::SVisConstants, k_campos) == 160, "offsetof NRadEngine::SVisConstants::k_campos");
static_assert(offsetof(::NRadEngine::SVisConstants, k_numthreads) == 172, "offsetof NRadEngine::SVisConstants::k_numthreads");
static_assert(offsetof(::NRadEngine::SVisConstants, k_visidx) == 176, "offsetof NRadEngine::SVisConstants::k_visidx");
static_assert(offsetof(::NRadEngine::SVisConstants, k_vpidx) == 180, "offsetof NRadEngine::SVisConstants::k_vpidx");
static_assert(offsetof(::NRadEngine::SVisConstants, k_numvisbuffers) == 184, "offsetof NRadEngine::SVisConstants::k_numvisbuffers");
static_assert(offsetof(::NRadEngine::SVisConstants, k_numviewports) == 188, "offsetof NRadEngine::SVisConstants::k_numviewports");
static_assert(offsetof(::NRadEngine::SVisConstants, k_numregions) == 192, "offsetof NRadEngine::SVisConstants::k_numregions");
static_assert(offsetof(::NRadEngine::SVisConstants, k_visvpmask) == 196, "offsetof NRadEngine::SVisConstants::k_visvpmask");
namespace NRadEngine {
struct SLODTierData {
public:
    ::NRadEngine::C4Vector lodrange;
    float bsphereradius;
    unsigned int startthreadidx;
    unsigned int bspherebuffoffset;
    unsigned int numinstances;
};
}
static_assert(sizeof(::NRadEngine::SLODTierData) == 32, "sizeof NRadEngine::SLODTierData");
static_assert(offsetof(::NRadEngine::SLODTierData, lodrange) == 0, "offsetof NRadEngine::SLODTierData::lodrange");
static_assert(offsetof(::NRadEngine::SLODTierData, bsphereradius) == 16, "offsetof NRadEngine::SLODTierData::bsphereradius");
static_assert(offsetof(::NRadEngine::SLODTierData, startthreadidx) == 20, "offsetof NRadEngine::SLODTierData::startthreadidx");
static_assert(offsetof(::NRadEngine::SLODTierData, bspherebuffoffset) == 24, "offsetof NRadEngine::SLODTierData::bspherebuffoffset");
static_assert(offsetof(::NRadEngine::SLODTierData, numinstances) == 28, "offsetof NRadEngine::SLODTierData::numinstances");
namespace NRadEngine {
struct SSortConstants {
public:
    unsigned int k_srckeyoffs;
    unsigned int k_dstkeyoffs;
    unsigned int k_srcdataoffs;
    unsigned int k_dstdataoffs;
    unsigned int k_countoffs;
    unsigned int k_srcsize;
};
}
static_assert(sizeof(::NRadEngine::SSortConstants) == 24, "sizeof NRadEngine::SSortConstants");
static_assert(offsetof(::NRadEngine::SSortConstants, k_srckeyoffs) == 0, "offsetof NRadEngine::SSortConstants::k_srckeyoffs");
static_assert(offsetof(::NRadEngine::SSortConstants, k_dstkeyoffs) == 4, "offsetof NRadEngine::SSortConstants::k_dstkeyoffs");
static_assert(offsetof(::NRadEngine::SSortConstants, k_srcdataoffs) == 8, "offsetof NRadEngine::SSortConstants::k_srcdataoffs");
static_assert(offsetof(::NRadEngine::SSortConstants, k_dstdataoffs) == 12, "offsetof NRadEngine::SSortConstants::k_dstdataoffs");
static_assert(offsetof(::NRadEngine::SSortConstants, k_countoffs) == 16, "offsetof NRadEngine::SSortConstants::k_countoffs");
static_assert(offsetof(::NRadEngine::SSortConstants, k_srcsize) == 20, "offsetof NRadEngine::SSortConstants::k_srcsize");
namespace NRadEngine {
struct SDrawArgConstants {
public:
    unsigned int visbuffercount;
    unsigned int firstvpvisidx;
};
}
static_assert(sizeof(::NRadEngine::SDrawArgConstants) == 8, "sizeof NRadEngine::SDrawArgConstants");
static_assert(offsetof(::NRadEngine::SDrawArgConstants, visbuffercount) == 0, "offsetof NRadEngine::SDrawArgConstants::visbuffercount");
static_assert(offsetof(::NRadEngine::SDrawArgConstants, firstvpvisidx) == 4, "offsetof NRadEngine::SDrawArgConstants::firstvpvisidx");
namespace NRadEngine {
struct SVisRegion {
public:
    ::NRadEngine::C3Vector center;
    unsigned int vpmask;
    ::NRadEngine::C4VectorS16N conjorientation;
    ::NRadEngine::C4HVector extents;
};
}
static_assert(sizeof(::NRadEngine::SVisRegion) == 32, "sizeof NRadEngine::SVisRegion");
static_assert(offsetof(::NRadEngine::SVisRegion, center) == 0, "offsetof NRadEngine::SVisRegion::center");
static_assert(offsetof(::NRadEngine::SVisRegion, vpmask) == 12, "offsetof NRadEngine::SVisRegion::vpmask");
static_assert(offsetof(::NRadEngine::SVisRegion, conjorientation) == 16, "offsetof NRadEngine::SVisRegion::conjorientation");
static_assert(offsetof(::NRadEngine::SVisRegion, extents) == 24, "offsetof NRadEngine::SVisRegion::extents");
namespace NRadEngine {
struct SGWriteDynInsDataTask {
public:
    ::NRadEngine::CGDynInstanceManager * dyninsmgr;
    unsigned int *instdata;
    unsigned int *prevxformdata;
    ::NRadEngine::CSphere * bspheresgpu;
    unsigned int slotidx;
    unsigned int offset;
    unsigned int count;
    ::NRadEngine::SPad<4> _pad0;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SGWriteDynInsDataTask) == 48, "sizeof NRadEngine::SGWriteDynInsDataTask");
static_assert(offsetof(::NRadEngine::SGWriteDynInsDataTask, dyninsmgr) == 0, "offsetof NRadEngine::SGWriteDynInsDataTask::dyninsmgr");
static_assert(offsetof(::NRadEngine::SGWriteDynInsDataTask, instdata) == 8, "offsetof NRadEngine::SGWriteDynInsDataTask::instdata");
static_assert(offsetof(::NRadEngine::SGWriteDynInsDataTask, prevxformdata) == 16, "offsetof NRadEngine::SGWriteDynInsDataTask::prevxformdata");
static_assert(offsetof(::NRadEngine::SGWriteDynInsDataTask, bspheresgpu) == 24, "offsetof NRadEngine::SGWriteDynInsDataTask::bspheresgpu");
static_assert(offsetof(::NRadEngine::SGWriteDynInsDataTask, slotidx) == 32, "offsetof NRadEngine::SGWriteDynInsDataTask::slotidx");
static_assert(offsetof(::NRadEngine::SGWriteDynInsDataTask, offset) == 36, "offsetof NRadEngine::SGWriteDynInsDataTask::offset");
static_assert(offsetof(::NRadEngine::SGWriteDynInsDataTask, count) == 40, "offsetof NRadEngine::SGWriteDynInsDataTask::count");
static_assert(offsetof(::NRadEngine::SGWriteDynInsDataTask, _pad0) == 44, "offsetof NRadEngine::SGWriteDynInsDataTask::_pad0");
#include "numerics/cobb.h"
#include "numerics/cquaternion.h"
#include "numerics/ccolor4f.h"

namespace NRadEngine {
inline void SGWriteDynInsDataTask::Main() { dyninsmgr->WriteInstanceData(slotidx, offset, count, instdata, prevxformdata, bspheresgpu); }
}
namespace NRadEngine {
static const CSymbol64 kShaderNames[8] = {
    RAD_SYM("dyninstancegi_cs"),
    RAD_SYM("dyninstancevis_cs"),
    RAD_SYM("dyninstancevis_depth_cs"),
    RAD_SYM("sortdyninstances_firstpass_a_cs"),
    RAD_SYM("sortdyninstances_firstpass_b_cs"),
    RAD_SYM("sortdyninstances_iteration_cs"),
    RAD_SYM("meshparticledrawargs_cs"),
    RAD_SYM("meshparticledrawargs_stereo_cs"),
};
}

namespace NRadEngine {
static unsigned int CalcNumSortPasses(unsigned int count) {
    const unsigned int numthreadgroups = CGRawInterface::DispatchSize(512, count);
    if (numthreadgroups <= 1)
        return 1;
    return LastBitSet(numthreadgroups - 1) + 2;
}
}

namespace NRadEngine {
int CGDynInstanceManager::UnloadSlot(unsigned __int64 slotidx) {
    SInstSlot *slot = instances.GetValue(slotidx);
    instances.Remove(slotidx);
    CAllocatorSelect _sel(slot->alloc);
    for (unsigned __int64 i = 0; i < slot->meshes.Used(); ++i) {
        renderer.RemoveMesh(slot->meshes[i]);
        RAD_RETURN_ON_ERROR(slot->meshes[i].Shutdown());
        CMemory::Destruct(&slot->meshes[i]);
    }
    if (int erval = slot->resource.UnloadAndShutdown())
        return erval;
    slot->meshes.Reset(0);
    slot->instdata.Shutdown();
    slot->internaldata.Reset(0);
    slot->usedindices.Reset(0);
    slot->ructxt.Shutdown();
    RAD_DELETE_IN_(*slot->alloc, slot);
    dirtyflag = 1;
    visresults.SetUsed(visresults.Used() - 1);
    insttypebspheres.SetUsed(insttypebspheres.Used() - 1);
    return 0;
}
}

namespace NRadEngine {
void PackPerInstanceData(unsigned int *, const CTransfQS &, unsigned int, unsigned int, unsigned int, unsigned int, const C4Vector &, unsigned int);
void PackTransformData(unsigned int *, const CTransfQS &);

void CGDynInstanceManager::WriteInstanceData(unsigned int slotidx, unsigned int offset, unsigned int count, unsigned int *instdata,
                                             unsigned int *prevxform, CSphere *bspheresgpu) {
    const SInstSlot &slot = *instances.GetValue(slotidx);
    const CGMeshListData &meshlistdata = slot.resource.Resource()->InstancesData().meshlist;
    const float invradius = 1.0f / slot.meshbsphere.r;
    unsigned int lightmapidx = 0;
    if (meshlistdata.meshes.Used() > 0)
        lightmapidx = meshlistdata.meshes[0].lmsliceindex;
    for (unsigned int i = 0; i < count; ++i) {
        const unsigned int outidx = slot.instoffset + offset + i;
        const unsigned int instidx = slot.usedindices[offset + i];
        const SInstanceData &data = slot.instdata[instidx];
        const SInternalData &internaldata = slot.internaldata[instidx];
        unsigned int *outdata = instdata + outidx * CGDynInstanceRenderer::kInstanceDataDwords;
        unsigned int *outxform = prevxform + outidx * CGDynInstanceRenderer::kTransformDataDwords;
        PackPerInstanceData(outdata, data.transform, internaldata.probeidx, 0xffffffff, 0, lightmapidx, data.color, 0xffffffff);
        PackTransformData(outxform, internaldata.prevtransform);
        CSphere bsphere = bspherescpu[outidx];
        bsphere.r *= invradius;
        bspheresgpu[outidx] = bsphere;
    }
}
}

namespace NRadEngine {
void CGDynInstanceManager::CalcInstanceGI(SGThreadContext &context) {
    static const unsigned int numshaderinputs = 100;
    static const unsigned int irrstart = 4;
    static const unsigned int dirlightshadowstart = irrstart + 32;
    static const unsigned int lightshadowstart = dirlightshadowstart + 32;
    SGMarker marker_(context, "Calc Instance GI");
    CGRawInterface::DisableAutoSync(context);
    CGRawInterface::SetComputeShader(context, shaders[0].Shader());
    const CGlobal<CGEngineResources> engineresources(nullptr);
    const CGlobal<CGComputeLighting> computelighting(nullptr);
    const CFixedTable<SGIrradianceTexture, 32> &irrtextures = computelighting->IrradianceTextures();
    unsigned int numtotalinstances = 0;
    for (unsigned __int64 i = 0; i < instances.Used(); ++i) {
        const SInstSlot &slot = *instances.GetValue(i);
        numtotalinstances += uint32_(slot.instdata.Used());
    }
    numtotalinstances = CMath::Min(maxtotalinstances, numtotalinstances);
    const unsigned int numthreadgroups = CGRawInterface::DispatchSize(32, numtotalinstances);
    SInstanceGIConstants constants;
    constants.k_inputcount = numtotalinstances;
    constants.k_numirradiancetextures = uint32_(irrtextures.Used());
    constants.k_shadowbakemask = 0;
    for (unsigned __int64 texidx = 0; texidx < irrtextures.Used(); ++texidx) {
        constants.k_irradiancemtx[texidx] = irrtextures[texidx].invtransform;
        constants.k_irradiancehalfdims[texidx] = C4Vector(irrtextures[texidx].halfdims, 0.0f);
        constants.k_irradiancevolindices[texidx].x = irrtextures[texidx].volumeindex;
        if (irrtextures[texidx].bakeddirlightshadow)
            constants.k_shadowbakemask |= uint32_(1 << texidx);
    }
    CGRawInterface::SetCSInputBuffers(context, bspherebuff.BufferInput(), 0);
    CGRawInterface::SetCSSamplers(context, CGRawInterface::LinearClampSampler(), 0);
    CGRawInterface::SetCSOutputBuffers(context, gibuff.BufferOutput(), 0, 0);
    for (unsigned int passidx = 0; passidx < 9; ++passidx) {
        constants.k_passidx = passidx;
        gicbuff.MapAndSetData(constants);
        gicbuff.ConstantBufferBind(context, 0x20);
        const SGTexture &dummy3d = engineresources->GetDefault3DTexture();
        for (unsigned int i = 0; i < 32; ++i) {
            const SGTexture &tex = i < irrtextures.Used() ? irrtextures[i].basistextures[passidx] : dummy3d;
            const SGTexture &dirlightshadow = i < irrtextures.Used() ? *irrtextures[i].dirlightshadow : dummy3d;
            const SGTexture &lightshadow = i < irrtextures.Used() ? *irrtextures[i].lightshadow : dummy3d;
            CGRawInterface::SetCSInputTextures(context, tex, irrstart + i);
            if (passidx == 0) {
                CGRawInterface::SetCSInputTextures(context, dirlightshadow, dirlightshadowstart + i);
                CGRawInterface::SetCSInputTextures(context, lightshadow, lightshadowstart + i);
            }
        }
        CGRawInterface::Dispatch(context, numthreadgroups, 1, 1);
    }
    CGRawInterface::UnbindCSInputs(context, numshaderinputs);
    CGRawInterface::UnbindCSOutputs(context, 1);
    CGRawInterface::EnableAutoSync(context);
}
}

namespace NRadEngine {
unsigned int GetNumInstanceVisBuffers();
unsigned int GetInstanceVisIndexMain(unsigned __int64);
unsigned int GetInstanceVisIndexCascade(unsigned __int64, unsigned __int64, unsigned __int64);

void CGDynInstanceManager::CullInstances(SGThreadContext &context, unsigned int numvisslots, const unsigned int *const visindices, const C44Matrix *const viewproj) {
    CGRawInterface::ClearBufferOutput(context, instcountbuff.BufferOutput(), 0);
    CGRawInterface::DisableAutoSync(context);
    const CGlobal<CGRenderer> renderer(0);
    const unsigned int numvisbuffers = GetNumInstanceVisBuffers();
    const unsigned int numviewports = CGRenderConfig::NumActiveViewports();
    const unsigned int maxcascademaps = CGRenderConfig::NumShadowCascadeMaps();
    unsigned int vpvisindices[4];
    for (unsigned __int64 i = 0; i < 4; ++i)
        vpvisindices[i] = i < numviewports ? GetInstanceVisIndexMain(i) : 0xffffffff;
    SLODTierData *lodtierdata = lodtierdatabuff.Map<SLODTierData>();
    unsigned short *lodtierindices = lodtieridxbuff.Map<unsigned short>();
    unsigned int totalinstances = 0;
    unsigned int totallods = 0;
    unsigned int totalthreads = 0;
    for (unsigned __int64 insttypeidx = 0; insttypeidx < instances.Used() && totalinstances < maxtotalinstances; ++insttypeidx) {
        SInstSlot &instslot = *instances.GetValue(insttypeidx);
        const SGDynamicInstancesData &instdata = instslot.resource.Resource()->InstancesData();
        unsigned int numinstances = (unsigned int)instslot.instdata.Used();
        if (numinstances == 0)
            continue;
        if (totalinstances + numinstances > maxtotalinstances)
            numinstances = maxtotalinstances - totalinstances;
        const unsigned __int64 numlods = instdata.lods.Used();
        for (unsigned __int64 lod = 0; lod < numlods; ++lod) {
            SLODTierData &typedata = lodtierdata[totallods];
            const SGDynamicInstanceLODData &loddata = instdata.lods[lod];
            C4Vector lodrange(loddata.nearfadestart, loddata.nearfadeend, loddata.farfadestart, loddata.farfadeend);
            lodrange *= CGRenderConfig::GlobalLODDistanceScale();
#ifdef LEQ_ANDROID
            if (lod + 1 == numlods) {  // the coarsest mesh disappears where it did before
                lodrange.z /= NLeq::LodNear();
                lodrange.w /= NLeq::LodNear();
            }
#endif
            typedata.lodrange = lodrange;
            typedata.bsphereradius = instslot.meshbsphere.r;
            typedata.startthreadidx = totalthreads;
            typedata.bspherebuffoffset = totalinstances;
            unsigned int tiernuminstances = numinstances & 0x7fffffff;
            if (instslot.transparent)
                tiernuminstances |= 0x80000000;
            typedata.numinstances = tiernuminstances;
            for (unsigned int inst = 0; inst < numinstances; ++inst)
                lodtierindices[totalthreads + inst] = (unsigned short)totallods;
            ++totallods;
            totalthreads += numinstances;
        }
        totalinstances += numinstances;
    }
    lodtierdatabuff.Unmap();
    lodtieridxbuff.Unmap();
    CGRawInterface::SetCSInputBuffers(context, bspherebuff.BufferInput(), lodtierdatabuff.BufferInput(), lodtieridxbuff.BufferInput(), regionbuff.BufferInput(), 0);
    CGRawInterface::SetCSOutputBuffers(context, visidxbuff.BufferOutput(), tempdepthbuff[0].BufferOutput(), instcountbuff.BufferOutput(), 0, 0);
    const unsigned int dispatchsize = CGRawInterface::DispatchSize(64, totalthreads);
    for (unsigned int visslot = 0; visslot < numvisslots; ++visslot) {
        unsigned int visidx = visindices[visslot];
        unsigned int vpidx = 0xffffffff;
        unsigned int visvpmask = 0xffffffff;
        C44Matrix view;
        CFrustumCuller culler;
        culler.Prepare(viewproj[visslot], 0);
        unsigned int cascadevisidx = 0;
        C3Vector campos = renderer->GetViewInv(0, eRenderViewMono).Row3AsVec3();
        for (unsigned int vp = 0; vp < numviewports; ++vp) {
            if (visidx == vpvisindices[vp]) {
                vpidx = vp;
                visvpmask = 1 << vp;
                view = renderer->GetView(vpidx, eRenderViewMono);
                campos = renderer->GetViewInv(vpidx, eRenderViewMono).Row3AsVec3();
                savedvp[vpidx] = viewproj[visslot];
                break;
            } else if (visidx >= GetInstanceVisIndexCascade(vp, 0, 0) && visidx <= GetInstanceVisIndexCascade(vp, maxcascademaps - 1, 3)) {
                visvpmask = 1 << vp;
                campos = renderer->GetViewInv(vp, eRenderViewMono).Row3AsVec3();
                cascadevisidx = 1;
                break;
            }
        }
        SVisConstants constants;
        CReal4 planes[6];
        culler.GetPlanes(planes);
        if (cascadevisidx)
            planes[0] = planes[1];
        CMemory::Copy(constants.k_frustumplanes, planes, sizeof(planes));
        constants.k_viewmtx = view;
        constants.k_campos = campos;
        constants.k_numthreads = totalthreads;
        constants.k_visidx = visidx;
        constants.k_vpidx = vpidx;
        constants.k_numvisbuffers = numvisbuffers;
        constants.k_numviewports = numviewports;
        constants.k_numregions = currnumregions;
        constants.k_visvpmask = visvpmask;
        viscbuff.MapAndSetData(constants);
        viscbuff.ConstantBufferBind(context, 0x20);
        const SGComputeShader &cs = shaders[vpidx != 0xffffffff ? 2 : 1].Shader();
        CGRawInterface::SetComputeShader(context, cs);
        CGRawInterface::Dispatch(context, dispatchsize, 1, 1);
    }
    CGRawInterface::UnbindCSInputs(context, 1);
    CGRawInterface::UnbindCSOutputs(context, 3);
    CGRawInterface::EnableAutoSync(context);
}
}

namespace NRadEngine {
unsigned int GetNumInstanceVisBuffers();
unsigned int GetInstanceVisIndexMain(unsigned __int64);

void CGDynInstanceManager::UpdateDrawArgs(SGThreadContext &context) {
    const SGComputeShader &cs = shaders[CGRenderConfig::VREnabled() ? 7 : 6].Shader();
    CGRawInterface::SetComputeShader(context, cs);
    const unsigned int numvisbuffers = GetNumInstanceVisBuffers();
    SDrawArgConstants consts;
    consts.visbuffercount = numvisbuffers;
    consts.firstvpvisidx = GetInstanceVisIndexMain(0);
    drawargcbuff.MapAndSetData(consts);
    drawargcbuff.ConstantBufferBind(context, 0x20);
    CGRawInterface::SetCSInputBuffers(context, instcountbuff.BufferInput(), drawcalldatabuff.BufferInput(), 0);
    CGRawInterface::SetCSOutputBuffers(context, drawargsout, 0, 0);
    const unsigned int dispatchsize = CGRawInterface::DispatchSize(32, uint32_(drawcalldatacpu.Used() * numvisbuffers));
    CGRawInterface::Dispatch(context, dispatchsize, 1, 1);
    CGRawInterface::UnbindCSInputs(context, 2);
    CGRawInterface::UnbindCSOutputs(context, 1);
}
}

namespace NRadEngine {
unsigned int CGDynInstanceManager::CalcMaxSortPasses() const {
    unsigned int totalinstances = 0;
    unsigned int maxsortpasses = 0;
    for (unsigned __int64 i = 0; i < instances.Used() && totalinstances < maxtotalinstances; ++i) {
        const SInstSlot &slot = *instances.GetValue(i);
        unsigned int numinstances = (unsigned int)slot.instdata.Used();
        if (numinstances == 0)
            continue;
        if (totalinstances + numinstances > maxtotalinstances)
            numinstances = maxtotalinstances - totalinstances;
        totalinstances += numinstances;
        if (slot.transparent) {
            maxsortpasses = CMath::Max(maxsortpasses, CalcNumSortPasses(numinstances));
        }
    }
    return maxsortpasses;
}
}

namespace NRadEngine {
void CGDynInstanceManager::SortFirstPass(SGThreadContext &context, unsigned int numpasses) {
    SGBufferOutput outputs[2][4] = {
        {SGBufferOutput(), tempdepthbuff[0].BufferOutput(), SGBufferOutput(), visidxbuff.BufferOutput()},
        {tempdepthbuff[0].BufferOutput(), tempdepthbuff[1].BufferOutput(), visidxbuff.BufferOutput(), tempvisidxbuff.BufferOutput()},
    };
    const unsigned int numviewports = CGRenderConfig::NumActiveViewports();
    const unsigned int numvisbuffers = GetNumInstanceVisBuffers();
    unsigned int totalinstances = 0;
    unsigned int visbuffstart = 0;
    unsigned int tempbuffstart = 0;
    unsigned int totallods = 0;
    for (unsigned __int64 insttypeidx = 0; insttypeidx < instances.Used() && totalinstances < maxtotalinstances; ++insttypeidx) {
        SInstSlot &slot = *instances.GetValue(insttypeidx);
        const SGDynamicInstancesData &data = slot.resource.Resource()->InstancesData();
        unsigned int numinstances = (unsigned int)slot.instdata.Used();
        if (totalinstances + numinstances > maxtotalinstances)
            numinstances = maxtotalinstances - totalinstances;
        if (numinstances == 0)
            continue;
        if (!slot.transparent) {
            totalinstances += numinstances;
            continue;
        }
        const unsigned __int64 numlods = data.lods.Used();
        for (unsigned __int64 lod = 0; lod < numlods; ++lod) {
            for (unsigned int vpidx = 0; vpidx < numviewports; ++vpidx) {
                const unsigned int visbuffidx = GetInstanceVisIndexMain(vpidx);
                const unsigned int visbuffoffs = visbuffstart + numinstances * visbuffidx;
                const unsigned int tempbuffoffs = tempbuffstart + numinstances * vpidx;
                const unsigned int oddpassct = CalcNumSortPasses(numinstances) & 1;
                const unsigned int shaderidx = oddpassct ? 4 : 3;
                const SGComputeShader &cs = shaders[shaderidx].Shader();
                CGRawInterface::SetComputeShader(context, cs);
                SSortConstants constants;
                constants.k_srckeyoffs = tempbuffoffs;
                constants.k_dstkeyoffs = tempbuffoffs;
                constants.k_srcdataoffs = visbuffoffs;
                constants.k_dstdataoffs = oddpassct ? visbuffoffs : tempbuffoffs;
                constants.k_countoffs = totallods * numvisbuffers + visbuffidx;
                constants.k_srcsize = 1;
                sortcbuff.MapAndSetData(constants);
                sortcbuff.ConstantBufferBind(context, 0x20);
                const unsigned int outputidx = oddpassct ? 0 : 1;
                CGRawInterface::SetCSInputBuffers(context, instcountbuff.BufferInput(), 0);
                CGRawInterface::SetCSOutputBuffers(context, outputs[outputidx], 4, 0, 0);
                const unsigned int tgsize = CGRawInterface::DispatchSize(512, numinstances);
                CGRawInterface::Dispatch(context, tgsize, 1, 1);
            }
            visbuffstart += numinstances * numvisbuffers;
            tempbuffstart += numinstances * numviewports;
            ++totallods;
        }
        totalinstances += numinstances;
    }
    CGRawInterface::UnbindCSInputs(context, 1);
    CGRawInterface::UnbindCSOutputs(context, 4);
}
}

namespace NRadEngine {
void CGDynInstanceManager::SortIteration(SGThreadContext &context, unsigned int pass, unsigned int srcsize) {
    const SGComputeShader &cs = shaders[5].Shader();
    CGRawInterface::SetComputeShader(context, cs);
    CGRawInterface::SetCSInputBuffers(context, instcountbuff.BufferInput(), 0);
    SGBufferOutput outputs[2][4] = {
        {tempdepthbuff[1].BufferOutput(), tempdepthbuff[0].BufferOutput(), tempvisidxbuff.BufferOutput(), visidxbuff.BufferOutput()},
        {tempdepthbuff[0].BufferOutput(), tempdepthbuff[1].BufferOutput(), visidxbuff.BufferOutput(), tempvisidxbuff.BufferOutput()},
    };
    const unsigned int numviewports = CGRenderConfig::NumActiveViewports();
    const unsigned int numvisbuffers = GetNumInstanceVisBuffers();
    unsigned int totalinstances = 0;
    unsigned int visbuffstart = 0;
    unsigned int tempbuffstart = 0;
    for (unsigned __int64 insttypeidx = 0; insttypeidx < instances.Used() && totalinstances < maxtotalinstances; ++insttypeidx) {
        SInstSlot &slot = *instances.GetValue(insttypeidx);
        const SGDynamicInstancesData &data = slot.resource.Resource()->InstancesData();
        unsigned int numinstances = (unsigned int)slot.instdata.Used();
        if (totalinstances + numinstances > maxtotalinstances)
            numinstances = maxtotalinstances - totalinstances;
        if (numinstances == 0)
            continue;
        if (!slot.transparent) {
            totalinstances += numinstances;
            continue;
        }
        const unsigned __int64 numlods = data.lods.Used();
        for (unsigned __int64 lod = 0; lod < numlods; ++lod) {
            for (unsigned int vpidx = 0; vpidx < numviewports; ++vpidx) {
                const unsigned int visbuffidx = GetInstanceVisIndexMain(vpidx);
                const unsigned int visbuffoffs = visbuffstart + numinstances * visbuffidx;
                const unsigned int tempbuffoffs = tempbuffstart + numinstances * vpidx;
                const unsigned int tovisbuff = (CalcNumSortPasses(numinstances) & 1) == (pass & 1);
                SSortConstants constants;
                if (!tovisbuff) {
                    constants.k_srcdataoffs = tempbuffoffs;
                    constants.k_dstdataoffs = visbuffoffs;
                } else {
                    constants.k_srcdataoffs = visbuffoffs;
                    constants.k_dstdataoffs = tempbuffoffs;
                }
                constants.k_srckeyoffs = tempbuffoffs;
                constants.k_dstkeyoffs = tempbuffoffs;
                constants.k_countoffs = (unsigned int)(insttypeidx * numlods + lod) * numvisbuffers + visbuffidx;
                constants.k_srcsize = srcsize;
                CGRawInterface::SetCSOutputBuffers(context, outputs[tovisbuff], 4, 0, 0);
                sortcbuff.MapAndSetData(constants);
                sortcbuff.ConstantBufferBind(context, 0x20);
                const unsigned int dispatchsize = CGRawInterface::DispatchSize(512, numinstances);
                CGRawInterface::Dispatch(context, dispatchsize, 1, 1);
            }
            visbuffstart += numinstances * numvisbuffers;
            tempbuffstart += numinstances * numviewports;
        }
        totalinstances += numinstances;
    }
    CGRawInterface::UnbindCSInputs(context, 2);
    CGRawInterface::UnbindCSOutputs(context, 4);
}
}

namespace NRadEngine {

unsigned int GetNumInstanceVisBuffers();

int CGDynInstanceManager::Initialize(unsigned int maxinstances, unsigned int maxinsttypes, unsigned int maxmeshespertype, unsigned int numregions, CAllocator &gpualloc) {
    CAllocator &alloc = CMemoryContext::System();
    const unsigned __int64 maxviewports = CGRenderConfig::MaxViewports();
    const unsigned int numvisbuffers = GetNumInstanceVisBuffers();
    maxtotalinstances = maxinstances;
    maxmeshes = maxinsttypes * maxmeshespertype;
    maxregions = CMath::Max(numregions, 1u);
    const unsigned int maxdrawcalls = maxmeshes * 2;
    lock.Create(alloc);
    instances.Init(maxinsttypes, 0, &alloc);
    insttypebspheres.Init(maxinsttypes, 0, &alloc);
    bspherescpu.Init(maxtotalinstances, 0, &alloc);
    bspherescpu.SetUsed(maxtotalinstances);
    visresults.Init(maxinsttypes, 0, &alloc);
    drawcalldatacpu.Init(maxdrawcalls, 0, &alloc);
    cullingstrs.InitConstruct(numvisbuffers, 0, &alloc);
    for (auto &cullingstr : cullingstrs)
        cullingstr.InitConstruct((maxinsttypes + 31) / 32, 0, &alloc);

    SGStructuredBufferInit instdatainit(nullptr, 4, maxtotalinstances * CGDynInstanceRenderer::kInstanceDataDwords, 1, 0, 0, 0, 0, "Dynamic instance data buffer");
    instdatabuff.Initialize(instdatainit, gpualloc);
    SGStructuredBufferInit prevxforminit(nullptr, 4, maxtotalinstances * CGDynInstanceRenderer::kTransformDataDwords, 1, 0, 0, 0, 0, "Dynamic instance prev xform buffer");
    prevxformbuff.Initialize(prevxforminit, gpualloc);

    SGTypedBufferInit bsphereinit;
    bsphereinit.numelements = maxtotalinstances;
    bsphereinit.format = eR32G32B32A32eFLOAT;
    bsphereinit.dynamic = 1;
    bsphereinit.name = "Dynamic instance bounding sphere buffer";
    bspherebuff.Initialize(bsphereinit, gpualloc);

    SGTypedBufferInit visidxinit;
    visidxinit.numelements = (unsigned __int64)(maxtotalinstances * numvisbuffers) * 16;
    visidxinit.format = eR32eUINT;
    visidxinit.computetarget = 1;
    visidxinit.gpuwritable = 1;
    visidxinit.name = "Dynamic instance visible index buffer";
    visidxbuff.Initialize(visidxinit, gpualloc);

    {
        SGStructuredBufferInit sbinit;
        sbinit.numelements = (unsigned __int64)maxinsttypes * 16;
        sbinit.stride = sizeof(SLODTierData);
        sbinit.dynamic = 1;
        sbinit.name = "Dynami instance lod tier buffer";
        lodtierdatabuff.Initialize(sbinit, gpualloc);
        RAD_ASSERT(sbinit.numelements < 0xffff);
    }
    {
        SGTypedBufferInit tbinit;
        tbinit.numelements = (unsigned __int64)maxtotalinstances * 16;
        tbinit.format = eR16eUINT;
        tbinit.dynamic = 1;
        tbinit.name = "Dynamic instance lod tier idx buffer";
        lodtieridxbuff.Initialize(tbinit, gpualloc);
    }

    SGStructuredBufferInit giinit;
    giinit.numelements = (unsigned __int64)maxtotalinstances * 16;
    giinit.stride = CGDynInstanceRenderer::kGIBufferDataDwords * 4;
    giinit.computetarget = 1;
    giinit.gpuwritable = 1;
    giinit.name = "Dynamic instance GI buffer";
    gibuff.Initialize(giinit, gpualloc);

    SGTypedBufferInit instcountinit;
    instcountinit.numelements = (unsigned __int64)(maxinsttypes * numvisbuffers) * 16;
    instcountinit.format = eR32eUINT;
    instcountinit.computetarget = 1;
    instcountinit.gpuwritable = 1;
    instcountinit.name = "Dynamic instance count buffer";
    instcountbuff.Initialize(instcountinit, gpualloc);

    SGTypedBufferInit tempvisidxinit = visidxinit;
    tempvisidxinit.numelements = maxtotalinstances * maxviewports * 16;
    tempvisidxinit.name = "Dynamic instance temp sort idx buffer";
    tempvisidxbuff.Initialize(tempvisidxinit, gpualloc);

    SGTypedBufferInit tempdepthinit = tempvisidxinit;
    tempdepthinit.format = eR32eFLOAT;
    tempdepthinit.name = "Dynamic instance temp sort depth buffer 0";
    tempdepthbuff[0].Initialize(tempdepthinit, gpualloc);
    tempdepthinit.name = "Dynamic instance temp sort depth buffer 1";
    tempdepthbuff[1].Initialize(tempdepthinit, gpualloc);

    SGStructuredBufferInit drawcalldatainit;
    drawcalldatainit.numelements = maxdrawcalls;
    drawcalldatainit.stride = sizeof(SDrawCallData);
    drawcalldatainit.dynamic = 1;
    drawcalldatainit.name = "Dynamic instance draw call data buffer";
    drawcalldatabuff.Initialize(drawcalldatainit, gpualloc);
    {
        SGStructuredBufferInit sbinit;
        sbinit.numelements = maxregions;
        sbinit.stride = 32;
        sbinit.dynamic = 1;
        sbinit.name = "Dynamic instance region buffer";
        regionbuff.Initialize(sbinit, gpualloc);
    }

    SGConstantBufferInit viscbuffinit;
    viscbuffinit.size = sizeof(SVisConstants);
    viscbuffinit.lifetime = eTemporary;
    viscbuffinit.slot = 3;
    viscbuffinit.name = "Dynamic instance visibility constant buffer";
    viscbuff.Initialize(viscbuffinit, gpualloc);

    SGConstantBufferInit gicbuffinit;
    gicbuffinit.size = sizeof(SInstanceGIConstants);
    gicbuffinit.lifetime = eTemporary;
    gicbuffinit.slot = 3;
    gicbuffinit.name = "Dynamic instance GI constant buffer";
    gicbuff.Initialize(gicbuffinit, gpualloc);

    SGConstantBufferInit sortcbuffinit;
    sortcbuffinit.size = sizeof(SVisConstants);
    sortcbuffinit.lifetime = eTemporary;
    sortcbuffinit.slot = 3;
    sortcbuffinit.name = "Dynamic instance sort constant buffer";
    sortcbuff.Initialize(sortcbuffinit, gpualloc);

    SGConstantBufferInit drawargcbuffinit;
    drawargcbuffinit.size = sizeof(SDrawArgConstants);
    drawargcbuffinit.lifetime = eTemporary;
    drawargcbuffinit.slot = 3;
    drawargcbuffinit.name = "Dynamic instance draw args constant buffer";
    drawargcbuff.Initialize(drawargcbuffinit, gpualloc);

    unsigned __int64 argssize = (unsigned __int64)numvisbuffers * maxdrawcalls * 20;
    drawargsbuff = CGSurfaceManager::CreateIndirectArgs(argssize, 0, 1, gpualloc, nullptr, "Dyn Instance Mgr Draw Args");
    drawargsout = CGSurfaceManager::CreateBufferOutputFromIndirectArgs(drawargsbuff);

    renderer.Initialize(instdatabuff, prevxformbuff, visidxbuff, gibuff, (unsigned __int64)maxinsttypes * 16, maxmeshes, gpualloc);
    renderer.SetVisibilityData(&visresults);
    renderer.SetCullingStrings(&cullingstrs);

    CArchive *archive = CGlobal<CArchive>::Instance();
    for (unsigned int i = 0; i < 8; ++i)
        RAD_CHECK_RETURN(shaders[i].Initialize(kShaderNames[i], archive, alloc, nullptr));
    return 0;
}
}

namespace NRadEngine {

int CGDynInstanceManager::Shutdown() {
    if (maxtotalinstances == 0)
        return 0;
    RAD_RETURN_ON_ERROR(UnloadAllInstanceSlots());
    renderer.Shutdown();
    instdatabuff.Shutdown();
    prevxformbuff.Shutdown();
    bspherebuff.Shutdown();
    visidxbuff.Shutdown();
    lodtierdatabuff.Shutdown();
    lodtieridxbuff.Shutdown();
    gibuff.Shutdown();
    instcountbuff.Shutdown();
    tempvisidxbuff.Shutdown();
    for (unsigned __int64 i = 0; i < 2; ++i)
        tempdepthbuff[i].Shutdown();
    drawcalldatabuff.Shutdown();
    regionbuff.Shutdown();
    viscbuff.Shutdown();
    gicbuff.Shutdown();
    sortcbuff.Shutdown();
    drawargcbuff.Shutdown();
    CGSurfaceManager::DestroyBufferOutput(drawargsout);
    CGSurfaceManager::DestroyIndirectArgs(drawargsbuff);
    for (unsigned __int64 i = 0; i < 8; ++i)
        shaders[i].Shutdown();
    instances.Reset(0);
    insttypebspheres.Reset(0);
    bspherescpu.Reset(0);
    visresults.Reset(0);
    for (CSimpleTable<CFlagsT<unsigned int, 1> > &cullingstr : cullingstrs) {
        cullingstr.Reset(0);
        CMemory::Destruct(&cullingstr);
    }
    cullingstrs.Reset(0);
    drawcalldatacpu.Reset(0);
    lock.Destroy();
    maxtotalinstances = 0;
    maxmeshes = 0;
    return 0;
}
}

namespace NRadEngine {
void CGDynInstanceManager::UpdateInstanceBuffer() {
    CSpinLocker _locker(lock, 0, 1);
    if (logdelay > 0)
        --logdelay;
    if (instances.Used() == 0)
        return;
    unsigned int *outdata = static_cast<unsigned int *>(instdatabuff.Map());
    unsigned int *prevxformout = static_cast<unsigned int *>(prevxformbuff.Map());
    CSphere *bspheresout = static_cast<CSphere *>(bspherebuff.Map());
    CGlobal<CTaskScheduler> scheduler(0);
    CThreadData<CTaskKernel, 0> kernel;
    const unsigned int multithreaded = kernel.Valid();
    for (unsigned __int64 instslotidx = 0; instslotidx < instances.Used(); ++instslotidx) {
        SInstSlot &slot = *instances.GetValue(instslotidx);
        const unsigned int numinstances = uint32_(slot.instdata.Used());
        if (numinstances == 0)
            continue;
        if (multithreaded) {
            SGWriteDynInsDataTask task;
            task.dyninsmgr = this;
            task.instdata = outdata;
            task.prevxformdata = prevxformout;
            task.bspheresgpu = bspheresout;
            task.slotidx = uint32_(instslotidx);
            const unsigned int numtasks = (numinstances - 1) / 30 + 1;
            unsigned int offset = 0;
            for (unsigned int i = 0; i < numtasks; ++i) {
                task.offset = offset;
                task.count = CMath::Min(30u, numinstances - offset);
                offset += task.count;
                while (!scheduler->WriteTask(task, &taskgroup, NULL, (unsigned int)-1, (unsigned int)-1, eTaskPriorityNormal, "Fill DynIns Buffer",
                                             0x800000ff).Valid())
                    kernel->ExecuteTask(NULL);
            }
        } else {
            WriteInstanceData(uint32_(instslotidx), 0, numinstances, outdata, prevxformout, bspheresout);
        }
    }
    if (drawcalldatacpu.Used() > 0 && dirtyflag)
        drawcalldatabuff.MapAndSetData(drawcalldatacpu.Get(), drawcalldatacpu.Used() * sizeof(SDrawCallData));
    if (multithreaded)
        kernel->SyncOnGroup(&taskgroup, eTaskGroupSyncGroupOnly, "<sync>");
    instdatabuff.Unmap();
    prevxformbuff.Unmap();
    bspherebuff.Unmap();
    renderer.UpdateFinished(dirtyflag);
    dirtyflag = 0;
}
}

namespace NRadEngine {
#ifdef LEQ_ANDROID
// The coarsest index list that nobody can tell from the full one at the nearest instance of the type; same order as in PrepareRenderData.
void CGDynInstanceManager::ChooseLevels() {
    const CGlobal<CGRenderer> render(0);
    const C3Vector camera = render->GetViewInv(0, eRenderViewMono).Row3AsVec3();
    unsigned __int64 call = 0;
    unsigned int lookup = 0;
    const unsigned int numvisbuffers = GetNumInstanceVisBuffers();
    bool changed = false;
    for (unsigned __int64 slotidx = 0; slotidx < instances.Used(); ++slotidx) {
        const SInstSlot &slot = *instances.GetValue(slotidx);
        const unsigned __int64 count = slot.usedindices.Used();
        if (slot.firstrendererslot == 0xffffffff || !count)
            continue;
        const CGDynamicInstanceResource &resource = *slot.resource.Resource();
        const SGDynamicInstancesData &data = resource.InstancesData();
        const ::NLeq::SLevelSet *levels = ::NLeq::LevelsOf(&resource);
        float nearest = FLT_MAX, scale = 0;
        bool mirrored = false;
        for (unsigned __int64 i = 0; i < count && levels; ++i) {
            const CSphere &sphere = bspherescpu[slot.instoffset + i];
            nearest = CMath::Min(nearest, (sphere.c - camera).Mag() - sphere.r);
            const C3Vector s = slot.instdata[slot.usedindices[i]].transform.S();
            scale = CMath::Max(scale, CMath::Max(s.x, CMath::Max(s.y, s.z)));
            mirrored |= s.x * s.y * s.z < 0;
        }
        for (unsigned __int64 lod = 0; lod < data.lods.Used(); ++lod, lookup += numvisbuffers)
            for (unsigned short m = 0; m < data.lods[lod].nummeshes; ++m) {
                const unsigned __int64 mesh = data.lods[lod].meshindex + m;
                SGMeshRuntimeData meshdata;
                resource.GetMeshRuntimeData(mesh, meshdata);
                for (unsigned __int64 draw = 0; draw < meshdata.meshdata->numrenderparams; ++draw, ++call) {
                    if (call >= drawcalldatacpu.Used() || drawcalldatacpu[call].lookupidx != lookup)
                        return;                  // the table ran out of space and the order is another one
                    unsigned int start = meshdata.renderparams[draw].idxstart, num = meshdata.renderparams[draw].idxcount;
                    if (scale > 0)
                        ::NLeq::LevelsChoose(levels, mesh, draw, slot.meshes[mesh], nearest, scale, mirrored, start, num);
                    SDrawCallData &out = drawcalldatacpu[call];
                    changed |= out.startindex != start || out.numindices != num;
                    out.startindex = start, out.numindices = num;
                }
            }
    }
    if (changed)
        drawcalldatabuff.MapAndSetData(drawcalldatacpu.Get(), drawcalldatacpu.Used() * sizeof(SDrawCallData));
}
#endif
void CGDynInstanceManager::ComputeInstanceVisibility(SGThreadContext &context, unsigned int numvisslots, const unsigned int *const visindices,
                                                     const C44Matrix *const viewproj) {
    if (drawcalldatacpu.Used() == 0)
        return;
#ifdef LEQ_ANDROID
    ChooseLevels();
#endif
    {
        SGBufferOutput buffers[] = {visidxbuff.BufferOutput(), instcountbuff.BufferOutput(), tempdepthbuff[0].BufferOutput(), gibuff.BufferOutput()};
        CGComputeBarrierT<SGThreadContext> barrier(context, buffers, 4);
        CullInstances(context, numvisslots, visindices, viewproj);
        CalcInstanceGI(context);
    }
    CGRawInterface::BeginIndirectComputeTarget(context, drawargsout);
    UpdateDrawArgs(context);
    const unsigned int numsortpasses = CalcMaxSortPasses();
    if (numsortpasses > 0) {
        SGBufferOutput sortbuffers[] = {visidxbuff.BufferOutput(), tempdepthbuff[0].BufferOutput(), tempvisidxbuff.BufferOutput(),
                                        tempdepthbuff[1].BufferOutput()};
        CGComputeBarrierT<SGThreadContext> barrier(context, sortbuffers, 4);
        CGRawInterface::DisableAutoSync(context);
        SortFirstPass(context, numsortpasses);
        unsigned int srcsize = 512;
        for (unsigned int i = 1; i < numsortpasses; ++i) {
            barrier.SyncBetweenComputeAndCompute();
            SortIteration(context, i, srcsize);
            srcsize <<= 1;
        }
        CGRawInterface::EnableAutoSync(context);
    }
    CGRawInterface::EndIndirectComputeTarget(context, drawargsout);
}
}

namespace NRadEngine {
void CGDynInstanceManager::ComputeBoundingSpheres(unsigned __int64 slotidx)
{
    SInstSlot& slot = *instances.GetValue(slotidx);
    unsigned int count = 0;
    CSphere total(C3Vector::zero, 0.0f);
    for (unsigned __int64 i = 0; i <= slot.instdata.LastUsed(); ++i)
    {
        if (slot.instdata.InUse(i))
        {
            const CTransfQS transform = slot.instdata[i].transform;
            CSphere sphere = slot.meshbsphere;
            sphere.c *= transform;
            sphere.r *= CMath::Max(transform.S().x, CMath::Max(transform.S().y, transform.S().z));
            bspherescpu[slot.instoffset + count] = sphere;
            total = count == 0 ? sphere : CSphere::Bounding(total, sphere);
            ++count;
        }
    }
    insttypebspheres[slotidx] = total;

    if (dirtyflag == 0 && slot.firstrendererslot != 0xffffffff)
    {
        const SGDynamicInstancesData& data = slot.resource.Resource()->InstancesData();
        const unsigned int numlods = uint32_(data.lods.Used());
        for (unsigned int lod = 0; lod < numlods; ++lod)
        {
            const unsigned int rendererslot = slot.firstrendererslot + lod;
            const unsigned int meshoffset = renderer.MeshOffset(rendererslot);
            const unsigned int nummeshes = renderer.NumMeshes(rendererslot);
            for (unsigned int mesh = 0; mesh < nummeshes; ++mesh)
                renderer.SetMeshSortPos(meshoffset + mesh, total.c);
        }
    }
}
}

namespace NRadEngine {
void CGDynInstanceManager::PrepareRenderData() {
    if (!dirtyflag)
        return;
    renderer.Reset();
    drawcalldatacpu.SetUsed(0);
    unsigned int totalinstances = 0;
    unsigned int visstart = 0;
    unsigned int totaldraws = 0;
    unsigned int lodtypeidx = 0;
    const unsigned int argstride = 20;
    const unsigned int numvisbuffers = GetNumInstanceVisBuffers();
    const unsigned int drawargstride = numvisbuffers * argstride;
    for (unsigned __int64 slotidx = 0; slotidx < instances.Used(); ++slotidx) {
        SInstSlot &slot = *instances.GetValue(slotidx);
        slot.instoffset = totalinstances;
        slot.firstrendererslot = 0xffffffff;
        slot.usedindices.SetUsed(0);
        unsigned int numinstances = (unsigned int)slot.instdata.Used();
        if (numinstances > 0 && totalinstances + numinstances > maxtotalinstances) {
            numinstances = maxtotalinstances - totalinstances;
            if (logdelay == 0) {
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Ran out of space in the dynamic instance buffer. There will be missing instances. Increase the max or cut down."); } while (0);
                logdelay = 10;
            }
        }
        if (numinstances == 0)
            continue;
        for (unsigned __int64 i = 0; i <= slot.instdata.LastUsed(); ++i) {
            if (slot.instdata.InUse(i))
                slot.usedindices.Grow(uint32_(i));
        }
        const unsigned int instdataoffset = uint32_(totalinstances * CGDynInstanceRenderer::kInstanceDataDwords);
        const unsigned int prevxformoffset = totalinstances;
        const unsigned int gioffset = totalinstances;
        const CSphere &bsphere = insttypebspheres[slotidx];
        const SGDynamicInstancesData &data = slot.resource.Resource()->InstancesData();
        const unsigned __int64 numlods = data.lods.Used();
        for (unsigned __int64 lod = 0; lod < numlods; ++lod) {
            const unsigned int rendererslot =
                renderer.AddInstanceSlot(instdataoffset, prevxformoffset, visstart, gioffset, numinstances, uint32_(lod));
            if (lod == 0)
                slot.firstrendererslot = rendererslot;
            const SGDynamicInstanceLODData &loddata = data.lods[lod];
            for (unsigned short meshidx = 0; meshidx < loddata.nummeshes; ++meshidx) {
                const unsigned __int64 globalmeshidx = loddata.meshindex + meshidx;
                CGMesh &mesh = slot.meshes[globalmeshidx];
                SGMeshRuntimeData meshdata;
                slot.resource.Resource()->GetMeshRuntimeData(globalmeshidx, meshdata);
                const unsigned __int64 numdrawsthismesh = meshdata.meshdata->numrenderparams;
                if (totaldraws + numdrawsthismesh > maxmeshes * 2) {
                    if (logdelay == 0) {
                        do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Ran out of space in the draw call data buffer needed to draw dynamic instances."); } while (0);
                        logdelay = 10;
                    }
                    break;
                }
                const unsigned int drawargoffset = totaldraws * drawargstride;
                renderer.AddInstanceMesh(mesh, rendererslot, slot.vpmask, bsphere.c, &drawargsbuff, drawargoffset, drawargstride, argstride,
                                         uint32_(slotidx));
                for (unsigned __int64 draw = 0; draw < numdrawsthismesh; ++draw) {
                    const CGRenderParams &params = meshdata.renderparams[draw];
                    drawcalldatacpu.Grow();
                    SDrawCallData &drawcall = drawcalldatacpu.GetLast();
                    drawcall.lookupidx = lodtypeidx * numvisbuffers;
                    drawcall.startindex = params.idxstart;
                    drawcall.numindices = params.idxcount;
                    ++totaldraws;
                }
            }
            visstart += numinstances * numvisbuffers;
            ++lodtypeidx;
        }
        totalinstances += numinstances;
    }
}
}

namespace NRadEngine {
void CGDynInstanceManager::QueryVisibility(unsigned __int64 startslot, unsigned __int64 numslots) {
    unsigned __int64 endslot = CMath::Min(startslot + numslots, visresults.Used());
    for (unsigned __int64 i = startslot; i < endslot; ++i) {
        visresults[i].vpmask = 0xffff;
    }
    if (CGlobal<CGLevelCache>::Instance()->HasVis()) {
        CGlobal<CGLevelCache>::Instance()->QueryVisRegions(insttypebspheres, visresults, startslot, endslot);
    }
}
}

namespace NRadEngine {
void CGDynInstanceManager::SetVisibleRegions(const unsigned short *indices, const COBB *obbs, const unsigned short *vpmasks, unsigned int numvisibleregions,
                                             unsigned int numtotalregions) {
    currnumregions = (indices && obbs && vpmasks) ? numvisibleregions : 0;
    currnumregions = CMath::Min(currnumregions, maxregions);
    SVisRegion *regionbuffer = regionbuff.Map<SVisRegion>();
    for (unsigned int visibleregionidx = 0; visibleregionidx < currnumregions; ++visibleregionidx) {
        const unsigned short regionidx = indices[visibleregionidx] & 0xfff;
        const COBB &obb = obbs[regionidx];
        SVisRegion region;
        region.center = obb.Center();
        region.vpmask = vpmasks[regionidx];
        region.conjorientation = C4VectorS16N(obb.Orientation().Conjugate());
        region.extents = C4HVector(C4Vector(obb.HalfDims(), obb.HalfDims().Mag()));
        regionbuffer[visibleregionidx] = region;
    }
    if (numtotalregions == 0) {
        SVisRegion region;
        region.center = C3Vector(0.0f);
        region.vpmask = 0xffffffff;
        region.conjorientation = C4VectorS16N(CQuaternion());
        region.extents = C4HVector(65000.0f, 65000.0f, 65000.0f, 65000.0f);
        regionbuffer[0] = region;
        currnumregions = 1;
    }
    regionbuff.Unmap();
}
}
namespace NRadEngine {
unsigned int GetInstanceVisIndexMain(unsigned __int64);
}

#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/cglightinstance.h"
#include "engine/libs/gs/cglight.h"
#include "engine/libs/gs/cgrendercollector.h"
#include "engine/libs/gs/cfrustumculler.h"
#include "engine/libs/scene/cupdatelists.h"
#include "engine/libs/gui/gui.h"
namespace NRadEngine {
void CGDynInstanceManager::CullInstanceTypes(const SCullContext &context)
{
    const unsigned int visidx = GetInstanceVisIndexMain(context.viewportidx);
    CSimpleTable<CFlagsT<unsigned int, 1> > &cullingstr = cullingstrs[visidx];
    for (unsigned __int64 i = 0; i < instances.Used(); ++i) {
        const unsigned int visible = context.culler.SphereVisible(insttypebspheres[i]);
        cullingstr[i / 32].SetTo_(i % 32, visible);
    }
}
}
namespace NRadEngine {
unsigned int GetInstanceVisIndexShadow(unsigned __int64);
}
namespace NRadEngine {
void CGDynInstanceManager::CullInstanceTypesShadow(const CGLightInstance &light)
{
    const unsigned int visidx = GetInstanceVisIndexShadow(light.ShadowMapIndex());
    CSimpleTable<CFlagsT<unsigned int, 1> > &cullingstr = cullingstrs[visidx];
    const C44Matrix &viewproj = light.ShadowViewProj();
    CFrustumCuller culler;
    culler.Prepare(viewproj, 0);
    for (unsigned __int64 i = 0; i < instances.Used(); ++i) {
        const unsigned int visible = culler.SphereVisible(insttypebspheres[i]);
        cullingstr[i / 32].SetTo_(i % 32, visible);
    }
}
}
namespace NRadEngine {
unsigned int GetInstanceVisIndexCascade(unsigned __int64, unsigned __int64, unsigned __int64);
}
namespace NRadEngine {
void CGDynInstanceManager::CullInstanceTypesCascade(const CGLightInstance &dirlight, unsigned __int64 vpidx, unsigned __int64 cascadeidx)
{
    const unsigned int smidx = dirlight.ShadowMapIndex();
    const unsigned int visidx = GetInstanceVisIndexCascade(vpidx, smidx, cascadeidx);
    CSimpleTable<CFlagsT<unsigned int, 1> > &cullingstr = cullingstrs[visidx];
    if (CGShadowMapPool::SDSMEnabled(*CGlobal<CGFullScreenEffectSettings>::ConstInstance())) {
        CMemory::Fill(&cullingstr[0], 0xff, cullingstr.Used() * sizeof(CFlagsT<unsigned int, 1>));
        return;
    }
    CGlobal<CGShadowMapPool> shadowmappool(0);
    const C44Matrix &viewproj = shadowmappool->CascadeViewProj(vpidx, smidx, cascadeidx);
    CFrustumCuller culler;
    culler.Prepare(viewproj, 0);
    for (unsigned __int64 i = 0; i < instances.Used(); ++i) {
        const unsigned int visible = culler.SphereVisibleOrthoIgnoreNearZ(insttypebspheres[i]);
        cullingstr[i / 32].SetTo_(i % 32, visible);
    }
}
}

namespace NRadEngine {

void CGDynInstanceManager::ApplyReflectionProbes(unsigned __int64 slotidx) {
    if (!visresults[slotidx].vpmask)
        return;
    const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
    unsigned int visible = 0;
    for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx) {
        const unsigned __int64 visidx = GetInstanceVisIndexMain(vpidx);
        if (cullingstrs[visidx][slotidx / 32].True_(slotidx % 32)) {
            visible = 1;
            break;
        }
    }
    if (!visible)
        return;
    SInstSlot &slot = *instances.GetValue(slotidx);
    const CSphere &allinstbounds = insttypebspheres[slotidx];
    const unsigned __int64 numinstances = slot.instdata.Used();
    if (numinstances == 0)
        return;
    float mindist = FLT_MAX;
    const CGScene *bestlevel = NULL;
    unsigned __int64 bestprobeidx = 0xffffffffffffffffull;
    for (const CGScene *level : CGlobal<CGLevelCache>(0)->Levels()) {
        if (!(level->ViewportMask() & slot.vpmask))
            continue;
        unsigned __int64 probeidx = 0xffffffffffffffffull;
        if (level->GetReflectionProbe(allinstbounds, 0, probeidx, mindist)) {
            bestlevel = level;
            bestprobeidx = probeidx;
        }
    }
    if (bestlevel == NULL) {
        unsigned __int64 probeidx = 0xffffffffffffffffull;
        const SGProbeResources *proberes = CGReflectionProbes::GetDefaultProbeBinding(probeidx);
        for (CGMesh &mesh : slot.meshes)
            mesh.SetReflectionProbeMap(proberes, 0);
        for (unsigned __int64 i = 0; i <= slot.instdata.LastUsed(); ++i) {
            if (slot.instdata.InUse(i))
                slot.internaldata[i].probeidx = uint32_(probeidx);
        }
    } else {
        const SGProbeResources *proberes = bestlevel->ReflectionProbes().ProbeResources();
        for (CGMesh &mesh : slot.meshes)
            mesh.SetReflectionProbeMap(proberes, 0);
        unsigned __int64 instidx = 0;
        for (unsigned __int64 i = 0; i <= slot.instdata.LastUsed(); ++i) {
            if (slot.instdata.InUse(i)) {
                unsigned __int64 probeidx = 0xffffffffffffffffull;
                if (numinstances > 1) {
                    CSphere sphere = bspherescpu[slot.instoffset + instidx];
                    float d = FLT_MAX;
                    bestlevel->GetReflectionProbe(sphere, 0, probeidx, d);
                } else {
                    probeidx = bestprobeidx;
                }
                slot.internaldata[i].probeidx = (unsigned int)probeidx;
                ++instidx;
            }
        }
    }
}
}

namespace NRadEngine {
void CGDynInstanceManager::AddRenderUniformsContext(::NRadEngine::CGRenderer &renderer) const
{
    ::NRadEngine::C44Matrix m;
    m.a0 = m.b1 = m.c2 = m.d3 = 1.0f;
    m.a1 = m.a2 = m.a3 = m.b0 = m.b2 = m.b3 = m.c0 = m.c1 = m.c3 = m.d0 = m.d1 = m.d2 = 0.0f;
    for (unsigned __int64 i = 0; i < instances.Used(); ++i)
    {
        ::NRadEngine::CGDynInstanceManager::SInstSlot *slot = instances.GetValue(i);
        slot->ructxt.SetWorldTransform(m, m, 0xffffffff);
        renderer.AddRenderUniformsContext(&slot->ructxt);
    }
}
}
namespace NRadEngine {
void CGDynInstanceManager::AddTextureStreamingSamples(const SCullContext &cullctxt, unsigned __int64 slotidx) const
{
    const SInstSlot *slot = instances.GetValue(slotidx);
    const CGTextureStreaming &texstreaming = slot->resource.TextureStreaming();
    if (cullctxt.viewportidx == 0)
        texstreaming.ResetSamplePositions();
    const unsigned int viewportbit = 1 << (unsigned int)cullctxt.viewportidx;
    if ((slot->vpmask & viewportbit) == 0 || (visresults[slotidx].vpmask & viewportbit) == 0)
        return;
    unsigned int instidx = 0;
    const unsigned __int64 lastused = slot->instdata.LastUsed();
    for (unsigned __int64 i = 0; i <= lastused; ++i) {
        texstreaming.AddSamplePosition(cullctxt.campos, bspherescpu[slot->instoffset + instidx]);
        ++instidx;
    }
}
}

namespace NRadEngine {
extern template unsigned int CSimpleKeyTable<CGDynInstanceManager::SInstSlot *, CSimpleTable, unsigned __int64>::FindKey(unsigned __int64, unsigned __int64 &);

int CGDynInstanceManager::LoadInstanceSlot(CSymbol64 space, CSymbol64 assetid, unsigned int maxinstances, CAllocator &alloc) {
    CSpinLocker _locker(lock, 0, 1);
    unsigned __int64 key = (unsigned __int64)(__int64)space ^ (unsigned __int64)(__int64)assetid;
    unsigned __int64 slotidx = (unsigned __int64)-1;
    if (instances.FindKey(key, slotidx))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgdyninstancemanager.cpp", 1596, RAD_SYM("RAD:CODE ERROR"), "An instance slot of name '%s:%s' already exists!", space.String(), assetid.String());
    if (instances.Unused() == 0)
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgdyninstancemanager.cpp", 1600, RAD_SYM("RAD:CODE ERROR"), "Exceeded the number of allocated dynamic instance slots! Bump the maximum count 'kMaxDynamicInstanceSlots' in config.ini");
    CAllocatorSelect _sel(&alloc);
    SInstSlot *newslot = RAD_NEW_IN_(alloc, SInstSlot)();
    instances.AddKeyAtIndex(key, newslot, slotidx);
    newslot->alloc = &alloc;
    newslot->instdata.Initialize(maxinstances, &alloc);
    newslot->internaldata.InitConstruct(maxinstances, 0, &alloc);
    newslot->usedindices.Init(maxinstances, 0, &alloc);
    newslot->ructxt.Initialize(1);
    newslot->resource.SetMaxTexStreamingSamples(maxinstances);
    RAD_CHECK_RETURN(newslot->resource.LoadAndInit(assetid, 0));

    unsigned __int64 numdefprobes = 0;
    const SGProbeResources *defprobes = CGReflectionProbes::GetDefaultProbeBinding(numdefprobes);
    const SGLightMapTextures *deflightmaps = CGLightMaps::GetDefaultLightMaps();
    const CGMeshListData &meshlist = newslot->resource.Resource()->MeshListData();
    const CGLightMaps &lightmaps = newslot->resource.LightMaps();
    const SGLightMapTextures *lightmaptextures = lightmaps.LightMaps();
    const unsigned __int64 numlightmaps = lightmaps.NumLightMaps();
    unsigned __int64 nummeshes = meshlist.meshes.Used();
    newslot->meshes.InitConstruct(nummeshes, 0, &alloc);
    CBox aabb;
    for (unsigned __int64 i = 0; i < nummeshes; ++i) {
        CGMesh &mesh = newslot->meshes[i];
        SGMeshInit meshinit;
        meshinit.dyninstlist = newslot->resource.Resource();
        meshinit.specprobes = defprobes;
        meshinit.bonecache = nullptr;
        meshinit.scenematerials = &newslot->resource.Materials();
        meshinit.shadersets = &newslot->resource.ShaderSets();
        meshinit.drawdataallocator = nullptr;
        meshinit.dirlightbuffer = nullptr;
        meshinit.meshidx = i;
        meshinit.enablepropedit = 0;
        meshinit.instanced = 1;
        meshinit.dynamicinstancing = 1;
        meshinit.transfcbuffer = &newslot->ructxt.TransformUniforms().ConstantBuffer();
        meshinit.reflcbuffer = &newslot->ructxt.ReflectionProbesUniforms().ConstantBuffer();
        RAD_CHECK_RETURN(mesh.Initialize(meshinit));
        const CTableXT<CGDrawDataSet> &drawdatasets = mesh.DrawDataSets();
        for (unsigned __int64 j = 0; j < drawdatasets.Used(); ++j) {
            CGMaterial::EMaterialType mattype = drawdatasets[j].MaterialType();
            newslot->transparent |= CGMaterial::IsTransparentMaterialType(mattype);
        }
        if (i == 0)
            aabb = meshlist.meshes[i].aabb;
        else
            aabb.Add(meshlist.meshes[i].aabb);
        const unsigned int lightmapidx = mesh.LightMapIndex();
        if (lightmapidx < numlightmaps)
            mesh.SetLightMap(&lightmaptextures[lightmapidx]);
        else
            mesh.SetLightMap(deflightmaps);
    }
    newslot->meshaabb = aabb;
    newslot->meshbsphere = CSphere::Bounding(aabb);
    visresults.SetUsed(visresults.Used() + 1);
    insttypebspheres.SetUsed(insttypebspheres.Used() + 1);
    dirtyflag = 1;
    return 0;
}
}

namespace NRadEngine {
extern template unsigned int CSimpleKeyTable<CGDynInstanceManager::SInstSlot *, CSimpleTable, unsigned __int64>::FindKey(unsigned __int64, unsigned __int64 &);

int CGDynInstanceManager::UnloadInstanceSlot(CSymbol64 space, CSymbol64 assetid) {
    CSpinLocker _locker(lock, 0, 1);
    unsigned __int64 key = (unsigned __int64)(__int64)space ^ (unsigned __int64)(__int64)assetid;
    unsigned __int64 slotidx;
    if (!instances.FindKey(key, slotidx))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgdyninstancemanager.cpp", 1694, RAD_SYM("RAD:CODE ERROR"), "Instance slot '%s:%s' not found!", space.String(), assetid.String());
    return UnloadSlot(slotidx);
}
}
namespace NRadEngine {

inline int CGDynInstanceManager::UnloadAllInstanceSlots() {
    CSpinLocker l_(lock, 0, 1);
    while (instances.Used() > 0)
        RAD_RETURN_ON_ERROR(UnloadSlot(0));
    return 0;
}
}

namespace NRadEngine {
CGDynInstanceManager::SHandle CGDynInstanceManager::AllocInstance(CSymbol64 space, CSymbol64 assetid) {
    CSpinLocker _locker(lock, 0, 1);
    unsigned __int64 key = (unsigned __int64)(__int64)space ^ (unsigned __int64)(__int64)assetid;
    unsigned __int64 slotidx;
    if (!instances.FindKey(key, slotidx))
        return SHandle();
    SInstSlot *slot = instances.GetValue(slotidx);
    if (slot->instdata.Used() == slot->instdata.Max())
        return SHandle();
    unsigned __int64 instidx = slot->instdata.Grow();
    if (instidx == (unsigned __int64)-1)
        return SHandle();
    slot->instdata[instidx] = SInstanceData();
    slot->internaldata[instidx] = SInternalData();
    dirtyflag = 1;
    return SHandle(key, instidx);
}
}

namespace NRadEngine {
unsigned __int64 CGDynInstanceManager::FreeInstance(const SHandle &handle) {
    if (!handle.Valid())
        return 0;
    CSpinLocker _locker(lock, 0, 1);
    unsigned __int64 slotidx = instances.FindKey(handle.slotkey);
    SInstSlot *slot = instances.GetValue(slotidx);
    slot->instdata.Free(handle.instidx);
    dirtyflag = 1;
    return slot->instdata.Used();
}
}
namespace NRadEngine {
CBox CGDynInstanceManager::LocalAABB(const SHandle &handle) const {
    CBox result;
    if (!handle.Valid()) return result;
    unsigned __int64 slotidx = instances.FindKey(handle.slotkey);
    RAD_ASSERT(slotidx != (unsigned __int64)-1);
    SInstSlot *slot = instances.GetValue(slotidx);
    if (slot) {
        result = slot->meshaabb;
    } else {
        RAD_ASSERT(false);
        return result;
    }
    return result;
}
}

namespace NRadEngine {
CBox CGDynInstanceManager::LocalAABB(CSymbol64 gamespace, CSymbol64 assetname) const {
    CBox result;
    unsigned __int64 key = (unsigned __int64)(__int64)gamespace ^ (unsigned __int64)(__int64)assetname;
    unsigned __int64 slotidx;
    if (!instances.FindKey(key, slotidx))
        return result;
    SInstSlot *slot = instances.GetValue(slotidx);
    if (slot)
        return slot->meshaabb;
    return result;
}
}

namespace NRadEngine {
template unsigned int CSimpleKeyTable<CGDynInstanceManager::SInstSlot *, CSimpleTable, unsigned __int64>::FindKey(unsigned __int64, unsigned __int64 &);
}
namespace NRadEngine {
void CGDynInstanceManager::UpdateInstance(const SHandle &handle, const SInstanceData &data)
{
    const unsigned __int64 slotidx = instances.FindKey(handle.slotkey);
    SInstSlot *slot = instances.GetValue(slotidx);
    SInstanceData &instdata = slot->instdata[handle.instidx];
    SInternalData &internaldata = slot->internaldata[handle.instidx];
    internaldata.prevtransform = internaldata.teleported ? data.transform : instdata.transform;
    instdata = data;
    internaldata.teleported = 0;
}
void CGDynInstanceManager::SetTeleported(const SHandle &handle)
{
    const unsigned __int64 slotidx = instances.FindKey(handle.slotkey);
    SInstSlot *slot = instances.GetValue(slotidx);
    slot->internaldata[handle.instidx].teleported = 1;
}
void CGDynInstanceManager::Render(const SRenderContext &context) const
{
    C44Matrix transform;
    transform.Identity();
    SGMeshRenderContext renderercontext(*context.collector, transform, 0);
    renderer.Render(renderercontext);
}
void CGDynInstanceManager::RenderShadows(const SRenderContext &context, const CGLightInstance &light) const
{
    const unsigned int mask = light.Light().ShadowDrawMask();
    SGMeshShadowRenderContext renderercontext(*context.collector, 0, light.ShadowMapIndex(), mask, 0.0f);
    renderer.RenderShadow(renderercontext);
}
void CGDynInstanceManager::RenderCascadeShadows(const SRenderContext &context) const
{
    SGMeshCascadeRenderContext renderercontext(*context.collector, 0, 0xffffffff, 0.0f, 0, 0xffffffff);
    renderer.RenderShadowCascade(renderercontext);
}
}
