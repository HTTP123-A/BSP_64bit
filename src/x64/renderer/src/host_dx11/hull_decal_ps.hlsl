// hull_decal_ps.hlsl - hull damage decals (hull_decal_packet.h, bsp_r4host_hulldecal.inl). Drawn right after a ship's colour draw, with the SAME
// vertex shader, geometry and constants (depth EQUAL, no depth write), so it covers exactly the hull pixels the game just drew. Output: a colour
// that the blend MULTIPLIES into the target (dest x src): darkening only, so the mark is lit, fogged and shadowed like the hull under it.
// No UVs: the pixel's ship-local position comes from the vertex shader, as its place from the camera (t8, hull_decal_vs.h), and every decal is a box in
// ship-local metres. The look is made here from a hash noise (no texture, no copied asset): AP = a small clean hole with a soot ring, HE = a broad
// ragged scorch with splatter rays and a small hole, bomb = a bigger scorch, torpedo = a long dark rupture at the waterline; a decal that started
// a fire gets a soot streak above it that grows while the ship burns (cbShip soot height).
cbuffer cbHullDecalDraw : register(b8) {
    float4 gP[3];       // rows: ship-local = gP x (place from the camera, 1); so the last column is the camera itself
    float4 gN;          // decals to test, quality 1..3, soot 0|1, debug (1 = tint matched draws, 2 = box outlines)
    float4 gF;          // fade 0..1 (distance), 0, 0, 0
};
// what the ship's vertex shader hands on, through the wire geometry shader or not: the same registers as its DX9VO
struct Seen { float4 pos : SV_Position; float4 t0 : TEXCOORD0; float4 t1 : TEXCOORD1; float4 t2 : TEXCOORD2; float4 t3 : TEXCOORD3; float4 t4 : TEXCOORD4; float4 t5 : TEXCOORD5; float4 t6 : TEXCOORD6; float4 t7 : TEXCOORD7; float4 t8 : COLOR0; };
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

float3 localAt(float3 t) { return float3(dot(gP[0], float4(t, 1.0)), dot(gP[1], float4(t, 1.0)), dot(gP[2], float4(t, 1.0))); }

// one mark at the ship-local point p with the normal n (unit, toward the viewer): darkens mul
void mark(int i, float3 p, float3 n, bool fine, bool sootOn, inout float3 mul, inout float outline) {
    const float4 c0 = gD[3 * i], c1 = gD[3 * i + 1], c2 = gD[3 * i + 2];
    const float3 v = p - c0.xyz;
    const float r0 = c0.w;
    const float soot = sootOn ? c1.w : 0.0;
    // cheap reject: outside the mark's sphere and its soot column
    [branch] if (dot(v, v) <= r0 * r0 * 4.0 || (soot > 0.0 && v.y > -r0 && v.y < soot && dot(v.xz, v.xz) < r0 * r0 * 4.0)) {
        const float3 ax = c1.xyz;
        const float along = dot(v, ax), face = dot(n, ax);
        const int kind = (int)(c2.x + 0.5);
        const float strength = c2.y, seed = c2.z * 97.0;
        float dark = 0.0, hole = 0.0;
        // How far a point is from the shot's place: along the plate itself (|v|), not across the line of flight. A shell that came in at an angle
        // met the hull obliquely; the old flat box (|along| < 0.75 r + 0.5) then cut its scorch off in straight lines (24.12, ammo flight). The
        // torpedo's centre stands off the hull (half the beam), so its mark goes by the side view alone, through the whole half of the ship.
        const bool side3 = kind == 3;
        const float facing = smoothstep(0.05, 0.2, face);         // no hard end where the plate turns away
        if (abs(along) < (side3 ? 2.0 : 1.5) * r0 && face > 0.05) {
            float3 q = v - along * ax;
            if (!side3) q *= length(v) / max(length(q), 1e-4);
            // a frame on the plate: u along the ship where it can (z), w the other way
            float3 u = cross(ax, float3(0, 1, 0)); u = dot(u, u) > 1e-4 ? normalize(u) : float3(0, 0, 1);
            const float3 w = cross(ax, u);
            float2 t = float2(dot(q, u), dot(q, w)) / r0;
            if (kind == 3) t.x *= 0.62;                           // torpedo: longer along the hull (19 x 12 m with its burnt plates)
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
                    // torn plates: a finely ragged edge, and inside the ship's frames (every 1.3 m) catch a little light
                    hole = smoothstep(0.52, 0.42, r + (fbm(float3(t * 11.0, seed + 5.7), fine) - 0.5) * 0.4);
                    const float frame = smoothstep(0.36, 0.46, abs(frac(t.x * r0 / (0.62 * 1.3) + 0.35 * t.y) - 0.5)) * smoothstep(0.05, 0.3, r);
                    hole *= 1.0 - 0.45 * frame * (0.4 + blot);
                    dark = strength * (0.8 + 0.5 * blot) * pow(saturate(f * 1.7), 0.6);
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
            dark *= facing; hole *= facing;
            if (gN.w > 1.5) outline = max(outline, step(abs(rr - 1.0), 0.04));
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
        dark = saturate(dark) * gF.x;
        hole *= gF.x;
        mul *= lerp(1.0.xxx, float3(0.13, 0.11, 0.10), saturate(dark));   // soot: brown-black
        mul *= lerp(1.0.xxx, float3(0.04, 0.035, 0.03), hole);   // the opening itself
    }
}

float3 normalAt(float3 p) {
    const float3 eye = float3(gP[0].w, gP[1].w, gP[2].w);
    float3 n = cross(ddx(p), ddy(p));
    const float nl = length(n);
    n = nl > 1e-9 ? n / nl : normalize(eye - p);
    return dot(n, eye - p) < 0.0 ? -n : n;                        // the visible side faces the viewer
}
float4 result(float3 mul, float outline, float3 tint) {
    if (gN.w > 0.5 && gN.w < 1.5) mul *= tint;                     // debug 1: the draws matched to a ship with decals
    if (outline > 0.0) mul = float3(1.0, 0.1, 1.0);                // debug 2: the decal boxes' rims
    return float4(max(mul, 0.02), 1.0);
}

float4 PS_HullDecal(Seen i0) : SV_Target0 {
    const float3 p = localAt(i0.t8.xyz), n = normalAt(p);
    const int count = (int)gN.x;
    const bool fine = gN.y > 2.5, sootOn = gN.z > 0.5;
    float3 mul = 1.0;
    float outline = 0.0;
    [loop] for (int i = 0; i < count; ++i) mark(i, p, n, fine, sootOn, mul, outline);
    return result(mul, outline, float3(1.0, 0.75, 0.75));
}

// A draw with parts that have moved against the ship since a mark came (hull_decal_parts.h): the bone of the pixel (t8.w) says which groups to look in,
// a group takes the pixel back to where its part stood when the group's marks came, and only those marks are tested there. Group 0 = the ship itself.
cbuffer cbHullDecalParts : register(b10) {
    uint4 gPart[8];                                               // per bone: first group | groups << 16
    struct { float4 m[3]; uint4 marks; } gGroup[64];              // p_then = m x (p, 1); bits of the marks to test
};
float4 PS_HullDecalParts(Seen i0) : SV_Target0 {
    const float3 p = localAt(i0.t8.xyz), n = normalAt(p);
    const bool fine = gN.y > 2.5, sootOn = gN.z > 0.5;
    const uint bone = (uint)(i0.t8.w + 0.5);
    const uint range = gPart[(bone >> 2) & 7][bone & 3], first = range & 0xFFFF, last = first + (range >> 16);
    float3 mul = 1.0;
    float outline = 0.0;
    [loop] for (uint g = first; g < last; ++g) {
        const float4 m0 = gGroup[g].m[0], m1 = gGroup[g].m[1], m2 = gGroup[g].m[2];
        const float3 q = float3(dot(m0, float4(p, 1.0)), dot(m1, float4(p, 1.0)), dot(m2, float4(p, 1.0)));
        const float3 k = normalize(float3(dot(m0.xyz, n), dot(m1.xyz, n), dot(m2.xyz, n)));
        [loop] for (uint word = 0; word < 2; ++word) {
            uint left = gGroup[g].marks[word];
            [loop] while (left) { const uint i = firstbitlow(left); left &= left - 1; mark((int)(i + 32 * word), q, k, fine, sootOn, mul, outline); }
        }
    }
    return result(mul, outline, first == 0 ? float3(1.0, 0.75, 0.75) : float3(0.75, 1.0, 0.75));   // debug 1: green = a part that has moved
}
