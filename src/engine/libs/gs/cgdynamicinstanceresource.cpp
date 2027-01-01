#include "error/errormacros.h"
#include "essentials/cmemorycontext.h"
#include "gs/cgbuffer.h"
#include "gs/cgdynamicinstanceresource.h"
#include "gs/cgrawindexbuffer.h"
#include "gs/cgrawvertexbuffer.h"
#include "resource/cresource.h"
#include "gs/cgmeshlistresource.h"
#ifdef LEQ_ANDROID
#include "leq_simplify.h"
#endif

namespace NRadEngine {
void CGDynamicInstanceResource::Reset()
{
#ifdef LEQ_ANDROID
    ::NLeq::LevelsFree(this);
#endif
    for (unsigned __int64 i = 0; i < vertexbuffers.Used(); ++i)
        vertexbuffers[i].Shutdown(Name());
    for (unsigned __int64 i = 0; i < indexbuffers.Used(); ++i)
        indexbuffers[i].Shutdown(Name());
    for (unsigned __int64 i = 0; i < morphbuffers.Used(); ++i)
        morphbuffers[i].Shutdown();
    for (unsigned __int64 i = 0; i < morphindexbuffers.Used(); ++i)
        morphindexbuffers[i].Shutdown();
    vertexbuffers.Reset();
    indexbuffers.Reset();
    morphbuffers.Reset();
    morphindexbuffers.Reset();
    data.meshlist.Reset();
}
}

namespace NRadEngine {
int CGDynamicInstanceResource::Load(SResourceLoadContext &context)
{
    RAD_RETURN_ON_ERROR(data.AttachToStream(context.data[0]));
    if (data.meshlist.gpudatasize == 0)
        return 0;

    CStream &gpustream = context.data[1];
    char *gpumem = nullptr;
    RAD_RETURN_ON_ERROR(gpustream.Attach(gpumem, data.meshlist.gpudatasize));

    const unsigned __int64 numvb = data.meshlist.vertexbuffers.Used();
    vertexbuffers.Grow((const CGRawVertexBuffer *)nullptr, numvb);
    for (unsigned __int64 i = 0; i < numvb; ++i) {
        const CGVertexBufferData &vbdata = data.meshlist.vertexbuffers[i];
        const unsigned __int64 vbsize = vbdata.numvertices * vbdata.format.VertexSize(0);
        char *vbmem = gpumem + vbdata.offset;
        CGRawVertexBuffer &vb = vertexbuffers[i];
        vb.Initialize(vbsize, 0, 0, Name(), vbmem, 1, CMemoryContext::Gpu());
    }

#ifdef LEQ_ANDROID
    ::NLeq::LevelsLoad(this, data.meshlist, gpumem);  // coarser index lists at the end of each buffer
#endif
    const unsigned __int64 numib = data.meshlist.indexbuffers.Used();
    indexbuffers.Grow((const CGRawIndexBuffer *)nullptr, numib);
    for (unsigned __int64 i = 0; i < numib; ++i) {
        const CGIndexBufferData &ibdata = data.meshlist.indexbuffers[i];
        char *ibmem = gpumem + ibdata.offset;
        const CGRawIndexBuffer::EIndexSize ibtype = (CGRawIndexBuffer::EIndexSize)ibdata.indexsize;
        CGRawIndexBuffer &ib = indexbuffers[i];
#ifdef LEQ_ANDROID
        unsigned int count = ibdata.numindices;
        const void *indices = ::NLeq::LevelsIndices(this, ibdata.indexsize, i, ibmem, count);
        ib.Initialize(ibtype, count, 0, Name(), const_cast<void *>(indices), 1, CMemoryContext::Gpu());
#else
        ib.Initialize(ibtype, ibdata.numindices, 0, Name(), ibmem, 1, CMemoryContext::Gpu());
#endif
    }
#ifdef LEQ_ANDROID
    ::NLeq::LevelsLoaded(this);
#endif

    const unsigned __int64 nummorphbuffers = data.meshlist.morphbuffers.Used();
    morphbuffers.Grow((const CGBuffer *)nullptr, nummorphbuffers);
    for (unsigned __int64 i = 0; i < nummorphbuffers; ++i) {
        const CGVertexBufferData &morphdata = data.meshlist.morphbuffers[i];
        const unsigned __int64 stride = morphdata.format.VertexSize(0);
        char *buffermem = gpumem + morphdata.offset;
        CGBuffer &morphbuffer = morphbuffers[i];
        SGStructuredBufferInit bufferinit(buffermem, stride, morphdata.numvertices, 0, 0, 0, 0, 1, "Morph buffer");
        morphbuffer.Initialize(bufferinit, CMemoryContext::Gpu());
    }

    const unsigned __int64 nummorphindexbuffers = data.meshlist.morphindexbuffers.Used();
    morphindexbuffers.Grow((const CGBuffer *)nullptr, nummorphindexbuffers);
    for (unsigned __int64 i = 0; i < nummorphindexbuffers; ++i) {
        const CGIndexBufferData &morphindexdata = data.meshlist.morphindexbuffers[i];
        const unsigned __int64 stride = morphindexdata.indexsize;
        char *buffermem = gpumem + morphindexdata.offset;
        CGBuffer &morphindexbuffer = morphindexbuffers[i];
        SGStructuredBufferInit bufferinit(buffermem, stride, morphindexdata.numindices, 0, 0, 0, 0, 1, "Morph index buffer");
        morphindexbuffer.Initialize(bufferinit, CMemoryContext::Gpu());
    }
    return 0;
}
}

namespace NRadEngine {
void CGDynamicInstanceResource::GetMeshRuntimeData(unsigned __int64 idx, SGMeshRuntimeData& outdata) const {
    outdata.meshdata=&data.meshlist.meshes[idx];
    outdata.vbdata=&data.meshlist.vertexbuffers[outdata.meshdata->vbindex];
    outdata.ibdata=&data.meshlist.indexbuffers[outdata.meshdata->ibindex];
    outdata.renderparams=&data.meshlist.renderparams[outdata.meshdata->renderparamidx];
    if(outdata.meshdata->morphbufferidx!=~0u) outdata.morphdata=&data.meshlist.morphbuffers[outdata.meshdata->morphbufferidx];
    if(outdata.meshdata->mibidx!=~0u) outdata.mibdata=&data.meshlist.morphindexbuffers[outdata.meshdata->mibidx];
    outdata.rawvb=&vertexbuffers[outdata.meshdata->vbindex];
    outdata.rawib=&indexbuffers[outdata.meshdata->ibindex];
}
}
