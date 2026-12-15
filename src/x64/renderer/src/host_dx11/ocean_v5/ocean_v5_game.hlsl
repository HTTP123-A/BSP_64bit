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

float3 dx9_nrm(float3 v) { float d = dot(v, v); return d > 0 ? v * rsqrt(d) : float3(0, 0, 0); }
struct DX9V { float4 pos : SV_Position; float4 t0 : TEXCOORD0; float4 t1 : TEXCOORD1; float4 t2 : TEXCOORD2; float4 t3 : TEXCOORD3; float4 t4 : TEXCOORD4; float4 t5 : TEXCOORD5; float4 t6 : TEXCOORD6; float4 t7 : TEXCOORD7; float4 t8 : COLOR0; };

// ------------------------------------------------------------------ tien ich
// gap p ve +-256 truoc khi bam: xa goc ban do p * 456 vuot do chinh xac float32, frac() ra gan hang so (nhieu bot thanh
// khoi / phang tu ~1-3 km). |p| < 256 cho ket qua y het ban cu (nen mang macro xz/700 khong doi).
float hash21(float2 p) { p -= 512.0 * round(p / 512.0); p = frac(p * float2(123.34, 456.21)); p += dot(p, p + 45.32); return frac(p.x * p.y); }
float vnoise(float2 p) {
    float2 i = floor(p), f = frac(p); float2 w = f * f * (3.0 - 2.0 * f);
    return lerp(lerp(hash21(i), hash21(i + float2(1, 0)), w.x), lerp(hash21(i + float2(0, 1)), hash21(i + float2(1, 1)), w.x), w.y);
}
// cube troi cua game, xu ly nhu ocean0F3 (C91: x cong, y mu, z chia, w do bao hoa), lod theo roughness
float3 skyGame(float3 d, float lod) {
    float3 c = T2.SampleLevel(sV5, d, lod).rgb;
    float3 s = min(max(exp2(log2(abs(c)) * C[91].y) / C[91].z + C[91].x, 0.0), 7.0);
    float3 sc = c * s;
    float l = dot(sc, float3(0.3, 0.59, 0.11));
    return C[91].w * (l - c * s) + sc;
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

#ifndef V5_WAKE
#define V5_WAKE 0
#endif
#if V5_WAKE
// ------------------------------------------------------------------ ship wake S1 (BSP_Source docs/proposals/ship_wake_design.md)
// Built as a second PS (fxc /D V5_WAKE=1 -> g_psOceanV5Wake); the host binds it only with [v] ocean_v5_wake=1 and ships in the list, so
// with the wake off the picture comes from the very same PS_OceanV5 as before. Normal perturbation + foam only (no geometry: S2).
// Ship space: x = metres behind the bow (bow 0, stern L), c = metres across (|c| = B/2 at the hull side).
// S1b (16/12): water pushed aside instead of a painted band. Foam is a DENSITY here (thick at the stem and the stern, thin along the
// sides, falling off away from the hull and with lower speed); the caller turns it into lacy patches with a noise texture and the
// waves, and lights it with the scene light (no glowing foam at night). Cost: the host sends only the N nearest ships in the view
// (ocean_v5_wake_ships, 8) with a box round all of them (wkBox: one test per pixel) and a bounding circle per ship (wkD).
#define WAKE_MAX 16
cbuffer cbWake : register(b3) {
    float4 wkHead;           // x = ships, y = share of the game's own trail (ocean_v5_wake_oldtrail / 100), z = slope gain, w = camera fade start (m)
    float4 wkBox;            // world box round every wake footprint: min x, min z, max x, max z
    float4 wkLight;          // x = 1 / scene light luminance at which the foam is at full brightness (ocean_v5_wake_light), y = foam strength
    float4 wkA[WAKE_MAX];    // xy = hull origin (world x, z), zw = forward (unit, the way the ship moves)
    float4 wkB[WAKE_MAX];    // x = L, y = B, z = speed (m/s), w = k = g / v^2 (transverse wave number)
    float4 wkC[WAKE_MAX];    // x = tan(Kelvin half angle), y = bow wave height (m), z = speed factor 0..1, w = reach (m)
    float4 wkD[WAKE_MAX];    // xy = centre of the bounding circle (world), z = radius^2, w = 1 / L
};
static const float WK_COSB = 0.8164966, WK_SINB = 0.5773503;   // divergent crests at 35.26 deg to the track
// xy = (dh/dx, dh/dz) of the wake height in world space, z = foam density 0..1, w = 1 inside any wake footprint (debug 14)
float4 wakeField(float2 xz) {
    float2 g = 0.0; float fo = 0.0, inside = 0.0;
    [loop] for (int i = 0; i < (int)wkHead.x; i++) {
        float2 q = xz - wkD[i].xy;
        [branch] if (dot(q, q) > wkD[i].z) continue;   // bounding circle: 3 ALU
        float2 F = wkA[i].zw, Rt = float2(F.y, -F.x);
        float L = wkB[i].x, B = wkB[i].y, v = wkB[i].z, k = wkB[i].w;
        float tanA = wkC[i].x, hb = wkC[i].y, sf = wkC[i].z, reach = wkC[i].w, iL = wkD[i].w;
        float2 d = xz - wkA[i].xy;
        float x = 0.5 * L - dot(d, F), c = dot(d, Rt), ac = abs(c);
        float halfB = 0.5 * B, Rb = 0.5 * B + 0.015 * v * v;   // bow cushion radius
        [branch] if (x < -Rb || x > reach || ac > max(x, 0.0) * tanA + B + Rb) continue;   // outside the wedge
        inside = 1.0;
        float xp = max(x, 0.0), xh = x * iL;
        // hull half width: sharp at the stem, full from 12 % of L, a little narrower at the stern
        float wH = halfB * sqrt(saturate(x / (0.12 * L))) * (1.0 - 0.2 * smoothstep(0.8, 1.0, xh));
        float onHull = smoothstep(-0.02, 0.03, xh) * (1.0 - smoothstep(0.97, 1.03, xh));
        float sOut = max(ac - wH, 0.0);   // metres out from the hull side
        // 1. bow cushion: the water piles up on the stem (short in front of it, longer along the sides)
        float xb = x < 0.0 ? 2.5 * x : 0.5 * x;
        float f = exp(-(xb * xb + c * c) / (Rb * Rb));
        // 2. bow wave: a ridge of pushed water that leaves the hull at ~11 deg and dies out over ~0.5 L
        float rb = ac - (wH + 0.2 * xp), wb = 0.2 * B + 0.03 * xp;
        f = max(f, exp(-(rb * rb) / (wb * wb)) * exp(-xp / (0.4 * L)) * smoothstep(-0.03, 0.02, xh) * 0.9);
        // 3. side band: thin and hugging the hull, thinner toward the middle, a little more again at the quarter
        float alongS = lerp(0.5, 0.25, smoothstep(0.15, 0.5, xh)) + 0.2 * smoothstep(0.65, 0.95, xh);
        f = max(f, exp(-sOut / (0.15 * B + 0.015 * v)) * alongS * onHull);
        // 4. stern wash: thick behind the stern, about the beam wide, widens and thins out over ~L (the game's own trail goes on)
        float xs = x - L, ws = 0.55 * B + 0.07 * max(xs, 0.0);
        float st = smoothstep(-0.12 * L, 0.02 * L, xs) * exp(-max(xs, 0.0) / L) * (1.0 - smoothstep(0.2 * ws, ws, ac)) * 0.8;
        f = max(f, st);
        // bow hump (slope only): the raised water that rolls off both sides
        float sx = 0.06 * L, sy = 0.9 * B, dxh = x - 0.03 * L;
        float hh = hb * exp(-(dxh * dxh) / (sx * sx) - (c * c) / (sy * sy));
        float gx = hh * (-2.0 * dxh / (sx * sx)), gc = hh * (-2.0 * ac / (sy * sy));
        // 5. Kelvin: weak transverse waves inside the wedge, divergent ridge on the cusp line, thin broken foam on its first crests
        [branch] if (x > 0.0) {
            float xr = max(xh, 0.05), fk = saturate(1.0 - x / reach); fk *= fk;
            float At = 0.06 * hb * rsqrt(xr), Ac = 0.22 * hb * exp2(-log2(xr) * (1.0 / 3.0));
            float edge = x * tanA, ins = 1.0 - smoothstep(edge * 0.85, edge + 0.3 * B, ac);
            float w = 0.06 * x + 0.3 * B, dr = ac - edge, G = exp(-(dr * dr) / (w * w));
            float kc = 1.5 * k, pc = kc * (x * WK_COSB + ac * WK_SINB);   // lambda_c = 2/3 lambda_t
            float sp, cp; sincos(pc, sp, cp);
            gx += (-At * k * sin(k * x) * ins - Ac * G * kc * WK_COSB * sp) * fk;
            gc += (-Ac * G * kc * WK_SINB * sp - Ac * cp * G * 2.0 * dr / (w * w)) * fk;
            float cq = saturate(cp);
            f = max(f, G * cq * cq * 0.45 * saturate(1.0 - x / (3.0 * L)) * smoothstep(0.1, 0.35, xh));
        }
        g += gx * (-F) + gc * (c >= 0.0 ? 1.0 : -1.0) * Rt;   // x = L/2 - d.F, |c| = sign(c) * d.Rt
        fo = max(fo, f * sf);
    }
    return float4(g, fo, inside);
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
        float J = 1.0, foam = 0.0, h = 0.0, slopeVar = 0.0;
        float3 Nv = N;
        if (v5Foam.w > 0.5) {
            float2 uv0 = xz * v5Tile.y;
            float pixLod = log2(max(dist * 0.0015 * 64.0 * v5Tile.y, 1.0));   // ~mip theo kich thuoc pixel
            float4 s0 = tSurf.SampleLevel(sV5, uv0, pixLod);
            J = s0.z; foam = s0.w;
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
            float f0 = tSurf.SampleLevel(sV5, uv0, pixLod + 1.0).w;
            float f1 = tSurf.SampleLevel(sV5, uv1, log2(max(dist * 0.0015 * 64.0 * v5Tile.y / L1, 1.0)) + 1.0).w;
            float mixN = smoothstep(0.3, 0.7, vnoise(xz / v5Ext.w + 5.3));
            foam = lerp(f0, f1, mixN * saturate(fade1 + 0.5));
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
            }
        }
#if V5_WAKE
        float wkIn = 0.0, wkFoam = 0.0; float2 wkG = 0.0;
        float2 wkUv = xz * 0.043 + float2(0.31, 0.17), wkDx = ddx(wkUv), wkDy = ddy(wkUv);   // noise texture coordinates (gradients outside the branch)
        [branch] if (wkHead.x > 0.5 && all(xz >= wkBox.xy) && all(xz <= wkBox.zw)) {   // one box round all wakes: most of the sea stops here
            float4 wk = wakeField(xz);
            wkIn = wk.w;
            float wkFade = saturate(1.0 - (distXZ - wkHead.w) / 1000.0);   // camera distance: gone 1 km after the start (the grid normal is flat there anyway)
            wkG = clamp(wk.xy * wkHead.z, -0.5, 0.5) * wkFade;
            Nv = normalize(Nv + float3(-wkG.x, 0.0, -wkG.y));
            [branch] if (wk.z * wkFade > 0.004) {
                // broken up: the game's detail normal map as a world-fixed noise texture (1 fetch) + the wave detail already read (d1, d2)
                // + the wave height (foam rides on the crests and opens in the troughs). Thick foam stays closed, thin foam turns to lace.
                float2 nt = T5.SampleGrad(S5, wkUv, wkDx, wkDy).xy - 0.5;
                float nz = saturate(0.5 + 1.8 * (nt.x + nt.y) + 0.3 * (d1.x + d2.z));
                float dens = wk.z * wkLight.y * saturate(0.6 + 0.4 * h) * wkFade;
                wkFoam = saturate((dens * 1.5 - nz * (1.0 - 0.3 * dens)) * 3.0) * lerp(0.75, 1.0, saturate(dens * 1.6 - nz * 0.5));
            }
        }
#endif
        float nv = max(dot(Nv, V), 1e-3);
        float nl = saturate(dot(Nv, L));
        float distT = saturate(dist / v5Rough.z);
        float rough = lerp(v5Rough.x, v5Rough.y, distT * distT * (3.0 - 2.0 * distT));
        rough = saturate(sqrt(rough * rough + slopeVar)) * lerp(1.0, 1.25, mac);
        // khu rang cua anh nang (Kaplanyan 2016): phuong sai phap tuyen trong pixel -> roughness them
        float3 dN = fwidth(Nv);
        float roughS = sqrt(saturate(rough * rough + min(2.0 * dot(dN, dN), 0.18)));
        // V5.1: ty le phan chieu = tich phan BRDF (da gom Fresnel + che khuat vi mat), thay cho Schlick-rough x Smith G1
        float F = envBRDF(v5Rough.w, nv, roughS);
        float3 Rv = reflect(-V, Nv);
        float down = saturate(-Rv.y * 8.0);   // tia phan chieu chui xuong: trung song khac, khong thay troi
        Rv.y = abs(Rv.y);
        float cw, chh, cmips; T2.GetDimensions(0, cw, chh, cmips);
        float3 skyR = skyGame(Rv, roughS * v5Ext.z * max(cmips - 1.0, 0.0));
        skyR *= lerp(1.0, 0.5, down);
        float3 refl = lerp(skyR, lr.rgb, lrw) * C[87].xyz * v5Tile.z;
        // than nuoc: anh sang troi (cube mip cao) + nang
        float top = max(cmips - 1.0, 0.0);
        float3 skyIrr = skyGame(float3(0, 1, 0), top) * 0.6 + skyGame(normalize(float3(V.x, 0.15, V.z)), top) * 0.4;
        // V5.1 do lo mat troi: cube huong mat troi (mip 2) sang hon trung binh troi bao nhieu (troi u am ~1 -> 0, nang gat -> 1)
        float sunVis = 1.0, sunRatio = 0.0;
        if (v5Ext.x > 0.5) {
            float lS = lumW(skyGame(normalize(float3(L.x, max(L.y, 0.02), L.z)), min(2.0, top)));
            float lA = lumW(skyGame(float3(0, 1, 0), top)) * 0.5 + lumW(skyGame(normalize(float3(-L.x, 0.25, -L.z)), top)) * 0.5;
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
        // khuc xa that cua game qua hap thu theo kenh (nuoc nong thay day, nuoc sau = body)
        float3 ab = v5Absorb.rgb + C[28].x * v5Absorb.w;
        // bien sau: bo dem do sau khong co day -> Pb khong nam duoi mat nuoc (game dung abs(Pb.y) = do cao camera) -> than nuoc
#ifndef V5_SHORE
#define V5_SHORE 0   // T1 (ocean-64 10/12): 1 = shallow tint + shore foam; off until DX11 review (on = new host hash)
#endif
        float below = -Pb.y;
        float3 Trgb = below > 0.05 ? saturate(lerp(exp(-ab * lenV), exp(-ab * below), 0.8)) : 0.0;
        float3 water = lerp(body, refr, Trgb);
#if V5_SHORE
        float nearBlend = smoothstep(0.0, 5.0, below);
        float tintWeight = smoothstep(0.05, 0.4, below) * lerp(0.6, 0.5, nearBlend) * (1.0 - smoothstep(5.0, 30.0, below));   // DX11 review: no step at the shoreline
        float3 tint = lerp(float3(0.10, 0.55, 0.50), float3(0.04, 0.28, 0.40), nearBlend);
        water = lerp(water, tint * lightIn, tintWeight);
#endif
        // nang GGX
        float3 H = normalize(L + V);
        float rS = max(roughS, v5Ext.y);   // V5.1: san roughness cho nang -> vet nang lien, it hat lap lanh
        float a = rS * rS;
        float spec = ggxD(saturate(dot(Nv, H)), a) * smithG1(nv, a) * smithG1(max(nl, 1e-3), a) / (4.0 * nv + 1e-3);
        float3 specC = min(sunC * spec * fresnelSchlick(v5Rough.w, saturate(dot(V, H))) * nl * v5Sun.w * sunVis, v5SunCol.w);
        // bot Jacobian (bac dau song) + bo nhieu. V5.1: chi tinh nhieu (6 vnoise) o pixel co bot va trong tam bot (phan lon pixel bo qua)
        float fm = 0.0;
        // V5.1: bot tat het o ~0.5 x khoang cach xa (1,5 km p1): xa hon thi o 75 m thanh luoi cham deu
        float fDist = saturate(1.0 - dist / (0.5 * v5Rough.z));
        if (v5Foam2.x > 0.5) fDist = saturate(1.0 - dist / (1.2 * v5Rough.z));   // foam2: whitecaps visible to ~2.6 km (preset 3)
        [branch] if (foam * fDist > 0.002) {
            float foamN = (0.5 * vnoise(xz * 0.9 + v5Mix.y * 0.05) + 0.3 * vnoise(xz * 1.83 + 7.0) + 0.2 * vnoise(xz * 3.7)) * 0.6 + vnoise(xz * 3.7 + 11.0) * 0.4;
            // V5.1: bac dau chi o cac cum (nhom song lon, ~130 m, troi cham): o song lap lai nhung cum thi khong -> het luoi cham deu
            float clusN = 0.6 * vnoise(xz / 160.0 + v5Mix.y * 0.015) + 0.4 * vnoise(mul(ROT1, xz) / 61.0 + 3.1);
            float clus = v5Foam2.x > 0.5 ? smoothstep(0.25, 0.70, clusN) : smoothstep(0.55, 0.80, clusN);   // foam2: more of the sea has whitecaps
            float fmRaw = foam * v5Foam.x * clus * (0.6 + 0.8 * mac);
            fm = saturate((fmRaw - foamN * v5Foam.y * 1.6) * 4.0) * fDist;   // nguong theo nhieu -> mang/vet bot, khong phai khoi trang
            [branch] if (v5Foam2.x > 0.5) {
                // foam2: mep mem (doc 4 -> 4 / (1 + z)), giua mang co van (bot loang, lo thung) thay cho mang trang phang
                float e = saturate((fmRaw * 1.6 - foamN * v5Foam.y * 0.7) * 4.0 / (1.0 + v5Foam2.z));
                float tex = vnoise(xz * 2.3 + v5Mix.y * 0.11) * 0.55 + vnoise(mul(ROT1, xz) * 5.1 + 3.3) * 0.45;
                fm = e * e * (3.0 - 2.0 * e) * lerp(1.0, smoothstep(0.15, 0.85, tex) * 0.75 + 0.25, v5Foam2.w) * fDist;
            }
        }
#if V5_SHORE
        float shore = 0.0;
        [branch] if (below > 0.05 && below < 1.6) {
            float breakup = vnoise(xz * 0.7 + v5Mix.y * 0.3);
            shore = (1.0 - smoothstep(0.0, 1.5, below)) * smoothstep(0.3, 0.7, breakup);
            fm = max(fm, shore * 0.8);
        }
#endif
        float3 foamC = v5Foam.z * (sunC * (0.5 + 0.5 * nl) * saturate(L.y + 0.1) * lerp(0.35, 1.0, sunVis) + skyIrr);
        float3 cv = lerp(water, refl * C[90].x, F) + specC;
        cv = lerp(cv, foamC, fm);
#if V5_WAKE
        // wake foam: lit like the crest foam but shaded by the waves (N.L) and multiplied by the scene light, so it is not white at night
        float wkLum = lumW(skyIrr + sunC * saturate(L.y));
        cv = lerp(cv, v5Foam.z * (sunC * (0.4 + 0.6 * nl) * saturate(L.y + 0.1) * lerp(0.35, 1.0, sunVis) + skyIrr) * saturate(wkLum * wkLight.x), wkFoam);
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
#if V5_SHORE
        if (v5Mix.z == 12 || v5Mix.z == 13) {   // T1 (ocean-64): 12 = shallow tint weight, 13 = shore foam
            OUT.oC0 = float4((v5Mix.z == 12 ? tintWeight : shore).xxx, 1.0);
            return OUT;
        }
#endif
        if (v5Mix.z > 9.5) cv = v5Mix.z < 10.5 ? n0 * 0.5 + 0.5 : float3(saturate(v0.x), saturate(v0.y), (v0.x < 0 || v0.x > 1 || v0.y < 0 || v0.y > 1) ? 1.0 : 0.0);   // DX11 10/12: 10 = grid normal n0, 11 = grid uv (b = outside 0..1)
#if V5_WAKE
        if (v5Mix.z > 13.5) cv = float3(wkFoam, saturate(length(wkG) * 4.0), wkIn * 0.35);   // debug 14: r = wake foam, g = slope, b = inside a ship's wake footprint
#endif
        c = lerp(cg, cv, saturate(v5Mix.x));
    }
    // ---------------- duoi cung nhu game: suong, mat na nuoc, ma hoa HDR
    float k = (C[90].z * 60.0 + 1.0) * s;
    float fog = saturate(v4.y);
    if (v5Mix.x > 0.0 && v5Haze.x > 0.5) {   // V5: suong chan troi them (cung mau suong game) -> giap troi lien
        float dist2 = length(v5.zw - C[6].xz) / max(length(I.xz), 1e-3);
        fog = lerp(fog, 1.0 - (1.0 - fog) * exp(-dist2 / v5Haze.y), saturate(v5Mix.x));
    }
    float3 o = lerp(c * k, float3(v4.zw, v5.x), fog);
    o = dc.x * (o - refr) + refr;
    if (0.5 < C[34].y) o = min(o * 120.0, pow(abs(o), 0.25) * 23.0);
    float4 oC0 = float4(o, 1.0);
    { float a_ = oC0.w; float r_ = g_fix.y; int f_ = (int)g_fix.x;
      bool p_ = f_ == 0 || f_ == 8 || (f_ == 2 && a_ < r_) || (f_ == 3 && a_ == r_) || (f_ == 4 && a_ <= r_) ||
                (f_ == 5 && a_ > r_) || (f_ == 6 && a_ != r_) || (f_ == 7 && a_ >= r_);
      if (!p_) discard; }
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
