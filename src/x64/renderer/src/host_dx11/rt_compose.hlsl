// rt_compose.hlsl - RT (bsp_r4host_rt.inl): writes the ray-traced sun-shadow mask into the red channel of the game's ShadowTexture
// (RT1 of the variant-6 collect pass; .yzw = packed depth, kept by the blend write mask). Compiled on Windows to rt_compose_dxbc.h:
//   fxc /nologo /O3 /T vs_5_0|ps_5_0 /E <entry> /Vn rtc_<entry> /Fh tmp.h rt_compose.hlsl  (headers concatenated; entries below)
//   VSFull, PSMin, PSReplace (q0 with rt_temporal=0), PSMinDn, PSReplaceDn (spatial only), PSMinTa, PSReplaceTa (spatial + temporal: the default)
// Phase 4 distance policy (rt_far): RT within far * 0.75, the cascade atlas beyond far, a smooth blend between (both also fix the
// too-dark distant ships: coarse depth and other LODs at a few km). Min: min(lerp(rt, 1, f), atlas); replace: lerp(rt, atlas, f).
Texture2D<float>  tMask : register(t0);   // RT mask (1 lit .. 0 shadow), same size as the ShadowTexture
Texture2D<float4> tGame : register(t1);   // copy of the game's ShadowTexture before this pass (.x = cascade-atlas shadow)
Texture2D<float>  tDepth : register(t2);  // the collect pass' depth buffer (R24_UNORM_X8 view)
Texture2D<float4> tHist : register(t3);   // temporal: last frame's .x accumulated mask, .y its (1 - z) * kZ, .z frames accumulated
Texture2D<float4> tMotion : register(t4); // temporal: rt_vk object motion (.xyz world move to last frame, .w = 1 on an instance); unbound = 0
cbuffer cbRt : register(b0) { float4 invVP[4]; float4 prevVP[4]; float4 ta; float4 camFar; };   // rows, both relative to this frame's eye (double on the CPU: world coordinates of some km lose ~0.3 m at 1 km in float); ta = (alpha, width, height, history valid); camFar = (eye, far m; 0 = off)

float4 VSFull(uint id : SV_VertexID) : SV_Position { float2 uv = float2((id << 1) & 2, id & 2); return float4(uv * float2(2, -2) + float2(-1, 1), 0, 1); }

float3 relAt(int2 c, float z) {   // position of a pixel relative to the eye
    float2 ndc = float2((c.x + 0.5) / ta.y * 2 - 1, 1 - (c.y + 0.5) / ta.z * 2); float4 q = float4(ndc, z, 1);
    float4 w = float4(dot(invVP[0], q), dot(invVP[1], q), dot(invVP[2], q), dot(invVP[3], q)); return w.xyz / w.w;
}
float fade(int2 c) {   // 0 = RT, 1 = atlas
    if (camFar.w <= 0) return 0;
    float z = tDepth.Load(int3(c, 0)); if (z >= 1.0) return 0;
    float d = length(relAt(c, z));
    return smoothstep(camFar.w * 0.75, camFar.w, d);
}
float outMin(float r, int2 c) { return min(lerp(r, 1.0, fade(c)), tGame.Load(int3(c, 0)).x); }
float outRep(float r, int2 c) { return lerp(r, tGame.Load(int3(c, 0)).x, fade(c)); }

float4 PSMin(float4 pos : SV_Position) : SV_Target { int2 c = int2(pos.xy); return outMin(tMask.Load(int3(c, 0)), c).xxxx; }   // rt_mix=1
float4 PSReplace(float4 pos : SV_Position) : SV_Target { int2 c = int2(pos.xy); return outRep(tMask.Load(int3(c, 0)), c).xxxx; } // rt_mix=0

// Depth-aware 5x5 filter of the raw mask (all qualities with rt_temporal=1; q1/q2 also without). 1 - z of a D3D projection is about
// near / distance and affine in screen space on a plane, so each neighbour is compared with the plane through the centre pixel (gradient from
// the nearer neighbour of each axis, at most 4 % of the distance a pixel: a mast against the far background gets no slope), relative to the
// distance: no shadow bleeding over edges, and grazing decks / slopes keep their full filter. sd = standard deviation of the raw mask under
// the same weights (the temporal clamp's width).
float denoise(int2 c, out float sd) {
    float g[25];
    [unroll] for (int j = 0; j < 25; j++) g[j] = 1.0 - tDepth.Load(int3(c + int2(j % 5 - 2, j / 5 - 2), 0));
    float z0 = g[12], xr = g[13] - z0, xl = z0 - g[11], yd = g[17] - z0, yu = z0 - g[7], zr = max(z0, 1e-7);
    float2 gr = clamp(float2(abs(xr) < abs(xl) ? xr : xl, abs(yd) < abs(yu) ? yd : yu), -0.04 * zr, 0.04 * zr);
    float s = 0, s2 = 0, w = 0;
    [unroll] for (int i = 0; i < 25; i++) {
        int2 o = int2(i % 5 - 2, i / 5 - 2);
        float k = exp(-abs(g[i] - z0 - dot(gr, float2(o))) / zr * 25.0) * (i == 12 ? 2.0 : 1.0), m = tMask.Load(int3(c + o, 0));
        s += m * k; s2 += m * m * k; w += k;
    }
    s /= w; sd = sqrt(max(s2 / w - s * s, 0)); return s;
}
float4 PSMinDn(float4 pos : SV_Position) : SV_Target { int2 c = int2(pos.xy); float sd; return outMin(denoise(c, sd), c).xxxx; }
float4 PSReplaceDn(float4 pos : SV_Position) : SV_Target { int2 c = int2(pos.xy); float sd; return outRep(denoise(c, sd), c).xxxx; }

// Temporal accumulation, all qualities (rt_temporal=1; 23.12: q0 too, its one hard ray flickered on every edge as the camera moved by parts
// of a pixel). The history is reprojected through each pixel's own motion: camera (depth -> position -> last frame's view-projection) plus,
// on instances, their own move (tMotion: rt_vk finds the instance under the pixel and maps the point through its last-frame transform).
//   history  x accumulated mask, y (1 - z) * kZ (16-bit float: relative precision, kZ keeps far values out of the denormals), z frames N
//   lookup   the 4 bilinear taps, each only when it lies at the expected depth, weights renormalised; none -> N = 0 (a new pixel). A test
//            on the filtered value rejected whole silhouettes whenever they moved by a part of a pixel
//   clamp    to mean +- (kGamma * sd + kFloor) of this frame's raw 5x5: a shadow that moved away is dropped at once, but a single stray hit
//            that comes and goes in a lit area no longer throws the history between two values. A hard cut also lowers N (faster follow)
//   weight   of the new frame = max(rt_alpha, 1 / (N + 1)): plain average first, then exponential
// MRT: SV_Target0 = the ShadowTexture (red), SV_Target1 = the new history.
static const float kZ = 256, kGamma = 1.25, kFloor = 0.1, kNMax = 64;
struct TaOut { float4 shadow : SV_Target0; float4 hist : SV_Target1; };
float temporal(int2 c, out float4 hist) {
    float sd, d = denoise(c, sd), z = tDepth.Load(int3(c, 0)); hist = float4(d, (1.0 - z) * kZ, 1, 0);
    if (ta.w < 0.5 || z >= 1.0) return d;
    float4 w = float4(relAt(c, z), 1);
    float4 mo = tMotion.Load(int3(c, 0)); if (mo.w > 0.5) w.xyz += mo.xyz;   // a moving ship: where this point of it was last frame
    float4 p = float4(dot(prevVP[0], w), dot(prevVP[1], w), dot(prevVP[2], w), dot(prevVP[3], w));
    if (p.w <= 0) return d;
    float2 uv = float2(p.x / p.w * 0.5 + 0.5, 0.5 - p.y / p.w * 0.5);
    if (any(uv < 0) || any(uv > 1)) return d;
    float zp = max(1.0 - p.z / p.w, 1e-7);   // where this point was in last frame's depth terms
    float2 t = uv * ta.yz - 0.5, b = floor(t), f = t - b; float h = 0, N = 0, ws = 0;
    [unroll] for (int i = 0; i < 4; i++) {
        int2 o = int2(i & 1, i >> 1); float3 q = tHist.Load(int3(clamp(int2(b) + o, int2(0, 0), int2(ta.yz) - 1), 0)).xyz;
        float k = (o.x ? f.x : 1 - f.x) * (o.y ? f.y : 1 - f.y); k = abs(q.y / kZ - zp) <= zp * 0.05 ? k : 0;
        h += q.x * k; N += q.z * k; ws += k;
    }
    if (ws < 0.02) return d;   // disocclusion / something moved in front
    h /= ws; N /= ws;
    float r = kGamma * sd + kFloor, hc = clamp(h, d - r, d + r);
    N *= saturate(1.0 - 2.0 * max(abs(h - hc) - 0.1, 0));
    float m = lerp(hc, d, max(ta.x, 1.0 / (N + 1.0)));
    hist.x = m; hist.z = min(N + 1.0, kNMax); return m;
}
TaOut PSMinTa(float4 pos : SV_Position) { TaOut o; int2 c = int2(pos.xy); float r = temporal(c, o.hist); o.shadow = outMin(r, c).xxxx; return o; }
TaOut PSReplaceTa(float4 pos : SV_Position) { TaOut o; int2 c = int2(pos.xy); float r = temporal(c, o.hist); o.shadow = outRep(r, c).xxxx; return o; }
