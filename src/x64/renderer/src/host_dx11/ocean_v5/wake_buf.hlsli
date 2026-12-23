// wake_buf.hlsli - wakebuf (19/12, ocean step 3; the only wake path): the world-space wake buffer, read by the sea PS (V5_WAKE=1)
// and by CS_WakeBufCheck. Written by CS_WakeBuf (wake_buf_cs.hlsl) once per frame, filled by the host (bsp_r4host_wake.inl).
// Why: the sea PS looped over the ships per pixel (wkSumShips: trail map, hull + Kelvin height, near foam, arms, flow, far wash), ~5.8 ms
// of the 15.3 ms sea pass on a GTX 1650 (MOD\docs\perf\OCEAN_OPT_1219.md). The CS runs that same per-ship code once per TEXEL of N
// camera-centred cascades (texel t0 4^c, world-fixed grid); the PS reads one texel set per pixel.
// The sharp 1-pixel features (bow-roll crest line, hull line, Kelvin-arm foam line) are not stored as values (a bilinear read of a 1 m wide
// line on 0.5-8 m texels would blur it): the CS stores the smooth amplitude and the LINEAR coordinate across the line of the dominant ship
// (wkNearParts / wkArmParts), the PS evaluates the sharp profile (wkNearEval / wkArmFoam, with its own aa for the arm line) from the
// interpolated coordinate: a bilinear read of a linear coordinate is exact.
// Slices per cascade c (slice c * 6 + k), RGBA16F:
//   k0 hs.x (clamped), hs.y, hs.z, hbMax         k1 arm slope x, z (sum, bake aa), rest (max of stem / quarter foam), Aa (arm foam amplitude)
//   k2 Ar, qR, Ah, qH (near-foam parts)          k3 dm (m across the cusp line), wl0 (arm line width), U.x, U.y (flow)
//   k4 fw.x, fw.y (far wash), 0, 0               k5 thNear, thArm, thFw (angle / pi, 0..1, mod pi), 0: never filtered as numbers (they wrap): Gather + wkAxisBlend (J1)
// Needs: wake_s2.hlsli (WkSum, the parts functions) and SamplerState sWake (s13, linear clamp) declared by the includer.
#ifndef WAKE_BUF_HLSLI
#define WAKE_BUF_HLSLI
#define WB_MAXC 3     // cascades at most
#define WB_SLICES 6   // slices per cascade
cbuffer cbWakeBuf : register(b4) {
    float4 wbC[WB_MAXC];   // per cascade: xy = world x, z of texel (0, 0)'s corner, z = texel size (m), w = 1 / (S * texel)
    float4 wbHead;         // x = S (texels per side), y = N (cascades), z = mean a_churn of the ships (wkD.w), w = blend band (texels)
    float4 wbAa;           // xyz = bake aa of cascade 0, 1, 2 (m), w = 1 if the buffer was filled this frame
    float4 wbTest;         // CS_WakeBufCheck: x = number of test points, y = mode (0 analytic, 1 point list, 2 tile-mask scan)
    float4 wbCull;         // x = 1: view cull with wbVP, y = horizontal margin (m), z = half height of the sea slab (m), w = 1: skip the inside of the finer cascade
    float4 wbVP[4];        // view-projection of the sea draw, rows: clip_i = dot(wbVP[i], float4(x, y, z, 1)) (the sea VS: r3 . C[15..18])
};
Texture2DArray<float4> tWakeBuf : register(t16);
// wakebuf v2 (19/12, Lenovo: v1 filled all 3 x 768^2 texels = 85 MB of stores per frame, +1.1-1.3 ms whatever was on screen; salvo got
// slower): CS_WakeBuf works per 8 x 8 tile and fills only the tiles the sea PS can read this frame. One byte per tile (tWakeMask, t17):
#define WB_M_WRITTEN 1u   // the tile's texels were written this frame (a CORE tile or a neighbour of one: the bilinear taps of a core tile)
#define WB_M_CORE 2u      // SHIP + VIEW + USE: the PS reads this tile; any other tile reads as "no wake" (exact: see wbTileBits)
#define WB_M_SHIP 4u      // the tile (+1 texel) meets wkBox and a ship's circle: outside every circle the CS writes the defaults anyway
#define WB_M_VIEW 8u      // the tile's sea slab (+ margin) is inside the sea draw's frustum (or no view cull)
#define WB_M_USE 16u      // not deep inside the finer cascade (the PS reads the finest cascade that covers a point, wbWeight)
Texture2DArray<uint> tWakeMask : register(t17);   // (S / 8)^2 x N, R8_UINT, written by CS_WakeBuf every frame for every tile

// the box [lo, hi] (world x, z) x [-wbCull.z, wbCull.z] (height) against the sea draw's frustum: false = all 8 corners outside one plane
// (left, right, bottom, top, near; homogeneous: also right for corners behind the eye). Conservative: a visible point is never culled.
bool wbInView(float2 lo, float2 hi) {
    bool4 allOut = true; bool nearOut = true;
    [unroll] for (int k = 0; k < 8; k++) {
        float4 P = float4((k & 1) ? hi.x : lo.x, (k & 2) ? wbCull.z : -wbCull.z, (k & 4) ? hi.y : lo.y, 1.0);
        float4 q = float4(dot(wbVP[0], P), dot(wbVP[1], P), dot(wbVP[2], P), dot(wbVP[3], P));
        allOut = allOut && bool4(q.x < -q.w, q.x > q.w, q.y < -q.w, q.y > q.w); nearOut = nearOut && q.z < 0.0;
    }
    return !any(allOut) && !nearOut;
}
// the bits of tile T of cascade c (CS_WakeBuf for T and its 8 neighbours; CS_WakeBufCheck). Why "not CORE = no wake" is exact for a
// point p the PS reads in this cascade: p's bilinear taps lie within 1 texel of p's own texel, i.e. in T's rect grown by 1 texel; not
// SHIP = every tap is outside wkBox / every circle = the defaults; not VIEW = p is not on screen; not USE = the PS takes the finer cascade.
uint wbTileBits(int c, int2 T) {
    int nT = (int)wbHead.x / 8;
    if (any(T < 0) || any(T >= nT)) return 0u;
    float t = wbC[c].z; float2 lo = wbC[c].xy + (float2(T) * 8.0 - 1.0) * t, hi = wbC[c].xy + (float2(T) * 8.0 + 9.0) * t;
    uint b = 0u;
    [branch] if (wkHead.x > 0.5 && all(hi >= wkBox.xy) && all(lo <= wkBox.zw)) {
        [loop] for (int i = 0; i < (int)wkHead.x; i++) { float2 d = max(max(lo - wkE[i].xy, wkE[i].xy - hi), 0.0); if (dot(d, d) < wkE[i].z) { b |= WB_M_SHIP; break; } }
    }
    if (wbCull.x < 0.5 || wbInView(lo - wbCull.y, hi + wbCull.y)) b |= WB_M_VIEW;
    bool deep = false;
    [branch] if (wbCull.w > 0.5 && c > 0) {   // inside the finer cascade f where its weight is 1 (wbWeight: 1 + band texels from its edge), + 1 texel of f
        int f = c - 1; float tf = wbC[f].z, e = (2.0 + wbHead.w) * tf;
        deep = all(lo >= wbC[f].xy + e) && all(hi <= wbC[f].xy + wbHead.x * tf - e);
    }
    if (!deep) b |= WB_M_USE;
    if ((b & (WB_M_SHIP | WB_M_VIEW | WB_M_USE)) == (WB_M_SHIP | WB_M_VIEW | WB_M_USE)) b |= WB_M_CORE;
    return b;
}

// the WkSum of one texel set (k0..k5) for a pixel of anti-alias length aa (the arm line width and brightness follow it, as wkArmT)
WkSum wbFromTexels(float4 k0, float4 k1, float4 k2, float4 k3, float4 k4, float4 k5, float aa) {
    WkSum o;
    o.hs = k0.xyz; o.hbMax = k0.w;
    float armFoam = wkArmFoam(k1.w, k3.x, k3.y, aa);
    o.armF = float3(armFoam, k1.xy);
    o.nearF = wkNearEval(k2.x, k2.y, k2.z, k2.w, k1.z);
    // as the loop: the angle of the ship whose own foam (near or arm) is strongest; 0 where there is none
    o.nearDir = max(o.nearF, armFoam) > 0.0 ? (o.nearF >= armFoam ? k5.x : k5.y) : 0.0;
    o.U = k3.zw; o.fw = k4.xy; o.fwDir = k5.z;
    return o;
}
// cascade c at world point p (no blending). A tile that is not CORE was not (or not for this) written: the defaults of CS_WakeBuf
// (k0 .. k5 below, as the RGBA16F texels hold them: 0.2 -> 0.199951171875), the same values a full fill gives there (wbTileBits).
WkSum wbSampleC(int c, float2 p, float aa) {
    float S = wbHead.x; float2 uv = (p - wbC[c].xy) * wbC[c].w; float s0 = (float)(c * WB_SLICES);
    int2 t = clamp(int2(floor(uv * S)), 0, (int)S - 1);
    float4 k0 = float4(0.0, 0.0, 0.0, 0.199951171875), k1 = 0.0, k2 = float4(0.0, 100.0, 0.0, 100.0), k3 = float4(1000.0, 1.0, 0.0, 0.0), k4 = 0.0, k5 = 0.0;
    [branch] if (tWakeMask.Load(int4(t >> 3, c, 0)) & WB_M_CORE) {
        k0 = tWakeBuf.SampleLevel(sWake, float3(uv, s0), 0); k1 = tWakeBuf.SampleLevel(sWake, float3(uv, s0 + 1.0), 0);
        k2 = tWakeBuf.SampleLevel(sWake, float3(uv, s0 + 2.0), 0); k3 = tWakeBuf.SampleLevel(sWake, float3(uv, s0 + 3.0), 0);
        k4 = tWakeBuf.SampleLevel(sWake, float3(uv, s0 + 4.0), 0);
        // J1 (22/12): the angles as blended axes of the 4 bilinear texels (was Load = nearest: the streak axis jumped at every 0.5 m texel edge)
        float2 cg; float4 gw = wkGatherW(uv, S, cg); float3 cg3 = float3(cg, s0 + 5.0);
        k5 = float4(wkAxisBlend(tWakeBuf.GatherRed(sWake, cg3), gw), wkAxisBlend(tWakeBuf.GatherGreen(sWake, cg3), gw), wkAxisBlend(tWakeBuf.GatherBlue(sWake, cg3), gw), 0.0);
    }
    return wbFromTexels(k0, k1, k2, k3, k4, k5, aa);
}
// how far inside cascade c the point is: 0 within 1 texel of its edge (or outside) .. 1 past the blend band
float wbWeight(int c, float2 p) {
    float S = wbHead.x; float2 f = (p - wbC[c].xy) / wbC[c].z;
    float m = min(min(f.x, f.y), min(S - f.x, S - f.y));
    return saturate((m - 1.0) / max(wbHead.w, 1.0));
}
WkSum wbLerp(WkSum a, WkSum b, float t) {   // a -> b; the angles are b's (never blended: they wrap)
    WkSum o;
    o.hs = lerp(a.hs, b.hs, t); o.hbMax = lerp(a.hbMax, b.hbMax, t); o.armF = lerp(a.armF, b.armF, t); o.nearF = lerp(a.nearF, b.nearF, t);
    o.nearDir = b.nearDir; o.U = lerp(a.U, b.U, t); o.fw = lerp(a.fw, b.fw, t); o.fwDir = b.fwDir;
    return o;
}
// the sea PS: the finest cascade that covers p; inside its edge band blended toward the next coarser one (the coarsest fades to no wake)
WkSum wbSample(float2 p, float aa) {
    int N = (int)wbHead.y, c0 = -1; float w0 = 0.0;
    [unroll] for (int c = WB_MAXC - 1; c >= 0; c--) { float w = c < N ? wbWeight(c, p) : 0.0; if (w > 0.0) { c0 = c; w0 = w; } }
    WkSum o = wkSumZero();
    [branch] if (c0 >= 0) {
        o = wbSampleC(c0, p, aa);
        [branch] if (w0 < 1.0) {
            WkSum q = wkSumZero();
            [branch] if (c0 + 1 < N) q = wbSampleC(c0 + 1, p, aa);
            o = wbLerp(q, o, w0);
        }
    }
    return o;
}
#endif
