#include "leq_vk_objects.h"

#include <algorithm>
#include <deque>
#include <map>
#include <string.h>
#include <vulkan/vulkan.h>
#include "leq_platform.h"

namespace NLeqVk {
SImage *gEyes[4];
bool gManySamples;
namespace {
const VkDeviceSize kBlock = 64u << 20, kAlign = 256;  // 256: more than any offset rule of this GPU (64), and the smallest size worth tracking

struct SBlock {
    VkDeviceMemory memory;
    VkBuffer buffer;
    char *mapped;
    VkDeviceSize size;
    std::map<VkDeviceSize, VkDeviceSize> holes;  // offset -> size
};
struct SPool {
    uint32_t type;
    bool buffers;
    std::vector<SBlock> blocks;
    VkDeviceSize used = 0;
    SPool(uint32_t t, bool b) : type(t), buffers(b) {}
};
struct SGone {
    uint64_t frame;
    SMemory memory;
    VkImage image;
    VkImageView view;
    std::vector<VkBufferView> texels;
    // The objects themselves: the recorder may still have them bound until the next frame clears its state
    SBuffer *buffer = nullptr;
    SImage *object = nullptr;
    SView *seen = nullptr;
    SGone(uint64_t f, const SMemory &m, VkImage i = VK_NULL_HANDLE, VkImageView v = VK_NULL_HANDLE, std::vector<VkBufferView> t = {}, SBuffer *b = nullptr, SImage *o = nullptr, SView *s = nullptr)
        : frame(f), memory(m), image(i), view(v), texels(std::move(t)), buffer(b), object(o), seen(s) {}
};
struct SCopy {
    SImage *image;    // one of the two; the copy holds a reference
    SBuffer *buffer;
    SMemory staging;  // empty: the buffer is filled with zeros
    std::vector<VkBufferImageCopy> regions;
};

std::mutex gLock;  // memory, uploads and the list of the dead: textures come from the loader threads
std::vector<SPool> gPools;
std::deque<SGone> gGone;
std::vector<SCopy> gCopies;

enum EPlace {
    kDevice,   // images
    kFixed,    // buffers that only the GPU reads and writes after the first filling
    kHost,     // buffers that the processor writes again and again, and staging
    kPlaces
};
// The kinds of memory for a place, best first; the next one is for a heap that is full. A headset has one memory for both processors, where all buffers are written in place.
// A PC card has its own, and the processor sees little of it (214 MB on a GTX 1060): what stays goes there by a copy, what changes stays in the memory of the PC
const std::vector<uint32_t> &MemoryTypes(EPlace place) {
    static std::vector<uint32_t> types[kPlaces];
    static const bool once = [] {
        const VkMemoryPropertyFlags kLocal = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, kMapped = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
        VkPhysicalDeviceMemoryProperties p;
        vkGetPhysicalDeviceMemoryProperties(Device().physical, &p);
        VkDeviceSize largest = 0;
        for (uint32_t i = 0; i < p.memoryTypeCount; ++i)
            if (p.memoryTypes[i].propertyFlags & kLocal)
                largest = std::max(largest, p.memoryHeaps[p.memoryTypes[i].heapIndex].size);
        bool one = false;
        for (uint32_t i = 0; i < p.memoryTypeCount; ++i)
            one |= (p.memoryTypes[i].propertyFlags & (kLocal | kMapped)) == (kLocal | kMapped) && p.memoryHeaps[p.memoryTypes[i].heapIndex].size == largest;
        const auto add = [&](EPlace place, VkMemoryPropertyFlags want, VkMemoryPropertyFlags without) {
            for (uint32_t i = 0; i < p.memoryTypeCount; ++i)
                if ((p.memoryTypes[i].propertyFlags & want) == want && !(p.memoryTypes[i].propertyFlags & without) && std::find(types[place].begin(), types[place].end(), i) == types[place].end())
                    types[place].push_back(i);
        };
        add(kDevice, kLocal, 0);
        add(kDevice, 0, 0);
        add(kFixed, one ? kLocal | kMapped : kLocal, one ? 0 : kMapped);
        add(kFixed, kMapped, 0);
        add(kHost, kMapped, one ? 0 : kLocal);
        if (one)  // the order of before: device-local first
            types[kHost].clear(), add(kHost, kLocal | kMapped, 0);
        add(kHost, kMapped, 0);
        NLeq::Log("vk: %s, buffers in memory type %u, changing ones in %u", one ? "one memory for both processors" : "the card has a memory of its own", types[kFixed][0], types[kHost][0]);
        return true;
    }();
    (void)once;
    return types[place];
}

bool Mappable(uint32_t type) {
    const std::vector<uint32_t> &host = MemoryTypes(kHost);
    return std::find(host.begin(), host.end(), type) != host.end();
}

bool AddBlock(SPool &pool, VkDeviceSize size) {
    SBlock b = {};
    b.size = size;
    if (pool.buffers) {
        VkBufferCreateInfo bi = {VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, nullptr, 0, size,
                                 VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT | VK_BUFFER_USAGE_UNIFORM_TEXEL_BUFFER_BIT | VK_BUFFER_USAGE_STORAGE_TEXEL_BUFFER_BIT |
                                     VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT | VK_BUFFER_USAGE_STORAGE_BUFFER_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT | VK_BUFFER_USAGE_VERTEX_BUFFER_BIT |
                                     VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT,
                                 VK_SHARING_MODE_EXCLUSIVE};
        if (vkCreateBuffer(Device().device, &bi, nullptr, &b.buffer))
            return false;
    }
    VkMemoryAllocateInfo ai = {VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO, nullptr, size, pool.type};
    if (const VkResult r = vkAllocateMemory(Device().device, &ai, nullptr, &b.memory)) {
        NLeq::Log("[ERROR] vk: no memory block of %llu MB in type %u: %d", (unsigned long long)(size >> 20), pool.type, r);
        if (b.buffer)
            vkDestroyBuffer(Device().device, b.buffer, nullptr);
        return false;
    }
    if (pool.buffers) {
        vkBindBufferMemory(Device().device, b.buffer, b.memory, 0);
        if (Mappable(pool.type))
            vkMapMemory(Device().device, b.memory, 0, VK_WHOLE_SIZE, 0, (void **)&b.mapped);
    }
    b.holes[0] = size;
    pool.blocks.push_back(b);
    return true;
}

// gLock held
SMemory TakeFrom(uint32_t type, bool buffers, VkDeviceSize size, VkDeviceSize align) {
    SMemory m;
    size_t p = 0;
    while (p < gPools.size() && (gPools[p].type != type || gPools[p].buffers != buffers))
        ++p;
    if (p == gPools.size())
        gPools.push_back({type, buffers});
    SPool &pool = gPools[p];
    align = std::max(align, kAlign);
    size = (size + kAlign - 1) & ~(kAlign - 1);
    for (int round = 0; round < 2; ++round) {
        for (size_t b = round ? pool.blocks.size() - 1 : 0; b < pool.blocks.size(); ++b)
            for (auto h = pool.blocks[b].holes.begin(); h != pool.blocks[b].holes.end(); ++h) {
                const VkDeviceSize start = (h->first + align - 1) / align * align, end = h->first + h->second;
                if (start + size > end)
                    continue;
                SBlock &block = pool.blocks[b];
                const VkDeviceSize before = h->first;
                block.holes.erase(h);
                if (start > before)
                    block.holes[before] = start - before;
                if (end > start + size)
                    block.holes[start + size] = end - start - size;
                pool.used += size;
                m.pool = (int)p, m.block = (int)b, m.memory = block.memory, m.buffer = block.buffer, m.offset = start, m.size = size;
                m.mapped = block.mapped ? block.mapped + start : nullptr;
                return m;
            }
        if (round || !AddBlock(pool, std::max(kBlock, size)))
            break;
    }
    return m;
}
void Give(const SMemory &m) {  // gLock held. Blocks stay: the game comes back to its size
    if (m.pool < 0)
        return;
    SPool &pool = gPools[m.pool];
    auto &holes = pool.blocks[m.block].holes;
    pool.used -= m.size;
    auto h = holes.emplace(m.offset, m.size).first;
    auto next = std::next(h);
    if (next != holes.end() && h->first + h->second == next->first)
        h->second += next->second, holes.erase(next);
    if (h != holes.begin()) {
        auto prev = std::prev(h);
        if (prev->first + prev->second == h->first)
            prev->second += h->second, holes.erase(h);
    }
}
SMemory Take(uint32_t bits, EPlace place, VkDeviceSize size, VkDeviceSize align) {
    SMemory m;
    for (uint32_t type : MemoryTypes(place))
        if ((bits & 1u << type) && (m = TakeFrom(type, place != kDevice, size, align)).memory)
            break;
    return m;
}
}

uint32_t BlockBytes(VkFormat f) {
    if (f >= VK_FORMAT_BC1_RGB_UNORM_BLOCK && f <= VK_FORMAT_BC7_SRGB_BLOCK)
        return f <= VK_FORMAT_BC1_RGBA_SRGB_BLOCK || f == VK_FORMAT_BC4_UNORM_BLOCK || f == VK_FORMAT_BC4_SNORM_BLOCK ? 8 : 16;
    if (f >= VK_FORMAT_R8_UNORM && f <= VK_FORMAT_R8_SRGB) return 1;
    if (f >= VK_FORMAT_R8G8_UNORM && f <= VK_FORMAT_R8G8_SRGB) return 2;
    if (f >= VK_FORMAT_R16_UNORM && f <= VK_FORMAT_R16_SFLOAT || f == VK_FORMAT_D16_UNORM) return 2;
    if (f >= VK_FORMAT_R16G16B16A16_UNORM && f <= VK_FORMAT_R16G16B16A16_SFLOAT || f >= VK_FORMAT_R32G32_UINT && f <= VK_FORMAT_R32G32_SFLOAT) return 8;
    if (f >= VK_FORMAT_R32G32B32_UINT && f <= VK_FORMAT_R32G32B32_SFLOAT) return 12;
    if (f >= VK_FORMAT_R32G32B32A32_UINT && f <= VK_FORMAT_R32G32B32A32_SFLOAT) return 16;
    return 4;
}
bool IsBlock(VkFormat f) { return f >= VK_FORMAT_BC1_RGB_UNORM_BLOCK && f <= VK_FORMAT_BC7_SRGB_BLOCK; }

SBuffer *CreateBuffer(uint32_t size, uint32_t stride, bool dynamic, bool written, const void *data) {
    SBuffer::SVersion v;
    SMemory staging;
    {
        std::lock_guard<std::mutex> hold(gLock);
        v.memory = Take(~0u, dynamic ? kHost : kFixed, size, kAlign);
        if (!v.memory.mapped && v.memory.memory && data)
            staging = Take(~0u, kHost, size, kAlign);
    }
    if (!v.memory.memory)
        return nullptr;
    SBuffer *b = new SBuffer;
    b->size = size, b->stride = stride, b->dynamic = dynamic, b->written = written;
    b->versions.push_back(v);
    // Without data: zeros. Old data of somebody else would hide a missing write
    if (v.memory.mapped) {
        if (data)
            memcpy(v.memory.mapped, data, size);
        else
            memset(v.memory.mapped, 0, size);
        return b;
    }
    if (staging.mapped)
        memcpy(staging.mapped, data, size);  // outside of the lock: megabytes
    SCopy c = {nullptr, b, staging};
    ++b->refs;  // it may be released before the copy is recorded
    std::lock_guard<std::mutex> hold(gLock);
    gCopies.push_back(std::move(c));
    return b;
}

void *Map(SBuffer *b) {
    b->versions[b->current].used = FrameNumber();
    const uint64_t done = FrameDone();
    for (uint32_t i = 0; i < b->versions.size(); ++i)
        if (i != b->current && b->versions[i].used <= done && b->versions[i].memory.mapped) {
            b->current = i;
            return b->Memory().mapped;
        }
    SBuffer::SVersion v;
    {
        std::lock_guard<std::mutex> hold(gLock);
        v.memory = Take(~0u, kHost, b->size, kAlign);
    }
    if (!v.memory.mapped)
        return b->Memory().mapped;  // wrong for a frame, but no crash; the missing memory is in the log
    b->versions.push_back(v);
    b->current = (uint32_t)b->versions.size() - 1;
    return v.memory.mapped;
}

SView *ViewBuffer(SBuffer *b, uint32_t offset, uint32_t range, VkFormat texel) {
    ++b->refs;
    SView *v = new SView;
    v->buffer = b, v->offset = offset, v->range = range, v->format = texel;
    return v;
}

VkBufferView SView::Texels() {
    if (texels.size() <= buffer->current)
        texels.resize(buffer->current + 1);
    VkBufferView &t = texels[buffer->current];
    if (!t) {
        const SMemory &m = buffer->Memory();
        VkBufferViewCreateInfo ci = {VK_STRUCTURE_TYPE_BUFFER_VIEW_CREATE_INFO, nullptr, 0, m.buffer, format, m.offset + offset, range};
        if (const VkResult r = vkCreateBufferView(Device().device, &ci, nullptr, &t))
            NLeq::Log("[ERROR] vk: texel buffer, format %d: %d", format, r);
    }
    return t;
}

SImage *CreateImage(const SImageInit &init) {
    const bool depth = init.format == VK_FORMAT_D16_UNORM || (init.format >= VK_FORMAT_D32_SFLOAT && init.format <= VK_FORMAT_D32_SFLOAT_S8_UINT);
    VkImageCreateInfo ci = {VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};
    ci.flags = (init.cube ? VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT : 0) | (init.otherFormats ? VK_IMAGE_CREATE_MUTABLE_FORMAT_BIT : 0);
    ci.imageType = init.volume || init.depth > 1 ? VK_IMAGE_TYPE_3D : VK_IMAGE_TYPE_2D;
    ci.format = init.format;
    ci.extent = {init.width, init.height, init.depth};
    ci.mipLevels = init.mips, ci.arrayLayers = init.layers;
    ci.samples = (VkSampleCountFlagBits)init.samples;
    if (init.samples > 1 && !gManySamples)
        gManySamples = true, NLeq::Log("vk: images with %u samples a pixel (%u x %u, format %d)", init.samples, init.width, init.height, (int)init.format);
    ci.tiling = VK_IMAGE_TILING_OPTIMAL;
    ci.usage = VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT | (init.sampled ? VK_IMAGE_USAGE_SAMPLED_BIT : 0) | (init.written ? VK_IMAGE_USAGE_STORAGE_BIT : 0) |
               (init.target ? (depth ? VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT : VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT) : 0);
    VkImage image = VK_NULL_HANDLE;
    if (const VkResult r = vkCreateImage(Device().device, &ci, nullptr, &image)) {
        NLeq::Log("[ERROR] vk: image %u x %u x %u, format %d, %u mips, %u layers: %d", init.width, init.height, init.depth, init.format, init.mips, init.layers, r);
        return nullptr;
    }
    VkMemoryRequirements need;
    vkGetImageMemoryRequirements(Device().device, image, &need);
    SMemory m;
    {
        std::lock_guard<std::mutex> hold(gLock);
        m = Take(need.memoryTypeBits, kDevice, need.size, need.alignment);
    }
    if (!m.memory) {
        vkDestroyImage(Device().device, image, nullptr);
        return nullptr;
    }
    vkBindImageMemory(Device().device, image, m.memory, m.offset);
    SImage *i = new SImage;
    i->image = image, i->memory = m, i->format = init.format, i->type = ci.imageType, i->size = ci.extent, i->mips = init.mips, i->layers = init.layers, i->samples = ci.samples;
    if (depth)
        i->aspect = VK_IMAGE_ASPECT_DEPTH_BIT | (init.format >= VK_FORMAT_D16_UNORM_S8_UINT ? VK_IMAGE_ASPECT_STENCIL_BIT : 0);
    return i;
}

void Upload(SImage *image, const void *data, uint64_t size) {
    SCopy c = {image, nullptr};
    const uint32_t block = BlockBytes(image->format), edge = IsBlock(image->format) ? 4 : 1;
    uint64_t at = 0;
    for (uint32_t layer = 0; layer < image->layers; ++layer)
        for (uint32_t mip = 0; mip < image->mips; ++mip) {
            const uint32_t w = std::max(image->size.width >> mip, 1u), h = std::max(image->size.height >> mip, 1u), d = std::max(image->size.depth >> mip, 1u);
            const uint64_t bytes = uint64_t((w + edge - 1) / edge) * ((h + edge - 1) / edge) * d * block;
            if (at + bytes > size) {
                NLeq::Log("[ERROR] vk: too little data for an image of %u x %u, format %d", image->size.width, image->size.height, image->format);
                layer = image->layers;
                break;
            }
            c.regions.push_back({at, 0, 0, {VK_IMAGE_ASPECT_COLOR_BIT, mip, layer, 1}, {}, {w, h, d}});
            at += bytes;
        }
    if (c.regions.empty())
        return;
    {
        std::lock_guard<std::mutex> hold(gLock);
        c.staging = Take(~0u, kHost, at, 16 * kAlign);
    }
    if (!c.staging.mapped)
        return;
    memcpy(c.staging.mapped, data, at);  // outside of the lock: megabytes
    for (VkBufferImageCopy &r : c.regions)
        r.bufferOffset += c.staging.offset;
    image->layout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;  // for all commands of the frame: the copy runs before them
    ++image->refs;  // it may be released before the copy is recorded
    std::lock_guard<std::mutex> hold(gLock);
    gCopies.push_back(std::move(c));
}
bool HaveUploads() {
    std::lock_guard<std::mutex> hold(gLock);
    return !gCopies.empty();
}
void RecordUploads(VkCommandBuffer cmd) {
    std::vector<SCopy> copies;
    {
        std::lock_guard<std::mutex> hold(gLock);
        copies.swap(gCopies);
    }
    bool buffers = false;
    for (SCopy &c : copies) {
        if (c.buffer) {
            buffers = true;
            const SMemory &m = c.buffer->versions[0].memory;
            if (c.staging.memory) {
                const VkBufferCopy r = {c.staging.offset, m.offset, c.buffer->size};
                vkCmdCopyBuffer(cmd, c.staging.buffer, m.buffer, 1, &r);
                std::lock_guard<std::mutex> hold(gLock);
                gGone.push_back({FrameNumber(), c.staging});
            } else {
                vkCmdFillBuffer(cmd, m.buffer, m.offset, m.size, 0);
            }
            Release(c.buffer);
            continue;
        }
        ImageBarrier(cmd, c.image->image, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL);
        vkCmdCopyBufferToImage(cmd, c.staging.buffer, c.image->image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, (uint32_t)c.regions.size(), c.regions.data());
        ImageBarrier(cmd, c.image->image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL);
        {
            std::lock_guard<std::mutex> hold(gLock);
            gGone.push_back({FrameNumber(), c.staging});
        }
        Release(c.image);
    }
    if (buffers) {
        VkMemoryBarrier2 b = {VK_STRUCTURE_TYPE_MEMORY_BARRIER_2, nullptr, VK_PIPELINE_STAGE_2_ALL_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
                              VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT};
        VkDependencyInfo d = {VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
        d.memoryBarrierCount = 1, d.pMemoryBarriers = &b;
        vkCmdPipelineBarrier2(cmd, &d);
    }
}

SView *ViewImage(SImage *image, VkImageViewType type, VkFormat format, VkImageAspectFlags aspect, uint32_t layer, uint32_t layers, uint32_t mips) {
    VkImageViewCreateInfo ci = {VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO, nullptr, 0, image->image, type, format, {}, {aspect, 0, mips, layer, layers}};
    VkImageView view = VK_NULL_HANDLE;
    if (const VkResult r = vkCreateImageView(Device().device, &ci, nullptr, &view)) {
        NLeq::Log("[ERROR] vk: view of an image, format %d: %d", format, r);
        return nullptr;
    }
    ++image->refs;
    SView *v = new SView;
    v->image = image, v->view = view, v->type = type, v->format = format, v->aspect = aspect, v->layer = layer, v->layers = layers;
    return v;
}

static std::vector<SImage *> gNamed;
void NameImage(SImage *image, const char *name) {
    if (!image)
        return;
    std::lock_guard<std::mutex> hold(gLock);
    image->name = name ? name : "?";
    gNamed.push_back(image);
}
std::vector<SImage *> NamedImages() {
    std::lock_guard<std::mutex> hold(gLock);
    std::vector<SImage *> alive;
    for (SImage *i : gNamed)
        if (i->refs)
            ++i->refs, alive.push_back(i);
    return alive;
}

void Release(SBuffer *b) {
    if (!b || --b->refs)
        return;
    {
        std::lock_guard<std::mutex> hold(gLock);
        for (const SBuffer::SVersion &v : b->versions)
            gGone.push_back({FrameNumber(), v.memory});
        gGone.push_back({FrameNumber(), {}, VK_NULL_HANDLE, VK_NULL_HANDLE, {}, b});
    }
}
void Release(SImage *i) {
    if (!i || --i->refs)
        return;
    std::lock_guard<std::mutex> hold(gLock);
    if (!i->name.empty())
        gNamed.erase(std::remove(gNamed.begin(), gNamed.end(), i), gNamed.end());
    gGone.push_back({FrameNumber(), i->memory, i->memory.memory ? i->image : VK_NULL_HANDLE, VK_NULL_HANDLE, {}, nullptr, i});
}
void Release(SView *v) {
    if (!v || --v->refs)
        return;
    {
        std::lock_guard<std::mutex> hold(gLock);
        gGone.push_back({FrameNumber(), {}, VK_NULL_HANDLE, v->view, std::move(v->texels), nullptr, nullptr, v});
    }
    Release(v->image);
    Release(v->buffer);
    Release(v->counter);
}

void FreeFinished() {
    const uint64_t done = FrameDone();
    std::lock_guard<std::mutex> hold(gLock);
    for (; !gGone.empty() && gGone.front().frame <= done; gGone.pop_front()) {
        const SGone &g = gGone.front();
        for (VkBufferView t : g.texels)
            vkDestroyBufferView(Device().device, t, nullptr);
        vkDestroyImageView(Device().device, g.view, nullptr);
        vkDestroyImage(Device().device, g.image, nullptr);
        Give(g.memory);
        delete g.buffer;
        delete g.object;
        delete g.seen;
    }
}
void LogMemory() {
    std::lock_guard<std::mutex> hold(gLock);
    for (const SPool &p : gPools) {
        VkDeviceSize all = 0;
        for (const SBlock &b : p.blocks)
            all += b.size;
        NLeq::Log("vk: %s, type %u: %llu of %llu MB in %zu blocks", p.buffers ? "buffers" : "images", p.type, (unsigned long long)(p.used >> 20), (unsigned long long)(all >> 20), p.blocks.size());
    }
}
}
