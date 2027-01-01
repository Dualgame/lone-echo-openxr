#pragma once

#include "engine/libs/containers/cfixedtable.h"
#include "engine/libs/containers/cmemblock.h"
#include "engine/libs/gs/cgdynamicindexbuffer.h"
#include "engine/libs/gs/data/cgvertexformat.h"
#include <stddef.h>
namespace NRadEngine { struct TTaskGroup; }
namespace NRadEngine { struct SParticleRenderSetupTask; }
namespace NRadEngine { class CGRenderCollector; }
namespace NRadEngine { class CGParticleSystemInstance; }
namespace NRadEngine { class C44Matrix; }
namespace NRadEngine { class C3Vector; }
namespace NRadEngine { class CGVertexFormat; }
namespace NRadEngine {
class CGParticleRenderer {
public:
    static const ::NRadEngine::CGVertexFormat::EUsage kFlipBookUsage;
    static const unsigned int kFlipBookSlot;
    ::NRadEngine::CGVertexFormat vertexformat;
    ::NRadEngine::CGDynamicIndexBuffer ib[3];
    unsigned __int64 particlesrendered;
    unsigned __int64 offset;
    ::NRadEngine::CMemBlock vbmem;
    ::NRadEngine::TTaskGroup * syncgroup;
    RAD_LONG *barrier;
    ::NRadEngine::CFixedTable<::NRadEngine::SParticleRenderSetupTask *,1024> tasks;
    CGParticleRenderer() : particlesrendered(0) , offset(0) , vbmem(0, CMemoryContext::CurrentPtr()) , syncgroup(0) , barrier(0) {
    }
    ~CGParticleRenderer()
    {
    }
    int Initialize();
    int Shutdown();
    void Begin();
    void Render(::NRadEngine::CGRenderCollector &, ::NRadEngine::CGParticleSystemInstance &, const ::NRadEngine::C44Matrix &, const ::NRadEngine::C3Vector &, unsigned __int64);
    void SyncTasks();
    const ::NRadEngine::CGVertexFormat & VertexFormat() const;
};
}
static_assert(sizeof(::NRadEngine::CGParticleRenderer) == 8768, "sizeof NRadEngine::CGParticleRenderer");
static_assert(offsetof(::NRadEngine::CGParticleRenderer, vertexformat) == 0, "offsetof NRadEngine::CGParticleRenderer::vertexformat");
static_assert(offsetof(::NRadEngine::CGParticleRenderer, ib) == 296, "offsetof NRadEngine::CGParticleRenderer::ib");
static_assert(offsetof(::NRadEngine::CGParticleRenderer, particlesrendered) == 512, "offsetof NRadEngine::CGParticleRenderer::particlesrendered");
static_assert(offsetof(::NRadEngine::CGParticleRenderer, offset) == 520, "offsetof NRadEngine::CGParticleRenderer::offset");
static_assert(offsetof(::NRadEngine::CGParticleRenderer, vbmem) == 528, "offsetof NRadEngine::CGParticleRenderer::vbmem");
static_assert(offsetof(::NRadEngine::CGParticleRenderer, syncgroup) == 552, "offsetof NRadEngine::CGParticleRenderer::syncgroup");
static_assert(offsetof(::NRadEngine::CGParticleRenderer, barrier) == 560, "offsetof NRadEngine::CGParticleRenderer::barrier");
static_assert(offsetof(::NRadEngine::CGParticleRenderer, tasks) == 568, "offsetof NRadEngine::CGParticleRenderer::tasks");
inline const ::NRadEngine::CGVertexFormat & NRadEngine::CGParticleRenderer::VertexFormat() const { return vertexformat; }

namespace NRadEngine {
}

namespace NRadEngine {
}
