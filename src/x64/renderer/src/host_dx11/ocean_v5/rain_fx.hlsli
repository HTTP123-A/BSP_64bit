// rain_fx.hlsli - rain and lightning on the sea (V4 of BSP_Source docs/proposals/visual_realism_1222.md), included by ocean_v5_game.hlsl.
// cbRainFx (b5) is filled by the host (bsp_r4host_rainfx.inl) from the weather packet (weather_fx_packet.h) and bound with the sea draw only
// while it rains or a flash is on; an unbound b5 reads 0 (D3D11), and 0 means: no rings, no rain roughness, no flash: the sea of before.
//   Rain rings: each drop leaves a ring that spreads and fades in ~1 s. Procedural, no texture: up to 3 layers of cells (0.37 / 0.55 / 0.81 m),
//   a cell holds at most one ring at a time (centre within +-0.2 of the cell, radius <= 0.3 cell: never cut by the cell edge), which cells are
//   active and their phase come from the hash lattice (t11: 2 loads per layer, no ALU hash: tools/checks/ocean_ps_check.py). Faded out where a
//   ring would be narrower than ~1.5 pixels (pixel footprint) and past rfRain.z metres; the rain roughness carries the look farther out.
//   Flash: the flash lights the sea as a bright patch of sky would: reflected (x F of the sea) with a lobe toward the strike, plus a little
//   light into the water. Clouds and sky: host side (constant lift of the sky/cloud draws, exposure kick in the final pass).
cbuffer cbRainFx : register(b5) {
    float4 rfRain;   // x = rain 0..1 (0 = dry: everything below is skipped), y = ring layers 0..3 (quality), z = ring fade distance (m), w = time (s)
    float4 rfFlash;  // xyz = unit direction camera -> flash (world, y up), w = flash level 0..1 (0 = none)
    float4 rfSea;    // x = roughness added at full rain, y = slope gain at full rain (rougher sea), z = flash gain on the sea, w = 0
};

// one layer of rings: slope (d h / d x, d h / d z) of the water surface at xz (m)
float2 rfRingLayer(float2 xz, float t, float cell, float2 seed, float density, float px) {
    float2 q = xz / cell + seed;
    float2 id = floor(q), f = q - id - 0.5;
    float h1 = latticeHash(id), h2 = latticeHash(id + float2(257.0, 113.0));
    float life = frac(t * 0.85 + h2);                         // ~1.2 s per ring
    float active = step(frac(h1 * 7.31 + floor(t * 0.85 + h2) * 0.618), density);   // a new draw for every ring: no cell rings forever
    float2 c = (float2(h1, h2) - 0.5) * 0.4;
    float2 d = f - c;
    float r = length(d);
    const float K = 14.0;                                     // cross-section: ~1/14 of a cell wide
    float x = (r - life * 0.3) * K;
    float amp = (1.0 - life) * (1.0 - life) * 0.035;          // height in cells (0.02 m for 0.55 m cells), dying as it spreads
    float g = exp(-x * x);
    float dhdx = amp * g * (-2.0 * x * cos(1.7 * x) - 1.7 * sin(1.7 * x));
    float dhdr = dhdx * K;                                    // per cell
    float aa = saturate(1.6 - px / (cell / K) * 0.6);         // a ring narrower than ~1.5 px would only shimmer
    return active * aa * dhdr * d / max(r, 1e-3);             // dh/dr per cell = dh/dr per metre (both lengths in cells)
}
// slope of all ring layers (0 when dry or too far: the caller branches on rfRain.x first)
float2 rfRings(float2 xz, float dist) {
    float px = max(length(fwidth(xz)), 1e-4);                 // metres per pixel here
    float fade = saturate(1.0 - dist / max(rfRain.z, 1.0));
    float density = saturate(rfRain.x * 1.1) * 0.85;
    float2 s = 0.0;
    [branch] if (fade > 0.0) {
        float t = rfRain.w;
        s = rfRingLayer(xz, t, 0.55, float2(0.0, 0.0), density, px);
        [branch] if (rfRain.y > 1.5) s += mul(rfRingLayer(mul(float2x2(0.8, -0.6, 0.6, 0.8), xz), t + 0.37, 0.37, float2(17.3, 5.1), density, px), float2x2(0.8, -0.6, 0.6, 0.8));   // slope back to world axes (R^T)
        [branch] if (rfRain.y > 2.5) s += mul(rfRingLayer(mul(float2x2(0.28, 0.96, -0.96, 0.28), xz), t + 0.71, 0.81, float2(3.7, 29.9), density, px), float2x2(0.28, 0.96, -0.96, 0.28));
    }
    return s * fade;
}
