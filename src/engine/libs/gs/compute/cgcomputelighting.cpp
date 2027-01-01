#ifdef LEQ_ANDROID
#include <stdlib.h>
#include "leq_platform.h"
#include "leq_test.h"
#endif
#include "engine/libs/gs/cglightinstance.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/data/sgirradiancevolumedata.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/gs/cgdebugrenderoptions.h"
#include "engine/libs/gs/cglight.h"
#include "engine/libs/gs/lighttypes.h"
#include "engine/libs/gs/cgsceneresource.h"

#include "engine/libs/numerics/c2vector.h"
#include "engine/libs/numerics/c3vector.h"
#include "engine/libs/numerics/halfvectors.h"
#include <stddef.h>
namespace NRadEngine { struct SGAOVolume; }
namespace NRadEngine {
struct SGLightClusterBounds {
public:
    ::NRadEngine::C4VectorS16N orientation;
    float xyscale;
    float zscale;
    ::NRadEngine::C3Vector position;
    unsigned int zclusterrange;
};
}
static_assert(sizeof(::NRadEngine::SGLightClusterBounds) == 32, "sizeof NRadEngine::SGLightClusterBounds");
static_assert(offsetof(::NRadEngine::SGLightClusterBounds, orientation) == 0, "offsetof NRadEngine::SGLightClusterBounds::orientation");
static_assert(offsetof(::NRadEngine::SGLightClusterBounds, xyscale) == 8, "offsetof NRadEngine::SGLightClusterBounds::xyscale");
static_assert(offsetof(::NRadEngine::SGLightClusterBounds, zscale) == 12, "offsetof NRadEngine::SGLightClusterBounds::zscale");
static_assert(offsetof(::NRadEngine::SGLightClusterBounds, position) == 16, "offsetof NRadEngine::SGLightClusterBounds::position");
static_assert(offsetof(::NRadEngine::SGLightClusterBounds, zclusterrange) == 28, "offsetof NRadEngine::SGLightClusterBounds::zclusterrange");
namespace NRadEngine {
struct SGAOVolumeConstants {
public:
    unsigned int numaovolumes;
    unsigned int aovolumeoffset;
    ::NRadEngine::C2Vector outputsize;
};
}
static_assert(sizeof(::NRadEngine::SGAOVolumeConstants) == 16, "sizeof NRadEngine::SGAOVolumeConstants");
static_assert(offsetof(::NRadEngine::SGAOVolumeConstants, numaovolumes) == 0, "offsetof NRadEngine::SGAOVolumeConstants::numaovolumes");
static_assert(offsetof(::NRadEngine::SGAOVolumeConstants, aovolumeoffset) == 4, "offsetof NRadEngine::SGAOVolumeConstants::aovolumeoffset");
static_assert(offsetof(::NRadEngine::SGAOVolumeConstants, outputsize) == 8, "offsetof NRadEngine::SGAOVolumeConstants::outputsize");
namespace NRadEngine {
struct SZDepthCompare {
public:
    static __int64 Compare(const ::NRadEngine::SGAOVolume &, const ::NRadEngine::SGAOVolume &);
};
}
static_assert(sizeof(::NRadEngine::SZDepthCompare) == 1, "sizeof NRadEngine::SZDepthCompare");
#include "gs/cgrendertexture.h"
#include "gs/cgrawinterface.h"
#include "gs/cgrenderconfig.h"
#include "gs/cgcomputebarrier.h"
#include "gs/cgrenderer.h"
#include "gs/cgrendertargetmanager.h"
#include "gs/cgarealightinstance.h"
#include "gs/data/cgfullscreeneffectsettings.h"
#include "numerics/ccolor3f.h"
#include "numerics/ccone.h"
#include "numerics/csphere.h"
#include "numerics/intersections.h"
#include "containers/csimpletable.h"
#include "gs/cggpulabel.h"
#include "gs/cgs.h"
#include "gs/data/cgshape.h"
#include "essentials/cmemorycontext.h"
#include "error/errormacros.h"
#include "gs/cgrendertargetallocator.h"
#include "gs/cgshadowmappool.h"
#include "gs/cgengineresources.h"
#include "gs/cgfog.h"
#include "essentials/safecast.h"
#include "archive/carchive.h"

namespace NRadEngine {
static CSymbol64 kAOVolumesCS = RAD_SYM("aovolumes");
static CSymbol64 kAOClearCS = RAD_SYM("aoclear");
static CSymbol64 kAOUpscaleCS[] = {RAD_SYM("aoupscale"), RAD_SYM("aoupscale_msaa2x"), RAD_SYM("aoupscale_msaa4x")};
extern const CSymbol64 kDefaultDepth;
extern const CSymbol64 kLowResAO;
extern const CSymbol64 kAmbientOcclusion;
extern const CSymbol64 kVtxNormalsMap;
extern const CSymbol64 kLowResOpaqueDepth;
extern const CSymbol64 kNonMSAADepth;
}

#include "engine/libs/gs/cgengineuniforms.h"
#include "engine/libs/numerics/cmath.h"

namespace NRadEngine {
static void InitPointLightMesh(CGBuffer &vb, CGBuffer &ib, float &scale)
{
    const unsigned short divisions = 8;
    const unsigned __int64 numverts = CGShape::NumVerticesForSolidSphere(divisions);
    const unsigned __int64 numindices = CGShape::NumIndicesForSolidSphere(divisions);
    CSimpleTable<C3Vector> sphereverts;
    sphereverts.Init(numverts, 0, &CMemoryContext::System());
    sphereverts.SetUsed(numverts);
    CSimpleTable<unsigned short> sphereindices;
    sphereindices.Init(numindices, 0, &CMemoryContext::System());
    sphereindices.SetUsed(numindices);
    unsigned short vbidx = 0;
    unsigned short ibidx = 0;
    CGShape::SetupIndexedSolidSphere(vbidx, ibidx, &sphereverts[0], &sphereindices[0], &scale, divisions);
    SGStructuredBufferInit vbinit;
    vbinit.stride = sizeof(C3Vector);
    vbinit.numelements = numverts;
    vbinit.data = sphereverts.Get();
    vbinit.name = "Point Light Cluster Vertex Buffer";
    vb.Initialize(vbinit, CMemoryContext::GpuStack());
    SGIndexBufferInit ibinit;
    ibinit.numelements = numindices;
    ibinit.ibtype = eIB_U16;
    ibinit.data = sphereindices.Get();
    ibinit.name = "Point Light Cluster Index Buffer";
    ib.Initialize(ibinit, CMemoryContext::GpuStack());
}
}

namespace NRadEngine {
static void InitSpotLightMesh(CGBuffer &vb, CGBuffer &ib, float &scale)
{
    const unsigned __int64 numverts = 22;
    const unsigned __int64 numindices = 120;
    C3Vector coneverts[numverts];
    unsigned short coneindices[numindices] = {};
    unsigned short vbidx = 0;
    unsigned short ibidx = 0;
    CGShape::SetupIndexedSolidCone(vbidx, ibidx, &coneverts[0], &coneindices[0], &scale);
    SGStructuredBufferInit vbinit;
    vbinit.stride = sizeof(C3Vector);
    vbinit.numelements = numverts;
    vbinit.data = coneverts;
    vbinit.name = "Spot Light Cluster Vertex Buffer";
    vb.Initialize(vbinit, CMemoryContext::GpuStack());
    SGIndexBufferInit ibinit;
    ibinit.numelements = numindices;
    ibinit.ibtype = eIB_U16;
    ibinit.data = coneindices;
    ibinit.name = "Spot Light Cluster Index Buffer";
    ib.Initialize(ibinit, CMemoryContext::GpuStack());
}
}

namespace NRadEngine {
static C2Vector PointLightZBounds(const CGLightInstance *light, float meshscale, const C44Matrix &viewmat, float camradius, unsigned int &intersectscamera)
{
    const CSphere &sphere = light->BoundingSphereWS();
    C3Vector center = sphere.c * viewmat;
    float radius = sphere.r * meshscale;
    intersectscamera = IntersectsSphereSphere(CSphere(C3Vector(0.0f), camradius), CSphere(center, radius));
    return C2Vector(center.z - radius, center.z + radius);
}
}

namespace NRadEngine {
static C2Vector SpotLightZBounds(const CGLightInstance *light, float meshscale, const C44Matrix &viewmat, float camradius, unsigned int &intersectscamera)
{
    const CCone &cone = light->BoundingConeWS();
    C3Vector t = cone.t * viewmat;
    C3Vector d = cone.d * static_cast<C33Matrix>(viewmat);
    float h = cone.h * meshscale;
    float r = cone.r * meshscale;
    C3Vector endpoint = t + h * d;
    const float coshalfangle = light->Light().OuterPenumbra();
    const float sinhalfangle = CMath::Sqrt(1.0f - coshalfangle * coshalfangle);
    intersectscamera = IntersectsSphereCone(t, endpoint, coshalfangle, sinhalfangle, CSphere(C3Vector(0.0f), camradius));
    C3Vector q = C3Vector::Cross(C3Vector::Normalize(C3Vector::Cross(C3Vector(0.0f, 0.0f, 1.0f), d)), d);
    float qmax = endpoint.z - r * q.z;
    float qmin = endpoint.z + r * q.z;
    return C2Vector(CMath::Min(t.z, qmin), CMath::Max(t.z, qmax));
}
}

namespace NRadEngine {

static void SetupClusteredLightData(CGComputeLighting::SGViewportData &vpdata, unsigned __int64 vpidx, const C3Vector &campos, const float *lightmeshscales,
                                    SGForwardLight *lightbuffer, SGLightClusterBounds *boundsbuffer, unsigned short *lightidxbuffer)
{
    const unsigned __int64 maxviewportlights = 64;
    const unsigned __int64 maxtypelights = 32;
    const unsigned short numclustersz = 16;
    const unsigned short lastclusterz = 15;
    const CGlobal<CGRenderer> renderer(0);
    const C44Matrix &viewmat = renderer->GetView(vpidx, eRenderViewMono);
    const C44Matrix &projinvmat = renderer->GetProjInv(vpidx, eRenderViewMono);
    const float nearclip = renderer->GetNearClip(vpidx);
    const float farclip = renderer->GetFarClip(vpidx);
#ifdef LEQ_ANDROID
    // quest3: the depth slices of the light grid end after a few metres, not at the far plane (57 km: everything was in slice 0); the shaders follow in dxvk_leq_slices.h
    static const float slicemetres = [] {
        const char *e = getenv("LEQ_SLICE");
        const float v = e ? (float)atof(e) : 16.0f;
        NLeq::Log("light grid: 16 depth slices up to %.0f m (0: up to the far plane)\n", v);
        return v;
    }();
    const float slicepad = slicemetres > 0.0f ? 0.1f : 0.0f;  // the eyes are not where the mono view is
    const float invcliprange = 1.0f / (slicemetres > 0.0f ? slicemetres - nearclip : farclip - nearclip);
#else
    const float slicepad = 0.0f;
    const float invcliprange = 1.0f / (farclip - nearclip);
#endif
    C4Vector nearplanecorner(1.0f, -1.0f, 0.0f, 1.0f);
    nearplanecorner *= projinvmat;
    nearplanecorner /= nearplanecorner.w;
    const float camradius = nearplanecorner.To3D().Mag();
    for (unsigned __int64 type = 0; type < kNumClusteredLightTypes; ++type) {
        const unsigned __int64 numlights = vpdata.lights[type].Used();
        const unsigned __int64 bufoffset = vpidx * maxviewportlights + type * maxtypelights;
        unsigned short intersectinglights[maxtypelights];
        unsigned short nonintersectinglights[maxtypelights];
        unsigned int numintersectinglights = 0;
        unsigned int numnonintersectinglights = 0;
        for (unsigned __int64 i = 0; i < numlights; ++i) {
            const CGLightInstance *light = vpdata.lights[type][i];
            const unsigned __int64 lightidx = bufoffset + i;
            float camdistfade = light->CalcCameraDistanceFade(campos);
            lightbuffer[lightidx].SetFromLight(light, camdistfade);
            const CTransfQS &transform = light->Transform();
            const float xyscale = transform.S().x;
            const float zscale = transform.S().z;
            const C3Vector &position = transform.T();
            SGLightClusterBounds &bounds = boundsbuffer[lightidx];
            bounds.orientation = C4VectorS16N(transform.R());
            bounds.xyscale = xyscale;
            bounds.zscale = zscale;
            bounds.position = position;
            C2Vector zbounds(0.0f);
            unsigned int intersectscamera = 0;
            if (type == ePointLight)
                zbounds = PointLightZBounds(light, lightmeshscales[ePointLight], viewmat, camradius, intersectscamera);
            else if (type == eSpotLight)
                zbounds = SpotLightZBounds(light, lightmeshscales[eSpotLight], viewmat, camradius, intersectscamera);
            zbounds.x = CMath::Saturate((zbounds.x - slicepad - nearclip) * invcliprange);
            zbounds.y = CMath::Saturate((zbounds.y + slicepad - nearclip) * invcliprange);
            const unsigned short zmin = CMath::Min((unsigned short)(unsigned int)(zbounds.x * numclustersz), lastclusterz);
            const unsigned short zmax = CMath::Min((unsigned short)(unsigned int)(zbounds.y * numclustersz), lastclusterz);
            bounds.zclusterrange = zmin | (zmax << 16);
#ifdef LEQ_ANDROID
            if (NLeq::gAllSlices)
                bounds.zclusterrange = lastclusterz << 16;
#endif
            if (intersectscamera)
                intersectinglights[numintersectinglights++] = (unsigned short)lightidx;
            else
                nonintersectinglights[numnonintersectinglights++] = (unsigned short)lightidx;
        }
        unsigned __int64 currbufferidx = bufoffset;
        for (unsigned int i = 0; i < numintersectinglights; ++i)
            lightidxbuffer[currbufferidx++] = intersectinglights[i];
        for (unsigned int i = 0; i < numnonintersectinglights; ++i)
            lightidxbuffer[currbufferidx++] = nonintersectinglights[i];
        vpdata.intersectscount[type] = numintersectinglights;
    }
}
}

namespace NRadEngine {
void CGComputeLighting::ComputeAOVolumes(CGSComputeContext &cctxt, unsigned __int64 viewportidx)
{
    const SGViewportData &vpdata = viewports[viewportidx];
    SGTextureOutput outputs[] = {aovolumetarget->textureoutput, lowresdepth->textureoutput};
    CGComputeBarrierT<CGSComputeContext> barrier(cctxt, NULL, 0, outputs, 2);
    const SGComputeShader &cs = aovolumecs.Shader();
    CGRawInterface::SetComputeShader(cctxt, cs);
    const CGlobal<CGRenderTargetManager> rtmanager(0);
    C2iVector outputsize = aovolumetarget->Size();
    C2iVector displaysize = rtmanager->DisplaySize();
    C2iVector vpoffset(0);
    C2Vector vpfraction = CGRenderConfig::ViewportFraction(viewportidx, displaysize, vpoffset);
    outputsize = CGRenderConfig::ComputeFractionalViewportSize(outputsize, vpoffset, displaysize, vpfraction);
    SGAOVolumeConstants constants;
    constants.numaovolumes = (unsigned int)vpdata.aovolumes.Used();
    constants.aovolumeoffset = (unsigned int)(viewportidx * 128);
    constants.outputsize = C2Vector(outputsize);
    aovolumecbuffer.MapAndSetData(constants);
    aovolumecbuffer.ConstantBufferBind(cctxt);
    CGRawInterface::SetCSInputTextures(cctxt, nonmsaadepth->Texture(), normalstarget->Texture(), 0);
    CGRawInterface::SetCSInputBuffers(cctxt, aovolumebuffer.BufferInput(), 2);
    CGRawInterface::SetCSOutputTextures(cctxt, outputs, 2, 0);
    const unsigned int dispatchx = CGRawInterface::DispatchSize(16, outputsize.x);
    const unsigned int dispatchy = CGRawInterface::DispatchSize(16, outputsize.y);
    CGRawInterface::Dispatch(cctxt, dispatchx, dispatchy, 1);
    CGRawInterface::UnbindCSInputs(cctxt, 3);
    CGRawInterface::UnbindCSOutputs(cctxt, 2);
}
}

namespace NRadEngine {
void CGComputeLighting::UpscaleAO(CGSComputeContext &cctxt, unsigned __int64)
{
    const SGComputeShader &cs = aoupscalecs[CGRenderConfig::MSAAMode()].Shader();
    CGRawInterface::SetComputeShader(cctxt, cs);
    CGRawInterface::SetCSInputTextures(cctxt, depth->Texture(), normalstarget->Texture(), lowresdepth->Texture(), aovolumetarget->Texture(), 0);
    CGRawInterface::SetCSSamplers(cctxt, CGRawInterface::LinearClampSampler(), 0);
    CGRawInterface::SetCSOutputTextures(cctxt, aoupscaletarget->TextureOutput(), 0);
    const unsigned int dispatchx = CGRawInterface::DispatchSize(8, (unsigned int)aoupscaletarget->Width());
    const unsigned int dispatchy = CGRawInterface::DispatchSize(8, (unsigned int)aoupscaletarget->Height());
    CGRawInterface::Dispatch(cctxt, dispatchx, dispatchy, 1);
    CGRawInterface::UnbindCSInputs(cctxt, 4);
    CGRawInterface::UnbindCSOutputs(cctxt, 1);
}
}

namespace NRadEngine {
void CGComputeLighting::ClearAO(CGSComputeContext& context)
{
    CGRawInterface::SetComputeShader(context, aoclearcs.shader);
    CGRawInterface::SetCSOutputTextures(context, aoupscaletarget->textureoutput, 0);
    const unsigned int dispatchx = CGRawInterface::DispatchSize(8, aoupscaletarget->Width());
    const unsigned int dispatchy = CGRawInterface::DispatchSize(8, aoupscaletarget->Height());
    CGRawInterface::Dispatch(context, dispatchx, dispatchy, 1);
    CGRawInterface::UnbindCSOutputs(context, 1);
}
}

namespace NRadEngine {
CGComputeLighting::CGComputeLighting()
    : currentdirlight(NULL), depth(NULL), aovolumetarget(NULL), aoupscaletarget(NULL), normalstarget(NULL), lowresdepth(NULL), nonmsaadepth(NULL),
      aocleared(0), padding(0)
{
    totalnumarealights = 0;
    for (unsigned __int64 i = 0; i < 2; ++i)
        lightmeshscale[i] = 0.0f;
    numpotentialdirlights = 0;
    for (unsigned __int64 i = 0; i < 14; ++i)
        potentialdirlights[i] = NULL;
}
}

namespace NRadEngine {
CGComputeLighting::~CGComputeLighting() {}
}

namespace NRadEngine {
int CGComputeLighting::Initialize()
{
    CAllocator &allocator = CMemoryContext::System();
    CAllocator &gpuallocator = CMemoryContext::GpuStack();
    CArchive *archive = CGlobal<CArchive>::Instance();
    RAD_RETURN_ON_ERROR(OnResize());
    CGlobal<CGRenderTargetManager> rtmanager(0);
    depth = rtmanager->FindDepthBuffer(kDefaultDepth);
    if (CGRenderConfig::EnableDynamicLighting()) {
        InitPointLightMesh(lightmeshvb[0], lightmeshib[0], lightmeshscale[0]);
        InitSpotLightMesh(lightmeshvb[1], lightmeshib[1], lightmeshscale[1]);
        RAD_RETURN_ON_ERROR(clustervs.Initialize(RAD_SYM("clustergen_vs"), archive, allocator, NULL));
        RAD_RETURN_ON_ERROR(clustervs_stereo.Initialize(RAD_SYM("clustergen_vs_stereo"), archive, allocator, NULL));
        const CMemBlock *semantics = clustervs.Semantics();
        RAD_RETURN_ON_ERROR(clusterps_front.Initialize(RAD_SYM("clustergen_ps_front"), archive, allocator, semantics));
        RAD_RETURN_ON_ERROR(clusterps_back.Initialize(RAD_SYM("clustergen_ps_back"), archive, allocator, semantics));
        RAD_RETURN_ON_ERROR(clusterps_intersect.Initialize(RAD_SYM("clustergen_ps_intersect"), archive, allocator, semantics));
        SGStructuredBufferInit init;
        init = SGStructuredBufferInit(NULL, sizeof(SGAreaLight), 256, 1, 0, 0, 0, 0, "Area Lights buffer");
        arealightsbuffer.Initialize(init, gpuallocator);
        rtmanager->RegisterBuffer(kAreaLights, &arealightsbuffer);
    }
    rtmanager->RegisterBuffer(kClusteredLights, &lightsbuffer);
    rtmanager->RegisterBuffer(kLightClusters, &lightclusterbuffer);
    SGStructuredBufferInit init;
    init = SGStructuredBufferInit(NULL, sizeof(SGForwardLight), 32, 1, 0, 0, 0, 0, "Sorted irradiance dir lights buffer");
    sortedirrdlbuffer.Initialize(init, gpuallocator);
    RAD_RETURN_ON_ERROR(particlelightingcs.Initialize(RAD_SYM("pointspritelighting_cs"), archive, allocator, NULL));
    rtmanager->RegisterBuffer(kAOVolumes, &aovolumebuffer);
    if (CGRenderConfig::EnableAOVolumes()) {
        RAD_RETURN_ON_ERROR(aovolumecs.Initialize(kAOVolumesCS, archive, allocator, NULL));
        RAD_RETURN_ON_ERROR(aoclearcs.Initialize(kAOClearCS, archive, allocator, NULL));
        for (unsigned __int64 i = 0; i < 3; ++i)
            RAD_RETURN_ON_ERROR(aoupscalecs[i].Initialize(kAOUpscaleCS[i], archive, allocator, NULL));
        aovolumetarget = rtmanager->FindRenderTexture(kLowResAO);
        aoupscaletarget = rtmanager->FindRenderTexture(kAmbientOcclusion);
        normalstarget = rtmanager->FindRenderTexture(kVtxNormalsMap);
        lowresdepth = rtmanager->FindRenderTexture(kLowResOpaqueDepth);
        nonmsaadepth = rtmanager->FindDepthBuffer(kNonMSAADepth);
    }
    if (CGRenderConfig::EnableDynamicLighting()) {
        SGConstantBufferInit clustercbinit;
        clustercbinit.dynamic = 1;
        clustercbinit.lifetime = eTemporary;
        clustercbinit.slot = eUpdatePerDraw;
        clustercbinit.size = sizeof(SGClusterConstants);
        clustercbuffer.Initialize(clustercbinit, gpuallocator);
    }
    if (CGRenderConfig::EnableAOVolumes()) {
        SGConstantBufferInit aocbinit;
        aocbinit.dynamic = 1;
        aocbinit.lifetime = eTemporary;
        aocbinit.slot = eUpdatePerDraw;
        aocbinit.size = sizeof(SGAOVolumeConstants);
        aovolumecbuffer.Initialize(aocbinit, gpuallocator);
    }
    plightconsts.Initialize(gpuallocator, eTemporary);
    for (unsigned int i = 0; i < 4; ++i)
        computelabels[i].Init(CMemoryContext::Shared(), 0, MakeTStrPrintF<512>("Lighting Async %u", i).Ascii());
    RAD_RETURN_ON_ERROR(InitializePS());
    return 0;
}
}

namespace NRadEngine {

int CGComputeLighting::Shutdown()
{
    RAD_RETURN_ON_ERROR(ShutdownPS());
    lightsbuffer.Shutdown();
    plightsbuffer.Shutdown();
    lightboundsbuffer.Shutdown();
    lightclusterbuffer.Shutdown();
    lightindexbuffer.Shutdown();
    aovolumebuffer.Shutdown();
    RAD_RETURN_ON_ERROR(clusterdepth.Destroy());
    clustervs.Shutdown();
    clustervs_stereo.Shutdown();
    clusterps_front.Shutdown();
    clusterps_back.Shutdown();
    clusterps_intersect.Shutdown();
    for (unsigned __int64 i = 0; i < 2; ++i) {
        lightmeshvb[i].Shutdown();
        lightmeshib[i].Shutdown();
    }
    sortedirrdlbuffer.Shutdown();
    arealightsbuffer.Shutdown();
    depth = NULL;
    particlelightingcs.Shutdown();
    aovolumecs.Shutdown();
    aoclearcs.Shutdown();
    for (unsigned __int64 i = 0; i < 3; ++i)
        aoupscalecs[i].Shutdown();
    clustercbuffer.Shutdown();
    aovolumecbuffer.Shutdown();
    plightconsts.Shutdown();
    for (unsigned __int64 i = 0; i < 4; ++i)
        computelabels[i].Reset();
    return 0;
}
}

namespace NRadEngine {
void CGComputeLighting::SubmitBegin()
{
    irradiancetextures.RemoveAll();
    const unsigned __int64 numviewports = viewports.Used();
    for (unsigned __int64 i = 0; i < numviewports; ++i) {
        SGViewportData &vpdata = viewports[i];
        for (unsigned __int64 type = 0; type < kNumClusteredLightTypes; ++type) {
            vpdata.lights[type].RemoveAll();
            vpdata.totalnumlights[type] = 0;
            vpdata.intersectscount[type] = 0;
        }
        vpdata.aovolumes.RemoveAll();
        vpdata.totalnumplights = 0;
        vpdata.totalnumao = 0;
        for (unsigned __int64 type = 0; type < kNumLightTypes; ++type)
            vpdata.plights[type].RemoveAll();
    }
    for (unsigned __int64 i = 0; i < 3; ++i)
        arealights[i].RemoveAll();
    totalnumarealights = 0;
}
}

namespace NRadEngine {
void CGComputeLighting::SubmitEnd() {}
}
inline __int64 NRadEngine::SZDepthCompare::Compare(const SGAOVolume &a, const SGAOVolume &b) {
    if (a.position.z < b.position.z)
        return -1;
    else if (CMath::FuzzyCmpEQ(a.position.z, b.position.z, 4.76837158e-07f))
        return 0;
    else
        return 1;
}

namespace NRadEngine {
void CGComputeLighting::UpdateBuffers()
{
    const CGlobal<CGRenderer> renderer(0);
    if (CGRenderConfig::EnableDynamicLighting()) {
        SGForwardLight *lightdata = lightsbuffer.Map<SGForwardLight>();
        SGLightClusterBounds *boundsdata = lightboundsbuffer.Map<SGLightClusterBounds>();
        unsigned short *lightidxdata = lightindexbuffer.Map<unsigned short>();
        SGForwardLight *plightdata = plightsbuffer.Map<SGForwardLight>();
        const unsigned __int64 numviewports = viewports.Used();
        for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx) {
            SGViewportData &vpdata = viewports[vpidx];
            C3Vector campos = renderer->GetViewInv(vpidx, eRenderViewLeft).Row3AsVec3();
            SetupClusteredLightData(vpdata, vpidx, campos, lightmeshscale, lightdata, boundsdata, lightidxdata);
            unsigned __int64 currplight = 0;
            const unsigned __int64 pbuffoffset = vpidx * 64;
            for (unsigned __int64 type = 0; type < kNumLightTypes; ++type) {
                const unsigned __int64 numlights = vpdata.plights[type].Used();
                for (unsigned __int64 i = 0; i < numlights; ++i) {
                    const CGLightInstance *light = vpdata.plights[type][i];
                    float camerafade = light->CalcCameraDistanceFade(campos);
                    plightdata[pbuffoffset + currplight].SetFromLight(light, camerafade);
                    ++currplight;
                }
            }
        }
        lightsbuffer.Unmap();
        lightboundsbuffer.Unmap();
        lightindexbuffer.Unmap();
        plightsbuffer.Unmap();
        SGAreaLight *arealightdata = arealightsbuffer.Map<SGAreaLight>();
        unsigned __int64 currlight = 0;
        for (unsigned __int64 type = 0; type < 3; ++type) {
            for (unsigned __int64 i = 0, count = arealights[type].Used(); i < count; ++i) {
                const CGAreaLightInstance *light = arealights[type][i];
                arealightdata[currlight].SetFromLight(light);
                ++currlight;
            }
        }
        arealightsbuffer.Unmap();
    }
    if (CGRenderConfig::EnableAOVolumeRendering()) {
        SGAOVolume *aovolumedata = aovolumebuffer.Map<SGAOVolume>();
        const unsigned __int64 numviewports = viewports.Used();
        for (unsigned __int64 i = 0; i < numviewports; ++i) {
            SGViewportData &vpdata = viewports[i];
            if (vpdata.aovolumes.Used() == 0)
                continue;
            CGlobal<CGFullScreenEffectSettings> fseffects(0);
            unsigned int maxnumaovolumes = fseffects->shadow.maxaovolumes;
            maxnumaovolumes = maxnumaovolumes <= 128 ? maxnumaovolumes : 128;
            maxnumaovolumes = maxnumaovolumes <= vpdata.aovolumes.Used() ? maxnumaovolumes : (unsigned int)vpdata.aovolumes.Used();
            if (maxnumaovolumes < vpdata.aovolumes.Used()) {
                vpdata.aovolumes.Sort<SZDepthCompare>();
                vpdata.aovolumes.SetUsed(maxnumaovolumes);
            }
            const unsigned __int64 aodatasz = vpdata.aovolumes.Used() * sizeof(SGAOVolume);
            CMemory::Copy(aovolumedata + i * 128, vpdata.aovolumes.DataPointer(), aodatasz);
        }
        aovolumebuffer.Unmap();
    }
    SGForwardLight primarydirlight;
    if (currentdirlight)
        primarydirlight.SetFromLight(currentdirlight, 1.0f);
    CGlobal<CGEngineUniforms<SGPerFrameUniforms> > perframe(0);
    SGPerFrameUniforms &perframecb = perframe->Uniforms();
    perframecb.k_primary_dir_light = primarydirlight;
    SGForwardLight *irrdirlights = perframecb.k_irradiance_dir_lights;
    SGForwardLight sortedirrdirlights[32];
    for (unsigned __int64 i = 0; i < 32; ++i) {
        irrdirlights[i].Reset();
        sortedirrdirlights[i].Reset();
    }
    unsigned int bakedvolumeflags = 0;
    for (unsigned __int64 i = 0; i < irradiancetextures.Used(); ++i) {
        const SGIrradianceTexture &volume = irradiancetextures[i];
        irrdirlights[volume.volumeindex] = volume.dirlight;
        sortedirrdirlights[i] = volume.dirlight;
        if (volume.bakeddirlightshadow)
            bakedvolumeflags |= 1 << volume.volumeindex;
    }
    sortedirrdlbuffer.MapAndSetData(sortedirrdirlights, sizeof(sortedirrdirlights));
    perframecb.k_irrvol_dlshadow_bake_flags = bakedvolumeflags;
}
}

namespace NRadEngine {
void CGComputeLighting::EndFrame()
{
    aocleared = !CGRenderConfig::EnableAOVolumeRendering();
}
}

namespace NRadEngine {
void CGComputeLighting::AsyncComputeAOVolumes(SGThreadContext &context, CGSComputeContext &cctxt, unsigned __int64 vpidx)
{
    if (!CGRenderConfig::EnableAOVolumes())
        return;
    CGRawInterface::UnbindRenderTargets(context, 1);
    const unsigned int frame = (unsigned int)(CGS::CurrentFrame() + 1);
    computelabels[vpidx].WriteGPU(context, CGGPULabel::eImmediate, frame * 2);
    computelabels[vpidx].WaitGPU(cctxt, frame * 2, CGGPULabel::eGreaterEqual);
    const unsigned int renderao = CGRenderConfig::EnableAOVolumeRendering();
    if (renderao || !aocleared) {
        CGComputeBarrierT<CGSComputeContext> barrier(cctxt, aoupscaletarget->textureoutput);
        if (!renderao || viewports[vpidx].aovolumes.Used() == 0) {
            ClearAO(cctxt);
        } else {
            ComputeAOVolumes(cctxt, vpidx);
            UpscaleAO(cctxt, vpidx);
        }
    }
    computelabels[vpidx].WriteGPU(cctxt, CGGPULabel::eImmediate, frame * 2 + 1);
}
}

namespace NRadEngine {
void CGComputeLighting::WaitForAOVolumes(SGThreadContext &context, unsigned __int64 viewportidx) {
    if (!CGRenderConfig::EnableAOVolumes()) return;
    computelabels[viewportidx].WaitGPU(context, (unsigned int)(CGS::CurrentFrame() + 1) * 2 + 1, CGGPULabel::eGreaterEqual);
}
}

namespace NRadEngine {
void CGComputeLighting::AddLight(const CGLightInstance &light, unsigned int vpmask)
{
    const CGlobal<CGDebugRenderOptions> debugoptions(0);
    const unsigned int disabletransparent = debugoptions->DisableTransparentLighting();
    const unsigned int disableparticle = debugoptions->DisableParticleLighting();
    const ELightType type = light.Light().Type();
    unsigned int clusteredlight = light.Light().OpaqueLight();
    clusteredlight = clusteredlight || (light.Light().TransparentLight() && !disabletransparent);
    clusteredlight = clusteredlight && type < kNumClusteredLightTypes;
    unsigned int particlelight = light.Light().ParticleLight() && !disableparticle;
    particlelight = particlelight && (type != eDirectionalLight || light.Light().ParticleOnly());
    for (unsigned int vpidx = 0; vpidx < viewports.Used(); ++vpidx) {
        if (!(vpmask & (1 << vpidx)))
            continue;
        SGViewportData &vpdata = viewports[vpidx];
        if (particlelight) {
            if (vpdata.plights[type].Used() < 64)
                vpdata.plights[type].Grow(&light);
            vpdata.totalnumplights++;
        }
        if (clusteredlight) {
            if (vpdata.lights[type].Used() < 32)
                vpdata.lights[type].Grow(&light);
            vpdata.totalnumlights[type]++;
        }
    }
}
}

namespace NRadEngine {
unsigned int CGComputeLighting::AreaLightCounts() const
{
    return (unsigned int)((arealights[2].Used() << 16) & 0xff0000) | (unsigned int)((arealights[1].Used() << 8) & 0xff00) | (unsigned int)(arealights[0].Used() & 0xff);
}
}

namespace NRadEngine {
void CGComputeLighting::AddIrradianceVolume(const SGIrradianceTexture &volume)
{
    if (irradiancetextures.Used() < 32) {
        irradiancetextures.Grow();
        unsigned __int64 replace = irradiancetextures.Used() - 1;
        for (unsigned __int64 i = 0; i < irradiancetextures.Used() - 1; ++i) {
            if (volume.density > irradiancetextures[i].density) {
                replace = i;
                break;
            }
        }
        for (unsigned __int64 i = irradiancetextures.Used() - 1; i > replace; --i)
            irradiancetextures[i] = irradiancetextures[i - 1];
        irradiancetextures[replace] = volume;
        irradiancetextures[replace].volumeindex = uint32_(irradiancetextures.Used() - 1);
    }
}
}

namespace NRadEngine {
float ComputeCameraDistanceFade(const C3Vector &, const C3Vector &, const SGLightParams::SFadeParams &);

void CGComputeLighting::AddAOVolume(const SGAOVolumeData &aovolume, unsigned __int64 vpidx, const C44Matrix &view, const C3Vector &campos)
{
    if (!CGRenderConfig::EnableAOVolumes())
        return;
    SGViewportData &vpdata = viewports[vpidx];
    const C3Vector center = (aovolume.position + aovolume.endpos) / 2.0f;
    SGLightParams::SFadeParams fadeparams;
    fadeparams.proximityend = aovolume.proximityend;
    fadeparams.proximitystart = aovolume.proximitystart;
    fadeparams.proximityintensity = 0.0f;
    fadeparams.distantstart = aovolume.distantstart;
    fadeparams.distantend = aovolume.distantend;
    fadeparams.distantintensity = 0.0f;
    const float fadeamt = ComputeCameraDistanceFade(campos, center, fadeparams);
    if (CMath::FuzzyCmpLE(fadeamt, 0.0f, 4.76837158e-07f))
        return;
    SGAOVolume volume;
    volume.position = aovolume.position * view;
    C3HVector direction(aovolume.endpos * view - volume.position);
    volume.direction = direction;
    volume.mask = (unsigned short)aovolume.maskgroup;
    r16_store(aovolume.radius, &volume.radius);
    r16_store(aovolume.falloff, &volume.falloff);
    volume.diffuseocclusion = aovolume.diffuseocclusion * fadeamt;
    volume.specocclusion = aovolume.specocclusion * fadeamt;
    if (vpdata.aovolumes.Used() < 128)
        vpdata.aovolumes.Grow(volume);
    vpdata.totalnumao++;
}
}

namespace NRadEngine {
void CGComputeLighting::AddPotentialDirLight(const CGLightInstance &dirlight)
{
    const unsigned __int64 idx = CSysThread::AtomicIncrementVariable64(&numpotentialdirlights);
    if (idx < 14)
        potentialdirlights[idx] = &dirlight;
}
}

namespace NRadEngine {
const CGLightInstance *CGComputeLighting::ComputePrimaryDirLight()
{
    if (numpotentialdirlights == 0) {
        currentdirlight = 0;
        return currentdirlight;
    }
    if (currentdirlight) {
        for (__int64 i = 0; i < numpotentialdirlights; ++i) {
            if (potentialdirlights[i] == currentdirlight) {
                numpotentialdirlights = 0;
                for (unsigned __int64 j = 0; j < 14; ++j)
                    potentialdirlights[j] = 0;
                return currentdirlight;
            }
        }
    }
    for (__int64 i = 0; i < numpotentialdirlights; ++i) {
        const CGLight &light = potentialdirlights[i]->Light();
        if (light.OpaqueLight() || light.TransparentLight()) {
            currentdirlight = potentialdirlights[i];
            break;
        }
    }
    numpotentialdirlights = 0;
    for (unsigned __int64 j = 0; j < 14; ++j)
        potentialdirlights[j] = 0;
    return currentdirlight;
}
}

namespace NRadEngine {
int CGComputeLighting::BeforeResize()
{
    if (CGRenderConfig::EnableDynamicLighting()) {
        lightsbuffer.BeforeResize();
        plightsbuffer.BeforeResize();
        lightboundsbuffer.BeforeResize();
        lightclusterbuffer.BeforeResize();
        lightindexbuffer.BeforeResize();
    }
    if (CGRenderConfig::EnableAOVolumes())
        aovolumebuffer.BeforeResize();
    RAD_CHECK_RETURN(clusterdepth.Destroy());
    return 0;
}
}

namespace NRadEngine {
int CGComputeLighting::OnResize()
{
    aocleared = 0;
    const CGlobal<CGRenderTargetManager> rtmanager(0);
    const unsigned __int64 vpwidth = rtmanager->VPTargetWidth();
    const unsigned __int64 vpheight = rtmanager->VPTargetHeight();
    numclustersx = (unsigned int)((vpwidth + 15) / 16);
    numclustersy = (unsigned int)((vpheight + 15) / 16);
    const unsigned int numviewports = CGRenderConfig::MaxViewports();
    CAllocator &allocator = CMemoryContext::System();
    CAllocator &gpuallocator = CMemoryContext::Gpu();
    viewports.InitConstruct(numviewports, 0, &allocator);
    if (CGRenderConfig::EnableDynamicLighting()) {
        if (lightsbuffer.IsValid()) {
            lightsbuffer.Resize(numviewports * 64, "Clustered Lights Buffer");
        } else {
            SGStructuredBufferInit sbinit;
            sbinit.stride = sizeof(SGForwardLight);
            sbinit.numelements = numviewports * 64;
            sbinit.dynamic = 1;
            sbinit.lifetime = ePersistent;
            sbinit.name = "Clustered Lights Buffer";
            lightsbuffer.Initialize(sbinit, gpuallocator);
        }
        if (plightsbuffer.IsValid()) {
            plightsbuffer.Resize(numviewports * 64, "Particle Lights Buffer");
        } else {
            SGStructuredBufferInit sbinit;
            sbinit.stride = sizeof(SGForwardLight);
            sbinit.numelements = numviewports * 64;
            sbinit.dynamic = 1;
            sbinit.lifetime = ePersistent;
            sbinit.name = "Particle Lights Buffer";
            plightsbuffer.Initialize(sbinit, gpuallocator);
        }
        if (lightboundsbuffer.IsValid()) {
            lightboundsbuffer.Resize(numviewports * 64, "Clustered Light Bounds Buffer");
        } else {
            SGStructuredBufferInit sbinit;
            sbinit.stride = sizeof(SGLightClusterBounds);
            sbinit.numelements = numviewports * 64;
            sbinit.dynamic = 1;
            sbinit.lifetime = ePersistent;
            sbinit.name = "Clustered Light Bounds Buffer";
            lightboundsbuffer.Initialize(sbinit, gpuallocator);
        }
        if (lightclusterbuffer.IsValid()) {
            lightclusterbuffer.Resize(2 * numclustersx * numclustersy * 16, "Light Cluster Buffer");
        } else {
            SGByteAddressBufferInit bufinit;
            bufinit.numelements = 2 * numclustersx * numclustersy * 16;
            bufinit.computetarget = 1;
            bufinit.name = "Light Cluster Buffer";
            lightclusterbuffer.Initialize(bufinit, gpuallocator);
        }
        if (lightindexbuffer.IsValid()) {
            lightindexbuffer.Resize(numviewports * 64, "Clustered Light Instance Index Buffer");
        } else {
            SGTypedBufferInit bufinit;
            bufinit.numelements = numviewports * 64;
            bufinit.format = eR16eUINT;
            bufinit.dynamic = 1;
            bufinit.lifetime = ePersistent;
            bufinit.name = "Clustered Light Instance Index Buffer";
            lightindexbuffer.Initialize(bufinit, gpuallocator);
        }
        SGRTAllocator rtalloc(CMemoryContext::Gpu());
        RAD_RETURN_ON_ERROR(clusterdepth.Initialize(eD32eFLOAT, numclustersx, numclustersy, 1, 0, 1, 0, eMSAA4x, rtalloc, RAD_SYM("cluster_generation_depth")));
    } else {
        if (!lightsbuffer.IsValid()) {
            SGForwardLight dummy;
            SGStructuredBufferInit sbinit;
            sbinit.stride = sizeof(SGForwardLight);
            sbinit.numelements = 1;
            sbinit.name = "Clustered Lights Buffer";
            sbinit.data = &dummy;
            lightsbuffer.Initialize(sbinit, gpuallocator);
        }
        if (!plightsbuffer.IsValid()) {
            SGForwardLight dummy;
            SGStructuredBufferInit sbinit;
            sbinit.stride = sizeof(SGForwardLight);
            sbinit.numelements = 1;
            sbinit.name = "Particle Lights Buffer";
            sbinit.data = &dummy;
            plightsbuffer.Initialize(sbinit, gpuallocator);
        }
        if (!lightclusterbuffer.IsValid()) {
            unsigned int dummy = 0;
            SGByteAddressBufferInit bufinit;
            bufinit.numelements = 1;
            bufinit.name = "Light Cluster Buffer";
            bufinit.data = &dummy;
            lightclusterbuffer.Initialize(bufinit, gpuallocator);
        }
    }
    if (CGRenderConfig::EnableAOVolumes()) {
        if (aovolumebuffer.IsValid()) {
            aovolumebuffer.Resize(numviewports * 128, "AO Volume Buffer");
        } else {
            SGStructuredBufferInit aoinit;
            aoinit.name = "AO Volume Buffer";
            aoinit.stride = sizeof(SGAOVolume);
            aoinit.numelements = numviewports * 128;
            aoinit.dynamic = 1;
            aovolumebuffer.Initialize(aoinit, gpuallocator);
        }
    } else if (!aovolumebuffer.IsValid()) {
        SGAOVolume dummy;
        SGStructuredBufferInit aoinit;
        aoinit.name = "AO Volume Buffer";
        aoinit.stride = sizeof(SGAOVolume);
        aoinit.numelements = 1;
        aoinit.dynamic = 0;
        aoinit.data = &dummy;
        aovolumebuffer.Initialize(aoinit, gpuallocator);
    }
    return 0;
}
}

namespace NRadEngine {
void CGComputeLighting::ComputeGpuParticleLighting(SGThreadContext &context, unsigned __int64 vpidx, const SGBufferInput &pbuffer, const SGBufferInput &usedblocks,
                                                   const SGBufferInput &systemconstants, const SGTexture &quantizertex, const SGIndirectArgs &indirectargs,
                                                   const SGBufferOutput &lightingbuffer)
{
    const SGViewportData &vpdata = viewports[vpidx];
    const unsigned int numirradiance = (unsigned int)irradiancetextures.Used();
    CGRawInterface::SetComputeShader(context, particlelightingcs.Shader());
    const CGlobal<CGFullScreenEffectSettings> fseffects(0);
    SParticleLightingConsts &constants = plightconsts.Uniforms();
    constants.numirradiancevolumes = numirradiance;
    unsigned int shadowbakemask = 0;
    unsigned int shmask = 0;
    for (unsigned int i = 0; i < numirradiance; ++i) {
        const SGIrradianceTexture &volume = irradiancetextures[i];
        constants.invtransforms[i] = volume.invtransform;
        constants.halfdims[i] = C4Vector(volume.halfdims, 0.0f);
        if (volume.bakeddirlightshadow)
            shadowbakemask |= 1 << i;
        if (volume.sh)
            shmask |= 1 << i;
    }
    constants.shadowbakemask = shadowbakemask;
    constants.shmask = shmask;
    const CAmbientParams &amb = fseffects->ambient;
    if (amb.enableparticletint)
        constants.irradiancetint = static_cast<const C3Vector &>(amb.particletint) * amb.particleintensity;
    else
        constants.irradiancetint = static_cast<const C3Vector &>(amb.irradiancetint) * amb.irradianceintensity;
    constants.numpointlights = (unsigned int)vpdata.plights[ePointLight].Used();
    constants.numdirlights = (unsigned int)vpdata.plights[eDirectionalLight].Used();
    constants.numspotlights = (unsigned int)vpdata.plights[eSpotLight].Used();
    plightconsts.SetData();
    const CGlobal<CGShadowMapPool> shadowmappool(0);
    const CGlobal<CGEngineResources> engineres(0);
    CGRawInterface::SetCSInputBuffers(context, pbuffer, usedblocks, systemconstants, plightsbuffer.BufferInput(), sortedirrdlbuffer.BufferInput(), 0);
    CGRawInterface::SetCSInputTextures(context, quantizertex, 5);
    if (shadowmappool)
        CGRawInterface::SetCSInputTextures(context, shadowmappool->ShadowMapTexture(), shadowmappool->CascadeMapTexture(), 6);
    CGRawInterface::SetCSInputTextures(context, engineres->GetDiffuseScatterMap(), engineres->Fog().Texture(), 8);
    SGTexture default3dtex = engineres->GetDefault3DTexture();
    const unsigned __int64 diffusestart = 12;
    const unsigned __int64 dirlightshadowstart = 44;
    const unsigned __int64 lightshadowstart = 76;
    for (unsigned int i = 0; i < numirradiance; ++i) {
        CGRawInterface::SetCSInputTextures(context, *irradiancetextures[i].diffusetexture, (unsigned int)(diffusestart + i));
        CGRawInterface::SetCSInputTextures(context, *irradiancetextures[i].dirlightshadow, (unsigned int)(dirlightshadowstart + i));
        CGRawInterface::SetCSInputTextures(context, *irradiancetextures[i].lightshadow, (unsigned int)(lightshadowstart + i));
    }
    for (unsigned int i = numirradiance; i < 32; ++i) {
        CGRawInterface::SetCSInputTextures(context, default3dtex, (unsigned int)(diffusestart + i));
        CGRawInterface::SetCSInputTextures(context, default3dtex, (unsigned int)(dirlightshadowstart + i));
        CGRawInterface::SetCSInputTextures(context, default3dtex, (unsigned int)(lightshadowstart + i));
    }
    CGRawInterface::SetCSSamplers(context, CGRawInterface::ShadowCompareSampler(), CGRawInterface::LinearClampSampler(), CGRawInterface::LinearClampSampler(), 0);
    CGRawInterface::SetCSOutputBuffers(context, lightingbuffer, 0, 1);
    plightconsts.Bind(context, 0x20);
    CGRawInterface::DispatchIndirect(context, indirectargs, 0);
    CGRawInterface::UnbindCSInputs(context, uint32_(lightshadowstart + 32));
    CGRawInterface::UnbindCSOutputs(context, 2);
}
}

namespace NRadEngine {
const float CGComputeLighting::kAODistanceScale = 24.0f;
}
