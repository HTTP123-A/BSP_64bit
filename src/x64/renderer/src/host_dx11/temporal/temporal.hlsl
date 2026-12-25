// temporal.hlsl - motion vectors, reactive mask and the TAA resolve of the r4 renderer (taa 22/12). Compiled by renderer/build.py with fxc
// (ps_5_0 / vs_5_0, bytecode headers in obj/renderer/gen/temporal), the same bytecode renderer/tests/temporal_test.cpp runs on WARP.
// Conventions (temporal_core.h): matrices row_major, clip_i = dot(row_i, v); mv = uv_prev - uv_cur (unjittered, uv 0..1, +v down);
// jitter in render pixels, the viewport of scene draws moved by +jitter. Depth 0 = near, 1 = far (D3D9).

cbuffer TemporalCB : register(b0) {
    row_major float4x4 g_invCurVP;   // inverse of this frame's (unjittered) view-projection
    row_major float4x4 g_prevVP;     // last frame's view-projection
    float4 g_size;                   // render w, h, 1/w, 1/h
    float4 g_dsize;                  // display w, h, 1/w, 1/h
    float4 g_jit;                    // jitter x, y (render px), blend alpha (0.04 .. 0.2), reset (1 = no history)
    float4 g_misc;                   // reactive gain, object depth tolerance, depth valid, PS_CameraMV: share of the distance a wire's neighbour may be off; PS_TAA: debug (1 = no history clamp: ghosting plant)
    float4 g_ocean;                  // 1 / tile length (m), 1 = ocean delta on, -, -   (V5: the game's 64x64 wave tile, world-periodic)
    float4 g_oceanScale;             // cWaveScale xyz: tile value -> metres
    row_major float4x4 g_reproj;     // g_prevVP * g_invCurVP, multiplied in double on the CPU (temporal_core.h reprojection)
};

struct VOut { float4 p : SV_Position; float2 uv : TEXCOORD0; };
VOut VS_Full(uint id : SV_VertexID) {
    VOut o; float2 t = float2((id << 1) & 2, id & 2);
    o.p = float4(t * float2(2, -2) + float2(-1, 1), 0, 1); o.uv = t; return o;
}

// ---- motion vectors: camera reprojection of the depth, or the object velocity where an object draw left one at this depth
Texture2D<float>  t_depth  : register(t0);
Texture2D<float4> t_objMv  : register(t1);   // xy = mv, z = ndc depth of the object draw, w = 1 written (object), 2 (sea surface)
Texture2D<float4> t_tile   : register(t2);   // wave tile of this frame (dx, dy, dz)
Texture2D<float4> t_tileP  : register(t3);   // wave tile of last frame
SamplerState      s_wrap   : register(s1);
float2 PS_CameraMV(VOut i) : SV_Target {
    const int2 px = int2(i.p.xy);
    if (g_misc.z < 0.5) return float2(0, 0);
    const float z = t_depth.Load(int3(px, 0));
    const float4 ob = t_objMv.Load(int3(px, 0));
    const bool sea = ob.w > 1.5 && abs(ob.z - z) <= g_misc.y && g_ocean.y > 0.5;
    if (!sea && ob.w > 0.5 && ob.w < 1.5 && abs(ob.z - z) <= g_misc.y) return ob.xy;
    if (ob.w < 0.5 || abs(ob.z - z) > g_misc.y) {   // shimmer 25.12: a wire the renderer drew one pixel wide (thin_aa) covers pixels its mesh does not: they move with the wire beside them
        float best = (1 - z) * g_misc.w; float2 mvn = 0; bool found = false;   // no further off than this share of the distance (1 - depth = near / distance)
        [unroll] for (int y = -1; y <= 1; y++) [unroll] for (int x = -1; x <= 1; x++) {
            const float4 n = t_objMv.Load(int3(clamp(px + int2(x, y), int2(0, 0), int2(g_size.xy) - 1), 0));
            if (n.w > 0.5 && n.w < 1.5 && abs(n.z - z) < best) { best = abs(n.z - z); mvn = n.xy; found = true; }
        }
        if (found) return mvn;
    }
    const float2 uv = (float2(px) + 0.5 - g_jit.xy) * g_size.zw;          // where this jittered sample sits unjittered
    const float4 ndc = float4(uv.x * 2 - 1, 1 - uv.y * 2, z, 1);
    // rtx3080 24.12: not pixel -> world -> last frame in float: a world of some km loses its last digits there (0.3 px rms of noise 4.6 km from the map's
    // origin with a still camera, 2.4 px at 28 km) and every upscaler shimmered with it. g_reproj goes there in one step; the world point only finds the wave.
    float4 p = mul(g_reproj, ndc);   // = prevVP * (world, 1) * h.w
    if (sea) {   // the wave moved the surface point: where it was = here - (displacement now - displacement then)
        const float4 h = mul(g_invCurVP, ndc); const float2 tuv = h.xz / h.w * g_ocean.x;
        const float3 dn = t_tile.SampleLevel(s_wrap, tuv, 0).xyz, dt = t_tileP.SampleLevel(s_wrap, tuv, 0).xyz;
        p -= mul(g_prevVP, float4((dn - dt) * g_oceanScale.xyz, 0)) * h.w;
    }
    if (p.w <= 0) return float2(0, 0);
    const float2 puv = float2(p.x / p.w * 0.5 + 0.5, 0.5 - p.y / p.w * 0.5);
    return puv - uv;
}

// ---- object velocity: drawn right after a game draw whose world matrix changed, same VB / IB, depth test LESS_EQUAL against the scene depth
cbuffer ObjCB : register(b0) {
    row_major float4x4 o_curW; row_major float4x4 o_prevW; row_major float4x4 o_curVP; row_major float4x4 o_prevVP;
    float4 o_scale; float4 o_offset; float4 o_fix;   // v0 * scale + offset (cVtxElemScale / Offset, 1 / 0 when the VS has none); fix.xy = D3D9 half pixel (as the game's VS)
};
#if OBJ_INT == 1
#define POS_T int4
#elif OBJ_INT == 2
#define POS_T uint4
#else
#define POS_T float4
#endif
struct OOut { float4 p : SV_Position; float4 cur : TEXCOORD0; float4 prev : TEXCOORD1; };
OOut VS_ObjVel(POS_T v : POSITION) {
    const float4 pos = float4(v) * o_scale + o_offset;
    OOut o; o.cur = mul(o_curVP, mul(o_curW, pos)); o.prev = mul(o_prevVP, mul(o_prevW, pos));
    o.p = o.cur; o.p.xy += o_fix.xy * o.p.w;
    return o;
}
// sea surface mask: drawn right after a sea draw with the game's own VS (only SV_Position read), depth LESS_EQUAL
float4 PS_SeaMask(float4 p : SV_Position) : SV_Target { return float4(0, 0, p.z, 2); }
float4 PS_ObjVel(OOut i) : SV_Target {
    const float2 c = float2(i.cur.x / i.cur.w * 0.5 + 0.5, 0.5 - i.cur.y / i.cur.w * 0.5);
    const float2 p = float2(i.prev.x / i.prev.w * 0.5 + 0.5, 0.5 - i.prev.y / i.prev.w * 0.5);
    return float4(p - c, i.cur.z / i.cur.w, 1);
}

// shimmer 25.12: meshes whose vertices choose one of several matrices (the game's *indexed* shaders: rails, rigging, guns, boats). Drawn again with the game's own vertex
// shader (and the wire geometry shader), so they cover the same pixels; r_reproj = last frame's view-projection * last frame's matrix * inverse(this frame's both)
cbuffer RigidCB : register(b0) { row_major float4x4 r_reproj; float4 r_size; float4 r_jit; };
float4 PS_RigidVel(float4 i : SV_Position) : SV_Target {
    const float2 uv = (i.xy - r_jit.xy) * r_size.zw;
    const float4 p = mul(r_reproj, float4(uv.x * 2 - 1, 1 - uv.y * 2, i.z, 1));
    if (p.w <= 0) return float4(0, 0, 0, 0);
    return float4(float2(p.x / p.w * 0.5 + 0.5, 0.5 - p.y / p.w * 0.5) - uv, i.z, 1);
}

// ---- reactive mask: how much the transparent / particle draws changed a pixel (FSR2's "opaque only vs final" rule)
Texture2D<float4> t_opaque : register(t0);
Texture2D<float4> t_final  : register(t1);
float PS_Reactive(VOut i) : SV_Target {
    const int2 px = int2(i.p.xy);
    const float3 a = t_opaque.Load(int3(px, 0)).rgb, b = t_final.Load(int3(px, 0)).rgb;
    const float3 d = abs(b - a) / (1 + max(a, b));
    return saturate(max(d.r, max(d.g, d.b)) * g_misc.x);
}

// ---- TAA resolve (upsampling when display > render): history reprojected by the dilated motion vector, clipped to the YCoCg
// neighbourhood of the current frame, blended with the current sample weighted by its distance to the output pixel
Texture2D<float4> t_cur     : register(t0);
Texture2D<float4> t_hist    : register(t1);
Texture2D<float2> t_mv      : register(t2);
Texture2D<float>  t_react   : register(t3);
Texture2D<float>  t_tdepth  : register(t4);
SamplerState      s_lin     : register(s0);
float3 YCoCg(float3 c) { return float3(dot(c, float3(0.25, 0.5, 0.25)), dot(c, float3(0.5, 0, -0.5)), dot(c, float3(-0.25, 0.5, -0.25))); }
float3 RGB(float3 y) { return float3(y.x + y.y - y.z, y.x + y.z, y.x - y.y - y.z); }
float3 hdrIn(float3 c) { return c / (1 + max(c.r, max(c.g, c.b))); }    // tonemapped weights (no fireflies in the clamp)
float3 hdrOut(float3 c) { return c / max(1e-5, 1 - max(c.r, max(c.g, c.b))); }
float3 clipAabb(float3 mn, float3 mx, float3 h) {
    const float3 c = 0.5 * (mx + mn), e = 0.5 * (mx - mn) + 1e-5, v = h - c, a = abs(v / e);
    const float m = max(a.x, max(a.y, a.z));
    return m > 1 ? c + v / m : h;
}
float4 histCatmull(float2 uv) {   // 5 bilinear taps (Jimenez)
    const float2 sz = g_dsize.xy, p = uv * sz, t1 = floor(p - 0.5) + 0.5, f = p - t1;
    const float2 w0 = f * (-0.5 + f * (1 - 0.5 * f)), w1 = 1 + f * f * (-2.5 + 1.5 * f), w2 = f * (0.5 + f * (2 - 1.5 * f)), w3 = f * f * (-0.5 + 0.5 * f);
    const float2 w12 = w1 + w2, tc12 = (t1 + w2 / w12) * g_dsize.zw, tc0 = (t1 - 1) * g_dsize.zw, tc3 = (t1 + 2) * g_dsize.zw;
    float4 r = t_hist.SampleLevel(s_lin, float2(tc12.x, tc0.y), 0) * (w12.x * w0.y) + t_hist.SampleLevel(s_lin, float2(tc0.x, tc12.y), 0) * (w0.x * w12.y)
             + t_hist.SampleLevel(s_lin, tc12, 0) * (w12.x * w12.y) + t_hist.SampleLevel(s_lin, float2(tc3.x, tc12.y), 0) * (w3.x * w12.y)
             + t_hist.SampleLevel(s_lin, float2(tc12.x, tc3.y), 0) * (w12.x * w3.y);
    const float ws = w12.x * w0.y + w0.x * w12.y + w12.x * w12.y + w3.x * w12.y + w12.x * w3.y;
    return max(0, r / ws);
}
float4 PS_TAA(VOut i) : SV_Target {
    const float2 uvD = i.p.xy * g_dsize.zw;                       // output pixel centre
    const float2 rp = uvD * g_size.xy + g_jit.xy;                   // in the jittered render grid
    const int2 c = clamp(int2(floor(rp)), int2(0, 0), int2(g_size.xy) - 1);
    float3 m1 = 0, m2 = 0, mn = 1e9, mx = -1e9, nearest = 0; float bestD = 2, bestZ = 2; int2 closest = c;
    [unroll] for (int y = -1; y <= 1; y++) [unroll] for (int x = -1; x <= 1; x++) {
        const int2 q = clamp(c + int2(x, y), int2(0, 0), int2(g_size.xy) - 1);
        const float3 s = YCoCg(hdrIn(t_cur.Load(int3(q, 0)).rgb));
        m1 += s; m2 += s * s; mn = min(mn, s); mx = max(mx, s);
        const float2 d = float2(q) + 0.5 - rp; const float dd = dot(d, d);
        if (dd < bestD) { bestD = dd; nearest = s; }
        const float z = t_tdepth.Load(int3(q, 0));
        if (z < bestZ) { bestZ = z; closest = q; }
    }
    const float3 cur = nearest;
    const float2 mv = t_mv.Load(int3(closest, 0));                 // dilated: the nearest surface's motion (edges keep their history)
    const float2 uvH = uvD + mv;
    const float react = t_react.Load(int3(c, 0));
    const bool off = any(uvH < 0) || any(uvH > 1) || g_jit.w > 0.5;
    if (off) return float4(hdrOut(RGB(cur)), 1);
    float3 h = YCoCg(hdrIn(histCatmull(uvH).rgb));
    if (g_misc.w < 0.5) {
        const float3 mu = m1 / 9, sg = sqrt(max(0, m2 / 9 - mu * mu));
        h = clipAabb(max(mn, mu - 1.25 * sg), min(mx, mu + 1.25 * sg), h);
    }
    const float wc = exp(-2.29 * bestD);                            // the current sample's weight by its distance (upsampling)
    const float a = saturate(max(g_jit.z * (0.5 + wc), react));
    return float4(hdrOut(RGB(lerp(h, cur, a))), 1);
}
