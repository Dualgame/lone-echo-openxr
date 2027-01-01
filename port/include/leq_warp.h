// Application SpaceWarp (XR_FB_space_warp): the game draws every second picture, the headset makes the ones between from the game's motion and depth.
#pragma once
#include <atomic>
struct ID3D11Device;
struct ID3D11DeviceContext;
struct ID3D11ShaderResourceView;
struct ID3D11Texture2D;
namespace NLeq {
// "set spacewarp 0|1|2|3": off, on, only the work for it without telling the headset (its cost), on while the game cannot hold the display rate. Default 0; needs the property debug.leq.warp at the start
extern std::atomic<int> gSpaceWarp;
int WarpMode();  // 0, 1 or 2: what 3 means now
void WarpInterval(double intervals);  // once a frame: display intervals since the last one
void WarpGpu(float ms, float scale, float minscale);  // once a frame: time of the GPU, part of the picture that is drawn, the smallest part allowed
extern std::atomic<int> gWarpFlip;   // "set warpflip N": bit 0: motion x the other way, bit 1: y, bit 2: no motion, bit 3: depth in the third channel (to look at it). To find out what the headset expects
extern std::atomic<int> gWarpMark;   // "set warpmark N": N / 100000 of vertical motion more, everywhere: tells the made pictures from the drawn ones in a recording
extern std::atomic<int> gWarpScale;  // "set warpscale N": length of the motion in percent
void WarpTargets(ID3D11Device *, int width, int height, unsigned depthformat);  // both eyes together, DXGI format
// The game's velocity and depth of the w x h drawn texels (both eyes) into the two textures. From CGResolve::Resolve
void WarpDraw(ID3D11DeviceContext *, ID3D11ShaderResourceView *velocity, ID3D11ShaderResourceView *depth, unsigned w, unsigned h);
bool WarpTake(ID3D11Texture2D *&motion, ID3D11Texture2D *&depth);  // true once for each WarpDraw
}
