// rain_fx.hlsli - rain and lightning on the sea (V4 of BSP_Source docs/proposals/visual_realism_1222.md), included by ocean_v5_game.hlsl.
// cbRainFx (b5) is filled by the host (bsp_r4host_rainfx.inl) from the weather packet (weather_fx_packet.h) and bound with the sea draw only
// while it rains or a flash is on; an unbound b5 reads 0 (D3D11), and 0 means: no rings, no rain roughness, no flash: the sea of before.
//   Rain rings: each drop leaves a ring that spreads and fades in ~1.4 s. Procedural, no texture: a cell holds at most one ring at a time (the
//   centre and the largest radius keep it inside: never cut by the edge), which cells are active and their phase come from the hash lattice (t11:
//   2 loads per layer, no ALU hash: tools/checks/ocean_ps_check.py). Layers: 1.0 m cells (the heavy drops: rings to 0.8 m across, what a ship's
//   camera 40 .. 90 m away can still show), 0.45 m (up to ~25 m) and, at quality 3, 0.7 m. A layer fades out where its ring is narrower than
//   ~1.5 pixels ALONG the view (the long side of the pixel's footprint on the water), so there is no sparkle; past that the rain roughness carries on.
//   24/12: were 0.37 / 0.55 / 0.81 m with a radius of 0.3 cell and a crest 1/14 cell wide: 2 - 3 cm, gone at 20 m, nearer than any ship's camera gets.
//   Flash: the flash lights the sea as a bright patch of sky would: reflected (x F of the sea) with a lobe toward the strike, plus a little
//   light into the water. Clouds and sky: host side (constant lift of the sky/cloud draws, exposure kick in the final pass).
cbuffer cbRainFx : register(b5) {
    float4 rfRain;   // x = rain 0..1 (0 = dry: everything below is skipped), y = ring layers 0..3 (quality), z = ring fade distance (m), w = time (s)
    float4 rfFlash;  // xyz = unit direction camera -> flash (world, y up), w = flash level 0..1 (0 = none)
    float4 rfSea;    // x = roughness added at full rain, y = slope gain at full rain (rougher sea), z = flash gain on the sea, w = 0
};

// Light of the rings: a crest and the little crown of a splash show bright sky from every side. The slope alone does not: under an even grey sky a tilted
// normal hardly changes what is reflected (24.12: rings with 48 degrees of slope could not be seen in a storm). rfRings leaves it here, rfRingLight() uses it.
static float rfGlint = 0.0;
float3 rfRingLight(float3 skyLight) { return skyLight * (0.27 * rfGlint); }
// one layer of rings: slope (d h / d x, d h / d z) of the water surface at xz (m)
float2 rfRingLayer(float2 xz, float t, float cell, float2 seed, float density, float px) {
    const float K = 9.0;                                      // cross-section of the crest: 1/9 of a cell (11 cm for 1 m cells)
    float aa = saturate(1.6 - px * K / cell * 0.6);           // a crest narrower than ~1.5 px would only shimmer
    [branch] if (aa <= 0.0) return 0.0;
    float2 q = xz / cell + seed;
    float2 id = floor(q), f = q - id - 0.5;
    float h1 = latticeHash(id), h2 = latticeHash(id + float2(257.0, 113.0));
    float clock = t * 0.7 + h2, life = frac(clock);           // ~1.4 s per ring
    float draw = frac(h1 * 7.31 + floor(clock) * 0.618);      // a new draw for every ring: no cell rings forever
    float big = frac(draw * 37.0 + h2);                       // drops differ: many weak rings, few strong ones (an even field looks printed)
    float active = step(draw, density) * (0.22 + 0.78 * big * big);
    float2 c = (float2(h1, h2) - 0.5) * 0.2;                  // +-0.1 cell
    float2 d = f - c;
    float r = length(d);
    float x = (r - sqrt(life) * (0.24 + 0.12 * big)) * K;                    // the front: fast at first; 0.1 + 0.36 cell, dead before its foot reaches the edge
    float amp = (1.0 - life) * sqrt(1.0 - life) * 0.08;       // height in cells, dying as it spreads
    float g = exp(-x * x);
    float dhdx = amp * g * (-2.0 * x * cos(1.7 * x) - 1.7 * sin(1.7 * x));
    float s = r * 14.0;                                       // the splash: a drop of water thrown up in the middle in the first fifth of the time
    dhdx -= 0.16 * saturate(1.0 - life * 5.0) * s * exp(-s * s) * 2.0;
    rfGlint += active * aa * (1.5 * g * g * (1.0 - life) * smoothstep(0.03, 0.12, life) + 0.9 * saturate(1.0 - life * 6.0) * exp(-s * s));
    return active * aa * dhdx * K * d / max(r, 1e-3);         // dh/dr per cell = dh/dr per metre (both lengths in cells)
}
// slope of all ring layers (0 when dry or too far: the caller branches on rfRain.x first)
float2 rfRings(float2 xz, float dist) {
    float2 across = ddx(xz), along = ddy(xz);
    float px = max(sqrt(max(dot(across, across), dot(along, along))), 1e-4);   // metres on the water under the long side of this pixel
    float fade = saturate((rfRain.z - dist) / max(0.4 * rfRain.z, 1.0));        // whole up to 0.6 of the distance, then out
    float density = saturate(rfRain.x * 1.1) * 0.78;
    float2 s = 0.0;
    [branch] if (fade > 0.0) {
        float t = rfRain.w;
        s = rfRingLayer(xz, t, 1.0, float2(0.0, 0.0), density, px);
        [branch] if (rfRain.y > 1.5) s += mul(rfRingLayer(mul(float2x2(0.8, -0.6, 0.6, 0.8), xz), t + 0.37, 0.45, float2(17.3, 5.1), density, px), float2x2(0.8, -0.6, 0.6, 0.8));   // slope back to world axes (R^T)
        [branch] if (rfRain.y > 2.5) s += mul(rfRingLayer(mul(float2x2(0.28, 0.96, -0.96, 0.28), xz), t + 0.71, 0.7, float2(3.7, 29.9), density, px), float2x2(0.28, 0.96, -0.96, 0.28));
    }
    s *= fade; rfGlint = min(rfGlint, 1.6) * fade;
    return s / max(1.0, length(s) / 1.1);                     // where rings meet: never steeper than ~48 degrees
}
