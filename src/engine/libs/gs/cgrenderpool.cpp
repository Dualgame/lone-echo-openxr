#include "gs/cgrenderpool.h"
#include "containers/radixsort.h"
#ifdef LEQ_ANDROID
#include "gs/cgdrawdata.h"
#include <algorithm>
#include <vector>
#endif

namespace NRadEngine {
void CGRenderPool::SortDescendingUint32()
{
    const unsigned __int64 primcount = primkeys.Used();
    if (primcount < 2)
        return;
    CTable<unsigned int> &unsorted = *renderorder;
    CTable<unsigned int> &sorted = &indices1 == renderorder ? indices2 : indices1;
    unsigned int *data = &primkeys[0].u;
    for (unsigned __int64 i = 0; i < primcount; ++i)
        data[i] = ~data[i];
    RadixSortIndices(data, &unsorted[0], &sorted[0], primcount, 0);
    renderorder = &sorted;
}
}

#ifdef LEQ_ANDROID
// The game sorts transparent draws only; opaque ones come in the order of the scene, and two of three changed the shader and the material.
// After the prepass their order does not matter for the picture. The same shaders go together, in them the same material; else the old order stays.
namespace {
struct SEntry {
    const void *ps, *vs, *material;
    unsigned int idx;
    friend void swap(SEntry &a, SEntry &b) { const SEntry t = a; a = b, b = t; }  // the engine has a global swap of its own
};
}  // namespace
void NRadEngine::CGRenderPool::SortByState() {
    static thread_local std::vector<SEntry> entries;
    const unsigned __int64 count = pooldata.Used();
    if (count < 3)
        return;
    entries.clear();
    for (unsigned __int64 i = 0; i < count; ++i) {
        const CGDrawData &d = *pooldata[i];
        entries.push_back({d.pstate.PixelShader().data, d.vstate.VertexShader().data, d.shaderset, (unsigned int)i});
    }
    std::sort(entries.begin(), entries.end(), [](const SEntry &a, const SEntry &b) {
        return a.ps != b.ps ? a.ps < b.ps : a.vs != b.vs ? a.vs < b.vs : a.material != b.material ? a.material < b.material : a.idx < b.idx;
    });
    CTable<unsigned int> &order = *renderorder;
    for (unsigned __int64 i = 0; i < count; ++i)
        order[i] = entries[i].idx;
}
#endif

namespace NRadEngine {
static const char *kRenderPoolNames[CGRenderPool::kNumRenderPools] = {
    "Prepass Opaques", "Prepass Alpha Tested", "Skydome Prepass", "Prepass Solid Transparents", "Prepass Outlines Depth-Fail 0", "Prepass Outlines Depth-Fail 1",
    "Prepass Outlines Depth-Fail 2", "Prepass Outlines Depth-Fail 3", "Skirts", "Alternate FX Geo", "Forward Opaques", "Opaque Alpha-Tested", "Transparents",
    "Forward Opaques Timed", "Opaque Alpha-Tested Timed", "Transparents Timed", "LowResTransparents", "Dynamic Transparents (No ZTest)", "Refraction", "Skydome",
    "Velocity", "Transparents (Post AA)", "Particles", "Low-res Particles", "Light Shafts (Back Face)", "Light Shafts (Front Face)", "Air light (Back Face)",
    "Air light (Front Face)", "Directional Air Light", "Debug Opaques", "Debug Transparents", "Prepass Dynamic Opaques", "Dynamic Forward Opaques",
    "Dynamic Transparents", "Cascaded Shadow Map Geometry", "Cascaded Shadow Map Instanced", "Cascaded Shadow Map Dynamics", "Cascaded Shadow Map Geo 2",
    "Cascaded Shadow Map Instanced Geo 2", "Outlines", "Outlines Depth-Fail 0", "Outlines Depth-Fail 1", "Outlines Depth-Fail 2", "Outlines Depth-Fail 3",
    "Outlines (Legacy)", "Shadow Map Geometry", "Shadow Map Instanced", "Shadow Map Dynamics", "Debug 2D", "Opaques 2D", "Transparents 2D", "Text", "UI2" };
const char *CGRenderPool::RenderPoolName(ERenderPool pool) { return kRenderPoolNames[pool]; }
}
