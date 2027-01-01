#include "gs/cgmeshlistresource.h"
#include "engine/libs/numerics/srbftypes.h"
#include "essentials/cmemorycontext.h"
#include "presence/cpresence.h"
#include "resource/cresource.h"
#include "gs/cgrawvertexbuffer.h"
#include "gs/cgrawindexbuffer.h"
#include "gs/cgbuffer.h"
#ifdef LEQ_ANDROID
#include "leq_pieces.h"
#endif
#ifdef LEQ_ANDROID
#include "leq_simplify.h"
#endif

namespace NRadEngine {
CGMeshListResource::CGMeshListResource(const CPresenceInit &init)
    : CResource(init)
    , data()
    , vertexbuffers(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
    , indexbuffers(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
    , morphbuffers(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
    , morphindexbuffers(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
    , vbmem(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
    , ibmem(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
    , cbuffers(CMemParmsT<unsigned __int64>(0, 0x20, CMemoryContext::CurrentPtr()))
{}
}

namespace NRadEngine {
CGMeshListResource::~CGMeshListResource() {
    Reset();
}
}

namespace NRadEngine {
void CGMeshListResource::Reset()
{
#if defined(LEQ_ANDROID)
    ::NLeq::PiecesFree(this);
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
    for (unsigned __int64 i = 0; i < cbuffers.Used(); ++i)
        cbuffers[i].Shutdown();

    vertexbuffers.Reset();
    indexbuffers.Reset();
    morphbuffers.Reset();
    morphindexbuffers.Reset();
    cbuffers.Reset();
    data.Reset();
}
}

#include "error/errormacros.h"
namespace NRadEngine {
int CGMeshListResource::Load(SResourceLoadContext &context)
{
    RAD_RETURN_ON_ERROR(data.AttachToStream(context.data[0]));
    if (data.gpudatasize == 0)
        return 0;

    char *gpumem = nullptr;
    RAD_RETURN_ON_ERROR(context.data[1].Attach(gpumem, data.gpudatasize));

    const unsigned __int64 numvb = data.vertexbuffers.Used();
    vertexbuffers.Grow(nullptr, numvb);
    void *novb = nullptr;
    vbmem.Grow(novb, numvb);
    for (unsigned __int64 i = 0; i < numvb; ++i) {
        const CGVertexBufferData &vbdata = data.vertexbuffers[i];
        const unsigned __int64 vbsize = vbdata.format.VertexSize(0) * vbdata.numvertices;
        vbmem[i] = gpumem + vbdata.offset;
        CGRawVertexBuffer &vb = vertexbuffers[i];
        vb.Initialize(vbsize, 0, 0, Name(), vbmem[i], 1, CMemoryContext::Gpu());
#if defined(LEQ_ANDROID)
        ::NLeq::PiecesLoad(this, i, vbdata.format, vbmem[i], vbdata.numvertices);
#endif
    }

#if defined(LEQ_ANDROID)
    ::NLeq::LevelsLoad(this, data, gpumem);
#endif
    const unsigned __int64 numib = data.indexbuffers.Used();
    indexbuffers.Grow(nullptr, numib);
    void *noib = nullptr;
    ibmem.Grow(noib, numib);
    for (unsigned __int64 i = 0; i < numib; ++i) {
        const CGIndexBufferData &ibdata = data.indexbuffers[i];
        ibmem[i] = gpumem + ibdata.offset;
        const CGRawIndexBuffer::EIndexSize ibtype = static_cast<CGRawIndexBuffer::EIndexSize>(ibdata.indexsize);
        CGRawIndexBuffer &ib = indexbuffers[i];
#if defined(LEQ_ANDROID)
        unsigned int count = ibdata.numindices;
        const void *indices = ::NLeq::LevelsIndices(this, ibdata.indexsize, i, ibmem[i], count);
        ib.Initialize(ibtype, count, 0, Name(), (void *)indices, 1, CMemoryContext::Gpu());
    }
    ::NLeq::LevelsLoaded(this);
#else
        ib.Initialize(ibtype, ibdata.numindices, 0, Name(), ibmem[i], 1, CMemoryContext::Gpu());
    }
#endif

    const unsigned __int64 nummorphbuffers = data.morphbuffers.Used();
    morphbuffers.Grow(nullptr, nummorphbuffers);
    for (unsigned __int64 i = 0; i < nummorphbuffers; ++i) {
        const CGVertexBufferData &morphdata = data.morphbuffers[i];
        const unsigned __int64 stride = morphdata.format.VertexSize(0);
        char *buffermem = gpumem + morphdata.offset;
        CGBuffer &morphbuffer = morphbuffers[i];
        SGStructuredBufferInit bufferinit(buffermem, stride, morphdata.numvertices, 0, 0, 0, 0, 1, "Morph buffer");
        morphbuffer.Initialize(bufferinit, CMemoryContext::Gpu());
    }

    const unsigned __int64 nummorphindexbuffers = data.morphindexbuffers.Used();
    morphindexbuffers.Grow(nullptr, nummorphindexbuffers);
    for (unsigned __int64 i = 0; i < nummorphindexbuffers; ++i) {
        const CGIndexBufferData &morphdata = data.morphindexbuffers[i];
        const unsigned __int64 stride = morphdata.indexsize;
        char *buffermem = gpumem + morphdata.offset;
        CGBuffer &morphindexbuffer = morphindexbuffers[i];
        SGStructuredBufferInit bufferinit(buffermem, stride, morphdata.numindices, 0, 0, 0, 0, 1, "Morph index buffer");
        morphindexbuffer.Initialize(bufferinit, CMemoryContext::Gpu());
    }

    const unsigned __int64 numcbuffers = data.numcbuffers;
    cbuffers.Grow(nullptr, numcbuffers);
    char *cbuffermem = gpumem + data.cbufferoffset;
    for (unsigned __int64 i = 0; i < numcbuffers; ++i) {
        SGConstantBufferInit cbinit;
        cbinit.size = 16;
        cbinit.dynamic = 0;
        cbinit.slot = 6;
        cbinit.data = cbuffermem + i * 16;
        cbinit.attach = 1;
        cbuffers[i].Initialize(cbinit, CMemoryContext::Gpu());
    }
    return 0;
}
}

namespace NRadEngine {
void CGMeshListResource::GetMeshRuntimeData(unsigned __int64 idx, SGMeshRuntimeData& outdata) const {
    outdata.meshdata=&data.meshes[idx];
    outdata.vbdata=&data.vertexbuffers[outdata.meshdata->vbindex];
    outdata.ibdata=&data.indexbuffers[outdata.meshdata->ibindex];
    outdata.renderparams=&data.renderparams[outdata.meshdata->renderparamidx];
    if(outdata.meshdata->morphbufferidx!=~0u) outdata.morphdata=&data.morphbuffers[outdata.meshdata->morphbufferidx];
    if(outdata.meshdata->mibidx!=~0u) outdata.mibdata=&data.morphindexbuffers[outdata.meshdata->mibidx];
    outdata.rawvb=&vertexbuffers[outdata.meshdata->vbindex];
    outdata.rawib=&indexbuffers[outdata.meshdata->ibindex];
    outdata.cbuffer=data.cbufferidx.Used() ? &cbuffers[data.cbufferidx[idx]] : nullptr;
}
}
