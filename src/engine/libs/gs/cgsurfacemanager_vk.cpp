// cgsurfacemanager_vk.cpp - textures, targets and the display of the native Vulkan renderer; takes the place of cgsurfacemanager_win7.cpp with LEQ_VK.
#ifdef LEQ_ANDROID
#include "leq_win.h"
#else
#include <windows.h>
#endif
#include "gs/leq_backend.h"
#include "leq_platform.h"
#include "gs/cgtables_vk.h"
#include "gs/cgrawinterface.h"
#include "gs/cgrendertargetallocator.h"
#include "numerics/c2ivector.h"
#include "numerics/cmath.h"

namespace NRadEngine {
using namespace NLeqVk;

static const unsigned int kSamples[] = {1, 2, 4, 1};  // by EMSAAMode
unsigned int CGSurfaceManager::LEQ_FORK(GetTextureFormatSize)(ETextureFormat format) { return BlockBytes(kVkFormat[format]); }

// Formats that the engine sees as sRGB in one place and as plain numbers in another (kTypelessFmt in D3D11)
static bool TwoFaces(ETextureFormat f) { return f == eR8G8B8A8eUNORM || f == eR8G8B8A8eSRGB || f == eB8G8R8A8eSRGB; }

static void MakeTexture(SGTextureData &texture, const SImageInit &init, VkImageViewType type, const void *data, unsigned __int64 &memsize, const char *name)
{
    texture = SGTextureData();
    memsize = 0;
    SImage *image = CreateImage(init);
    if (!image) {
        ::NLeq::Log("[ERROR] vk: no texture %s", name ? name : "");
        return;
    }
    unsigned __int64 texels = 0;
    for (uint32_t m = 0; m < init.mips; ++m)
        texels += (unsigned __int64)CMath::Max(init.width >> m, 1u) * CMath::Max(init.height >> m, 1u) * CMath::Max(init.depth >> m, 1u);
    memsize = texels * BlockBytes(init.format) * init.layers * init.samples / (IsBlock(init.format) ? 16 : 1);
    NameImage(image, name);
    if (data)
        Upload(image, data, ~0ull);
    texture.texture.data = Handle<ID3D11ShaderResourceView>(ViewImage(image, type, init.format, VK_IMAGE_ASPECT_COLOR_BIT, 0, init.layers, init.mips));
    Release(image);  // the view holds it
}

void CGSurfaceManager::LEQ_FORK(CreateTexture2D)(SGTextureData &texture, unsigned __int64 width, unsigned __int64 height, unsigned __int64 &memsize, ETextureFormat fmt, unsigned __int64 nmips,
                                       unsigned int, unsigned int rendertarget, unsigned int cubemap, unsigned __int64 arrayslices, unsigned int computetarget, unsigned int,
                                       EMSAAMode msaamode, EEQAASamples, unsigned int forcearray, CAllocator &, const void *data, const char *name)
{
    SImageInit init = {kVkFormat[fmt], (uint32_t)width, (uint32_t)height};
    init.mips = (uint32_t)nmips;
    init.layers = (uint32_t)arrayslices * (cubemap ? 6 : 1);
    init.samples = kSamples[msaamode];
    init.cube = cubemap, init.target = rendertarget, init.written = computetarget, init.otherFormats = TwoFaces(fmt);
    const VkImageViewType type = cubemap ? (init.layers > 6 || forcearray ? VK_IMAGE_VIEW_TYPE_CUBE_ARRAY : VK_IMAGE_VIEW_TYPE_CUBE)
                                         : (init.layers > 1 || forcearray ? VK_IMAGE_VIEW_TYPE_2D_ARRAY : VK_IMAGE_VIEW_TYPE_2D);
    MakeTexture(texture, init, type, data, memsize, name);
}
void CGSurfaceManager::LEQ_FORK(CreateTexture2D)(SGTextureData &texture, unsigned __int64 width, unsigned __int64 height, unsigned __int64 &memsize, ETextureFormat fmt, unsigned __int64 nmips,
                                       unsigned int cubemap, unsigned __int64 arrayslices, unsigned int computetarget, unsigned int autogenmips, EMSAAMode msaamode, EEQAASamples eqaa,
                                       unsigned int forcearraytexture, SGRTAllocator &allocator, const char *name)
{
    CreateTexture2D(texture, width, height, memsize, fmt, nmips, 0, 1, cubemap, arrayslices, computetarget, autogenmips, msaamode, eqaa, forcearraytexture, *allocator.allocator, nullptr, name);
}
void CGSurfaceManager::LEQ_FORK(CreateTexture3D)(SGTextureData &texture, unsigned __int64 width, unsigned __int64 height, unsigned __int64 depth, unsigned __int64 &memsize, unsigned __int64 nmips,
                                       ETextureFormat fmt, unsigned int, unsigned int rendertarget, unsigned int computetarget, unsigned int, CAllocator &, const void *data, const char *name)
{
    SImageInit init = {kVkFormat[fmt], (uint32_t)width, (uint32_t)height, (uint32_t)depth, (uint32_t)nmips};
    init.volume = true, init.target = rendertarget, init.written = computetarget;
    MakeTexture(texture, init, VK_IMAGE_VIEW_TYPE_3D, data, memsize, name);
}
void CGSurfaceManager::LEQ_FORK(CreateTexture3D)(SGTextureData &texture, unsigned __int64 width, unsigned __int64 height, unsigned __int64 depth, unsigned __int64 &memsize, unsigned __int64 nmips,
                                       ETextureFormat fmt, unsigned int computetarget, unsigned int autogenmips, SGRTAllocator &allocator, const char *name)
{
    CreateTexture3D(texture, width, height, depth, memsize, nmips, fmt, 0, 0, computetarget, autogenmips, *allocator.allocator, nullptr, name);
}
SGTextureData CGSurfaceManager::LEQ_FORK(CreateCubeTexture)(unsigned __int64 size, ETextureFormat fmt, unsigned __int64 nmips, const void *init, unsigned __int64 &memsize, unsigned __int64 arrayslices,
                                                  unsigned int forcearraytexture, CAllocator &allocator, const char *name)
{
    SGTextureData result;
    CreateTexture2D(result, size, size, memsize, fmt, nmips, 0, 0, 1, arrayslices, 0, 0, (EMSAAMode)0, (EEQAASamples)5, forcearraytexture, allocator, init, name);
    return result;
}

void CGSurfaceManager::LEQ_FORK(CreateTexture2DArraySlices)(const SGTextureData &base, SGTextureData *slices, unsigned __int64, const char *)
{
    if (SView *v = Object(base))
        for (uint32_t i = 0; i < v->image->layers; ++i)
            slices[i].texture.data = Handle<ID3D11ShaderResourceView>(ViewImage(v->image, VK_IMAGE_VIEW_TYPE_2D_ARRAY, v->format, v->aspect, i, 1, v->image->mips));
}
void CGSurfaceManager::LEQ_FORK(CloneTex2DDescriptor)(SGTextureData &dst, const SGTextureData &src, const char *)
{
    dst.texture = src.texture;
    if (dst.texture.data)
        ++Object(dst)->refs;
}

// The main memory side of a texture: only the first mip of one layer (CGTextureResource), as a buffer
void CGSurfaceManager::LEQ_FORK(CreateStagingTexture)(SGTextureBuffer &texture, unsigned __int64 width, unsigned __int64 height, ETextureFormat fmt, CAllocator &)
{
    const unsigned __int64 edge = IsBlock(kVkFormat[fmt]) ? 4 : 1, row = (width + edge - 1) / edge * GetTextureFormatSize(fmt);
    texture.data = Handle<ID3D11Texture2D>(CreateBuffer((uint32_t)(row * ((height + edge - 1) / edge)), (uint32_t)row, true, false, nullptr));
}
void *CGSurfaceManager::LEQ_FORK(Lock)(const SGTextureBuffer &texture, unsigned int &pitch)
{
    SBuffer *b = reinterpret_cast<SBuffer *>(texture.data);
    pitch = b->stride;
    return Map(b);
}
void CGSurfaceManager::LEQ_FORK(Unlock)(const SGTextureBuffer &) {}
void CGSurfaceManager::LEQ_FORK(DestroyStagingTexture)(SGTextureBuffer &texture) { Release(reinterpret_cast<SBuffer *>(texture.data)), texture.data = nullptr; }

// ---- targets

static VkImageViewType TargetType(uint32_t layers) { return layers > 1 ? VK_IMAGE_VIEW_TYPE_2D_ARRAY : VK_IMAGE_VIEW_TYPE_2D; }

SGRenderTarget CGSurfaceManager::LEQ_FORK(CreateRenderTargetFromTexture)(const SGTextureData &texture, ETextureFormat format, EMSAAMode, EEQAASamples, const char *)
{
    SView *v = Object(texture);
    return v ? SGRenderTarget(Handle<ID3D11RenderTargetView>(ViewImage(v->image, TargetType(v->image->layers), kVkFormat[format], VK_IMAGE_ASPECT_COLOR_BIT, 0, v->image->layers))) : SGRenderTarget();
}
void CGSurfaceManager::LEQ_FORK(CreateRenderTargetArrayFromTexture)(const SGTextureData &texture, ETextureFormat format, EMSAAMode, EEQAASamples, SGRenderTarget *const rts, const char *)
{
    if (SView *v = Object(texture))
        for (uint32_t i = 0; i < v->image->layers; ++i)
            rts[i] = SGRenderTarget(Handle<ID3D11RenderTargetView>(ViewImage(v->image, VK_IMAGE_VIEW_TYPE_2D, kVkFormat[format], VK_IMAGE_ASPECT_COLOR_BIT, i)));
}
SGRenderTarget CGSurfaceManager::LEQ_FORK(CreateRenderTargetFromDepthTarget)(const SGDepthTarget &) { return SGRenderTarget(); }
SGTextureOutput CGSurfaceManager::LEQ_FORK(CreateOutputTexture)(SGTextureData tex, ETextureFormat format, const char *)
{
    SGTextureOutput output;
    SView *v = Object(tex);
    const VkImageViewType type = v && v->image->type == VK_IMAGE_TYPE_3D ? VK_IMAGE_VIEW_TYPE_3D : TargetType(v ? v->image->layers : 1);
    output.data = v ? Handle<ID3D11UnorderedAccessView>(ViewImage(v->image, type, kVkFormat[format], VK_IMAGE_ASPECT_COLOR_BIT, 0, v->image->layers)) : nullptr;
    return output;
}

static SGDepthTargetData DepthView(SImage *image, uint32_t layer, uint32_t layers, bool readDepth, bool readStencil)
{
    SView *v = ViewImage(image, TargetType(layers), image->format, image->aspect, layer, layers);
    if (v)
        v->readDepth = readDepth, v->readStencil = readStencil;
    return SGDepthTargetData(Handle<ID3D11DepthStencilView>(v));
}
SGDepthTargetData CGSurfaceManager::LEQ_FORK(CreateDepthBuffer)(unsigned __int64 width, unsigned __int64 height, unsigned __int64 arraysize, SGTextureData &texture, SGTextureData &stenciltexture,
                                                      SGBufferInput &htilebuffer, SGDepthTargetData *readonlydepth, unsigned __int64 &memsize, ETextureFormat fmt, unsigned int textureinput,
                                                      unsigned int shadowbuffer, unsigned int, unsigned int, EMSAAMode msaamode, SGRTAllocator &, const char *name)
{
    memsize = 0;
    htilebuffer = SGBufferInput();
    SImageInit init = {kVkFormat[fmt], (uint32_t)width, (uint32_t)height};
    init.layers = (uint32_t)arraysize, init.samples = kSamples[msaamode], init.target = true, init.sampled = textureinput || shadowbuffer;
    SImage *image = CreateImage(init);
    if (!image) {
        ::NLeq::Log("[ERROR] vk: no depth buffer %s", name ? name : "");
        return SGDepthTargetData();
    }
    NameImage(image, name);
    memsize = width * height * GetTextureFormatSize(fmt) * arraysize;
    const SGDepthTargetData depth = DepthView(image, 0, init.layers, false, false);
    const bool stencil = image->aspect & VK_IMAGE_ASPECT_STENCIL_BIT;
    if (readonlydepth) {
        if (shadowbuffer)
            readonlydepth[0] = readonlydepth[1] = readonlydepth[2] = depth;  // the same handle: DestroyDepthBuffer knows
        else {
            readonlydepth[0] = DepthView(image, 0, init.layers, true, stencil);
            readonlydepth[1] = DepthView(image, 0, init.layers, true, false);
            readonlydepth[2] = DepthView(image, 0, init.layers, false, stencil);
        }
    }
    if (init.sampled) {
        texture = SGTextureData(Handle<ID3D11ShaderResourceView>(ViewImage(image, TargetType(init.layers), image->format, VK_IMAGE_ASPECT_DEPTH_BIT, 0, init.layers)));
        if (stencil)
            stenciltexture = SGTextureData(Handle<ID3D11ShaderResourceView>(ViewImage(image, TargetType(init.layers), image->format, VK_IMAGE_ASPECT_STENCIL_BIT, 0, init.layers)));
    }
    Release(image);
    return depth;
}
void CGSurfaceManager::LEQ_FORK(CreateDepthBufferArraySlices)(SGDepthTargetData base, SGDepthTargetData *const slices, const char *)
{
    if (SView *v = Object(base))
        for (uint32_t i = 0; i < v->image->layers; ++i)
            slices[i] = DepthView(v->image, i, 1, false, false);
}

// ---- reading back

SGReadbackTexture2D CGSurfaceManager::LEQ_FORK(CreateReadbackTexture2D)(unsigned __int64 width, unsigned __int64 height, unsigned int &rowpitch, ETextureFormat fmt, ETileMode, const char *)
{
    rowpitch = (unsigned int)width * GetTextureFormatSize(fmt);
    SGReadbackTexture2D result;
    result.data = Handle<ID3D11Texture2D>(CreateBuffer(rowpitch * (uint32_t)height, rowpitch, true, false, nullptr));
    return result;
}
SGReadbackBuffer CGSurfaceManager::LEQ_FORK(CreateReadbackBuffer)(unsigned __int64 size, const char *)
{
    SGReadbackBuffer result;
    result.data = Handle<ID3D11Buffer>(CreateBuffer((uint32_t)size, 4, true, false, nullptr));
    return result;
}
// The engine reads what it copied some frames ago (CGReadbackBuffer ...), so nobody waits for the GPU here
void *CGSurfaceManager::LEQ_FORK(Lock)(SGReadbackTexture2D &texture, unsigned int &pitch)
{
    SBuffer *b = reinterpret_cast<SBuffer *>(texture.data);
    pitch = b->stride;
    return b->Memory().mapped;
}
void *CGSurfaceManager::LEQ_FORK(Lock)(const SGReadbackBuffer &buffer) { return reinterpret_cast<SBuffer *>(buffer.data)->Memory().mapped; }
void CGSurfaceManager::LEQ_FORK(Unlock)(SGReadbackTexture2D &) {}
void CGSurfaceManager::LEQ_FORK(Unlock)(const SGReadbackBuffer &) {}

// ---- arguments of indirect draws

SGIndirectArgs CGSurfaceManager::LEQ_FORK(CreateIndirectArgs)(unsigned __int64 size, unsigned int, unsigned int useasbufferoutput, CAllocator &, const void *init, const char *)
{
    SGIndirectArgs result;
    result.data = Handle<ID3D11Buffer>(CreateBuffer((uint32_t)size, 4, false, useasbufferoutput, init));
    return result;
}
SGBufferOutput CGSurfaceManager::LEQ_FORK(CreateBufferOutputFromIndirectArgs)(const SGIndirectArgs &args)
{
    SGBufferOutput result;
    SBuffer *b = Object(args);
    result.data = b ? Handle<ID3D11UnorderedAccessView>(ViewBuffer(b, 0, b->size, VK_FORMAT_R32_UINT)) : nullptr;
    return result;
}

// ---- the end of things

template <class H> static void Drop(H &h) { Release(Object(h)), h = H(); }
void CGSurfaceManager::LEQ_FORK(DestroyTexture)(SGTextureData &t, unsigned int, unsigned int) { Drop(t); }
void CGSurfaceManager::LEQ_FORK(DestroyRenderTarget)(SGRenderTarget &t) { Drop(t); }
void CGSurfaceManager::LEQ_FORK(DestroyOutputTexture)(SGTextureOutput &t) { Drop(t); }
void CGSurfaceManager::LEQ_FORK(DestroyBufferOutput)(SGBufferOutput &b) { Drop(b); }
void CGSurfaceManager::LEQ_FORK(DestroyDepthBuffer)(SGDepthTargetData &d) { Drop(d); }
void CGSurfaceManager::LEQ_FORK(DestroyDepthBuffer)(SGDepthTargetData &depth, SGDepthTargetData *const readonlydepth, SGBufferInput &htilebuffer, unsigned int)
{
    if (!depth.data)
        return;
    for (int i = 0; i < 3; ++i)
        if (readonlydepth[i].data != depth.data)
            Drop(readonlydepth[i]);
        else
            readonlydepth[i] = SGDepthTargetData();
    Drop(depth);
    htilebuffer.data = nullptr;
}
void CGSurfaceManager::LEQ_FORK(DestroyIndirectArgs)(SGIndirectArgs &args) { Drop(args); }
void CGSurfaceManager::LEQ_FORK(DestroyReadbackTexture)(SGReadbackTexture2D &t) { Release(reinterpret_cast<SBuffer *>(t.data)), t.data = nullptr; }
void CGSurfaceManager::LEQ_FORK(DestroyReadbackBuffer)(SGReadbackBuffer &b) { Release(reinterpret_cast<SBuffer *>(b.data)), b.data = nullptr; }
void CGRawInterface::LEQ_FORK(DestroyInputBuffer)(SGBufferInput &b) { Drop(b); }

#ifdef LEQ_BOTH
void CGSurfaceManager::CopyImageToTarget_Vk(SGRenderTarget, const char *path)  // an image file on the screen (ccanvas.cpp). On Android a stub (port/vk/stubs.S)
{
    static bool said;
    if (!said)
        ::NLeq::Log("[ERROR] vk: CopyImageToTarget is not written, %s", path);
    said = true;
}
#endif

// ---- the display and the eyes
#ifdef LEQ_BOTH
}
#include "../../../../port/win/leq_vk_window.h"
#include "gs/cgrenderconfig.h"
#include "os/csyswindow.h"
namespace NRadEngine {
void EndBorderlessFullScreen(int *hwnd, SGDisplay &display, unsigned __int64 width, unsigned __int64 height);  // cgsurfacemanager_win7.cpp
static NLeqVk::SWindow *Window(const SGDisplay &display) { return reinterpret_cast<NLeqVk::SWindow *>(display.data); }

// Vulkan has no modes of its own for a whole screen: that is a window without a border over the monitor it is on
static void CoverMonitor(int *hwnd, SGDisplay &display, unsigned __int64 &width, unsigned __int64 &height)
{
    const HWND window = (HWND)hwnd;
    if (display.curmode == eWindowed) {
        RECT r;
        ::GetWindowRect(window, &r);
        display.savedpos = C2iVector(r.left, r.top);
        display.savedws = (unsigned int)::GetWindowLongPtrA(window, GWL_STYLE);
    }
    MONITORINFO info = {sizeof(info)};
    ::GetMonitorInfoA(::MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST), &info);
    const RECT m = info.rcMonitor;
    width = m.right - m.left, height = m.bottom - m.top;
    ::SetWindowLongPtrA(window, GWL_STYLE, WS_POPUP | WS_VISIBLE);
    ::SetWindowPos(window, NULL, m.left, m.top, (int)width, (int)height, 0);
}

SGDisplay CGSurfaceManager::CreateDisplay_Vk(int *hwnd, unsigned __int64 &width, unsigned __int64 &height, unsigned __int64 &memsize, ETextureFormat, EWindowMode mode)
{
    SGDisplay display;
    display.curmode = eWindowed;
    if (mode != eWindowed)
        CoverMonitor(hwnd, display, width, height);
    display.curmode = mode;
    display.data = reinterpret_cast<IDXGISwapChain *>(NLeqVk::OpenWindow(hwnd, (uint32_t)width, (uint32_t)height));
    memsize = width * height * 4;
    return display;
}
void CGSurfaceManager::ResizeDisplay_Vk(SGDisplay &display, unsigned __int64 &width, unsigned __int64 &height, unsigned __int64 &memsize, unsigned __int64 &, ETextureFormat, EWindowMode mode, int *hwnd)
{
    if (mode != eWindowed)
        CoverMonitor(hwnd, display, width, height);
    else if (display.curmode != eWindowed)
        EndBorderlessFullScreen(hwnd, display, width, height);
    else
        CSysWindow::SetClientAreaSize(hwnd, (unsigned int)width, (unsigned int)height);
    display.curmode = mode;
    NLeqVk::ResizeWindow(Window(display), (uint32_t)width, (uint32_t)height);
    memsize = width * height * 4;
}
void CGSurfaceManager::DestroyDisplay_Vk(SGDisplay &display)
{
    NLeqVk::CloseWindow(Window(display));
    display = SGDisplay();
}
unsigned __int64 CGSurfaceManager::PresentDisplay_Vk(SGDisplay &display, unsigned __int64, EWindowMode)
{
    if (CGRenderConfig::VREnabled())  // then CVR shows the mirror
        return 0;
    NLeqVk::CopyToWindow(Window(display), nullptr, CGRenderConfig::SyncInterval() != 0);
    NLeqVk::ShowWindow(Window(display));
    NLeqVk::Submit();  // when the window has no image to draw into
    return 0;
}
void leqVkMirror(const SGDisplay &display, const SGTexture &picture, unsigned int wait) { NLeqVk::CopyToWindow(Window(display), reinterpret_cast<SView *>(picture.data)->image, wait != 0); }  // cvr_win.cpp
void leqVkShowMirror(const SGDisplay &display) { NLeqVk::ShowWindow(Window(display)); }

SGRenderTarget CGSurfaceManager::CreateRenderTargetFromDisplay_Vk(const SGDisplay &display, unsigned __int64, ETextureFormat fmt, const char *)
{
    SImage *image = NLeqVk::WindowTarget(Window(display));
    return image ? SGRenderTarget(Handle<ID3D11RenderTargetView>(ViewImage(image, VK_IMAGE_VIEW_TYPE_2D, kVkFormat[fmt], VK_IMAGE_ASPECT_COLOR_BIT))) : SGRenderTarget();
}
#else  // No window: the headset shows the images of OpenXR

SGDisplay CGSurfaceManager::LEQ_FORK(CreateDisplay)(int *, unsigned __int64 &width, unsigned __int64 &height, unsigned __int64 &memsize, ETextureFormat fmt, EWindowMode mode)
{
    static int exists;  // CGDisplay only asks whether there is one
    SGDisplay display;
    display.data = reinterpret_cast<IDXGISwapChain *>(&exists);
    display.curmode = mode;
    memsize = 0;
    return display;
}
void CGSurfaceManager::LEQ_FORK(ResizeDisplay)(SGDisplay &display, unsigned __int64 &, unsigned __int64 &, unsigned __int64 &memsize, unsigned __int64 &, ETextureFormat, EWindowMode mode, int *)
{
    display.curmode = mode;
    memsize = 0;
}
void CGSurfaceManager::LEQ_FORK(DestroyDisplay)(SGDisplay &display) { display = SGDisplay(); }
unsigned __int64 CGSurfaceManager::LEQ_FORK(PresentDisplay)(SGDisplay &, unsigned __int64, EWindowMode) { return 0; }

// Passes that end in the "window" draw into a small image that nobody sees
SGRenderTarget CGSurfaceManager::LEQ_FORK(CreateRenderTargetFromDisplay)(const SGDisplay &, unsigned __int64, ETextureFormat fmt, const char *)
{
    SImageInit init = {kVkFormat[fmt], 16, 16};
    init.target = true;
    SImage *image = CreateImage(init);
    if (!image)
        return SGRenderTarget();
    const SGRenderTarget target(Handle<ID3D11RenderTargetView>(ViewImage(image, VK_IMAGE_VIEW_TYPE_2D, init.format, VK_IMAGE_ASPECT_COLOR_BIT)));
    Release(image);
    return target;
}
#endif

void leqVkEyeTarget(int index, C2iVector size, unsigned int format, SGRenderTarget &target, SGTexture &texture)  // cvr_win.cpp: the engine draws the eyes here
{
    SImageInit init = {kVkFormat[format], (uint32_t)size.x, (uint32_t)size.y};
    init.target = true;
    if (SImage *image = CreateImage(init)) {
        target.data = Handle<ID3D11RenderTargetView>(ViewImage(image, VK_IMAGE_VIEW_TYPE_2D, init.format, VK_IMAGE_ASPECT_COLOR_BIT));
        texture.data = Handle<ID3D11ShaderResourceView>(ViewImage(image, VK_IMAGE_VIEW_TYPE_2D, init.format, VK_IMAGE_ASPECT_COLOR_BIT));
        gEyes[index & 3] = image;  // the views hold it
        Release(image);
    }
}
void leqVkDropEyeTarget(SGRenderTarget &target, SGTexture &texture)
{
    for (SImage *&eye : gEyes)
        if (Object(target) && Object(target)->image == eye)
            eye = nullptr;
    Drop(target);
    Drop(texture);
}
}
