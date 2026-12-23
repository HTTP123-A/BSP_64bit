// hull_decal_ps.hlsl - hull damage decals (hull_decal_packet.h, bsp_r4host_hulldecal.inl). Drawn right after a ship's colour draw, with the SAME
// vertex shader, geometry and constants (depth EQUAL, no depth write), so it covers exactly the hull pixels the game just drew. Output: a colour
// that the blend MULTIPLIES into the target (dest x src): darkening only, so the mark is lit, fogged and shadowed like the hull under it.
// No UVs: the pixel's ship-local position comes from SV_Position through inverse(viewProj x ship frame) (cbDraw.gL), and every decal is a box in
// ship-local metres. The look is made here from a hash noise (no texture, no copied asset): AP = a small clean hole with a soot ring, HE = a broad
// ragged scorch with splatter rays and a small hole, bomb = a bigger scorch, torpedo = a long dark rupture at the waterline; a decal that started
// a fire gets a soot streak above it that grows while the ship burns (cbShip soot height).
cbuffer cbHullDecalDraw : register(b8) {
    float4 gL[4];       // rows: ship-local (homogeneous) = gL x (ndc.x, ndc.y, ndc.z, 1)
    float4 gVp;         // viewport x0, y0, 2 / width, 2 / height (D3D11 pixels of this draw)
    float4 gZ;          // minDepth, 1 / (maxDepth - minDepth), fade 0..1 (distance), debug (1 = tint matched draws, 2 = box outlines)
    float4 gN;          // decals to test, quality 1..3, soot 0|1, 0
};
cbuffer cbHullDecalShip : register(b9) {
    float4 gD[48 * 3];  // per decal: (centre xyz, radius m), (axis xyz, soot height m), (kind, strength, seed 0..1, fire 0|1)
};

float hash13(float3 p) { p = frac(p * 0.1031); p += dot(p, p.zyx + 31.32); return frac((p.x + p.y) * p.z); }
float vnoise(float3 p) {
    float3 i = floor(p), f = frac(p); f = f * f * (3.0 - 2.0 * f);
    float a = hash13(i), b = hash13(i + float3(1, 0, 0)), c = hash13(i + float3(0, 1, 0)), d = hash13(i + float3(1, 1, 0));
    float e = hash13(i + float3(0, 0, 1)), g = hash13(i + float3(1, 0, 1)), h = hash13(i + float3(0, 1, 1)), k = hash13(i + float3(1, 1, 1));
    return lerp(lerp(lerp(a, b, f.x), lerp(c, d, f.x), f.y), lerp(lerp(e, g, f.x), lerp(h, k, f.x), f.y), f.z);
}
float fbm(float3 p, bool fine) { float n = 0.6 * vnoise(p) + 0.3 * vnoise(p * 2.1 + 7.3); if (fine) n += 0.1 * vnoise(p * 4.3 + 1.7); else n += 0.05; return n; }

float3 localAt(float2 px, float depth) {
    float4 h = float4((px.x - gVp.x) * gVp.z - 1.0, 1.0 - (px.y - gVp.y) * gVp.w, (depth - gZ.x) * gZ.y, 1.0);
    float4 l = float4(dot(gL[0], h), dot(gL[1], h), dot(gL[2], h), dot(gL[3], h));
    return l.xyz / l.w;
}

float4 PS_HullDecal(float4 sv : SV_Position) : SV_Target0 {
    const float3 p = localAt(sv.xy, sv.z);
    const float3 eye = localAt(sv.xy, gZ.x);                     // the near plane under this pixel: the way to the viewer
    float3 n = cross(ddx(p), ddy(p));
    const float nl = length(n);
    n = nl > 1e-9 ? n / nl : normalize(eye - p);
    if (dot(n, eye - p) < 0.0) n = -n;                            // the visible side faces the viewer
    const int count = (int)gN.x;
    const bool fine = gN.y > 2.5, sootOn = gN.z > 0.5;
    float3 mul = 1.0;
    float outline = 0.0;
    [loop] for (int i = 0; i < count; ++i) {
        const float4 c0 = gD[3 * i], c1 = gD[3 * i + 1], c2 = gD[3 * i + 2];
        const float3 v = p - c0.xyz;
        const float r0 = c0.w;
        const float soot = sootOn ? c1.w : 0.0;
        // cheap reject: outside the mark's sphere and its soot column
        if (dot(v, v) > r0 * r0 * 4.0 && !(soot > 0.0 && v.y > -r0 && v.y < soot && dot(v.xz, v.xz) < r0 * r0 * 4.0)) continue;
        const float3 ax = c1.xyz;
        const float along = dot(v, ax), face = dot(n, ax);
        const int kind = (int)(c2.x + 0.5);
        const float strength = c2.y, seed = c2.z * 97.0;
        float dark = 0.0, hole = 0.0;
        if (abs(along) < 0.75 * r0 + 0.5 && face > 0.1) {
            const float3 q = v - along * ax;
            // a frame on the plate: u along the ship where it can (z), w the other way
            float3 u = cross(ax, float3(0, 1, 0)); u = dot(u, u) > 1e-4 ? normalize(u) : float3(0, 0, 1);
            const float3 w = cross(ax, u);
            float2 t = float2(dot(q, u), dot(q, w)) / r0;
            if (kind == 3) t *= float2(0.62, 1.25);               // torpedo: long along the hull, low
            const float rr = length(t);
            const float edge = (fbm(float3(t * 3.0, seed), fine) - 0.5) * 0.45;
            const float r = rr + edge;
            if (r < 1.0) {
                const float f = 1.0 - r;
                const float blot = fbm(float3(t * 7.0, seed + 3.1), fine);
                if (kind == 1) {                                  // AP: a clean hole (a third), a soot ring, faint
                    hole = smoothstep(0.36, 0.30, rr + edge * 0.3);
                    dark = strength * (0.55 + 0.45 * blot) * smoothstep(0.0, 0.5, f);
                } else if (kind == 3) {                           // torpedo: a dark ragged rupture, plates burnt around it
                    hole = smoothstep(0.5, 0.38, r);
                    dark = strength * (0.5 + 0.4 * blot) * smoothstep(0.0, 0.5, f);
                } else {                                          // HE / bomb: a broad scorch with a small ragged hole
                    hole = smoothstep(0.17, 0.11, r);
                    dark = strength * (0.65 + 0.45 * blot) * pow(saturate(f * 1.6), 0.5);
                }
            }
            if (kind == 2 || kind == 4) {                         // splatter rays out to 1.5 radii
                const float ang = atan2(t.y, t.x);
                const float ray = pow(abs(sin(ang * 5.0 + seed)) * abs(sin(ang * 3.0 + seed * 1.7)), 6.0);
                dark = max(dark, strength * 0.5 * ray * saturate(1.5 - rr) * step(0.4, rr));
            }
            if (gZ.w > 1.5) outline = max(outline, step(abs(rr - 1.0), 0.04));
        }
        if (soot > 0.0 && c2.w > 0.5) {                           // the streak of a fire above the mark: up, a little wider with height, streaky
            const float up = v.y;
            const float wdt = r0 * (0.8 + 0.25 * up / (soot + 1e-3));
            const float side = length(v.xz);
            const float hface = dot(n.xz, ax.xz);
            if (up > -0.2 * r0 && up < soot && side < wdt && (hface > 0.0 || abs(n.y) < 0.7)) {
                const float streak = fbm(float3(side * 1.5, up * 0.25, seed + 9.0), fine);
                dark = max(dark, 0.85 * sqrt(saturate(1.0 - up / soot)) * saturate(1.3 * (1.0 - side / wdt)) * (0.55 + 0.6 * streak));
            }
        }
        dark = saturate(dark) * gZ.z;
        hole *= gZ.z;
        mul *= lerp(1.0.xxx, float3(0.13, 0.11, 0.10), saturate(dark));   // soot: brown-black
        mul *= lerp(1.0.xxx, float3(0.04, 0.035, 0.03), hole);   // the opening itself
    }
    if (gZ.w > 0.5 && gZ.w < 1.5) mul *= float3(1.0, 0.75, 0.75);  // debug 1: the draws matched to a ship with decals
    if (outline > 0.0) mul = float3(1.0, 0.1, 1.0);                // debug 2: the decal boxes' rims
    return float4(max(mul, 0.02), 1.0);
}
