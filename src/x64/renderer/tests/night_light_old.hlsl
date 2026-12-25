// night_light.hlsl - the night lights pass (bsp_r4host_night.inl): star shell flares and searchlight beams added to the picture after the game's
// hdrfinalpass (before the post AA), one full-screen triangle, additive. Compiled by renderer/build.py with fxc (ps_5_0, PS_NightLight) into
// night_light_ps.h, which is kept in the source tree too: the Linux build (DXVK-native, no HLSL compiler) uses the same bytes.
// Inputs: t0 = the depth of the game's collect pass (D24, R24_UNORM_X8 view; may be smaller than the target: sampled by uv),
// b0 = rows of the inverse view-projection of the collect pass (clip = M x world, rows as the VS registers hold them), the lights.
// Per pixel: the place behind it (depth), its normal (screen derivatives of the place), then per light
//   flare: diffuse light on the surface (smooth falloff to its radius) + the glow of the air around it (closed-form in-scattering of a point
//          light along the view ray, Sun et al. 2005 "airlight") + the burning flare itself (a small hot core where the ray passes it);
//   beam:  a spot on the surface inside the cone (soft edge) + the beam in the air: a few jittered steps along the view ray inside the cone,
//          density falling along the beam, the lamp's own glare where the ray passes the lamp.
cbuffer cbNight : register(b0) {
    float4 invRow[4];            // inverse view-projection, rows
    float4 eye;                  // xyz camera (unprojected near-plane centre), w = far distance for sky pixels (m)
    float4 params;               // x light count, y beam steps, z glow strength (1 = 100 %), w frame (noise)
    float4 lpos[8];              // xyz place, w radius (flare) / length (beam)
    float4 lcol[8];              // rgb colour, a intensity 0..1
    float4 ldir[8];              // xyz beam direction, w cos(half angle); w == 0: a flare
};
Texture2D<float> Depth : register(t0);
SamplerState S : register(s0);

float3 unproject(float2 ndc, float z) {
    float4 c = float4(ndc, z, 1);
    float4 w = float4(dot(invRow[0], c), dot(invRow[1], c), dot(invRow[2], c), dot(invRow[3], c));
    return w.xyz / w.w;
}
float hash(float2 p) { return frac(sin(dot(p, float2(12.9898, 78.233)) + params.w * 0.618) * 43758.5453); }

float4 PS_NightLight(float4 pos : SV_Position, float2 uv : TEXCOORD0) : SV_Target {
    const float2 ndc = float2(uv.x * 2 - 1, 1 - uv.y * 2);
    const float z = Depth.SampleLevel(S, uv, 0);
    const bool sky = z >= 0.99999;
    const float3 farP = unproject(ndc, 1.0);
    float3 V = farP - eye.xyz; V = normalize(V);
    float3 P = sky ? eye.xyz + V * eye.w : unproject(ndc, z);
    const float T = sky ? eye.w : length(P - eye.xyz);
    float3 N = normalize(cross(ddy(P), ddx(P)));
    if (dot(N, V) > 0) N = -N;
    if (sky || any(isnan(N))) N = -V;
    const float albedo = 0.32;
    float3 sum = 0;
    const int count = (int)params.x;
    const int steps = (int)params.y;
    const float jitter = hash(pos.xy);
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
            const float3 EL = L - eye.xyz;
            const float tc = dot(EL, V);
            const float h = max(length(EL - V * tc), 0.5);
            const float hs = h / R;
            const float glow = (atan((T - tc) / h) - atan(-tc / h)) / hs;
            sum += col * glow * 0.0035 * params.z;
            // the burning candle: a hot core where the ray passes the flare (only if the flare is in front of the surface)
            if (tc > 0 && tc < T) sum += float3(1.0, 0.97, 0.9) * lcol[i].a * exp2(-h * h / (0.9 * 0.9 + tc * tc * 1.5e-6)) * 2.5;
        } else {
            // ---- beam
            const float3 D = ldir[i].xyz;
            const float cosIn = ldir[i].w;
            const float cosOut = cos(acos(cosIn) * 1.8);
            const float len = lpos[i].w;
            if (!sky) {
                const float3 LP = P - L; const float d = length(LP);
                const float c = dot(LP / max(d, 1e-3), D);
                const float spot = smoothstep(cosOut, cosIn, c) * saturate(1 - d / len);
                const float diff = saturate(dot(N, -LP / max(d, 1e-3))) * 0.8 + 0.2;
                sum += col * spot * diff * albedo * 3.0;
            }
            // in the air: march the part of the view ray nearest the beam axis
            const float3 EL = L - eye.xyz;
            const float3 w0 = eye.xyz - L;
            const float b = dot(V, D), dd = dot(V, w0), e = dot(D, w0);
            const float den = max(1 - b * b, 1e-4);
            const float tRay = clamp((b * e - dd) / den, 0, T);                  // the ray point nearest the axis
            const float span = min(len * 0.6, 900.0);
            const float t0 = max(tRay - span, 0), t1 = min(tRay + span, T);
            float acc = 0;
            const float stepLen = (t1 - t0) / max(steps, 1);
            [loop] for (int s = 0; s < steps; ++s) {
                const float t = t0 + (s + jitter) * stepLen;
                const float3 X = eye.xyz + V * t - L;
                const float along = dot(X, D);
                if (along <= 0 || along > len) continue;
                const float c = along / max(length(X), 1e-3);
                acc += smoothstep(cosOut, cosIn, c) * (1 - along / len) / (1 + along * 0.004);
            }
            sum += col * acc * stepLen * 0.0016 * params.z;
            // the lamp itself (glare) when the ray passes near it and it faces the camera a little
            const float tl = dot(EL, V);
            if (tl > 0 && tl < T + 5) {
                const float hl = length(EL - V * tl);
                const float facing = saturate(dot(-V, D) * 0.5 + 0.5);
                sum += col * exp2(-hl * hl / (1.2 * 1.2 + tl * tl * 2e-6)) * (0.6 + 3.0 * facing * facing);
            }
        }
    }
    return float4(sum, 0);
}
