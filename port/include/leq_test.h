// Test control over a local socket, so that a run needs no person: adb forward tcp:9740 localabstract:leq, then one command a line.
#pragma once
#include <stdint.h>
#include <atomic>
struct ID3D11Device;
struct ID3D11Texture2D;
struct ID3D11Buffer;
struct ID3D11DeviceContext;
struct ID3D11Resource;
struct ID3D11ShaderResourceView;
namespace NLeq {
struct STestPose {
    bool on;
    float p[3], q[4];  // metres and quaternion (x y z w) in the space of the game's tracking origin
};
// Overrides of the headset; read by leq_ovr.cpp
struct STestInput {
    STestPose head, hand[2];
    uint32_t buttons, touches;  // LibOVR bits, added to the real ones
    float trigger[2], grip[2], stick[2][2];
    bool analog;                // use the four above in place of the controllers
};
extern std::atomic<int> gLayerFilter;  // "set layerfilter 1": the compositor may sharpen the picture
extern std::atomic<int> gCameraSpin;  // "set camspin N": the test camera turns N degrees a second to the left, exactly by the display time (a steady motion to check SpaceWarp)
extern STestPose gCamera;   // command "camera": the place of the left eye in the space of the levels, in place of the head
void TestStart();
STestInput TestInput();
// The real head, once a frame, also while "head" overrides it. If it keeps turning, somebody has put the headset on: all test input ends, and stays off
void TestRealHead(const float *position, const float *orientation, float turn, bool valid);
extern std::atomic<bool> gWorn;
void TestFrame(ID3D11Device *, ID3D11Texture2D *eyes);  // once a frame, with the finished eye texture: takes screenshots, counts frames
void TestTexture(ID3D11Texture2D *, const char *name);     // registers a render target for the command "rt"
void TestBuffer(ID3D11Buffer *, const char *name);          // the same for buffers that shaders write: command "buf"
// The dynamic resolution draws only the upper left part of its targets. DrawnSize: that part of the eye texture in the frame that is submitted next.
// CopyDrawn copies w x h texels (0: the drawn part of the eyes) in place of the whole texture, and repeats the last column
// and row outside of them.
// Command "set whole 1": all of it again, to measure the difference.
void DrawnSize(int w, int h);
void CopyDrawn(ID3D11DeviceContext *, ID3D11Resource *dst, ID3D11Resource *src, int w, int h);
void CopyDrawn(ID3D11DeviceContext *, ID3D11ShaderResourceView *dst, ID3D11ShaderResourceView *src, int w, int h);
extern int gFewTriangles;  // "set fewtris N": 1: direct indexed draws stop after one triangle; 2: also no indirect draws; 3: no indirect draws, others whole; 1000 + N: after N percent. Wrong picture: splits the cost of draws and triangles
extern int gStateSort;  // "set statesort N": opaque draws with the same shader and material together; bit 0: main pass, bit 1: prepass
extern int gNoPrepass;  // "set noprepass 0|1": opaque meshes only once, in the main pass, with depth write; needs the property debug.leq.depthwrite 1 at the start
inline unsigned FewIndices(unsigned count) {
    const unsigned few = gFewTriangles >= 1000 ? (unsigned)((unsigned long long)count * (gFewTriangles - 1000) / 300) * 3u : gFewTriangles == 3 ? count : 3;
    return few < 3 ? 3 : few < count ? few : count;
}
extern int gAllSlices;  // "set allslices 0|1": every light in all depth slices of the light grid: the picture must stay the same (test of the bounds in cgcomputelighting.cpp)
extern int gLessEqual;  // "set lessequal 0|1|2": depth test of the opaque main pass: equal, less or equal, the same without the stencil of the rim mask
extern bool gWholeTargets;
extern std::atomic<bool> gRuntimeIpd, gAlignEyes, gRim, gHistory, gBloomBorder, gStrictEdge, gEmptyOutline, gGutter;
float EyeSeparation();
int CopyEyes(ID3D11DeviceContext *, ID3D11Texture2D *dst, ID3D11Texture2D *src);
void PadBloom(ID3D11DeviceContext *, ID3D11ShaderResourceView *, ID3D11ShaderResourceView *, unsigned, unsigned);
// The largest multires reconstruction offset is three texels.
inline unsigned RimWidth(unsigned w, unsigned h) {
    return gRim && !(w & 1) && w > 12 && h > 6 ? 3 : 0;
}
void TestGameThread();                                  // from the game loop: runs the commands that call engine functions
}
