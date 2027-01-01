#pragma once
// Coarser meshes sooner, but nothing disappears sooner. The engine has one scale for all LOD distances (CGRenderConfig::GlobalLODDistanceScale): it moves the change
// to the next coarser mesh and also the distance where the coarsest one fades out for good. LodNear() is an extra factor on that scale for the Quest;
// KeepLastLods() takes it out again for the fade-out of the coarsest meshes, once, when a level is loaded.
#include <stdlib.h>
#include <sys/system_properties.h>
#include <vector>

namespace NLeq {
void Log(const char *format, ...);

inline float LodNear() {  // property debug.leq.lodnear, percent; 30: station room 24.7 -> 30.7 FPS, nothing missing in the picture
    static const float value = [] {
        char prop[PROP_VALUE_MAX] = "";
        const int percent = __system_property_get("debug.leq.lodnear", prop) > 0 ? atoi(prop) : 30;
        return (percent < 5 || percent > 100 ? 30 : percent) * 0.01f;
    }();
    return value;
}

// Four floats a row, four rows (slope and offset of the fade-in, slope and offset of the fade-out) for four LODs; `nodes`: the point each LOD measures its distance from.
// A fade-out belongs to a coarsest mesh if no other LOD of the same point fades in there.
template <typename TReal4, typename TNodes> void KeepLastLods(TReal4 *rows, const TNodes &nodes, size_t count, size_t numnodes) {
    const float extra = LodNear();
    if (extra >= 1.0f || !count)
        return;
    float *f = reinterpret_cast<float *>(rows);
    std::vector<int> first(numnodes, -1), next(count, -1);
    for (size_t i = 0; i < count; ++i)
        if (nodes[i] < numnodes)
            next[i] = first[nodes[i]], first[nodes[i]] = (int)i;
    auto at = [&](size_t i, int row) -> float & { return f[(i / 4 * 4 + row) * 4 + i % 4]; };
    size_t last = 0, never = 0;
    std::vector<char> keep(count, 0);
    for (size_t i = 0; i < count; ++i) {
        const float slope = at(i, 2), offset = at(i, 3);
        if (slope >= 0.0f) {
            ++never;
            continue;
        }
        const float from = (1.0f - offset) / slope, to = -offset / slope;
        bool coarser = false;
        for (int j = nodes[i] < numnodes ? first[nodes[i]] : -1; j >= 0 && !coarser; j = next[j]) {
            const float in = at(j, 0), inoffset = at(j, 1);
            if ((size_t)j == i || in <= 0.0f)
                continue;
            const float start = -inoffset / in, full = (1.0f - inoffset) / in;
            coarser = start > 0.0f && start <= to * 1.01f && full >= from * 0.99f;
        }
        keep[i] = !coarser;
    }
    for (size_t i = 0; i < count; ++i)
        if (keep[i])
            at(i, 2) *= extra, ++last;
    Log("LOD: %zu entries, %zu fade out for good and keep their distance, %zu never fade out\n", count, last, never);
}
}  // namespace NLeq
