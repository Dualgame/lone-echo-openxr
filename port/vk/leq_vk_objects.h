#pragma once
// Native Vulkan renderer: what the handles of the engine point to. A handle (SGBuffer::data, SGTexture::data, SGRenderTarget::data ...) is a pointer to one of these, cast to the
// D3D11 name it has in gstypes_win7.h. Nothing here is ever called through the D3D11 interface
#include <atomic>
#include <string>
#include <vector>
#include "leq_vk_frame.h"

namespace NLeqVk {

struct SMemory {  // a piece of a large block
    int pool = -1, block = -1;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    VkBuffer buffer = VK_NULL_HANDLE;  // of the block, for buffers: one VkBuffer a block, so few of them are ever bound
    char *mapped = nullptr;            // buffers only, and null for one that a PC card keeps in its own memory
    VkDeviceSize offset = 0, size = 0;
};

struct SObject {
    std::atomic<int> refs{1};
};

// A dynamic buffer keeps its content until it is mapped again (the engine maps some only on change), and the GPU may still read the old content then:
// so each Map takes another version, one that no frame in flight uses
struct SBuffer : SObject {
    struct SVersion {
        SMemory memory;
        uint64_t used = 0;  // the last frame that could read it
    };
    uint32_t size = 0, stride = 0;
    bool dynamic = false, written = false;  // written: by shaders
    uint32_t current = 0;
    std::vector<SVersion> versions;
    const SMemory &Memory() const { return versions[current].memory; }
};

struct SImage : SObject {
    VkImage image = VK_NULL_HANDLE;
    SMemory memory;  // empty: the image belongs to somebody else
    VkFormat format = VK_FORMAT_UNDEFINED;
    VkImageType type = VK_IMAGE_TYPE_2D;
    VkExtent3D size = {};
    uint32_t mips = 1, layers = 1;
    VkSampleCountFlagBits samples = VK_SAMPLE_COUNT_1_BIT;
    VkImageAspectFlags aspect = VK_IMAGE_ASPECT_COLOR_BIT;
    VkImageLayout layout = VK_IMAGE_LAYOUT_UNDEFINED;  // at the end of what is recorded so far, the whole image
    std::string name;  // of the targets and named textures, for the test command "rt"
};
void NameImage(SImage *image, const char *name);
std::vector<SImage *> NamedImages();  // on the render thread; each has one more reference

struct SView : SObject {
    SImage *image = nullptr;    // one of the two; the view holds a reference
    SBuffer *buffer = nullptr;
    VkFormat format = VK_FORMAT_UNDEFINED;
    // image
    VkImageView view = VK_NULL_HANDLE;
    VkImageViewType type = VK_IMAGE_VIEW_TYPE_2D;
    VkImageAspectFlags aspect = VK_IMAGE_ASPECT_COLOR_BIT;
    uint32_t layer = 0, layers = 1;
    bool readDepth = false, readStencil = false;  // a depth target that is not written
    // buffer: bytes; with a format it is a texel buffer, one VkBufferView for each version
    uint32_t offset = 0, range = 0;
    std::vector<VkBufferView> texels;
    SBuffer *counter = nullptr;  // append, consume and counter buffers
    VkBufferView Texels();       // for the current version
};

// data: `size` bytes or null. Null comes back only without memory
// dynamic: the processor writes it (Map) or reads it, so it stays in memory that both see
SBuffer *CreateBuffer(uint32_t size, uint32_t stride, bool dynamic, bool written, const void *data);
void *Map(SBuffer *b);  // new content, all of it
SView *ViewBuffer(SBuffer *b, uint32_t offset, uint32_t range, VkFormat texel = VK_FORMAT_UNDEFINED);

struct SImageInit {
    VkFormat format;
    uint32_t width, height, depth = 1, mips = 1, layers = 1, samples = 1;
    bool cube = false, target = false, written = false, sampled = true;
    bool volume = false;        // three dimensions, also with a depth of 1
    bool otherFormats = false;  // seen as sRGB and as plain numbers
    SImageInit(VkFormat f = VK_FORMAT_UNDEFINED, uint32_t w = 0, uint32_t h = 0, uint32_t d = 1, uint32_t m = 1, uint32_t l = 1, uint32_t s = 1) : format(f), width(w), height(h), depth(d), mips(m), layers(l), samples(s) {}
};
SImage *CreateImage(const SImageInit &init);
// Tightly packed, layer after layer, each from the largest mip down, as the engine stores it. It is copied before the commands of the open frame run
void Upload(SImage *image, const void *data, uint64_t size);
SView *ViewImage(SImage *image, VkImageViewType type, VkFormat format, VkImageAspectFlags aspect, uint32_t layer = 0, uint32_t layers = 1, uint32_t mips = 1);

void Release(SBuffer *b);  // the GPU may still use it: it goes when the open frame is done
void Release(SImage *i);
void Release(SView *v);

uint32_t BlockBytes(VkFormat f);  // of a texel, or of a block of 4 x 4 for BC
bool IsBlock(VkFormat f);

extern bool gManySamples;  // there is an image with several samples a pixel
extern SImage *gEyes[4];  // both eyes side by side, as the engine draws them; by the index of the swap chain of LibOVR

// For the frame (leq_vk_frame.cpp): uploads that wait, and what may be freed now
void RecordUploads(VkCommandBuffer cmd);
bool HaveUploads();
void FreeFinished();
void LogMemory();
}
