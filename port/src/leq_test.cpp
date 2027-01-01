#ifdef _WIN32
#include <winsock2.h>
#include <windows.h>
#pragma comment(lib, "ws2_32.lib")
#endif
#if defined(LEQ_VK) || defined(_WIN32)
#define LEQ_HAS_VK
#include "../vk/leq_vk_recorder.h"
#endif
#include "../../src/engine/libs/gs/leq_backend.h"
#include "leq_draws.h"
#include "leq_os.h"
// See leq_test.h
#include "leq_test.h"
#include "leq_platform.h"
#include <atomic>
#include <d3d11_1.h>
#include <math.h>
#include <condition_variable>
#include <errno.h>
#include <mutex>
#include <stddef.h>
#include <stdio.h>
#include <string>
#include <string.h>
#include <thread>
#include <vector>
#ifndef _WIN32
#include <pthread.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <time.h>
#include <unistd.h>
#endif

#ifdef _WIN32
#define LEQ_WRITE "wb"
#else
#define LEQ_WRITE "wbe"
#endif
namespace NLeq {
std::string GameCommand(const std::string &line);  // leq_game.cpp
std::string DrawCommand(const std::string &line);
std::string ProfCommand(const std::string &line);  // leq_prof.cpp
std::string SpikeCommand(const std::string &line);
std::string SpikeState();
void SpikeSkip();

static std::mutex gLock;
static std::condition_variable gDone;
static STestInput gInput;
static int gButtonFrames;
static std::string gShot, gCommand, gReply;
static bool gShotPending, gCommandPending, gShotFull;
static std::atomic<uint64_t> gFrames, gGameFrames;
static double gLast;
static float gWorst, gHz;

static double Now() { return MonotonicNow() * 1e-9; }
STestInput TestInput() {
    std::lock_guard<std::mutex> l(gLock);
    return gInput;
}

std::atomic<bool> gWorn;
static float gRealHead[8];  // position, orientation, speed of turning in rad/s
static bool gRealValid;
static uint64_t gRealSeen;
static std::atomic<bool> gPretendWorn;  // command "wear": as if the real head kept turning

void TestRealHead(const float *position, const float *orientation, float turn, bool valid) {
    static int moving;
    static double said;
    if (gPretendWorn)
        turn = 1;
    bool overridden, worn = false;
    {
        std::lock_guard<std::mutex> l(gLock);
        memcpy(gRealHead, position, 12);
        memcpy(gRealHead + 3, orientation, 16);
        gRealHead[7] = turn;
        gRealValid = valid;
        ++gRealSeen;
        overridden = gInput.head.on;
        // A headset on a table: below 0.02 rad/s. A jump of the tracking lasts one frame.
        moving = valid && turn > 0.4f ? moving + 1 : moving > 0 ? moving - 1 : 0;
        if (overridden && moving >= 20) {
            gInput = STestInput();
            gButtonFrames = 0;
            gWorn = worn = true;
        }
    }
    if (worn)
        Log("test: the headset is being worn, the player has the head and the hands now");
    const double t = Now();
    if (!overridden && t - said > 5) {
        said = t;
        Log("head %.3f %.3f %.3f, orientation %.3f %.3f %.3f %.3f, %.2f rad/s%s", position[0], position[1], position[2], orientation[0], orientation[1], orientation[2], orientation[3], turn,
            valid ? "" : ", NOT TRACKED");
    }
}

static bool WriteBmp(const char *path, const void *data, size_t pitch, uint32_t w, uint32_t h, bool packed) {
    const uint32_t row = (w * 3 + 3) & ~3u;
    std::vector<uint8_t> out(54 + (size_t)row * h);
    uint8_t *b = out.data();
    const uint32_t size = (uint32_t)out.size(), v[] = {54, 40, w, (uint32_t)-(int)h};
    b[0] = 'B', b[1] = 'M';
    memcpy(b + 2, &size, 4);
    memcpy(b + 10, v, 16);
    b[26] = 1, b[28] = 24;
    auto srgb = [](uint32_t x, int mantissa) {  // unsigned 11 and 10 bit floats, to sRGB
        const float m = (float)(x & ((1 << mantissa) - 1)) / (1 << mantissa);
        const int e = x >> mantissa;
        const float f = e ? ldexpf(1 + m, e - 15) : ldexpf(m, -14);
        const float s = f <= 0.0031308f ? 12.92f * f : 1.055f * powf(f, 1 / 2.4f) - 0.055f;
        return (uint8_t)(s >= 1 ? 255 : s * 255 + 0.5f);
    };
    for (uint32_t y = 0; y < h; ++y) {
        const uint8_t *s = (const uint8_t *)data + (size_t)pitch * y;
        uint8_t *d = b + 54 + (size_t)row * y;
        for (uint32_t x = 0; x < w; ++x, s += 4, d += 3) {
            if (packed) {
                uint32_t p;
                memcpy(&p, s, 4);
                d[2] = srgb(p & 0x7ff, 6), d[1] = srgb(p >> 11 & 0x7ff, 6), d[0] = srgb(p >> 22, 5);
            } else
                d[0] = s[2], d[1] = s[1], d[2] = s[0];
        }
    }
    FILE *f = fopen(path, LEQ_WRITE);
    const bool ok = f && fwrite(b, 1, out.size(), f) == out.size();
    if (f)
        fclose(f);
    return ok;
}
#ifdef LEQ_HAS_VK
static bool SaveBmp(NLeqVk::SImage *image, const char *path) {  // the whole picture
    const uint32_t w = image->size.width, h = image->size.height;
    NLeqVk::SBuffer *const copy = NLeqVk::CreateBuffer(w * h * 4, 4, true, false, nullptr);
    if (!copy)
        return false;
    NLeqVk::Recorder().CopyToBuffer(copy, image);
    bool ok = NLeqVk::Submit();
    NLeqVk::WaitIdle();
    ok = ok && WriteBmp(path, copy->Memory().mapped, w * 4, w, h, image->format == VK_FORMAT_B10G11R11_UFLOAT_PACK32);
    NLeqVk::Release(copy);
    return ok;
}
#endif
static bool SaveBmp(ID3D11Device *device, ID3D11Texture2D *texture, const char *path, int width, int height, bool full) {
    D3D11_TEXTURE2D_DESC desc;
    texture->GetDesc(&desc);
    D3D11_TEXTURE2D_DESC sd = desc;
    if (!full) {
        if (width <= 0 || height <= 0 || (UINT)width > desc.Width || (UINT)height > desc.Height || (width & 1))
            return false;
        sd.Width = width;
        sd.Height = height;
    }
    sd.Usage = D3D11_USAGE_STAGING;
    sd.BindFlags = 0;
    sd.MiscFlags = 0;
    sd.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    ID3D11Texture2D *staging = nullptr;
    if (FAILED(device->CreateTexture2D(&sd, nullptr, &staging)))
        return false;
    ID3D11DeviceContext *ctx = nullptr;
    device->GetImmediateContext(&ctx);
    const D3D11_BOX box = {0, 0, 0, sd.Width, sd.Height, 1};
    ctx->CopySubresourceRegion(staging, 0, 0, 0, 0, texture, 0, &box);
    D3D11_MAPPED_SUBRESOURCE map = {};
    bool ok = SUCCEEDED(ctx->Map(staging, 0, D3D11_MAP_READ, 0, &map));
    if (ok) {
        ok = WriteBmp(path, map.pData, map.RowPitch, sd.Width, sd.Height, desc.Format == DXGI_FORMAT_R11G11B10_FLOAT);
        ctx->Unmap(staging, 0);
    }
    ctx->Release();
    staging->Release();
    return ok;
}

// Render targets of the engine, for "rt all" and "rt PART-OF-A-NAME": one file rts.bin with, for each target, a header
struct SRt {
    ID3D11Resource *texture;
    std::string name;
};
static std::vector<SRt> gRts, gBuffers;
static std::string gRtWanted;
static bool gRtPending, gRtBuffers;

// The list holds no reference: this object hangs on the texture as private data and takes it off the list when the texture dies.
struct SRtTag : IUnknown {
    ID3D11Resource *texture;
    std::vector<SRt> *list;
    std::atomic<uint32_t> refs{1};
    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID, void **out) override {
        *out = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override {
        const uint32_t n = --refs;
        if (!n) {
            {
                std::lock_guard<std::mutex> l(gLock);
                for (size_t i = 0; i < list->size(); ++i)
                    if ((*list)[i].texture == texture) {
                        list->erase(list->begin() + i);
                        break;
                    }
            }
            delete this;
        }
        return n;
    }
};

static void Register(std::vector<SRt> &list, ID3D11Resource *texture, const char *name) {
    static const GUID kTag = {0x6c657174, 0x6573, 0x7400, {0x72, 0x74, 0, 0, 0, 0, 0, 1}};
    SRtTag *tag = new SRtTag;
    tag->texture = texture;
    tag->list = &list;
    {
        std::lock_guard<std::mutex> l(gLock);
        list.push_back({texture, name ? name : "?"});
    }
    texture->SetPrivateDataInterface(kTag, tag);
    tag->Release();
}
void TestTexture(ID3D11Texture2D *texture, const char *name) { Register(gRts, texture, name); }
void TestBuffer(ID3D11Buffer *buffer, const char *name) { Register(gBuffers, buffer, name); }

int gLessEqual;
int gStateSort = 3;
int gFewTriangles;
int gAllSlices;
int gNoPrepass;
bool gWholeTargets;
static std::atomic<int> gDrawnW, gDrawnH;
void DrawnSize(int w, int h) { gDrawnW = w, gDrawnH = h; }
void CopyDrawn(ID3D11DeviceContext *ctx, ID3D11Resource *dst, ID3D11Resource *src, int w, int h) {
    if (!w)
        w = gDrawnW, h = gDrawnH;
    D3D11_TEXTURE2D_DESC desc, from;
    static_cast<ID3D11Texture2D *>(dst)->GetDesc(&desc);
    static_cast<ID3D11Texture2D *>(src)->GetDesc(&from);
    if (gWholeTargets || w <= 0 || h <= 0 || (UINT)w > desc.Width || (UINT)h > desc.Height ||
        (UINT)w > from.Width || (UINT)h > from.Height) {
        if (desc.Width == from.Width && desc.Height == from.Height)
            ctx->CopyResource(dst, src);
        return;
    }
    auto copy = [&](int x, int y, int left, int top) {
        const D3D11_BOX box = {(UINT)left, (UINT)top, 0, (UINT)w, (UINT)h, 1};
        if (x < (int)desc.Width && y < (int)desc.Height)
            ctx->CopySubresourceRegion(dst, 0, x, y, 0, src, 0, &box);
    };
    copy(0, 0, 0, 0);
    // The last column and row once more, outside: the compositor of the headset and the temporal filter read up to one texel past the edge
    copy(w, 0, w - 1, 0);
    copy(0, h, 0, h - 1);
    copy(w, h, w - 1, h - 1);
}
void CopyDrawn(ID3D11DeviceContext *ctx, ID3D11ShaderResourceView *dst, ID3D11ShaderResourceView *src, int w, int h) {
#ifdef LEQ_VK
    NLeqVk::SImage *const to = ((NLeqVk::SView *)dst)->image, *const from = ((NLeqVk::SView *)src)->image;
    if (!w)
        w = gDrawnW, h = gDrawnH;
    if (gWholeTargets || w <= 0 || h <= 0)
        w = to->size.width, h = to->size.height;
    NLeqVk::CRecorder &r = NLeqVk::Recorder();
    r.CopyRegion(to, 0, 0, from, 0, 0, w, h);
    r.CopyRegion(to, w, 0, from, w - 1, 0, 1, h);  // the edge once more, as below
    r.CopyRegion(to, 0, h, from, 0, h - 1, w, 1);
    r.CopyRegion(to, w, h, from, w - 1, h - 1, 1, 1);
    return;
#endif
    ID3D11Resource *d = nullptr, *s = nullptr;
    dst->GetResource(&d);
    src->GetResource(&s);
    CopyDrawn(ctx, d, s, w, h);
    d->Release();
    s->Release();
}

// Use two spare columns between the sub-images. Return the offset for this
// specific copy, so changing the switch cannot desynchronise xrEndFrame.
int CopyEyes(ID3D11DeviceContext *ctx, ID3D11Texture2D *dst, ID3D11Texture2D *src) {
    const int w = gDrawnW, h = gDrawnH;
    if (!gGutter || gWholeTargets) {
        CopyDrawn(ctx, dst, src, w, h);
        return 0;
    }
    D3D11_TEXTURE2D_DESC d, s;
    dst->GetDesc(&d);
    src->GetDesc(&s);
    if (w <= 0 || h <= 0 || (w & 1) || (UINT)w+3 > d.Width ||
        (UINT)h > d.Height || (UINT)w > s.Width || (UINT)h > s.Height) {
        CopyDrawn(ctx, dst, src, w, h);
        return 0;
    }
    const UINT split = w/2;
    auto copy = [&](UINT x, UINT left, UINT right) {
        D3D11_BOX box = {left, 0, 0, right, (UINT)h, 1};
        ctx->CopySubresourceRegion(dst, 0, x, 0, 0, src, 0, &box);
        if ((UINT)h < d.Height) {
            box.top = h-1;
            ctx->CopySubresourceRegion(dst, 0, x, h, 0, src, 0, &box);
        }
    };
    copy(0, 0, split);
    copy(split, split-1, split);
    copy(split+1, split, split+1);
    copy(split+2, split, w);
    copy(w+2, w-1, w);
    return 2;
}

// Linear upsampling reaches half a texel past the drawn rectangle. Stage the
// last column and row through the now idle refraction map (D3D11 forbids self-copy).
void PadBloom(ID3D11DeviceContext *ctx, ID3D11ShaderResourceView *bloom, ID3D11ShaderResourceView *scratch, unsigned w, unsigned h) {
    if (!w || !h || !bloom || !scratch)
        return;
#ifdef LEQ_VK
    NLeqVk::SImage *const to = ((NLeqVk::SView *)bloom)->image, *const by = ((NLeqVk::SView *)scratch)->image;
    for (int k = 1; k < 4 && to->format == by->format; ++k) {
        const int dx = k & 1, dy = k >> 1, x = dx ? w - 1 : 0, y = dy ? h - 1 : 0;
        NLeqVk::Recorder().CopyRegion(by, x, y, to, x, y, w - x, h - y);
        NLeqVk::Recorder().CopyRegion(to, x + dx, y + dy, by, x, y, w - x, h - y);
    }
    return;
#endif
    ID3D11Resource *b, *s;
    bloom->GetResource(&b);
    scratch->GetResource(&s);
    D3D11_TEXTURE2D_DESC bd, sd;
    static_cast<ID3D11Texture2D *>(b)->GetDesc(&bd);
    static_cast<ID3D11Texture2D *>(s)->GetDesc(&sd);
    if (s != b && bd.Format == DXGI_FORMAT_R11G11B10_FLOAT && bd.Format == sd.Format &&
        bd.SampleDesc.Count == 1 && sd.SampleDesc.Count == 1 &&
        w <= bd.Width && h <= bd.Height && w <= sd.Width && h <= sd.Height) {
        auto extend = [&](UINT dx, UINT dy) {
            const D3D11_BOX box = {dx ? w-1 : 0, dy ? h-1 : 0, 0, w, h, 1};
            if (!dx || !dy)
                ctx->CopySubresourceRegion(s, 0, box.left, box.top, 0, b, 0, &box);
            ctx->CopySubresourceRegion(b, 0, box.left+dx, box.top+dy, 0, s, 0, &box);
        };
        if (w < bd.Width) extend(1, 0);
        if (h < bd.Height) extend(0, 1);
        if (w < bd.Width && h < bd.Height) extend(1, 1);
    }
    s->Release();
    b->Release();
}

// Command "edge": paints the part of every colour target that the dynamic resolution does not use in magenta, once. What is still magenta
// some frames later (rt, shot) was not written; magenta in the picture was read from there.
static bool gEdgePending;
static std::string PaintEdges(ID3D11Device *device) {
    std::vector<SRt> rts;
    uint32_t ew = 0, eh = 0;
    {
        std::lock_guard<std::mutex> l(gLock);
        rts = gRts;
    }
    for (SRt &rt : rts)
        if (!rt.name.compare(0, 4, "eye ")) {
            D3D11_TEXTURE2D_DESC desc;
            static_cast<ID3D11Texture2D *>(rt.texture)->GetDesc(&desc);
            ew = desc.Width, eh = desc.Height;
        }
    if (!ew || !gDrawnW)
        return "error no eye texture";
    ID3D11DeviceContext *ctx = nullptr;
    ID3D11DeviceContext1 *ctx1 = nullptr;
    device->GetImmediateContext(&ctx);
    ctx->QueryInterface(__uuidof(ID3D11DeviceContext1), (void **)&ctx1);
    int n = 0;
    for (SRt &rt : rts) {
        D3D11_TEXTURE2D_DESC desc;
        static_cast<ID3D11Texture2D *>(rt.texture)->GetDesc(&desc);
        ID3D11RenderTargetView *view = nullptr;
        // targets with the shape of the eyes only: shadow maps and tables have no unused part
        const bool eyes = desc.Width * 2 >= ew / 16 && desc.Width <= ew && fabsf((float)desc.Width * eh / ((float)desc.Height * ew) - 1) < 0.1f;
        if (!ctx1 || !eyes || !(desc.BindFlags & D3D11_BIND_RENDER_TARGET) || FAILED(device->CreateRenderTargetView(rt.texture, nullptr, &view)))
            continue;
        LONG w = (LONG)ceilf((float)gDrawnW * desc.Width / ew), h = (LONG)ceilf((float)gDrawnH * desc.Height / eh);
        if (gStrictEdge) {
            // Match the engine's integer division on half, quarter and eighth targets.
            unsigned d = 1;
            while (d <= 8 && (desc.Width*d != ew || desc.Height*d != eh))
                d *= 2;
            w = gDrawnW / (int)d;
            h = gDrawnH / (int)d;
            if (d > 8 || w <= 0 || h <= 0 || w > (LONG)desc.Width || h > (LONG)desc.Height ||
                (w == (LONG)desc.Width && h == (LONG)desc.Height)) {
                view->Release();
                continue;
            }
        }
        const D3D11_RECT rects[2] = {{w, 0, (LONG)desc.Width, (LONG)desc.Height}, {0, h, w, (LONG)desc.Height}};
        const float magenta[4] = {4, 0, 4, 1};
        ctx1->ClearView(view, magenta, rects, 2);
        view->Release();
        Log("edge: painted '%s' %ux%u outside of %dx%d", rt.name.c_str(), desc.Width, desc.Height, (int)w, (int)h);
        ++n;
    }
    if (ctx1)
        ctx1->Release();
    ctx->Release();
    return "ok " + std::to_string(n) + " targets, drawn " + std::to_string(gDrawnW) + "x" + std::to_string(gDrawnH) + " of " + std::to_string(ew) + "x" + std::to_string(eh);
}

static std::string DumpBuffers(ID3D11Device *device, const std::string &want) {  // the first 16 words of each, to the log
    std::vector<SRt> list;
    {
        std::lock_guard<std::mutex> l(gLock);
        list = gBuffers;
    }
    ID3D11DeviceContext *ctx = nullptr;
    device->GetImmediateContext(&ctx);
    int n = 0;
    for (SRt &b : list) {
        if (want != "all" && b.name.find(want) == std::string::npos)
            continue;
        ID3D11Buffer *buffer = static_cast<ID3D11Buffer *>(b.texture), *staging = nullptr;
        D3D11_BUFFER_DESC desc;
        buffer->GetDesc(&desc);
        D3D11_BUFFER_DESC sd = {desc.ByteWidth, D3D11_USAGE_STAGING, 0, D3D11_CPU_ACCESS_READ, 0, 0};
        D3D11_MAPPED_SUBRESOURCE map = {};
        if (FAILED(device->CreateBuffer(&sd, nullptr, &staging)))
            continue;
        ctx->CopyResource(staging, buffer);
        if (SUCCEEDED(ctx->Map(staging, 0, D3D11_MAP_READ, 0, &map))) {
            std::string text;
            size_t used = 0;
            for (uint32_t i = 0; i < desc.ByteWidth / 4; ++i) {
                uint32_t v;
                float f;
                memcpy(&v, (const uint8_t *)map.pData + i * 4, 4);
                memcpy(&f, &v, 4);
                used += v != 0;
                char word[48];
                snprintf(word, sizeof(word), " %x(%.4g)", v, f);
                if (i < 16)
                    text += word;
            }
            Log("buffer '%s' %u bytes, %zu words not zero:%s", b.name.c_str(), desc.ByteWidth, used, text.c_str());
            ctx->Unmap(staging, 0);
            ++n;
        }
        staging->Release();
    }
    ctx->Release();
    return "ok " + std::to_string(n) + " buffers in the log";
}

static uint32_t TexelSize(uint32_t f) {  // DXGI_FORMAT; 0: not dumped
    return f >= 1 && f <= 4 ? 16 : f >= 9 && f <= 22 ? 8 : f >= 23 && f <= 47 ? 4 : f >= 48 && f <= 59 ? 2 : f >= 60 && f <= 65 ? 1 : f == 67 || (f >= 87 && f <= 93) ? 4 : 0;
}

#ifdef LEQ_HAS_VK
static uint32_t DxgiFormat(VkFormat f) {  // of the targets, for rtview.py; 0: a block format, only counted
    static const struct { VkFormat vk; uint32_t dx; } k[] = {
        {VK_FORMAT_R32G32B32A32_SFLOAT, 2}, {VK_FORMAT_R16G16B16A16_SFLOAT, 10}, {VK_FORMAT_R16G16B16A16_UNORM, 11}, {VK_FORMAT_R32G32_SFLOAT, 16}, {VK_FORMAT_A2B10G10R10_UNORM_PACK32, 24},
        {VK_FORMAT_B10G11R11_UFLOAT_PACK32, 26}, {VK_FORMAT_R8G8B8A8_UNORM, 28}, {VK_FORMAT_R8G8B8A8_SRGB, 29}, {VK_FORMAT_R16G16_SFLOAT, 34}, {VK_FORMAT_R16G16_UNORM, 35}, {VK_FORMAT_R16G16_SNORM, 37},
        {VK_FORMAT_D32_SFLOAT, 40}, {VK_FORMAT_R32_SFLOAT, 41}, {VK_FORMAT_R32_UINT, 42}, {VK_FORMAT_D24_UNORM_S8_UINT, 45}, {VK_FORMAT_R8G8_UNORM, 49}, {VK_FORMAT_R16_SFLOAT, 54},
        {VK_FORMAT_D16_UNORM, 55}, {VK_FORMAT_R16_UNORM, 56}, {VK_FORMAT_R8_UNORM, 61}, {VK_FORMAT_R8_UINT, 62}, {VK_FORMAT_B8G8R8A8_UNORM, 87}, {VK_FORMAT_B8G8R8A8_SRGB, 91}};
    for (const auto &e : k)
        if (e.vk == f)
            return e.dx;
    return 0;
}
static std::string DumpTargets(const std::string &want) {
    const std::string path = std::string(DataRoot()) + "/rts.bin";
    FILE *f = fopen(path.c_str(), LEQ_WRITE);
    if (!f)
        return "error cannot write " + path;
    int n = 0;
    for (NLeqVk::SImage *image : NLeqVk::NamedImages()) {
        if (want == "all" || image->name.find(want) != std::string::npos) {
            const uint32_t format = DxgiFormat(image->format), size = TexelSize(format), w = image->size.width, h = image->size.height;
            uint32_t step = 1;
            while (want == "all" && w / step > 640)
                ++step;
            struct {
                uint32_t magic;
                char name[64];
                uint32_t format, width, height, slices, step, samples, texel, written;
            } head = {0x5452514c, "", format, w, h, image->layers, step, (uint32_t)image->samples, size, 0};
            snprintf(head.name, sizeof(head.name), "%s", image->name.c_str());
            const bool can = image->samples == VK_SAMPLE_COUNT_1_BIT && image->layout != VK_IMAGE_LAYOUT_UNDEFINED;
            if (can && size)
                head.written = image->layers < 2 ? 1 : 2;
            fwrite(&head, sizeof(head), 1, f);
            const uint32_t shown = can ? size ? head.written : image->layers : 0;
            size_t used = 0;
            for (uint32_t s = 0; s < shown; ++s) {
                const uint32_t bytes = size ? w * h * size : (w + 3) / 4 * ((h + 3) / 4) * NLeqVk::BlockBytes(image->format);
                NLeqVk::SBuffer *const copy = NLeqVk::CreateBuffer(bytes, 4, true, false, nullptr);
                if (!copy)
                    break;
                NLeqVk::Recorder().CopyToBuffer(copy, image, s);
                NLeqVk::Submit();
                NLeqVk::WaitIdle();
                const uint8_t *const from = (const uint8_t *)copy->Memory().mapped;
                std::vector<uint8_t> row(size * ((w + step - 1) / step));
                for (uint32_t y = 0; size && y < h; y += step) {
                    for (uint32_t x = 0, o = 0; x < w; x += step, o += size)
                        memcpy(&row[o], from + ((size_t)y * w + x) * size, size);
                    fwrite(row.data(), 1, row.size(), f);
                }
                for (uint32_t i = 0; !size && i < bytes; i += 16)
                    used += from[i] || from[i + 7];
                NLeqVk::Release(copy);
            }
            if (!size)
                Log("texture '%s' %u x %u, %u layers, Vulkan format %d: %zu blocks not zero in the first mip", image->name.c_str(), w, h, image->layers, image->format, used);
            ++n;
        }
        NLeqVk::Release(image);
    }
    fclose(f);
    return "ok " + std::to_string(n) + " targets in " + path;
}
#endif

static std::string DumpTargets(ID3D11Device *device, const std::string &want) {
    const std::string path = std::string(DataRoot()) + "/rts.bin";
    FILE *f = fopen(path.c_str(), LEQ_WRITE);
    if (!f)
        return "error cannot write " + path;
    std::vector<SRt> rts;
    {
        std::lock_guard<std::mutex> l(gLock);
        rts = gRts;  // both the engine's render thread and this call run between frames, so that none of them dies meanwhile
    }
    ID3D11DeviceContext *ctx = nullptr;
    device->GetImmediateContext(&ctx);
    int n = 0;
    for (SRt &rt : rts) {
        if (want != "all" && rt.name.find(want) == std::string::npos)
            continue;
        D3D11_TEXTURE2D_DESC desc;
        ID3D11Texture2D *const texture = static_cast<ID3D11Texture2D *>(rt.texture);
        texture->GetDesc(&desc);
        const uint32_t size = TexelSize(desc.Format), slices = desc.ArraySize < 2 ? 1 : 2;
        uint32_t step = 1;
        while (want == "all" && desc.Width / step > 640)
            ++step;
        struct {
            uint32_t magic;
            char name[64];
            uint32_t format, width, height, slices, step, samples, texel, written;
        } head = {0x5452514c, "", desc.Format, desc.Width, desc.Height, desc.ArraySize, step, desc.SampleDesc.Count, size, 0};
        snprintf(head.name, sizeof(head.name), "%s", rt.name.c_str());
        ID3D11Texture2D *source = texture, *resolved = nullptr, *staging = nullptr;
        if (desc.SampleDesc.Count > 1) {
            D3D11_TEXTURE2D_DESC rd = desc;
            rd.SampleDesc.Count = 1, rd.SampleDesc.Quality = 0, rd.BindFlags = D3D11_BIND_RENDER_TARGET;
            source = nullptr;
            if (!(desc.BindFlags & D3D11_BIND_DEPTH_STENCIL) && SUCCEEDED(device->CreateTexture2D(&rd, nullptr, &resolved))) {
                ctx->ResolveSubresource(resolved, 0, texture, 0, desc.Format);
                source = resolved;
            }
        }
        D3D11_TEXTURE2D_DESC sd = desc;
        sd.Usage = D3D11_USAGE_STAGING, sd.BindFlags = 0, sd.MiscFlags = 0, sd.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
        sd.SampleDesc.Count = 1, sd.SampleDesc.Quality = 0, sd.MipLevels = 1, sd.ArraySize = 1;
        if (source && size && SUCCEEDED(device->CreateTexture2D(&sd, nullptr, &staging)))
            head.written = resolved ? 1 : slices;
        fwrite(&head, sizeof(head), 1, f);
        for (uint32_t s = 0; s < head.written; ++s) {
            ctx->CopySubresourceRegion(staging, 0, 0, 0, 0, source, s * desc.MipLevels, nullptr);
            D3D11_MAPPED_SUBRESOURCE map = {};
            const bool ok = SUCCEEDED(ctx->Map(staging, 0, D3D11_MAP_READ, 0, &map));
            std::vector<uint8_t> row(size * ((desc.Width + step - 1) / step));
            for (uint32_t y = 0; y < desc.Height; y += step) {
                for (uint32_t x = 0, o = 0; ok && x < desc.Width; x += step, o += size)
                    memcpy(&row[o], (const uint8_t *)map.pData + (size_t)map.RowPitch * y + (size_t)x * size, size);
                fwrite(row.data(), 1, row.size(), f);
            }
            if (ok)
                ctx->Unmap(staging, 0);
        }
        if (staging)
            staging->Release();
        if (resolved)
            resolved->Release();
        ++n;
    }
    ctx->Release();
    fclose(f);
    return "ok " + std::to_string(n) + " targets in " + path;
}

void TestFrame(ID3D11Device *device, ID3D11Texture2D *eyes) {
    const double t = Now();
    const float dt = (float)(t - gLast);
    if (gLast > 0) {
        gHz = gHz ? gHz * 0.98f + 0.02f / dt : 1 / dt;
        gWorst = fmaxf(gWorst * 0.995f, dt);
    }
    gLast = t;
    ++gFrames;
    std::string path;
    bool full = false;
    {
        std::lock_guard<std::mutex> l(gLock);
        if (gButtonFrames && --gButtonFrames == 0)
            gInput.buttons = gInput.touches = 0;
        if (gShotPending)
            path = gShot, full = gShotFull;
    }
    std::string want;
    {
        std::lock_guard<std::mutex> l(gLock);
        if (gRtPending)
            want = gRtWanted;
    }
    if (!want.empty()) {
        std::string reply = "error not in the native renderer yet";
        if (!LeqVulkan())
            reply = gRtBuffers ? DumpBuffers(device, want) : DumpTargets(device, want);
#ifdef LEQ_HAS_VK
        else if (!gRtBuffers)
            reply = DumpTargets(want);
#endif
        std::lock_guard<std::mutex> l(gLock);
        gRtPending = false;
        gReply = reply;
        gDone.notify_all();
    }
    bool edge;
    {
        std::lock_guard<std::mutex> l(gLock);
        edge = gEdgePending;
    }
    if (edge) {
        const std::string reply = LeqVulkan() ? "error not in the native renderer yet" : PaintEdges(device);
        std::lock_guard<std::mutex> l(gLock);
        gEdgePending = false;
        gReply = reply;
        gDone.notify_all();
    }
    if (path.empty())
        return;
    const int w = gDrawnW, h = gDrawnH;
    bool ok = false;
    if (!LeqVulkan())
        ok = eyes && SaveBmp(device, eyes, path.c_str(), w, h, full);
#ifdef LEQ_HAS_VK
    else
        ok = eyes && SaveBmp((NLeqVk::SImage *)eyes, path.c_str());
#endif
    std::lock_guard<std::mutex> l(gLock);
    gShotPending = false;
    gReply = (ok ? "ok " : "error ") + path + " drawn " + std::to_string(w) + "x" + std::to_string(h);
    gDone.notify_all();
}

void TestGameThread() {
    ++gGameFrames;
    std::string line;
    {
        std::lock_guard<std::mutex> l(gLock);
        if (!gCommandPending)
            return;
        line = gCommand;
    }
    const std::string reply = GameCommand(line);
    std::lock_guard<std::mutex> l(gLock);
    gReply = reply;
    gCommandPending = false;
    gDone.notify_all();
}

static void Angles(float yaw, float pitch, float roll, float q[4]) {  // degrees; yaw left, pitch up
    const float k = 3.14159265f / 360, cy = cosf(yaw * k), sy = sinf(yaw * k), cx = cosf(pitch * k), sx = sinf(pitch * k), cz = cosf(roll * k), sz = sinf(roll * k);
    const float a[4] = {cy * sx, sy * cx, -sy * sx, cy * cx};  // yaw * pitch
    q[0] = a[0] * cz + a[1] * sz;
    q[1] = a[1] * cz - a[0] * sz;
    q[2] = a[2] * cz + a[3] * sz;
    q[3] = a[3] * cz - a[2] * sz;
}

static std::string Run(const std::string &line) {
    char word[32] = "", a[256] = "";
    float v[6] = {};
    sscanf(line.c_str(), "%31s", word);
    if (!strcmp(word, "draws") || !strcmp(word, "skip"))
        return DrawCommand(line);
    if (!strcmp(word, "prof"))
        return ProfCommand(line);
    if (!strcmp(word, "spikes"))
        return SpikeCommand(line);
    std::unique_lock<std::mutex> l(gLock);
    if (!strcmp(word, "state")) {
#ifdef _WIN32
        FILETIME made, ended, kernel, user;
        GetProcessTimes(GetCurrentProcess(), &made, &ended, &kernel, &user);
        const double cpu = ((((uint64_t)kernel.dwHighDateTime + user.dwHighDateTime) << 32) + kernel.dwLowDateTime + user.dwLowDateTime) * 1e-7;
#else
        timespec used;
        clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &used);
        const double cpu = used.tv_sec + used.tv_nsec * 1e-9;
#endif
        snprintf(a, sizeof(a), "ok frames %llu game %llu hz %.1f worst %.1f ms cpu %.3f s at %.3f s", (unsigned long long)gFrames, (unsigned long long)gGameFrames, gHz, gWorst * 1000, cpu, Now());
#ifdef LEQ_HAS_VK
        if (LeqVulkan()) {
            const NLeqVk::CRecorder::SCounts &n = NLeqVk::Recorder().last;  // of the frame before
            char vk[160];
            snprintf(vk, sizeof(vk), " | vk draws %u dispatches %u passes %u barriers %u sets %u", n.draws, n.dispatches, n.passes, n.barriers, n.sets);
            return std::string(a) + vk + SpikeState();
        }
#endif
        return a + SpikeState();
    }
    if (!strcmp(word, "shot")) {
        SpikeSkip();
        char name[64] = "shot", mode[16] = "";
        sscanf(line.c_str(), "%*s %63[A-Za-z0-9_-] %15s", name, mode);
        gShotFull = !strcmp(mode, "full");  // shot NAME full keeps padding for edge diagnostics
        gShot = std::string(DataRoot()) + "/" + name + ".bmp";
        gShotPending = true;
        if (!gDone.wait_for(l, std::chrono::seconds(8), [] { return !gShotPending; })) {
            gShotPending = false;
            return "error no frame in 8 s";
        }
        return gReply;
    }
    if (!strcmp(word, "edge")) {
        gEdgePending = true;
        if (!gDone.wait_for(l, std::chrono::seconds(8), [] { return !gEdgePending; })) {
            gEdgePending = false;
            return "error no frame in 8 s";
        }
        return gReply;
    }
    if (!strcmp(word, "rt") || !strcmp(word, "buf")) {
        gRtBuffers = word[0] == 'b';
        const size_t at = strlen(word) + 1;
        gRtWanted = line.size() > at ? line.substr(at) : "all";
        gRtPending = true;
        if (!gDone.wait_for(l, std::chrono::seconds(20), [] { return !gRtPending; })) {
            gRtPending = false;
            return "error no frame in 20 s";
        }
        return gReply;
    }
    if (!strcmp(word, "wear"))
        return gPretendWorn = true, "ok";
    if (!strcmp(word, "track")) {
        snprintf(a, sizeof(a), "ok real head %.4f %.4f %.4f orientation %.4f %.4f %.4f %.4f turn %.3f rad/s %s, seen %llu, override %d, worn %d", gRealHead[0], gRealHead[1], gRealHead[2], gRealHead[3],
                 gRealHead[4], gRealHead[5], gRealHead[6], gRealHead[7], gRealValid ? "tracked" : "NOT TRACKED", (unsigned long long)gRealSeen, gInput.head.on, gWorn.load());
        return a;
    }
    if (gWorn && (!strcmp(word, "head") || !strcmp(word, "hand") || !strcmp(word, "btn") || !strcmp(word, "touch") || !strcmp(word, "analog")))
        return "error the headset is being worn";
    if (!strcmp(word, "head")) {
        if (strstr(line.c_str(), " here")) {  // the real head as it is now: what the headset shows is then the picture as it was drawn, no reprojection
            if (!gRealValid)
                return "error the head is not tracked";
            memcpy(gInput.head.p, gRealHead, 12);
            memcpy(gInput.head.q, gRealHead + 3, 16);
            gInput.head.on = true;
            return "ok";
        }
        gInput.head.on = sscanf(line.c_str(), "%*s %f %f %f %f %f %f", v, v + 1, v + 2, v + 3, v + 4, v + 5) >= 3;
        memcpy(gInput.head.p, v, 12);
        Angles(v[3], v[4], v[5], gInput.head.q);
        return "ok";
    }
    if (!strcmp(word, "hand")) {
        char side = 0;
        const int n = sscanf(line.c_str(), "%*s %c %f %f %f %f %f %f", &side, v, v + 1, v + 2, v + 3, v + 4, v + 5);
        if (side != 'l' && side != 'r')
            return "error hand l|r x y z yaw pitch roll";
        STestPose &h = gInput.hand[side == 'r'];
        h.on = n >= 4;
        memcpy(h.p, v, 12);
        Angles(v[3], v[4], v[5], h.q);
        return "ok";
    }
    if (!strcmp(word, "btn") || !strcmp(word, "touch")) {
        unsigned bits = 0;
        int frames = 6;
        sscanf(line.c_str(), "%*s %x %d", &bits, &frames);
        gInput.touches = bits;
        if (word[0] == 'b')
            gInput.buttons = bits;
        gButtonFrames = frames;
        return "ok";
    }
    if (!strcmp(word, "analog")) {  // trigger l r, grip l r, stick l x y, stick r x y
        float s[8] = {};
        gInput.analog = sscanf(line.c_str(), "%*s %f %f %f %f %f %f %f %f", s, s + 1, s + 2, s + 3, s + 4, s + 5, s + 6, s + 7) >= 1;
        memcpy(gInput.trigger, s, 8);
        memcpy(gInput.grip, s + 2, 8);
        memcpy(gInput.stick, s + 4, 16);
        return "ok";
    }
    if (!strcmp(word, "clear")) {
        gInput = STestInput();
        return "ok";
    }
    if (!strcmp(word, "quit"))
#ifdef _WIN32
        TerminateProcess(GetCurrentProcess(), 0);  // at once, as _exit on Android
#else
        _exit(0);
#endif
    if (gCommandPending)
        return "error the game thread is busy";
    gCommand = line;
    gCommandPending = true;
    if (!gDone.wait_for(l, std::chrono::seconds(20), [] { return !gCommandPending; })) {
        gCommandPending = false;
        return "error the game thread did not answer in 20 s";
    }
    return gReply;
}

#ifdef _WIN32
typedef SOCKET FSocket;
static int Read(FSocket s, char *to, int n) { return recv(s, to, n, 0); }
static int Write(FSocket s, const char *from, size_t n) { return send(s, from, (int)n, 0); }
static void Close(FSocket s) { closesocket(s); }
static FSocket Listen() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);
    const FSocket s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    sockaddr_in addr = {};
    addr.sin_family = AF_INET, addr.sin_port = htons(9740), addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    if (bind(s, (sockaddr *)&addr, sizeof(addr)) || listen(s, 2))
        return Log("test socket: error %d", WSAGetLastError()), INVALID_SOCKET;
    return s;
}
static FSocket Accept(FSocket s) { return accept(s, nullptr, nullptr); }
#else
typedef int FSocket;
const FSocket INVALID_SOCKET = -1;
static int Read(FSocket s, char *to, int n) { return (int)read(s, to, n); }
static int Write(FSocket s, const char *from, size_t n) { return (int)write(s, from, n); }
static void Close(FSocket s) { close(s); }
static FSocket Listen() {
    pthread_setname_np(pthread_self(), "leq test");
    const int s = socket(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0);
    sockaddr_un addr = {};
    addr.sun_family = AF_UNIX;
    memcpy(addr.sun_path + 1, "leq", 3);  // abstract name
    if (bind(s, (sockaddr *)&addr, offsetof(sockaddr_un, sun_path) + 4) || listen(s, 2))
        return Log("test socket: %s", strerror(errno)), INVALID_SOCKET;
    return s;
}
static FSocket Accept(FSocket s) { return accept4(s, nullptr, nullptr, SOCK_CLOEXEC); }
#endif
static void Serve() {
    const FSocket s = Listen();
    while (s != INVALID_SOCKET) {
        const FSocket c = Accept(s);
        if (c == INVALID_SOCKET)
            continue;
        std::string in;
        char buffer[512];
        for (int n; (n = Read(c, buffer, sizeof(buffer))) > 0;) {
            in.append(buffer, n);
            for (size_t e; (e = in.find('\n')) != std::string::npos; in.erase(0, e + 1)) {
                const std::string reply = Run(in.substr(0, e)) + "\n";
                if (Write(c, reply.data(), reply.size()) < 0)
                    break;
            }
        }
        Close(c);
    }
}
#ifdef LEQ_TEST_SOCKET
void TestStart() { std::thread(Serve).detach(); }
#else
void TestStart() {}
#endif
}  // namespace NLeq
