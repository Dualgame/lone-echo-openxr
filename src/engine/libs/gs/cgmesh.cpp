#ifdef LEQ_ANDROID
#include "leq_draws.h"
#endif
#include "error/errormacros.h"
#include "engine/libs/gs/cgmesh.h"
#include "gs/cgmesh.h"
#include "gs/cgdrawdataset.h"
#include "gs/cgbuffer.h"
#include "gs/compute/cgcomputeblendshape.h"
#include "engine/libs/gs/cgcachedbuffer.h"
#include "essentials/cmemorycontext.h"
#include "essentials/cglobal.h"
#include "error/cerrmsg.h"
#include "essentials/csymbol64.h"
#include "gs/cgdynamicinstanceresource.h"
#include "gs/cgmaterial.h"
#include "gs/cgrenderer.h"
#include "gs/cgmeshlistresource.h"
#include "gs/cgstaticinstanceresource.h"
#include "gs/lighttypes.h"
#include "numerics/c44matrix.h"
#include "numerics/csphere.h"
#include "engine/libs/gs/compute/cgcomputelighting.h"
namespace NRadEngine {
static const CSymbol64 kBlendShapeMeshBuffer = RAD_SYM("k_blend_shape_output_buffer");
}

namespace NRadEngine {
inline unsigned int CGMesh::HasMorphTargets() const { return meshdata->morphbufferidx != 0xffffffff; }
}

namespace NRadEngine {
void CGMesh::InitializeBlendShapes(unsigned int numvertspermesh, unsigned int numtargets, const CGBuffer *blendshapetargets, const CGBuffer *blendshapeindices) {
    computeblendshape = new (CMemoryContext::CurrentPtr()->Alloc(sizeof(SComputeBlendShapeEntry))) SComputeBlendShapeEntry();
    computeblendshape->Initialize(numvertspermesh, numtargets, blendshapetargets, blendshapeindices);
    CGlobal<CGComputeBlendShape>::Instance()->Register(computeblendshape);
    float weight = 0.0f;
    blendshapeweights.Grow(&weight, numtargets);
}
}

namespace NRadEngine {

inline int CGMesh::OverrideBlendShapeBuffer(CGDrawDataSet &drawset)
{
    if (!drawset.OverrideInputBuffer(kBlendShapeMeshBuffer, (EShaderType)0, &computeblendshape->outputbuffer.BufferInput()))
        return CErrMsg::CreateAndAddError(RAD_BUILD_ROOT "/rad14/dev/src/engine/libs/gs/cgmesh.cpp", 113, RAD_SYM("RAD:CODE ERROR"),
                                          "Morphing isn't enabled on the material, but there are blend shapes on the mesh %s: cannot setbuffer %s",
                                          meshdata->name.String(), kBlendShapeMeshBuffer.String());
    return 0;
}
void CGMesh::SubmitBlendShapeBuffers()
{
    if (!computeblendshape)
        return;
    unsigned int activetargets = 0;
    for (unsigned int i = 0; i < blendshapeweights.Used(); ++i) {
        if (CMath::Abs(blendshapeweights[i]) > 2.38418579e-07f) {
            computeblendshape->weightindexbuffer.Set(activetargets, SBlendShapeWeightIndex(blendshapeweights[i], i));
            ++activetargets;
        }
    }
    computeblendshape->visible = 1;
    computeblendshape->constants.activetargets = activetargets;
    computeblendshape->Submit();
}

int CGMesh::Initialize(const SGMeshInit &init)
{
    SGMeshRuntimeData runtimedata;
    if (init.meshlist) {
        init.meshlist->Resource()->GetMeshRuntimeData(init.meshidx, runtimedata);
    } else if (init.instancelist) {
        init.instancelist->GetMeshRuntimeData(init.meshidx, runtimedata);
    } else {
        RAD_ASSERT(init.dyninstlist != nullptr);
        init.dyninstlist->GetMeshRuntimeData(init.meshidx, runtimedata);
    }

    meshdata = runtimedata.meshdata;
    flags = meshdata->flags;
    flags.SetTo(0x40, init.enablepropedit);
    const unsigned int tessellateshadows = flags.True(0x100);
    const unsigned int castshadows = flags.True(1);
    const unsigned int shadowonly = flags.True(2);
    const unsigned int usealtfx = flags.True(0x200);

    const CGRenderParams *renderparams = runtimedata.renderparams;
    const unsigned __int64 numsubsets = meshdata->numrenderparams;
    const CGVertexBufferData &vbdata = *runtimedata.vbdata;
    const CGIndexBufferData &ibdata = *runtimedata.ibdata;

    CGVertexBuffer vb(1);
    vb.Bind(vbdata.format, runtimedata.rawvb, 0, vbdata.numvertices, 0);
    CGIndexBuffer ib;
    ib.Bind(runtimedata.rawib, 0, ibdata.numindices, 0);

    const CGBoneCache *drawdatabonecache = init.bonecache;
    const unsigned int hasmorphtargets = HasMorphTargets();

    unsigned int hasshadowmaterial = 0;
    for (unsigned __int64 i = 0; i < numsubsets; ++i) {
        const CGMaterial &material = init.GetMaterial(renderparams[i].materialidx);
        if (CGMaterial::IsShadowMaterialType(material.MaterialType())) {
            hasshadowmaterial = 1;
            break;
        }
    }

    CGlobal<CGRenderer> renderer(nullptr);
    CGDrawDataSet::SGDrawDataSettings settings;
    settings.tessellateshadows = (unsigned char)tessellateshadows;
    settings.shadowonly = (unsigned char)shadowonly;
    settings.enableshadow = (unsigned char)castshadows;
    settings.enablemorphing = (unsigned char)hasmorphtargets;
    settings.usealternatefx = (unsigned char)usealtfx;
    settings.enableditherprepass = init.enableditherprepass;
    settings.shadowfadedist = meshdata->shadowfadedist;
    settings.lightmask = meshdata->lightmask;
    settings.specprobes = init.specprobes;
    settings.irrcbuffer = init.irrcbuffer;
    settings.reflcbuffer = runtimedata.cbuffer ? runtimedata.cbuffer : init.reflcbuffer;
    settings.transfcbuffer = init.transfcbuffer;
    settings.outlinemode = meshdata->outlinemode;

    if (hasmorphtargets) {
        const CGBuffer *morphmeshbuffer = nullptr;
        const CGBuffer *morphindexbuffer = nullptr;
        const unsigned __int64 bufidx = meshdata->morphbufferidx;
        if (init.meshlist) {
            morphmeshbuffer = &init.meshlist->Resource()->MorphTargetBuffer(bufidx);
            morphindexbuffer = &init.meshlist->Resource()->MorphIndexBuffer(bufidx);
        } else if (init.instancelist) {
            morphmeshbuffer = &init.instancelist->MorphTargetBuffer(bufidx);
            morphindexbuffer = &init.instancelist->MorphIndexBuffer(bufidx);
        } else {
            RAD_ASSERT(init.dyninstlist != nullptr);
            init.dyninstlist->MorphTargetBuffer(bufidx);
            init.dyninstlist->MorphIndexBuffer(bufidx);
        }
        if (morphmeshbuffer)
            InitializeBlendShapes(vbdata.numvertices, meshdata->morphcount, morphmeshbuffer, morphindexbuffer);
    }

    if (init.drawdataallocator)
        drawdatasets.SetAllocator(*init.drawdataallocator);
    drawdatasets.SetExpansion(numsubsets);
    drawdatasets.Grow((const CGDrawDataSet *)nullptr, numsubsets);
    needssortkey = 0;
    for (unsigned __int64 i = 0; i < numsubsets; ++i) {
        const CGRenderParams &drawparams = renderparams[i];
        settings.sortpriority = drawparams.sortpriority;
        settings.sortbias = drawparams.sortbias + init.sortbias;
        settings.scenemask = drawparams.scenemask.IsEnabled() ? &drawparams.scenemask : nullptr;

        SGDrawDataInit drawinit;
        drawinit.material = &init.GetMaterial(drawparams.materialidx);
        drawinit.permutation = drawparams.permutation;
        drawinit.primtype = (EPrimType)drawparams.primtype;
        drawinit.ib = ib;
        drawinit.ib.SetCount(drawparams.idxcount);
        drawinit.ib.SetStartIndex(drawparams.idxstart);
        drawinit.instanced = init.instanced;
        drawinit.dynamicinstancing = init.dynamicinstancing;
        drawinit.initvbdesc = init.initvbdesc;
        drawinit.vb = vb;
        drawinit.bonecache = drawdatabonecache;
        drawinit.shaderset = &init.GetShaderSet(drawparams.shadersetidx);
        settings.depthonlyshader = drawparams.depthonlyshaderidx != 0xffffffff ? &init.GetShaderSet(drawparams.depthonlyshaderidx) : nullptr;
        settings.ditherdepthonlyshader = drawparams.ditherdepthonlyidx != 0xffffffff ? &init.GetShaderSet(drawparams.ditherdepthonlyidx) : nullptr;
        settings.prepassshader = drawparams.prepassidx != 0xffffffff ? &init.GetShaderSet(drawparams.prepassidx) : nullptr;
        settings.ditherprepassshader = drawparams.ditherprepassidx != 0xffffffff ? &init.GetShaderSet(drawparams.ditherprepassidx) : nullptr;

        CGDrawDataSet &drawset = drawdatasets[i];
        RAD_RETURN_ON_ERROR(drawset.Initialize(drawinit, settings));
#ifdef LEQ_ANDROID
        const auto resource = init.meshlist ? init.meshlist->Resource()->Name() :
                              init.instancelist ? init.instancelist->Name() : init.dyninstlist->Name();
        // CGScene::PrivInitMeshes supplies the level's light buffer only for non-actors.
        const bool level = init.instancelist || (init.meshlist && init.dirlightbuffer);
        const char *kind = drawset.maindraw.vstate.skinningenabled ? "skinned" : level ? "static" : "dynamic";
        const char *lod = "-";
        if (init.instancelist) {
            // A draw can batch different nodes. Only label it when every instance has the same fade class.
            const auto &data = init.instancelist->InstancesData();
            for (unsigned j = 0; j < data.instancescount[init.meshidx]; ++j) {
                const unsigned fade = data.lodfadelookup[data.instanceoffsets[init.meshidx] + j];
                const auto *rows = data.lod.lodfadeslopeoffs.Get() + fade / 4 * 4;
                float slopes[16];
                memcpy(slopes, rows, sizeof(slopes));
                const bool in = slopes[fade % 4] > 0, out = slopes[8 + fade % 4] < 0;
                const char *type = in ? (out ? "band" : "far") : (out ? "near" : "always");
                if (j && strcmp(lod, type)) { lod = "mixed"; break; }
                lod = type;
            }
        }
        auto tag = [&](const CGDrawData &d) {
            ::NLeq::DrawMesh(&d, &drawset.maindraw, resource, meshdata->name, (unsigned)init.meshidx,
                drawinit.material->resource ? (uint64_t)drawinit.material->resource->Name() : 0, kind, lod, level);
        };
        tag(drawset.maindraw);
        for (const auto &d : drawset.passdraws)
            tag(d);
#endif
        if (init.dirlightbuffer)
            drawset.SetDirLightBuffer(init.dirlightbuffer);
        if (hasmorphtargets)
            RAD_RETURN_ON_ERROR(OverrideBlendShapeBuffer(drawset));
        needssortkey |= drawset.NeedsSortKey();
    }
    if (init.instanced)
        needssortkey = 0;
    return 0;
}
}

namespace NRadEngine {
int CGMesh::Shutdown()
{
    CAllocator &allocator = CMemoryContext::Gpu();
    for (auto &drawdataset : drawdatasets)
        RAD_RETURN_ON_ERROR(drawdataset.Shutdown(allocator));
    drawdatasets.Reset();
    if (computeblendshape) {
        CGlobal<CGComputeBlendShape>::Instance()->UnRegister(computeblendshape);
        computeblendshape->Shutdown();
        RAD_DELETE(computeblendshape);
        computeblendshape = 0;
    }
    blendshapeweights.Reset();
    return 0;
}
}

namespace NRadEngine {
void CGMesh::Render(SGMeshRenderContext &rendercontext, unsigned short vpmask) const
{
    RAD_ASSERT(meshdata != nullptr);
    C3Vector sortpos(0.0f);
    if (needssortkey)
        sortpos = BoundingSphere().c * rendercontext.scenetransf;

    for (const CGDrawDataSet &drawset : drawdatasets) {
        unsigned short activevps = vpmask;
        if (rendercontext.activesets)
            activevps &= drawset.ActiveViewports(*rendercontext.activesets);
        if (activevps) {
            if (needssortkey)
                drawset.Render(rendercontext.rendercollector, activevps, 0, sortpos, 0);
            else
                drawset.Render(rendercontext.rendercollector, activevps, 0, 0);
        }
    }
}
}

namespace NRadEngine {
void CGMesh::RenderInstanced(SGMeshRenderContext &rendercontext, unsigned short vpmask, unsigned short dithervpmask, const C3Vector &sortpos) const
{
    RAD_ASSERT(meshdata != nullptr);
    for (const CGDrawDataSet &drawset : drawdatasets) {
        unsigned short activevps = vpmask;
        unsigned short activedithervps = dithervpmask;
        if (rendercontext.activesets) {
            const unsigned short viewports = drawset.ActiveViewports(*rendercontext.activesets);
            activevps &= viewports;
            activedithervps &= viewports;
        }
        if (activevps)
            drawset.Render(rendercontext.rendercollector, activevps, activedithervps, sortpos, 0);
    }
}
}

namespace NRadEngine {
void CGMesh::RenderShadow(SGMeshShadowRenderContext &rendercontext) const
{
    for (const CGDrawDataSet &drawset : drawdatasets) {
        const unsigned int isactive = rendercontext.activesets ? drawset.IsActive(*rendercontext.activesets) : 1;
        if (isactive)
            drawset.RenderShadow(rendercontext.rendercollector, rendercontext.shadowmapidx, rendercontext.cameradist, rendercontext.shadowdrawmask);
    }
}
}

namespace NRadEngine {
void CGMesh::RenderShadowCascade(SGMeshCascadeRenderContext &rendercontext, unsigned short vpmask) const
{
    const unsigned int dirlightmask = GetShadowDirLightMask(meshdata->dirlightmask);
    if (!(dirlightmask & (1 << rendercontext.dirlightidx)))
        return;

    for (const CGDrawDataSet &drawset : drawdatasets) {
        unsigned short activevps = vpmask;
        if (rendercontext.activesets)
            activevps &= drawset.ActiveViewports(*rendercontext.activesets);
        if (activevps)
            drawset.RenderShadowCascade(rendercontext.rendercollector, activevps, rendercontext.sphereidx, rendercontext.cameradist, rendercontext.shadowmapidx);
    }
}
}

const ::NRadEngine::CGMeshData * NRadEngine::CGMesh::MeshData() const { return meshdata; }

namespace NRadEngine {
void CGMesh::SetReflectionProbeMap(const SGProbeResources *probemaps, unsigned int force)
{
    for (CGDrawDataSet &drawdataset : drawdatasets)
        drawdataset.SetReflectionProbeMap(probemaps, force);
}
}

namespace NRadEngine {
void CGMesh::SetInstanceCount(unsigned int instancecount, unsigned int ditherfadecount)
{
    for (CGDrawDataSet &drawdataset : drawdatasets)
        drawdataset.SetInstanceCount(instancecount, ditherfadecount);
}
}

namespace NRadEngine {
void CGMesh::SetInstanceCounts(const unsigned int *counts, const unsigned int *offsets)
{
    for (auto &drawdataset : drawdatasets)
        drawdataset.SetInstanceCounts(counts, offsets);
}
}

namespace NRadEngine {
void CGMesh::SetIndirectDrawArgs(const SGIndirectArgs &args, unsigned offset, unsigned stride, unsigned count) {
    const auto n = drawdatasets.Used();
    for (unsigned __int64 i = 0; i < n; ++i)
        drawdatasets[i].SetIndirectDrawArgs(args, offset + unsigned(i) * stride, count);
}
}

namespace NRadEngine {
void CGMesh::SetLightMap(const SGLightMapTextures *textures)
{
    for (auto &drawdataset : drawdatasets)
        drawdataset.SetLightMap(textures, 0);
}
}

namespace NRadEngine {
void CGMesh::SetIrradiance(const SGIrradianceQuery &irradiance)
{
    for (CGDrawDataSet &drawdataset : drawdatasets)
        drawdataset.SetIrradiance(irradiance, 0);
}
}

namespace NRadEngine {
void CGMesh::OverrideInputBuffer(CSymbol64 name, EShaderType type, const SGBufferInput *input)
{
    for (auto &drawdataset : drawdatasets)
        drawdataset.OverrideInputBuffer(name, type, input);
}
}
