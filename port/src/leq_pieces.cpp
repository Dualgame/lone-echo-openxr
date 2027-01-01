#include "leq_pieces.h"
#include "leq_port.h"
#include "engine/libs/gs/data/cgvertexformat.h"
#include <math.h>
#include <string.h>
#include <atomic>
#include <map>
#include <memory>
#include <mutex>
#include <shared_mutex>
#include <vector>

namespace NLeq {
void Log(const char *format, ...);
struct SBoneSphere {
    uint32_t bone;
    float c[3], half[3], r;      // the box of the vertices in the rest position, and the sphere around it
};
struct SPieces {
    std::vector<std::vector<SBoneSphere>> buffers;  // empty: unknown, always drawn
};
bool gPieces = true;

namespace {
constexpr float kMargin = 0.05f;  // metres; vertex shaders that move vertices a little, and rounding
constexpr size_t kViews = 16;
std::shared_timed_mutex gLock;
std::map<const void *, std::unique_ptr<SPieces>> gLists;
struct SView {
    float plane[4][4];
    bool set;
} gViews[kViews];
std::mutex gViewLock;
std::atomic<uint64_t> gTested, gDropped;

typedef ::NRadEngine::CGVertexFormat Format;

float Half(uint16_t h) {
    const int e = h >> 10 & 31, m = h & 1023;
    const float v = e == 0 ? ldexpf((float)m, -24) : e == 31 ? INFINITY : ldexpf((float)(m + 1024), e - 25);
    return h & 0x8000 ? -v : v;
}
template <class T> T At(const char *p, size_t i) {
    T v;
    memcpy(&v, p + i * sizeof(T), sizeof(T));
    return v;
}
bool Number(const char *p, unsigned type, size_t i, float &v) {
    switch (type) {
    case Format::eU8: v = At<uint8_t>(p, i); return true;
    case Format::eU8n: v = At<uint8_t>(p, i) / 255.0f; return true;
    case Format::eU16: v = At<uint16_t>(p, i); return true;
    case Format::eU16n: v = At<uint16_t>(p, i) / 65535.0f; return true;
    case Format::eF16: v = Half(At<uint16_t>(p, i)); return true;
    case Format::eF32: v = At<float>(p, i); return true;
    default: return false;
    }
}

bool Spheres(const Format &format, const char *data, size_t count, std::vector<SBoneSphere> &out) {
    const Format::SVertexElement *pos = nullptr, *index[4] = {}, *weight[4] = {};
    for (size_t i = 0; i < format.used; ++i) {
        const Format::SVertexElement &e = format.data[i];
        const bool skin = e.usage == Format::eSkinIndices || e.usage == Format::eSkinWeights;
        if ((skin || e.usage == Format::ePosition) && (e.stream || (skin && e.slot >= 4)))
            return false;
        if (e.usage == Format::ePosition && !pos)
            pos = &e;
        else if (skin)
            (e.usage == Format::eSkinIndices ? index : weight)[e.slot] = &e;
    }
    if (!pos || pos->count < 3 || (pos->type != Format::eF32 && pos->type != Format::eF16) || !index[0])
        return false;
    struct SBox {
        float lo[3], hi[3];
    };
    std::map<uint32_t, SBox> boxes;
    const size_t stride = format.VertexSize(0);
    for (size_t v = 0; v < count; ++v) {
        const char *vertex = data + v * stride;
        float p[3];
        for (int k = 0; k < 3; ++k)
            if (!Number(vertex + pos->offset, pos->type, k, p[k]) || !isfinite(p[k]))
                return false;
        for (int s = 0; s < 4; ++s) {
            if (!index[s])
                continue;
            for (size_t k = 0; k < index[s]->count; ++k) {
                float bone = 0, w = 1;  // without a weight of its own the index counts
                if (!Number(vertex + index[s]->offset, index[s]->type, k, bone))
                    return false;
                if (weight[s] && k < weight[s]->count && !Number(vertex + weight[s]->offset, weight[s]->type, k, w))
                    return false;
                if (w == 0)
                    continue;
                const auto it = boxes.insert(std::make_pair((uint32_t)bone, SBox{{p[0], p[1], p[2]}, {p[0], p[1], p[2]}})).first;
                for (int a = 0; a < 3; ++a)
                    it->second.lo[a] = fminf(it->second.lo[a], p[a]), it->second.hi[a] = fmaxf(it->second.hi[a], p[a]);
            }
        }
    }
    for (const auto &b : boxes) {
        SBoneSphere s = {b.first, {}, {}, 0};
        for (int a = 0; a < 3; ++a) {
            const float half = (b.second.hi[a] - b.second.lo[a]) * 0.5f;
            s.c[a] = b.second.lo[a] + half, s.half[a] = half;
            s.r += half * half;
        }
        s.r = sqrtf(s.r);
        out.push_back(s);
    }
    return true;
}

// Bit k: outside side k of the view.
unsigned Outside(const SView &view, const float *c, float r) {
    unsigned out = 0;
    for (int k = 0; k < 4; ++k) {
        const float *p = view.plane[k];
        if (p[0] * c[0] + p[1] * c[1] + p[2] * c[2] + p[3] < -r)
            out |= 1u << k;
    }
    return out;
}
// The same for a box that the columns of m (3 rows of 4) move into the world.
unsigned Outside(const SView &view, const float *m, const float *c, const float *half) {
    unsigned out = 0;
    for (int k = 0; k < 4; ++k) {
        const float *p = view.plane[k];
        float d = p[3] + p[0] * m[3] + p[1] * m[7] + p[2] * m[11], r = kMargin;
        for (int a = 0; a < 3; ++a) {
            const float n = p[0] * m[a] + p[1] * m[4 + a] + p[2] * m[8 + a];
            d += n * c[a], r += fabsf(n) * half[a];
        }
        if (d < -r)
            out |= 1u << k;
    }
    return out;
}
// Not less than the largest stretch of a 3 x 3 matrix, given by its rows, and equal to it if the matrix turns and scales evenly.
float Stretch(float a, float b, float c, float d, float e, float f, float g, float h, float i) {
    const float xy = fabsf(a * d + b * e + c * f), xz = fabsf(a * g + b * h + c * i), yz = fabsf(d * g + e * h + f * i);
    return sqrtf(fmaxf(a * a + b * b + c * c + xy + xz, fmaxf(d * d + e * e + f * f + xy + yz, g * g + h * h + i * i + xz + yz)));
}
}  // namespace

void PiecesLoad(const void *list, size_t buffer, const Format &format, const void *vertices, size_t count) {
    bool skinned = false;
    for (size_t i = 0; i < format.used; ++i)
        skinned |= format.data[i].usage == Format::eSkinWeights;
    if (!skinned || !vertices)
        return;
    std::vector<SBoneSphere> spheres;
    if (!Spheres(format, static_cast<const char *>(vertices), count, spheres)) {
        spheres.clear();
        Log("pieces: vertex buffer %zu of a mesh list has an unknown layout, always drawn", buffer);
    }
    std::unique_lock<std::shared_timed_mutex> l(gLock);
    std::unique_ptr<SPieces> &p = gLists[list];
    if (!p)
        p.reset(new SPieces);
    if (p->buffers.size() <= buffer)
        p->buffers.resize(buffer + 1);
    p->buffers[buffer] = std::move(spheres);
}

void PiecesFree(const void *list) {
    std::unique_lock<std::shared_timed_mutex> l(gLock);
    gLists.erase(list);
}

const SPieces *PiecesOf(const void *list) {
    std::shared_lock<std::shared_timed_mutex> l(gLock);
    const auto it = gLists.find(list);
    return it == gLists.end() ? nullptr : it->second.get();
}

void PiecesView(size_t viewport, const float *m) {
    if (viewport >= kViews)
        return;
    SView v = {};
    v.set = true;
    for (int k = 0; k < 4; ++k) {
        const float sign = k & 1 ? -1.0f : 1.0f;  // w + x, w - x, w + y, w - y
        for (int row = 0; row < 4; ++row)
            v.plane[k][row] = m[row * 4 + 3] + sign * m[row * 4 + k / 2];
        const float length = sqrtf(v.plane[k][0] * v.plane[k][0] + v.plane[k][1] * v.plane[k][1] + v.plane[k][2] * v.plane[k][2]);
        if (!(length > 0))
            v.set = false;
        for (float &x : v.plane[k])
            x /= length;
    }
    std::lock_guard<std::mutex> l(gViewLock);
    gViews[viewport] = v;
}

uint16_t PieceViews(const SPieceActor &a, size_t buffer, const float *sphere, uint16_t mask) {
    const std::vector<SBoneSphere> *spheres = nullptr;
    if (a.bones) {
        if (!a.pieces || buffer >= a.pieces->buffers.size() || a.pieces->buffers[buffer].empty())
            return mask;
        spheres = &a.pieces->buffers[buffer];
    }
    const float *w = a.world;
    const float grow = Stretch(w[0], w[1], w[2], w[4], w[5], w[6], w[8], w[9], w[10]);
    uint16_t result = 0;
    for (size_t vp = 0; vp < kViews; ++vp) {
        if (!(mask >> vp & 1))
            continue;
        SView view;
        {
            std::lock_guard<std::mutex> l(gViewLock);
            view = gViews[vp];
        }
        unsigned out = view.set ? 15 : 0;
        for (size_t i = 0, n = spheres ? spheres->size() : 1; i < n && out; ++i) {
            if (spheres) {
                const SBoneSphere &s = (*spheres)[i];
                if (s.bone >= a.numbones) {
                    out = 0;
                    break;
                }
                const float *b = a.bones + s.bone * 12;
                float m[12];                             // the bone, then the actor
                for (int k = 0; k < 3; ++k) {
                    for (int j = 0; j < 4; ++j)
                        m[k * 4 + j] = b[j] * w[k] + b[4 + j] * w[4 + k] + b[8 + j] * w[8 + k];
                    m[k * 4 + 3] += w[12 + k];
                }
                out &= Outside(view, m, s.c, s.half);
                continue;
            }
            float p[3];
            for (int k = 0; k < 3; ++k)
                p[k] = sphere[0] * w[k] + sphere[1] * w[4 + k] + sphere[2] * w[8 + k] + w[12 + k];
            out &= Outside(view, p, sphere[3] * grow + kMargin);
        }
        if (!out)
            result |= (uint16_t)(1u << vp);
    }
    gTested.fetch_add(1, std::memory_order_relaxed);
    if (!result)
        gDropped.fetch_add(1, std::memory_order_relaxed);
    return result;
}

float PieceDistance(const SPieceActor &a, size_t buffer, const float *sphere, const float *point) {
    const std::vector<SBoneSphere> *spheres = nullptr;
    if (a.bones) {
        if (!a.pieces || buffer >= a.pieces->buffers.size() || a.pieces->buffers[buffer].empty())
            return 0;
        spheres = &a.pieces->buffers[buffer];
    }
    const float *w = a.world;
    const float grow = Stretch(w[0], w[1], w[2], w[4], w[5], w[6], w[8], w[9], w[10]);
    float nearest = INFINITY;
    for (size_t i = 0, n = spheres ? spheres->size() : 1; i < n; ++i) {
        float c[3] = {sphere[0], sphere[1], sphere[2]}, r = sphere[3] * grow;
        if (spheres) {
            const SBoneSphere &s = (*spheres)[i];
            if (s.bone >= a.numbones)
                return 0;
            const float *b = a.bones + s.bone * 12;
            for (int k = 0; k < 3; ++k)
                c[k] = b[k * 4] * s.c[0] + b[k * 4 + 1] * s.c[1] + b[k * 4 + 2] * s.c[2] + b[k * 4 + 3];
            r = s.r * Stretch(b[0], b[1], b[2], b[4], b[5], b[6], b[8], b[9], b[10]) * grow;
        }
        float d2 = 0;
        for (int k = 0; k < 3; ++k) {
            const float d = c[0] * w[k] + c[1] * w[4 + k] + c[2] * w[8 + k] + w[12 + k] - point[k];
            d2 += d * d;
        }
        nearest = fminf(nearest, sqrtf(d2) - r);
    }
    return nearest > 0 ? nearest : 0;
}

void PiecesCount(uint64_t &tested, uint64_t &dropped) {
    tested = gTested.exchange(0);
    dropped = gDropped.exchange(0);
}
}  // namespace NLeq
