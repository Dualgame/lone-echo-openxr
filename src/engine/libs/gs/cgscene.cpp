#include "engine/libs/gs/cgscenesetsdata.h"
#include "engine/libs/gs/cgshadersetresource.h"
#include "engine/libs/gs/cgdrawdata.h"
#include "engine/libs/gs/cgdecalrenderer.h"
#include "engine/libs/simulation/particles/cparticlesystem.h"
#include "engine/libs/gs/cgparticlesysteminstance.h"

#include "engine/libs/gs/cgresourcetracker.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/compute/cgautoexposurecs.h"
#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
static const CSymbol64 kMissingMaterial = RAD_SYM("missing");
}

#include "engine/libs/gs/cgscene.h"
#include "engine/libs/essentials/csymbol64.h"
#include "engine/libs/essentials/padding.h"
#include "engine/libs/resource/cassetcontext.h"
#include <stddef.h>
#include "gs/cgscene.h"
#include "gs/cgtexture.h"
#include "scene/cupdatelists.h"
#include "gs/cgrenderer.h"
#include "gs/cggpuparticleeffectinstance.h"
#include "numerics/c44matrix.h"
#include "gs/cgscenesetsdata.h"
#include "gs/cgrendercollector.h"
#include "gs/cgmesh.h"
#include "gui/gui.h"
#include "gs/cglightinstance.h"
#include "gs/cgvolumetriclightinstance.h"
#include "numerics/c3vector.h"
#include "gs/cgparticlesysteminstance.h"
#include "gs/cgrenderconfig.h"
#include "engine/libs/gs/cgrenderconfig.h"
#include "gs/cglight.h"
#include "gs/lighttypes.h"
#include "numerics/csphere.h"
#include "gs/cgdrawdataset.h"
#include "essentials/csymbol64.h"
#include "gs/cgvolumetriclight.h"
#include "resource/cresource.h"
#include "essentials/cmemorycontext.h"
#include "containers/cpair.h"
#include "essentials/cmemory.h"
#include "gs/cgengineuniforms.h"
#include "gs/cgs.h"
#include "resource/cresourceinstance.h"
#include "engine/libs/gs/cgs.h"
#include "engine/libs/gs/cgmaterialfx.h"
#include "engine/libs/animation/cjointcache.h"
#include "engine/libs/gs/cgengineresources.h"
#include "engine/libs/essentials/cglobal.h"
#include "engine/libs/error/errormacros.h"
#include "gs/cgdecalrenderer.h"
#include "gs/data/cgvisibilitydata.h"
#include "simulation/particles/cparticlesystem.h"
#include "numerics/ctransf.h"
namespace NRadEngine { class CGScene; }
namespace NRadEngine { class CAllocator; }
namespace NRadEngine {
struct SSceneLoadTask {
public:
    ::NRadEngine::CAssetContext context;
    ::NRadEngine::CGScene *scene = nullptr;
    ::NRadEngine::CAllocator *allocator = nullptr;
    ::NRadEngine::CSymbol64 assetname = ::NRadEngine::kEmptySymbol;
    unsigned int recursiveload = 0;
    ::NRadEngine::SPad<4> pad_;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SSceneLoadTask) == 56, "sizeof NRadEngine::SSceneLoadTask");
static_assert(offsetof(::NRadEngine::SSceneLoadTask, context) == 0, "offsetof NRadEngine::SSceneLoadTask::context");
static_assert(offsetof(::NRadEngine::SSceneLoadTask, scene) == 24, "offsetof NRadEngine::SSceneLoadTask::scene");
static_assert(offsetof(::NRadEngine::SSceneLoadTask, allocator) == 32, "offsetof NRadEngine::SSceneLoadTask::allocator");
static_assert(offsetof(::NRadEngine::SSceneLoadTask, assetname) == 40, "offsetof NRadEngine::SSceneLoadTask::assetname");
static_assert(offsetof(::NRadEngine::SSceneLoadTask, recursiveload) == 48, "offsetof NRadEngine::SSceneLoadTask::recursiveload");
static_assert(offsetof(::NRadEngine::SSceneLoadTask, pad_) == 52, "offsetof NRadEngine::SSceneLoadTask::pad_");
namespace NRadEngine {
struct SSceneInitTask {
public:
    ::NRadEngine::CAssetContext context;
    ::NRadEngine::CGScene *scene = nullptr;
    ::NRadEngine::CAllocator *allocator = nullptr;
    ::NRadEngine::CSymbol64 overridematerial = ::NRadEngine::kEmptySymbol;
    unsigned int enablepropedit = 0;
    float objpreloaddist = 0.0f;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SSceneInitTask) == 56, "sizeof NRadEngine::SSceneInitTask");
static_assert(offsetof(::NRadEngine::SSceneInitTask, context) == 0, "offsetof NRadEngine::SSceneInitTask::context");
static_assert(offsetof(::NRadEngine::SSceneInitTask, scene) == 24, "offsetof NRadEngine::SSceneInitTask::scene");
static_assert(offsetof(::NRadEngine::SSceneInitTask, allocator) == 32, "offsetof NRadEngine::SSceneInitTask::allocator");
static_assert(offsetof(::NRadEngine::SSceneInitTask, overridematerial) == 40, "offsetof NRadEngine::SSceneInitTask::overridematerial");
static_assert(offsetof(::NRadEngine::SSceneInitTask, enablepropedit) == 48, "offsetof NRadEngine::SSceneInitTask::enablepropedit");
static_assert(offsetof(::NRadEngine::SSceneInitTask, objpreloaddist) == 52, "offsetof NRadEngine::SSceneInitTask::objpreloaddist");
namespace NRadEngine {
struct SSceneUnloadTask {
public:
    ::NRadEngine::CAssetContext context;
    ::NRadEngine::CGScene *scene = nullptr;
    ::NRadEngine::CAllocator *allocator = nullptr;
    unsigned int recursiveload = 0;
    ::NRadEngine::SPad<4> pad_;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SSceneUnloadTask) == 48, "sizeof NRadEngine::SSceneUnloadTask");
static_assert(offsetof(::NRadEngine::SSceneUnloadTask, context) == 0, "offsetof NRadEngine::SSceneUnloadTask::context");
static_assert(offsetof(::NRadEngine::SSceneUnloadTask, scene) == 24, "offsetof NRadEngine::SSceneUnloadTask::scene");
static_assert(offsetof(::NRadEngine::SSceneUnloadTask, allocator) == 32, "offsetof NRadEngine::SSceneUnloadTask::allocator");
static_assert(offsetof(::NRadEngine::SSceneUnloadTask, recursiveload) == 40, "offsetof NRadEngine::SSceneUnloadTask::recursiveload");
static_assert(offsetof(::NRadEngine::SSceneUnloadTask, pad_) == 44, "offsetof NRadEngine::SSceneUnloadTask::pad_");
namespace NRadEngine {
struct SSceneShutdownTask {
public:
    ::NRadEngine::CAssetContext context;
    ::NRadEngine::CGScene *scene = nullptr;
    ::NRadEngine::CAllocator *allocator = nullptr;
    void Main();
};
}
static_assert(sizeof(::NRadEngine::SSceneShutdownTask) == 40, "sizeof NRadEngine::SSceneShutdownTask");
static_assert(offsetof(::NRadEngine::SSceneShutdownTask, context) == 0, "offsetof NRadEngine::SSceneShutdownTask::context");
static_assert(offsetof(::NRadEngine::SSceneShutdownTask, scene) == 24, "offsetof NRadEngine::SSceneShutdownTask::scene");
static_assert(offsetof(::NRadEngine::SSceneShutdownTask, allocator) == 32, "offsetof NRadEngine::SSceneShutdownTask::allocator");
#include "engine/libs/threading/cthreadselect.h"
#include "engine/libs/threading/cthreaddata.h"
#include "engine/libs/essentials/callocatorselect.h"
#include "engine/libs/resource/cresourcetable.h"
#include "engine/libs/gs/cfrustumculler.h"
#include "engine/libs/gs/cfrustumcullboxtree.h"
#include "engine/libs/gs/cglevelcache.h"
#include "engine/libs/gs/cgmeshlistresource.h"
#include "engine/libs/gs/cgstaticinstanceresource.h"
#include "engine/libs/gs/cgsceneresource.h"
#include "engine/libs/numerics/cmath.h"
#include "engine/libs/multicore/ctaskscheduler.h"
#include "engine/libs/multicore/ctaskkernel.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
#include "engine/libs/gs/cgshadowmappool.h"
#include "engine/libs/gs/data/cgfullscreeneffectsettings.h"
#include "engine/libs/gs/data/decaltypes.h"
#include "engine/libs/essentials/safecast.h"
#include "engine/libs/runtime/data/cshapelist.h"
#include "engine/libs/runtime/data/csimpleshapes.h"
#include "engine/libs/gs/cgrenderuniformscontext.h"
#include "engine/libs/gs/cgtextureresource.h"
#include "engine/libs/gs/cgtexturestreaming.h"
#include "engine/libs/gs/cgstaticinstance.h"
#ifdef LEQ_ANDROID
#include "leq_simplify.h"
#endif
#ifdef LEQ_ANDROID
#include "leq_pieces.h"
#endif
#include "engine/libs/gs/cgbonecache.h"
inline unsigned int NRadEngine::CGVisibility::MeshOffset() const { return visdata ? visdata->offsets.meshoffset : 0; }

inline unsigned int NRadEngine::CGVisibility::LightOffset() const { return visdata ? visdata->offsets.lightoffset : 0; }

inline unsigned int NRadEngine::CGVisibility::DecalOffset() const { RAD_ASSERT(visdata); return visdata->offsets.decaloffset; }

inline unsigned int NRadEngine::CGVisibility::VolumeOffset() const { return visdata ? visdata->offsets.volumeoffset : 0; }

namespace NRadEngine {
static float CalcDistanceFade(float dist, const C4Vector &range)
{
    float fadebegin;
    float fadeend;
    if (dist > range.x) {
        fadebegin = range.z;
        fadeend = range.w;
        if (CMath::FuzzyCmpEQ(fadebegin, fadeend, 4.76837158e-07f))
            return dist > fadeend ? 0.0f : 1.0f;
    } else {
        fadebegin = range.x;
        fadeend = range.y;
        if (CMath::FuzzyCmpEQ(fadebegin, fadeend, 4.76837158e-07f))
            return dist < fadeend ? 0.0f : 1.0f;
    }
    return CMath::UnlerpSaturate(dist, fadeend, fadebegin);
}
}

namespace NRadEngine {
void SSceneLoadTask::Main()
{
    CAssetContextSelect contextselect(context);
    CAllocatorSelect allocatorselect(allocator);
    if (OutputError(scene->Load(assetname, recursiveload), NWriteLog::eError))
        scene->SetInitErrored();
}
}

namespace NRadEngine {
void SSceneInitTask::Main()
{
    CAssetContextSelect sel(context);
    CAllocatorSelect allocsel(allocator);
    if (OutputError(scene->Initialize(enablepropedit, overridematerial, objpreloaddist), NWriteLog::eError))
        scene->SetInitErrored();
}
}

namespace NRadEngine {
void SSceneUnloadTask::Main()
{
    CAssetContextSelect contextselect(context);
    CAllocatorSelect allocatorselect(allocator);
    OutputError(scene->Unload(recursiveload), NWriteLog::eError);
}
}

namespace NRadEngine {
void SSceneShutdownTask::Main()
{
    CAssetContextSelect contextselect(context);
    CAllocatorSelect allocatorselect(allocator);
    OutputError(scene->Shutdown(), NWriteLog::eError);
}
}

namespace NRadEngine {
int CGScene::LoadParticleSystems(unsigned int recursiveload)
{
    CTable<SGInstanceData> &particlesystems = static_cast<CGSceneResource *>(resource)->Data().ParticleSystems();
    unsigned __int64 numsystems = particlesystems.Used();
    psinstances.SetExpansion(numsystems);
    psinstances.Grow(nullptr, numsystems);
    for (unsigned __int64 psidx = 0; psidx < numsystems; ++psidx) {
        SGInstanceData &psdata = particlesystems[psidx];
        CGParticleSystemInstance &psinstance = psinstances[psidx];
        psinstance.Transform() = psdata.transform;
        psinstance.SetVisibilityIndex(psdata.visidx);
        psinstance.SetSceneInstance(1);
        RAD_RETURN_ON_ERROR(psinstance.LoadAndInit(psdata.asset, 1));
    }
    return 0;
}
}

namespace NRadEngine {
int CGScene::UnloadParticleSystems(unsigned int)
{
    for (unsigned __int64 psidx = 0; psidx < psinstances.Used(); ++psidx)
        RAD_RETURN_ON_ERROR(psinstances[psidx].UnloadAndShutdown());
    psinstances.Reset();
    return 0;
}
}

namespace NRadEngine {
int CGScene::LoadGPUParticleSystems(unsigned int recursiveload)
{
    CTable<SGInstanceData> &particlesystems = static_cast<CGSceneResource *>(resource)->Data().GPUParticleSystems();
    unsigned __int64 numsystems = particlesystems.Used();
    gpupsinstances.SetExpansion(numsystems);
    gpupsinstances.Grow(nullptr, numsystems);
    for (unsigned __int64 psidx = 0; psidx < numsystems; ++psidx) {
        SGInstanceData &psdata = particlesystems[psidx];
        CGGPUParticleEffectInstance &psinstance = gpupsinstances[psidx];
        RAD_RETURN_ON_ERROR(psinstance.LoadAndInit(psdata.asset, 1));
        CTransfQS transf(C3Vector(0.0f), CQuaternion(), C3Vector(1.0f));
        transf.From(psdata.transform);
        psinstance.TeleportTo(transf);
        psinstance.SetVisibilityIndex(psdata.visidx);
        psinstance.SetQualityLevels(psdata.qualitylevels);
        psinstance.SetSceneInstance(1);
    }
    return 0;
}
}

namespace NRadEngine {
int CGScene::UnloadGPUParticleSystems(unsigned int)
{
    for (unsigned __int64 psidx = 0; psidx < gpupsinstances.Used(); ++psidx)
        RAD_RETURN_ON_ERROR(gpupsinstances[psidx].UnloadAndShutdown());
    gpupsinstances.Reset();
    return 0;
}
}

namespace NRadEngine {
int CGScene::LoadMaterialFX(unsigned int recursiveload)
{
    const CTable<CSymbol64> &matfxnames = Data().MaterialFX();
    const unsigned __int64 nummatfx = matfxnames.Used();
    matfxinstances.Grow(nullptr, nummatfx);
    for (unsigned __int64 i = 0; i < nummatfx; ++i) {
        const CSymbol64 &matfxname = matfxnames[i];
        RAD_RETURN_ON_ERROR(matfxinstances[i].LoadAndInit(matfxname, 0));
    }
    return 0;
}
}

namespace NRadEngine {
int CGScene::UnloadMaterialFX(unsigned int)
{
    for (unsigned __int64 i = 0; i < matfxinstances.Used(); ++i)
        RAD_RETURN_ON_ERROR(matfxinstances[i].UnloadAndShutdown());
    matfxinstances.Reset();
    return 0;
}
}

namespace NRadEngine {
int CGScene::AsyncLoadMaterials(CSymbol64 overridematerial) { return PrivLoadMaterials(overridematerial); }
}

namespace NRadEngine {
int CGScene::UnloadMaterials()
{
    const unsigned __int64 nummaterials = materials.Used();
    for (unsigned __int64 i = 0; i < nummaterials; ++i)
        RAD_RETURN_ON_ERROR(materials[i].UnloadAndShutdown());
    materials.RemoveAll();
    const unsigned __int64 numshadersets = shadersets.Used();
    for (unsigned __int64 i = 0; i < numshadersets; ++i)
        RAD_RETURN_ON_ERROR(shadersets[i].UnloadAndShutdown());
    return 0;
}
}

namespace NRadEngine {
int CGScene::AsyncInitializeMeshes(CSymbol64 overridematerial) { return PrivInitMeshes(overridematerial); }
}

namespace NRadEngine {
int CGScene::InitializeStaticInstances(CSymbol64 overridematerial)
{
    if (!staticinstresource->HasInstances())
        return 0;
    CGStaticInstanceResourceInit initcontext;
    initcontext.bonecache = bonecache;
    initcontext.enablepropediting = enablepropediting;
    initcontext.reflectionprobes = &reflectionprobes;
    initcontext.irrvolumes = &irvolumes;
    initcontext.scenematerials = &materials;
    initcontext.shadersets = &shadersets;
    initcontext.lightmaptextures = lightmaps.LightMaps();
    initcontext.numlightmaptextures = lightmaps.NumLightMaps();
    initcontext.uniformcontext = &ructxt;
    initcontext.drawdataallocator = &drawdatacpumem;
    initcontext.dirlightbuffer = &dirlightbuffer.BufferInputUnsafe();
    RAD_RETURN_ON_ERROR(staticinstances.AsyncInitialize(staticinstresource.Resource(), initcontext));
    return 0;
}
}

namespace NRadEngine {
inline int CGScene::ShutdownStaticInstances() { return staticinstances.Shutdown(); }
}

namespace NRadEngine {
int CGScene::ShutdownMeshes()
{
    const unsigned __int64 nummeshes = meshes.Used();
    for (unsigned __int64 i = 0; i < nummeshes; ++i)
        RAD_RETURN_ON_ERROR(meshes[i].Shutdown());
    meshes.Reset();

    void *drawcpumem = drawdatacpumem.Memory();
    drawdatacpumem.FreeAll();
    drawdatacpumem.Shutdown();
    if (drawcpumem)
        CMemoryContext::Current().Free(drawcpumem);
    return 0;
}
}

namespace NRadEngine {
int CGScene::InitializeDecals()
{
    if (resource->PointersPatched())
        return 0;

    CGSceneData &scenedata = static_cast<CGSceneResource *>(resource)->Data();
    const unsigned __int64 numdecaltextures = scenedata.decaltextureids.Used();
    decaltextures.Grow(nullptr, numdecaltextures);
    for (unsigned __int64 i = 0; i < numdecaltextures; ++i)
        RAD_RETURN_ON_ERROR(decaltextures[i].LoadAndInit(scenedata.decaltextureids[i], 0));

    const unsigned __int64 numdamage = scenedata.damagedecals.Used();
    for (unsigned __int64 i = 0; i < numdamage; ++i) {
        SGDamageDecal &damage = scenedata.damagedecals[i];
        const unsigned __int64 packed = (unsigned __int64)damage.heightmap;
        const unsigned int matfxidx = (unsigned int)(packed & 0xffffffff);
        const unsigned int damagetype = (unsigned int)(packed >> 32);
        damage.heightmap = nullptr;
        if (matfxidx >= matfxinstances.Used())
            continue;
        matfxinstances[matfxidx].GetDamageDecalTextures(damagetype, damage.heightmap, damage.layerblendmap);
    }

    const unsigned __int64 numscorch = scenedata.scorchdecals.Used();
    for (unsigned __int64 i = 0; i < numscorch; ++i) {
        SGScorchDecal &scorch = scenedata.scorchdecals[i];
        const unsigned __int64 packed = (unsigned __int64)scorch.scorchmap;
        const unsigned int matfxidx = (unsigned int)(packed & 0xffffffff);
        const unsigned int scorchtype = (unsigned int)(packed >> 32);
        scorch.scorchmap = nullptr;
        if (matfxidx >= matfxinstances.Used())
            continue;
        scorch.scorchmap = matfxinstances[matfxidx].GetScorchDecalTexture(scorchtype);
    }

    const unsigned __int64 numblood = scenedata.blooddecals.Used();
    for (unsigned __int64 i = 0; i < numblood; ++i) {
        SGBloodDecal &blood = scenedata.blooddecals[i];
        const unsigned __int64 textureidx = (unsigned __int64)blood.heightmap;
        blood.heightmap = nullptr;
        if (textureidx >= decaltextures.Used())
            continue;
        blood.heightmap = decaltextures[textureidx].GPUMemTexture();
    }
    return 0;
}
}

namespace NRadEngine {
int CGScene::ShutdownDecals()
{
    const unsigned __int64 numdecaltextures = decaltextures.Used();
    for (unsigned __int64 i = 0; i < numdecaltextures; ++i)
        RAD_RETURN_ON_ERROR(decaltextures[i].UnloadAndShutdown());
    return 0;
}
}

namespace NRadEngine {
void CGScene::CullLights(const SCullContext &context)
{
    const CFrustumCuller &lightculler = context.culler;
    const unsigned __int64 offset = visdata.LightOffset();
    const unsigned __int64 numlights = lightinstances.Used();
    const unsigned __int64 vpidx = context.viewportidx;
    for (unsigned __int64 lidx = 0; lidx < numlights; ++lidx) {
        CGLightInstance &light = lightinstances[lidx];
        const ELightType lighttype = light.Light().Type();
        unsigned int visible = 0;
        if (light.CurrentlyEnabled()) {
            if (lighttype == eDirectionalLight) {
                visible = 1;
            } else if (lighttype == eSpotLight) {
                visible = lightculler.SphereVisible(light.BoundingSphereWS());
                if (visible)
                    visible = lightculler.ConeVisible(light.BoundingConeWS());
            } else {
                visible = lightculler.SphereVisible(light.BoundingSphereWS());
            }
        }
        const unsigned __int64 stridx = lidx + offset;
        cullingstrs[vpidx][stridx / 32].SetTo_(stridx % 32, visible);
    }
}
}

namespace NRadEngine {
void CGScene::CullVolumeLights(const SCullContext &cullctxt)
{
    const CFrustumCuller &culler = cullctxt.culler;
    const unsigned __int64 vlightoffset = visdata.VolumeOffset();
    const unsigned __int64 numvlights = vlightinstances.Used();
    const unsigned __int64 vpidx = cullctxt.viewportidx;
    for (unsigned __int64 i = 0; i < numvlights; ++i) {
        CGVolumetricLightInstance &vlightinst = vlightinstances[i];
        unsigned int visible = 0;
        if (vlightinst.CurrentlyEnabled())
            visible = culler.AABBVisible(vlightinst.GetBoundingBox());
        const unsigned __int64 stridx = i + vlightoffset;
        cullingstrs[vpidx][stridx / 32].SetTo_(stridx % 32, visible);
    }
}
}

namespace NRadEngine {
void CGScene::CullLevelMeshes(const C44Matrix &viewproj, const C44Matrix &transf, const SCullContext &cullctxt)
{
    CFrustumCuller culler;
    culler.Prepare(transf * viewproj, 0);
    CSimpleTable<CFlagsT<unsigned int, 1> > &cullingstr = cullingstrs[cullctxt.viewportidx];
    const CFrustumCullBoxTree &boxtree = Data().boxtree;
    if (!boxtree.IsEmpty()) {
        boxtree.QueryVisibility(culler, cullingstr);
    } else {
        for (unsigned __int64 i = 0; i < cullingstr.Used(); ++i)
            cullingstr[i] = CFlagsT<unsigned int, 1>(0xffffffff);
    }
}
}

namespace NRadEngine {
void CGScene::CullLevelShadowMeshes(const C44Matrix &viewproj, const C44Matrix &transf, CSimpleTable<CFlagsT<unsigned int, 1> > &cullingstr)
{
    CFrustumCuller culler;
    culler.Prepare(transf * viewproj, 0);
    Data().boxtree.QueryVisibility(culler, cullingstr);
}
}

namespace NRadEngine {
void CGScene::CullLevelShadowInstances(const C44Matrix &viewproj, const C44Matrix &transf, CSimpleTable<CFlagsT<unsigned int, 1> > &cullingstr)
{
    CFrustumCuller culler;
    culler.Prepare(transf * viewproj, 0);
    Data().instanceboxtree.QueryVisibility(culler, cullingstr);
}
}
namespace NRadEngine {
unsigned int CGScene::CullActorMeshes(const C44Matrix &viewproj, const C44Matrix &transf, const SCullContext &cullctxt)
{
#if defined(LEQ_ANDROID)
    ::NLeq::PiecesView(cullctxt.viewportidx, &viewproj.a0);
#endif
    CFrustumCuller culler;
    culler.Prepare(viewproj, 0);
    return culler.SphereVisible(transformedsphere);
}
}

namespace NRadEngine {
void CGScene::UpdateLevelLightTransforms(const C3Vector &campos)
{
    RAD_ASSERT(actor == false);
    const unsigned __int64 numlights = lightinstances.Used();
    for (unsigned __int64 lidx = 0; lidx < numlights; ++lidx) {
        CGLightInstance &lightinst = lightinstances[lidx];
        unsigned int vpmask = LevelLightVPMask(lightinst, lidx);
        if (vpmask)
            lightinst.Update(currtransf, campos, 0);
    }

    const unsigned __int64 numvlights = vlightinstances.Used();
    for (unsigned __int64 lidx = 0; lidx < numvlights; ++lidx)
    {
        CGVolumetricLightInstance &vlightinst = vlightinstances[lidx];
        vlightinst.Update(currtransf, campos, &activesets);
    }
}
}

namespace NRadEngine {
void CGScene::UpdateActorLightTransforms(const C3Vector &campos, const CJointCache *jointcache)
{
    if (!actorvisibility.vpmask)
        return;

    const unsigned __int64 numlights = lightinstances.Used();
    for (unsigned __int64 lidx = 0; lidx < numlights; ++lidx) {
        CGLightInstance &lightinst = lightinstances[lidx];
        const SGLightParams &lparams = lightinst.Light().LightParams();
        unsigned int vpmask = ActorLightVPMask(lightinst, lidx);
        if (vpmask) {
            if (lparams.cachedjointidx != 0xffffffff && jointcache) {
                const CTransfQ &joint = jointcache->Get(lparams.cachedjointidx);
                CTransfQ temp = Data().JointOffsets()[lparams.jointoffsetidx];
                temp.Append(joint);
                C44Matrix transform;
                temp.ToMatrix(transform);
                transform = transform * currtransf;
                lightinst.Update(transform, campos, 0);
            } else {
                lightinst.Update(currtransf, campos, 0);
            }
        }
    }

    const unsigned __int64 numvlights = vlightinstances.Used();
    for (unsigned __int64 lidx = 0; lidx < numvlights; ++lidx)
        vlightinstances[lidx].Update(currtransf, campos, &activesets);
}
}

namespace NRadEngine {
void CGScene::UpdateLightBoundings(const CJointCache *jointcache)
{
    primarydirlightidx = 0xffffffff;
    C33Matrix scenerot;
    C33Matrix jointrot;
    currtransf.ConvertTo33_(scenerot);

    const unsigned __int64 numlights = lightinstances.Used();
    for (unsigned __int64 lidx = 0; lidx < numlights; ++lidx) {
        CGLightInstance &lightinst = lightinstances[lidx];
        const SGLightParams &lparams = lightinst.Light().LightParams();
        if (lparams.cachedjointidx != 0xffffffff && jointcache) {
            const CTransfQ &joint = jointcache->Get(lparams.cachedjointidx);
            CTransfQ temp = Data().JointOffsets()[lparams.jointoffsetidx];
            temp.Append(joint);
            C44Matrix transform;
            temp.ToMatrix(transform);
            transform = transform * currtransf;
            transform.ConvertTo33_(jointrot);
            lightinst.UpdateBounds(transform, jointrot, &activesets);
        } else {
            lightinst.UpdateBounds(currtransf, scenerot, &activesets);
        }
    }
}
}

namespace NRadEngine {
void CGScene::RenderLevelLights(const SRenderContext &context)
{
    for (unsigned __int64 lidx = 0; lidx < lightinstances.Used(); ++lidx) {
        CGLightInstance &light = lightinstances[lidx];
        unsigned int vpmask = LevelLightVPMask(light, lidx);
        if (vpmask)
            light.Render(*context.renderer, *context.collector, dirlightdata, (&light == context.primarydirlight) ? 1u : 0u, vpmask, 0);
    }

    for (unsigned __int64 vidx = 0; vidx < vlightinstances.Used(); ++vidx) {
        CGVolumetricLightInstance &vlight = vlightinstances[vidx];
        unsigned int vpmask = LevelVolumeLightVPMask(vlight, vidx);
        if (vpmask)
            vlight.Render(*context.renderer, *context.collector, vpmask);
    }

    if (context.primarydirlight && primarydirlightidx < 7 && context.primarydirlight->parentscene != this)
        dirlightdata[primarydirlightidx].SetFromLight(context.primarydirlight, 1.0f);

    irvolumes.SubmitLightVolumes(currtransfinv, dirlightdata, primarydirlightidx);

    void *mapped = dirlightbuffer.Map();
    CMemory::Copy(mapped, dirlightdata, sizeof(SGForwardLight) * 7);
    dirlightbuffer.Unmap();
}
}

namespace NRadEngine {
void CGScene::RenderActorLights(const SRenderContext &context)
{
    for (unsigned __int64 lidx = 0; lidx < lightinstances.Used(); ++lidx) {
        CGLightInstance &light = lightinstances[lidx];
        unsigned int vpmask = ActorLightVPMask(light, lidx);
        if (vpmask)
            light.Render(*context.renderer, *context.collector, nullptr, 0, vpmask, 0);
    }

    for (unsigned __int64 vlidx = 0; vlidx < vlightinstances.Used(); ++vlidx) {
        CGVolumetricLightInstance &vlight = vlightinstances[vlidx];
        unsigned int vpmask = ActorVolumeLightVPMask(vlight, vlidx);
        if (vpmask)
            vlight.Render(*context.renderer, *context.collector, vpmask);
    }
}
}

namespace NRadEngine {
int CGScene::PrivSetup(unsigned int enablepropedit)
{
    CGSceneResource *sceneres = static_cast<CGSceneResource *>(resource);
    enablepropediting = enablepropedit;
    activesets.Initialize(CGRenderConfig::MaxViewports());
    if (!CGS::Initialized())
        return 0;
    ructxt.Initialize(1);
    if (actor)
        return 0;
    if (reflectionresource.Loaded()) {
        if (int erval = reflectionprobes.Initialize(reflectionresource.Resource()))
            return erval;
    }
    if (int erval = irvolumes.Initialize(sceneres->Data().IrradianceVolumesData()))
        return erval;

    dirlightdata = RAD_NEW_ARRAY(SGForwardLight, 7);
    for (unsigned __int64 i = 0; i < 7; ++i)
        dirlightdata[i].Reset();
    SGStructuredBufferInit init;
    init.data = dirlightdata;
    init.stride = sizeof(SGForwardLight);
    init.numelements = 7;
    init.dynamic = 1;
    init.lifetime = ePersistent;
    dirlightbuffer.Initialize(init, CMemoryContext::Gpu());
    return 0;
}
}

namespace NRadEngine {
void CGScene::PrivComputeBoundingSphere()
{
    const CGSceneData &scenedata = static_cast<CGSceneResource *>(resource)->Data();
    boundingsphere = scenedata.BoundingSphere();
    if (actor) {
        actorbox = scenedata.BoundingBox();
        const unsigned int boxidx = scenedata.BoundingBoxIndex();
        if (boxidx != 0xffffffff) {
            const CShapeList &shapelist = *ShapeList();
            const CBoxData *boxdata = shapelist.Box(boxidx);
            const COBB &boundingbox = boxdata->box;
            SetActorBox(boundingbox);
            SetBoundingSphere(CSphere::Bounding(boundingbox));
        }
    }
}
}

namespace NRadEngine {
void CGScene::PrivSetupVisibility()
{
    visdata.Initialize(visresource.Resource()->VisibilityData());

    const unsigned __int64 strsize = visdata.VisibilityStringSize();
    const unsigned __int64 maxviewports = CGRenderConfig::MaxViewports();
    cullingstrs.InitConstruct(maxviewports, 0, CMemoryContext::CurrentPtr());
    for (unsigned __int64 i = 0; i < maxviewports; ++i) {
        cullingstrs[i].Init(strsize, 0, CMemoryContext::CurrentPtr());
        cullingstrs[i].SetUsed(strsize);
    }

    if (!actor) {
        shadowcullingstr.Init(strsize, 0, CMemoryContext::CurrentPtr());
        shadowcullingstr.SetUsed(strsize);

        const unsigned __int64 cascadestrsize = visdata.CascadeVisibilityStringSize();
        cascadevisibilitystrs.InitConstruct(maxviewports, 0, CMemoryContext::CurrentPtr());
        for (unsigned __int64 i = 0; i < maxviewports; ++i) {
            cascadevisibilitystrs[i].Init(cascadestrsize, 0, CMemoryContext::CurrentPtr());
            cascadevisibilitystrs[i].SetUsed(cascadestrsize);
        }

        const unsigned __int64 shadowstrsize = visdata.ShadowVisibilityStringSize();
        shadowvisibilitystr.Init(shadowstrsize, 0, CMemoryContext::CurrentPtr());
        shadowvisibilitystr.SetUsed(shadowstrsize);

        const unsigned __int64 nummeshes = visdata.VisData()->offsets.nummeshes;
        const unsigned __int64 numinstnodes = visdata.VisData()->offsets.numinstances;
        const unsigned __int64 instancestrsize = (numinstnodes + 31) / 32;
        const unsigned __int64 fadeamountsize = staticinstances.LODFadeAmountSize();
        visibilitystrs.InitConstruct(maxviewports, 0, CMemoryContext::CurrentPtr());
        cullinginstancestrs.InitConstruct(maxviewports, 0, CMemoryContext::CurrentPtr());
        meshfadeamounts.InitConstruct(maxviewports, 0, CMemoryContext::CurrentPtr());
        instfadeamounts.InitConstruct(maxviewports, 0, CMemoryContext::CurrentPtr());
        for (unsigned __int64 i = 0; i < maxviewports; ++i) {
            visibilitystrs[i].Init(strsize, 0, CMemoryContext::CurrentPtr());
            visibilitystrs[i].SetUsed(strsize);
            cullinginstancestrs[i].Init(instancestrsize, 0, CMemoryContext::CurrentPtr());
            cullinginstancestrs[i].SetUsed(instancestrsize);
            meshfadeamounts[i].Init(nummeshes, 0, CMemoryContext::CurrentPtr());
            meshfadeamounts[i].SetUsed(nummeshes);
            instfadeamounts[i].Init(fadeamountsize, 16, CMemoryContext::CurrentPtr());
            instfadeamounts[i].SetUsed(fadeamountsize);
        }
    }
}
}

namespace NRadEngine {
int CGScene::PrivLoadMaterials(CSymbol64 overridematerial)
{
    const CTable<CSymbol64> &shadersetnames = Data().ShaderSets();
    const unsigned __int64 numshadersets = shadersetnames.Used();
    const CTable<CSymbol64> &materialnames = Data().Materials();
    const unsigned __int64 nummaterials = materialnames.Used();
    switch (materialloadstate) {
    case eLoadMaterialsPre:
        numitemsinitialized = 0;
        materials.SetExpansion(1);
        materials.Grow(nullptr, nummaterials);
        if (CGS::Initialized()) {
            shadersets.SetExpansion(1);
            shadersets.Grow(nullptr, numshadersets);
        }
        materialloadstate = eLoadMaterialsMain;
        break;
    case eLoadMaterialsMain:
        for (unsigned __int64 i = 0; numitemsinitialized < nummaterials && i < 64; ++numitemsinitialized, ++i) {
            CGMaterial &material = materials[numitemsinitialized];
            RAD_RETURN_ON_ERROR(material.LoadAndInit(materialnames[numitemsinitialized], 0));
            RAD_RETURN_ON_ERROR(CGMaterial::CheckObjectMaterialType(material));
        }
        if (numitemsinitialized != nummaterials)
            return 0;
        numitemsinitialized = 0;
        if (CGS::Initialized())
            materialloadstate = eLoadMaterialsShaderSets;
        else
            materialloadstate = eLoadMaterialsPost;
        break;
    case eLoadMaterialsShaderSets:
        for (; numitemsinitialized < numshadersets; ++numitemsinitialized) {
            const CSymbol64 shadersetname = shadersetnames[numitemsinitialized];
            RAD_RETURN_ON_ERROR(shadersets[numitemsinitialized].LoadAndInit(shadersetname, 0));
        }
        materialloadstate = eLoadMaterialsPost;
        break;
    case eLoadMaterialsPost:
        materialloadstate = eLoadMaterialsDone;
        break;
    case eLoadMaterialsDone:
        break;
    default:
        break;
    }
    return 0;
}
}

namespace NRadEngine {
int CGScene::PrivInitMeshes(CSymbol64 overridematerial)
{
    CGlobal<CGEngineResources> engineresources(0);
    const SGProbeResources *defaultprobes = engineresources->DefaultProbeResources();
    const CGMeshListData &meshlistdata = meshlist.Resource()->Data();
    const unsigned __int64 nummeshes = meshlistdata.meshes.Used();
    switch (meshinitstate) {
    case eInitMeshNone:
        ;
    case eInitMeshPre: {
        meshes.SetExpansion(nummeshes);
        meshes.Grow(nullptr, nummeshes);
        meshinitstate = eInitMeshMain;
        unsigned __int64 numdrawdata = meshlistdata.renderparams.Used();
        if (staticinstresource.Loaded())
            numdrawdata += staticinstresource->MeshListData().renderparams.Used();
        const unsigned __int64 drawdatasize = numdrawdata * sizeof(CGDrawDataSet);
        if (drawdatasize > 0) {
            void *drawcpumem = CMemoryContext::Current().Alloc(drawdatasize);
            drawdatacpumem.Initialize(drawcpumem, drawdatasize, 0, "Draw Data CPU Mem", nullptr);
        }
        numitemsinitialized = 0;
        meshinitstate = eInitMeshMain;
    }
    case eInitMeshMain:
        for (unsigned __int64 numperloop = 0; numitemsinitialized < nummeshes && numperloop < 32; ++numitemsinitialized, ++numperloop) {
            SGMeshInit init;
            init.meshidx = numitemsinitialized;
            init.meshlist = &meshlist;
            init.enablepropedit = (unsigned char)enablepropediting;
            init.scenematerials = &materials;
            init.shadersets = &shadersets;
            init.drawdataallocator = &drawdatacpumem;
            init.dirlightbuffer = actor ? nullptr : &dirlightbuffer.BufferInputUnsafe();
            init.initvbdesc = 0;
            init.irrcbuffer = &CGIrradianceVolumes::GetDefaultIrradianceCB();
            init.transfcbuffer = &ructxt.TransformUniforms().ConstantBuffer();
            const CGMeshData &meshdata = meshlistdata.meshes[numitemsinitialized];
            const CGVertexBufferData &vbdata = meshlistdata.vertexbuffers[meshdata.vbindex];
            CGVertexFormat::SVertexElement element;
            unsigned int hasskin = vbdata.format.GetElement(CGVertexFormat::eSkinWeights, element);
            skinned |= hasskin;
            init.bonecache = hasskin ? bonecache : nullptr;
            init.reflcbuffer = &ructxt.ReflectionProbesUniforms().ConstantBuffer();
            if (actor) {
                init.specprobes = defaultprobes;
                if (numitemsinitialized == 0)
                    actorlightmask = meshdata.lightmask;
            } else {
                init.specprobes = reflectionprobes.ProbeResources();
            }
            RAD_RETURN_ON_ERROR(meshes[numitemsinitialized].Initialize(init));
            hasmesheswithmorph |= meshes[numitemsinitialized].HasBlendShapeWeights();
        }
        if (numitemsinitialized >= nummeshes)
            meshinitstate = eInitMeshPost;
        return 0;
    case eInitMeshPost: {
        const SGLightMapTextures *lightmaptextures = lightmaps.LightMaps();
        const unsigned __int64 numlightmaps = lightmaps.NumLightMaps();
        for (unsigned __int64 i = 0, count = meshes.Used(); i < count; ++i) {
            const unsigned int lightmapidx = meshes[i].LightMapIndex();
            if (lightmapidx < numlightmaps)
                meshes[i].SetLightMap(&lightmaptextures[lightmapidx]);
            else
                meshes[i].SetLightMap(CGLightMaps::GetDefaultLightMaps());
        }
        SGIrradianceQuery defaultquery;
        defaultquery.Reset();
        defaultquery.irradiancetextures = CGIrradianceVolumes::GetDefaultIrradiance();
        defaultquery.irradiancecbuffer = &CGIrradianceVolumes::GetDefaultIrradianceCB();
        for (unsigned __int64 i = 0, count = meshes.Used(); i < count; ++i)
            meshes[i].SetIrradiance(defaultquery);
        meshinitstate = eInitMeshDone;
    }
    case eInitMeshDone:
        return 0;
    default:
        RAD_ASSERT(false && "Should never hit default");
        return 0;
    }
}
}

namespace NRadEngine {
int CGScene::PrivSetupLights()
{
    CGSceneResource *sceneres = static_cast<CGSceneResource *>(resource);
    CAllocator &alloc = CMemoryContext::Current();

    const unsigned __int64 numlights = sceneres->Data().Lights().Used();
    lights.SetExpansion(numlights);
    lights.Reserve(numlights);
    lightinstances.SetExpansion(numlights);
    lightinstances.Grow(nullptr, numlights);
    for (unsigned __int64 i = 0; i < numlights; ++i) {
        AddLight();
        CGLight &newlight = lights[lights.Used() - 1];
        newlight.SetLightParams(sceneres->Data().Lights()[i]);
        RAD_RETURN_ON_ERROR(lightinstances[i].Initialize(alloc, &newlight));
        if (!actor)
            lightinstances[i].SetParentScene(this);
    }

    const unsigned __int64 numvlights = sceneres->Data().VolumeLights().Used();
    vlightinstances.SetExpansion(numvlights);
    vlightinstances.Grow(nullptr, numvlights);
    for (unsigned __int64 i = 0; i < numvlights; ++i)
        RAD_RETURN_ON_ERROR(vlightinstances[i].Initialize(alloc, sceneres->Data().VolumeLights()[i]));
    return 0;
}
}

void NRadEngine::CGScene::RenderLevelAtmosphericVolumes() {}

namespace NRadEngine {
int CGScene::PostSetup()
{
    CGSceneResource *sceneres = static_cast<CGSceneResource *>(resource);
    CGSceneData &scenedata = sceneres->Data();
    const unsigned __int64 numlights = scenedata.lights.Used();
    if (!actor) {
        const unsigned __int64 numdirlights = scenedata.dirlightindices.Used();
        hasdirlight = numdirlights > 0 ? 1 : 0;
        if (lightinstances.Used() > 0) {
            for (unsigned __int64 dlidx = 0; dlidx < numdirlights; ++dlidx) {
                const unsigned __int64 lightidx = scenedata.dirlightindices[dlidx];
                if (lightidx < numlights)
                    lightinstances[lightidx].SetDirLightIndex((unsigned int)dlidx);
            }
        }
        const SBVHTreeData &treedata = Data().BVHTreeData();
        tree.Initialize(treedata);
        if (CGS::Initialized())
            RAD_RETURN_ON_ERROR(InitializeDecals());
    }
    ResetSceneSetState(0);
    return 0;
}
}

namespace NRadEngine {

int CGScene::PrivInitialize(unsigned int enablepropedit, CSymbol64 overridematerial, float objpreloaddist)
{
    switch (initstate) {
    case eNone:
        initstate = eInitSetup;
        materialloadstate = eLoadMaterialsNone;
        meshinitstate = eInitMeshNone;
        shutdownstate = eShutdownNone;
    case eInitSetup:
        RAD_RETURN_ON_ERROR(PrivSetup(enablepropedit));
        initstate = eLoadMaterials;
    case eLoadMaterials:
        if (materialloadstate == eLoadMaterialsNone)
            materialloadstate = eLoadMaterialsPre;
        RAD_RETURN_ON_ERROR(AsyncLoadMaterials(overridematerial));
        if (materialloadstate == eLoadMaterialsDone) {
            if (CGS::Initialized())
                initstate = eLoadLightMaps;
            else
                initstate = eInitBoundingSphere;
        }
        return 0;
    case eLoadLightMaps:
        if (lightmapresource.Loaded())
            RAD_RETURN_ON_ERROR(lightmaps.Initialize(lightmapresource.Resource()->Data()));
        initstate = eInitMeshes;
        return 0;
    case eInitMeshes:
        if (meshinitstate == eInitMeshNone)
            meshinitstate = eInitMeshPre;
        RAD_RETURN_ON_ERROR(AsyncInitializeMeshes(overridematerial));
        if (meshinitstate == eInitMeshDone)
            initstate = eInitStaticInstances;
        return 0;
    case eInitStaticInstances:
        if (!actor && staticinstresource->HasInstances()) {
            RAD_RETURN_ON_ERROR(InitializeStaticInstances(overridematerial));
            if (!staticinstances.Initialized())
                return 0;
        }
        initstate = eInitBoundingSphere;
        return 0;
    case eInitBoundingSphere:
        PrivComputeBoundingSphere();
        if (tsresource.Loaded())
            RAD_RETURN_ON_ERROR(texstreaming.Initialize(tsresource.Resource(), 1, objpreloaddist));
        if (CGS::Initialized())
            initstate = eSetupVisibility;
        else
            initstate = ePostSetup;
        return 0;
    case eSetupVisibility:
        PrivSetupVisibility();
        initstate = eSetupLights;
        return 0;
    case eSetupLights:
        RAD_RETURN_ON_ERROR(PrivSetupLights());
        initstate = ePostSetup;
        return 0;
    case ePostSetup:
        RAD_RETURN_ON_ERROR(PostSetup());
        RAD_RETURN_ON_ERROR(CResourceInstance::Initialize());
        initstate = eDone;
        return 0;
    case eDone:
        return 0;
    default:
        break;
    }
    return 0;
}
}

namespace NRadEngine {
int CGScene::Load(CSymbol64 assetid, unsigned int recursiveload)
{
    if (int erval = LoadResource<CGSceneResource>(assetid, nullptr))
        return erval;
    if (recursiveload) {
        if (CGS::Initialized()) {
            if (int erval = LoadParticleSystems(recursiveload))
                return erval;
            if (int erval = LoadGPUParticleSystems(recursiveload))
                return erval;
            if (int erval = tsresource.LoadAndInit(assetid, 0))
                return erval;
            if (int erval = meshlist.LoadAndInit(assetid, 0))
                return erval;
            if (int erval = visresource.LoadAndInit(assetid, 0))
                return erval;
            if (int erval = lightmapresource.LoadAndInit(assetid, 0))
                return erval;
            if (actor == 0) {
                {
                    CSuppressErrorBreakSelect sbs_(1);
                    int erval = reflectionresource.LoadAndInit(assetid, 0);
                    if (erval != 0)
                        ProxyHandleError(erval);
                }
                if (int erval = staticinstresource.LoadAndInit(assetid, 0))
                    return erval;
            }
        }
        if (actor == 0) {
            if (int erval = LoadMaterialFX(recursiveload))
                return erval;
        }
    }
    return CResourceInstance::Load(assetid, recursiveload);
}
}

namespace NRadEngine {

int NRadEngine::CGScene::Unload(unsigned int recursiveunload)
{
    if (recursiveunload) {
        if (CGS::Initialized()) {
            if (int erval = UnloadGPUParticleSystems(recursiveunload))
                return erval;
            if (int erval = UnloadParticleSystems(recursiveunload))
                return erval;
            if (int erval = visresource.UnloadAndShutdown())
                return erval;
            if (int erval = tsresource.UnloadAndShutdown())
                return erval;
            if (int erval = meshlist.UnloadAndShutdown())
                return erval;
            if (int erval = lightmapresource.UnloadAndShutdown())
                return erval;
            if (actor == 0) {
                if (int erval = reflectionresource.UnloadAndShutdown())
                    return erval;
                if (int erval = staticinstresource.UnloadAndShutdown())
                    return erval;
            }
        }
        if (actor == 0) {
            if (int erval = UnloadMaterialFX(recursiveunload))
                return erval;
        }
    }
    return CResourceInstance::Unload(recursiveunload);
}
}

namespace NRadEngine {
int CGScene::AsyncLoad(CSymbol64 assetname, unsigned int recursiveload)
{
    SSceneLoadTask task;
    task.scene = this;
    task.recursiveload = recursiveload;
    task.assetname = assetname;
    task.context.SetArchive(CThreadSelect<CArchive, 1>::Instance());
    task.context.SetResourceTable(CThreadSelect<CResourceTable, 0x52455343>::Instance());
    task.allocator = &CMemoryContext::System();

    CThreadData<CTaskKernel, 0> kernel;
    CGlobal<CTaskScheduler> scheduler(nullptr);
    while (!scheduler->WriteTask(task, nullptr, nullptr, 0xffffffff, 0xffffffff, eTaskPriorityNormal, "Scene Load Task", 0x800000ff).Valid())
        kernel->ExecuteTask(nullptr);
    return 0;
}
}

namespace NRadEngine {
int CGScene::AsyncUnload(unsigned int recursiveunload)
{
    SSceneUnloadTask task;
    task.scene = this;
    task.recursiveload = recursiveunload;
    task.context.SetArchive(CThreadSelect<CArchive, 1>::Instance());
    task.context.SetResourceTable(CThreadSelect<CResourceTable, 0x52455343>::Instance());
    task.allocator = &CMemoryContext::System();

    CThreadData<CTaskKernel, 0> kernel;
    CGlobal<CTaskScheduler> scheduler(nullptr);
    while (!scheduler->WriteTask(task, nullptr, nullptr, 0xffffffff, 0xffffffff, eTaskPriorityNormal, "Scene Unload Task", 0x800000ff).Valid())
        kernel->ExecuteTask(nullptr);
    return 0;
}
}

namespace NRadEngine {
int CGScene::Initialize()
{
    return Initialize(0, kEmptySymbol, 0.0f);
}
}

namespace NRadEngine {
int CGScene::Initialize(unsigned int enablepropedit, CSymbol64 overridematerial, float objpreloaddist)
{
    initstate = eNone;
    while (initstate != eDone)
        RAD_RETURN_ON_ERROR(PrivInitialize(enablepropedit, overridematerial, objpreloaddist));
    return 0;
}
}

namespace NRadEngine {
int CGScene::AsyncInitialize(unsigned int enablepropedit, CSymbol64 overridematerial, float objpreloaddist)
{
    SSceneInitTask task;
    task.scene = this;
    task.enablepropedit = enablepropedit;
    task.overridematerial = overridematerial;
    task.objpreloaddist = objpreloaddist;
    task.context.SetArchive(CThreadSelect<CArchive, 1>::Instance());
    task.context.SetResourceTable(CThreadSelect<CResourceTable, 0x52455343>::Instance());
    task.allocator = &CMemoryContext::System();

    CThreadData<CTaskKernel, 0> kernel;
    CGlobal<CTaskScheduler> scheduler(nullptr);
    while (!scheduler->WriteTask(task, nullptr, nullptr, 0xffffffff, 0xffffffff, eTaskPriorityNormal, "Scene Init Task", 0x800000ff).Valid())
        kernel->ExecuteTask(nullptr);
    return 0;
}
}

namespace NRadEngine {
int CGScene::Shutdown() {
    while (!ShutdownComplete())
        RAD_RETURN_ON_ERROR(ShutdownHeartbeat());
    return 0;
}
}

namespace NRadEngine {

int CGScene::ShutdownHeartbeat()
{
    CAllocator &alloc = CMemoryContext::Current();
    switch (shutdownstate) {
    case eShutdownNone:
        skinned = 1;
        shutdownstate = eShutdownTexStreaming;
    case eShutdownTexStreaming:
        if (int erval = texstreaming.Shutdown())
            return erval;
        shutdownstate = eShutdownNonActor;
        break;
    case eShutdownNonActor:
        if (actor == 0) {
            tree.Shutdown();
            if (int erval = ShutdownStaticInstances())
                return erval;
            if (int erval = irvolumes.Shutdown())
                return erval;
            if (int erval = reflectionprobes.Shutdown())
                return erval;
            if (int erval = ShutdownDecals())
                return erval;
            dirlightbuffer.Shutdown();
            if (dirlightdata)
                RAD_DELETE_ARRAY_IN_(alloc, dirlightdata);
            dirlightdata = nullptr;
        }
        shutdownstate = eShutdownMeshes;
        break;
    case eShutdownMeshes:
        ructxt.Shutdown();
        if (int erval = ShutdownMeshes())
            return erval;
        shutdownstate = eShutdownLights;
        break;
    case eShutdownLights:
        for (unsigned __int64 i = 0; i < lightinstances.Used(); ++i)
            RAD_RETURN_ON_ERROR(lightinstances[i].Shutdown(alloc));
        lightinstances.Reset();
        lights.Reset();
        for (unsigned __int64 i = 0; i < vlightinstances.Used(); ++i)
            RAD_RETURN_ON_ERROR(vlightinstances[i].Shutdown(alloc));
        vlightinstances.Reset();
        visdata.Shutdown();
        for (unsigned __int64 i = 0; i < visibilitystrs.Used(); ++i)
            CMemory::Destruct(&visibilitystrs[i]);
        for (unsigned __int64 i = 0; i < cullingstrs.Used(); ++i)
            CMemory::Destruct(&cullingstrs[i]);
        for (unsigned __int64 i = 0; i < cullinginstancestrs.Used(); ++i)
            CMemory::Destruct(&cullinginstancestrs[i]);
        for (unsigned __int64 i = 0; i < cascadevisibilitystrs.Used(); ++i)
            CMemory::Destruct(&cascadevisibilitystrs[i]);
        for (unsigned __int64 i = 0; i < meshfadeamounts.Used(); ++i)
            CMemory::Destruct(&meshfadeamounts[i]);
        for (unsigned __int64 i = 0; i < instfadeamounts.Used(); ++i) {
            instfadeamounts[i].Reset(1);
            CMemory::Destruct(&instfadeamounts[i]);
        }
        visibilitystrs.Reset(0);
        shadowvisibilitystr.Reset(0);
        cascadevisibilitystrs.Reset(0);
        cullingstrs.Reset(0);
        cullinginstancestrs.Reset(0);
        shadowcullingstr.Reset(0);
        meshfadeamounts.Reset(0);
        instfadeamounts.Reset(0);
        activesets.Shutdown();
        if (int erval = lightmaps.Shutdown())
            return erval;
        shutdownstate = eShutdownMaterials;
        break;
    case eShutdownMaterials:
        if (int erval = UnloadMaterials())
            return erval;
        initstate = eNone;
        if (int erval = CResourceInstance::Shutdown())
            return erval;
        shutdownstate = eShutdownDone;
        break;
    }
    return 0;
}
}

namespace NRadEngine {
int CGScene::AsyncShutdown()
{
    SSceneShutdownTask task;
    task.scene = this;
    task.context.SetArchive(CThreadSelect<CArchive, 1>::Instance());
    task.context.SetResourceTable(CThreadSelect<CResourceTable, 0x52455343>::Instance());
    task.allocator = &CMemoryContext::System();

    CThreadData<CTaskKernel, 0> kernel;
    CGlobal<CTaskScheduler> scheduler(nullptr);
    while (!scheduler->WriteTask(task, nullptr, nullptr, 0xffffffff, 0xffffffff, eTaskPriorityNormal, "Scene Shutdown Task", 0x800000ff).Valid())
        kernel->ExecuteTask(nullptr);
    return 0;
}
}

namespace NRadEngine {
CGLight *CGScene::Light(CSymbol64 name)
{
    for (unsigned __int64 i = 0, used = lights.Used(); i < used; ++i) {
        if (lights[i].LightParams().name == name)
            return &lights[i];
    }
    return nullptr;
}
}

namespace NRadEngine {
CGLightInstance *CGScene::LightInstance(CSymbol64 name)
{
    for (unsigned __int64 i = 0, used = lightinstances.Used(); i < used; ++i) {
        CGLight &light = lightinstances[i].Light();
        if (light.LightParams().name == name)
            return &lightinstances[i];
    }
    return nullptr;
}
}

namespace NRadEngine {
CGVolumetricLightInstance *CGScene::VolumetricLightInstance(CSymbol64 name)
{
    for (unsigned __int64 i = 0, used = vlightinstances.Used(); i < used; ++i) {
        CGVolumetricLightInstance &lightinst = vlightinstances[i];
        const CSymbol64 &lightname = lightinst.GetVolumeLight().LightParams().name;
        if (lightname == name)
            return &vlightinstances[i];
    }
    return nullptr;
}
}

namespace NRadEngine {
void CGScene::UpdateTransform(const C44Matrix &transform, unsigned int clearmotionblur)
{
    prevtransf = currtransf;
    currtransf = transform;
    currtransfinv = currtransf.Inverse();
    if (clearmotionblur)
        prevtransf = currtransf;
    transformedsphere = boundingsphere;
    transformedsphere.c = transformedsphere.c * transform;
}
}

namespace NRadEngine {
void CGScene::SubmitBlendShapeBuffers()
{
    for (unsigned __int64 i = 0; i < meshes.Used(); ++i)
    {
        if (meshes[i].HasBlendShapeWeights())
            meshes[i].SubmitBlendShapeBuffers();
    }
}
}

namespace NRadEngine {
void CGScene::ComputeLevelFrustumVisibility(const SCullContext &ctxt)
{
    if (disablecullingcount) {
        for (CFlagsT<unsigned int, 1> &i : cullingstrs[ctxt.viewportidx])
            i = -1;
        return;
    }
    if (!(viewportmask & (1 << ctxt.viewportidx))) {
        CSimpleTable<CFlagsT<unsigned int, 1> > &cullingstr = cullingstrs[ctxt.viewportidx];
        unsigned __int64 used = cullingstr.Used();
        for (unsigned __int64 i = 0; i < used; ++i)
            cullingstr[i] = 0;
        return;
    }
    CullLevelMeshes(ctxt.viewproj, currtransf, ctxt);
    CullLights(ctxt);
    CullVolumeLights(ctxt);
}
}

namespace NRadEngine {
void CGScene::ComputeLevelInstancesFrustumVisibility(const SCullContext &ctxt)
{
    CSimpleTable<CFlagsT<unsigned int, 1> > &cullinginstancestr = cullinginstancestrs[ctxt.viewportidx];
    if (DisableCulling()) {
        for (unsigned __int64 i = 0; i < cullinginstancestr.Used(); ++i)
            cullinginstancestr[i] = CFlagsT<unsigned int, 1>(0xffffffff);
    } else if (!(viewportmask & (1 << ctxt.viewportidx))) {
        for (unsigned __int64 i = 0; i < cullinginstancestr.Used(); ++i)
            cullinginstancestr[i] = 0;
    } else if (staticinstresource->HasInstances()) {
        CFrustumCuller culler;
        culler.Prepare(currtransf * ctxt.viewproj, 0);
        const CFrustumCullBoxTree &boxtree = Data().instanceboxtree;
        boxtree.QueryVisibility(culler, cullinginstancestr);
    }
}
}

namespace NRadEngine {

void CGScene::ComputeLevelMeshCamDistFade(const SCullContext &context)
{
    CSimpleTable<float> &fadeamts = meshfadeamounts[context.viewportidx];
    C3Vector campos = context.renderer->GetViewInv(context.viewportidx, eRenderViewMono).Row3AsVec3();
    campos = campos * currtransfinv;
    for (unsigned __int64 meshidx = 0; meshidx < meshes.Used(); ++meshidx) {
        const CGMesh &mesh = meshes[meshidx];
        const CGMeshData &meshdata = *mesh.MeshData();
        const C4Vector range(meshdata.nearfadestart, meshdata.nearfadeend, meshdata.farfadestart, meshdata.farfadeend);
        const float dist = (campos - mesh.BoundingSphere().c).Mag();
        fadeamts[meshidx] = CalcDistanceFade(dist, range);
    }
}
}

namespace NRadEngine {
void CGScene::ComputeLevelInstancesCamDistFade(const SCullContext &context)
{
    if (!staticinstresource->HasInstances())
        return;

    CSimpleTable<float> &fadeamts = instfadeamounts[context.viewportidx];
    C3Vector campos = context.renderer->GetViewInv(context.viewportidx, eRenderViewMono).Row3AsVec3();
    campos = campos * currtransfinv;
    staticinstances.CalcLODFadeAmounts(fadeamts, campos);
}
}

namespace NRadEngine {

void CGScene::ComputeActorFrustumVisibility(const SCullContext &ctxt)
{
    if (DisableCulling()) {
        CSimpleTable<CFlagsT<unsigned int, 1> > &cullingstr = cullingstrs[ctxt.viewportidx];
        unsigned __int64 used = cullingstr.Used();
        for (unsigned __int64 i = 0; i < used; ++i)
            cullingstr[i] = CFlagsT<unsigned int, 1>(0xffffffff);
        actorvisviewportmask = CGRenderConfig::ActiveViewportMask();
        return;
    }
    if (!(viewportmask & (1 << ctxt.viewportidx))) {
        CSimpleTable<CFlagsT<unsigned int, 1> > &cullingstr = cullingstrs[ctxt.viewportidx];
        unsigned __int64 used = cullingstr.Used();
        for (unsigned __int64 i = 0; i < used; ++i)
            cullingstr[i] = 0;
        actorvisviewportmask &= ~(1 << ctxt.viewportidx);
        return;
    }
    const unsigned int visible = (unsigned short)CullActorMeshes(ctxt.viewproj, currtransf, ctxt);
    if (visible)
        actorvisviewportmask |= 1 << ctxt.viewportidx;
    else
        actorvisviewportmask &= ~(1 << ctxt.viewportidx);
    CullLights(ctxt);
    CullVolumeLights(ctxt);
}
}

namespace NRadEngine {
void CGScene::UpdateLevelProbeTransforms()
{
    reflectionprobes.UpdateProbeTransforms(currtransf);
}
}

namespace NRadEngine {
void CGScene::ComputeLevelVisibility(const SCullContext &context)
{
    CSimpleTable<CFlagsT<unsigned int, 1> > *shadowvisstr = 0;
    if (context.viewportidx == 0)
        shadowvisstr = &shadowvisibilitystr;
    for (unsigned __int64 i = 0; i < 7; ++i)
        dirlightdata[i].Reset();
    CSimpleTable<CFlagsT<unsigned int, 1> > &visstr = visibilitystrs[context.viewportidx];
    CSimpleTable<CFlagsT<unsigned int, 1> > &cascadevisstr = cascadevisibilitystrs[context.viewportidx];
    if (visdata.NumSectors() == 0) {
        const unsigned __int64 strsize = visstr.Used();
        for (unsigned __int64 i = 0; i < strsize; ++i)
            visstr[i] = CFlagsT<unsigned int, 1>(0xffffffff);
        const unsigned __int64 cascadestrsize = cascadevisstr.Used();
        for (unsigned __int64 i = 0; i < cascadestrsize; ++i)
            cascadevisstr[i] = CFlagsT<unsigned int, 1>(0xffffffff);
        const unsigned __int64 shadowstrsize = shadowvisstr == 0 ? 0 : shadowvisstr->Used();
        for (unsigned __int64 i = 0; i < shadowstrsize; ++i)
            (*shadowvisstr)[i] = CFlagsT<unsigned int, 1>(0xffffffff);
    } else {
        C3Vector querypos = context.campos * currtransfinv;
        C3Vector secondarypos = context.camnearplanepos * currtransfinv;
        visdata.Query(querypos, visstr, cascadevisstr, shadowvisstr, 0, &secondarypos);
    }
    irvolumes.UpdateOBBTransforms(currtransfinv);
}
}

namespace NRadEngine {
void CGScene::AddTextureStreamingSamples(const SCullContext &ctxt)
{
    if (!tsresource.Loaded() || !tsresource->TSData().Valid())
        return;
    if (ctxt.viewportidx == 0)
        texstreaming.ResetSamplePositions();
    if ((viewportmask & (1 << ctxt.viewportidx)) == 0)
        return;
    if (actor)
        texstreaming.AddSamplePosition(ctxt.campos, transformedsphere);
    else
        texstreaming.AddSamplePosition(ctxt.campos * currtransfinv, boundingsphere);
}
}

namespace NRadEngine {
unsigned int CGScene::SimpleActorVisibilityCheck(const SCullContext * cullctxts, unsigned __int64 numcullctxts)
{
    actorvisibility.vpmask = CGRenderConfig::ActiveViewportMask();
    if (meshes.Used() == 0)
        return 0;
    if (!useactorviscount)
        return 1;
    const float threshold = CGRenderConfig::GlobalModelDistanceThreshold();
    const float radius = CMath::Max(transformedsphere.r, 1.0f) * 100.0f;
    for (unsigned __int64 i = 0; i < numcullctxts; ++i) {
        float dist = CMath::Max((transformedsphere.c - cullctxts[i].campos).Mag(), 1.9073486328125e-06f);
        if (radius / dist < threshold)
            actorvisibility.vpmask &= ~(unsigned short)(1 << i);
    }
    if (actorvisibility.vpmask == 0)
        return 0;
    return actorvisboxidx == 0xffffffff || parentlevel == kEmptySymbol || !CGlobal<CGLevelCache>::Instance()->QueryActorVis(actorvisboxidx, parentlevel, actorvisibility) ? 1 : 0;
}
}

namespace NRadEngine {
void CGScene::QueryIrradiance()
{
    for (unsigned __int64 j = 0; j < gpupsinstances.Used(); ++j)
        gpupsinstances[j].QueryIrradiance();
    if (!actor)
        return;
    CGlobal<CGLevelCache> levelcache(0);
    SGIrradianceQuery query;
    query.Reset();
    levelcache->QueryIrradiance(transformedsphere.c, query, viewportmask);
    primarydirlightidx = query.dirlightinfluencetype == 1;
    if (IsVisible()) {
        const unsigned __int64 meshcount = meshes.Used();
        for (unsigned __int64 j = 0; j < meshcount; ++j)
            meshes[j].SetIrradiance(query);
    }
}
}

namespace NRadEngine {
void CGScene::ApplyReflectionProbes()
{
    for (unsigned __int64 i = 0; i < gpupsinstances.Used(); ++i)
        gpupsinstances[i].ApplyReflectionProbes();
    if (!actor)
        return;
    const unsigned __int64 nummeshes = meshes.Used();
    CGlobal<CGLevelCache> levelcache(0);
    if (IsVisible()) {
        const SGProbeResources *probemaps = 0;
        unsigned __int64 probeidx = (unsigned __int64)-1;
        probemaps = levelcache->GetReflectionProbe(transformedsphere, 1, probeidx, viewportmask);
        const CGMeshListData &meshlistdata = meshlist->Data();
        for (unsigned __int64 i = 0; i < meshlistdata.meshes.Used(); ++i) {
            unsigned int sliceindex = meshlistdata.meshes[i].lmsliceindex;
            sliceindex = sliceindex != 0xffffffff ? sliceindex : 0;
            if (sliceindex > 0 && aowarning) {
                do { NWriteLog::WriteLog(NWriteLog::eWarning, 0, "Reduce the texel count on %s otherwise the reflection ao may look wrong", AssetID().String()); } while (0);
                aowarning = 0;
                break;
            }
        }
        for (unsigned __int64 j = 0; j < nummeshes; ++j)
            meshes[j].SetReflectionProbeMap(probemaps, 0);
        SGReflectionProbeUniforms reflectdata;
        reflectdata.k_probe_index = (unsigned int)probeidx;
        reflectdata.k_light_mask = actorlightmask;
        reflectdata.k_lightmap_index = 0;
        reflectdata.k_dirlight_mask = 0;
        ructxt.SetReflectionData(reflectdata);
    }
}
}

namespace NRadEngine {
void CGScene::RenderLevelMeshes(const SRenderContext &context) const
{
    const unsigned __int64 nummeshes = meshes.Used();
    SGMeshRenderContext meshrendercontext(*context.collector, currtransf, &activesets);
    const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
#if defined(LEQ_ANDROID)
    ::NLeq::SLevelSet *const levels = ::NLeq::LevelsOf(meshlist.Resource());
    const C3Vector camera = context.renderer->GetViewInv(0, eRenderViewMono).Row3AsVec3();
    const C3Vector localcamera = camera * currtransfinv;
#endif
    for (unsigned __int64 meshidx = 0; meshidx < nummeshes; ++meshidx) {
        unsigned short vpmask = 0;
        for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx) {
            const unsigned __int64 meshoffset = visdata.MeshOffset();
            const unsigned __int64 stridx = meshidx + meshoffset;
            unsigned int visible = cullingstrs[vpidx][stridx / 32].True_(stridx % 32);
            visible &= visibilitystrs[vpidx][stridx / 32].True_(stridx % 32);
            if (!actor)
                visible &= meshfadeamounts[vpidx][meshidx] > 0.0f;
            if (visible)
                vpmask |= 1 << vpidx;
        }
        vpmask &= viewportmask;
#if defined(LEQ_ANDROID)
        if (vpmask && levels) {
            const CGMeshData &data = *meshes[meshidx].MeshData();
            CGVertexFormat::SVertexElement element;
            if (!meshlist.Resource()->Data().vertexbuffers[data.vbindex].format.GetElement(CGVertexFormat::eSkinWeights, element) && !data.morphcount) {
                ::NLeq::LevelsApply(levels, meshidx, meshes[meshidx], &localcamera.x);
            } else if (!data.morphcount && bonecache && bonecache->prevbones.Used()) {
                const ::NLeq::SPieceActor piece = {::NLeq::PiecesOf(meshlist.Resource()), &currtransf.a0, &bonecache->prevbones[0].x, bonecache->numbones};
                ::NLeq::LevelsApply(levels, meshidx, meshes[meshidx], ::NLeq::PieceDistance(piece, data.vbindex, &data.sphere.c.x, &camera.x), false);
            } else {
                ::NLeq::LevelsApply(levels, meshidx, meshes[meshidx], 0.0f, false);
            }
        }
#endif
        if (vpmask)
            meshes[meshidx].Render(meshrendercontext, vpmask);
    }
}
}

namespace NRadEngine {
void CGScene::RenderActorMeshes(const SRenderContext &context) const
{
    if (!actorvisviewportmask)
        return;

    SGMeshRenderContext meshrendercontext(*context.collector, currtransf, &activesets);

    const unsigned __int64 nummeshes = meshes.Used();
#if defined(LEQ_ANDROID)
    if (::NLeq::gPieces && !DisableCulling()) {
        ::NLeq::SPieceActor piece = {::NLeq::PiecesOf(meshlist.Resource()), &currtransf.a0, nullptr, 0};
        ::NLeq::SLevelSet *const levels = ::NLeq::LevelsOf(meshlist.Resource());
        const C3Vector camera = context.renderer->GetViewInv(0, eRenderViewMono).Row3AsVec3();
        const float *w = &currtransf.a0;
        const bool mirrored = w[0] * (w[5] * w[10] - w[6] * w[9]) - w[1] * (w[4] * w[10] - w[6] * w[8]) + w[2] * (w[4] * w[9] - w[5] * w[8]) < 0;
        for (unsigned __int64 i = 0; i < nummeshes; ++i) {
            const CGMeshData &data = *meshes[i].MeshData();
            CGVertexFormat::SVertexElement element;
            const bool skin = meshlist.Resource()->Data().vertexbuffers[data.vbindex].format.GetElement(CGVertexFormat::eSkinWeights, element);
            unsigned short mask = actorvisviewportmask;
            const bool known = !data.morphcount && (!skin || (bonecache && bonecache->prevbones.Used()));
            if (!data.morphcount && (!skin || (bonecache && bonecache->prevbones.Used()))) {  // prevbones: the bones of the last upload, that of this frame
                piece.bones = skin ? &bonecache->prevbones[0].x : nullptr;
                piece.numbones = skin ? bonecache->numbones : 0;
                mask = ::NLeq::PieceViews(piece, data.vbindex, &data.sphere.c.x, mask);
            }
            if (mask) {
                if (levels)
                    ::NLeq::LevelsApply(levels, i, meshes[i], known ? ::NLeq::PieceDistance(piece, data.vbindex, &data.sphere.c.x, &camera.x) : 0.0f, mirrored);
                meshes[i].Render(meshrendercontext, mask);
            }
        }
        return;
    }
#endif
    for (unsigned __int64 i = 0; i < nummeshes; ++i)
        meshes[i].Render(meshrendercontext, actorvisviewportmask);
}
}

namespace NRadEngine {
void CGScene::RenderInstancing(const SRenderContext &context)
{
    if (!staticinstresource->HasInstances())
        return;
    SGMeshRenderContext meshrendercontext(*context.collector, currtransf, &activesets);
    staticinstances.Render(meshrendercontext);
}
}

namespace NRadEngine {
void CGScene::RenderParticleSystems(const SRenderContext &context)
{
    const unsigned __int64 numparticles = psinstances.Used();
    const unsigned __int64 particleoffset = visdata.visdata ? visdata.visdata->offsets.particleoffset : 0;
    for (unsigned __int64 i = 0; i < numparticles; ++i) {
        CGParticleSystemInstance &psinstance = psinstances[i];
        const unsigned int visidx = psinstance.visidx;
        const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
        const unsigned __int64 stridx = particleoffset + visidx;
        for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx) {
            if (visidx != -1 && !visibilitystrs[vpidx][stridx / 32].True_(stridx % 32))
                continue;
            psinstance.Render(*context.collector, currtransf, vpidx, 0);
        }
    }
}
}

namespace NRadEngine {
void CGScene::RenderGPUParticleSystems(const SRenderContext &context)
{
    const unsigned __int64 numparticles = gpupsinstances.Used();
    const unsigned __int64 gpuparticleoffset = visdata.visdata ? visdata.visdata->offsets.gpuparticleoffset : 0;
    for (unsigned __int64 i = 0; i < numparticles; ++i) {
        CGGPUParticleEffectInstance &instance = gpupsinstances[i];
        unsigned short vpmask = 0;
        const unsigned int visidx = instance.visidx;
        if (visidx != (unsigned int)-1) {
            const unsigned __int64 stridx = gpuparticleoffset + visidx;
            const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
            for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx) {
                if (visibilitystrs[vpidx][stridx / 32].True_(stridx % 32))
                    vpmask |= 1 << vpidx;
            }
        } else {
            vpmask = CGRenderConfig::ActiveViewportMask();
        }
        instance.flags.SetTo(2, vpmask != 0, 0);
        instance.SetVisible((instance.flags.Flags() & 3) == 3);
        instance.Render();
    }
}
}

namespace NRadEngine {
void CGScene::RenderAOVolumes(const SCullContext &cullctxt, const SRenderContext &renderctxt, const CJointCache *jointcache)
{
    if (!enableaovolumes)
        return;
    const unsigned int vpidx = uint32_(cullctxt.viewportidx);
    if (!(viewportmask & (1 << vpidx)))
        return;

    CGlobal<CGComputeLighting> computelighting(nullptr);
    const C44Matrix &view = renderctxt.renderer->GetView(vpidx, eRenderViewMono);
    const CTable<SGAOVolumeData> &aovolumeslocal = Data().AOVolumes();
    const unsigned __int64 numaovolumes = aovolumeslocal.Used();
    for (unsigned __int64 i = 0; i < numaovolumes; ++i) {
        if (computelighting->NumAOVolumes(vpidx) == 128)
            break;
        const SGAOVolumeData &aovolume = aovolumeslocal[i];
        if (aovolume.scenemask.IsEnabled() && !activesets.IsActiveInViewport(aovolume.scenemask, vpidx))
            continue;

        C3Vector pos = aovolume.position;
        C3Vector endpoint = aovolume.endpos;
        float radius = aovolume.radius;
        if (aovolume.cachedjointidx != 0xffffffff && jointcache) {
            const CTransfQ &jointtransf = jointcache->Get(aovolume.cachedjointidx);
            pos = pos * jointtransf;
            endpoint = endpoint * jointtransf;
            radius *= jointtransf.S();
        }
        pos *= currtransf;
        endpoint *= currtransf;
        radius *= currtransf.Row0AsVec3().Mag();

        const float cullradius = radius * aovolume.falloff * CGComputeLighting::kAODistanceScale;
        if (!cullctxt.culler.CapsuleVisible(pos, endpoint, cullradius))
            continue;

        SGAOVolumeData volume(aovolume);
        volume.position = pos;
        volume.endpos = endpoint;
        volume.radius = radius;
        computelighting->AddAOVolume(volume, vpidx, view, cullctxt.campos);
    }
}
}

namespace NRadEngine {
void CGScene::RenderLevelMeshesShadows(const SRenderContext &context, const CGLightInstance &light, unsigned int &lightneedsshadow, CSimpleTable<CFlagsT<unsigned int, 1> > &cullingstr)
{
    unsigned int fromthislevel = 0;
    if (light.ParentScene()) {
        fromthislevel = light.ParentScene() == this ? 1 : 0;
        if (!fromthislevel && !light.Light().CastAllLevelShadows())
            return;
    }
    const unsigned __int64 nummeshes = meshes.Used();
    if (nummeshes == 0)
        return;

    C3Vector campos = context.campos;
    campos *= currtransfinv;

    const CFlagsT<unsigned int, 1> *lightvisstr = nullptr;
    if (fromthislevel)
        visdata.QueryShadowLight(light.Light().LightParams().visindex, shadowvisibilitystr, lightvisstr);
    if (!lightvisstr)
        CullLevelShadowMeshes(light.ShadowViewProj(), currtransf, cullingstr);

    const unsigned int shadowdrawmask = light.Light().ShadowDrawMask();
    const unsigned int shadowmapidx = light.ShadowMapIndex();
    SGMeshShadowRenderContext shadowrendercontext(*context.collector, &activesets, shadowmapidx, shadowdrawmask, 0.0f);
    const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
    for (unsigned __int64 i = 0; i < nummeshes; ++i) {
        unsigned int visible = lightvisstr ? lightvisstr[i / 32].True_(i % 32) : cullingstr[i / 32].True_(i % 32);
        unsigned int lodfade = 0;
        for (unsigned __int64 vpidx = 0; !lodfade && vpidx < numviewports; ++vpidx)
            lodfade |= meshfadeamounts[vpidx][i] > 0.0f;
        visible &= lodfade;
        if (visible) {
            shadowrendercontext.cameradist = (meshes[i].BoundingSphere().c - campos).Mag();
            meshes[i].RenderShadow(shadowrendercontext);
            lightneedsshadow = 1;
        }
    }
}
}

namespace NRadEngine {
void CGScene::RenderLevelInstancesShadows(const SRenderContext &context, const CGLightInstance &light, unsigned int &lightneedsshadow)
{
    if (light.parentscene == nullptr || light.parentscene == this || light.light->params.options.True(eCastAllLevelShadows)) {
        if (staticinstresource->HasInstances()) {
            SGMeshShadowRenderContext shadowrendercontext(*context.collector, &activesets, light.shadowmapidx, (light.light->params.options.Flags() >> 15) & 7, 0.0f);
            lightneedsshadow |= staticinstances.RenderShadow(shadowrendercontext);
        }
    }
}
}

namespace NRadEngine {
void CGScene::RenderActorShadows(const SRenderContext &context, CGLightInstance &lightinst) const
{
    const float cameradist = (context.campos - transformedsphere.c).Mag();
    const unsigned int shadowdrawmask = lightinst.Light().ShadowDrawMask();
    const unsigned int shadowmapidx = lightinst.ShadowMapIndex();
    SGMeshShadowRenderContext shadowcontext(*context.collector, &activesets, shadowmapidx, shadowdrawmask, cameradist);
    const unsigned __int64 nummeshes = meshes.Used();
    for (unsigned __int64 i = 0; i < nummeshes; ++i) {
        meshes[i].RenderShadow(shadowcontext);
        lightinst.SetNeedsShadowDraw();
    }
}
}

namespace NRadEngine {
void CGScene::CullLevelInstancesShadow(const CGLightInstance &light, CSimpleTable<CFlagsT<unsigned int, 1> > &cullingstr)
{
    unsigned int fromthislevel = 0;
    if (light.ParentScene()) {
        fromthislevel = light.ParentScene() == this ? 1 : 0;
        if (!fromthislevel && !light.Light().CastAllLevelShadows())
            return;
    }
    const CFlagsT<unsigned int, 1> *lightvisstr = nullptr;
    if (fromthislevel)
        visdata.QueryShadowLight(light.Light().LightParams().visindex, shadowvisibilitystr, lightvisstr);
    if (!lightvisstr) {
        if (staticinstresource->HasInstances())
            CullLevelShadowInstances(light.ShadowViewProj(), currtransf, cullingstr);
    }
}
}

namespace NRadEngine {
void CGScene::CullLevelInstancesCascade(unsigned __int64 vpidx, const CGLightInstance &light, unsigned __int64 cascadeidx, CSimpleTable<CFlagsT<unsigned int, 1> > &cullingstr)
{
    if (primarydirlightidx >= 7)
        return;
    if (!staticinstresource->HasInstances())
        return;

    const CGFullScreenEffectSettings &fsfx = *CGlobal<CGFullScreenEffectSettings>::ConstInstance();
    const unsigned int cull = !CGShadowMapPool::SDSMEnabled(fsfx) || CGShadowMapPool::CurrentReadbackLatency() > 1;
    if (!cull) {
        for (CFlagsT<unsigned int, 1> &str : cullingstr)
            str = CFlagsT<unsigned int, 1>(0xffffffff);
        return;
    }
    if (!CGShadowMapPool::ShouldUpdateCascade(cascadeidx)) {
        for (CFlagsT<unsigned int, 1> &str : cullingstr)
            str = 0;
        return;
    }

    const CFrustumCullBoxTree &boxtree = Data().instanceboxtree;
    const C44Matrix &viewproj = CGlobal<CGShadowMapPool>::Instance()->CascadeViewProj(vpidx, light.ShadowMapIndex(), cascadeidx);
    CFrustumCuller cascadeculler;
    cascadeculler.Prepare(currtransf * viewproj, 0);
    boxtree.QueryVisibilityIgnoreNearZ(cascadeculler, cullingstr);
}
}

namespace NRadEngine {
void CGScene::RenderLevelCascade(const SRenderContext &context)
{
    if (primarydirlightidx >= 7)
        return;

    CGRenderer &renderer = *context.renderer;
    const unsigned __int64 cascadevisoffset = visdata.GetCascadeLightOffset(context.primarydirlight->Light().Direction());
    C3Vector campos = context.campos;
    campos = campos * currtransfinv;
    SGMeshCascadeRenderContext cascaderendercontext(*context.collector, &activesets, 0xffffffff, 0.0f, 0, primarydirlightidx);

    const unsigned __int64 nummeshes = meshes.Used();
    const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
    for (unsigned __int64 meshidx = 0; meshidx < nummeshes; ++meshidx) {
        unsigned short vpmask = 0;
        for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx) {
            const CFlagsT<unsigned int,1> *shadowvisstr = nullptr;
            if (cascadevisoffset != 0xffffffffffffffff)
                shadowvisstr = &cascadevisibilitystrs[vpidx][cascadevisoffset];
            unsigned int visible = shadowvisstr ? shadowvisstr[meshidx / 32].True_(meshidx % 32) : 1;
            visible &= meshfadeamounts[vpidx][meshidx] > 0.0f;
            if (visible)
                vpmask |= 1 << vpidx;
        }

        const CBox worldmeshbox = CBox::Bounding(meshes[meshidx].AABB(), currtransf);
        cascaderendercontext.sphereidx = renderer.AddCascadeBox(worldmeshbox);
        cascaderendercontext.cameradist = (campos - meshes[meshidx].BoundingSphere().c).Mag();
        vpmask &= viewportmask;
        if (vpmask)
            meshes[meshidx].RenderShadowCascade(cascaderendercontext, vpmask);
    }

    if (staticinstresource->HasInstances())
        staticinstances.RenderShadowCascade(cascaderendercontext, viewportmask);
}
}

namespace NRadEngine {
void CGScene::GetActorCascadeCullBox(CBox &box) {
    if (!primarydirlightidx) {
        box.t = -C3Vector::one;
        box.b = C3Vector::one;
    } else {
        box = CBox::Bounding(actorbox, currtransf);
    }
}
}

namespace NRadEngine {
void CGScene::RenderActorCascade(const SRenderContext &context, unsigned int boxidx) const
{
    SGMeshCascadeRenderContext cascaderendercontext(*context.collector, &activesets, boxidx, (context.campos - transformedsphere.c).Mag(), 0, 0);
    const unsigned __int64 nummeshes = meshes.Used();
    for (unsigned __int64 i = 0; i < nummeshes; ++i)
        meshes[i].RenderShadowCascade(cascaderendercontext, (unsigned short)viewportmask);
}
}

namespace NRadEngine {
void CGScene::RenderLevelDecals(const SRenderContext &) const
{
    RAD_ASSERT(actor == false);
    CGlobal<CGDecalRenderer> decalrenderer(0);
    if (!CGlobal<CGDecalRenderer>::Instance())
        return;

    unsigned __int64 visidx = visdata.DecalOffset();
    const CGSceneData &scenedata = Data();
    const unsigned __int64 numdamage = scenedata.damagedecals.Used();
    const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
    for (unsigned __int64 i = 0; i < numdamage; ++i) {
        const unsigned __int64 currvisidx = visidx++;
        unsigned short vpmask = 0;
        for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx) {
            if (visibilitystrs[vpidx][currvisidx / 32].True_(currvisidx % 32) && cullingstrs[vpidx][currvisidx / 32].True_(currvisidx % 32))
                vpmask |= 1 << vpidx;
        }
        if (vpmask != 0) {
            SGDamageDecal damage = scenedata.damagedecals[i];
            damage.transform *= currtransf;
            damage.viewproj = currtransfinv * damage.viewproj;
            damage.viewportmask = vpmask;
            decalrenderer->AddDamage(damage);
        }
    }

    const unsigned __int64 numblood = scenedata.blooddecals.Used();
    for (unsigned __int64 i = 0; i < numblood; ++i) {
        const unsigned __int64 currvisidx = visidx++;
        unsigned short vpmask = 0;
        for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx) {
            if (visibilitystrs[vpidx][currvisidx / 32].True_(currvisidx % 32) && cullingstrs[vpidx][currvisidx / 32].True_(currvisidx % 32))
                vpmask |= 1 << vpidx;
        }
        if (vpmask != 0) {
            SGBloodDecal blood = scenedata.blooddecals[i];
            blood.transform *= currtransf;
            blood.viewproj = currtransfinv * blood.viewproj;
            blood.viewportmask = vpmask;
            decalrenderer->AddBlood(blood);
        }
    }

    const unsigned __int64 numscorch = scenedata.scorchdecals.Used();
    for (unsigned __int64 i = 0; i < numscorch; ++i) {
        const unsigned __int64 currvisidx = visidx++;
        unsigned short vpmask = 0;
        for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx) {
            if (visibilitystrs[vpidx][currvisidx / 32].True_(currvisidx % 32) && cullingstrs[vpidx][currvisidx / 32].True_(currvisidx % 32))
                vpmask |= 1 << vpidx;
        }
        if (vpmask != 0) {
            SGScorchDecal scorch = scenedata.scorchdecals[i];
            scorch.transform *= currtransf;
            scorch.viewproj = currtransfinv * scorch.viewproj;
            scorch.viewportmask = vpmask;
            decalrenderer->AddScorch(scorch);
        }
    }
}
}

namespace NRadEngine {
void CGScene::AddLevelRenderContext(CGRenderer &renderer, const CGLightInstance *primarydirlight)
{
    primarydirlightidx = 7;
    if (primarydirlight) {
        const CGSceneData &data = Data();
        const CTable<C3Vector> &dirlightdirections = data.DirLightDirections();
        const unsigned __int64 numdirlights = dirlightdirections.Used();
        const unsigned __int64 numlights = lightinstances.Used();
        const C3Vector &primarydir = primarydirlight->OriginalDirection();
        for (unsigned __int64 i = 0; i < numdirlights; ++i) {
            if (i < data.dirlightindices.Used() && data.dirlightindices[i] < numlights) {
                const unsigned __int64 lightidx = data.dirlightindices[i];
                const CGLight &light = lightinstances[lightidx].Light();
                if (!light.PrimaryDirLight())
                    continue;
            }
            if (CMath::FuzzyCmpEQ(dirlightdirections[i].x, primarydir.x, 4.76837158e-07f)
                && CMath::FuzzyCmpEQ(dirlightdirections[i].y, primarydir.y, 4.76837158e-07f)
                && CMath::FuzzyCmpEQ(dirlightdirections[i].z, primarydir.z, 4.76837158e-07f)) {
                primarydirlightidx = (unsigned int)i;
                break;
            }
            if (forcedirlightmerge) {
                primarydirlightidx = (unsigned int)i;
                break;
            }
        }
    }
    ructxt.SetWorldTransform(currtransf, prevtransf, primarydirlightidx);
    renderer.AddRenderUniformsContext(&ructxt);
}
}

namespace NRadEngine {
void CGScene::AddActorRenderContext(CGRenderer &renderer)
{
    ructxt.SetWorldTransform(currtransf, prevtransf, primarydirlightidx);
    renderer.AddRenderUniformsContext(&ructxt);
}
}

namespace NRadEngine {
void CGScene::AddParticleRenderContexts(CGRenderer &renderer)
{
    for (unsigned __int64 i = 0; i < gpupsinstances.Used(); ++i)
        gpupsinstances[i].AddRenderUniformsContext(renderer);
}
}

namespace NRadEngine {
void CGScene::UpdateLights(float elapsed)
{
    for (unsigned __int64 lidx = 0; lidx < lightinstances.Used(); ++lidx)
        lightinstances[lidx].Update(elapsed);
    for (unsigned __int64 lidx = 0; lidx < vlightinstances.Used(); ++lidx)
        vlightinstances[lidx].Update(elapsed);
}
}

namespace NRadEngine {
void CGScene::Update(float elapsed, const CJointCache *jointcache)
{
    const CTable<SGInstanceData> &psdata = Data().ParticleSystems();
    for (unsigned __int64 psidx = 0; psidx < psinstances.Used(); ++psidx) {
        CGParticleSystemInstance &instance = psinstances[psidx];
        const SGInstanceData &data = psdata[psidx];
        if (data.scenemask.IsEnabled()) {
            const unsigned int active = activesets.IsActive(data.scenemask);
            CParticleSystem &ps = instance.ParticleSystem();
            if (ps.NoEmission())
                ps.StartCycle(0, 1);
            ps.SetNoEmission(!active);
        }
        if (data.cachedjointidx != (unsigned int)-1 && jointcache) {
            C44Matrix mat;
            jointcache->Get(data.cachedjointidx).ToMatrix(mat);
            instance.Transform() = data.transform * mat;
        }
        instance.Update(elapsed, currtransf);
    }

    const CTable<SGInstanceData> &gpupsdata = Data().GPUParticleSystems();
    CTransfQ scenetransf;
    scenetransf.From(currtransf);
    for (unsigned __int64 psidx = 0; psidx < gpupsinstances.Used(); ++psidx) {
        const SGInstanceData &data = gpupsdata[psidx];
        CGGPUParticleEffectInstance &instance = gpupsinstances[psidx];
        if (data.scenemask.IsEnabled()) {
            const unsigned int active = activesets.IsActive(data.scenemask);
            if (active && !instance.SceneSetEnabled())
                instance.Reset(0);
            instance.SetSceneSetEnabled(active);
        }
        CTransfQS transf;
        transf.From(data.transform);
        if (data.cachedjointidx != (unsigned int)-1 && jointcache)
            transf.Append(jointcache->Get(data.cachedjointidx));
        transf.Append(scenetransf);
        instance.Update(elapsed, transf);
        instance.SetViewportMask(viewportmask);
    }
    for (unsigned __int64 psidx = 0; psidx < gpupsinstances.Used(); ++psidx) {
        CGGPUParticleEffectInstance &instance = gpupsinstances[psidx];
        instance.PostUpdate();
    }
}
}

namespace NRadEngine {
unsigned int CGScene::ActorLightVPMask(CGLightInstance &lightinst, unsigned __int64 lidx) const
{
    if (lightinst.Light().PrimaryColor().SquaredMag() <= 0.0f)
        return 0;
    const unsigned __int64 lightoffset = visdata.LightOffset();
    const unsigned __int64 stridx = lightoffset + lidx;
    const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
    unsigned int vpmask = 0;
    if (lightinst.CurrentlyEnabled()) {
        for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx)
            vpmask |= cullingstrs[vpidx][stridx / 32].True_(stridx % 32) ? 1 << (unsigned int)vpidx : 0;
    }
    return vpmask & viewportmask;
}
}

namespace NRadEngine {
unsigned int CGScene::ActorVolumeLightVPMask(CGVolumetricLightInstance &lightinst, unsigned __int64 lidx) const
{
    if (lightinst.GetVolumeLight().PrimaryColor().SquaredMag() <= 0.0f)
        return 0;
    const unsigned __int64 lightoffset = visdata.VolumeOffset();
    const unsigned __int64 stridx = lightoffset + lidx;
    const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
    unsigned int vpmask = 0;
    if (lightinst.CurrentlyEnabled()) {
        for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx)
            vpmask |= cullingstrs[vpidx][stridx / 32].True_(stridx % 32) ? 1 << (unsigned int)vpidx : 0;
    }
    return vpmask & viewportmask;
}
}

namespace NRadEngine {
unsigned int CGScene::LevelLightVPMask(CGLightInstance &light, unsigned __int64 lidx) const
{
    if (light.Light().PrimaryColor().SquaredMag() <= 0.0f)
        return 0;
    unsigned int ignorevis = 0;
    const unsigned __int64 lightoffset = visdata.LightOffset();
    const unsigned __int64 stridx = lightoffset + lidx;
    const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
    unsigned int vpmask = 0;
    if (light.CurrentlyEnabled()) {
        for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx) {
            const unsigned int visible = (ignorevis || visibilitystrs[vpidx][stridx / 32].True_(stridx % 32)) && cullingstrs[vpidx][stridx / 32].True_(stridx % 32);
            vpmask |= visible ? 1 << (unsigned int)vpidx : 0;
        }
    }
    return vpmask & viewportmask;
}
}

namespace NRadEngine {
unsigned int CGScene::LevelVolumeLightVPMask(CGVolumetricLightInstance &lightinst, unsigned __int64 lidx) const
{
    if (lightinst.GetVolumeLight().PrimaryColor().SquaredMag() <= 0.0f)
        return 0;
    const unsigned __int64 lightoffset = visdata.VolumeOffset();
    const unsigned __int64 stridx = lightoffset + lidx;
    const unsigned __int64 numviewports = CGRenderConfig::NumActiveViewports();
    unsigned int vpmask = 0;
    if (lightinst.CurrentlyEnabled()) {
        for (unsigned __int64 vpidx = 0; vpidx < numviewports; ++vpidx)
            vpmask |= (visibilitystrs[vpidx][stridx / 32].True_(stridx % 32) && cullingstrs[vpidx][stridx / 32].True_(stridx % 32)) ? 1 << (unsigned int)vpidx : 0;
    }
    return vpmask & viewportmask;
}
}

namespace NRadEngine {
unsigned int GetInstanceVisIndexShadow(unsigned __int64);
void CGScene::BindBoneCache(const CGBoneCache &bonecache_)
{
    bonecache = &bonecache_;
}
}

namespace NRadEngine {
const SGProbeResources * CGScene::GetReflectionProbe(const CSphere &sphere_, unsigned int checkvolumes, unsigned __int64 &probeidx, float &mindist) const
{
    CSphere sphere = sphere_;
    sphere.c = sphere.c * currtransfinv;
    return reflectionprobes.GetReflectionProbe(sphere, checkvolumes, probeidx, mindist);
}
}

namespace NRadEngine {
void CGScene::GetVisibleRegions(CSimpleTable<COBB> &regions, CSimpleTable<unsigned short> &vpmasks) const
{
    visdata.GetVisibleRegions(visibilitystrs, regions, vpmasks);
}
}

namespace NRadEngine {
void CGScene::SetActorVisibility(const SActorVisResult &actorvis)
{
    actorvisibility = actorvis;
}
}

namespace NRadEngine {
SActorVisResult CGScene::QueryActorVis(unsigned int visboxidx) const
{
    return visdata.ActorQuery(visboxidx, visibilitystrs);
}
}

namespace NRadEngine {
void CGScene::QueryIrradianceDistance(const C3Vector &pos, float &distance, float &density, unsigned __int64 &volumeindex) const
{
    irvolumes.QueryDistance(pos, distance, density, volumeindex);
}
}

namespace NRadEngine {
void CGScene::GetIrradiance(unsigned __int64 volumeindex, SGIrradianceQuery &query) const
{
    irvolumes.GetVolumeData(volumeindex, dirlightdata, primarydirlightidx, query);
}
}

namespace NRadEngine {
void CGScene::BeginUpdateInstanceBuffers()
{
    if (staticinstances.Initialized())
        staticinstances.BeginUpdateBuffers();
}
}

namespace NRadEngine {
void CGScene::UpdateLODFadeBuffer(unsigned __int64 vpidx)
{
    if (staticinstances.Initialized())
        staticinstances.UpdateLODFadeBuffer(vpidx, instfadeamounts[vpidx]);
}
}

namespace NRadEngine {
void CGScene::UpdateVisibleInstanceBuffer(unsigned __int64 vpidx, unsigned __int64 meshidx)
{
    if (!staticinstances.Initialized())
        return;
    staticinstances.UpdateVisBuffer(vpidx, meshidx, visibilitystrs[vpidx], cullinginstancestrs[vpidx], instfadeamounts[vpidx], visdata.InstanceOffset());
}
}
namespace NRadEngine {
void CGScene::UpdateVisibleInstanceBufferShadow(unsigned __int64 meshidx, const CGLightInstance &light, const CSimpleTable<CFlagsT<unsigned int, 1> > &cullingstr)
{
    if (!staticinstances.Initialized())
        return;
    if (light.ParentScene() && light.ParentScene() != this)
        return;
    if (!staticinstresource->HasInstances())
        return;
    const CFlagsT<unsigned int, 1> *lightvisstr = 0;
    visdata.QueryShadowLight(light.Light().LightParams().visindex, shadowvisibilitystr, lightvisstr);
    const unsigned int shadowvisidx = GetInstanceVisIndexShadow(light.ShadowMapIndex());
    if (lightvisstr)
        staticinstances.UpdateVisBufferShadow(meshidx, lightvisstr, instfadeamounts, visdata.InstanceOffset(), shadowvisidx);
    else
        staticinstances.UpdateVisBufferShadowDyn(meshidx, cullingstr, instfadeamounts, shadowvisidx);
}
}

namespace NRadEngine {
void CGScene::UpdateVisibleInstanceBufferCascade(unsigned __int64 vpidx, unsigned __int64 meshidx, const CGLightInstance &light, unsigned __int64 cascadeidx, const CSimpleTable<CFlagsT<unsigned int, 1> > &cullingstr)
{
    if (!staticinstances.Initialized() || primarydirlightidx >= 7)
        return;
    if (!staticinstresource->HasInstances())
        return;
    const CFlagsT<unsigned int, 1> *shadowvisstr = 0;
    const unsigned __int64 cascadevisoffset = visdata.GetCascadeLightOffset(light.Light().Direction());
    if (cascadevisoffset != (unsigned __int64)-1)
        shadowvisstr = &cascadevisibilitystrs[vpidx][cascadevisoffset];
    const unsigned int instanceoffset = visdata.InstanceOffset();
    if (shadowvisstr)
        staticinstances.UpdateVisBufferCascadeVis(vpidx, meshidx, shadowvisstr, cullingstr, instfadeamounts[vpidx], instanceoffset, primarydirlightidx, cascadeidx);
    else
        staticinstances.UpdateVisBufferCascade(vpidx, meshidx, cullingstr, instfadeamounts[vpidx], instanceoffset, primarydirlightidx, cascadeidx);
}
}

namespace NRadEngine {
void CGScene::EndUpdateInstanceBuffers()
{
    if (staticinstances.Initialized())
        staticinstances.EndUpdateBuffers();
}
}

namespace NRadEngine {

void CGScene::SetLightEnabled(CSymbol64 name, unsigned int enabled, unsigned int hex)
{
    unsigned int found = 0;
    if (hex) {
        CGVolumetricLightInstance *light = VolumetricLightInstance(name);
        if (light) {
            light->SetEnabled(enabled);
            found = 1;
        }
    } else {
        CGLight *light = Light(name);
        if (light) {
            light->SetEnabled(enabled);
            found = 1;
        }
    }
    if (!found)
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "SetLightEnabled: Scene %s cannot find light %s", AssetID().String(), name.String()); } while (0);
}
}

namespace NRadEngine {
void CGScene::SetLightColor(CSymbol64 name, C3Vector color, unsigned int hex)
{
    unsigned int found = 0;
    if (hex) {
        CGVolumetricLightInstance *light = VolumetricLightInstance(name);
        if (light) {
            const C4Vector &oldcolor = light->GetVolumeLight().LightParams().primarycolor;
            const float intensity = CMath::Max<float>(oldcolor.x, oldcolor.y, oldcolor.z);
            light->SetPrimaryColor(color * intensity);
            found = 1;
        }
    } else {
        CGLightInstance *light = LightInstance(name);
        if (light) {
            const C3Vector &oldcolor = light->Light().LightParams().primarycolor;
            const float intensity = CMath::Max<float>(oldcolor.x, oldcolor.y, oldcolor.z);
            light->SetPrimaryColor(color * intensity);
            found = 1;
        }
    }
    if (!found)
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "SetLightColor: Scene %s cannot find light %s", AssetID().String(), name.String()); } while (0);
}
}

namespace NRadEngine {
void CGScene::SetLightIntensity(CSymbol64 name, float intensity, unsigned int hex)
{
    unsigned int found = 0;
    if (hex) {
        CGVolumetricLightInstance *light = VolumetricLightInstance(name);
        if (light) {
            const C4Vector &oldcolor = light->GetVolumeLight().LightParams().primarycolor;
            const float oldintensity = CMath::Max<float>(oldcolor.x, oldcolor.y, oldcolor.z);
            C4Vector color = oldcolor / oldintensity;
            color.x = CMath::Saturate(color.x);
            color.y = CMath::Saturate(color.y);
            color.z = CMath::Saturate(color.z);
            light->SetPrimaryColor(color.To3D() * intensity);
            found = 1;
        }
    } else {
        CGLightInstance *light = LightInstance(name);
        if (light) {
            const C3Vector &oldcolor = light->Light().LightParams().primarycolor;
            const float oldintensity = CMath::Max<float>(oldcolor.x, oldcolor.y, oldcolor.z);
            C3Vector color = oldcolor / oldintensity;
            color.x = CMath::Saturate(color.x);
            color.y = CMath::Saturate(color.y);
            color.z = CMath::Saturate(color.z);
            light->SetPrimaryColor(color * intensity);
            found = 1;
        }
    }
    if (!found)
        do { NWriteLog::WriteLog(NWriteLog::eError, 0, "SetLightIntensity: Scene %s cannot find light %s", AssetID().String(), name.String()); } while (0);
}
}

namespace NRadEngine {
void CGScene::SetLightAttenuation(CSymbol64 name, float atten, unsigned int hex)
{
    if (hex) {
        CGVolumetricLightInstance *light = VolumetricLightInstance(name);
        if (light) {
            light->GetVolumeLight().LightParams().attenfactor = atten;
            return;
        }
    } else {
        CGLight *light = Light(name);
        if (light) {
            light->LightParams().attenmethod = atten;
            return;
        }
    }
    do { NWriteLog::WriteLog(NWriteLog::eError, 0, "SetLightAttenuation: Scene %s cannot find light %s",
                        AssetID().String(), name.String()); } while (0);
}
}

namespace NRadEngine {
void CGScene::FadeLightsInSceneSet(CSymbol64 setname, unsigned int fadein, float fadetime)
{
    if (CMath::FuzzyCmpLE(fadetime, 0.0f, 4.76837158e-07f))
        return;

    const CGSceneSetsData &sets = Data().Sets();
    unsigned int setidx = sets.LookupSet(setname);
    SSceneSetMaskData mask;
    if (setidx == 0xffffffff) {
        setidx = sets.LookupGroup(setname);
        if (setidx == 0xffffffff) {
            do { NWriteLog::WriteLog(NWriteLog::eError, 0, "Unable to find set %s in scene %s to fade lights", setname.String(), AssetID().String()); } while (0);
            return;
        }
        mask = sets.Group(setidx).mask;
    } else {
        mask.SetBit(setidx);
    }

    for (unsigned __int64 i = 0; i < lights.Used(); ++i) {
        const SSceneSetMask &lmask = lights[i].LightParams().scenemask;
        const unsigned int fade = lmask.IsSetActive(mask);
        if (fade)
            lightinstances[i].StartFade(fadein, fadetime);
    }
    for (unsigned __int64 i = 0; i < vlightinstances.Used(); ++i) {
        const SSceneSetMask &lmask = vlightinstances[i].GetVolumeLight().LightParams().scenemask;
        const unsigned int fade = lmask.IsSetActive(mask);
        if (fade)
            vlightinstances[i].StartFade(fadein, fadetime);
    }
}
}

namespace NRadEngine {
void CGScene::ShowOutlineMeshesInSet(unsigned int setidx, unsigned int show)
{
    SSceneSetMaskData setmask;
    setmask.SetBit(setidx);
    const unsigned __int64 nummeshes = meshes.Used();
    for (unsigned __int64 i = 0; i < nummeshes; ++i) {
        CTableXT<CGDrawDataSet> &drawdatasets = meshes[i].DrawDataSets();
        const unsigned __int64 numdatasets = drawdatasets.Used();
        for (unsigned __int64 j = 0; j < numdatasets; ++j) {
            if (drawdatasets[j].InSceneSetMask(setmask))
                drawdatasets[j].ShowOutlineDraw(show);
        }
    }
}
}
