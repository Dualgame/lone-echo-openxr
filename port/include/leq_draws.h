#pragma once
#include <stdint.h>
#include <atomic>
#ifdef _MSC_VER
#include "leq_msvc.h"
#endif
struct ID3D11DeviceContext;
struct ID3D11DeviceChild;
struct ID3D11Buffer;
struct ID3D11ShaderResourceView;
namespace NLeq {
extern std::atomic<bool> gDrawActive, gInventory;
inline bool Drawing() { return __builtin_expect(gDrawActive.load(std::memory_order_relaxed), false); }
inline bool Inventory() { return __builtin_expect(gInventory.load(std::memory_order_relaxed), false); }

void DrawFrame(unsigned number);
void DrawCollect();  // after the last GPU work of a frame, on its thread
void DrawMarker(ID3D11DeviceContext *, const char *);  // null pops
void DrawShader(ID3D11DeviceChild *, const void *dxbc, uint64_t size);
void DrawMesh(const void *draw, const void *main, uint64_t resource, uint64_t name, unsigned index,
              uint64_t material, const char *kind, const char *lod, bool level);
void DrawForget(const void *draw);
void DrawVisibility(unsigned total, unsigned inView, unsigned visible, unsigned kept);
void DrawMap(ID3D11DeviceContext *, ID3D11Buffer *);
void DrawUpdate(uint64_t bytes);
void DrawBind(ID3D11DeviceContext *, const char *site, const char *stage, ID3D11DeviceChild *);
void DrawBind(ID3D11DeviceContext *, const char *site, const char *stage, unsigned start, unsigned count, ID3D11ShaderResourceView *const *);
void DrawBind(ID3D11DeviceContext *, const char *site, const char *stage, unsigned start, unsigned count, ID3D11Buffer *const *);

// One guard per submission. Indirect arguments stay unknown. Count includes stereo copies already.
struct SDrawCall {
    ID3D11DeviceContext *context = nullptr;
    void *query = nullptr;
    bool Begin(ID3D11DeviceContext *, const char *op, unsigned count, unsigned instances, unsigned z = 0,
               const void *data = nullptr, bool stereo = false, unsigned dither = 0, uint64_t material = 0,
               ID3D11DeviceChild *vs = nullptr, ID3D11DeviceChild *ps = nullptr);
    void End();
    ~SDrawCall() { if (query) End(); }
};
}
