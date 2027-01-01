#include "leq_warp.h"

#include <d3d11.h>
#include <initializer_list>
#include <string.h>
#include "leq_platform.h"
#include "leq_prof.h"
#include "leq_test.h"

namespace {
#include "leq_warp_shaders.inl"
struct SConstants {
    float scale[2], tondc[2];
    int last[2], split, targetsplit;
    float mark[4];
};
int gWidth, gHeight;
bool gReady, gFresh;
ID3D11Texture2D *gMotion, *gDepth;
ID3D11RenderTargetView *gRtv;
ID3D11DepthStencilView *gDsv;
ID3D11VertexShader *gVs;
ID3D11PixelShader *gPs;
ID3D11Buffer *gCb;
ID3D11DepthStencilState *gDss;
ID3D11RasterizerState *gRs;
}  // namespace

namespace NLeq {
std::atomic<int> gSpaceWarp{0}, gWarpFlip, gWarpMark, gWarpScale{100};

static std::atomic<bool> gNeeded;
static std::atomic<float> gBest{100};  // the time of the GPU if it drew as little as the dynamic resolution may
int WarpMode() { return !gReady ? 0 : gSpaceWarp == 3 ? (int)gNeeded.load() : gSpaceWarp.load(); }
void WarpGpu(float ms, float scale, float minscale) {
    const float part = minscale < scale ? minscale / scale : 1;
    const float best = ms * (0.3f + 0.7f * part * part);  // about 30 % of a heavy scene are vertices and shadows
    gBest = gBest > 99 ? best : gBest * 0.95f + best * 0.05f;
}
// On when a quarter of the last 72 pictures came late: then the dynamic resolution is at its limit already. Off again only as a trial, when the GPU looks fast
// enough; a trial that fails costs up to a second of uneven pictures, so each one waits twice as long as the one before
void WarpInterval(double intervals) {
    static uint8_t late[72];
    static unsigned at, sum, frames, wait = 3 * 36;
    if (gSpaceWarp != 3)
        return;
    ++frames;
    if (!gNeeded) {
        const uint8_t now = intervals > 1.5;
        sum += now - late[at];
        late[at] = now;
        at = (at + 1) % 72;
        if (frames > 10 * 72)
            wait = 3 * 36;  // it held the rate: the next trial may come soon again
        if (sum < 18)
            return;
        gNeeded = true;
    } else {
        if (frames < wait || gBest > 12)
            return;
        gNeeded = false;
        wait = wait < 90 * 36 ? wait * 2 : wait;
    }
    memset(late, 0, sizeof(late));
    sum = frames = 0;
    Log("SpaceWarp %s, the GPU could do %.1f ms", gNeeded ? "on" : "off", gBest.load());
}

void WarpTargets(ID3D11Device *device, int width, int height, unsigned depthformat) {
    gWidth = width, gHeight = height;
    D3D11_TEXTURE2D_DESC d = {};
    d.Width = width;
    d.Height = height;
    d.MipLevels = d.ArraySize = d.SampleDesc.Count = 1;
    d.Format = DXGI_FORMAT_R16G16B16A16_FLOAT;
    d.BindFlags = D3D11_BIND_RENDER_TARGET;
    bool ok = SUCCEEDED(device->CreateTexture2D(&d, nullptr, &gMotion)) && SUCCEEDED(device->CreateRenderTargetView(gMotion, nullptr, &gRtv));
    d.Format = (DXGI_FORMAT)depthformat;
    d.BindFlags = D3D11_BIND_DEPTH_STENCIL;
    ok = ok && SUCCEEDED(device->CreateTexture2D(&d, nullptr, &gDepth)) && SUCCEEDED(device->CreateDepthStencilView(gDepth, nullptr, &gDsv));
    D3D11_BUFFER_DESC b = {};
    b.ByteWidth = sizeof(SConstants);
    b.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    ok = ok && SUCCEEDED(device->CreateBuffer(&b, nullptr, &gCb));
    D3D11_DEPTH_STENCIL_DESC s = {};
    s.DepthEnable = TRUE;
    s.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
    s.DepthFunc = D3D11_COMPARISON_ALWAYS;
    ok = ok && SUCCEEDED(device->CreateDepthStencilState(&s, &gDss));
    D3D11_RASTERIZER_DESC r = {};
    r.FillMode = D3D11_FILL_SOLID;
    r.CullMode = D3D11_CULL_NONE;
    ok = ok && SUCCEEDED(device->CreateRasterizerState(&r, &gRs));
    ok = ok && SUCCEEDED(device->CreateVertexShader(kWarpVs, sizeof(kWarpVs), nullptr, &gVs)) && SUCCEEDED(device->CreatePixelShader(kWarpPs, sizeof(kWarpPs), nullptr, &gPs));
    gReady = ok;
    if (!ok)
        return Log("[ERROR] SpaceWarp: no targets");
    TestTexture(gMotion, "warp motion");
}

void WarpDraw(ID3D11DeviceContext *ctx, ID3D11ShaderResourceView *velocity, ID3D11ShaderResourceView *depth, unsigned w, unsigned h) {
    if (!WarpMode() || !gReady || !velocity || !depth || w < 2 || !h)
        return;
    if (Prof())
        ProfGpuBegin(ctx, "SpaceWarp motion and depth");
    const int flip = gWarpFlip;
    const float length = flip & 4 ? 0 : 2 * 1024.0f * gWarpScale / 100;  // two units of NDC across the picture
    const SConstants c = {{(float)w / gWidth, (float)h / gHeight},
                          {(flip & 1 ? -length : length) / (w / 2), (flip & 2 ? length : -length) / h},
                          {(int)w - 1, (int)h - 1}, (int)w / 2, gWidth / 2, {0, gWarpMark * 1e-5f, flip & 8 ? 1.0f : 0.0f}};
    ctx->UpdateSubresource(gCb, 0, nullptr, &c, 0, 0);
    // The engine keeps its own idea of the state: everything goes back as it was
    ID3D11RenderTargetView *rtv[2] = {};
    ID3D11DepthStencilView *dsv = nullptr;
    ID3D11ShaderResourceView *srv[2] = {};
    ID3D11VertexShader *vs = nullptr;
    ID3D11PixelShader *ps = nullptr;
    ID3D11Buffer *cb = nullptr;
    ID3D11BlendState *bs = nullptr;
    ID3D11DepthStencilState *dss = nullptr;
    ID3D11RasterizerState *rs = nullptr;
    ID3D11InputLayout *il = nullptr;
    D3D11_PRIMITIVE_TOPOLOGY topology;
    D3D11_VIEWPORT vp[1];
    UINT ref = 0, mask = 0, nvp = 1;
    float factor[4];
    ctx->OMGetRenderTargets(2, rtv, &dsv);
    ctx->PSGetShaderResources(0, 2, srv);
    ctx->VSGetShader(&vs, nullptr, nullptr);
    ctx->PSGetShader(&ps, nullptr, nullptr);
    ctx->PSGetConstantBuffers(0, 1, &cb);
    ctx->OMGetBlendState(&bs, factor, &mask);
    ctx->OMGetDepthStencilState(&dss, &ref);
    ctx->RSGetState(&rs);
    ctx->IAGetInputLayout(&il);
    ctx->IAGetPrimitiveTopology(&topology);
    ctx->RSGetViewports(&nvp, vp);

    const D3D11_VIEWPORT whole = {0, 0, (float)gWidth, (float)gHeight, 0, 1};
    ID3D11ShaderResourceView *const in[2] = {velocity, depth};
    ctx->OMSetRenderTargets(1, &gRtv, gDsv);
    ctx->PSSetShaderResources(0, 2, in);
    ctx->VSSetShader(gVs, nullptr, 0);
    ctx->PSSetShader(gPs, nullptr, 0);
    ctx->PSSetConstantBuffers(0, 1, &gCb);
    ctx->OMSetBlendState(nullptr, nullptr, ~0u);
    ctx->OMSetDepthStencilState(gDss, 0);
    ctx->RSSetState(gRs);
    ctx->IASetInputLayout(nullptr);
    ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ctx->RSSetViewports(1, &whole);
    ctx->Draw(3, 0);

    ID3D11ShaderResourceView *const none[2] = {};
    ctx->PSSetShaderResources(0, 2, none);
    ctx->OMSetRenderTargets(2, rtv, dsv);
    ctx->PSSetShaderResources(0, 2, srv);
    ctx->VSSetShader(vs, nullptr, 0);
    ctx->PSSetShader(ps, nullptr, 0);
    ctx->PSSetConstantBuffers(0, 1, &cb);
    ctx->OMSetBlendState(bs, factor, mask);
    ctx->OMSetDepthStencilState(dss, ref);
    ctx->RSSetState(rs);
    ctx->IASetInputLayout(il);
    ctx->IASetPrimitiveTopology(topology);
    if (nvp)
        ctx->RSSetViewports(nvp, vp);
    for (IUnknown *u : {(IUnknown *)rtv[0], (IUnknown *)rtv[1], (IUnknown *)dsv, (IUnknown *)srv[0], (IUnknown *)srv[1], (IUnknown *)vs, (IUnknown *)ps, (IUnknown *)cb,
                        (IUnknown *)bs, (IUnknown *)dss, (IUnknown *)rs, (IUnknown *)il})
        if (u)
            u->Release();
    if (Prof())
        ProfGpuEnd(ctx);
    gFresh = true;
}

bool WarpTake(ID3D11Texture2D *&motion, ID3D11Texture2D *&depth) {
    const bool fresh = gFresh;
    gFresh = false;
    motion = gMotion, depth = gDepth;
    return fresh;
}
}  // namespace NLeq
