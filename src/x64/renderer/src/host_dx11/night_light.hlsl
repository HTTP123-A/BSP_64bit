// night_light.hlsl - the night lights pass (bsp_r4host_night.inl): star shell flares and searchlight beams added to the picture after the game's
// hdrfinalpass (before the post AA), one full-screen triangle, additive. Compiled by renderer/build.py with fxc (ps_5_0, PS_NightLight) into
// night_light_ps.h, which is kept in the source tree too: the Linux build (DXVK-native, no HLSL compiler) uses the same bytes.
// Inputs: t0 = the depth of the game's collect pass (D24, R24_UNORM_X8 view; may be smaller than the target: sampled by uv),
// b0 = rows of the inverse view-projection of the collect pass (clip = M x world, rows as the VS registers hold them), the lights.
// Per pixel: the place behind it (depth), its normal (screen derivatives of the place), then per light
//   flare: diffuse light on the surface (smooth falloff to its radius) + the glow of the air around it (closed-form in-scattering of a point
//          light along the view ray, Sun et al. 2005 "airlight") + the burning flare itself (a small hot core where the ray passes it);
//   beam:  lights what it falls on and stays see-through in the air (owner 24.12: "foggy, hides the ships, square blocks").
//          On a surface: the picture behind the pixel is made BRIGHTER (out = add + picture x mul, from a copy of the picture: a blend cannot,
//          D3D11 clamps its factors to 1 on an 8 bit target), so the ship keeps its own
//          texture and contrast, plus a little light by its normal. In the air: the ray is cut with the cone exactly, all steps lie inside the cut,
//          the density is 0 at the border (soft edge) and thins with distance, the sum has a ceiling (AIR_MAX): never a white sheet, no bands.
cbuffer cbNight : register(b0) {
    float4 invRow[4];            // inverse view-projection, rows
    float4 eye;                  // xyz camera in the world (only its height is used: all places here are relative to the camera), w = far distance for sky pixels (m)
    float4 params;               // x light count, y beam steps, z glow strength (1 = 100 %), w 1 = the target view is sRGB (blends linear)
    float4 lpos[8];              // xyz place from the camera, w radius (flare) / length (beam)
    float4 lcol[8];              // rgb colour, a intensity 0..1
    float4 ldir[8];              // xyz beam direction, w cos(half angle); w == 0: a flare
};
Texture2D<float> Depth : register(t0);
Texture2D<float4> Picture : register(t1);   // copy of the target, seen through the same encoding
SamplerState S : register(s0);

// Places are relative to the camera: 47 km from the world's origin a float has no digits left for the view ray (the beam's edge came in strips 6 pixels wide)
float3 viewRay(float2 ndc) { const float4 c = float4(ndc, 0, 1); return normalize(float3(dot(invRow[0], c), dot(invRow[1], c), dot(invRow[2], c))); }
float3 unproject(float2 ndc, float z) {
    float4 c = float4(ndc, z, 1);
    float4 w = float4(dot(invRow[0], c), dot(invRow[1], c), dot(invRow[2], c), dot(invRow[3], c));
    return w.xyz / w.w;
}
// ---- the beam's look, in picture (display) values 0..1
#ifndef AIR_MAX
#define AIR_MAX 0.13        // most the beam in the air may add
#endif
#ifndef AIR_K
#define AIR_K 3.2           // brightness of the air in the beam
#endif
#ifndef AIR_POW
#define AIR_POW 1.3         // how fast the air gets thinner along the beam
#endif
#ifndef LIT_GAIN
#define LIT_GAIN 6.0        // a surface in the middle of the beam: its picture x (1 + this)
#endif
#ifndef LIT_ADD
#define LIT_ADD 0.34        // and this much light by its normal (a black hull at night has little picture to brighten)
#endif
#ifndef LIT_MAX
#define LIT_MAX 1.0         // most light on a surface, in full beams (six cruisers light one ship)
#endif
static const float LAMP_R = 0.6;       // m, the lamp's mirror: the beam starts this wide
static const float CONE_OUT = 1.7;     // the soft border ends at this x the half angle

// the place in the middle of depth texel c
float3 texelPlace(int2 c, float2 dim) {
    c = clamp(c, int2(0, 0), int2(dim) - 1);
    const float2 uv = (float2(c) + 0.5) / dim;
    return unproject(float2(uv.x * 2 - 1, 1 - uv.y * 2), Depth.Load(int3(c, 0)));
}
// normal from the depth texels, per axis the neighbour on the same surface (a silhouette gives no false normal). One step of the 24 bit depth is
// centimetres at 1 km, as wide as a pixel in the binoculars: next texels would give stripes and squares on the lit ship. So the neighbours lie as
// far apart as the step asks (2..12 texels), and where even that is too near the surface counts as facing the eye (the sea: up)
float3 surfaceNormal(float2 uv, float3 V) {
    float2 dim; Depth.GetDimensions(dim.x, dim.y);
    const int2 c = int2(uv * dim);
    const float3 P = texelPlace(c, dim), E = P;
    const float2 at = float2((c.x + 0.5) / dim.x * 2 - 1, 1 - (c.y + 0.5) / dim.y * 2); const float z = Depth.Load(int3(c, 0));
    const float bit = length(unproject(at, z - 64.0 / 16777216.0) - P) / 64, wide = length(unproject(at + float2(8 / dim.x, 0), z) - P) / 4;   // m: a step of the depth, a texel
    const float want = 12 * bit / max(wide, 1e-6); const int k = (int)clamp(ceil(want), 2, 12);
    const float3 r = texelPlace(c + int2(k, 0), dim) - P, l = P - texelPlace(c - int2(k, 0), dim);
    const float3 d = texelPlace(c + int2(0, k), dim) - P, u = P - texelPlace(c - int2(0, k), dim);
    const float3 down = dot(d, d) < dot(u, u) ? d : u, side = dot(r, r) < dot(l, l) ? r : l;
    const float3 n = cross(down, side); const float len = length(n);
    const float3 plain = P.y + eye.y < 3 ? float3(0, 1, 0) : -V;
    if (max(dot(down, down), dot(side, side)) > 0.01 * dot(E, E) || !(len > 1e-9)) return plain;   // a mast or a wire: no neighbour on it
    return normalize(lerp(plain, dot(n, V) > 0 ? -n / len : n / len, saturate(k / max(want, 1e-3))));
}
// how much of the light is there at (squared) angle u2 from the axis, 1 = the border: soft core, 0 with slope 0 at the border
float profile(float u2) { const float k = saturate(1 - u2); return k * k; }


float4 PS_NightLight(float4 pos : SV_Position, float2 uv : TEXCOORD0) : SV_Target0 {
    const float2 ndc = float2(uv.x * 2 - 1, 1 - uv.y * 2);
    const float z = Depth.SampleLevel(S, uv, 0);
    const bool sky = z >= 0.99999;
    const float3 V = viewRay(ndc);
    float3 P = sky ? V * eye.w : unproject(ndc, z);
    const float T = sky ? eye.w : length(P);
    float3 N = normalize(cross(ddy(P), ddx(P)));                  // for the flares
    if (dot(N, V) > 0) N = -N;
    if (sky || any(isnan(N))) N = -V;
    const float albedo = 0.32;
    float3 sum = 0;
    const int count = (int)params.x;
    const int steps = (int)params.y;
    float3 air = 0, lit = 0, gain = 0;   // the beams: light of the air, light on the surface, brightening of the picture
    [loop] for (int i = 0; i < count; ++i) {
        const float3 L = lpos[i].xyz;
        const float3 col = lcol[i].rgb * lcol[i].a;
        if (ldir[i].w == 0) {
            // ---- flare
            const float R = lpos[i].w;
            if (!sky) {
                float3 toL = L - P; const float d = length(toL); toL /= max(d, 1e-3);
                float a = saturate(1 - (d / R) * (d / R)); a *= a;
                const float diff = saturate(dot(N, toL)) * 0.85 + 0.15;
                sum += col * a * diff * albedo * 1.6;
            }
            // airlight: integral of 1 / (h^2 + (t - tc)^2) over the visible part of the ray, scaled to the light's size
            const float3 EL = L;
            const float tc = dot(EL, V);
            const float h = max(length(EL - V * tc), 0.5);
            const float hs = h / R;
            const float glow = (atan((T - tc) / h) - atan(-tc / h)) / hs;
            sum += col * glow * 0.0035 * params.z;
            // the burning candle: a hot core where the ray passes the flare (only if the flare is in front of the surface)
            if (tc > 0 && tc < T) sum += float3(1.0, 0.97, 0.9) * lcol[i].a * exp2(-h * h / (0.9 * 0.9 + tc * tc * 1.5e-6)) * 2.5;
        } else {
            // ---- beam: a cone whose tip A lies r0 behind the lamp (the beam starts as wide as the lamp)
            const float3 D = ldir[i].xyz;
            const float cosIn = ldir[i].w, len = lpos[i].w;
            const float tanIn = sqrt(max(1 - cosIn * cosIn, 1e-8)) / cosIn, k = tanIn * CONE_OUT, k2 = k * k;
            const float r0 = LAMP_R / tanIn;
            const float3 A = L - D * r0;
            const float3 EL = L;
            [branch] if (!sky) {
                const float3 AP = P - A, LP = P - L;
                const float along = dot(AP, D), d = length(LP);
                [branch] if (along > r0 && d < len) {
                    const float u2 = max(dot(AP, AP) - along * along, 0) / (along * along * k2);
                    // full to most of the reach, none on the lamp's own ship (its bridge stands in the beam's first metres)
                    const float spot = saturate(profile(u2) * 2.0) * (1 - pow(d / len, 4)) * smoothstep(20, 70, d);
                    if (spot > 0) {
                        const float ndl = saturate(dot(surfaceNormal(uv, V), -LP / d));
                        gain += col * spot * (0.4 + 0.6 * ndl) * LIT_GAIN;
                        lit += col * spot * (0.25 + 0.75 * ndl) * LIT_ADD;
                    }
                }
            }
            // in the air: the part [t0, t1] of the view ray inside the cone and before the surface
            const float3 w0 = -A;
            const float b = dot(V, D), a0 = dot(w0, D), wv = dot(w0, V);
            float t0 = 0, t1 = T;
            if (abs(b) > 1e-5) { const float sa = (r0 - a0) / b, sb = (r0 + len - a0) / b; t0 = max(t0, min(sa, sb)); t1 = min(t1, max(sa, sb)); }
            else if (a0 < r0 || a0 > r0 + len) t1 = -1;
            const float qa = 1 - (1 + k2) * b * b, qb = wv - (1 + k2) * a0 * b, qc = dot(w0, w0) - (1 + k2) * a0 * a0;
            const float disc = qb * qb - qa * qc;
            if (abs(qa) > 1e-7) {
                if (qa > 0) { const float q = sqrt(max(disc, 0)); t0 = max(t0, (-qb - q) / qa); t1 = min(t1, (-qb + q) / qa); if (disc <= 0) t1 = -1; }
                else if (disc > 0) { const float q = sqrt(disc); if (b > 0) t0 = max(t0, (-qb - q) / qa); else t1 = min(t1, (-qb + q) / qa); }   // the ray runs steeper than the border: one end open
            }
            [branch] if (t1 > t0) {
                // steps even in asinh(distance from the ray's nearest point to the tip): dense near the lamp, where the light changes fast
                const float tc = -wv, c = 40;
                const float x0 = (t0 - tc) / c, x1 = (t1 - tc) / c;
                const float s0 = sign(x0) * log(abs(x0) + sqrt(x0 * x0 + 1)), s1 = sign(x1) * log(abs(x1) + sqrt(x1 * x1 + 1));
                const float ds = (s1 - s0) / max(steps, 1);
                float acc = 0;
                [loop] for (int s = 0; s < steps; ++s) {
                    const float q = s0 + (s + 0.5) * ds, x = c * sinh(q), dt = c * cosh(q) * ds;
                    const float3 X = w0 + V * (x + tc);
                    const float al = max(dot(X, D), 1e-3), u2 = max(dot(X, X) - al * al, 0) / (al * al * k2);
                    acc += profile(u2) * pow(abs(r0 / al), AIR_POW) * saturate((r0 + len - al) / (0.35 * len)) * dt;
                }
                // haze throws the light forward: from beside the beam 1, from behind the lamp less, against the lamp more (to 3 x)
                const float phase = min(pow(abs(1.36 / (1.36 + 1.2 * b)), 1.5), 3.0);
                air += col * acc * phase * 0.05 * AIR_K / max(k * r0, 0.1);
            }
            // the lamp itself (glare) when the ray passes near it and it faces the camera a little
            const float tl = dot(EL, V);
            if (tl > 0 && tl < T + 5) {
                const float hl = length(EL - V * tl);
                const float facing = saturate(dot(-V, D) * 0.5 + 0.5);
                sum += col * exp2(-hl * hl / (1.2 * 1.2 + tl * tl * 2e-6)) * (0.04 + 3.6 * facing * facing);
            }
        }
    }
    air *= params.z;
    air = AIR_MAX * (1 - exp(-air / AIR_MAX));                    // the ceiling: a long way through the beam gets no whiter than this
    const float m = max(max(gain.r, gain.g), gain.b) / LIT_GAIN, soft = m > 1e-4 ? LIT_MAX * (1 - exp(-m / LIT_MAX)) / m : 1;   // the lamps add up only to LIT_MAX
    lit *= soft; gain *= soft;
    float3 add = lit + air, mul = 1 + gain;
    if (any(add > 0)) add = max(add + (frac(52.9829189 * frac(dot(pos.xy, float2(0.06711056, 0.00583715)))) - 0.5) / 255.0, 0);   // 8 bit steps of a faint wide slope
    if (params.w > 0.5) { add = pow(abs(add), 2.2); mul = pow(abs(mul), 2.2); }
    return float4(add + sum + Picture.Load(int3(pos.xy, 0)).rgb * mul, 1);
}
