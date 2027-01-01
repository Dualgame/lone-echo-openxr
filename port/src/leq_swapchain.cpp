#include "leq_platform.h"
#include <atomic>
#include <d3d11.h>
#include <dxgi.h>

namespace {
class CSwapChain : public IDXGISwapChain {
    std::atomic<ULONG> refs{1};
    ID3D11Device *device;
    ID3D11Texture2D *texture = nullptr;
    DXGI_SWAP_CHAIN_DESC desc;
    UINT presents = 0;

    HRESULT Create() {
        if (texture)
            texture->Release();
        texture = nullptr;
        D3D11_TEXTURE2D_DESC t = {};
        t.Width = desc.BufferDesc.Width;
        t.Height = desc.BufferDesc.Height;
        t.MipLevels = t.ArraySize = t.SampleDesc.Count = 1;
        t.Format = desc.BufferDesc.Format;
        t.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
        return device->CreateTexture2D(&t, nullptr, &texture);
    }

public:
    CSwapChain(ID3D11Device *d, const DXGI_SWAP_CHAIN_DESC &sd) : device(d), desc(sd) {
        device->AddRef();
        Create();
    }
    virtual ~CSwapChain() {
        if (texture)
            texture->Release();
        device->Release();
    }
    bool Valid() const { return texture != nullptr; }

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID iid, void **out) override {
        if (iid == __uuidof(IUnknown) || iid == __uuidof(IDXGIObject) || iid == __uuidof(IDXGIDeviceSubObject) || iid == __uuidof(IDXGISwapChain)) {
            AddRef();
            *out = this;
            return S_OK;
        }
        *out = nullptr;
        return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override { return ++refs; }
    ULONG STDMETHODCALLTYPE Release() override {
        const ULONG n = --refs;
        if (!n)
            delete this;
        return n;
    }
    HRESULT STDMETHODCALLTYPE SetPrivateData(REFGUID, UINT, const void *) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE SetPrivateDataInterface(REFGUID, const IUnknown *) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE GetPrivateData(REFGUID, UINT *, void *) override { return DXGI_ERROR_NOT_FOUND; }
    HRESULT STDMETHODCALLTYPE GetParent(REFIID, void **out) override {
        *out = nullptr;
        return E_NOINTERFACE;
    }
    HRESULT STDMETHODCALLTYPE GetDevice(REFIID iid, void **out) override { return device->QueryInterface(iid, out); }
    HRESULT STDMETHODCALLTYPE Present(UINT, UINT) override {
        ++presents;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetBuffer(UINT, REFIID iid, void **out) override { return texture ? texture->QueryInterface(iid, out) : E_FAIL; }
    HRESULT STDMETHODCALLTYPE SetFullscreenState(BOOL, IDXGIOutput *) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE GetFullscreenState(BOOL *full, IDXGIOutput **output) override {
        if (full)
            *full = FALSE;
        if (output)
            *output = nullptr;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE GetDesc(DXGI_SWAP_CHAIN_DESC *out) override {
        *out = desc;
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE ResizeBuffers(UINT count, UINT w, UINT h, DXGI_FORMAT format, UINT flags) override {
        const DXGI_MODE_DESC old = desc.BufferDesc;
        if (count)
            desc.BufferCount = count;
        if (w)
            desc.BufferDesc.Width = w;
        if (h)
            desc.BufferDesc.Height = h;
        if (format != DXGI_FORMAT_UNKNOWN)
            desc.BufferDesc.Format = format;
        desc.Flags = flags;
        const DXGI_MODE_DESC &now = desc.BufferDesc;
        return texture && old.Width == now.Width && old.Height == now.Height && old.Format == now.Format ? S_OK : Create();
    }
    HRESULT STDMETHODCALLTYPE ResizeTarget(const DXGI_MODE_DESC *) override { return S_OK; }
    HRESULT STDMETHODCALLTYPE GetContainingOutput(IDXGIOutput **out) override {
        *out = nullptr;
        return DXGI_ERROR_NOT_FOUND;
    }
    HRESULT STDMETHODCALLTYPE GetFrameStatistics(DXGI_FRAME_STATISTICS *) override { return DXGI_ERROR_FRAME_STATISTICS_DISJOINT; }
    HRESULT STDMETHODCALLTYPE GetLastPresentCount(UINT *out) override {
        *out = presents;
        return S_OK;
    }
};
}  // namespace

HRESULT leqCreateSwapChain(ID3D11Device *device, const DXGI_SWAP_CHAIN_DESC *desc, IDXGISwapChain **out) {
    CSwapChain *s = new CSwapChain(device, *desc);
    if (!s->Valid()) {
        NLeq::Log("[ERROR] cannot create the %u x %u texture of the desktop window", desc->BufferDesc.Width, desc->BufferDesc.Height);
        s->Release();
        *out = nullptr;
        return E_FAIL;
    }
    *out = s;
    return S_OK;
}
