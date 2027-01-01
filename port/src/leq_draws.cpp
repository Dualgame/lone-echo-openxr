// One inventory, then optional query rotation and paired trials. See.
#include "leq_draws.h"
#include "leq_platform.h"
#include "leq_prof.h"
#include <d3d11.h>
#include <algorithm>
#include <array>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <inttypes.h>
#include <map>
#include <mutex>
#include <sstream>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <unistd.h>

namespace NLeq {
std::atomic<bool> gDrawActive, gInventory;
namespace {
using std::string;
using Context = ID3D11DeviceContext;
constexpr unsigned kRows = 4096, kMeshes = 49152, kQueries = 128;
std::mutex gMutex;
std::condition_variable gDone;
struct Mesh {
    const void *main;
    uint64_t resource, name, material;
    unsigned index;
    const char *kind, *lod;
    bool level;
};
std::unordered_map<const void *, Mesh> gMeshes;
unsigned gLostMeshes;

// The checksum is already in the DXBC header. Look for discard at instruction boundaries only.
struct Shader { char hash[33]; int discard, loads; };
const GUID kShader = {0xd03316ca, 0xe30a, 0x4e4a, {0x84, 0x8e, 0xd7, 0xb2, 0x2e, 0x27, 0x69, 0x65}};
Shader Info(ID3D11DeviceChild *obj) {
    Shader s = {"-", obj ? -1 : 0};
    UINT n = sizeof(s);
    if (obj && obj->GetPrivateData(kShader, &n, &s) != S_OK)
        return {"?", -1};
    return s;
}
int Discard(const uint8_t *p, size_t n, int &loads) {
    auto word = [](const uint8_t *b) { uint32_t w; memcpy(&w, b, 4); return w; };
    const unsigned chunks = word(p + 28);
    if (chunks > (n - 32) / 4) return -1;
    for (unsigned i = 0; i < chunks; ++i) {
        size_t off = word(p + 32 + i * 4);
        if (off > n - 16) continue;
        const auto *q = p + off;
        if (memcmp(q, "SHEX", 4) && memcmp(q, "SHDR", 4)) continue;
        size_t size = word(q + 4);
        if (size > n - off - 8 || size < 8 || size % 4) return -1;
        q += 8;
        for (size_t j = 8; j < size;) {
            unsigned token = word(q + j), op = token & 2047;
            if (op == 13) return 1;
            if (op == 45 || op == 165 || op == 167 || op == 226 || op == 227) ++loads;
            size_t words = (token >> 24) & 127;
            if (op == 53 && j + 8 <= size) words = word(q + j + 4);
            if (!words || words > (size - j) / 4) return -1;
            j += 4 * words;
        }
        return 0;
    }
    return -1;
}
template<class T> void Drop(T *&p) { if (p) p->Release(); p = nullptr; }
string Hex(uint64_t h) {
    if (!h) return "-";
    char b[17];
    snprintf(b, sizeof(b), "%016" PRIx64, h);
    return b;
}
string Clean(string s) {
    for (char &c : s)
        if (c <= ' ' || c == '/') c = '_';
    return s.substr(0, 96);
}
struct State {
    unsigned shader = 0, sameShader = 0, srv = 0, sameSrv = 0, cb = 0, sameCb = 0;
    unsigned maps = 0, updates = 0, textures = 0, sameTextures = 0;
    uint64_t mapped = 0, copied = 0;
    void Write(FILE *f) const {
        fprintf(f, "\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%" PRIu64 "\t%u\t%" PRIu64,
                shader, sameShader, srv, sameSrv, cb, sameCb, maps, mapped, updates, copied);
    }
};
struct Stream {
    std::vector<string> stack;
    string pass = "-", pool = "-", marker = "-";
    State state;
    uint64_t material = 0;
    void Names() {
        pass = stack.empty() ? "-" : stack.front();
        pool = "-";
        marker = pass;
        for (const auto &s : stack) {
            auto split = s.find("_-_");
            if (split != string::npos && s.find("Render") == 0)
                pool = s.substr(split + 3);
            else
                marker = s;
        }
    }
};
std::map<Context *, Stream> gStreams;
std::map<std::pair<string,string>, State> gSites;
unsigned gVisibility[4];
struct Row {
    const void *main;
    string pass, marker, pool, mesh, material, level, kind, lod, vs, ps, cs;
    bool skip = false, compute = false, stereo = false, fetch = false, zero = false, small = false;
    uint64_t object = 0;
    int64_t triangles = -1;
};
std::vector<Row> gRows;
std::unordered_map<const void *, unsigned> gIds;
string Id(const void *p) {
    if (!p) return "-";
    return std::to_string(gIds.emplace(p, gIds.size() + 1).first->second);
}
struct Key {
    const void *data, *vs, *ps;
    const char *op;
    unsigned count, instances, z, marker;
    bool operator==(const Key &b) const {
        return data == b.data && vs == b.vs && ps == b.ps && op == b.op && count == b.count &&
               instances == b.instances && z == b.z && marker == b.marker;
    }
};
struct Hash {
    size_t operator()(const Key &k) const {
        return size_t(k.data) ^ (size_t(k.vs) * 17) ^ (size_t(k.ps) * 31) ^ k.count ^ (k.marker * 65537u) ^ k.instances;
    }
};
struct Sequence { std::vector<unsigned> rows; unsigned frame = 0, index = 0; };
std::unordered_map<Key, Sequence, Hash> gIndex;
enum Mode { Idle, InventoryFrame, Statistics, Trial };
Mode gMode;
unsigned gFrame, gBatch, gFirst, gTrial, gLength, gHits, gUnknown, gDropped, gRun;
string gRequest, gReply, gPath, gLabel;
FILE *gFile;
bool gPending;
struct Sample {
    ID3D11Query *stats = nullptr, *occ = nullptr;
    Context *immediate = nullptr;
    unsigned row, frame;
    void Clear() { Drop(stats); Drop(occ); Drop(immediate); }
};
Sample gSamples[kQueries];
bool gCollected;  // no query is waiting

void Snapshot(Context *c, Row &r, const char *op, unsigned count, unsigned instances, unsigned z,
              bool stereo, unsigned dither, Stream &s, uint64_t mat) {
    int depth = -1, equal = -1, blend = -1, discard = -1;
    D3D11_PRIMITIVE_TOPOLOGY topology = D3D11_PRIMITIVE_TOPOLOGY_UNDEFINED;
    string targets, viewports, buffers;
    int loads = -1;
    r.vs = r.ps = r.cs = "-";
    if (r.compute) {
        ID3D11ComputeShader *cs = nullptr;
        c->CSGetShader(&cs, nullptr, nullptr);
        r.cs = Info(cs).hash;
        Drop(cs);
    } else {
        ID3D11VertexShader *vs = nullptr;
        ID3D11PixelShader *ps = nullptr;
        c->VSGetShader(&vs, nullptr, nullptr);
        c->PSGetShader(&ps, nullptr, nullptr);
        auto vertex = Info(vs);
        r.vs = vertex.hash;
        if (vertex.discard >= 0) loads = vertex.loads;
        auto pixel = Info(ps);
        r.ps = pixel.hash;
        discard = pixel.discard;
        Drop(vs); Drop(ps);
        c->IAGetPrimitiveTopology(&topology);
        ID3D11DepthStencilState *ds = nullptr;
        UINT ref;
        c->OMGetDepthStencilState(&ds, &ref);
        D3D11_DEPTH_STENCIL_DESC dd = {};
        if (ds) ds->GetDesc(&dd);
        ID3D11RenderTargetView *rt[8] = {};
        ID3D11DepthStencilView *dv = nullptr;
        c->OMGetRenderTargets(8, rt, &dv);
        depth = dv && (!ds || (dd.DepthEnable && dd.DepthWriteMask));
        equal = dv && ds && dd.DepthEnable && dd.DepthFunc == D3D11_COMPARISON_EQUAL;
        targets = "d" + Id(dv);
        Drop(ds); Drop(dv);
        ID3D11BlendState *bs = nullptr;
        float factor[4];
        c->OMGetBlendState(&bs, factor, &ref);
        D3D11_BLEND_DESC bd = {};
        if (bs) bs->GetDesc(&bd);
        blend = 0;
        for (unsigned i = 0; i < 8; ++i) {
            if (rt[i]) {
                targets += "," + std::to_string(i) + "=" + Id(rt[i]);
                blend |= !!bd.RenderTarget[bd.IndependentBlendEnable ? i : 0].BlendEnable;
            }
            Drop(rt[i]);
        }
        Drop(bs);
        UINT nv = 16;
        D3D11_VIEWPORT vp[16] = {};
        c->RSGetViewports(&nv, vp);
        for (unsigned i = 0; i < nv && i < 16; ++i) {
            char buf[96];
            snprintf(buf, sizeof(buf), "%s%g,%g,%g,%g", i ? "|" : "", vp[i].TopLeftX, vp[i].TopLeftY, vp[i].Width, vp[i].Height);
            viewports += buf;
        }
        ID3D11Buffer *vb[4] = {};
        UINT stride[4] = {}, offset[4] = {};
        c->IAGetVertexBuffers(0, 4, vb, stride, offset);
        for (unsigned i = 0; i < 4; ++i) {
            if (vb[i]) buffers += std::to_string(i) + "=" + Id(vb[i]) + ":" + std::to_string(stride[i]) + ":" + std::to_string(offset[i]) + ",";
            Drop(vb[i]);
        }
    }
    bool indirect = strstr(op, "Indirect");
    bool indexed = strstr(op, "Indexed");
    int64_t tris = -1;
    if (!r.compute && !indirect) {
        if (topology == D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST) tris = int64_t(count / 3) * instances;
        else if (topology == D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP) tris = int64_t(count > 2 ? count - 2 : 0) * instances;
        else if (topology >= 1 && topology <= 3) tris = 0;
    }
    fprintf(gFile, "D\t%zu\t%d\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s",
            gRows.size() - 1, gettid(), op, r.pass.c_str(), r.marker.c_str(), r.pool.c_str(), r.kind.c_str(),
            r.level.c_str(), r.mesh.c_str(), r.lod.c_str(), r.material.c_str(), r.vs.c_str(), r.ps.c_str(), r.cs.c_str(), targets.c_str());
    fprintf(gFile, "\t%s\t%s\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%" PRId64 "\t%d\t%d\t%d\t%d",
            viewports.c_str(), buffers.c_str(), depth, equal, blend, discard, int(topology), indirect ? -1 : int(count),
            indirect ? -1 : int(instances), indirect ? -1 : int(z), tris, indexed, stereo, indirect ? -1 : int(dither), mat && mat == s.material);
    s.state.Write(gFile);
    fputc('\n', gFile);
    r.stereo = stereo;
    r.triangles = tris;
    r.fetch = loads > 0;
    fprintf(gFile, "X\t%zu\t%s\t%d\t%s\t%s\t%u\t%u\t%d\n", gRows.size() - 1, Hex(r.object).c_str(),
            loads, Id(c).c_str(), Id(r.main).c_str(), s.state.textures, s.state.sameTextures, int(c->GetType()));
    s.state = {};
    if (!r.compute) s.material = mat;
}
}  // namespace

void DrawShader(ID3D11DeviceChild *obj, const void *dxbc, uint64_t size) {
    if (!obj || size < 32 || memcmp(dxbc, "DXBC", 4)) return;
    const auto *p = static_cast<const uint8_t *>(dxbc);
    Shader s = {};
    for (unsigned i = 0; i < 16; ++i) snprintf(s.hash + 2 * i, 3, "%02x", p[i + 4]);
    s.discard = Discard(p, size, s.loads);
    obj->SetPrivateData(kShader, sizeof(s), &s);
}
void DrawMesh(const void *draw, const void *main, uint64_t resource, uint64_t name, unsigned index,
              uint64_t material, const char *kind, const char *lod, bool level) {
    std::lock_guard<std::mutex> lock(gMutex);
    if (gMeshes.size() < kMeshes) gMeshes[draw] = {main, resource, name, material, index, kind, lod, level};
    else ++gLostMeshes;
}
void DrawForget(const void *draw) {
    std::lock_guard<std::mutex> lock(gMutex);
    gMeshes.erase(draw);
}
void DrawVisibility(unsigned total, unsigned inView, unsigned visible, unsigned kept) {
    std::lock_guard<std::mutex> lock(gMutex);
    gVisibility[0] += total; gVisibility[1] += inView; gVisibility[2] += visible; gVisibility[3] += kept;
}
void DrawMarker(Context *c, const char *name) {
    std::lock_guard<std::mutex> lock(gMutex);
    auto &s = gStreams[c];
    auto previous = s.pass;
    if (name) s.stack.push_back(Clean(name));
    else if (!s.stack.empty()) s.stack.pop_back();
    s.Names();
    if (s.pass != previous) s.state = {};
}

namespace {
void Measure(Context *c, unsigned row, bool compute, SDrawCall &call) {
    for (auto &q : gSamples) {
        if (q.immediate) continue;
        ID3D11Device *dev = nullptr;
        c->GetDevice(&dev);
        D3D11_QUERY_DESC stats = {D3D11_QUERY_PIPELINE_STATISTICS, 0}, occ = {D3D11_QUERY_OCCLUSION, 0};
        bool ok = SUCCEEDED(dev->CreateQuery(&stats, &q.stats)) &&
                  (compute || SUCCEEDED(dev->CreateQuery(&occ, &q.occ)));
        if (ok) dev->GetImmediateContext(&q.immediate);
        Drop(dev);
        if (!ok) { q.Clear(); return; }
        q.row = row;
        q.frame = gFrame;
        c->Begin(q.stats);
        if (q.occ) c->Begin(q.occ);
        call.context = c;
        call.query = &q;
        return;
    }
}
bool Collect() {
    bool busy = false;
    for (auto &q : gSamples) {
        if (!q.immediate) continue;
        if (gFrame - q.frame < 2) {  // may still be recorded
            busy = true;
            continue;
        }
        D3D11_QUERY_DATA_PIPELINE_STATISTICS data = {};
        uint64_t samples = 0;
        const auto flags = D3D11_ASYNC_GETDATA_DONOTFLUSH;
        auto a = q.immediate->GetData(q.stats, &data, sizeof(data), flags);
        auto b = q.occ ? q.immediate->GetData(q.occ, &samples, sizeof(samples), flags) : S_OK;
        if (a == S_OK && b == S_OK) {
            auto &r = gRows[q.row];
            if (r.pool == "Forward_Opaques" && r.triangles > 0) {
                r.zero = samples == 0;
                r.small = samples < uint64_t(r.triangles);
            }
            fprintf(gFile, "Q\t%u\t%u\t%" PRIu64 "\t%" PRIu64 "\t%" PRIu64 "\t%" PRIu64 "\t%" PRId64 "\t%" PRIu64 "\n",
                    q.row, q.frame, uint64_t(data.IAVertices), uint64_t(data.IAPrimitives), uint64_t(data.VSInvocations),
                    uint64_t(data.PSInvocations), q.occ ? int64_t(samples) : -1, uint64_t(data.CSInvocations));
        } else if ((a == S_FALSE || b == S_FALSE) && gFrame - q.frame < 16) {
            busy = true;
            continue;
        }
        q.Clear();
    }
    return busy;
}
}  // namespace

bool SDrawCall::Begin(Context *c, const char *op, unsigned count, unsigned instances, unsigned z, const void *data,
                      bool stereo, unsigned dither, uint64_t material, ID3D11DeviceChild *vs, ID3D11DeviceChild *ps) {
    std::lock_guard<std::mutex> lock(gMutex);
    if (gMode == Idle) return false;
    Stream &s = gStreams[c];
    bool compute = !strncmp(op, "Dispatch", 8);
    // Render order can change among equal sort keys. Match the draw and its occurrence in this pool, never a global ordinal.
    Key k = {data, vs, ps, op, count, instances, z, ProfName((s.pass + "/" + s.marker + "/" + s.pool).c_str())};
    if (gMode != InventoryFrame) {
        auto it = gIndex.find(k);
        if (it == gIndex.end()) { ++gUnknown; return false; }
        auto &seq = it->second;
        if (seq.frame != gFrame) seq.frame = gFrame, seq.index = 0;
        if (seq.index >= seq.rows.size()) { ++gUnknown; return false; }
        unsigned id = seq.rows[seq.index++];
        if (gMode == Statistics && id >= gFirst && id < gFirst + gBatch) Measure(c, id, compute, *this);
        if (gMode == Trial && gRows[id].skip) {
            ++gHits;
            return gTrial % 2;
        }
        return false;
    }
    if (gRows.size() == kRows) { ++gDropped; return false; }
    gIndex[k].rows.push_back(gRows.size());
    auto &r = gRows.emplace_back();
    r.pass = s.pass; r.marker = s.marker; r.pool = s.pool;
    r.compute = compute;
    r.mesh = r.level = r.lod = "-";
    r.kind = compute ? "compute" : data ? "effect" : "raw";
    auto it = gMeshes.find(data);
    if (it != gMeshes.end()) {
        const auto &m = it->second;
        r.main = m.main;
        r.object = m.name;
        r.mesh = Hex(m.resource) + ":" + std::to_string(m.index);
        r.level = m.level ? Hex(m.resource) : "-";
        r.kind = m.kind; r.lod = m.lod;
        if (m.material) material = m.material;
    }
    if (!compute) {
        const auto label = s.pass + "/" + s.marker + "/" + s.pool;
        if (label.find("Particle") != string::npos || label.find("particle") != string::npos) r.kind = "particle";
        if (label.find("UI") != string::npos || label.find("Gui") != string::npos) r.kind = "ui";
    }
    r.material = Hex(material);
    Snapshot(c, r, op, count, instances, z, stereo, dither, s, material);
    return false;
}
void SDrawCall::End() {
    auto *q = static_cast<Sample *>(query);
    if (q->occ) context->End(q->occ);
    context->End(q->stats);
}

namespace {
void Finish(const string &reply) {
    gInventory = false;
    gDrawActive = false;
    gMode = Idle;
    bool failed = gFile && ferror(gFile);
    if (gFile && fclose(gFile)) failed = true;
    gFile = nullptr;
    gReply = failed ? "error writing capture" : reply;
    gPending = false;
    gDone.notify_all();
}
bool Matches(const Row &r, const string &axis, const string &value) {
    if (axis == "work") {
        if (value == "zero") return r.zero;
        if (value == "small") return r.small;
        if (value == "fetch") return r.fetch;
        if (value == "stereo") return r.stereo;
    }
    if (axis == "pass") return r.pass == value;
    if (axis == "marker") return r.marker == value;
    if (axis == "pool") return r.pool == value;
    if (axis == "kind") return r.kind == value;
    if (axis == "mesh") return r.mesh == value;
    if (axis == "object") return !r.mesh.compare(0, value.size() + 1, value + ":");
    if (axis == "material") return r.material == value;
    if (axis == "level") return r.level == value;
    if (axis == "shader") return r.ps == value || r.vs == value;
    if (axis == "lod") return r.kind == "static" && r.lod == value;
    return false;
}
void Start() {
    std::istringstream input(gRequest);
    string verb, name, axis, value, extra;
    input >> verb >> name;
    gRun = Prof();
    gUnknown = gHits = 0;
    if (verb == "draws") {
        gBatch = 0;
        if (name.empty() || name.size() > 60 || name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_") != string::npos ||
            (!(input >> std::ws).eof() && (!(input >> gBatch) || gBatch > 32 || input >> extra)))
            return Finish("error draws NAME [queries per frame, 0..32]");
        gPath = string(DataRoot()) + "/" + name + ".leqdraw";
        gFile = fopen(gPath.c_str(), "we");
        if (!gFile) return Finish("error cannot create inventory");
        fprintf(gFile, "LEQDRAW1\t%u\t%u\n", gFrame, gBatch);
        gRows.clear(); gIndex.clear(); gIds.clear(); gSites.clear();
        std::fill_n(gVisibility, 4, 0);
        gDropped = 0;
        gMode = InventoryFrame;
        gInventory = true;
    } else {
        if ((name != "paired" && name != "only") || !(input >> axis >> value >> gLength) || input >> extra ||
            value == "-" || value == "?" || !gLength || gLength > 180)
            return Finish("error skip paired|only AXIS VALUE PAIRS");
        if (gRows.empty() || !Prof()) return Finish("error need draws and full prof start first");
        std::unordered_set<const void *> families;
        unsigned selected = 0;
        for (auto &r : gRows) {
            r.skip = !r.compute && Matches(r, axis, value);
            if (r.skip && r.main) families.insert(r.main);
        }
        for (auto &r : gRows) {
            if (name == "paired" && r.main && families.count(r.main)) r.skip = true;
            selected += r.skip;
        }
        if (!selected && axis != "noise") return Finish("error empty cohort");
        gFile = fopen(gPath.c_str(), "ae");
        if (!gFile) return Finish("error cannot append trial");
        gLabel = name + "/" + axis + "/" + value;
        fprintf(gFile, "T\t%s\t%u\t%u\n", gLabel.c_str(), selected, gLength);
        gMode = Trial;
        gTrial = 0;
    }
    gStreams.clear();
    gDrawActive = true;
}
}  // namespace

void DrawCollect() {  // on the render thread: DXVK does not guard the immediate context
    if (!Drawing()) return;
    std::lock_guard<std::mutex> lock(gMutex);
    if (gMode == Statistics) gCollected = !Collect();
}
void DrawFrame(unsigned number) {
    std::lock_guard<std::mutex> lock(gMutex);
    if (!gPending) return;
    if (gMode == Idle) {
        gFrame = number;
        return Start();
    }
    if (gMode == Trial) {
        if (gRun != Prof()) return Finish("error profiler stopped");
        fprintf(gFile, "F\t%u\t%u\t%u\t%u\n", gFrame, gTrial, gHits, gUnknown);
        if (++gTrial >= gLength * 2) return Finish("ok " + gLabel);
    } else if (gMode == InventoryFrame) {
        gInventory = false;
        for (auto &site : gSites) {
            fprintf(gFile, "S\t%s\t%s", site.first.first.c_str(), site.first.second.c_str());
            site.second.Write(gFile);
            fputc('\n', gFile);
        }
        fprintf(gFile, "V\t%u\t%u\t%u\t%u\n", gVisibility[0], gVisibility[1], gVisibility[2], gVisibility[3]);
        fprintf(gFile, "I\t%zu\t%u\t%u\n", gRows.size(), gDropped, gLostMeshes);
        fflush(gFile);
        gMode = Statistics;
        gCollected = false;
        gFirst = 0;
    } else {
        gFirst += gBatch;
        if (gCollected && gFirst >= gRows.size() + 3 * gBatch) gBatch = 0;
    }
    if (gMode == Statistics && !gBatch) {
        fprintf(gFile, "E\t%u\n", number);
        return Finish("ok " + std::to_string(gRows.size()) + " submissions " + gPath);
    }
    gFrame = number;
    gStreams.clear();
    gHits = gUnknown = 0;
}
std::string DrawCommand(const std::string &line) {
    std::unique_lock<std::mutex> lock(gMutex);
    if (gPending) return "error busy";
    gRequest = line;
    gPending = true;
    if (!gDone.wait_for(lock, std::chrono::seconds(24), [] { return !gPending; }))
        return "error still collecting";
    return gReply;
}

namespace {
thread_local Context *tMap;
State &Site(Context *c, const char *name) { return gSites[{gStreams[c].pass, name}]; }
template<class T> unsigned Same(T **old, unsigned count, T *const *next) {
    unsigned same = 0;
    for (unsigned i = 0; i < count; ++i) {
        same += old[i] == (next ? next[i] : nullptr);
        Drop(old[i]);
    }
    return same;
}
}
void DrawMap(Context *c, ID3D11Buffer *buffer) {
    D3D11_BUFFER_DESC desc = {};
    buffer->GetDesc(&desc);
    std::lock_guard<std::mutex> lock(gMutex);
    tMap = c;
    for (State *s : {&Site(c, "cgbuffer_win7.cpp:CGBuffer::Map"), &gStreams[c].state}) {
        ++s->maps;
        s->mapped += desc.ByteWidth;
    }
}
void DrawUpdate(uint64_t bytes) {
    std::lock_guard<std::mutex> lock(gMutex);
    for (State *s : {&Site(tMap, "cgbuffer.h:CGBuffer::MapAndSetData"), &gStreams[tMap].state}) {
        ++s->updates;
        s->copied += bytes;
    }
}
void DrawBind(Context *c, const char *site, const char *stage, ID3D11DeviceChild *next) {
    ID3D11DeviceChild *before = nullptr;
#define READ_SHADER(S, T) if (*stage == #S[0]) { ID3D11##T##Shader *p = nullptr; c->S##SGetShader(&p, nullptr, nullptr); before = p; }
    READ_SHADER(V, Vertex)
    READ_SHADER(P, Pixel)
    READ_SHADER(G, Geometry)
    READ_SHADER(H, Hull)
    READ_SHADER(D, Domain)
    READ_SHADER(C, Compute)
#undef READ_SHADER
    std::lock_guard<std::mutex> lock(gMutex);
    for (State *s : {&Site(c, site), &gStreams[c].state}) {
        ++s->shader;
        s->sameShader += before == next;
    }
    Drop(before);
}
#define READ_SLOTS(F) switch (*stage) { \
    case 'V': c->VS##F(start, count, old); break; \
    case 'P': c->PS##F(start, count, old); break; \
    case 'H': c->HS##F(start, count, old); break; \
    case 'D': c->DS##F(start, count, old); break; \
    case 'G': c->GS##F(start, count, old); break; \
    case 'C': c->CS##F(start, count, old); break; }
void DrawBind(Context *c, const char *site, const char *stage, unsigned start, unsigned count, ID3D11ShaderResourceView *const *next) {
    ID3D11ShaderResourceView *old[128] = {};
    if (count > 128 || start > 128 - count) return;
    READ_SLOTS(GetShaderResources)
    unsigned textures = 0, sameTextures = 0;
    for (unsigned i = 0; next && i < count; ++i) {
        if (!next[i]) continue;
        D3D11_SHADER_RESOURCE_VIEW_DESC desc = {};
        next[i]->GetDesc(&desc);
        if (desc.ViewDimension != D3D11_SRV_DIMENSION_BUFFER && desc.ViewDimension != D3D11_SRV_DIMENSION_BUFFEREX) {
            ++textures;
            sameTextures += next[i] == old[i];
        }
    }
    unsigned same = Same(old, count, next);
    std::lock_guard<std::mutex> lock(gMutex);
    for (State *s : {&Site(c, site), &gStreams[c].state}) {
        s->textures += textures;
        s->sameTextures += sameTextures;
        s->srv += count;
        s->sameSrv += same;
    }
}
void DrawBind(Context *c, const char *site, const char *stage, unsigned start, unsigned count, ID3D11Buffer *const *next) {
    ID3D11Buffer *old[14] = {};
    if (count > 14 || start > 14 - count) return;
    READ_SLOTS(GetConstantBuffers)
    unsigned same = Same(old, count, next);
    std::lock_guard<std::mutex> lock(gMutex);
    for (State *s : {&Site(c, site), &gStreams[c].state}) {
        s->cb += count;
        s->sameCb += same;
    }
}
#undef READ_SLOTS
}  // namespace NLeq
