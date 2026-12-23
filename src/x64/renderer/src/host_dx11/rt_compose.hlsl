// rt_compose.hlsl - RT (bsp_r4host_rt.inl): writes the ray-traced sun-shadow mask into the red channel of the game's ShadowTexture
// (RT1 of the variant-6 collect pass; .yzw = packed depth, kept by the blend write mask). Compiled on Windows to rt_compose_dxbc.h:
//   fxc /nologo /O3 /T vs_5_0|ps_5_0 /E <entry> /Vn rtc_<entry> /Fh tmp.h rt_compose.hlsl  (headers concatenated; entries below)
//   VSFull, PSMin, PSReplace (q0), PSMinDn, PSReplaceDn (q1/q2 spatial), PSMinTa, PSReplaceTa (q1/q2 spatial + temporal)
// Phase 4 distance policy (rt_far): RT within far * 0.75, the cascade atlas beyond far, a smooth blend between (both also fix the
// too-dark distant ships: coarse depth and other LODs at a few km). Min: min(lerp(rt, 1, f), atlas); replace: lerp(rt, atlas, f).
Texture2D<float>  tMask : register(t0);   // RT mask (1 lit .. 0 shadow), same size as the ShadowTexture
Texture2D<float4> tGame : register(t1);   // copy of the game's ShadowTexture before this pass (.x = cascade-atlas shadow)
Texture2D<float>  tDepth : register(t2);  // the collect pass' depth buffer (R24_UNORM_X8 view)
Texture2D<float2> tHist : register(t3);   // temporal: last frame's .x accumulated mask, .y its 1 - z
Texture2D<float4> tMotion : register(t4); // temporal: rt_vk object motion (.xyz world move to last frame, .w = 1 on an instance); unbound = 0
SamplerState sLin : register(s0);
cbuffer cbRt : register(b0) { float4 invVP[4]; float4 prevVP[4]; float4 ta; float4 camFar; };   // rows; ta = (alpha, width, height, history valid); camFar = (eye, far m; 0 = off)

float4 VSFull(uint id : SV_VertexID) : SV_Position { float2 uv = float2((id << 1) & 2, id & 2); return float4(uv * float2(2, -2) + float2(-1, 1), 0, 1); }

float3 worldAt(int2 c, float z) {
    float2 ndc = float2((c.x + 0.5) / ta.y * 2 - 1, 1 - (c.y + 0.5) / ta.z * 2); float4 q = float4(ndc, z, 1);
    float4 w = float4(dot(invVP[0], q), dot(invVP[1], q), dot(invVP[2], q), dot(invVP[3], q)); return w.xyz / w.w;
}
float fade(int2 c) {   // 0 = RT, 1 = atlas
    if (camFar.w <= 0) return 0;
    float z = tDepth.Load(int3(c, 0)); if (z >= 1.0) return 0;
    float d = distance(worldAt(c, z), camFar.xyz);
    return smoothstep(camFar.w * 0.75, camFar.w, d);
}
float outMin(float r, int2 c) { return min(lerp(r, 1.0, fade(c)), tGame.Load(int3(c, 0)).x); }
float outRep(float r, int2 c) { return lerp(r, tGame.Load(int3(c, 0)).x, fade(c)); }

float4 PSMin(float4 pos : SV_Position) : SV_Target { int2 c = int2(pos.xy); return outMin(tMask.Load(int3(c, 0)), c).xxxx; }   // rt_mix=1
float4 PSReplace(float4 pos : SV_Position) : SV_Target { int2 c = int2(pos.xy); return outRep(tMask.Load(int3(c, 0)), c).xxxx; } // rt_mix=0

// q1/q2 (4/8 jittered rays a pixel): a depth-aware 5x5 filter. 1 - z of a D3D projection is about near / distance, so the relative step of
// (1 - z) is the relative step of the distance: neighbours more than a few % nearer or farther do not count (no shadow bleeding over edges).
float denoise(int2 c) {
    float z0 = 1.0 - tDepth.Load(int3(c, 0)), s = 0, w = 0;
    [unroll] for (int y = -2; y <= 2; y++) [unroll] for (int x = -2; x <= 2; x++) {
        int3 p = int3(c + int2(x, y), 0); float z = 1.0 - tDepth.Load(p);
        float k = exp(-abs(z - z0) / max(z0, 1e-7) * 25.0) * (x == 0 && y == 0 ? 2.0 : 1.0);
        s += tMask.Load(p) * k; w += k;
    }
    return s / max(w, 1e-6);
}
float4 PSMinDn(float4 pos : SV_Position) : SV_Target { int2 c = int2(pos.xy); return outMin(denoise(c), c).xxxx; }
float4 PSReplaceDn(float4 pos : SV_Position) : SV_Target { int2 c = int2(pos.xy); return outRep(denoise(c), c).xxxx; }

// Temporal accumulation for q1/q2 (rt_temporal=1). The history is reprojected through each pixel's own motion: last frame's position of
// the surface = this position minus its screen motion. The motion comes from the RT pass itself (rt_shade.comp writes nothing for it):
// camera reprojection (depth -> world -> last frame's view-projection) plus, on instances, their own move (tMotion: rt_vk finds the
// instance under the pixel and maps the point through its last-frame transform); the 3x3 clamp + depth test catch the rest. MRT: SV_Target0 = the ShadowTexture
// (red), SV_Target1 = the new history (mask, 1 - z).
struct TaOut { float4 shadow : SV_Target0; float2 hist : SV_Target1; };
float temporal(int2 c, out float zOut) {
    float d = denoise(c); float z = tDepth.Load(int3(c, 0)); zOut = 1.0 - z;
    if (ta.w < 0.5 || z >= 1.0) return d;
    float4 w = float4(worldAt(c, z), 1);
    float4 mo = tMotion.Load(int3(c, 0)); if (mo.w > 0.5) w.xyz += mo.xyz;   // a moving ship: where this point of it was last frame
    float4 p = float4(dot(prevVP[0], w), dot(prevVP[1], w), dot(prevVP[2], w), dot(prevVP[3], w));
    if (p.w <= 0) return d;
    float2 uv = float2(p.x / p.w * 0.5 + 0.5, 0.5 - p.y / p.w * 0.5);
    if (any(uv < 0) || any(uv > 1)) return d;
    float2 h = tHist.SampleLevel(sLin, uv, 0);
    float zp = 1.0 - p.z / p.w;   // where this point was in last frame's depth terms
    if (abs(h.y - zp) > max(zp, 1e-7) * 0.05) return d;   // disocclusion / something moved in front
    float lo = 1, hi = 0;
    [unroll] for (int y = -1; y <= 1; y++) [unroll] for (int x = -1; x <= 1; x++) { float m = tMask.Load(int3(c + int2(x, y), 0)); lo = min(lo, m); hi = max(hi, m); }
    return lerp(clamp(h.x, lo, hi), d, ta.x);
}
TaOut PSMinTa(float4 pos : SV_Position) { TaOut o; int2 c = int2(pos.xy); float zz; float r = temporal(c, zz); o.shadow = outMin(r, c).xxxx; o.hist = float2(r, zz); return o; }
TaOut PSReplaceTa(float4 pos : SV_Position) { TaOut o; int2 c = int2(pos.xy); float zz; float r = temporal(c, zz); o.shadow = outRep(r, c).xxxx; o.hist = float2(r, zz); return o; }
