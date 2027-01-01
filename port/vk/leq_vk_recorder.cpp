#include "leq_vk_recorder.h"

#include <algorithm>
#include <map>
#include <string>
#include <string.h>
#include <atomic>
#include <thread>
#include <vector>
#include <stdio.h>
#include <chrono>
#include "leq_platform.h"

#ifdef _WIN32
#define LEQ_CLOEXEC(mode) mode
#else
#define LEQ_CLOEXEC(mode) mode "e"
#endif

namespace NLeqVk {
namespace {
std::string CacheFile() { return std::string(NLeq::DataRoot()) + "/pipelines.vkcache"; }
CPipelines &Pipelines() {
    static CPipelines p(Device(), [] {
        std::vector<char> saved;
        if (FILE *f = fopen(CacheFile().c_str(), LEQ_CLOEXEC("rb"))) {
            fseek(f, 0, SEEK_END);
            saved.resize(std::max(ftell(f), 0l));
            rewind(f);
            saved.resize(fread(saved.data(), 1, saved.size(), f));
            fclose(f);
        }
        NLeq::Log("vk: %zu kB of saved pipelines", saved.size() >> 10);
        return saved;
    }());
    return p;
}
double gPipelineTime;
size_t gMade, gSaved;
int gQuiet;
// Each frame. The game is stopped from outside, never at an end of its own: writes the cache as soon as no new pipeline came for two seconds
void KeepPipelines() {
    static size_t before;
    gQuiet = gMade == before ? gQuiet + 1 : 0;
    before = gMade;
    if (gQuiet < 144 || gMade == gSaved)
        return;
    static std::atomic<bool> busy;
    if (busy.exchange(true))
        return;
    gSaved = gMade;
    NLeq::Log("vk: %zu pipelines, %.0f ms in all; saving", gMade, gPipelineTime);
    std::thread([] {
        const std::vector<char> data = Pipelines().Save();
        const std::string path = CacheFile(), part = path + ".part";
        if (FILE *f = fopen(part.c_str(), LEQ_CLOEXEC("wb"))) {
            const bool ok = fwrite(data.data(), 1, data.size(), f) == data.size();
            if (!fclose(f) && ok)
#ifdef _WIN32
                remove(path.c_str()),  // rename does not replace a file there
#endif
                rename(part.c_str(), path.c_str());
        }
        busy = false;
    }).detach();
}
double Now() {
    return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now().time_since_epoch()).count();
}
VkSampler AnySampler() {
    static const VkSampler s = [] {
        VkSamplerCreateInfo i = {VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO};
        i.magFilter = i.minFilter = VK_FILTER_LINEAR;
        i.maxLod = VK_LOD_CLAMP_NONE;
        return CreateSampler(i);
    }();
    return s;
}
bool HasStencil(const SImage *i) { return i->aspect & VK_IMAGE_ASPECT_STENCIL_BIT; }
}

CRecorder &Recorder() {
    static CRecorder r;
    return r;
}

// ---- the frame

VkCommandBuffer CRecorder::Open() {
    const VkCommandBuffer cmd = Commands();
    if (frame != FrameNumber()) {
        frame = FrameNumber();
        KeepPipelines();
        last = counts, counts = {};
        rendering = false;
        for (auto &point : bound)
            for (SBound &b : point)
                b.infos.clear(), b.set = VK_NULL_HANDLE, b.layout = VK_NULL_HANDLE;
        SPools &p = pools[frame % 2];
        for (VkDescriptorPool pool : p.all)
            vkResetDescriptorPool(Device().device, pool, 0);
        p.current = 0;
    }
    return cmd;
}

VkCommandBuffer CRecorder::Outside() {
    const VkCommandBuffer cmd = Open();
    Flush();
    End();
    return cmd;
}
void CRecorder::Finish() {
    Flush();
    End();
    if (writes)
        Barrier();
}

void CRecorder::Barrier() {
    End();
    VkMemoryBarrier2 mb = {VK_STRUCTURE_TYPE_MEMORY_BARRIER_2, nullptr, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_ACCESS_2_MEMORY_WRITE_BIT,
                           VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT | VK_PIPELINE_STAGE_2_HOST_BIT, VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT | VK_ACCESS_2_HOST_READ_BIT};
    VkDependencyInfo di = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    di.memoryBarrierCount = 1, di.pMemoryBarriers = &mb;
    vkCmdPipelineBarrier2(Open(), &di);
    writes = inPass = false;
    ++counts.barriers;
}
void CRecorder::Need(SImage *i, VkImageLayout to) {
    if (i->layout == to)
        return;
    End();
    ImageBarrier(Open(), i->image, i->layout, to, i->aspect);
    i->layout = to;
    ++counts.barriers;
}

void CRecorder::ClearState() {
    Flush();
    End();
    memset(stages, 0, sizeof(stages));
    memset(vertex, 0, sizeof(vertex));
    memset(targets, 0, sizeof(targets));
    index = {}, depth = nullptr, layout = nullptr, blend = nullptr, depthState = nullptr, raster = nullptr, stencilRef = patch = 0;
    topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    factor[0] = factor[1] = factor[2] = factor[3] = 1;
}

void CRecorder::IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY t) {
    patch = t >= 33 && t <= 64 ? t - 32 : 0;
    topology = patch ? VK_PRIMITIVE_TOPOLOGY_PATCH_LIST : t == 1 ? VK_PRIMITIVE_TOPOLOGY_POINT_LIST : t == 2 ? VK_PRIMITIVE_TOPOLOGY_LINE_LIST : t == 3 ? VK_PRIMITIVE_TOPOLOGY_LINE_STRIP
                     : t == 5 ? VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP : VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
}
void CRecorder::RSSetScissorRects(UINT, const D3D11_RECT *r) {
    const int32_t x = std::max<int32_t>(r->left, 0), y = std::max<int32_t>(r->top, 0);
    scissor = {{x, y}, {(uint32_t)std::max<int32_t>(r->right - x, 0), (uint32_t)std::max<int32_t>(r->bottom - y, 0)}};
}

// ---- targets

VkImageLayout CRecorder::DepthLayout() const {
    const bool stencil = depth->readStencil || !HasStencil(depth->image);
    if (depth->readDepth)
        return stencil ? VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL : VK_IMAGE_LAYOUT_DEPTH_READ_ONLY_STENCIL_ATTACHMENT_OPTIMAL;
    return depth->readStencil ? VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_STENCIL_READ_ONLY_OPTIMAL : VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
}

void CRecorder::Begin() {
    if (rendering)
        return;
    for (SView *t : targets)
        if (t)
            Need(t->image, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL);
    if (depth)
        Need(depth->image, DepthLayout());
    // Two passes on the same target: the second one waits for the first
    const VkPipelineStageFlags2 stages = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT | VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT;
    const VkAccessFlags2 wrote = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
    VkMemoryBarrier2 mb = {VK_STRUCTURE_TYPE_MEMORY_BARRIER_2, nullptr, stages, wrote, stages, wrote | VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_READ_BIT};
    VkDependencyInfo di = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    di.memoryBarrierCount = 1, di.pMemoryBarriers = &mb;
    vkCmdPipelineBarrier2(Open(), &di);
    VkRenderingAttachmentInfo color[8], d = {VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO}, s = d;
    VkRenderingInfo ri = {VK_STRUCTURE_TYPE_RENDERING_INFO};
    ri.layerCount = ~0u;
    VkExtent2D size = {~0u, ~0u};
    auto take = [&](const SView *v) {
        size.width = std::min(size.width, v->image->size.width), size.height = std::min(size.height, v->image->size.height);
        ri.layerCount = std::min(ri.layerCount, v->layers);
    };
    for (uint32_t i = 0; i < 8; ++i) {
        color[i] = {VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
        if (!targets[i])
            continue;
        take(targets[i]);
        color[i].imageView = targets[i]->view, color[i].imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        color[i].loadOp = clearColors & 1u << i ? VK_ATTACHMENT_LOAD_OP_CLEAR : VK_ATTACHMENT_LOAD_OP_LOAD;
        color[i].storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        color[i].clearValue = clears[i];
        ri.colorAttachmentCount = i + 1;
    }
    if (depth) {
        take(depth);
        d.imageView = depth->view, d.imageLayout = depth->image->layout;
        d.loadOp = clearDepth ? VK_ATTACHMENT_LOAD_OP_CLEAR : VK_ATTACHMENT_LOAD_OP_LOAD;
        d.storeOp = depth->readDepth ? VK_ATTACHMENT_STORE_OP_NONE : VK_ATTACHMENT_STORE_OP_STORE;
        d.clearValue = clears[8];
        s = d;
        s.loadOp = clearStencil ? VK_ATTACHMENT_LOAD_OP_CLEAR : VK_ATTACHMENT_LOAD_OP_LOAD;
        s.storeOp = depth->readStencil ? VK_ATTACHMENT_STORE_OP_NONE : VK_ATTACHMENT_STORE_OP_STORE;
        ri.pDepthAttachment = &d;
        if (HasStencil(depth->image))
            ri.pStencilAttachment = &s;
    }
    if (size.width == ~0u)  // nothing bound: only the shader writes
        size = {std::max(1u, scissor.offset.x + scissor.extent.width), std::max(1u, scissor.offset.y + scissor.extent.height)}, ri.layerCount = 1;
    ri.renderArea.extent = size;
    ri.pColorAttachments = color;
    vkCmdBeginRendering(Open(), &ri);
    rendering = true;
    clearColors = 0, clearDepth = clearStencil = false;
    ++counts.passes;
}
void CRecorder::End() {
    if (rendering)
        vkCmdEndRendering(Open());
    rendering = false;
}
void CRecorder::Flush() {
    if (clearColors || clearDepth || clearStencil)
        Begin();
}
void CRecorder::SetTargets(UINT n, SView *const *r, SView *d) {
    SView *want[8] = {};
    for (UINT i = 0; i < n && r; ++i)
        want[i] = r[i];
    if (!memcmp(want, targets, sizeof(want)) && d == depth)
        return;
    Flush();
    End();
    memcpy(targets, want, sizeof(want));
    depth = d;
}
void CRecorder::SetWritten(EStage s, UINT start, UINT n, SView *const *v, const UINT *initial) {
    for (UINT i = 0; i < n && start + i < 16; ++i) {
        SView *const view = v ? v[i] : nullptr;
        stages[s].written[start + i] = view;
        if (view && view->counter && initial && initial[i] != ~0u) {
            const VkCommandBuffer cmd = Open();
            End();
            Barrier();  // whoever still counts
            const SMemory &m = view->counter->Memory();
            vkCmdFillBuffer(cmd, m.buffer, m.offset, 4, initial[i]);
            writes = true;
        }
    }
}

void CRecorder::ClearColor(SView *v, const float c[4]) {
    if (!v)
        return;
    VkClearValue value;
    memcpy(value.color.float32, c, 16);
    for (uint32_t i = 0; i < 8; ++i)
        if (targets[i] == v) {
            End();  // the next pass begins with it
            clears[i] = value, clearColors |= 1u << i;
            return;
        }
    SView *const keep[8] = {targets[0], targets[1], targets[2], targets[3], targets[4], targets[5], targets[6], targets[7]}, *const keepDepth = depth;
    SetTargets(1, &v, nullptr);
    clears[0] = value, clearColors = 1;
    SetTargets(8, keep, const_cast<SView *>(keepDepth));
}
void CRecorder::ClearDepth(SView *v, bool d, bool s, float value, uint8_t stencil) {
    if (!v)
        return;
    SView *const keep[8] = {targets[0], targets[1], targets[2], targets[3], targets[4], targets[5], targets[6], targets[7]}, *const keepDepth = depth;
    const bool other = v != depth;
    if (other)
        SetTargets(0, nullptr, v);
    End();
    if (d)
        clears[8].depthStencil.depth = value;
    if (s)
        clears[8].depthStencil.stencil = stencil;
    clearDepth |= d, clearStencil |= s && HasStencil(v->image);
    if (other)
        SetTargets(8, keep, const_cast<SView *>(keepDepth));
}
void CRecorder::ClearWritten(SView *v, const UINT c[4]) {
    if (!v)
        return;
    const VkCommandBuffer cmd = Open();
    End();
    if (writes)
        Barrier();
    if (v->buffer) {
        const SMemory &m = v->buffer->Memory();
        vkCmdFillBuffer(cmd, m.buffer, m.offset + v->offset, v->range & ~3u, c[0]);
    } else {
        Need(v->image, VK_IMAGE_LAYOUT_GENERAL);
        VkClearColorValue value;
        memcpy(value.uint32, c, 16);
        const VkImageSubresourceRange all = {v->aspect, 0, 1, v->layer, v->layers};
        vkCmdClearColorImage(cmd, v->image->image, VK_IMAGE_LAYOUT_GENERAL, &value, 1, &all);
    }
    writes = true;
}

// ---- bindings

VkDescriptorSet CRecorder::Allocate(VkDescriptorSetLayout l) {
    SPools &p = pools[frame % 2];
    for (int round = 0; round < 2; ++round) {
        if (p.current == p.all.size()) {
            const VkDescriptorPoolSize sizes[] = {{VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC, 8192}, {VK_DESCRIPTOR_TYPE_SAMPLER, 8192}, {VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, 16384},
                                                  {VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER, 2048}, {VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER, 1024}, {VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 8192},
                                                  {VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1024}};
            VkDescriptorPoolCreateInfo ci = {VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO, nullptr, 0, 2048, 7, sizes};
            VkDescriptorPool pool = VK_NULL_HANDLE;
            if (vkCreateDescriptorPool(Device().device, &ci, nullptr, &pool))
                return VK_NULL_HANDLE;
            p.all.push_back(pool);
        }
        VkDescriptorSetAllocateInfo ai = {VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO, nullptr, p.all[p.current], 1, &l};
        VkDescriptorSet set = VK_NULL_HANDLE;
        if (!vkAllocateDescriptorSets(Device().device, &ai, &set))
            return ++counts.sets, set;
        ++p.current;
    }
    return VK_NULL_HANDLE;
}

// Reads what is bound into b.next and b.offsets, and brings the images into the layout the shader needs. wrote: the shader writes something
bool CRecorder::Gather(EStage s, const SShader &shader, SBound &b, bool &wrote) {
    const SStage &st = stages[s];
    b.next.clear(), b.offsets.clear();
    for (const SBinding &bind : shader.bindings)
        for (uint32_t k = 0; k < bind.count; ++k) {
            const uint32_t slot = bind.binding + k;
            SInfo info;
            memset(&info, 0, sizeof(info));
            info.buffer.range = VK_WHOLE_SIZE;
            wrote |= bind.written;
            if (slot < kBindSampler) {  // constants: the size of the engine's buffer, so that a read behind it gives 0
                uint32_t offset = 0;
                if (const SBuffer *c = st.constants[slot]) {
                    const SMemory &m = c->Memory();
                    info.buffer.buffer = m.buffer, info.buffer.range = std::min(c->size, Device().properties.limits.maxUniformBufferRange);
                    offset = (uint32_t)m.offset;
                }
                b.offsets.push_back(offset);
            } else if (slot < kBindView) {
                const SSampler *sampler = st.samplers[slot - kBindSampler];
                info.image.sampler = sampler && sampler->sampler ? sampler->sampler : AnySampler();
            } else {
                SView *v = slot < kBindUav ? st.views[slot - kBindView] : slot < kBindCounter ? st.written[(slot - kBindUav) & 15] : st.written[(slot - kBindCounter) & 15];
                const bool image = bind.type == VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE || bind.type == VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
                if (v && slot >= kBindCounter) {
                    if (const SBuffer *c = v->counter)
                        info.buffer = {c->Memory().buffer, c->Memory().offset, 4};
                } else if (v && image && v->image) {
                    bool use = bind.many == (v->image->samples > VK_SAMPLE_COUNT_1_BIT);  // Vulkan has no view of the other kind: then nothing is bound, and reads give 0
                    if (s != eCS)
                        for (const SView *t : targets)
                            use &= !t || t->image != v->image;  // D3D11 takes an input away that is a target as well
                    if (s != eCS && depth && depth->image == v->image) {
                        use &= v->aspect == VK_IMAGE_ASPECT_STENCIL_BIT ? depth->readStencil : depth->readDepth;
                        if (use)
                            Need(v->image, DepthLayout());  // before the descriptor takes it
                    } else if (use)
                        Need(v->image, bind.type == VK_DESCRIPTOR_TYPE_STORAGE_IMAGE ? VK_IMAGE_LAYOUT_GENERAL : VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
                    if (use)
                        info.image.imageView = v->view, info.image.imageLayout = v->image->layout;
                } else if (v && !image && v->buffer) {
                    if (bind.type == VK_DESCRIPTOR_TYPE_STORAGE_BUFFER) {
                        const SMemory &m = v->buffer->Memory();
                        info.buffer = {m.buffer, m.offset + v->offset, v->range};
                    } else if (v->format)
                        info.texels = v->Texels();
                }
                if (image && !info.image.imageView)
                    info.image.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
            }
            b.next.push_back(info);
        }
    return true;
}

bool CRecorder::Bind(EStage, const SShader &shader, SBound &b, const SPipe &p, uint32_t set, VkPipelineBindPoint point) {
    if (shader.bindings.empty())
        return true;
    if (!b.set || b.layout != p.sets[set] || b.next.size() != b.infos.size() || memcmp(b.next.data(), b.infos.data(), b.next.size() * sizeof(SInfo))) {
        b.set = Allocate(p.sets[set]);
        if (!b.set)
            return false;
        b.layout = p.sets[set];
        b.infos.swap(b.next);
        static std::vector<VkWriteDescriptorSet> w;
        w.clear();
        size_t i = 0;
        for (const SBinding &bind : shader.bindings)
            for (uint32_t k = 0; k < bind.count; ++k, ++i)
                w.push_back({VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, nullptr, b.set, bind.binding, k, 1, bind.type, &b.infos[i].image, &b.infos[i].buffer, &b.infos[i].texels});
        vkUpdateDescriptorSets(Device().device, (uint32_t)w.size(), w.data(), 0, nullptr);
    }
    vkCmdBindDescriptorSets(Open(), point, p.layout, set, 1, &b.set, (uint32_t)b.offsets.size(), b.offsets.data());
    return true;
}

// ---- pipelines

const SShader *CRecorder::Pick(EStage s, bool dual) {
    SProgram *program = stages[s].program;
    if (!program)
        return nullptr;
    if (dual)
        return program->Dual();
    if (gManySamples)
        if (const SShader *many = program->Many())
            for (const SBinding &b : many->bindings)
                if (b.many) {
                    const SView *v = stages[s].views[b.binding - kBindView];
                    if (v && v->image && v->image->samples > VK_SAMPLE_COUNT_1_BIT)
                        return many;
                }
    return program->Get();
}

const CRecorder::SPipe *CRecorder::Graphics(const SShader *const *shaders, size_t n) {
    SGraphicsState s;
    memset((void *)&s, 0, sizeof(s));
    s.front = VK_FRONT_FACE_COUNTER_CLOCKWISE, s.samples = VK_SAMPLE_COUNT_1_BIT, s.compare = VK_COMPARE_OP_LESS_OR_EQUAL;
    static const SBlend kOpaque = [] {
        SBlend b;
        for (auto &t : b.targets)
            t.colorWriteMask = 15;
        return b;
    }();
    const SBlend &bl = blend ? *blend : kOpaque;
    for (uint32_t i = 0; i < 8; ++i)
        if (targets[i])
            s.color[i] = targets[i]->format, s.blend[i] = bl.targets[i], s.colors = i + 1, s.samples = targets[i]->image->samples;
    if (depth)
        s.depth = depth->format, s.samples = depth->image->samples;
    const SShader *vs = shaders[0];
    if (layout)
        for (uint32_t i = 0; i < layout->count; ++i)
            if (vs->inputs & 1u << layout->attributes[i].location)
                s.attributes[s.attributeCount++] = layout->attributes[i];
    s.instanced = layout ? layout->instanced : 0;
    s.topology = patch ? VK_PRIMITIVE_TOPOLOGY_PATCH_LIST : topology == VK_PRIMITIVE_TOPOLOGY_POINT_LIST ? topology : topology <= VK_PRIMITIVE_TOPOLOGY_LINE_STRIP ? VK_PRIMITIVE_TOPOLOGY_LINE_LIST
                                                                                                                                                                : VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST;
    s.patch = patch;
    s.depthClamp = raster && raster->clamp;

    std::string key((const char *)&s, sizeof(s));
    key.append((const char *)shaders, n * sizeof(*shaders));
    static std::map<std::string, SPipe> all;
    const auto found = all.find(key);
    if (found != all.end())
        return found->second.pipeline ? &found->second : nullptr;
    SPipe &p = all[key];
    const double t = Now();
    const VkResult r = Pipelines().Graphics(shaders, n, s, &p.pipeline);
    p.layout = Pipelines().Layout(shaders, n);
    for (uint32_t i = 0; i < kSets; ++i)
        p.sets[i] = Pipelines().SetLayout(shaders, n, i);
    ++counts.pipelines, ++gMade, gPipelineTime += Now() - t;
    if (r)
        NLeq::Log("[ERROR] vk: pipeline %zu: %d", all.size(), r), p.pipeline = VK_NULL_HANDLE;
    else if (all.size() % 16 == 1)
        NLeq::Log("vk: pipeline %zu, %.0f ms", all.size(), Now() - t);
    return r ? nullptr : &p;
}

bool CRecorder::Prepare(bool indexed, SBuffer *args) {
    const VkCommandBuffer cmd = Open();
    const EStage order[] = {eVS, ePS, eHS, eDS};
    const SShader *shaders[4];
    EStage which[4];
    size_t n = 0;
    for (EStage s : order)
        if (stages[s].program && (patch || s == eVS || s == ePS)) {
            const VkPipelineColorBlendAttachmentState *const t = s == ePS && blend ? &blend->targets[0] : nullptr;
            const bool dual = t && t->blendEnable && std::max({t->srcColorBlendFactor, t->dstColorBlendFactor, t->srcAlphaBlendFactor, t->dstAlphaBlendFactor}) >= VK_BLEND_FACTOR_SRC1_COLOR;
            const SShader *shader = Pick(s, dual);
            if (!shader)
                return false;
            shaders[n] = shader, which[n++] = s;
        }
    if (!n || which[0] != eVS || (indexed && !index.buffer))
        return false;
    static const uint32_t kSet[] = {kSetVertex, kSetHull, kSetDomain, kSetPixel};
    if (writes && !(inPass && rendering))
        Barrier();
    bool wrote = false;
    for (size_t i = 0; i < n; ++i)
        Gather(which[i], *shaders[i], bound[0][kSet[which[i]]], wrote);
    const SPipe *p = Graphics(shaders, n);
    if (!p)
        return false;
    Begin();
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, p->pipeline);
    for (size_t i = 0; i < n; ++i)
        if (!Bind(which[i], *shaders[i], bound[0][kSet[which[i]]], *p, kSet[which[i]], VK_PIPELINE_BIND_POINT_GRAPHICS))
            return false;

    static const SRaster kRaster;
    static const SDepth kDepth;
    const SRaster &ra = raster ? *raster : kRaster;
    const SDepth &de = depthState ? *depthState : kDepth;
    vkCmdSetViewport(cmd, 0, 1, &viewport);
    vkCmdSetScissor(cmd, 0, 1, &scissor);
    vkCmdSetBlendConstants(cmd, factor);
    vkCmdSetDepthBias(cmd, ra.bias, 0, 0);
    vkCmdSetDepthBiasEnable(cmd, ra.bias != 0);
    vkCmdSetCullMode(cmd, ra.cull);
    vkCmdSetFrontFace(cmd, VK_FRONT_FACE_COUNTER_CLOCKWISE);
    vkCmdSetDepthTestEnable(cmd, depth && de.test);
    vkCmdSetDepthWriteEnable(cmd, depth && de.write && !depth->readDepth);
    vkCmdSetDepthCompareOp(cmd, de.compare);
    vkCmdSetStencilTestEnable(cmd, depth && de.stencil);
    vkCmdSetStencilOp(cmd, VK_STENCIL_FACE_FRONT_BIT, de.front.failOp, de.front.passOp, de.front.depthFailOp, de.front.compareOp);
    vkCmdSetStencilOp(cmd, VK_STENCIL_FACE_BACK_BIT, de.back.failOp, de.back.passOp, de.back.depthFailOp, de.back.compareOp);
    vkCmdSetStencilCompareMask(cmd, VK_STENCIL_FACE_FRONT_AND_BACK, de.front.compareMask);
    vkCmdSetStencilWriteMask(cmd, VK_STENCIL_FACE_FRONT_AND_BACK, depth && depth->readStencil ? 0 : de.front.writeMask);
    vkCmdSetStencilReference(cmd, VK_STENCIL_FACE_FRONT_AND_BACK, stencilRef);
    if (!patch)
        vkCmdSetPrimitiveTopology(cmd, topology);

    uint32_t streams = 0;
    if (layout)
        for (uint32_t i = 0; i < layout->count; ++i)
            if (shaders[0]->inputs & 1u << layout->attributes[i].location)
                streams |= 1u << layout->attributes[i].binding;
    for (uint32_t i = 0; i < 4; ++i)
        if (streams & 1u << i) {
            const SStream &v = vertex[i];
            VkBuffer buffer = VK_NULL_HANDLE;
            VkDeviceSize offset = 0, size = VK_WHOLE_SIZE, stride = v.stride;
            if (v.buffer && v.offset < v.buffer->size)
                buffer = v.buffer->Memory().buffer, offset = v.buffer->Memory().offset + v.offset, size = v.buffer->size - v.offset;
            vkCmdBindVertexBuffers2(cmd, i, 1, &buffer, &offset, &size, &stride);
        }
    if (indexed)
        vkCmdBindIndexBuffer(cmd, index.buffer->Memory().buffer, index.buffer->Memory().offset + index.offset, index.stride == 2 ? VK_INDEX_TYPE_UINT16 : VK_INDEX_TYPE_UINT32);
    if (wrote)
        writes = inPass = true;
    ++counts.draws;
    return true;
}

void CRecorder::DrawInstanced(UINT n, UINT instances, UINT start, UINT first) {
    if (n && instances && Prepare(false, nullptr))
        vkCmdDraw(Open(), n, instances, start, first);
}
void CRecorder::DrawIndexedInstanced(UINT n, UINT instances, UINT start, INT base, UINT first) {
    if (n && instances && Prepare(true, nullptr))
        vkCmdDrawIndexed(Open(), n, instances, start, base, first);
}
void CRecorder::Indirect(SBuffer *args, uint32_t offset, bool indexed) {
    if (!args || !Prepare(indexed, args))
        return;
    const SMemory &m = args->Memory();
    if (indexed)
        vkCmdDrawIndexedIndirect(Open(), m.buffer, m.offset + offset, 1, 0);
    else
        vkCmdDrawIndirect(Open(), m.buffer, m.offset + offset, 1, 0);
}

bool CRecorder::PrepareCompute(SBuffer *) {
    const VkCommandBuffer cmd = Open();
    const SShader *shader = Pick(eCS);
    if (!shader)
        return false;
    Flush();
    End();
    if (writes)
        Barrier();
    static std::map<const SShader *, SPipe> all;
    auto found = all.find(shader);
    if (found == all.end()) {
        SPipe p;
        const double t = Now();
        if (const VkResult r = Pipelines().Compute(*shader, &p.pipeline))
            NLeq::Log("[ERROR] vk: compute pipeline: %d", r), p.pipeline = VK_NULL_HANDLE;
        p.layout = Pipelines().Layout(&shader, 1);
        p.sets[kSetCompute] = Pipelines().SetLayout(&shader, 1, kSetCompute);
        found = all.emplace(shader, p).first;
        ++counts.pipelines, ++gMade, gPipelineTime += Now() - t;
    }
    if (!found->second.pipeline)
        return false;
    bool wrote = false;
    SBound &b = bound[1][kSetCompute];
    Gather(eCS, *shader, b, wrote);
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_COMPUTE, found->second.pipeline);
    if (!Bind(eCS, *shader, b, found->second, kSetCompute, VK_PIPELINE_BIND_POINT_COMPUTE))
        return false;
    writes |= wrote, inPass = false;
    ++counts.dispatches;
    return true;
}
void CRecorder::Dispatch(UINT x, UINT y, UINT z) {
    if (x && y && z && PrepareCompute(nullptr))
        vkCmdDispatch(Open(), x, y, z);
}
void CRecorder::ComputeIndirect(SBuffer *args, uint32_t offset) {
    if (args && PrepareCompute(args))
        vkCmdDispatchIndirect(Open(), args->Memory().buffer, args->Memory().offset + offset);
}

// ---- copies

void CRecorder::CopyBuffer(SBuffer *dst, uint32_t dstOffset, SBuffer *src, uint32_t srcOffset, uint32_t size) {
    if (!dst || !src)
        return;
    const VkCommandBuffer cmd = Open();
    Flush();
    End();
    if (writes)
        Barrier();
    const VkBufferCopy c = {src->Memory().offset + srcOffset, dst->Memory().offset + dstOffset, std::min(size, std::min(dst->size - dstOffset, src->size - srcOffset))};
    vkCmdCopyBuffer(cmd, src->Memory().buffer, dst->Memory().buffer, 1, &c);
    writes = true;
}
void CRecorder::CopyImage(SImage *dst, SImage *src) {
    if (!dst || !src || dst == src)
        return;
    const VkCommandBuffer cmd = Open();
    Flush();
    End();
    if (writes)
        Barrier();
    Need(src, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    Need(dst, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    const uint32_t layers = std::min(src->layers, dst->layers);
    if (src->samples > dst->samples) {  // ResolveSubresource
        const VkImageResolve r = {{src->aspect, 0, 0, layers}, {}, {dst->aspect, 0, 0, layers}, {}, src->size};
        vkCmdResolveImage(cmd, src->image, src->layout, dst->image, dst->layout, 1, &r);
        return;
    }
    const VkImageCopy c = {{src->aspect, 0, 0, layers}, {}, {dst->aspect, 0, 0, layers}, {}, src->size};
    vkCmdCopyImage(cmd, src->image, src->layout, dst->image, dst->layout, 1, &c);
}
void CRecorder::CopyRegion(SImage *dst, int x, int y, SImage *src, int left, int top, int w, int h) {
    if (!dst || !src || dst == src)
        return;
    w = std::min({w, (int)dst->size.width - x, (int)src->size.width - left}), h = std::min({h, (int)dst->size.height - y, (int)src->size.height - top});
    if (w <= 0 || h <= 0)
        return;
    const VkCommandBuffer cmd = Open();
    Flush();
    End();
    if (writes)
        Barrier();
    Need(src, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    Need(dst, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    const VkImageCopy c = {{src->aspect, 0, 0, 1}, {left, top, 0}, {dst->aspect, 0, 0, 1}, {x, y, 0}, {(uint32_t)w, (uint32_t)h, 1}};
    vkCmdCopyImage(cmd, src->image, src->layout, dst->image, dst->layout, 1, &c);
}
void CRecorder::CopyToForeign(VkImage dst, VkImageLayout layout, SImage *src) {
    const VkCommandBuffer cmd = Open();
    Flush();
    End();
    Need(src, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    ImageBarrier(cmd, dst, layout, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    const VkImageCopy c = {{VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1}, {}, {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1}, {}, src->size};
    vkCmdCopyImage(cmd, src->image, src->layout, dst, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &c);
    ImageBarrier(cmd, dst, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, layout);
}
void CRecorder::BlitToWindow(VkImage dst, VkExtent2D size, SImage *src) {
    const VkCommandBuffer cmd = Open();
    Flush();
    End();
    Need(src, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    // The stage of the first barrier is the one that waits for the semaphore of the image
    VkImageMemoryBarrier2 ib = {VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2, nullptr, VK_PIPELINE_STAGE_2_TRANSFER_BIT, 0, VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT, VK_IMAGE_LAYOUT_UNDEFINED,
                                VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_QUEUE_FAMILY_IGNORED, VK_QUEUE_FAMILY_IGNORED, dst, {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1}};
    VkDependencyInfo di = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
    di.imageMemoryBarrierCount = 1, di.pImageMemoryBarriers = &ib;
    vkCmdPipelineBarrier2(cmd, &di);
    const VkImageBlit b = {{VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1}, {{0, 0, 0}, {(int32_t)src->size.width, (int32_t)src->size.height, 1}}, {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1}, {{0, 0, 0}, {(int32_t)size.width, (int32_t)size.height, 1}}};
    vkCmdBlitImage(cmd, src->image, src->layout, dst, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &b, VK_FILTER_LINEAR);
    ib.srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT, ib.dstStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, ib.dstAccessMask = 0;
    ib.oldLayout = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, ib.newLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;
    vkCmdPipelineBarrier2(cmd, &di);
}
void CRecorder::CopyToBuffer(SBuffer *dst, SImage *src, uint32_t layer, uint32_t mip) {
    if (!dst || !src || layer >= src->layers || mip >= src->mips)
        return;
    const VkCommandBuffer cmd = Open();
    Flush();
    End();
    if (writes)
        Barrier();
    Need(src, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL);
    const uint32_t w = std::max(src->size.width >> mip, 1u), h = std::max(src->size.height >> mip, 1u), edge = IsBlock(src->format) ? 4 : 1;
    const VkBufferImageCopy c = {dst->Memory().offset, 0, 0, {src->aspect & (VK_IMAGE_ASPECT_COLOR_BIT | VK_IMAGE_ASPECT_DEPTH_BIT), mip, layer, 1}, {}, {w, h, 1}};
    if ((uint64_t)((w + edge - 1) / edge) * ((h + edge - 1) / edge) * (src->aspect & VK_IMAGE_ASPECT_DEPTH_BIT ? 4 : BlockBytes(src->format)) <= dst->size)
        vkCmdCopyImageToBuffer(cmd, src->image, src->layout, dst->Memory().buffer, 1, &c);
    writes = true;
}
void CRecorder::CopyFromBuffer(SImage *dst, uint32_t layer, uint32_t mip, SBuffer *src) {
    if (!dst || !src || mip >= dst->mips || layer >= dst->layers)
        return;
    const VkCommandBuffer cmd = Open();
    Flush();
    End();
    if (writes)
        Barrier();
    Need(dst, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
    const VkBufferImageCopy c = {src->Memory().offset, 0, 0, {VK_IMAGE_ASPECT_COLOR_BIT, mip, layer, 1}, {},
                                 {std::max(dst->size.width >> mip, 1u), std::max(dst->size.height >> mip, 1u), std::max(dst->size.depth >> mip, 1u)}};
    vkCmdCopyBufferToImage(cmd, src->Memory().buffer, dst->image, dst->layout, 1, &c);
}
void CRecorder::MakeMips(SImage *i) {
    if (!i || i->mips < 2)
        return;
    const VkCommandBuffer cmd = Open();
    Flush();
    Need(i, VK_IMAGE_LAYOUT_GENERAL);
    for (uint32_t m = 1; m < i->mips; ++m) {
        Barrier();
        auto corner = [&](uint32_t mip) {
            return VkOffset3D{(int)std::max(i->size.width >> mip, 1u), (int)std::max(i->size.height >> mip, 1u), (int)std::max(i->size.depth >> mip, 1u)};
        };
        const VkImageBlit b = {{i->aspect, m - 1, 0, i->layers}, {{}, corner(m - 1)}, {i->aspect, m, 0, i->layers}, {{}, corner(m)}};
        vkCmdBlitImage(cmd, i->image, i->layout, i->image, i->layout, 1, &b, VK_FILTER_LINEAR);
    }
    writes = true;
}
}
