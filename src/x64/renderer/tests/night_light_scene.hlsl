// night_light_scene.hlsl - the made-up night scene of night_light_gpu.cpp: sky, a wavy sea, a lamp ship at the origin (bow to +z) and an enemy ship
// 1,000 m ahead, broadside on, with painted panels. Colour = picture values of a dark night, alpha = what is there (1 enemy, 0.6 lamp ship,
// 0.3 sea, 0 sky: the masks of the judge, never written by the night lights pass), depth as the game's collect pass leaves it.
cbuffer S : register(b0) { float4 eye, right, up, fwd; float4 row[4]; float4 par; };   // right / up scaled by tan(fov / 2); row = view-projection for places from the camera (with world places 47 km out the depth of every pixel shook, which the game's triangles do not); par.x = distance of the enemy
struct V { float4 pos : SV_Position; float2 uv : TEXCOORD0; };
V VS_Full(uint i : SV_VertexID) { V o; o.uv = float2((i << 1) & 2, i & 2); o.pos = float4(o.uv.x * 2 - 1, 1 - o.uv.y * 2, 0, 1); return o; }
struct Hit { float t; float3 n; float3 l; };
void box(float3 o, float3 d, float3 c, float3 h, inout Hit b) {
    const float3 id = 1 / (abs(d) < 1e-7 ? 1e-7 : d), a = (c - h - o) * id, e = (c + h - o) * id, lo = min(a, e), hi = max(a, e);
    const float n = max(lo.x, max(lo.y, lo.z)), f = min(hi.x, min(hi.y, hi.z));
    if (n > 0.5 && n < f && n < b.t) { b.t = n; b.n = n == lo.x ? float3(-sign(d.x), 0, 0) : n == lo.y ? float3(0, -sign(d.y), 0) : float3(0, 0, -sign(d.z)); b.l = o + d * n; }
}
void ship(float3 o, float3 d, inout Hit b) {   // bow to +z, about 175 m
    box(o, d, float3(0, 3, 0), float3(9, 5, 72), b);     box(o, d, float3(0, 3.5, 80), float3(4, 5.5, 9), b);
    box(o, d, float3(0, 12, 14), float3(6, 5, 11), b);   box(o, d, float3(0, 21, 12), float3(4, 5, 5), b);
    box(o, d, float3(0, 13, -8), float3(3, 7, 4), b);    box(o, d, float3(0, 12, -24), float3(3, 6, 4), b);
    box(o, d, float3(0, 10.5, 42), float3(4, 2, 5), b);  box(o, d, float3(0, 10.5, -48), float3(4, 2, 5), b);
    box(o, d, float3(0, 11, 53), float3(0.5, 0.4, 8), b); box(o, d, float3(0, 11, -59), float3(0.5, 0.4, 8), b);
    box(o, d, float3(0, 34, 9), float3(0.4, 9, 0.4), b); box(o, d, float3(0, 36, 9), float3(5, 0.25, 0.25), b);
}
float h1(float2 p) { return frac(sin(dot(p, float2(127.1, 311.7))) * 43758.5453); }
float3 paint(float3 l, float3 n) {
    const float2 q = abs(n.x) > 0.5 ? l.zy : abs(n.y) > 0.5 ? l.xz : l.xy;
    float v = 0.052 + 0.028 * h1(floor(q / float2(6, 2.5))) + 0.010 * h1(floor(q * 1.5));
    if (frac(q.x / 6) < 0.05 || frac(q.y / 2.5) < 0.08) v *= 0.55;
    v *= 0.75 + 0.35 * saturate(n.y) + 0.2 * saturate(n.x);
    return v * float3(0.85, 0.95, 1.1);
}
struct O { float4 c : SV_Target0; float z : SV_Depth; };
O PS_Scene(V i) {
    const float2 ndc = float2(i.uv.x * 2 - 1, 1 - i.uv.y * 2);
    const float3 d = normalize(fwd.xyz + right.xyz * ndc.x + up.xyz * ndc.y), o = eye.xyz;
    Hit b; b.t = 1e9; b.n = 0; b.l = 0; O r;
    r.c = float4(lerp(float3(0.020, 0.032, 0.044), float3(0.008, 0.014, 0.024), saturate(d.y * 3)), 0); r.z = 1;
    if (d.y < -1e-5) {
        float t = -o.y / d.y;
        if (t < 25000) {
            float3 p = o + d * t; const float amp = 0.5 * saturate(1 - t / 4000);
            [unroll] for (int k = 0; k < 3; ++k) { const float hgt = amp * (sin(p.x * 0.21 + p.z * 0.13) + 0.6 * sin(p.x * 0.09 - p.z * 0.31)); t = (hgt - o.y) / d.y; p = o + d * t; }
            b.t = t;
            const float g = sin(p.x * 0.21 + p.z * 0.13) * sin(p.x * 0.09 - p.z * 0.31);
            r.c = float4(float3(0.012, 0.022, 0.032) * (1 + 0.6 * g) + 0.05 * pow(saturate(g), 12) * saturate(1 - t / 1500), 0.3);
        }
    }
    const float ts = b.t; Hit s = b;
    ship(o, d, s); if (s.t < ts) { r.c = float4(paint(s.l, s.n), 0.6); }
    const float ta = s.t; Hit e = s; const float3 q = o - float3(0, 0, par.x);
    ship(float3(-q.z, q.y, q.x), float3(-d.z, d.y, d.x), e); if (e.t < ta) { r.c = float4(paint(e.l, e.n), 1); }
    if (e.t < 1e8) { const float4 w = float4(d * e.t, 1); r.z = saturate(dot(row[2], w) / dot(row[3], w)); }
    return r;
}
