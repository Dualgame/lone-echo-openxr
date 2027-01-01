#include "leq_simplify.h"
#include "leq_port.h"
#include "engine/libs/gs/cgstaticinstanceresource.h"
#include "engine/libs/gs/cginstancedmesh.h"
#include "engine/libs/gs/data/cgmeshlistdata.h"
#include "engine/libs/gs/data/cgvertexformat.h"
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/system_properties.h>
#include <unistd.h>
#include <time.h>
#include <algorithm>
#include <atomic>
#include <array>
#include <unordered_map>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>
#include "meshoptimizer/meshoptimizer.h"

namespace NLeq {
void Log(const char *format, ...);
namespace {
typedef ::NRadEngine::CGVertexFormat Format;
constexpr float kPixels = 484.0f / 2016;  // pixels of a length of one at a distance of one, for each pixel in the width of the drawn picture of both eyes
constexpr float kNearest = 0.5f;     // metres: nothing counts as nearer than this
constexpr float kOutside = 0.15f;    // metres to the box of a closed part from which its inner side is left out
constexpr float kEyes = 0.05f;       // metres: the distance is measured from the middle between the eyes
constexpr float kErrors[] = {0.001f, 0.002f, 0.004f, 0.008f, 0.016f, 0.032f};  // metres
constexpr int kLevels = sizeof(kErrors) / sizeof(kErrors[0]);
constexpr float kCrowdError = 4.0f;  // times the allowed error, for a section whose triangles are too small to be seen one by one
constexpr float kCrowdPixels = 0.00295f;  // times the square of the width: only sections that cover less than this, 1 % of the picture of an eye: a face close by has small triangles too, but there four pixels would be seen
constexpr float kColor = 0.1f;       // change of the vertex colour that counts as much as the allowed distance; for the normal see "debug.leq.simplify.normal"
constexpr float kSlide = 2.0f;       // the texture may slide by this many times the allowed distance

constexpr float kBones = 0.25f;      // part of a shift between bones that counts as a shift of the surface

struct SLevel {
    float error;
    unsigned start, count;
    unsigned outstart, outcount;     // without the inner side of closed two-sided parts; the same as above if there is none
};
struct SSection {
    float lo[3], hi[3];
    std::vector<SLevel> levels;      // [0]: as stored
};
struct SInstance {
    float p[3], q[4], scale[3], least, most;  // least 0: not understood, always all triangles
    bool mirrored;
};
int Setting(const char *name, int otherwise) {
    char prop[PROP_VALUE_MAX] = "";
    return __system_property_get(name, prop) > 0 ? atoi(prop) : otherwise;
}
float Half(uint16_t h) {
    const int e = h >> 10 & 31, m = h & 1023;
    const float v = e == 0 ? ldexpf((float)m, -24) : e == 31 ? INFINITY : ldexpf((float)(m + 1024), e - 25);
    return h & 0x8000 ? -v : v;
}
bool Read(const char *p, unsigned type, unsigned count, float *out) {
    for (unsigned i = 0; i < count; ++i) {
        uint16_t u;
        switch (type) {
        case Format::eF32: memcpy(out + i, p + i * 4, 4); break;
        case Format::eF16: memcpy(&u, p + i * 2, 2), out[i] = Half(u); break;
        case Format::eU16n: memcpy(&u, p + i * 2, 2), out[i] = u / 65535.0f; break;
        case Format::eU8n: out[i] = (uint8_t)p[i] / 255.0f; break;
        case Format::eS16n: memcpy(&u, p + i * 2, 2), out[i] = (int16_t)u / 32767.0f; break;
        default: return false;
        }
        if (!isfinite(out[i]))
            return false;
    }
    return true;
}
struct SVertices {
    std::vector<float> pos, attr;    // 3 and `attrs` floats a vertex; attributes: normal, the texture coordinates, colour, and with bones the mean place of the bones that move it
    size_t attrs, sets;
    bool skinned, normals;           // normals: those of the file; the game shades with them, and at bevels they differ from those of the triangles
};
bool Bones(const Format &format, const char *data, const std::vector<unsigned> &used, SVertices &m) {
    const Format::SVertexElement *index[4] = {}, *weight[4] = {};
    for (size_t i = 0; i < format.used; ++i) {
        const Format::SVertexElement &e = format.data[i];
        if (e.usage != Format::eSkinIndices && e.usage != Format::eSkinWeights)
            continue;
        if (e.stream || e.slot >= 4)
            return false;
        (e.usage == Format::eSkinIndices ? index : weight)[e.slot] = &e;
    }
    const size_t stride = format.VertexSize(0);
    struct SBone {
        double sum[3], weight;
    };
    std::map<unsigned, SBone> bones;
    for (int round = 0; round < 2; ++round)
        for (size_t v = 0; v < used.size(); ++v) {
            const char *vertex = data + used[v] * stride;
            double mean[3] = {}, total = 0;
            for (int s = 0; s < 4; ++s)
                for (unsigned k = 0; index[s] && k < index[s]->count; ++k) {
                    unsigned bone;
                    float w = 1;
                    if (index[s]->type == Format::eU8)
                        bone = (uint8_t)vertex[index[s]->offset + k];
                    else if (index[s]->type == Format::eU16)
                        bone = *(const uint16_t *)(vertex + index[s]->offset + k * 2);
                    else
                        return false;
                    if (weight[s] && k < weight[s]->count) {
                        if (weight[s]->type == Format::eU8n)
                            w = (uint8_t)vertex[weight[s]->offset + k] / 255.0f;
                        else if (!Read(vertex + weight[s]->offset + k * (weight[s]->type == Format::eF32 ? 4 : 2), weight[s]->type, 1, &w))
                            return false;
                    }
                    if (w <= 0)
                        continue;
                    SBone &b = bones[bone];
                    for (int d = 0; d < 3; ++d)
                        if (round)
                            mean[d] += w * b.sum[d] / b.weight;
                        else
                            b.sum[d] += w * m.pos[v * 3 + d];
                    b.weight += round ? 0 : w, total += w;
                }
            for (int d = 0; round && d < 3; ++d)
                m.attr[v * m.attrs + m.attrs - 3 + d] = total > 0 ? (float)(mean[d] / total) : 0.0f;
        }
    return true;
}
bool Decode(const ::NRadEngine::CGVertexBufferData &vb, const char *data, const std::vector<unsigned> &used, SVertices &out) {
    const Format::SVertexElement *pos = nullptr, *normal = nullptr, *color = nullptr, *uv[4] = {};
    out.sets = 0, out.skinned = out.normals = false;
    for (size_t i = 0; i < vb.format.used; ++i) {
        const Format::SVertexElement &e = vb.format.data[i];
        if (e.stream)
            continue;
        if (e.usage == Format::ePosition && !pos)
            pos = &e;
        else if (e.usage == Format::eNormal && e.count >= 3 && !normal)
            normal = &e;
        else if (e.usage == Format::eColor && e.count >= 3 && !color)
            color = &e;
        else if (e.usage == Format::eTexCoord && e.count >= 2 && out.sets < 4)
            uv[out.sets++] = &e;
        out.skinned |= e.usage == Format::eSkinIndices;
    }
    if (!pos || pos->count < 3)
        return false;
    const size_t stride = vb.format.VertexSize(0);
    out.normals = normal && (normal->type == Format::eF32 || normal->type == Format::eF16 || normal->type == Format::eS16n);
    out.attrs = 3 + 2 * out.sets + 4 + (out.skinned ? 3 : 0);
    out.pos.resize(used.size() * 3), out.attr.assign(used.size() * out.attrs, 0.0f);
    for (size_t v = 0; v < used.size(); ++v) {
        const char *vertex = data + used[v] * stride;
        if (!Read(vertex + pos->offset, pos->type, 3, &out.pos[v * 3]))
            return false;
        float *n = &out.attr[v * out.attrs];
        if (normal && Read(vertex + normal->offset, normal->type, 3, n)) {
            const float l = sqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
            for (int d = 0; d < 3; ++d)
                n[d] = l > 0 ? n[d] / l : 0;
        }
        if (color)
            Read(vertex + color->offset, color->type, color->count < 4 ? color->count : 4, n + 3 + 2 * out.sets);
        for (size_t s = 0; s < out.sets; ++s)
            if (!Read(vertex + uv[s]->offset, uv[s]->type, 2, &out.attr[v * out.attrs + 3 + 2 * s]))
                return false;
    }
    return !out.skinned || Bones(vb.format, data, used, out);
}
// Normals from the triangles if the file has none, and for each texture set how much of the texture lies on a metre of the surface.
void Surface(SVertices &m, const std::vector<unsigned> &ix, float *density) {
    double area = 0, uvarea[4] = {};
    for (size_t t = 0; t + 2 < ix.size(); t += 3) {
        const float *a = &m.pos[ix[t] * 3], *b = &m.pos[ix[t + 1] * 3], *c = &m.pos[ix[t + 2] * 3];
        const float u[3] = {b[0] - a[0], b[1] - a[1], b[2] - a[2]}, v[3] = {c[0] - a[0], c[1] - a[1], c[2] - a[2]};
        const float n[3] = {u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]};
        area += sqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
        for (int k = 0; k < 3 && !m.normals; ++k)
            for (int d = 0; d < 3; ++d)
                m.attr[ix[t + k] * m.attrs + d] += n[d];
        for (size_t s = 0; s < m.sets; ++s) {
            const float *p = &m.attr[ix[t] * m.attrs + 3 + 2 * s], *q = &m.attr[ix[t + 1] * m.attrs + 3 + 2 * s], *r = &m.attr[ix[t + 2] * m.attrs + 3 + 2 * s];
            uvarea[s] += fabsf((q[0] - p[0]) * (r[1] - p[1]) - (q[1] - p[1]) * (r[0] - p[0]));
        }
    }
    for (size_t v = 0; v < m.pos.size() / 3 && !m.normals; ++v) {
        float *n = &m.attr[v * m.attrs];
        const float l = sqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
        for (int d = 0; d < 3; ++d)
            n[d] = l > 0 ? n[d] / l : 0;
    }
    for (size_t s = 0; s < m.sets; ++s)
        density[s] = area > 0 ? (float)sqrt(uvarea[s] / area) : 0.0f;
}
double Seconds() {
    timespec t;
    clock_gettime(CLOCK_THREAD_CPUTIME_ID, &t);
    return t.tv_sec + t.tv_nsec * 1e-9;
}
std::atomic<unsigned long long> gFull, gDrawn;

// The tools store a two-sided surface twice, the second time turned over and with vertices of its own. The simplifier takes that for an impossible shape and keeps it all, so it gets one side.
struct SSides {
    std::vector<unsigned> front;     // indices of one side, all parts turned the same way, closed parts outwards
    std::vector<unsigned> back;      // for a vertex of the front the one of the back
    std::vector<char> closed;        // for a vertex: its part is closed, the back cannot be seen from outside
    bool doubled, anyclosed;
};
void Sides(const SVertices &m, const std::vector<unsigned> &ix, SSides &out) {
    const size_t verts = m.pos.size() / 3, tris = ix.size() / 3;
    std::map<std::array<float, 3>, unsigned> where;
    std::vector<unsigned> place(verts);
    for (size_t v = 0; v < verts; ++v)
        place[v] = where.emplace(std::array<float, 3>{m.pos[v * 3], m.pos[v * 3 + 1], m.pos[v * 3 + 2]}, (unsigned)where.size()).first->second;
    std::map<std::array<unsigned, 3>, std::vector<unsigned>> open;  // triangles without a partner by their three places, in order
    std::vector<unsigned> pair(tris, ~0u), first;                   // the partner; the triangles that stand for a pair
    std::vector<unsigned> &back = out.back;
    back.assign(verts, ~0u);
    size_t paired = 0;
    for (unsigned t = 0; t < tris; ++t) {
        std::array<unsigned, 3> key = {place[ix[t * 3]], place[ix[t * 3 + 1]], place[ix[t * 3 + 2]]};
        std::sort(key.begin(), key.end());
        std::vector<unsigned> &waiting = open[key];
        bool found = false;
        for (size_t w = 0; w < waiting.size() && !found; ++w)
            for (int r = 0; r < 3 && !found; ++r) {
                const unsigned *a = &ix[waiting[w] * 3], *b = &ix[t * 3];
                found = true;
                for (int k = 0; k < 3 && found; ++k) {
                    const unsigned va = a[k], vb = b[(r + 3 - k) % 3];
                    found = place[va] == place[vb];
                    for (size_t f = 3; f < 3 + 2 * m.sets && found; ++f)
                        found = fabsf(m.attr[va * m.attrs + f] - m.attr[vb * m.attrs + f]) < 1e-3f;
                }
                if (!found)
                    continue;
                for (int k = 0; k < 3; ++k) {
                    unsigned &x = back[a[k]], &y = back[b[(r + 3 - k) % 3]];
                    x = x == ~0u ? b[(r + 3 - k) % 3] : x, y = y == ~0u ? a[k] : y;
                }
                pair[t] = waiting[w], pair[waiting[w]] = t, paired += 2;
                waiting.erase(waiting.begin() + w);
            }
        if (!found)
            waiting.push_back(t);
    }
    out.doubled = paired == tris && tris;
    for (unsigned t = 0; t < tris; ++t)
        if (!out.doubled || t < pair[t])
            first.push_back(t);
    // parts: over each edge that belongs to exactly two (pairs of) triangles the side goes on
    std::unordered_map<uint64_t, std::array<unsigned, 3>> edges;    // the two and how many there are
    edges.reserve(first.size() * 2);
    const auto Edge = [&](unsigned a, unsigned b) { return a < b ? (uint64_t)a << 32 | b : (uint64_t)b << 32 | a; };
    for (unsigned t : first)
        for (int k = 0; k < 3; ++k) {
            auto &e = edges[Edge(place[ix[t * 3 + k]], place[ix[t * 3 + (k + 1) % 3]])];
            if (e[2] < 2)
                e[e[2]] = t;
            ++e[2];
        }
    std::vector<unsigned> chosen(tris, ~0u), part;
    out.closed.assign(verts, 0), out.anyclosed = false, out.front.clear();
    for (unsigned seed : first) {
        if (chosen[seed] != ~0u)
            continue;
        bool closed = true;
        double volume = 0;
        part.assign(1, seed), chosen[seed] = seed;
        for (size_t at = 0; at < part.size(); ++at) {
            const unsigned t = chosen[part[at]];
            const float *a = &m.pos[ix[t * 3] * 3], *b = &m.pos[ix[t * 3 + 1] * 3], *c = &m.pos[ix[t * 3 + 2] * 3], *o = &m.pos[ix[seed * 3] * 3];
            const double u[3] = {a[0] - o[0], a[1] - o[1], a[2] - o[2]}, v[3] = {b[0] - o[0], b[1] - o[1], b[2] - o[2]}, w[3] = {c[0] - o[0], c[1] - o[1], c[2] - o[2]};
            volume += u[0] * (v[1] * w[2] - v[2] * w[1]) + u[1] * (v[2] * w[0] - v[0] * w[2]) + u[2] * (v[0] * w[1] - v[1] * w[0]);
            for (int k = 0; k < 3; ++k) {
                const unsigned from = place[ix[t * 3 + k]], to = place[ix[t * 3 + (k + 1) % 3]];
                const auto &e = edges[Edge(from, to)];
                const unsigned next = e[0] == part[at] ? e[1] : e[0];
                if (e[2] != 2 || next == part[at]) {
                    closed = false;
                    continue;
                }
                const auto Runs = [&](unsigned n) {  // against this triangle along the common edge
                    for (int j = 0; j < 3; ++j)
                        if (place[ix[n * 3 + j]] == to && place[ix[n * 3 + (j + 1) % 3]] == from)
                            return true;
                    return false;
                };
                const unsigned side = Runs(next) ? next : out.doubled && Runs(pair[next]) ? pair[next] : ~0u;
                if (chosen[next] == ~0u)
                    chosen[next] = side == ~0u ? next : side, part.push_back(next);
                closed &= side != ~0u && chosen[next] == side;
            }
        }
        for (unsigned t : part) {
            const unsigned side = out.doubled && closed && volume < 0 ? pair[chosen[t]] : chosen[t];
            for (int k = 0; k < 3; ++k) {
                out.front.push_back(ix[side * 3 + k]);
                if (out.doubled && closed)
                    out.closed[ix[side * 3 + k]] = 1, out.anyclosed = true;
            }
        }
    }
    for (unsigned v : out.front)
        out.doubled &= back[v] != ~0u;
    if (!out.doubled)
        out.front = ix, out.anyclosed = false;
}
}  // namespace

float gLevelPixels = Setting("debug.leq.simplify", 100) * 0.01f;
float gLevelWidth = 3360;
float gLevelCrowd = Setting("debug.leq.simplify.crowd", 800) * 0.01f;

struct SLevelSet {
    std::vector<std::vector<SSection>> meshes;
    std::vector<SInstance> instances;
    std::vector<size_t> first;                    // for each mesh its first number in `nearest`
    std::vector<float> nearest;                   // for each section: distance / scale of the nearest visible instance
    std::vector<char> outside;                    // for each section: the camera is outside of all visible instances
    std::vector<std::vector<char>> indices;       // until the buffers are made
    float camera[3];
};
namespace {
// Read about 2000 times a frame by all threads at once, so without a lock: a lock here cost 3 ms of processor time a frame. A slot keeps its key when its set is gone; only a slot that never had one ends a search.
struct SSlot {
    std::atomic<const void *> key;
    std::atomic<SLevelSet *> set;
};
constexpr size_t kSlots = 8192;
SSlot gSlots[kSlots];
std::mutex gLock;                    // of those who write
size_t First(const void *key) { return (size_t)(((uint64_t)(uintptr_t)key * 0x9E3779B97F4A7C15ull) >> 51); }
void Enter(const void *key, std::unique_ptr<SLevelSet> set) {
    std::lock_guard<std::mutex> lock(gLock);
    SSlot *free = nullptr;
    size_t at = First(key), n = 0;
    for (; n < kSlots; ++n, at = (at + 1) % kSlots) {
        const void *k = gSlots[at].key.load(std::memory_order_relaxed);
        if (k == key) {
            delete gSlots[at].set.exchange(set.release(), std::memory_order_acq_rel);
            return;
        }
        if (!free && !gSlots[at].set.load(std::memory_order_relaxed))
            free = &gSlots[at];
        if (!k)
            break;
    }
    if (!free)
        return;                      // full: this list keeps all its triangles
    free->key.store(key, std::memory_order_relaxed);
    free->set.store(set.release(), std::memory_order_release);
}

// Many small loose parts, as the leaves of a plant, where the simplifier finds nothing to join: farther away fewer parts, chosen evenly over the shape.
void Thin(const SVertices &m, const std::vector<unsigned> &ix, const std::vector<unsigned> &used, std::vector<unsigned> &all, SSection &out) {
    const size_t verts = used.size(), tris = ix.size() / 3;
    std::vector<unsigned> top(verts);
    std::map<std::array<float, 3>, unsigned> where;
    for (unsigned v = 0; v < verts; ++v)
        top[v] = where.emplace(std::array<float, 3>{m.pos[v * 3], m.pos[v * 3 + 1], m.pos[v * 3 + 2]}, v).first->second;
    const auto Top = [&](unsigned v) {
        while (top[v] != v)
            v = top[v] = top[top[v]];
        return v;
    };
    for (size_t k = 0; k < ix.size(); ++k)
        top[Top(ix[k])] = Top(ix[k / 3 * 3]);
    struct SPart {
        float lo[3], hi[3], size;
        double area;
        uint32_t order;
        std::vector<unsigned> tris;
    };
    std::map<unsigned, SPart> parts;
    double total = 0;
    for (unsigned t = 0; t < tris; ++t) {
        const unsigned id = Top(ix[t * 3]);
        const auto made = parts.emplace(id, SPart());
        SPart &part = made.first->second;
        for (int d = 0; d < 3 && made.second; ++d)
            part.lo[d] = INFINITY, part.hi[d] = -INFINITY, part.area = 0, part.order = (uint32_t)parts.size() * 0x9E3779B1u;
        const float *a = &m.pos[ix[t * 3] * 3], *b = &m.pos[ix[t * 3 + 1] * 3], *c = &m.pos[ix[t * 3 + 2] * 3];
        for (int d = 0; d < 3; ++d)
            part.lo[d] = fminf(part.lo[d], fminf(a[d], fminf(b[d], c[d]))), part.hi[d] = fmaxf(part.hi[d], fmaxf(a[d], fmaxf(b[d], c[d])));
        const float u[3] = {b[0] - a[0], b[1] - a[1], b[2] - a[2]}, v[3] = {c[0] - a[0], c[1] - a[1], c[2] - a[2]};
        const float n[3] = {u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]};
        const double area = 0.5 * sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
        part.area += area, total += area, part.tris.push_back(t);
    }
    std::vector<const SPart *> order;
    for (auto &p : parts) {
        SPart &q = p.second;
        q.size = sqrtf((q.hi[0] - q.lo[0]) * (q.hi[0] - q.lo[0]) + (q.hi[1] - q.lo[1]) * (q.hi[1] - q.lo[1]) + (q.hi[2] - q.lo[2]) * (q.hi[2] - q.lo[2]));
        order.push_back(&q);
    }
    std::sort(order.begin(), order.end(), [](const SPart *a, const SPart *b) { return a->size < b->size; });
    double sum = 0;
    float size = 0;                  // half of the area is in parts up to this size
    for (const SPart *p : order)
        if ((sum += p->area) >= total / 2) {
            size = p->size;
            break;
        }
    const float whole = fmaxf(out.hi[0] - out.lo[0], fmaxf(out.hi[1] - out.lo[1], out.hi[2] - out.lo[2]));
    if (tris > 3000)
        ::NLeq::Log("simplify: no coarser list for %zu triangles in %zu parts of about %.3f m, %.2f m2, box %.2f %.2f %.2f", tris, parts.size(), size, total, out.hi[0] - out.lo[0], out.hi[1] - out.lo[1], out.hi[2] - out.lo[2]);
    if (parts.size() < 64 || size > whole / 4)
        return;
    std::sort(order.begin(), order.end(), [](const SPart *a, const SPart *b) { return a->order < b->order; });
    for (int l = 1; l <= 2; ++l) {
        const unsigned at = (unsigned)all.size();
        double area = 0;
        for (const SPart *p : order) {
            const bool large = p->size > whole / 4;  // a trunk, a pot
            if (!large && area * (1 << l) >= total)
                continue;
            area += large ? 0 : p->area;
            for (unsigned t : p->tris)
                for (int k = 0; k < 3; ++k)
                    all.push_back(used[ix[t * 3 + k]]);
        }
        const unsigned count = (unsigned)all.size() - at;
        out.levels.push_back({size * 0.17f * (1 << l), at, count, at, count});
    }
}

// The section's own list, then the coarser ones, which go to the end of `all`.
bool Section(const ::NRadEngine::CGVertexBufferData &vb, const char *vertices, unsigned start, unsigned count, std::vector<unsigned> &all, const std::map<std::array<float, 3>, int> &shared, SSection &out) {
    out.levels.push_back({0.0f, start, count, start, count});
    std::vector<unsigned> used(all.begin() + start, all.begin() + start + count), ix(count), list(count);
    std::sort(used.begin(), used.end());
    used.erase(std::unique(used.begin(), used.end()), used.end());
    if (used.empty() || used.back() >= vb.numvertices)
        return false;
    for (size_t k = 0; k < count; ++k)
        ix[k] = (unsigned)(std::lower_bound(used.begin(), used.end(), all[start + k]) - used.begin());
    SVertices m;
    if (!Decode(vb, vertices, used, m))
        return false;
    for (int d = 0; d < 3; ++d) {
        out.lo[d] = INFINITY, out.hi[d] = -INFINITY;
        for (size_t v = 0; v < used.size(); ++v)
            out.lo[d] = fminf(out.lo[d], m.pos[v * 3 + d]), out.hi[d] = fmaxf(out.hi[d], m.pos[v * 3 + d]);
    }
    const float size = meshopt_simplifyScale(m.pos.data(), used.size(), 12);
    if (count < 96 || !(size > 0))
        return true;
    SSides sides;
    Sides(m, ix, sides);
    // the front, the backs that can be seen, the other backs
    const auto Add = [&](float error, bool whole) {
        const unsigned at = (unsigned)all.size();
        for (unsigned v : ix)
            all.push_back(used[v]);
        unsigned seen = (unsigned)ix.size();
        for (int closed = 0; sides.doubled && closed < 2; ++closed) {
            for (size_t t = 0; t < ix.size(); t += 3)
                if ((sides.closed[ix[t]] && sides.closed[ix[t + 1]] && sides.closed[ix[t + 2]]) == !!closed)
                    for (int k = 2; k >= 0; --k)
                        all.push_back(used[sides.back[ix[t + k]]]);
            seen = closed ? seen : (unsigned)all.size() - at;
        }
        const unsigned count = (unsigned)all.size() - at;
        if (whole)
            out.levels.push_back({error, at, count, at, seen});
        else
            out.levels[0].outstart = at, out.levels[0].outcount = seen, all.resize(at + seen);
    };
    if (sides.doubled)
        ix = sides.front;
    if (sides.anyclosed) {
        meshopt_optimizeVertexCache(ix.data(), std::vector<unsigned>(ix).data(), ix.size(), used.size());
        Add(0.0f, false);
    }
    const unsigned copies = sides.doubled ? 2 : 1;
    // A free border may move, but not where another section of the mesh goes on.
    static const float normal = Setting("debug.leq.simplify.normal", 8) * 0.01f;
    static const int how = Setting("debug.leq.simplify.how", 3);  // 1: small loose parts may vanish, 2: borders may move, 4: hard edges (vertices that differ in the normal only) may go
    std::vector<unsigned char> lock(used.size(), 0);
    for (size_t v = 0; v < used.size(); ++v) {
        const auto at = shared.find({m.pos[v * 3], m.pos[v * 3 + 1], m.pos[v * 3 + 2]});
        lock[v] = at != shared.end() && at->second > 1;
    }
    if (how & 4) {                   // where the texture coordinates jump the edge has to stay
        std::map<std::array<float, 3>, unsigned> first;
        std::vector<unsigned> same(used.size());
        std::vector<char> jumps(used.size(), 0);
        for (unsigned v : ix) {
            same[v] = first.emplace(std::array<float, 3>{m.pos[v * 3], m.pos[v * 3 + 1], m.pos[v * 3 + 2]}, v).first->second;
            for (size_t f = 3; f < m.attrs; ++f)
                jumps[same[v]] |= fabsf(m.attr[v * m.attrs + f] - m.attr[same[v] * m.attrs + f]) > 1e-3f;
        }
        for (unsigned v : ix)
            lock[v] |= jumps[same[v]] ? meshopt_SimplifyVertex_Protect : 0;
    }
    float density[4] = {}, sum = 0;
    Surface(m, ix, density);
    std::vector<float> weights(m.attrs);
    for (size_t s = 0; s < m.sets; ++s)
        weights[3 + 2 * s] = weights[4 + 2 * s] = density[s] > 0 ? 1.0f / (size * kSlide * density[s]) : 0.0f;
    for (int d = 0; m.skinned && d < 3; ++d)
        weights[m.attrs - 3 + d] = kBones / size;
    for (int l = 0; l < kLevels; ++l) {           // each from the one before; the errors add up at worst
        const float allowed = kErrors[l] - sum;
        for (int d = 0; d < 3; ++d)
            weights[d] = allowed / size / normal;
        for (int d = 0; d < 4; ++d)
            weights[3 + 2 * m.sets + d] = allowed / size / kColor;
        float error = 0;
        const size_t n = meshopt_simplifyWithAttributes(list.data(), ix.data(), ix.size(), m.pos.data(), used.size(), 12, m.attr.data(), m.attrs * 4, weights.data(), m.attrs, lock.data(), 0, allowed / size,
                                                        (how & 2 ? 0 : meshopt_SimplifyLockBorder) | (how & 1 ? meshopt_SimplifyPrune : 0) | (m.skinned ? meshopt_SimplifyRegularize : 0) | meshopt_SimplifySparse |  // without Sparse the vertices of the other side of a two-sided mesh lock all of it
                                                         (how & 4 ? meshopt_SimplifyPermissive : 0), &error);
        if (n < 3 || n * copies > out.levels.back().count * 4 / 5)
            continue;
        ix.resize(n);
        meshopt_optimizeVertexCache(ix.data(), list.data(), n, used.size());
        sum += error * size;
        Add(kErrors[l], true);
        if (n < 48)
            break;
    }
    if (out.levels.size() == 1) {
        ix.resize(count);
        for (size_t k = 0; k < count; ++k)
            ix[k] = (unsigned)(std::lower_bound(used.begin(), used.end(), all[start + k]) - used.begin());
        Thin(m, ix, used, all, out);
    }
    return true;
}
}  // namespace

namespace {
struct STotals {
    size_t triangles, coarser, alone, sections;
    bool kept;                       // read from the file
};
// What was computed is kept in a file named after the contents of the mesh list: the work of a level is several seconds of processor time.
constexpr uint32_t kVersion = 5;     // new number: when the way the lists are made changes
uint64_t Mix(uint64_t h, const void *data, size_t size) {
    const char *p = (const char *)data;
    for (; size >= 8; p += 8, size -= 8) {
        uint64_t v;
        memcpy(&v, p, 8);
        const unsigned __int128 m = (unsigned __int128)(h ^ v) * 0x9E3779B97F4A7C15ull;
        h = (uint64_t)m ^ (uint64_t)(m >> 64) ^ 0x2545F4914F6CDD1Dull;
    }
    uint64_t v = size;
    memcpy(&v, p, size);
    const unsigned __int128 m = (unsigned __int128)(h ^ v ^ (uint64_t)size << 56) * 0x9E3779B97F4A7C15ull;
    return (uint64_t)m ^ (uint64_t)(m >> 64);
}
uint64_t Contents(const ::NRadEngine::CGMeshListData &list, const char *gpumem) {
    const int how[2] = {Setting("debug.leq.simplify.normal", 8), Setting("debug.leq.simplify.how", 3)};
    uint64_t h = Mix(kVersion, how, sizeof(how));
    h = Mix(h, kErrors, sizeof(kErrors));
    for (const auto &mesh : list.meshes) {
        const uint32_t v[4] = {mesh.ibindex, mesh.vbindex, mesh.renderparamidx, mesh.numrenderparams};
        h = Mix(h, v, sizeof(v));
        for (unsigned p = 0; p < mesh.numrenderparams; ++p) {
            const auto &params = list.renderparams[mesh.renderparamidx + p];
            const uint32_t w[3] = {(uint32_t)params.primtype, params.idxstart, params.idxcount};
            h = Mix(h, w, sizeof(w));
        }
    }
    for (const auto &ib : list.indexbuffers)
        h = Mix(h ^ ib.indexsize, gpumem + ib.offset, (size_t)ib.numindices * ib.indexsize);
    for (const auto &vb : list.vertexbuffers) {
        for (size_t i = 0; i < vb.format.used; ++i) {
            const Format::SVertexElement &e = vb.format.data[i];
            const uint32_t v[6] = {(uint32_t)e.usage, (uint32_t)e.type, (uint32_t)e.count, (uint32_t)e.offset, (uint32_t)e.stream, (uint32_t)e.slot};
            h = Mix(h, v, sizeof(v));
        }
        h = Mix(h, gpumem + vb.offset, (size_t)vb.numvertices * vb.format.VertexSize(0));
    }
    return h;
}
std::string File(uint64_t key) {
    const char *root = getenv("DXVK_SHADER_CACHE_PATH");  // the private folder of the app
    if (!root)
        return "";
    const std::string folder = std::string(root) + "/meshlevels";
    mkdir(folder.c_str(), 0700);
    char name[40];
    snprintf(name, sizeof(name), "/%016llx", (unsigned long long)key);
    return folder + name;
}
struct SOut {
    std::vector<char> bytes;
    void Put(const void *p, size_t n) { bytes.insert(bytes.end(), (const char *)p, (const char *)p + n); }
    void Put(uint32_t v) { Put(&v, 4); }
};
struct SIn {
    const std::vector<char> &bytes;
    size_t at;
    bool good;
    bool Get(void *p, size_t n) {
        good = good && n <= bytes.size() - at;
        if (good)
            memcpy(p, bytes.data() + at, n), at += n;
        return good;
    }
    uint32_t Get() {
        uint32_t v = 0;
        Get(&v, 4);
        return v;
    }
};
void Keep(const std::string &file, const ::NRadEngine::CGMeshListData &list, const SLevelSet &set) {
    if (file.empty())
        return;
    SOut out;
    for (const auto &sections : set.meshes) {
        out.Put((uint32_t)sections.size());
        for (const auto &s : sections)
            out.Put(s.lo, 12), out.Put(s.hi, 12), out.Put((uint32_t)s.levels.size()), out.Put(s.levels.data(), s.levels.size() * sizeof(SLevel));
    }
    for (size_t b = 0; b < set.indices.size(); ++b) {
        const size_t stored = (size_t)list.indexbuffers[b].numindices * list.indexbuffers[b].indexsize, more = set.indices[b].empty() ? 0 : set.indices[b].size() - stored;
        out.Put((uint32_t)more), out.Put(set.indices[b].data() + (more ? stored : 0), more);
    }
    const uint64_t check = Mix(kVersion, out.bytes.data(), out.bytes.size());
    out.Put(&check, 8);
    const std::string half = file + ".new";
    if (FILE *f = fopen(half.c_str(), "we")) {
        const bool good = fwrite(out.bytes.data(), 1, out.bytes.size(), f) == out.bytes.size();
        if (!fclose(f) && good)
            rename(half.c_str(), file.c_str());
        else
            unlink(half.c_str());
    }
}
bool Kept(const std::string &file, const ::NRadEngine::CGMeshListData &list, const char *gpumem, SLevelSet &set) {
    FILE *f = file.empty() ? nullptr : fopen(file.c_str(), "re");
    if (!f)
        return false;
    struct stat st = {};
    fstat(fileno(f), &st);
    std::vector<char> bytes(st.st_size);
    const bool read = fread(bytes.data(), 1, bytes.size(), f) == bytes.size();
    fclose(f);
    uint64_t check;
    if (!read || bytes.size() < 8)
        return false;
    memcpy(&check, bytes.data() + bytes.size() - 8, 8);
    if (check != Mix(kVersion, bytes.data(), bytes.size() - 8))
        return false;
    SIn in = {bytes, 0, true};
    set.meshes.assign(list.meshes.Used(), {}), set.indices.assign(list.indexbuffers.Used(), {});
    for (size_t i = 0; i < set.meshes.size(); ++i) {
        const uint32_t n = in.Get();
        if (!in.good || n > list.meshes[i].numrenderparams)
            return false;
        set.meshes[i].resize(n);
        for (auto &s : set.meshes[i]) {
            in.Get(s.lo, 12), in.Get(s.hi, 12);
            const uint32_t levels = in.Get();
            if (!in.good || levels > kLevels + 1)
                return false;
            s.levels.resize(levels);
            in.Get(s.levels.data(), levels * sizeof(SLevel));
        }
    }
    for (size_t b = 0; b < set.indices.size(); ++b) {
        const uint32_t more = in.Get();
        const size_t stored = (size_t)list.indexbuffers[b].numindices * list.indexbuffers[b].indexsize;
        if (!in.good || more > bytes.size())
            return false;
        if (!more)
            continue;
        set.indices[b].resize(stored + more);
        memcpy(set.indices[b].data(), gpumem + list.indexbuffers[b].offset, stored);
        in.Get(set.indices[b].data() + stored, more);
    }
    return in.good;
}
void Compute(::NRadEngine::CGMeshListData &list, const char *gpumem, SLevelSet *set, STotals &t);
void Lists(::NRadEngine::CGMeshListData &list, const char *gpumem, SLevelSet *set, STotals &t) {
    const std::string file = File(Contents(list, gpumem));
    if (Kept(file, list, gpumem, *set)) {
        t.kept = true;
        for (size_t b = 0; b < set->indices.size(); ++b)
            t.triangles += list.indexbuffers[b].numindices / 3, t.coarser += set->indices[b].empty() ? 0 : set->indices[b].size() / list.indexbuffers[b].indexsize / 3 - list.indexbuffers[b].numindices / 3;
        return;
    }
    set->meshes.clear(), set->indices.clear();
    Compute(list, gpumem, set, t);
    Keep(file, list, *set);
}
void Compute(::NRadEngine::CGMeshListData &list, const char *gpumem, SLevelSet *set, STotals &t) {
    const size_t nummeshes = list.meshes.Used(), numib = list.indexbuffers.Used();
    set->meshes.resize(nummeshes), set->indices.resize(numib);
    std::vector<std::vector<unsigned>> of(numib);
    for (size_t i = 0; i < nummeshes; ++i)
        if (list.meshes[i].ibindex < numib)
            of[list.meshes[i].ibindex].push_back((unsigned)i);
    for (size_t b = 0; b < numib; ++b) {
        auto &ib = list.indexbuffers[b];
        const char *stored = gpumem + ib.offset;
        std::vector<unsigned> all(ib.numindices);
        if (ib.indexsize != 2 && ib.indexsize != 4)
            continue;
        for (size_t k = 0; k < all.size(); ++k)
            all[k] = ib.indexsize == 2 ? ((const uint16_t *)stored)[k] : ((const uint32_t *)stored)[k];
        std::map<std::pair<unsigned, unsigned>, SSection> done;
        for (unsigned i : of[b]) {
            const auto &mesh = list.meshes[i];
            std::map<std::array<float, 3>, int> shared;  // how many sections of the mesh have a vertex there
            if (mesh.numrenderparams > 1 && mesh.vbindex < list.vertexbuffers.Used()) {
                const auto &vb = list.vertexbuffers[mesh.vbindex];
                for (unsigned p = 0; p < mesh.numrenderparams; ++p) {
                    const auto &params = list.renderparams[mesh.renderparamidx + p];
                    std::vector<unsigned> used;
                    for (size_t k = params.idxstart; k < (size_t)params.idxstart + params.idxcount && k < ib.numindices; ++k)
                        used.push_back(all[k]);
                    std::sort(used.begin(), used.end());
                    used.erase(std::unique(used.begin(), used.end()), used.end());
                    SVertices m;
                    if (used.empty() || used.back() >= vb.numvertices || !Decode(vb, gpumem + vb.offset, used, m))
                        continue;
                    std::map<std::array<float, 3>, int> own;
                    for (size_t v = 0; v < used.size(); ++v)
                        own[{m.pos[v * 3], m.pos[v * 3 + 1], m.pos[v * 3 + 2]}] = 1;
                    for (const auto &o : own)
                        ++shared[o.first];
                }
            }
            for (unsigned p = 0; p < mesh.numrenderparams; ++p) {
                const auto &params = list.renderparams[mesh.renderparamidx + p];
                SSection section;
                const auto known = done.find({params.idxstart, params.idxcount});
                if (known != done.end())
                    section = known->second;
                else if (params.primtype != 4 || params.idxcount % 3 || (size_t)params.idxstart + params.idxcount > ib.numindices || !params.idxcount ||
                         !Section(list.vertexbuffers[mesh.vbindex], gpumem + list.vertexbuffers[mesh.vbindex].offset, params.idxstart, params.idxcount, all, shared, section)) {
                    section.levels.clear();
                    ++t.alone;
                }
                done[{params.idxstart, params.idxcount}] = section;
                set->meshes[i].push_back(section);
                ++t.sections;
            }
        }
        t.triangles += ib.numindices / 3, t.coarser += (all.size() - ib.numindices) / 3;
        if (all.size() == ib.numindices)
            continue;
        std::vector<char> &out = set->indices[b];
        out.resize(all.size() * ib.indexsize);
        for (size_t k = 0; k < all.size(); ++k)
            if (ib.indexsize == 2)
                ((uint16_t *)out.data())[k] = (uint16_t)all[k];
            else
                ((uint32_t *)out.data())[k] = all[k];
    }
}
}  // namespace

void LevelsLoad(const void *key, ::NRadEngine::CGMeshListData &list, const char *gpumem) {
    if (Setting("debug.leq.simplify", 100) < 0 || !list.meshes.Used())
        return;
    const double begin = Seconds();
    std::unique_ptr<SLevelSet> set(new SLevelSet);
    STotals t = {};
    Lists(list, gpumem, set.get(), t);
    for (const auto &sections : set->meshes)
        set->first.push_back(set->nearest.size()), set->nearest.resize(set->nearest.size() + sections.size(), 0.0f), set->outside.resize(set->nearest.size(), 0);
    if (t.triangles > 5000)
        ::NLeq::Log("simplify: list of %zu meshes, %zu sections (%zu left alone), %zu triangles and %zu coarser ones, %.0f ms%s", (size_t)list.meshes.Used(), t.sections, t.alone, t.triangles, t.coarser, (Seconds() - begin) * 1000, t.kept ? ", from file" : "");
    Enter(key, std::move(set));
}
void LevelsLoad(Statics &data, const char *gpumem) {
    if (Setting("debug.leq.simplify", 100) < 0 || !data.meshlist.meshes.Used())
        return;
    const double begin = Seconds();
    std::unique_ptr<SLevelSet> set(new SLevelSet);
    STotals t = {};
    Lists(data.meshlist, gpumem, set.get(), t);
    const size_t nummeshes = data.meshlist.meshes.Used();
    size_t odd = 0;
    set->instances.resize(data.totalinstances);
    const auto *types = reinterpret_cast<const ::NRadEngine::SGStaticInstanceTypeData *>(gpumem + data.instancetypedataoffset);
    for (size_t i = 0; i < nummeshes; ++i) {
        set->first.push_back(set->nearest.size());
        set->nearest.resize(set->nearest.size() + set->meshes[i].size(), INFINITY);
        set->outside.resize(set->nearest.size(), 0);
        for (size_t k = 0; k < data.instancescount[i]; ++k) {  // position, rotation as four signed 16 bit fractions, scale as three half floats
            const size_t at = types[i].startoffset + k * types[i].datacount;
            SInstance &in = set->instances[data.instanceoffsets[i] + k];
            in.least = 0;
            if ((at + 7) * 4 > data.instancedatasize)
                continue;
            const char *f = gpumem + data.instancedataoffset + at * 4;
            uint16_t h[7];
            memcpy(in.p, f, 12), memcpy(h, f + 12, sizeof(h));
            float norm = 0;
            for (int d = 0; d < 4; ++d)
                in.q[d] = (int16_t)h[d] / 32767.0f, norm += in.q[d] * in.q[d];
            for (int d = 0; d < 3; ++d)
                in.scale[d] = Half(h[4 + d]);
            const float s[3] = {fabsf(in.scale[0]), fabsf(in.scale[1]), fabsf(in.scale[2])};
            in.most = fmaxf(s[0], fmaxf(s[1], s[2])), in.mirrored = in.scale[0] * in.scale[1] * in.scale[2] < 0;
            const float least = fminf(s[0], fminf(s[1], s[2]));
            if (fabsf(norm - 1.0f) < 0.02f && least > 0.001f && in.most < 1000.0f)
                in.least = least;
            else
                ++odd;
        }
    }
    ::NLeq::Log("simplify: %zu meshes, %zu sections (%zu left alone), %zu triangles and %zu coarser ones, %zu of %u instances of another kind, %.0f ms%s", nummeshes, t.sections, t.alone, t.triangles, t.coarser, odd, data.totalinstances,
                (Seconds() - begin) * 1000, t.kept ? ", from file" : "");
    Enter(&data, std::move(set));
}
SLevelSet *LevelsOf(const void *data) {
    for (size_t n = 0, at = First(data); n < kSlots; ++n, at = (at + 1) % kSlots) {
        const void *k = gSlots[at].key.load(std::memory_order_acquire);
        if (k == data)
            return gSlots[at].set.load(std::memory_order_acquire);
        if (!k)
            break;
    }
    return nullptr;
}
const void *LevelsIndices(const void *key, unsigned indexsize, size_t buffer, const void *stored, unsigned &count) {
    const SLevelSet *set = LevelsOf(key);
    if (!set || set->indices[buffer].empty())
        return stored;
    count = (unsigned)(set->indices[buffer].size() / indexsize);
    return set->indices[buffer].data();
}
void LevelsLoaded(const void *key) {
    if (SLevelSet *set = LevelsOf(key))
        std::vector<std::vector<char>>().swap(set->indices);
}
void LevelsFree(const void *key) {
    std::lock_guard<std::mutex> lock(gLock);
    for (size_t n = 0, at = First(key); n < kSlots; ++n, at = (at + 1) % kSlots) {
        const void *k = gSlots[at].key.load(std::memory_order_relaxed);
        if (k == key)
            delete gSlots[at].set.exchange(nullptr, std::memory_order_acq_rel);
        if (k == key || !k)
            return;
    }
}
void LevelsView(SLevelSet *set, const float *camera) {
    if (set)
        memcpy(set->camera, camera, sizeof(set->camera));
}
void LevelsBegin(SLevelSet *set, size_t mesh) {
    if (set)
        for (size_t s = 0; s < set->meshes[mesh].size(); ++s)
            set->nearest[set->first[mesh] + s] = INFINITY, set->outside[set->first[mesh] + s] = 1;
}
void LevelsInstance(SLevelSet *set, size_t mesh, size_t instance) {
    if (!set)
        return;
    const SInstance &in = set->instances[instance];
    float *nearest = &set->nearest[set->first[mesh]];
    const auto &sections = set->meshes[mesh];
    char *outside = &set->outside[set->first[mesh]];
    if (in.least <= 0) {
        for (size_t s = 0; s < sections.size(); ++s)
            nearest[s] = 0, outside[s] = 0;
        return;
    }
    // the camera in the space of the mesh: turned back by the conjugate of q
    const float v[3] = {set->camera[0] - in.p[0], set->camera[1] - in.p[1], set->camera[2] - in.p[2]}, x = -in.q[0], y = -in.q[1], z = -in.q[2], w = in.q[3];
    const float t[3] = {2 * (y * v[2] - z * v[1]), 2 * (z * v[0] - x * v[2]), 2 * (x * v[1] - y * v[0])};
    const float c[3] = {(v[0] + w * t[0] + y * t[2] - z * t[1]) / in.scale[0], (v[1] + w * t[1] + z * t[0] - x * t[2]) / in.scale[1], (v[2] + w * t[2] + x * t[1] - y * t[0]) / in.scale[2]};
    for (size_t s = 0; s < sections.size(); ++s) {
        if (sections[s].levels.empty())
            continue;
        float d2 = 0;
        for (int d = 0; d < 3; ++d) {
            const float o = fmaxf(0.0f, fmaxf(sections[s].lo[d] - c[d], c[d] - sections[s].hi[d]));
            d2 += o * o;
        }
        const float distance = sqrtf(d2) * in.least - kEyes;
        outside[s] &= distance > kOutside && !in.mirrored;
        nearest[s] = fminf(nearest[s], fmaxf(distance, kNearest) / in.most);
    }
}
namespace {
bool Opaque(::NRadEngine::CGMaterial::EMaterialType type) { return type == ::NRadEngine::CGMaterial::eMTDeferredOpaque || type == ::NRadEngine::CGMaterial::eMTForwardOpaque; }
void Choose(const SSection &section, float nearest, bool outside, unsigned &start, unsigned &count) {
    const auto &levels = section.levels;
    const float allowed = gLevelPixels * nearest / (kPixels * gLevelWidth);
    // Pixels that the section covers from an average side: half of the half surface of its box, seen by the nearest instance. Half of the triangles look away.
    const float x = section.hi[0] - section.lo[0], y = section.hi[1] - section.lo[1], z = section.hi[2] - section.lo[2], scale = kPixels * gLevelWidth / nearest;
    const float pixels = (x * y + y * z + z * x) * 0.5f * scale * scale;
    const float crowded = gLevelCrowd > 0 && pixels < kCrowdPixels * gLevelWidth * gLevelWidth ? pixels / gLevelCrowd * 2 * 3 : INFINITY;  // more indices than this: less than gLevelCrowd pixels a triangle
    size_t l = 0;
    while (l + 1 < levels.size() && (levels[l + 1].error <= allowed || (levels[l + 1].error <= allowed * kCrowdError && levels[l].outcount > crowded)))
        ++l;
    outside = outside && gLevelPixels > 0;
    start = outside ? levels[l].outstart : levels[l].start, count = outside ? levels[l].outcount : levels[l].count;
}
void Apply(const std::vector<SSection> &sections, const float *nearest, const char *outside, bool one, ::NRadEngine::CGMesh &drawn) {
    auto &draws = drawn.drawdatasets;
    for (size_t s = 0; s < sections.size() && s < draws.Used(); ++s) {
        const auto &levels = sections[s].levels;
        if (levels.empty())
            continue;
        unsigned start, count;
        Choose(sections[s], nearest[one ? 0 : s], outside[one ? 0 : s] && Opaque(draws[s].materialtype), start, count);
        gFull.fetch_add(levels[0].count / 3, std::memory_order_relaxed), gDrawn.fetch_add(count / 3, std::memory_order_relaxed);
        if (draws[s].maindraw.drawdata.idxstart == start && draws[s].maindraw.drawdata.idxcount == count)
            continue;
        draws[s].maindraw.drawdata.idxstart = start, draws[s].maindraw.drawdata.idxcount = count;
        for (auto &pass : draws[s].passdraws)
            pass.drawdata.idxstart = start, pass.drawdata.idxcount = count;
    }
}
}  // namespace
void LevelsApply(SLevelSet *set, size_t mesh, ::NRadEngine::CGInstancedMesh &drawn) {
    if (set)
        Apply(set->meshes[mesh], &set->nearest[set->first[mesh]], &set->outside[set->first[mesh]], false, drawn.mesh);
}
void LevelsApply(SLevelSet *set, size_t mesh, const ::NRadEngine::CGMesh &drawn, const float *camera) {
    if (!set || mesh >= set->meshes.size())
        return;
    const auto &sections = set->meshes[mesh];
    const size_t first = set->first[mesh];
    for (size_t s = 0; s < sections.size(); ++s) {
        float d2 = 0;
        for (int d = 0; d < 3; ++d) {
            const float o = fmaxf(0.0f, fmaxf(sections[s].lo[d] - camera[d], camera[d] - sections[s].hi[d]));
            d2 += o * o;
        }
        const float distance = sqrtf(d2) - kEyes;
        set->outside[first + s] = distance > kOutside, set->nearest[first + s] = fmaxf(distance, kNearest);
    }
    Apply(sections, set->nearest.data() + first, set->outside.data() + first, false, const_cast<::NRadEngine::CGMesh &>(drawn));
}
void LevelsApply(SLevelSet *set, size_t mesh, const ::NRadEngine::CGMesh &drawn, float distance, bool mirrored) {
    const char outside = distance - kEyes > kOutside && !mirrored;
    distance = fmaxf(distance - kEyes, kNearest);
    if (set && mesh < set->meshes.size())
        Apply(set->meshes[mesh], &distance, &outside, true, const_cast<::NRadEngine::CGMesh &>(drawn));
}
bool LevelsChoose(const SLevelSet *set, size_t mesh, size_t section, const ::NRadEngine::CGMesh &drawn, float distance, float scale, bool mirrored, unsigned &start, unsigned &count) {
    if (!set || mesh >= set->meshes.size() || section >= set->meshes[mesh].size() || section >= drawn.drawdatasets.Used() || set->meshes[mesh][section].levels.empty())
        return false;
    Choose(set->meshes[mesh][section], fmaxf(distance - kEyes, kNearest) / scale, distance - kEyes > kOutside && !mirrored && Opaque(drawn.drawdatasets[section].materialtype), start, count);
    return true;
}
void LevelsCount(unsigned long long &full, unsigned long long &drawn) { full = gFull.exchange(0), drawn = gDrawn.exchange(0); }
}  // namespace NLeq
