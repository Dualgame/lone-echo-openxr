// Application SpaceWarp: the game's velocity and depth, reduced to the size and the format that XR_FB_space_warp wants.
// fxc /O3 /T vs_5_0 /E vs /Fh warp_vs.h /Vn kWarpVs warp.hlsl    fxc /O3 /T ps_5_0 /E ps /Fh warp_ps.h /Vn kWarpPs warp.hlsl
Texture2D<float2> velocity : register(t0);  // SNORM, 1 = 1024 pixels of both eyes together, now minus last frame, y down
Texture2D<float> depth : register(t1);      // 0 near, 1 far
cbuffer C : register(b0) {
    float2 scale;   // pixels of the picture for one pixel of the target
    float2 tondc;   // 1024 pixels in normalized device coordinates of one eye
    int2 last;      // last pixel of the picture
    int split;      // first column of the right eye
    int targetsplit;
    float3 mark;    // test: xy added everywhere, z: the depth into the third channel
};
float4 vs(uint id : SV_VertexID) : SV_Position { return float4(id == 1 ? 3 : -1, id == 2 ? -3 : 1, 0, 1); }
struct Out { float4 motion : SV_Target; float depth : SV_Depth; };
Out ps(float4 pos : SV_Position) {
    // The nearest of four samples: the edge of a near thing moves with the near thing
    const bool right = pos.x >= targetsplit;
    const int2 lo = int2(right ? split : 0, 0), hi = int2(right ? last.x : split - 1, last.y);
    float best = 2;
    int2 at = 0;
    [unroll] for (int i = 0; i < 4; ++i) {
        const float2 off = float2(i & 1 ? 0.25 : -0.25, i & 2 ? 0.25 : -0.25);
        const int2 p = clamp(int2((pos.xy + off) * scale), lo, hi);
        const float d = depth.Load(int3(p, 0));
        if (d < best) { best = d; at = p; }
    }
    float2 v = velocity.Load(int3(at, 0));
    [branch] if (!any(v)) {
        // Outside of the middle the game draws only every second or fourth block of 2 x 2 pixels (multi-resolution). The others have their depth, but no
        // motion: the mean of the blocks around them with the same depth. None: the thing does stand still
        float n = 0;
        [unroll] for (int k = 0; k < 9; ++k) {
            const int2 p = at + int2(k % 3 - 1, k / 3 - 1) * 2;
            const float2 u = velocity.Load(int3(p, 0));
            const float far = (1 - depth.Load(int3(p, 0))) / max(1 - best, 1e-6);  // ratio of the distances
            if (all(p >= lo && p <= hi) && any(u) && (abs(far - 1) < 0.15)) { v += u; n += 1; }
        }
        v /= max(n, 1);
    }
    Out o;
    o.motion = float4(v * tondc + mark.xy, best * mark.z, 0);
    o.depth = best;
    return o;
}
