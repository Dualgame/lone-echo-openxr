#ifdef LEQ_ANDROID
#include "leq_lod.h"
#include "leq_simplify.h"
#endif
#include "gs/cgstaticinstanceresource.h"
#include "essentials/cstream.h"
#include "containers/ctable.h"
#include "physics/data/cphdata.h"
#include "simd/creal4.h"
namespace NRadEngine {
}
#include "gs/cgstaticinstanceresource.h"

#include "gs/cgmeshlistresource.h"
#include "gs/cginstancedmesh.h"
#include "containers/clinearallocator.h"
#include "gs/cgreflectionprobes.h"
#include "gs/cgirradiancevolumes.h"
#include "gs/cgrenderuniformscontext.h"
#include "gs/cgengineuniforms.h"
#include "gs/cgrawinterface.h"
#include "gs/cgbuffer.h"
#include "essentials/cmemorycontext.h"
#include "error/errormacros.h"

namespace NRadEngine {
void CGStaticInstanceResource::Reset()
{
#ifdef LEQ_ANDROID
    ::NLeq::LevelsFree(&data);
#endif
    for (unsigned __int64 i = 0; i < vertexbuffers.Used(); ++i)
        vertexbuffers[i].Shutdown(Name());
    for (unsigned __int64 i = 0; i < indexbuffers.Used(); ++i)
        indexbuffers[i].Shutdown(Name());
    for (unsigned __int64 i = 0; i < morphbuffers.Used(); ++i)
        morphbuffers[i].Shutdown();
    for (unsigned __int64 i = 0; i < morphindexbuffers.Used(); ++i)
        morphindexbuffers[i].Shutdown();
    for (unsigned __int64 i = 0; i < offsetbufferviews.Used(); ++i)
        CGRawInterface::DestroyInputBuffer(offsetbufferviews[i]);
    vertexbuffers.Reset();
    indexbuffers.Reset();
    morphbuffers.Reset();
    morphindexbuffers.Reset();
    data.meshlist.Reset();
    data.instancescount.Reset();
    globaldatabuffer.Shutdown();
    offsetbuffer.Shutdown();
}
}

namespace NRadEngine {
int CGStaticInstanceResource::Load(SResourceLoadContext &context)
{
    RAD_RETURN_ON_ERROR(data.AttachToStream(context.data[0]));
    if (data.meshlist.gpudatasize == 0)
        return 0;

    char *gpumem = nullptr;
    const unsigned __int64 gpumemsize = data.meshlist.gpudatasize;
    RAD_RETURN_ON_ERROR(context.data[1].Attach(gpumem, gpumemsize));

    const unsigned __int64 numvb = data.meshlist.vertexbuffers.Used();
    vertexbuffers.Grow(nullptr, numvb);
    for (unsigned __int64 i = 0; i < numvb; ++i) {
        const CGVertexBufferData &vbdata = data.meshlist.vertexbuffers[i];
        const unsigned __int64 vbsize = vbdata.format.VertexSize(0) * vbdata.numvertices;
        char *vbmem = gpumem + vbdata.offset;
        CGRawVertexBuffer &vb = vertexbuffers[i];
        vb.Initialize(vbsize, 0, 0, Name(), vbmem, 1, CMemoryContext::Gpu());
    }

#ifdef LEQ_ANDROID
    ::NLeq::LevelsLoad(data, gpumem);
#endif
    const unsigned __int64 numib = data.meshlist.indexbuffers.Used();
    indexbuffers.Grow(nullptr, numib);
    for (unsigned __int64 i = 0; i < numib; ++i) {
        const CGIndexBufferData &ibdata = data.meshlist.indexbuffers[i];
        char *ibmem = gpumem + ibdata.offset;
        const CGRawIndexBuffer::EIndexSize ibtype = static_cast<CGRawIndexBuffer::EIndexSize>(ibdata.indexsize);
        CGRawIndexBuffer &ib = indexbuffers[i];
#ifdef LEQ_ANDROID
        unsigned int count = ibdata.numindices;
        const void *indices = ::NLeq::LevelsIndices(&data, ibdata.indexsize, i, ibmem, count);
        ib.Initialize(ibtype, count, 0, Name(), (void *)indices, 1, CMemoryContext::Gpu());
        const_cast<CGIndexBufferData &>(ibdata).numindices = count;
    }
    ::NLeq::LevelsLoaded(&data);
#else
        ib.Initialize(ibtype, ibdata.numindices, 0, Name(), ibmem, 1, CMemoryContext::Gpu());
    }
#endif

    const unsigned __int64 nummorphbuffers = data.meshlist.morphbuffers.Used();
    morphbuffers.Grow(nullptr, nummorphbuffers);
    for (unsigned __int64 i = 0; i < nummorphbuffers; ++i) {
        const CGVertexBufferData &morphdata = data.meshlist.morphbuffers[i];
        const unsigned __int64 stride = morphdata.format.VertexSize(0);
        char *buffermem = gpumem + morphdata.offset;
        CGBuffer &morphbuffer = morphbuffers[i];
        SGStructuredBufferInit bufferinit(buffermem, stride, morphdata.numvertices, 0, 0, 0, 0, 1, "Morph buffer");
        morphbuffer.Initialize(bufferinit, CMemoryContext::Gpu());
    }

    const unsigned __int64 nummorphindexbuffers = data.meshlist.morphindexbuffers.Used();
    morphindexbuffers.Grow(nullptr, nummorphindexbuffers);
    for (unsigned __int64 i = 0; i < nummorphindexbuffers; ++i) {
        const CGIndexBufferData &morphdata = data.meshlist.morphindexbuffers[i];
        const unsigned __int64 stride = morphdata.indexsize;
        char *buffermem = gpumem + morphdata.offset;
        CGBuffer &morphindexbuffer = morphindexbuffers[i];
        SGStructuredBufferInit bufferinit(buffermem, stride, morphdata.numindices, 0, 0, 0, 0, 1, "Morph buffer");
        morphindexbuffer.Initialize(bufferinit, CMemoryContext::Gpu());
    }

    const unsigned __int64 nummeshes = data.meshlist.meshes.Used();
    {
        SGStructuredBufferInit bufferinit;
        bufferinit.stride = 36;
        bufferinit.numelements = nummeshes;
        bufferinit.data = gpumem + data.instancetypedataoffset;
        bufferinit.dynamic = 0;
        bufferinit.attach = 1;
        bufferinit.name = "Static Instance Offsets Buffer";
#ifdef LEQ_ANDROID
        NLeq::KeepLastLods(data.lod.lodfadeslopeoffs.Get(), data.lod.nodelookup, data.lod.totalnumlods, data.lod.nodes.Used());
        const unsigned __int64 step = LeqViewStep(bufferinit.stride);
        CSimpleTable<SGStaticInstanceTypeData> spaced;  // the records with the space between them that the views need
        spaced.Init(nummeshes * step, 0, &CMemoryContext::System());
        spaced.SetUsed(nummeshes * step);
        for (unsigned __int64 meshidx = 0; meshidx < nummeshes; ++meshidx)
            CMemory::Copy(&spaced[meshidx * step], (const char *)bufferinit.data + meshidx * bufferinit.stride, bufferinit.stride);
        bufferinit.numelements = nummeshes * step;
        bufferinit.data = spaced.Get();
        bufferinit.attach = 0;
#else
        const unsigned __int64 step = 1;
#endif
        offsetbuffer.Initialize(bufferinit, CMemoryContext::Gpu());
        offsetbufferviews.Grow(nullptr, nummeshes);
        for (unsigned __int64 meshidx = 0; meshidx < nummeshes; ++meshidx)
            offsetbufferviews[meshidx] = offsetbuffer.CreateSubView(meshidx * step, 1);
    }

    if (data.instancedatasize > 0) {
        SGStructuredBufferInit bufferinit;
        bufferinit.stride = 4;
        bufferinit.numelements = data.instancedatasize / bufferinit.stride;
        bufferinit.data = gpumem + data.instancedataoffset;
        bufferinit.dynamic = 0;
        bufferinit.attach = 1;
        bufferinit.name = "Static Instance Data Buffer";
        globaldatabuffer.Initialize(bufferinit, CMemoryContext::Gpu());
    }
    return 0;
}
}

namespace NRadEngine {
int CGStaticInstanceResource::InitInstanceRange(CGStaticInstanceResourceInit &init, unsigned __int64 startidx, unsigned __int64 count, const CTable<C3Vector> &cavgs) const
{
    if (!HasInstances())
        return 0;

    const unsigned __int64 nummeshes = NumMeshes();
    CTableXT<CGInstancedMesh> *outinstances = init.instances;
    if (startidx == 0) {
        outinstances->SetExpansion(nummeshes);
        outinstances->Grow(nullptr, nummeshes);
    }
    RAD_ASSERT(startidx < outinstances->Used());
    for (unsigned __int64 meshidx = startidx, i = 0; meshidx < nummeshes && i < count; ++meshidx, ++i) {
        const unsigned __int64 instancecount = data.instancescount[meshidx];
        const unsigned int ditherfade = data.ditherfadeflags[meshidx / 32].True_(meshidx % 32);
        SGInstancedMeshInit meshinit;
        meshinit.totalnuminstances = data.totalinstances;
        meshinit.enableditherprepass = (unsigned char)ditherfade;
        meshinit.instancelist = this;
        meshinit.bonecache = init.bonecache;
        meshinit.enablepropedit = (unsigned char)init.enablepropediting;
        meshinit.meshidx = meshidx;
        meshinit.shadersets = init.shadersets;
        meshinit.specprobes = init.reflectionprobes->ProbeResources();
        meshinit.irrvols = init.irrvolumes;
        meshinit.scenematerials = init.scenematerials;
        meshinit.initvbdesc = 0;
        meshinit.instanced = 1;
        meshinit.dynamicinstancing = 0;
        meshinit.drawdataallocator = init.drawdataallocator;
        meshinit.globaldatabuffer = init.globaldatabuffer;
        meshinit.visbuffers = init.visbuffer;
        meshinit.lodfadeamtbuffer = init.lodfadeamtbuffer;
        meshinit.lodfadeoffsbuffer = init.lodfadeoffsbuffer;
        meshinit.offsetbuffer = &offsetbufferviews[meshidx];
        meshinit.instancecount = (unsigned int)instancecount;
        meshinit.lightmaptextures = init.lightmaptextures;
        meshinit.numlightmaptextures = init.numlightmaptextures;
        meshinit.dirlightbuffer = init.dirlightbuffer;
        meshinit.cavg = &cavgs[meshidx];
        meshinit.irrcbuffer = &CGIrradianceVolumes::GetDefaultIrradianceCB();
        meshinit.reflcbuffer = nullptr;
        meshinit.transfcbuffer = &init.uniformcontext->TransformUniforms().ConstantBuffer();
        CGInstancedMesh *instance = outinstances->GetEntry(meshidx);
        RAD_RETURN_ON_ERROR(instance->Initialize(meshinit));
    }
    return 0;
}
}
namespace NRadEngine {
void CGStaticInstanceResource::GetMeshRuntimeData(unsigned __int64 index, SGMeshRuntimeData& out) const
{
    out.meshdata = &data.meshlist.meshes[index];
    out.vbdata = &data.meshlist.vertexbuffers[out.meshdata->vbindex];
    out.ibdata = &data.meshlist.indexbuffers[out.meshdata->ibindex];
    out.renderparams = &data.meshlist.renderparams[out.meshdata->renderparamidx];
    if (out.meshdata->morphbufferidx != ~0u)
        out.morphdata = &data.meshlist.morphbuffers[out.meshdata->morphbufferidx];
    if (out.meshdata->mibidx != ~0u)
        out.mibdata = &data.meshlist.morphindexbuffers[out.meshdata->mibidx];
    out.rawvb = &vertexbuffers[out.meshdata->vbindex];
    out.rawib = &indexbuffers[out.meshdata->ibindex];
}
}

namespace NRadEngine {
unsigned int CGStaticInstanceResource::HasInstances() const { return data.instancescount.Used() != 0; }
}
