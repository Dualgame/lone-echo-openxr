#include "gs/cgdyninstancerenderer.h"
#include "numerics/c3vector.h"
#include "gs/cgmesh.h"
#include "essentials/csymbol64.h"
#include "gs/gstypes_win7.h"
#include "gs/cgstaticinstanceresource.h"
#include "gs/cgrawinterface.h"
#include "gs/cgrenderconfig.h"
#include "gs/cgvisibility.h"
#include "gs/cgdrawdata.h"
#include "gs/cgdrawdataset.h"
#include "gs/cgrendercollector.h"
#include "gs/cgrenderpool.h"
#include "essentials/cmemorycontext.h"

#include "engine/libs/essentials/csymbol64.h"
namespace NRadEngine {
static const CSymbol64 kVisibleIndicesName = RAD_SYM("k_visibleindices");
static const CSymbol64 kInstanceDataName = RAD_SYM("k_instancedata");
static const CSymbol64 kInstanceTypeDataName = RAD_SYM("k_instancetype_data");
static const CSymbol64 kInstancePrevTransformsName = RAD_SYM("k_instprevtransforms");
static const CSymbol64 kInstanceDynamicGIName = RAD_SYM("k_instdynamicgi");
}
#include "engine/libs/essentials/safecast.h"

namespace NRadEngine {
void CGDynInstanceRenderer::Initialize(const CGBuffer &instbuff_, const CGBuffer &prevxformbuff_, const CGBuffer &visbuff_, const CGBuffer &gibuff_,
                                       unsigned __int64 maxinstanceslots, unsigned __int64 maxmeshes, CAllocator &gpualloc_)
{
    instbuff = &instbuff_;
    prevxformbuff = &prevxformbuff_;
    gibuff = &gibuff_;
    visbuff = &visbuff_;
    gpualloc = &gpualloc_;
#ifdef LEQ_ANDROID
    const unsigned __int64 step = LeqViewStep(sizeof(SGStaticInstanceTypeData));
#else
    const unsigned __int64 step = 1;
#endif
    SGStructuredBufferInit buffinit(NULL, sizeof(SGStaticInstanceTypeData), maxinstanceslots * step, 1, 0, 0, 0, 0, "Dynamic Inst Offsets Buffer");
    offsetsbuff.Initialize(buffinit, *gpualloc);
    slotoffsets.Init(maxinstanceslots, 0, CMemoryContext::CurrentPtr());
    for (unsigned __int64 i = 0; i < maxinstanceslots; ++i) {
        slotoffsets.Grow();
        slotoffsets.GetLast() = offsetsbuff.CreateSubView(i * step, 1);
    }
    instslots.Init(maxinstanceslots, 0, CMemoryContext::CurrentPtr());
    slotdata.Init(maxinstanceslots, 0, CMemoryContext::CurrentPtr());
    meshes.Init(maxmeshes, 0, CMemoryContext::CurrentPtr());
}
}

namespace NRadEngine {
void CGDynInstanceRenderer::Shutdown()
{
    if (gpualloc == NULL)
        return;
    for (unsigned __int64 i = 0; i < slotoffsets.Used(); ++i)
        CGRawInterface::DestroyInputBuffer(slotoffsets[i]);
    offsetsbuff.Shutdown();
    instslots.Reset(0);
    slotdata.Reset(0);
    slotoffsets.Reset(0);
    meshes.Reset(0);
    instbuff = NULL;
    prevxformbuff = NULL;
    gibuff = NULL;
    visbuff = NULL;
    gpualloc = NULL;
}
}

namespace NRadEngine {
void CGDynInstanceRenderer::Reset()
{
    instslots.SetUsed(0);
    slotdata.SetUsed(0);
    meshes.SetUsed(0);
}
}

namespace NRadEngine {
unsigned int CGDynInstanceRenderer::AddInstanceSlot(unsigned int instbuffoffs, unsigned int prevxformoffs, unsigned int visoffs, unsigned int gioffs, unsigned int numinstances, unsigned int lodidx)
{
    if (instslots.Used() == instslots.Max())
        return 0xffffffff;
    instslots.Grow();
    SGStaticInstanceTypeData &data = instslots.GetLast();
    data.startoffset = instbuffoffs;
    data.visoffset = visoffs;
    data.datacount = (unsigned int)kInstanceDataDwords;
    data.dyninstgioffset = gioffs;
    data.totalnuminstances = numinstances;
    data.prevxformoffset = prevxformoffs;
    data.vertexsize = 0;
    data.lodfadecount_lodidx = uint8_(lodidx);
    SSlotData slot;
    slot.meshoffset = uint32_(meshes.Used());
    slot.nummeshes = 0;
    slotdata.Grow(slot);
    return (unsigned int)(instslots.Used() - 1);
}
}

namespace NRadEngine {

unsigned int CGDynInstanceRenderer::AddInstanceMesh(CGMesh &mesh, unsigned int instslot, unsigned int viewportmask, const C3Vector &sortpos, const SGIndirectArgs *args, unsigned int argsoffs, unsigned int drawstride, unsigned int visstride, unsigned int visstridx)
{
    const SGStaticInstanceTypeData &insttype = instslots[instslot];
    SMeshSlot meshslot;
    meshslot.mesh = &mesh;
    meshslot.sortpos = sortpos;
    meshslot.viewportmask = viewportmask;
    meshslot.instslot = instslot;
    meshslot.visstridx = visstridx;
    meshes.Grow(meshslot);

    mesh.OverrideInputBuffer(kVisibleIndicesName, eVertexShader, &visbuff->bufferinput);
    mesh.OverrideInputBuffer(kInstanceDataName, eVertexShader, &instbuff->bufferinput);
    mesh.OverrideInputBuffer(kInstanceTypeDataName, eVertexShader, &slotoffsets[instslot]);
    mesh.OverrideInputBuffer(kInstancePrevTransformsName, eVertexShader, &prevxformbuff->bufferinput);
    mesh.OverrideInputBuffer(kInstanceDynamicGIName, ePixelShader, &gibuff->bufferinput);

    if (args)
        mesh.SetIndirectDrawArgs(*args, argsoffs, drawstride, visstride);
    else
        mesh.SetInstanceCount(insttype.totalnuminstances, 0);

    unsigned int meshidx = slotdata[instslot].nummeshes++;
    return meshidx;
}
}

namespace NRadEngine {
void CGDynInstanceRenderer::RemoveMesh(const CGMesh &mesh)
{
    for (unsigned __int64 i = 0; i < meshes.Used(); ++i) {
        const SMeshSlot &slot = meshes[i];
        if (slot.mesh == &mesh) {
            --slotdata[slot.instslot].nummeshes;
            for (unsigned __int64 j = slot.instslot + 1; j < slotdata.Used(); ++j)
                --slotdata[j].meshoffset;
            meshes.Remove(i);
            --i;
        }
    }
}
}

namespace NRadEngine {
void CGDynInstanceRenderer::UpdateFinished(unsigned int updatebuffer)
{
    if (instslots.Used() && updatebuffer)
#ifdef LEQ_ANDROID
    {
        SGStaticInstanceTypeData *mapped = static_cast<SGStaticInstanceTypeData *>(offsetsbuff.Map());
        const unsigned __int64 step = LeqViewStep(sizeof(SGStaticInstanceTypeData));
        for (unsigned __int64 i = 0; i < instslots.Used(); ++i)
            CMemory::Copy(&mapped[i * step], &instslots[i], sizeof(SGStaticInstanceTypeData));
        offsetsbuff.Unmap();
    }
#else
        offsetsbuff.MapAndSetData(instslots.Get(), instslots.Used() * sizeof(SGStaticInstanceTypeData));
#endif
}
}

namespace NRadEngine {
unsigned int GetInstanceVisIndexMain(unsigned __int64);

void CGDynInstanceRenderer::Render(SGMeshRenderContext &context) const
{
    const unsigned int numviewports = CGRenderConfig::NumActiveViewports();
    const unsigned int activevps = CGRenderConfig::ActiveViewportMask();
    for (const SMeshSlot &slot : meshes) {
        const unsigned int visstridx = slot.visstridx;
        unsigned int vpmask = visibility ? (*visibility)[visstridx].vpmask : 0xffff;
        vpmask &= slot.viewportmask & activevps;
        if (cullingstrs) {
            for (unsigned int vpidx = 0; vpidx < numviewports; ++vpidx) {
                const unsigned int visidx = GetInstanceVisIndexMain(vpidx);
                if ((*cullingstrs)[visidx][visstridx / 32].False_(visstridx % 32))
                    vpmask &= ~(1 << vpidx);
            }
        }
        if (vpmask)
            slot.mesh->RenderInstanced(context, (unsigned short)vpmask, 0, slot.sortpos);
    }
}
}

namespace NRadEngine {
unsigned int GetInstanceVisIndexShadow(unsigned __int64);

void CGDynInstanceRenderer::RenderShadow(SGMeshShadowRenderContext &context) const
{
    for (const SMeshSlot &slot : meshes) {
        const unsigned int visstridx = slot.visstridx;
        if (visibility && !(*visibility)[visstridx].vpmask)
            continue;
        if (cullingstrs) {
            const unsigned int visidx = GetInstanceVisIndexShadow(context.shadowmapidx);
            if ((*cullingstrs)[visidx][visstridx / 32].False_(visstridx % 32))
                continue;
        }
        for (const CGDrawDataSet &drawset : slot.mesh->DrawDataSets()) {
            const CGDrawData *shadowdraw = drawset.DepthOnlyDraw();
            CGRenderPool::ERenderPool pool = (CGRenderPool::ERenderPool)drawset.ShadowRenderPool();
            if ((drawset.ShadowDrawMask() & context.shadowdrawmask) && shadowdraw)
                context.rendercollector.AddShadowDrawData(context.shadowmapidx, shadowdraw, pool);
        }
    }
}
}

namespace NRadEngine {
unsigned int GetInstanceVisIndexCascade(unsigned __int64, unsigned __int64, unsigned __int64);

void CGDynInstanceRenderer::RenderShadowCascade(SGMeshCascadeRenderContext &context) const
{
    const unsigned int numviewports = CGRenderConfig::NumActiveViewports();
    const unsigned int activevps = CGRenderConfig::ActiveViewportMask();
    for (const SMeshSlot &slot : meshes) {
        const unsigned int visstridx = slot.visstridx;
        unsigned int vpmask = 0;
        if (cullingstrs) {
            for (unsigned int vpidx = 0; vpidx < numviewports; ++vpidx) {
                for (unsigned int cascadeidx = 0; cascadeidx < 4; ++cascadeidx) {
                    const unsigned int visidx = GetInstanceVisIndexCascade(vpidx, context.shadowmapidx, cascadeidx);
                    if ((*cullingstrs)[visidx][visstridx / 32].True_(visstridx % 32))
                        vpmask |= 1 << vpidx;
                }
            }
        } else {
            vpmask = activevps;
        }
        if (visibility)
            vpmask &= (*visibility)[visstridx].vpmask;
        vpmask &= slot.viewportmask;
        if (vpmask == 0)
            continue;
        for (const CGDrawDataSet &drawset : slot.mesh->DrawDataSets()) {
            const CGDrawData &shadowdraw = *drawset.DepthOnlyDraw();
            CGRenderPool::ERenderPool pool = (CGRenderPool::ERenderPool)drawset.CascadeRenderPool();
            if (drawset.EnableShadow() && shadowdraw.Initialized())
                context.rendercollector.AddCascadeInstancedDrawData(&shadowdraw, pool, (unsigned short)vpmask, context.shadowmapidx);
        }
    }
}
}

namespace NRadEngine {
const unsigned __int64 CGDynInstanceRenderer::kGIBufferDataDwords = 30;
}
namespace NRadEngine {
extern const unsigned __int64 kPackedInstanceDataSize, kPackedTransformDataSize;
const unsigned __int64 CGDynInstanceRenderer::kInstanceDataDwords = kPackedInstanceDataSize;
const unsigned __int64 CGDynInstanceRenderer::kTransformDataDwords = kPackedTransformDataSize;
}
