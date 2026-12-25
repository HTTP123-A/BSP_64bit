// ocean_v5_game.hlsl - bien V5 trong host DX11 (BAN PATCH, chua thu trong game).
// V5.1 (09/12, ocean_look): phan chieu = tich phan BRDF moi truong xap xi (Karis 2014, "Physically Based Shading on Mobile")
//   thay Fresnel-rough x Smith G1 (G1 lam mat vet loa troi o goc la); lod cube = 0.4 x roughness; nang GGX + SSS nhan
//   "do lo mat troi" doc tu cube (troi u am -> khong lap lanh); san roughness rieng cho nang (bot lap lanh hat); bot tron 2 tang
//   (o goc + o xoay 30 do) theo nhieu 170 m de bot lap o; nguong bot tu dong theo phan bo J (host). Debug 8 = do lo mat troi, 9 = F.
// Thay PS cua 4 shader bien game (ocean0F3/0T3, ocean_vertexsampler0F3/0T3: cung mot ma) khi [v] ocean_v5=1.
// Giu nguyen hop dong cua ban dich R3 (DX9V vao, cbDX9 b0, cbFix b1, T0..T6) va lam lai DUNG cac buoc cua game:
//   phan chieu RT tau (T0), bong + bot vet tau (T1), cube troi (T2, xu ly C91), khuc xa (T3) + do sau (T6),
//   suong (v4), mat na nuoc (T6.x), ma hoa HDR (C34.y).
// V5 thay: Fresnel (Schlick co roughness, tran o goc la), roughness tang theo khoang cach (cube mip), than nuoc toi
//   (scatter x anh sang troi/nang) + hap thu theo kenh (Beer-Lambert), SSS dinh song, nang GGX, bot Jacobian tu
//   o song 64x64 cua game (CS_SurfaceV5), suong chan troi them.
// cbV5.mix.x = 0 -> mau ra = duong game (de kiem ban dich: phai trung anh goc).
// Nguon nguyen ly: Tessendorf 2001, Schlick 1994, Walter 2007 (GGX), Bruneton 2010, Lagarde 2011 (xem
// MOD\migrate\ocean\v5_proto\README.md). Khong chep code/texture cua game khac.
cbuffer cbDX9 : register(b0) { float4 C[256]; };
cbuffer cbFix : register(b1) { float4 g_fix; float4 g_clip[6]; };
cbuffer cbV5 : register(b2) {
    float4 v5Scatter;   // rgb albedo than nuoc (tuyen tinh), w = cuong do
    float4 v5SSS;       // rgb mau xuyen dinh song, w = cuong do
    float4 v5Absorb;    // rgb hap thu 1/m, w = he so cong them hap thu xam cua game (C28.x)
    float4 v5Rough;     // x gan, y xa, z khoang cach xa (m), w = F0
    float4 v5Foam;      // x cuong do bot Jacobian, y bo nhieu 0..1, z albedo bot, w = 1 neu co o song
    float4 v5Tile;      // x chu ky o song L0 (m, cLayerScale), y = 1/L0, z = he so phan chieu troi, w = dau(cWaveScale.y) / h_rms (doi o song -> do cao chuan hoa)
    float4 v5Sun;       // xyz huong TOI mat troi (-c52), w = he so nang GGX
    float4 v5SunCol;    // rgb mau nang (c44), w = gioi han nang (HDR)
    float4 v5Haze;      // x = 1 bat suong them, y = khoang cach suong 1/e (m), z = do phu cascade xoay, w = chu ky cum (m)
    float4 v5Mix;       // x = muc V5 (0 = game, 1 = V5), y = thoi gian (s, cong don C34.x), z = che do debug, w = bien do macro (ocean_v5_macro/100)
    float4 v5Foam2;     // DX11 10/12 (ocean_v5_foam2=1, native64): x = 1 bat, y = do xo uv bot (o song), z = do mem mep, w = muc van ben trong bot
    float4 v5Ext;       // V5.1: x = 1 dung do lo mat troi tu cube, y = san roughness cho nang, z = lod cube x roughness, w = chu ky nhieu tron bot (m)
    float4 v5ShoreA;    // J3 22/12 (ocean_v5_shore, sea_presets.tsv): rgb shallow tint over a bed near the surface (linear), w = its largest weight (0 = off)
    float4 v5ShoreB;    // rgb shallow tint over a bed some metres down, w = shore foam strength (0 = none)
    float4 v5Cloud;     // x = share of the sun's disc that is seen (sky::sunDisc: 1 clear, 0 behind thick cloud): the sea's highlights are mirrors of the disc; yzw 0
};
Texture2D T0 : register(t0); SamplerState S0 : register(s0); // Reflection
Texture2D T1 : register(t1); SamplerState S1 : register(s1); // ShadowTexture (a = bong, b = bot vet tau, rg = spray)
TextureCube T2 : register(t2); SamplerState S2 : register(s2); // CubeMap
Texture2D T3 : register(t3); SamplerState S3 : register(s3); // Refraction
Texture2D T4 : register(t4); SamplerState S4 : register(s4); // NormalMap (luoi chieu)
Texture2D T5 : register(t5); SamplerState S5 : register(s5); // NormalDetail
Texture2D T6 : register(t6); SamplerState S6 : register(s6); // DepthBuffer
Texture2D tTile : register(t12);   // o song game 64x64 half4 (dx, dy, dz, .) x cWaveScale = met
Texture2D tSurf : register(t13);   // CS_SurfaceV5: (dh/dx, dh/dz, J, bot), co mip
SamplerState sV5 : register(s12);  // tuyen tinh, wrap, co mip

static const float PI = 3.14159265;
// V5.1 do lo mat troi: ty le (cube huong mat troi / troi trung binh) <= LO -> 0 (u am), >= HI -> 1
#ifndef SUNVIS_LO
#define SUNVIS_LO 1.15
#endif
#ifndef SUNVIS_HI
#define SUNVIS_HI 2.15
#endif
static const float2x2 ROT1 = float2x2(0.8660254, -0.5, 0.5, 0.8660254);   // 30 do
// lookrender (23/12, [v] ocean_v5_look 0 / 1 / 2): the sea colour of the Blender menu renders (D:\BSP_work\newmis_pics WW2RPLT / PW02 / WW2SAVO):
//   deep, slightly desaturated body by view angle, stronger Fresnel sky mirror at grazing angles, darker troughs / lighter crests, the far sea
//   takes the haze's hue (no flat cyan band); High adds a soft sun glint path and a blurrier sky toward the horizon (one more cube tap).
//   Built as separate PS blobs (/D V5_LOOK=1 or 2, renderer/build.py); V5_LOOK=0 (Off) compiles NOTHING of it: the Off blob is byte for byte the
//   stock PS (tools/checks/sea_look.py proves it against b20rel). The body colour stays a function of the region colour (v5Scatter = sea_presets.tsv).
#ifndef V5_LOOK
#define V5_LOOK 0
#endif
#if V5_LOOK
#if V5_LOOK >= 2   // look_dlss 24/12: High stronger (the owner: High differs too little from Off; the menu renders have a darker, greyer body, a clear sky mirror and a broad glint). Low keeps the values below
#ifndef LK_DESAT
#define LK_DESAT 0.25
#endif
#ifndef LK_DESAT_GRAZE
#define LK_DESAT_GRAZE 0.35
#endif
#ifndef LK_DOWN
#define LK_DOWN 0.45
#endif
#ifndef LK_CREST
#define LK_CREST 0.20
#endif
#ifndef LK_TROUGH
#define LK_TROUGH 0.25
#endif
#ifndef LK_FRES
#define LK_FRES 0.60
#endif
#ifndef LK_HAZE
#define LK_HAZE 0.60
#endif
#ifndef LK_HAZE_D
#define LK_HAZE_D 0.50
#endif
#ifndef LK_FAR_MIX
#define LK_FAR_MIX 0.75
#endif
#ifndef LK_GLINT
#define LK_GLINT 1.0
#endif
#ifndef LK_GLINT_N0
#define LK_GLINT_N0 220.0
#endif
#ifndef LK_GLINT_N1
#define LK_GLINT_N1 26.0
#endif
#endif
#ifndef LK_GREY
#define LK_GREY float3(0.86, 1.04, 0.98)   // grey-green of luminance ~1 (Rec.709): the hue the body tends to
#endif
#ifndef LK_DESAT
#define LK_DESAT 0.25        // body desaturation looking straight down ...
#endif
#ifndef LK_DESAT_GRAZE
#define LK_DESAT_GRAZE 0.45  // ... + this much toward the horizon
#endif
#ifndef LK_DOWN
#define LK_DOWN 0.80         // body brightness looking straight down (1 at the horizon): deep water looks dark from above
#endif
#ifndef LK_CREST
#define LK_CREST 0.12        // body x (1 + LK_CREST x h), h = wave height in standard deviations (+-1.5)
#endif
#ifndef LK_TROUGH
#define LK_TROUGH 0.12       // sky reflection lost in a trough (h = -1): the wave walls hide the sky
#endif
#ifndef LK_FRES
#define LK_FRES 0.35         // share of the smooth Schlick Fresnel put back over the rough split-sum F (never lowers F)
#endif
#ifndef LK_HAZE
#define LK_HAZE 0.60         // far sea -> haze hue (same luminance) ...
#endif
#ifndef LK_HAZE_D
#define LK_HAZE_D 0.50       // ... over this x the preset's haze distance (v5Haze.y, 2.6 - 7 km)
#endif
#if V5_LOOK >= 2
#ifndef LK_FAR0
#define LK_FAR0 400.0        // High: distance (m) where the blurred sky reflection starts ...
#endif
#ifndef LK_FAR
#define LK_FAR 3000.0        // ... and where it reaches its full share
#endif
#ifndef LK_FAR_LOD
#define LK_FAR_LOD 1.5       // High: extra cube mips of the blurred reflection
#endif
#ifndef LK_FAR_MIX
#define LK_FAR_MIX 0.6
#endif
#ifndef LK_GLINT
#define LK_GLINT 0.35        // High: soft sun glint path (wide lobe round the mirror direction, x F x sun colour)
#endif
#ifndef LK_GLINT_N0
#define LK_GLINT_N0 300.0    // lobe exponent on a calm sea (~4 deg) ...
#endif
#ifndef LK_GLINT_N1
#define LK_GLINT_N1 40.0     // ... on a rough sea (~11 deg)
#endif
#ifndef LK_GLINT_OVC
#define LK_GLINT_OVC 0.10    // share left when the sun is hidden (sunVis 0; ocean_v5_sunvis=0 keeps sunVis 1)
#endif
#endif
#endif

float3 dx9_nrm(float3 v) { float d = dot(v, v); return d > 0 ? v * rsqrt(d) : float3(0, 0, 0); }
struct DX9V { float4 pos : SV_Position; float4 t0 : TEXCOORD0; float4 t1 : TEXCOORD1; float4 t2 : TEXCOORD2; float4 t3 : TEXCOORD3; float4 t4 : TEXCOORD4; float4 t5 : TEXCOORD5; float4 t6 : TEXCOORD6; float4 t7 : TEXCOORD7; float4 t8 : COLOR0; };

// ------------------------------------------------------------------ tien ich
// gap p ve +-256 truoc khi bam: xa goc ban do p * 456 vuot do chinh xac float32, frac() ra gan hang so (nhieu bot thanh
// khoi / phang tu ~1-3 km). |p| < 256 cho ket qua y het ban cu (nen mang macro xz/700 khong doi).
// oceanopt 19/12 (hash lattice): the noise hash runs only in CS_HashLattice (end of this file), once at V5 init, into a 513 x 513 table:
// entry (x + 256, y + 256) = hash22(x, y), x, y = -256..256. The PS needs it only at integer points and Loads the entry of the wrapped point.
// 25.12 (owner: the wake seen from above is a grid of one star): the old hash frac(p * float2(123.34, 456.21)) .. repeats at integer points after
// exactly 50 x 100 cells (0.34 * 50 and 0.21 * 100 are whole numbers): 0.27 m bubbles came back every 13.5 m. Now an integer hash (pcg2d, Jarzynski &
// Olano 2020, JCGT 9(3)) with the full period of 512 cells, two independent values an entry (Worley takes both from one Load, no ALU hash per pixel).
// The same function: wkHash2L (wake_s2.hlsli, sea VS) and cpuHash22 (bsp_r4host.cpp, BSPCHECK ocean_hash, bit-exact).
float2 hash22(int2 i) {
    uint2 v = (uint2(i) & 511u) * 1664525u + 1013904223u;
    v.x += v.y * 1664525u; v.y += v.x * 1664525u; v ^= v >> 16u; v.x += v.y * 1664525u; v.y += v.x * 1664525u; v ^= v >> 16u;
    return float2(v >> 8u) / 16777216.0;
}
Texture2D<float2> tHashLattice : register(t11);
float2 latticeHash2(float2 i) { return tHashLattice.Load(int3((int2(i) + 256) & 511, 0)); }   // i: integer-valued
float latticeHash(float2 i) { return latticeHash2(i).x; }
#define WK_LATTICE 1
float4 latticeQuad(float2 i) {   // both ends wrapped separately
    int2 a = int2(i) + 256; int4 t = int4(a, a + 1) & 511;
    return float4(tHashLattice.Load(int3(t.xy, 0)).x, tHashLattice.Load(int3(t.zy, 0)).x,
                  tHashLattice.Load(int3(t.xw, 0)).x, tHashLattice.Load(int3(t.zw, 0)).x);
}
// J3 (22/12) shallow water: depth of the bed under this pixel (m below the surface, + = under water). The game's depth buffer holds no bottom
// over deep sea, Pb is then the camera (above the surface): <= 0 = no bed seen. v5ShallowW = weight of the shallow tint: 0 without a bed,
// 0 from V5_SHALLOW_MAX m down (tools/checks/sea_presets.py runs CS_ShoreCheck on WARP: weight > 0 only for 0 < depth < 20 m).
#define V5_SHALLOW_MAX 20.0
float v5BedDepth(float3 Pb) { return -Pb.y; }
float v5ShallowW(float below) { return smoothstep(0.05, 0.4, below) * (1.0 - smoothstep(6.0, V5_SHALLOW_MAX, below)); }
float v5ShoreW(float below) { return below > 0.05 ? 1.0 - smoothstep(0.0, 1.5, below) : 0.0; }   // shore foam: the last 1.5 m to the waterline
float vnoise(float2 p) {
    float2 i = floor(p), f = frac(p); float2 w = f * f * (3.0 - 2.0 * f);
    float4 v = latticeQuad(i);
    return lerp(lerp(v.x, v.y, w.x), lerp(v.z, v.w, w.x), w.y);
}
#include "rain_fx.hlsli"   // V4 (22/12): rain rings, rain roughness, lightning on the sea (cbRainFx b5; unbound = 0 = off)
// cube troi cua game, xu ly nhu ocean0F3 (C91: x cong, y mu, z chia, w do bao hoa), lod theo roughness
float3 skyGame(float3 d, float lod) {
    float3 c = T2.SampleLevel(sV5, d, lod).rgb;
    float3 s = min(max(exp2(log2(abs(c)) * C[91].y) / C[91].z + C[91].x, 0.0), 7.0);
    float3 sc = c * s;
    float l = dot(sc, float3(0.3, 0.59, 0.11));
    return C[91].w * (l - c * s) + sc;
}
// The reflected ray mirrored at the horizon. The texels along the cube's horizon are mixed with its dark lower half: abs(y) alone let every point of a
// wave whose ray is exactly level read them = thin dark contour lines round every facet and dark grain farther out (24.12, seen in storms). The ray
// stays 1.5 texels of the mip it reads above the horizon (smoothly: no new edge), plus the height a rough patch of sea reflects from on average: its
// lobe is about rough^2 wide, a single level ray would still mark the haze band of the sky as a line. Judge: tools/visuals/sea_judge.py (dark lines).
float3 v5AboveHorizon(float3 r, float lod, float width, float rough) {
    float e = 3.0 * exp2(ceil(lod)) / max(width, 1.0) + rough * rough;   // a texel at the middle of a face spans 2 / width of the direction
    return normalize(float3(r.x, sqrt(r.y * r.y + e * e), r.z));
}
float fresnelSchlick(float f0, float c) { return f0 + (1.0 - f0) * pow(1.0 - c, 5.0); }
float fresnelSchlickRough(float f0, float c, float r) { return f0 + (max(1.0 - r, f0) - f0) * pow(1.0 - c, 5.0); }
float ggxD(float nh, float a) { float a2 = a * a, d = nh * nh * (a2 - 1.0) + 1.0; return a2 / (PI * d * d); }
float smithG1(float nx, float a) { float k = a * 0.5; return nx / (nx * (1.0 - k) + k); }
// tich phan BRDF moi truong (split-sum) xap xi giai tich, Karis 2014: ty le phan chieu trung binh cua mat nham theo N.V va roughness
// (F0 = 0.02: 0.02 nhin thang xuong, ~0.7 o goc la khi nhan, ~0.37 khi roughness 0.3) -> khong "bac" ma van giu vet loa troi
float envBRDF(float f0, float nv, float r) {
    const float4 c0 = float4(-1.0, -0.0275, -0.572, 0.022), c1 = float4(1.0, 0.0425, 1.04, -0.04);
    float4 q = r * c0 + c1;
    float a004 = min(q.x * q.x, exp2(-9.28 * nv)) * q.x + q.y;
    float2 AB = float2(-1.04, 1.04) * a004 + q.zw;
    return f0 * AB.x + AB.y;
}
float lumW(float3 c) { return dot(c, float3(0.2126, 0.7152, 0.0722)); }

// Whitecap foam (24.12; owner: "flat pure-white hard-edged blobs"): opacity of the foam at xz for the amount d (0..1, soft: the wave tile's folding).
// A froth of three cell sizes (1.9 / 0.7 / 0.27 m; a size below 5 .. 2 pixels fades to its mean, px = metres a pixel) is compared with the amount: thin foam
// = separate bubbles and lace, thick foam = a sheet that keeps holes; the edge is as wide as the amount needs to fall, never a cut. At most 0.85.
float v5FoamLace(float2 xz, float d, float px) {
    float3 w = float3(0.40, 0.33, 0.27) * saturate(1.67 - px * float3(1.75, 4.76, 12.3));   // whole from 5 pixels a cell, its mean at 2 (25.12: at 3 pixels it was still drawn: blocks from 1000 m)
    float2 q = xz + (vnoise(xz / 3.1 + 5.7) - 0.5) * float2(1.1, -0.8);   // bends the cells: no square lattice in the lace
    float3 n = float3(vnoise(q / 1.9 + v5Mix.y * 0.04), vnoise(mul(ROT1, q) / 0.7 + 3.3), vnoise(q / 0.27 + 11.0)) - 0.5;
    float p = 0.5 + 1.8 * dot(w, n);
    d = saturate(d * 1.15) * 0.80;
    float lace = smoothstep(0.70 - d, 1.30 - d, p) * (0.30 + 0.70 * d) * (1.0 + 1.6 * w.z * n.z + 0.6 * w.y * n.y);   // bubbles show inside the sheet too
    float film = 0.22 * d * (1.0 + n.x);                                                                             // the thin milky water round the froth
    return min(max(lace, film) * smoothstep(0.0, 0.15, d), 0.85);
}
// Light of foam: a matt white surface under the scene's sun and sky, as a white ship side has it. The result is divided by the game's own water factor
// (C90.y, 1 .. 2.5 by scene), which the whole sea is multiplied with at the end: it is a gain of the water's colour, foam took it too and burnt out.
float3 v5FoamLight(float3 sun, float up, float nl, float sunVis, float3 sky) {
    return v5Foam.z * 0.65 * (sun * nl * saturate(up + 0.1) * lerp(0.35, 1.0, sunVis) + sky) / max(C[90].y, 1.0);
}

#ifndef V5_WAKE
#define V5_WAKE 0
#endif
#if V5_WAKE
// ------------------------------------------------------------------ ship wake S2/S3 (16/12, replaces S1b): wake_s2.hlsli
// Built as a second PS (fxc /D V5_WAKE=1 -> g_psOceanV5Wake); the host binds it only with [v] ocean_v5_wake=1 and ships in the list, so
// with the wake off the picture comes from the very same PS_OceanV5 as before. The VS of the sea lifts the water by the same height
// field (host-patched ocean_vertexsampler VS), this PS uses its exact gradient for the normal and the foam history texture (t14) for
// the foam: foam stays where the water was, spreads and fades in 20-40 s, follows a curved course.
#include "wake_s2.hlsli"
Texture2D tWakeFoam : register(t14);   // CS_WakeFoam: r thick, g thin, b slick (camera-centred, wkMap)
SamplerState sWake : register(s13);    // linear clamp
#include "wake_buf.hlsli"              // wakebuf (19/12, the only wake path): cbWakeBuf b4, tWakeBuf t16, wbSample
// J1 (22/12, owner: battleship wake / bow foam blocky, pixelated). The history is 1.5-2 m a texel; a chase camera has 0.05-0.1 m pixels.
//  (A) the bilinear read went through pow / smoothstep / wkCover thresholds: a threshold of a bilinear field = straight contour pieces
//      that kink on the texel lines (diamonds, stair steps) -> cubic B-spline read (C2, 4 bilinear taps) where a pixel is < 1 texel;
//  (B) the course angle (alpha) came from the nearest texel: the streaks turned at every texel edge -> squares inside the foam ->
//      wkFoamAxis: the 4 texels' axes blended as vectors, weighted by their foam (an empty texel has no say);
//  (C) both still on a world-axis grid -> wkFoamWarp: a world-fixed warp of the read point by +-0.6 texel (texel lines become wavy).
// ocean_v5_wake_smooth=0 (wkDiff.w = 0) turns (A) and (C) off; (B) is always on. Proof: tools/wake_turn/foam_grid.py; check: tools/checks/ocean_ps_check.py.
float4 wkFoamCubic(float2 uv, float N) {   // cubic B-spline of tWakeFoam (Sigg & Hadwiger 2005: 4 bilinear taps)
    float2 t = uv * N - 0.5, i = floor(t), f = t - i, f2 = f * f, f3 = f2 * f;
    float2 w0 = (1.0 - 3.0 * f + 3.0 * f2 - f3) / 6.0, w1 = (4.0 - 6.0 * f2 + 3.0 * f3) / 6.0, w2 = (1.0 + 3.0 * f + 3.0 * f2 - 3.0 * f3) / 6.0, w3 = f3 / 6.0;
    float2 g0 = w0 + w1, g1 = w2 + w3, p0 = (i - 0.5 + w1 / g0) / N, p1 = (i + 1.5 + w3 / g1) / N;
    return g0.y * (g0.x * tWakeFoam.SampleLevel(sWake, p0, 0) + g1.x * tWakeFoam.SampleLevel(sWake, float2(p1.x, p0.y), 0))
         + g1.y * (g0.x * tWakeFoam.SampleLevel(sWake, float2(p0.x, p1.y), 0) + g1.x * tWakeFoam.SampleLevel(sWake, p1, 0));
}
float wkFoamAxis(float2 uv, float N) {   // course axis of the foam (angle / pi): blended axes of the 4 bilinear texels, weight = bilinear x foam
    float2 c; float4 w = wkGatherW(uv, N, c);
    float4 r = tWakeFoam.GatherRed(sWake, c), g = tWakeFoam.GatherGreen(sWake, c);
    return wkAxisBlend(tWakeFoam.GatherAlpha(sWake, c), w * (max(r, g) + 0.004));
}
float2 wkFoamWarp(float2 xz) {   // world-fixed, cells of 3.7 texels (the Jacobian stays > 0.5: no fold), -0.5 .. 0.5
    float2 q = xz / (3.7 * wkMap.z);
    return float2(wkNoiseD(q + 2.3).x, wkNoiseD(q.yx + 7.9).x) - 0.5;
}
#endif

struct PSOUT { float4 oC0 : SV_Target0; };
PSOUT PS_OceanV5(DX9V IN) {
    PSOUT OUT = (PSOUT)0;
    const float4 v0 = IN.t0, v1 = IN.t1, v2 = IN.t2, v3 = IN.t3, v4 = IN.t4, v5 = IN.t5, v6 = IN.t6;
    // ---------------- phap tuyen cua game (luoi chieu + 3 lop chi tiet, xa 1 km thi phang)
    float3 n0 = dx9_nrm((T4.Sample(S4, v0.xy).xyz - 0.5) * 2.0);
    float3 d1 = (T5.Sample(S5, v5.zw * C[92].x + C[93].xy).xzy - 0.5) * 2.0;
    float3 d2 = dx9_nrm((T5.Sample(S5, v5.zw * C[92].y + C[93].zw).xzy - 0.5) * 2.0);
    float far1k = sqrt(dot(v5.zw - C[6].xz, v5.zw - C[6].xz)) - 1000.0;
    float3 d3 = dx9_nrm((T5.Sample(S5, v5.zw * C[92].z + C[94].xy).xzy - 0.5) * 2.0);
    float3 dd = far1k >= 0 ? float3(0, 1, 0) : d3;
    float3 nb = v5.y * ((d1 * rsqrt(abs(dot(d1, d1))) + d2) * 0.5 - n0) + n0;
    float3 N = dx9_nrm(lerp(nb, dd, 0.3));
    float3 I = dx9_nrm(float3(v3.zw, v4.x));            // camera -> diem
    float3 R = I - 2.0 * dot(I, N) * N;
    float Fg = pow(abs(1.0 - saturate(dot(R, N))), C[89].x) * C[89].y + C[89].z;
    // phan chieu RT (tau): alpha = do phu
    float4 lr = T0.Sample(S0, v0.zw * (1.0 / v1.x) + N.xz * 0.08) * float4(C[86].xyz, 1.0);
    if (0.1 - Fg >= 0) lr = float4(C[86].xyz, 0.0);
    float4 cube = T2.Sample(S2, R);
    float3 cs = min(max(exp2(log2(abs(cube.rgb)) * C[91].y) * (1.0 / C[91].z) + C[91].x, 0.0), 7.0);
    float3 skyc = cube.rgb * cs;
    float3 sky = C[91].w * (dot(skyc, float3(0.3, 0.59, 0.11)) - cube.rgb * cs) + skyc;
    float lrw = saturate(lr.w * 0.5);
    float3 reflG = lerp(sky, lr.rgb, lrw) * C[87].xyz;
    // bong + bot vet tau + spray
    float4 sh = T1.Sample(S1, v2.xy * (1.0 / v2.z));
    float4 sp = T1.Sample(S1, float2(v2.w, v3.x) * (1.0 / v3.y));
    float s = saturate(sh.w + C[90].w);
    // khuc xa + do sau
    float rw = 1.0 / v1.w;
    float4 rf = T3.Sample(S3, v1.yz * rw);
    if (0.5 < C[34].y) rf.rgb = max(pow(rf.rgb * 0.0434782617, 4.0), rf.rgb * 0.00833333377);
    float rfk = 1.0 / (rf.w + 1.0);
    float3 refr = rf.rgb * rfk;
    const float3 dk = float3(1.52587891e-05, 0.00390625, 1.0);
    float dep = max(dot(T6.Sample(S6, v1.yz * rw + C[77].xy).yzw, dk), 0.0);
    dep = max(dep, dot(T6.Sample(S6, v1.yz * rw + C[79].xy).yzw, dk));
    float4 dc = T6.Sample(S6, v1.yz * rw + C[81].xy);    // tam: x = mat na nuoc
    dep = max(dep, dot(dc.yzw, dk));
    dep = max(dep, dot(T6.Sample(S6, v1.yz * rw + C[83].xy).yzw, dk));
    dep = max(dep, dot(T6.Sample(S6, v1.yz * rw + C[85].xy).yzw, dk));
    float3 Pb = v6.xyz * dep + C[6].xyz;                // diem day / vat duoi nuoc
    float3 Ps = C[6].xyz - I * (C[6].y / I.y);          // diem tren mat phang y = 0
    float lenV = length(Pb - Ps);
    float Tv = 1.0 / exp2(lenV * C[28].x * 1.44269502);
    float Td = saturate(1.0 / exp2(abs(Pb.y) * C[28].x * 1.44269502));
    float Tg = saturate(lerp(Tv, Td, 0.8));
    float3 wat = Tg * (refr - C[74].xyz) + C[74].xyz;
    wat = Tg * (wat - wat * C[88].xyz) + wat * C[88].xyz;
    // ---------------- mau game
    float3 cg = lerp(wat, reflG * C[90].x, saturate(Fg));
    cg = cg * s * C[90].y;
    cg = lerp(cg, (sp.x * s) * C[95].xyz, sp.y);
    cg += sh.z * s;

    float3 c = cg;
    [branch] if (v5Mix.x > 0.0) {
        // ---------------- V5
        float3 V = -I;
        float distXZ = length(v5.zw - C[6].xz);
        float dist = distXZ / max(length(I.xz), 1e-3);
        float2 xz = v5.zw;
        float3 L = normalize(v5Sun.xyz);
        float3 sunC = v5SunCol.rgb;
        // cum song lon (macro): bien doi cham, pha lap lai cua o 30 m o xa
        float mac = saturate((0.5 * vnoise(xz / v5Haze.w + 0.013 * v5Mix.y) + 0.3 * vnoise(xz / v5Haze.w * 2.03 + 17.1) + 0.2 * vnoise(xz / v5Haze.w * 4.11 + 31.7)) * 1.6 - 0.3);
        // DX11 09/12 (user: bot loang kieu vet ran): bien do macro quanh 0.5 x v5Mix.w (ocean_v5_macro/100, mac dinh 0.45),
        // giam tiep theo khoang cach (con 40% o 3 km) -> mang sang/toi xa muot hon
        mac = 0.5 + (mac - 0.5) * v5Mix.w * lerp(1.0, 0.4, saturate(dist / 3000.0));
        // do doc + J + bot tu o song (cascade 0 = dung anh xa cua game) + cascade xoay 30 do, nho 0.243 L0
        float fDist = saturate(1.0 - dist / (0.5 * v5Rough.z));
        if (v5Foam2.x > 0.5) fDist = saturate(1.0 - dist / (1.2 * v5Rough.z));   // foam2: whitecaps visible to ~2.6 km (preset 3)
        float J = 1.0, foam = 0.0, h = 0.0, slopeVar = 0.0;
        float3 Nv = N;
        if (v5Foam.w > 0.5) {
            float2 uv0 = xz * v5Tile.y;
            float pixLod = log2(max(dist * 0.0015 * 64.0 * v5Tile.y, 1.0));   // ~mip theo kich thuoc pixel
            float4 s0 = tSurf.SampleLevel(sV5, uv0, pixLod);
            J = s0.z;
            h = tTile.SampleLevel(sV5, uv0, pixLod).y * v5Tile.w;   // da chuan hoa: ~ +-1 = 1 do lech chuan, + = len
            float L1 = 0.243;
            float2 uv1 = mul(ROT1, xz) * v5Tile.y / L1 + 0.37;
            float fade1 = saturate(1.0 - dist / (v5Tile.x * L1 * 40.0)) * v5Haze.z;
            float4 s1 = tSurf.SampleLevel(sV5, uv1, log2(max(dist * 0.0015 * 64.0 * v5Tile.y / L1, 1.0)));
            float2 sl1 = mul(s1.xy, ROT1);                     // do doc khong doi khi thu nho ca L lan h
            Nv = normalize(N + float3(-sl1.x, 0.0, -sl1.y) * fade1);
            slopeVar = (1.0 - fade1) * dot(sl1, sl1) * 0.25 * v5Haze.z;
            J = min(J, lerp(1.0, s1.z, fade1 * 0.5));
            // V5.1: bot doc o mip cao hon 1 bac (mang mem, khong cham vuong), tron o goc va o xoay theo nhieu ~170 m
            [branch] if (fDist > 0.0) {
                float f0 = tSurf.SampleLevel(sV5, uv0, pixLod + 1.0).w;
                float f1 = tSurf.SampleLevel(sV5, uv1, log2(max(dist * 0.0015 * 64.0 * v5Tile.y / L1, 1.0)) + 1.0).w;
                [branch] if (v5Foam2.x > 0.5) {
                    // foam2: o song 64x64 lap lai theo chu ky L0 -> hang cham bot thang hang hoi tu ve chan troi. Xo uv bot bang nhieu
                    // cham (~90 / 230 m, +-v5Foam2.y o) va tron them cascade thu 3 (xoay 67 do, 0.61 L0): moi vung lay pha khac nhau.
                    float2 wq = float2(vnoise(xz / 93.0 + 1.7) + 0.5 * vnoise(xz / 231.0 + 4.1), vnoise(xz / 93.0 + 8.3) + 0.5 * vnoise(xz / 231.0 + 9.9)) / 1.5 - 0.5;
                    float lodF = pixLod + 1.0;
                    float g0 = tSurf.SampleLevel(sV5, uv0 + wq * v5Foam2.y, lodF).w;
                    const float2x2 ROT2 = float2x2(0.3907311, -0.9205049, 0.9205049, 0.3907311);   // 67 do
                    float L2 = 0.61;
                    float2 uv2 = mul(ROT2, xz) * v5Tile.y / L2 + 0.71 - wq.yx * v5Foam2.y;
                    float g2 = tSurf.SampleLevel(sV5, uv2, log2(max(dist * 0.0015 * 64.0 * v5Tile.y / L2, 1.0)) + 1.0).w;
                    float n3 = vnoise(xz / 127.0 + 2.9);
                    float w0 = saturate(1.0 - abs(n3 - 0.2) * 2.5), w2 = saturate(1.0 - abs(n3 - 0.8) * 2.5), w1 = saturate(1.0 - w0 - w2);
                    foam = (g0 * w0 + lerp(f0, f1, saturate(fade1 + 0.5)) * w1 + g2 * w2) / max(w0 + w1 + w2, 1e-3);
                } else {
                    float mixN = smoothstep(0.3, 0.7, vnoise(xz / v5Ext.w + 5.3));
                    foam = lerp(f0, f1, mixN * saturate(fade1 + 0.5));
                }
            }
        }
#if V5_WAKE
        float wkIn = 0.0, wkFoam = 0.0, wkAer = 0.0, wkCrest = 0.0, wkSpk = 0.0, wkAo = 1.0; float2 wkG = 0.0; float3 wkDbg = 0.0;
        float wkAa = 0.6 * max(length(ddx(xz)), length(ddy(xz)));                          // anti-alias length of the Kelvin waves (m)
        float wkFade = saturate(1.0 - (distXZ - wkHead.w) / 1000.0);   // camera distance: gone 1 km after the start (the grid normal is flat there anyway)
        [branch] if ((wkHead.x > 0.5 || wkMap.w > 0.0) && (wkFade > 0.0 || v5Mix.z > 13.5)) {   // ships, or foam of ships that left
            float2 fuv = (xz - wkMap.xy) * wkMap.w;
            // v8: past the foam history (1.5 km square round the camera) the stern wash comes from wkFarWash, blended over the last 150 m
            float wkCov = wkMap.w > 0.0 ? saturate(min(min(fuv.x, 1.0 - fuv.x), min(fuv.y, 1.0 - fuv.y)) / (150.0 * wkMap.w)) : 0.0;
            // v11: wkU = flow of the water (m/s) of the strongest wash here
            WkSum ws = wkSumZero();
            [branch] if (all(xz >= wkBox.xy) && all(xz <= wkBox.zw)) {
                wkIn = 1.0;
                // wakebuf (19/12, the only path since the per-ship loop was removed): the ships' height / arms / near foam / flow / far wash from the world-space wake
                // buffer (CS_WakeBuf, once per texel and frame): one read per pixel, no loop over the ships (tools/checks/ocean_ps_check.py)
                ws = wbSample(xz, wkAa);
                float3 ru = wkRuffle(xz, length(ws.hs.yz), wkAa); ws.hs.yz += ru.yz; ws.armF.x = max(ws.armF.x, ru.x);   // v11 chop where the wake is steep
            }
            float3 hs = ws.hs; float wkNear = ws.nearF, wkNearDir = ws.nearDir, hbMax = ws.hbMax; float3 wkArmF = ws.armF;
            float2 fw = ws.fw; float fwBest = ws.fw.x, fwDir = ws.fwDir; float3 wkU = float3(ws.U, 0.0);
            float aChurn = wbHead.z;   // the host's mean of wkD.w over the ships
            float4 fh = 0.0, fa = 0.0;
            float fpx = wkAa / 0.6;
            [branch] if (all(fuv > 0.0) && all(fuv < 1.0)) {
                float tw, th_; tWakeFoam.GetDimensions(tw, th_);
                const bool smoothF = wkDiff.w > 0.5;   // J1: ocean_v5_wake_smooth
                float2 fuvW = fuv;
                [branch] if (smoothF && fpx < 2.0 * wkMap.z) fuvW += wkFoamWarp(xz) * (1.2 / tw);   // (C) +-0.6 texel; sub-pixel past 2 texels a pixel
                fh = tWakeFoam.SampleLevel(sWake, fuvW, 0);
                float wc = smoothF ? saturate((wkMap.z - fpx) / (0.5 * wkMap.z)) : 0.0;   // (A) cubic below 0.5 texel a pixel, bilinear past 1 texel
                [branch] if (wc > 0.0) fh = lerp(fh, wkFoamCubic(fuvW, tw), wc);
                // v7: a pixel wider than 1.2 texels averages 4 taps (the 2 m history has no mips: shimmer at distance)
                [branch] if (fpx > 1.2 * wkMap.z) {
                    float2 o = 0.3 * fpx * wkMap.w * float2(1.0, 0.4);
                    fh = 0.25 * (fh + tWakeFoam.SampleLevel(sWake, fuvW + o, 0) + tWakeFoam.SampleLevel(sWake, fuvW - o, 0) + tWakeFoam.SampleLevel(sWake, fuvW + float2(-o.y, o.x), 0));
                }
                fa.a = wkFoamAxis(fuvW, tw);   // (B) alpha = flow angle / pi of the foam's ship, frozen where it was laid: blended axes, never the nearest texel
            }
            [branch] if (wkCov < 1.0 && wkIn > 0.5) {
                if (fwBest > 0.02 && (wkCov < 0.5 || max(fh.r, fh.g) <= 0.02)) fa.a = fwDir;   // before fh changes: an empty history texel takes the path's course
                fh.rb = lerp(fw, fh.rb, wkCov); fh.g *= wkCov;
            }
            wkDbg = v5Mix.z < 17.5 ? float3(wkNear, fh.g, fh.r) : float3(wkNear, wkArmF.x, 0.0);
            float3 ch = 0.0;
            [branch] if (fh.r > 0.01) ch = wkChurnFlow(xz, fh.r, aChurn, wkAa, wkMap2.w, wkU.xy);   // churn: the wash has relief, carried by its flow (v11)
            wkG = clamp((hs.yz + 0.8 * ch.yz + wkArmF.yz) * wkHead.z, -0.3, 0.3) * wkFade;   // 18/12: churn x0.8 + arm ripples; tilt <= 0.3 (steeper = a white
            // sky-mirror sheet); the sea's own detail normal (Nv) and roughness stay: the wake is added on top, nothing is flattened
            wkCrest = saturate((hs.x - 0.25 * hbMax) / (0.75 * hbMax)) * 0.8 * wkFade;   // thin raised crest (bow wave, Kelvin crests): translucent (v8c 0.5 -> 0.8)
            // v8c: under an overcast sky the wave normal hardly changes the colour, so the bow wave did not read as relief (c_bow_quarter):
            // the trough beside the hull and behind the bow crest sees less sky (the wave walls) -> up to 30 % darker; crests keep the light
            wkAo = 1.0 - 0.3 * saturate(-hs.x / (0.5 * hbMax)) * wkFade;
            Nv = normalize(Nv + float3(-wkG.x, 0.0, -wkG.y));
            // (16/12) the wake height is NOT added to h: crest SSS on the wake crests gave turquoise streaks in a rough sea
            [branch] if (max(max(fh.r, fh.g), max(wkNear, wkArmF.x)) * wkFade > 0.01) {
                // v7 (19/12) foam: world-anchored, bubbly, translucent, ageing. The history (r wash, g breaking, b slick) stays where it was laid;
                // its alpha keeps the flow angle. Age of the wash = 1 - thick / slick (thick decays 30 s, slick 150 s: the ratio falls as
                // exp(-t / 37 s) whatever the amount). Fresh = dense, bright, short streaks; old = long thin streaks, more and larger holes.
                float th = max(fh.r, fh.g) > 0.02 ? fa.a : wkNearDir;
                float2 fdir = float2(cos(th * WK_PI), sin(th * WK_PI));
                float Ft = fh.r * wkLight.y * wkFade, Fn = fh.g * wkLight.y * wkFade;
                float age = saturate(1.0 - fh.r / max(fh.b, 0.02));
                // v12 (render_replay B10.63: the wash behind the stern read as one flat white sheet): the turbulent wake breaks into patches of
                // several metres within seconds (boils, slicks between them); the bubble cells (0.2-0.5 m) are below a pixel at game distances
                float pat = 0.5 + (wkNoiseD(xz / 9.0 + 5.3).x - 0.5) * 0.65 * wkSeen(9.0, fpx) + (wkNoiseD(xz / 3.7 + 1.9).x - 0.5) * 0.35 * wkSeen(3.7, fpx);
                Ft *= lerp(1.0, smoothstep(0.1, 0.6, pat) * 1.15, 0.5 * saturate(0.3 + 1.5 * age));   // v12b: half weight (isotropic: round holes)
                float s1 = wkStreakAged(xz, th, fpx, age);   // v8: fixed stretches (the rings)
                float tw8 = wkMap2.w;
                float dT = saturate(Ft * 1.4), dN = saturate(max(Fn * 0.9, wkNear * wkLight.y * wkFade));
                // one bubble field for both kinds (cost): age / core of the stronger one
                float bub = wkBubbles(xz, lerp(0.15, age, dT / max(dT + dN, 1e-3)), max(smoothstep(0.75, 1.0, dT), smoothstep(0.8, 1.0, dN)), fpx, tw8, fdir * 0.25 + wkU.xy);   // v11: drift 0.25 m/s along the flow + the wake's own flow
                // v12: coverage of a froth pattern (wkCover): wash 2.6 m cells + its streaks, more holes with age; hull / breaking foam 1.2 m cells
                float bb = lerp(1.0, bub, 0.3);   // v12b: the bubble holes are round; the froth pattern carries the break-up
                // v12c (coordinator, target = real photo of a destroyer's race): fine dense froth at the stern, coarser and stringier with age
                // (two FIXED cell sizes blended by age, never a cell size varying per pixel), a soft feathered edge over metres, translucent lace
                // and only the bright cores near opaque
                float Dt = 0.7 * pow(saturate(Ft), 1.6) * (1.0 - 0.4 * age) * lerp(0.85, 1.0, saturate(3.0 * age));
                float Pf = 0.5, Pc = 0.5, wf = 1.0 - smoothstep(0.15, 0.6, age);
                [branch] if (wf > 0.01) Pf = wkFrothFlow(xz, th, 0.9, 5.0, s1, fpx);
                [branch] if (wf < 0.99) Pc = wkFrothFlow(xz + 13.1, th, 2.4, 7.0, s1, fpx);
                float vt = lerp(wkCover(Dt, Pc, fpx, 2.4, 0.28), wkCover(Dt, Pf, fpx, 0.9, 0.28), wf);
                vt *= (0.55 + 0.37 * smoothstep(0.3, 0.7, Dt * (0.6 + 0.8 * lerp(Pc, Pf, wf)))) * bb;   // opacity ~0.55, bright cores 0.92 (fresh race near the stern)
   // even the fresh race keeps holes; thin wash = lace
                float Dn = max(saturate(Fn * 0.9), saturate(wkNear * wkLight.y * wkFade) * 0.95);
                // 25/12 bow wave: torn like the sea's own whitecaps (v5FoamLace), in patches of some metres, never a closed sheet; the arms' dashes and the
                // flecks of steep water with it (one call: they were cut-out blobs beside it)
                float vn = v5FoamLace(xz + 31.3, min(max(Dn, saturate(wkArmF.x * wkLight.y * wkFade) * 0.7), 0.9) * (0.7 + 0.6 * pat), fpx);
                wkFoam = min(max(vt, vn), 0.9);                            // the densest froth still lets a little water through
                wkAer = saturate(Ft * 1.0) * (1.0 - wkFoam);   // v8c: 1.6 -> 1.0 (beige sheet)              // aerated water next to the foam (light, not turquoise: see body below)
                // foam relief: the foam is lumpy, not a decal (normal from the churn noise, x0.45 of the foam)
                float3 fb = wkNoiseD(xz / 1.7 + 17.0);
                Nv = normalize(Nv + float3(-fb.y, 0.0, -fb.z) * (0.45 * 0.5 / 1.7) * wkFoam * wkSeen(1.7, fpx));
                wkSpk = wkFoam * (wkNoiseD(xz / 0.3 + 77.0).x > 0.62 ? 1.0 : 0.0) * smoothstep(1.2, 0.4, fpx);   // v7: sparkle on bubble films (near only)
            }
        } else if (wkHead.x > 0.5 || wkMap.w > 0.0) {
            Nv = normalize(Nv); // Keep the same normal for fwidth across the fade.
        }
#endif
        // V4 rain (rain_fx.hlsli): a choppier sea and rings near the camera while it rains; rfRain.x = 0 (dry, or b5 unbound): nothing
        float rfWet = 0.0;
        [branch] if (rfRain.x > 0.0) {
            rfWet = rfRain.x;
            Nv = normalize(float3(Nv.x * (1.0 + rfSea.y * rfWet), Nv.y, Nv.z * (1.0 + rfSea.y * rfWet)));
            [branch] if (rfRain.y > 0.5) { float2 rs = rfRings(xz, dist); Nv = normalize(Nv + float3(-rs.x, 0.0, -rs.y)); }
        }
        float nv = max(dot(Nv, V), 1e-3);
        float nl = saturate(dot(Nv, L));
        float distT = saturate(dist / v5Rough.z);
        float rough = lerp(v5Rough.x, v5Rough.y, distT * distT * (3.0 - 2.0 * distT));
        rough = saturate(sqrt(rough * rough + slopeVar)) * lerp(1.0, 1.25, mac);
        rough = saturate(rough + rfSea.x * rfWet);   // V4: drops pit the surface: no mirror sea in rain
        // khu rang cua anh nang (Kaplanyan 2016): phuong sai phap tuyen trong pixel -> roughness them
        float3 dN = fwidth(Nv);
        float roughS = sqrt(saturate(rough * rough + min(2.0 * dot(dN, dN), 0.18)));
        // V5.1: ty le phan chieu = tich phan BRDF (da gom Fresnel + che khuat vi mat), thay cho Schlick-rough x Smith G1
        // the reflected sky takes only a little of that: at full weight a facet edge made one 2 x 2 pixel block rough = dark, grain all over a rough sea (24.12)
        float roughR = sqrt(saturate(rough * rough + min(dot(dN, dN), 0.03)));
        float F = envBRDF(v5Rough.w, nv, roughR);
        float3 Rv = reflect(-V, Nv);
        float down = saturate(-Rv.y * 8.0);   // tia phan chieu chui xuong: trung song khac, khong thay troi
        float cw, chh, cmips; T2.GetDimensions(0, cw, chh, cmips);
        float skyLod = roughR * v5Ext.z * max(cmips - 1.0, 0.0);
        Rv = v5AboveHorizon(Rv, skyLod, cw, roughR);
        float3 skyR = skyGame(Rv, skyLod);
        skyR *= lerp(1.0, 0.5, down);
        float3 refl = lerp(skyR, lr.rgb, lrw) * C[87].xyz * v5Tile.z;
        // than nuoc: anh sang troi (cube mip cao) + nang
        float top = max(cmips - 1.0, 0.0);
        float3 zenith = skyGame(float3(0, 1, 0), top);
        float3 skyIrr = zenith * 0.6 + skyGame(normalize(float3(V.x, 0.15, V.z)), top) * 0.4;
        // V5.1 do lo mat troi: cube huong mat troi (mip 2) sang hon trung binh troi bao nhieu (troi u am ~1 -> 0, nang gat -> 1)
        float sunVis = 1.0, sunRatio = 0.0;
        if (v5Ext.x > 0.5) {
            float lS = lumW(skyGame(normalize(float3(L.x, max(L.y, 0.02), L.z)), min(2.0, top)));
            float lA = lumW(zenith) * 0.5 + lumW(skyGame(normalize(float3(-L.x, 0.25, -L.z)), top)) * 0.5;
            sunRatio = lS / max(lA, 1e-4);
            sunVis = saturate((sunRatio - SUNVIS_LO) / (SUNVIS_HI - SUNVIS_LO));
        }
        float3 lightIn = skyIrr + sunC * saturate(L.y) * 0.35;
        float3 body = v5Scatter.rgb * v5Scatter.w * lightIn;
        // SSS dinh song mong, nhin nguoc nang
        float crest = saturate(h * 0.8 + 0.3);
        float back = pow(saturate(dot(V, -float3(L.x, 0.0, L.z) * 0.9 + float3(0, -0.1, 0))), 4.0);
        float sssK = v5SSS.w * crest * crest * (back * 0.8 + 0.2 * pow(saturate(1.0 - nv), 2.0)) * saturate(L.y * 3.0 + 0.2) * lerp(0.25, 1.0, sunVis);
        body += v5SSS.rgb * sunC * sssK * 0.08;
#if V5_LOOK
        // lookrender: the region's body colour by view angle. Straight down = the region's own deep colour, darker; toward the horizon the light
        // comes back from the upper metres = greyer, greener. Desaturated at equal luminance: the regions keep their hue order and brightness.
        float lkVy = saturate(V.y), lkG = (1.0 - lkVy) * (1.0 - lkVy);
        body = lerp(body, lumW(body) * LK_GREY, LK_DESAT + LK_DESAT_GRAZE * lkG) * lerp(LK_DOWN, 1.0, lkG);
        // troughs darker, crests lighter (light through the thin crest): h = normalised wave height of the tile (0 without the tile = no change)
        // look_dlss 24/12: only near: h is in standard deviations of the wave tile, so far off the same dark spots came back tile after tile (Pearl Harbor replay)
        float lkH = clamp(h, -1.5, 1.5) * saturate(1.0 - (dist - 120.0) * (1.0 / 380.0));
        body *= 1.0 + LK_CREST * lkH;
#endif
        // khuc xa that cua game qua hap thu theo kenh (nuoc nong thay day, nuoc sau = body)
        float3 ab = v5Absorb.rgb + C[28].x * v5Absorb.w;
        // bien sau: bo dem do sau khong co day -> Pb khong nam duoi mat nuoc (game dung abs(Pb.y) = do cao camera) -> than nuoc
        float below = v5BedDepth(Pb);
        float3 Trgb = below > 0.05 ? saturate(lerp(exp(-ab * lenV), exp(-ab * below), 0.8)) : 0.0;
        float3 water = lerp(body, refr, Trgb);
#if V5_WAKE
        water += body * wkAer * 0.35;   // aerated wash: a little lighter, same hue (16/12: no turquoise streaks)
#endif
        // J3 (22/12): shallow tint (lagoon / reef / beach) by the bed's depth, colours from the scene's preset (sea_presets.tsv); off: v5ShoreA.w = 0.
        // A hull seen through the water is a near-vertical bed: its depth changes along the surface as fast as the view ray falls (tan of the view
        // elevation), a reef or a beach much slower -> weight faded where the bed is steeper than ~1 : 1.5 (hulls seen from above, cliffs).
        float tintWeight = 0.0, shore = 0.0;
        float pixM = max(length(ddx(xz)), length(ddy(xz)));   // metres of sea a pixel (outside the branches: derivatives)
        float bedSlope = length(float2(ddx(below), ddy(below))) / max(length(float2(length(ddx(xz)), length(ddy(xz)))), 1e-3);   // outside the branch (derivatives)
        [branch] if (v5ShoreA.w > 0.0 && below > 0.05 && below < V5_SHALLOW_MAX) {
            float nearBlend = smoothstep(0.0, 6.0, below);
            float flat_ = 1.0 - smoothstep(0.6, 1.2, bedSlope);
            tintWeight = v5ShallowW(below) * v5ShoreA.w * lerp(1.0, 0.85, nearBlend) * flat_;
            water = lerp(water, lerp(v5ShoreA.rgb, v5ShoreB.rgb, nearBlend) * lightIn, tintWeight);
            shore = v5ShoreW(below) * v5ShoreB.w * flat_;
        }
        // nang GGX
        float3 H = normalize(L + V);
        float rS = max(roughS, v5Ext.y);   // V5.1: san roughness cho nang -> vet nang lien, it hat lap lanh
        float a = rS * rS;
        float spec = ggxD(saturate(dot(Nv, H)), a) * smithG1(nv, a) * smithG1(max(nl, 1e-3), a) / (4.0 * nv + 1e-3);
        float3 specC = min(sunC * spec * fresnelSchlick(v5Rough.w, saturate(dot(V, H))) * nl * v5Sun.w * sunVis, v5SunCol.w);
        // bot Jacobian (bac dau song) + bo nhieu. V5.1: chi tinh nhieu (6 vnoise) o pixel co bot va trong tam bot (phan lon pixel bo qua)
        float fm = 0.0, froth = shore;   // froth = amount of foam for the lace below: whitecaps and shore in one call (cost)
        // V5.1: bot tat het o ~0.5 x khoang cach xa (1,5 km p1): xa hon thi o 75 m thanh luoi cham deu
        [branch] if (foam * fDist > 0.002) {
            // V5.1: bac dau chi o cac cum (nhom song lon, ~130 m, troi cham): o song lap lai nhung cum thi khong -> het luoi cham deu
            float clusN = 0.6 * vnoise(xz / 160.0 + v5Mix.y * 0.015) + 0.4 * vnoise(mul(ROT1, xz) / 61.0 + 3.1);
            float clus = v5Foam2.x > 0.5 ? smoothstep(0.25, 0.70, clusN) : smoothstep(0.55, 0.80, clusN);   // foam2: more of the sea has whitecaps
            float fmRaw = foam * v5Foam.x * clus * (0.6 + 0.8 * mac);
            [branch] if (v5Foam2.x > 0.5) {
                froth = max(shore, fmRaw * fDist);
            } else {
                float foamN = (0.5 * vnoise(xz * 0.9 + v5Mix.y * 0.05) + 0.3 * vnoise(xz * 1.83 + 7.0) + 0.2 * vnoise(xz * 3.7)) * 0.6 + vnoise(xz * 3.7 + 11.0) * 0.4;
                fm = saturate((fmRaw - foamN * v5Foam.y * 1.6) * 4.0) * fDist;   // nguong theo nhieu -> mang/vet bot, khong phai khoi trang
            }
        }
        [branch] if (froth > 0.0) fm = max(fm, v5FoamLace(xz, froth, pixM));   // the shore foam is the same froth (24.12: it was flat sheets with cut edges)
        float3 foamC = v5FoamLight(sunC, L.y, 0.5 + 0.5 * nl, sunVis, skyIrr) * lerp(float3(0.80, 0.90, 0.96), 1.0, smoothstep(0.2, 0.7, fm));   // thin foam = bubbles under water: a little bluer
#if V5_LOOK
        // lookrender: the split-sum F of a rough surface loses the grazing mirror of the renders -> part of the smooth Schlick back (never lower);
        // a trough sees the wave walls rather than the sky
        F = lerp(F, max(F, fresnelSchlick(v5Rough.w, nv)), LK_FRES);
        refl *= 1.0 - LK_TROUGH * saturate(-lkH);
#if V5_LOOK >= 2
        // High (1): toward the horizon a blurrier sky (one more cube tap, LK_FAR_LOD mips up): the far sea is a soft mirror, not a sparkling band
        float lkFar = saturate((dist - LK_FAR0) / (LK_FAR - LK_FAR0)) * LK_FAR_MIX;   // none near the camera: the extra tap is skipped there
        [branch] if (lkFar > 0.0) {
            float3 lkSky = skyGame(Rv, min(roughS * v5Ext.z * max(cmips - 1.0, 0.0) + LK_FAR_LOD, top)) * lerp(1.0, 0.5, down);
            refl = lerp(refl, lerp(lkSky, lr.rgb, lrw) * C[87].xyz * v5Tile.z, lkFar);
        }
        // High (2): soft sun glint path: a wide lobe round the mirror direction (narrow on a calm sea), x F, broken by the macro swell, none on foam
        float lkN = lerp(LK_GLINT_N0, LK_GLINT_N1, saturate(roughS * 2.5));
        float lkLobe = pow(saturate(dot(Rv, L)), lkN) * saturate(L.y * 10.0);
        specC += min(sunC * (F * LK_GLINT * lkLobe * lerp(LK_GLINT_OVC, 1.0, sunVis) * lerp(0.6, 1.4, mac) * (1.0 - fm)), v5SunCol.w);
#endif
#endif
        specC *= v5Cloud.x;   // after the caps: every highlight above fades alike
        float3 cv = lerp(water, refl * C[90].x, F) + specC;
        [branch] if (rfFlash.w > 0.0) {   // V4 lightning: the flash in the sea, reflected like a bright patch of sky (lobe toward the strike) + a little light into the water
            float3 fd = normalize(float3(rfFlash.x, max(rfFlash.y, 0.03), rfFlash.z));
            float lobe = pow(saturate(dot(Rv, fd)), 10.0);
            // 24.12: the sea mirrors the sky the flash has lit, no more: the sky pass is drawn (1 + 2 x flash) times brighter (weather_fx_logic.h kSkyLift 2.0 =
            // 4.45 x kSeaFlash, which comes in rfSea.z), so the reflection, the light in the water and on the foam gain that factor, up to 2.2 x of it toward the
            // strike. Before, a gain of the raw sky cube without the scene's reflection scale (C87) was added: the sea shone brighter than the sky, a white sheet.
            float3 lift = float3(0.90, 0.95, 1.0) * (rfFlash.w * rfSea.z * 4.45);
            cv += lift * (refl * C[90].x * F * (1.0 + 1.2 * lobe) + body * (1.0 - F));
            foamC *= 1.0 + lift;   // the foam is lit by the same sky
        }
        cv += rfRingLight(skyIrr);   // V4 rain: crests and splashes of the rings catch the sky (0 when dry)
        cv = lerp(cv, foamC, fm);
#if V5_WAKE
        // wake foam (v12, render_replay of B10.63 USN17: the wake read as a tan carpet): lit exactly as the sea's own whitecap foam (foamC),
        // only shaded more by the wave normal (relief). v8-v11 multiplied it again by saturate(scene luminance x 2) and x 0.8 and capped it at
        // 6 x the open sea: the scene light counted twice, so under an overcast sky the foam came out at ~1/3 of the whitecaps = sky-tinted grey (tan)
        float wkBack = saturate(dot(V, -float3(L.x, 0.0, L.z))) * 0.6 + 0.4;
        cv += float3(0.0, 0.20, 0.17) * lumW(sunC) * saturate(L.y + 0.1) * 0.33 * wkCrest * wkBack * (1.0 - wkFoam);   // translucent crest seen against the light
        float3 wkFc = v5FoamLight(sunC, L.y, 0.2 + 0.8 * nl, sunVis, skyIrr);
        wkFc *= lerp(float3(0.80, 0.90, 0.96), 1.0, smoothstep(0.35, 0.8, wkFoam));   // v12c: thin foam = bubbles under water: blue-grey, translucent
        cv = lerp(cv, wkFc, wkFoam);
        cv += sunC * pow(saturate(dot(Nv, H)), 300.0) * 0.25 * wkSpk * sunVis * v5Cloud.x;   // v7: slight sun sparkle on the bubbles (foam otherwise matte)
#endif
#if V5_WAKE
        cv *= wkAo;
#endif
        cv = cv * s * C[90].y;
#if V5_WAKE
        cv = lerp(cv, (sp.x * s) * C[95].xyz, sp.y * wkHead.y);   // the game's own 2D trail, scaled (ocean_v5_wake_oldtrail)
#else
        cv = lerp(cv, (sp.x * s) * C[95].xyz, sp.y);
#endif
        cv += sh.z * s;
        if (v5Mix.z > 0.5) {   // debug: 1 = J, 2 = bot, 3 = roughness, 4 = r nang GGX / g huong phan chieu toi mat troi / b N.L, 5 = than nuoc, 6 = phan chieu x F, 7 = r F V5 / g F game / b T xanh
            cv = v5Mix.z < 1.5 ? saturate(1.0 - J).xxx : (v5Mix.z < 2.5 ? fm.xxx : (v5Mix.z < 3.5 ? rough.xxx : (v5Mix.z < 4.5 ? float3(specC.r, pow(saturate(dot(Rv, L)), 64.0), nl) : (v5Mix.z < 5.5 ? water : (v5Mix.z < 6.5 ? refl * C[90].x * F : (v5Mix.z < 7.5 ? float3(F, Fg, Trgb.b) : (v5Mix.z < 8.5 ? (sunRatio < 1.1 ? float3(0, 0, 1) : sunRatio < 1.3 ? float3(0, 1, 1) : sunRatio < 1.6 ? float3(0, 1, 0) : sunRatio < 2.0 ? float3(1, 1, 0) : sunRatio < 3.0 ? float3(1, 0.5, 0) : float3(1, 0, 0)) : F.xxx)))))));
        }
        if (v5Mix.z == 12 || v5Mix.z == 13) {   // T1 (ocean-64) / J3: 12 = shallow tint weight, 13 = shore foam
            OUT.oC0 = float4((v5Mix.z == 12 ? tintWeight : shore).xxx, 1.0);
            return OUT;
        }
        if (v5Mix.z > 9.5) cv = v5Mix.z < 10.5 ? n0 * 0.5 + 0.5 : float3(saturate(v0.x), saturate(v0.y), (v0.x < 0 || v0.x > 1 || v0.y < 0 || v0.y > 1) ? 1.0 : 0.0);   // DX11 10/12: 10 = grid normal n0, 11 = grid uv (b = outside 0..1)
#if V5_WAKE
        if (v5Mix.z > 13.5) cv = float3(wkFoam, saturate(length(wkG) * 4.0), wkIn * 0.35);   // debug 14: r = wake foam, g = slope, b = inside a ship's wake footprint
        if (v5Mix.z > 14.5) cv = v5Mix.z < 15.5 ? float3(wkAer, 1.0 - wkAo, wkCrest) : wkFc;   // debug 15: r = aerated wash, g = trough darkening, b = crest; 16 = wake foam colour (unmixed)
        if (v5Mix.z > 16.5) { OUT.oC0 = float4(wkDbg, 1.0); return OUT; }   // raw (no fog): 17 = r near foam (per pixel), g history breaking, b history thick; 18 = r near foam, g arm / chop foam
#endif
        c = lerp(cg, cv, saturate(v5Mix.x));
    }
    // ---------------- duoi cung nhu game: suong, mat na nuoc, ma hoa HDR
    // C90.z = the game's own flash on the sea (0.16 .. 0.72 while a strike shows: the whole sea x 11 .. 44, a white sheet). With the V4 lightning on, the sea's
    // flash is the lit sky above (rfFlash); both together burnt the sea out (24.12, logged and measured per term). Judge: tools/visuals/sea_judge.py.
    float k = (C[90].z * 60.0 * (rfFlash.w > 0.0 ? 1.0 - saturate(v5Mix.x) : 1.0) + 1.0) * s;
    float fog = saturate(v4.y);
    if (v5Mix.x > 0.0 && v5Haze.x > 0.5) {   // V5: suong chan troi them (cung mau suong game) -> giap troi lien
        float dist2 = length(v5.zw - C[6].xz) / max(length(I.xz), 1e-3);
        fog = lerp(fog, 1.0 - (1.0 - fog) * exp(-dist2 / v5Haze.y), saturate(v5Mix.x));
    }
#if V5_LOOK
    // lookrender: the far sea takes the hue of the haze at its own brightness before the game's fog (no flat cyan band at the horizon)
    float3 ck = c * k, fogC = float3(v4.zw, v5.x);
    [branch] if (v5Mix.x > 0.0) {
        float dl = length(v5.zw - C[6].xz) / max(length(I.xz), 1e-3);
        float hz = (1.0 - exp(-dl / (LK_HAZE_D * max(v5Haze.y, 1.0)))) * LK_HAZE * saturate(v5Mix.x);
        ck = lerp(ck, fogC * (lumW(ck) / max(lumW(fogC), 1e-4)), hz);
    }
    float3 o = lerp(ck, fogC, fog);
#else
    float3 o = lerp(c * k, float3(v4.zw, v5.x), fog);
#endif
    o = dc.x * (o - refr) + refr;
    if (0.5 < C[34].y) o = min(o * 120.0, pow(abs(o), 0.25) * 23.0);
    float4 oC0 = float4(o, 1.0);
#ifndef V5_ATEST
#define V5_ATEST 1
#endif
#if V5_ATEST   // oceanopt 19/12: V5_ATEST=0 = the same PS without the alpha-test discard. The host binds it when the game's alpha test passes alpha 1.0
                // (the sea always writes 1.0): no discard in the PS lets the GPU test depth / stencil BEFORE shading (early Z) although the sea writes depth
    { float a_ = oC0.w; float r_ = g_fix.y; int f_ = (int)g_fix.x;
      bool p_ = f_ == 0 || f_ == 8 || (f_ == 2 && a_ < r_) || (f_ == 3 && a_ == r_) || (f_ == 4 && a_ <= r_) ||
                (f_ == 5 && a_ > r_) || (f_ == 6 && a_ != r_) || (f_ == 7 && a_ >= r_);
      if (!p_) discard; }
#endif
    OUT.oC0 = oC0;
    return OUT;
}

// ------------------------------------------------------------------ CS: do doc, Jacobian, bot giu qua frame
// o song tTile (64x64, lap) x cWaveScale = doi cho the gioi (m). Khoang o = L0/64 m.
cbuffer cbV5Surf : register(b0) {
    float4 csScale;   // xyz = cWaveScale (C77 cua oceanheightmapgen), w = L0 (m)
    float4 csFoam;    // x dt (s), y bias J, z do dac bot moi, w tat dan (1/s)
};
Texture2D<float4> csTile : register(t0);
Texture2D<float4> csPrev : register(t1);
RWTexture2D<float4> csOut : register(u0);
[numthreads(8, 8, 1)]
void CS_SurfaceV5(uint3 id : SV_DispatchThreadID) {
    int2 p = int2(id.xy);
    float4 xp = csTile.Load(int3((p.x + 1) & 63, p.y, 0)), xm = csTile.Load(int3((p.x + 63) & 63, p.y, 0));
    float4 zp = csTile.Load(int3(p.x, (p.y + 1) & 63, 0)), zm = csTile.Load(int3(p.x, (p.y + 63) & 63, 0));
    float inv2 = 64.0 / (2.0 * max(csScale.w, 1e-3));   // 1 / (2 * khoang o)
    float3 s = csScale.xyz;
    float Jxx = (xp.x - xm.x) * s.x * inv2;
    float Jzz = (zp.z - zm.z) * s.z * inv2;
    float Jxz = 0.5 * ((zp.x - zm.x) * s.x + (xp.z - xm.z) * s.z) * inv2;
    float J = (1.0 + Jxx) * (1.0 + Jzz) - Jxz * Jxz;
    float2 slope = float2((xp.y - xm.y) * s.y * inv2 / max(1.0 + Jxx, 0.25), (zp.y - zm.y) * s.y * inv2 / max(1.0 + Jzz, 0.25));
    float prev = csPrev.Load(int3(p, 0)).w;
    float foam = max(prev * exp(-csFoam.w * csFoam.x), saturate((csFoam.y - J) * csFoam.z));
    csOut[p] = float4(slope, J, foam);
}

// oceanopt 19/12: the hash lattice table (see hash22): one thread per entry, 513 x 513, run once by the host at V5 init
RWTexture2D<float2> latOut : register(u0);
[numthreads(8, 8, 1)]
void CS_HashLattice(uint3 id : SV_DispatchThreadID) {
    if (id.x > 512 || id.y > 512) return;
    latOut[id.xy] = hash22(int2(id.xy) - 256);
}

// J3 (22/12): the shallow tint's depth rule, run by tools/checks/sea_presets.py on WARP (tools/checks/sea_shore/shore_test.cpp).
// Thread i: a bed at world height y = 40 - i * 0.5 m (40 m above the surface .. 87.5 m below); out = (v5ShallowW, v5ShoreW) of its depth.
RWStructuredBuffer<float2> shoreOut : register(u0);
[numthreads(64, 1, 1)]
void CS_ShoreCheck(uint3 id : SV_DispatchThreadID) {
    float below = v5BedDepth(float3(0.0, 40.0 - id.x * 0.5, 0.0));
    shoreOut[id.x] = float2(v5ShallowW(below), v5ShoreW(below));
}
