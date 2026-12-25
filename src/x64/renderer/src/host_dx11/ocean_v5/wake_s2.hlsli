// wake_s2.hlsli - ship wake S2/S3 (16/12): one analytic height field per ship + a foam history texture.
// The formulas are the ones of the offline study MOD\agents\claude1\wake_viz_1612\README.md (wakeviz.py, same names):
//   height = near field (bow hump, bow ridge, hull trough, stern hump) + Kelvin(bow) - 0.6 Kelvin(stern), closed-form stationary phase
//   (19.47 deg cusp, transverse + divergent waves), in trail coordinates along the PATH the ship really sailed (wkP / wkQ, v9).
// Used by: the ocean VS (text injected by the host into the translated ocean_vertexsampler VS: Position.y += wkHeight), PS_OceanV5 with
// V5_WAKE=1 (exact normals + foam from the history texture) and CS_WakeFoam (wake_foam_cs.hlsl: seeds, decay, spreading of the foam).
// Everything reads cbWake at b3, filled by the host (bsp_r4host_wake.inl, wakeh::fill): no ship = wkHead.x = 0 = nothing happens.
// v11 (owner on v10: narrower, choppier, flowing): physics and published methods, no code copied from anyone (formulas and ideas only):
//   - arm angle: Rabaud & Moisy 2013 (PRL 110, 214503) / Moisy & Rabaud 2014 (Mach-like sin a = c_g(2 pi / L) / U); outer edge stays at
//     Kelvin per Darmon, Benzaquen & Raphael 2014 (JFM 738, R3): host armAngle();
//   - decay r^-1/2 (transverse) / r^-1/3 (cusp, Airy) from stationary phase (Lighthill, Waves in Fluids, ch. 3); visibility vs the sea: wkVis;
//   - breaking crests from steepness k A (spilling from ~0.1): wkArmT;
//   - flowing wash: two-phase flow-map advection of Vlachos 2010 ("Water Flow in Portal 2", SIGGRAPH course): wkBubbles, wkChurnFlow;
//     the flow itself = propeller jet + turbulent spreading of the foam history (wkFlow). Crest (wave-harmonic, Unity) and Tessendorf's
//     iWave were read as alternatives (dynamic wave sim); not used: they need a simulation grid per ship, our wake is analytic + 1 foam map.
#ifndef WAKE_S2_HLSLI
#define WAKE_S2_HLSLI
#define WAKE_MAX 16
#define WAKE_PTS 32      // v9: path anchors per ship (bow, midship now, then the midship path history, newest first)
#define WAKE_TRAIL_N 128 // v9b: trail-coordinate map per ship (CS_WakeTrail), texels per side
cbuffer cbWake : register(b3) {
    float4 wkHead;           // x = ships, y = share of the game's own trail (ocean_v5_wake_oldtrail / 100), z = normal gain, w = camera fade start (m)
    float4 wkBox;            // world box round every footprint: min x, min z, max x, max z
    float4 wkLight;          // x = unused (v12), y = foam strength, z = vertex height on (0/1), w = Hs (m)
    float4 wkMap;            // foam history: xy = world x, z of texel (0, 0)'s corner, z = texel size (m), w = 1 / (texels * texel size)
    float4 wkMap2;           // CS: xy = shift of the origin since the last run (texels), z = dt (real s), w = real time (s, mod 1024: CS dither, PS foam drift)
    float4 wkDecay;          // CS: xyz = exp(-dt / tau) of thick, thin, slick; w = texels per side
    float4 wkDiff;           // CS: xyz = D dt / texel^2 of thick, thin, slick; w = PS: 1 = smooth read of the history (J1, ocean_v5_wake_smooth)
    float4 wkA[WAKE_MAX];    // xy = bow (world x, z), zw = forward F (unit, the way the ship moves); the turn side is n = (F.y, -F.x)
    float4 wkB[WAKE_MAX];    // x = L, y = B, z = V (m/s), w = k0 = g / V^2
    float4 wkC[WAKE_MAX];    // x = C_K = 0.4 h_bow, y = sigma_h = 0.25 B, z = h_bow, w = h_mid
    float4 wkD[WAKE_MAX];    // x = w_r, y = signed turn radius Rs (> 0: turning toward n, 0 = straight; only its sign is used: CS turn skid side), z = turn 0..1, w = a_churn
    float4 wkE[WAKE_MAX];    // xy = centre of the bounding circle (world), z = radius^2, w = s_bow
    float4 wkF[WAKE_MAX];    // x = s_wash, y = plane, z = phi = hull fullness 0 (fine destroyer) .. 1 (battleship) (19/12, was 1/L, unused), w = reach of the Kelvin field (m)
    float4 wkH[WAKE_MAX];    // v8 (20/12): x = tan of the arm half-angle (Kelvin 19.47 deg, narrower above Fr 0.59), y = Fr, z = Froude gate 0..1 of the wash, w = path anchors (v9)
    float4 wkP[WAKE_MAX * WAKE_PTS];   // v9 path anchor k of ship i at [i * WAKE_PTS + k]: xy = world x, z; zw = unit tangent (the way the ship went there)
    float4 wkQ[WAKE_MAX * WAKE_PTS];   // v9: x = metres behind the bow along the path, y = age of that water (s since the midship passed), zw = unused
    float4 wkM[WAKE_MAX];    // v9b: trail map of ship i: xy = world x, z of texel (0, 0), z = texel size (m), w = 1 / texel size
};
// v9b: x, y, age of every ship's trail on a WAKE_TRAIL_N^2 grid over its footprint (slice i), written once per cbuffer upload by CS_WakeTrail
Texture2DArray<float4> tWakeTrail : register(t15);
static const float WK_PI = 3.14159265;
// v6 (19/12, owner: destroyer = narrow long hull wave, battleship = wide) - SHIP_WAKE_K, one formula from the class data, phi from the host:
//   bow ridge spread tan = 0.22 + 0.14 phi; its length L_w = L (0.26 - 0.08 phi); arm / roll strength ka = clamp(sqrt(h_bow / 0.6), 0.5, 1.5)
float wkRidgeS(int i) { return 0.22 + 0.14 * wkF[i].z; }
float wkRidgeL(int i) { return wkB[i].x * (0.26 - 0.08 * wkF[i].z); }
float wkKa(int i) { return clamp(sqrt(max(wkC[i].z, 0.0) / 0.6), 0.5, 1.5); }

// ---- trail coordinates (v9, 21/12, owner on B10.47: "when turning, the waves turn by themselves instead of the ship leaving a wake; after
// the turn they jump"). Was: a circle through the CURRENT bow with radius V / current yaw rate, so the whole V swung with the heading and
// snapped straight when the rudder came back. Now: the path the ship really sailed, kept by the host (wkP / wkQ: bow, midship, then the
// midship anchors laid every ds metres and never moved). Each segment k..k+1 is swept by the normal of its tangent, interpolated
// (T0 + s (T1 - T0)): p belongs to the s where dot(p - C(s), T(s)) = 0 (a quadratic), so the normal lines of neighbours coincide and the
// coordinates are continuous; inside a tight turn (several valid segments) the nearest path wins.
// x = metres behind the bow along the path, y = metres toward n = (T.y, -T.x) of that path point, gx, gy = world gradients,
// age = seconds since the midship passed there, tg = path tangent there. x < 0: p is not beside the path (ahead of the bow / past its end).
// v9b (Lenovo B10.49: 31 path pieces per pixel and ship cost 13 % fps): this exact walk runs only in CS_WakeTrail, on the 128^2 trail map.
void wkTrailPath(int i, float2 p, out float x, out float y, out float2 gx, out float2 gy, out float age, out float2 tg) {
    x = -1.0; y = 0.0; gx = 0.0; gy = 0.0; age = 0.0; tg = wkA[i].zw;
    int n = (int)wkH[i].w, b = i * WAKE_PTS; float best = 1e30;
    [loop] for (int k = 0; k + 1 < n; k++) {
        float4 A = wkP[b + k], C = wkP[b + k + 1];
        float2 d0 = p - A.xy, D = C.xy - A.xy;
        float c = dot(d0, A.zw);
        if (c > 0.0 || dot(p - C.xy, C.zw) < 0.0 || dot(D, D) < 0.25) continue;   // not between the two normal lines (or a 0.5 m stub)
        float2 dT = C.zw - A.zw;
        float qa = -dot(D, dT), qb = dot(d0, dT) - dot(D, A.zw);                     // f(s) = c + qb s + qa s^2, f(0) <= 0 <= f(1)
        float s = saturate(-2.0 * c / max(qb + sqrt(max(qb * qb - 4.0 * qa * c, 0.0)), 1e-4));
        float2 Tu = A.zw + s * dT, r = d0 - s * D, Th = Tu * rsqrt(max(dot(Tu, Tu), 1e-8)), N = float2(Th.y, -Th.x);
        float yy = dot(r, N);
        [branch] if (abs(yy) < best) {
            best = abs(yy);
            float4 Qa = wkQ[b + k], Qc = wkQ[b + k + 1];
            float fs = max(dot(-D, Tu) + dot(r, dT), 0.2 * length(D));               // df/ds > 0 (bounded inside a tight turn)
            x = lerp(Qa.x, Qc.x, s); y = yy; age = lerp(Qa.y, Qc.y, s); tg = Th;
            gx = -(Qc.x - Qa.x) / fs * Tu; gy = N;
        }
    }
}
// v9b: the trail coordinates every shader uses: bilinear in the trail map of ship i (4 loads), gradients = the derivative of that bilinear
// patch. The coordinates are smooth, nearly linear fields (exactly linear on a straight course: the same values as the path walk); in a
// turn the error is ~ texel^2 / (8 R) (12 m texels, R 300 m: 0.06 m). Outside the map: x = -1 (no wake).
void wkTrailA(int i, float2 p, out float x, out float y, out float2 gx, out float2 gy, out float age, out float2 tg) {
    float2 f = (p - wkM[i].xy) * wkM[i].w;
    x = -1.0; y = 0.0; gx = 0.0; gy = 0.0; age = 0.0; tg = wkA[i].zw;
    if (any(f < 0.0) || any(f > WAKE_TRAIL_N - 1.0)) return;
    float2 c = min(floor(f), WAKE_TRAIL_N - 2.0), w = f - c; int2 k = int2(c);
    float4 a = tWakeTrail.Load(int4(k, i, 0)), b = tWakeTrail.Load(int4(k + int2(1, 0), i, 0));
    float4 d = tWakeTrail.Load(int4(k + int2(0, 1), i, 0)), e = tWakeTrail.Load(int4(k + int2(1, 1), i, 0));
    float3 ab = lerp(a.xyz, b.xyz, w.x), de = lerp(d.xyz, e.xyz, w.x), v = lerp(ab, de, w.y);
    float3 dX = lerp(b.xyz - a.xyz, e.xyz - d.xyz, w.y) * wkM[i].w, dZ = (de - ab) * wkM[i].w;
    x = v.x; y = v.y; age = v.z; gx = float2(dX.x, dZ.x); gy = float2(dX.y, dZ.y);
    float2 N = gy * rsqrt(max(dot(gy, gy), 1e-8)); tg = float2(-N.y, N.x);
}
void wkTrail(int i, float2 p, out float x, out float y, out float2 gx, out float2 gy) { float a; float2 t; wkTrailA(i, p, x, y, gx, gy, a, t); }

// ---- Kelvin field of one point source (x behind it, y across): (h, dh/dx, dh/dy), aa = anti-alias length (m)
float3 wkKelvin(float x, float y, float k0, float C, float sigh, float aa, float rnear) {
    if (x <= 0.0) return 0.0;
    float ay = abs(y), r = sqrt(x * x + ay * ay), T = max(ay / x, 1e-4);
    float disc = 1.0 - 8.0 * T * T, sq = sqrt(max(disc, 0.0));
    float kr = k0 * r, kr23 = exp2(log2(max(kr, 1e-6)) * (2.0 / 3.0));
    float fade = exp(-3.0 * kr23 * max(-disc, 0.0)) * (1.0 - exp(-(r * r) / (rnear * rnear)));
    float3 o = 0.0;
    [unroll] for (int b = 0; b < 2; b++) {
        float t = b == 0 ? 2.0 * T / (1.0 + sq) : (1.0 + sq) / (4.0 * T);
        float sgn = b == 0 ? 1.0 : -1.0;
        float t2 = t * t, sec = sqrt(1.0 + t2);
        float psi = k0 * sec * (x - ay * t);
        float den = max(k0 * x * sec * sec * sec * abs(1.0 - 2.0 * t2) / (1.0 + 2.0 * t2), 0.5 * kr23);
        float kk = k0 * sec * sec;
        float A = exp(-(kk * sigh) * (kk * sigh) - (kk * aa) * (kk * aa)) * rsqrt(den);
        float s, c; sincos(psi + sgn * (WK_PI * 0.25), s, c);
        o += A * float3(c, -s * k0 * sec, s * k0 * sec * t * (y >= 0.0 ? 1.0 : -1.0));
    }
    return o * (C * fade);
}

// v11: is a wave of amplitude a (m) visible on this sea? Full above the rms height of the sea (Hs / 4) + 0.06 m, gone below half of that
float wkVis(float a) { float t = 0.03 + 0.125 * wkLight.w; return smoothstep(t, 2.0 * t, a); }

// half beam of the hull at u metres behind the bow
float wkHalfBeam(float u, float L, float B) {
    float uc = clamp(u, 0.0, L);
    return 0.5 * B * exp2(log2(max(saturate(uc / (0.3 * L)), 1e-6)) * 0.6) * (1.0 - 0.25 * smoothstep(0.75 * L, L, uc));
}

// ---- bow wave (25/12): one crest for the height (wkShipT) and the foam (wkNearParts), in hull coordinates (u behind the bow record, v across).
// Before: two straight ridges |v| = 0.15 B + s u ran on ahead of the stem and met at v = 0 with a kink, on a round
// mound 0.7 B wide ahead of the ship, all of it under a foam amount cut at 1: a flat white wedge (the hard crease in it
// = the edge of the ship's own shadow on that sheet: gone with shadows off). Now the crest starts at the stem (smooth |v|: no kink),
// curls round it and leaves to both sides; steep outside (it breaks there), soft toward the hull; it grows wider aft and sinks along lR.
//   q = metres across the crest / its width (> 0 outside), dq = (dq/du, dq/dv), am = height along the crest 0..1, dam = its derivative
#define WK_STEM 0.03   // the raked stem meets the water this far (of L) behind the bow record (Fubuki 4 m, Yamato 7 m)
void wkBowCrest(int i, float u, float v, out float q, out float2 dq, out float am, out float dam) {
    float L = wkB[i].x, B = wkB[i].y, sR = wkRidgeS(i), lR = 1.2 * wkRidgeL(i);
    float us = u - WK_STEM * L, e = 0.01 * L, rt = sqrt(us * us + e * e), s = 0.5 * (us + rt), ds = s / rt;         // smooth max(us, 0)
    float r = 0.06 * B + 0.3, ra = sqrt(v * v + r * r), k = 0.03 * L + 0.1 * B, ek = exp(-s / k), ew = exp(-s / (0.08 * L));
    float c = 0.15 * B * (1.0 - ek) + sR * s, dc = 0.15 * B / k * ek + sR;
    float w = wkD[i].x * (1.0 - 0.5 * ew), dw = wkD[i].x * 0.5 * ew / (0.08 * L);
    q = (ra - r - c) / w; dq = float2(-(dc + q * dw) * ds / w, v / (ra * w));
    float t = saturate((us + 0.008 * L) / (0.04 * L)), a0 = t * t * (3.0 - 2.0 * t), a1 = exp(-s / lR);
    am = a0 * a1; dam = 6.0 * t * (1.0 - t) / (0.04 * L) * a1 - am * ds / lR;
}
float wkBowSide(float q) { return q > 0.0 ? 2.8 : 1.0; }   // 1 / sigma^2 of the crest: the outer face 0.6 of the inner one (height and slope 0 meet at the crest)

// ---- structural height of ship i at p: (h, dh/dx, dh/dz) in world space. Cheap reject outside the bounding circle.
// x, y, gx, gy: wkTrail of p (computed once by the caller for the arms too)
float3 wkShipT(int i, float2 p, float aa, float x, float y, float2 gx, float2 gy) {
    float L = wkB[i].x, B = wkB[i].y, k0 = wkB[i].w;
    float CK = wkC[i].x, sigh = wkC[i].y, hb = wkC[i].z, hm = wkC[i].w;
    float2 F = wkA[i].zw, n = float2(F.y, -F.x);
    float3 o = 0.0;
    // Kelvin: bow source minus 0.6 x the stern source, in trail coordinates
    [branch] if (x > 0.0 && x < min(wkF[i].w, 4.0 * L)) {
        float rn = 0.15 * L + 0.5 * B;
        // v10 (owner on B10.50, 3 ships in a column: the arms crossed into a big X / W far behind): the pattern squeezed across to the
        // arm angle of wkArmT (sq = tan 19.47 / tan arm) and gone by 4 L (e-fold 2 L): far behind only the centre strip stays
        float sq = 0.3536 / wkH[i].x, ys = y * sq;
        [branch] if (abs(ys) < 0.45 * x + 0.5 * L) {   // v10 cost: past ~1.3 x the cusp the field is < 0.3 % (exp(-3 (kr)^2/3 (8 T^2 - 1)))
        float3 k = wkKelvin(x, ys, k0, CK, sigh, aa, rn) - 0.6 * wkKelvin(x - L, ys, k0, CK, sigh, aa, rn);
        // v11: no hand fade: the closed form already decays as r^-1/2 (transverse) / r^-1/3 (cusp); it ends where its stationary-phase
        // envelope C (k0 x)^-1/2 drops into the ambient sea (wkVis: ~ the rms height Hs / 4 of the sea), at most 4 L (cost). Long gentle waves of a slow big
        // hull (small C) sink at once; a fast destroyer keeps a visible V for a few lengths
        float f = smoothstep(0.0, 0.02 * L + 1.0, x) * wkVis(CK * rsqrt(max(k0 * x, 1.0))) * (1.0 - smoothstep(3.0 * L, 4.0 * L, x)) * (1.0 - smoothstep(0.75 * wkF[i].w, wkF[i].w, x));
        o += f * float3(k.x, k.y * gx + k.z * sq * gy);
        }
    }
    // near field in hull coordinates (u from the bow to the stern, v toward n)
    float2 d = p - wkA[i].xy;
    float u = -dot(d, F), v = dot(d, n), sv = v >= 0.0 ? 1.0 : -1.0, av = abs(v);
    [branch] if (u > -0.3 * L && u < 1.4 * L && av < 2.0 * B + 0.3 * L) {
        float hbw = wkHalfBeam(u, L, B), out_ = max(av - hbw, 0.0);
        // the water piled up against the stem: short ahead of it, long along the hull (both halves level at du = 0)
        float du = u - (WK_STEM + 0.025) * L, su = du < 0.0 ? 0.02 * L + 0.12 * B : 0.05 * L + 0.3 * B, b7 = 0.3 * B + 0.5;
        float h1 = 0.7 * hb * exp(-(du * du) / (su * su) - (v * v) / (b7 * b7));
        float hu = h1 * (-2.0 * du / (su * su)), hv = h1 * (-2.0 * v / (b7 * b7)), h = h1;
        float q, am, dam; float2 dq; wkBowCrest(i, u, v, q, dq, am, dam);
        float gq = wkBowSide(q), e2 = 0.85 * hb * exp(-gq * q * q), h2 = e2 * am;
        h += h2; hv += h2 * -2.0 * gq * q * dq.y; hu += h2 * -2.0 * gq * q * dq.x + e2 * dam;
        float w3 = smoothstep(0.03 * L, 0.15 * L, u) * (1.0 - smoothstep(0.75 * L, 0.98 * L, u));   // v8b: the trough starts right behind the bow crest (relief)
        float h3 = -hm * w3 * exp(-out_ / (0.6 * B));
        h += h3; hv += h3 * (out_ > 0.0 ? -1.0 / (0.6 * B) : 0.0) * sv;
        float s2 = 0.08 * L + 0.3 * B, ds = u - 1.08 * L, b8 = 0.8 * B;
        float h4 = 0.35 * hb * exp(-(ds * ds) / (s2 * s2) - (v * v) / (b8 * b8));
        h += h4; hu += h4 * (-2.0 * ds / (s2 * s2)); hv += h4 * (-2.0 * v / (b8 * b8));
        o += float3(h, -hu * F + hv * n);
    }
    return o;
}

float3 wkShip(int i, float2 p, float aa) {
    float2 q0 = p - wkE[i].xy;
    if (dot(q0, q0) > wkE[i].z) return 0.0;
    float x, y; float2 gx, gy; wkTrail(i, p, x, y, gx, gy);
    return wkShipT(i, p, aa, x, y, gx, gy);
}

// sum over the ships: (h, dh/dx, dh/dz), height clamped so no wave climbs over a deck
float3 wkStruct(float2 p, float aa) {
    float3 o = 0.0;
    [loop] for (int i = 0; i < (int)wkHead.x; i++) o += wkShip(i, p, aa);
    o.x = clamp(o.x, -1.5, 4.5);
    return o;
}

// v11: the flow of the water in the wake of ship i at trail coordinates (x, y, age, tangent tg): the propeller jet streams aft at ~0.3 V
// (world frame; jet ~1.3 V relative to the hull) and decays (e-fold 6 s); the turbulent wake widens as w^2 = w0^2 + 4 D t (D as the foam
// history), i.e. it spreads sideways at y 2 D / w^2. Zero ahead of the stern. Returns (u world m/s, weight of this ship's wash here).
float3 wkFlow(int i, float x, float y, float age, float2 tg) {
    float L = wkB[i].x, B = wkB[i].y, V = wkB[i].z, pl = wkF[i].y;
    float t = max(age - 0.55 * L / max(V, 1.0), 0.0), D = 0.008 * B * V + 0.2, w0 = 0.6 * B * (1.0 + pl), w2 = w0 * w0 + 4.0 * D * t;
    float on = smoothstep(0.9 * L, 1.0 * L, x) * wkF[i].x;
    float2 n = float2(tg.y, -tg.x);
    float2 u = (-tg * 0.3 * V * exp(-t / 6.0) + n * (y * 2.0 * D / w2)) * on;
    return float3(u, on * exp(-y * y / (2.0 * w2)));
}
// value noise with its derivative (world-fixed churn of the stern wash): (n 0..1, dn/dx, dn/dz)
float wkHash(float2 p) { p -= 512.0 * round(p / 512.0); p = frac(p * float2(123.34, 456.21)); p += dot(p, p + 45.32); return frac(p.x * p.y); }
// Hash of INTEGER points, two independent values: the sea PS (WK_LATTICE, ocean_v5_game.hlsl) reads them from the 513 x 513 table that CS_HashLattice
// fills with hash22; shaders without the table (the sea VS) compute the same function, so both sides see one churn. 25.12: no longer wkHash,
// which repeats after 50 x 100 cells at integer points (see hash22); wkHash stays for the dither of CS_WakeFoam.
#ifdef WK_LATTICE
float2 wkHash2L(float2 i) { return latticeHash2(i); }   // i: integer-valued (tHashLattice at t11)
#else
float2 wkHash2L(float2 i) {
    uint2 v = (uint2(int2(i)) & 511u) * 1664525u + 1013904223u;
    v.x += v.y * 1664525u; v.y += v.x * 1664525u; v ^= v >> 16u; v.x += v.y * 1664525u; v.y += v.x * 1664525u; v ^= v >> 16u;
    return float2(v >> 8u) / 16777216.0;
}
#endif
float wkHashL(float2 i) { return wkHash2L(i).x; }
// how well pixels of fp metres resolve cells of c metres: 1 = drawn, 0 = the pattern gives its mean (from 3 pixels a cell down to 1: no shimmering dots)
float wkSeen(float c, float fp) { return smoothstep(1.0 * fp, 3.0 * fp, c); }
float2 wkNoise2(float2 p) {   // two independent value noises
    float2 i = floor(p), f = p - i, w = f * f * (3.0 - 2.0 * f);
    return lerp(lerp(wkHash2L(i), wkHash2L(i + float2(1, 0)), w.x), lerp(wkHash2L(i + float2(0, 1)), wkHash2L(i + float2(1, 1)), w.x), w.y);
}
float3 wkNoiseD(float2 p) {
    float2 i = floor(p), f = frac(p);
    float2 w = f * f * (3.0 - 2.0 * f), dw = 6.0 * f * (1.0 - f);
    float a = wkHashL(i), b = wkHashL(i + float2(1, 0)), c = wkHashL(i + float2(0, 1)), e = wkHashL(i + float2(1, 1));
    float k1 = b - a, k2 = c - a, k4 = a - b - c + e;
    return float3(a + k1 * w.x + k2 * w.y + k4 * w.x * w.y, dw.x * (k1 + k4 * w.y), dw.y * (k2 + k4 * w.x));
}
// v11 (owner: choppier): where the wake's own surface is steep (|grad h| of the Kelvin + near field, short divergent waves beside the hull)
// it ruffles and spills: a fine rough normal and sparse foam flecks; world-fixed noise carried 0.5 m/s, so the ruffles stay in the water
// while the crests pass. Spilling starts at slopes ~0.1 (whitecaps; the Stokes limit is ~0.44). Returns (fleck foam, dh/dx, dh/dz).
float3 wkRuffle(float2 p, float slope, float aa) {
    float brk = smoothstep(0.06, 0.14, slope);
    if (brk <= 0.0) return 0.0;
    float3 r = wkNoiseD(p / 1.6 + float2(0.23, 0.13) * wkMap2.w);
    // v12 (render_replay B10.63: patchy foam over the whole bow-wave field): the chop starts at slope 0.06, but water only breaks white
    // near the steepness limit of a crest (slope ~0.3-0.45, Stokes 0.44)
    return float3(0.6 * smoothstep(0.25, 0.40, slope) * lerp(0.13, smoothstep(0.6, 0.85, r.x), wkSeen(1.6, aa / 0.6)), brk * 0.08 * r.yz / 1.6 * exp(-(aa / 1.6) * (aa / 1.6)));
}
// churned water: height a_churn F^0.8 (2n - 1) with n at cells 4 m and 1.7 m (here: one weighted pair), returns (h, dh/dx, dh/dz)
float3 wkChurn1(float2 p, float thick, float aChurn, float aa) {
    float3 n1 = wkNoiseD(p / 4.0), n2 = wkNoiseD(p / 1.7 + 17.0);
    float f2 = smoothstep(1.7, 0.6, aa);                         // the small cell only where a pixel/vertex resolves it
    float3 n = n1 * float3(0.6, 0.6 / 4.0, 0.6 / 4.0) + n2 * float3(0.4, 0.4 / 1.7, 0.4 / 1.7) * f2 + float3(0.2 * (1.0 - f2), 0, 0);
    float a = aChurn * pow(saturate(thick), 0.8) * 2.0;
    return float3(a * (n.x - 0.5), a * n.yz);
}
// v11: the churned relief carried by the flow u (m/s) with the same two phases as wkBubbles: the wash boils and streams, it is not frozen
float3 wkChurnFlow(float2 p, float thick, float aChurn, float aa, float t, float2 u) {
    float ph0 = wkNoiseD(p / 7.0 + 3.1).x, f0 = frac(t + ph0), f1 = frac(t + ph0 + 0.5);
    return (1.0 - abs(2.0 * f0 - 1.0)) * wkChurn1(p - u * f0, thick, aChurn, aa) + (1.0 - abs(2.0 * f1 - 1.0)) * wkChurn1(p - u * f1 + float2(0.0, 29.0), thick, aChurn, aa);
}
float3 wkChurn(float2 p, float thick, float aChurn, float aa) { return wkChurn1(p, thick, aChurn, aa); }

// ---- 18/12 (owner on B10.17: "cow spots", no Kelvin V, no bow wave, the stern wash a puddle). Offline: wakeviz.py mode v4, README 6.
// Foam fixed to the hull, at pixel resolution (the 2 m history cannot hold a 1 m hull line): bow roll on the outer face of the bow
// ridge, stem cushion, thin hull line, stern quarter. 0..1 before the lace.
// wakebuf (19/12, ocean step 3): the near foam split into smooth AMPLITUDES and LINEAR coordinates across its two sharp lines, so the
// world-space wake buffer (wake_buf.hlsli) can store them per texel and the sea PS evaluates the sharp profile from the interpolated
// coordinate (a bilinear read of a linear coordinate is exact: the 1-pixel crest and hull lines keep their width at any texel size).
// The per-pixel loop path uses the very same two functions: wkNearFoam = wkNearEval(wkNearParts(...)).
//   Ar = roll amplitude, qR = q of wkBowCrest (crest line coordinate), Ah = hull-line amplitude, qH = out_ / (0.3 + 0.02 B), rest = max(stem, quarter)
// Returns false outside the near box (amplitudes 0; the coordinates are still those of this ship).
bool wkNearParts(int i, float2 p, out float Ar, out float qR, out float Ah, out float qH, out float rest) {
    float L = wkB[i].x, B = wkB[i].y, sb = wkE[i].w, sw = wkF[i].x;
    float2 F = wkA[i].zw, n = float2(F.y, -F.x), d = p - wkA[i].xy;
    float u = -dot(d, F), v = dot(d, n), av = abs(v);
    float out_ = max(av - wkHalfBeam(u, L, B), 0.0);
    float am, dam; float2 dq; wkBowCrest(i, u, v, qR, dq, am, dam);
    qH = out_ / (0.3 + 0.02 * B);
    Ar = 0.0; Ah = 0.0; rest = 0.0;
    if (u < -0.1 * L || u > 1.1 * L || av > 2.0 * B + 0.35 * L) return false;
    // v8b (owner on B10.43 Iowa 33 kn: "the bow wave height is not readable", flat white): white water on the crest line and a lighter spill
    // down the outer face only; the inner slope toward the hull and the trough behind stay clear water, so the light (wave normal) shows relief
    // v12 (render_replay B10.63: near foam ~1 B wide along the whole hull): crest line 0.25 wr, spill 0.4 wr x 0.35; hull line e-fold 0.3 + 0.02 B
    // 25/12: every amount stays below 1 (it was up to 2.2 and cut: one flat white sheet); sb (host: grows with the bow wave's height) carries speed and size
    Ar = sb * am;
    float us = u - WK_STEM * L, su = us < 0.0 ? us / (0.006 * L + 0.02 * B) : us / (0.06 * L), sv = out_ / (0.05 * B + 0.4);
    float stem = 0.85 * sb * exp(-su * su - sv * sv);   // the collar round the stem, along the hull; nothing lies ahead of the ship
    // v11 (references): the waterline band is strongest over the forward third, where the bow wave runs along the side
    Ah = 0.75 * sb * lerp(1.0, 0.45, smoothstep(0.3 * L, 0.8 * L, u)) * smoothstep(0.03 * L, 0.12 * L, u) * (1.0 - smoothstep(0.9 * L, 1.02 * L, u)) * smoothstep(0.15 * B, 0.35 * B, av);
    float qo = out_ / (0.15 * B + 0.3), qu = (u - 0.92 * L) / (0.08 * L);
    float quarter = 0.6 * sw * exp(-qo * qo - qu * qu);
    rest = max(stem, quarter);
    return true;
}
// the sharp profiles: roll = crest line + the sheet behind it, hull line e-fold 0.3 + 0.02 B
float wkNearEval(float Ar, float qR, float Ah, float qH, float rest) {
    // 25/12: the breaking crest (its outer edge falls faster), and the foam it leaves on the water between crest and hull
    float rc = (qR - 0.15) / (qR > 0.15 ? 0.28 : 0.42), rs = (qR + 0.7) / 0.7;
    float roll = Ar * (0.95 * exp(-rc * rc) + 0.50 * exp(-rs * rs));
    float hull = Ah * exp(-qH);
    return saturate(max(max(roll, rest), hull));
}
float wkNearFoam(int i, float2 p) {
    float Ar, qR, Ah, qH, rest;
    if (!wkNearParts(i, p, Ar, qR, Ah, qH, rest)) return 0.0;
    return wkNearEval(Ar, qR, Ah, qH, rest);
}

// Kelvin arms as the references show them: a thin broken foam line on the cusp (19.47 deg, tan = 0.3536) with its echelon crests, and
// v5 (18/12, kelvin_avon photo: the arms are echelon crests, foam only when they break): the cusp crests (k = 1.2247 k0) + a fine chop (3x)
// in a band along the arm (normal only, not in the VS) from Fr 0.10; the foam line from Fr 0.14, full at 0.32. Returns (foam, dh/dx, dh/dz) world.
// v6 (owner on B10.26: "a faint pale smear"): x ka (bow wave height: beam, fullness, V^2); line and band widths in metres, from the beam and x.
// v8 (20/12, owner on B10.42: no readable V, no height, arms run to the horizon and look 60-80 deg wide on a cruiser at 33 kn):
//   - half-angle from the host (wkH.x): Kelvin 19.47 deg, narrower above Fr 0.59 (Rabaud-Moisy 0.2 / Fr rad);
//   - the cusp crest has a real height 0.25 h_bow (returned in .w: the VS lifts the water, the normal follows), the fine chop stays normal only;
//   - length: e-fold 2.5 L, gone by 8 L (was e-fold 3 L, to the reach); the foam line narrows with distance instead of widening;
//   - the foam line keeps at least 1.5 pixels of width far away (visible from the air at 1-2 km).
// Returns (foam, dh/dx, dh/dz, h) world.
// wakebuf (19/12): the foam line = a smooth amplitude Aa (wkArmAmp) x the sharp profile across the cusp line (wkArmFoam of dm, the LINEAR
// coordinate across it, and the pixel's aa); the wake buffer stores Aa, dm, wl0 and the PS evaluates wkArmFoam with its own aa.
// fx: the crest amplitude along the arm (v11: decays as r^-1/3 from 0.5 L, divergent waves at the cusp, stationary phase / Airy; drawn
// while it stands above the ambient sea (wkVis), at most 4 L)
float wkArmFx(int i, float x) {
    float L = wkB[i].x, hb = wkC[i].z, x0 = 0.5 * L, Ad = 0.25 * hb * exp2(-log2(max(x, x0) / x0) / 3.0), vis = wkVis(Ad) * (1.0 - smoothstep(3.0 * L, 4.0 * L, x));
    return smoothstep(0.05 * L, 0.2 * L, x) * (Ad / max(0.25 * hb, 1e-3)) * vis;
}
// v12 (render_replay, arms visible again with the real sea state): the cusp breaks in short echelon dashes, not a continuous white line
float wkArmAmp(int i, float x, float ay) {
    float L = wkB[i].x, kc = 1.2247 * wkB[i].w, pc = kc * (x - ay * 0.7071), dsh = 0.5 + 0.5 * cos(2.0 * pc + 0.7854);
    return 0.4 * wkKa(i) * smoothstep(0.14, 0.32, wkH[i].y) * wkArmFx(i, x) * dsh * dsh * (1.0 - smoothstep(0.3 * L, 1.0 * L, x));
}
// line width wl0 (m) at x; v8c: a pixel widens it to at most 2 wl0 (grazing pixels are long: wide pale bands) and dims it to keep its area
float wkArmWl0(int i, float x) { return 0.025 * wkB[i].y + 0.4 + 0.002 * x; }
float wkArmFoam(float Aa, float dm, float wl0, float aa) {
    float wl = clamp(2.5 * aa, wl0, 2.0 * wl0), lq = dm / wl;
    return Aa * exp(-lq * lq) * sqrt(wl0 / wl);
}
// the parts for the buffer: false (Aa = 0) where wkArmT returns 0; dm, wl0 are this ship's even then (x > 0)
bool wkArmParts(int i, float x, float y, out float Aa, out float dm, out float wl0) {
    float L = wkB[i].x, B = wkB[i].y, ay = abs(y);
    dm = ay - wkH[i].x * x; wl0 = wkArmWl0(i, x); Aa = 0.0;
    if (x <= 0.0 || x > min(wkF[i].w, 4.0 * L)) return false;
    if (dm > 4.0 * (0.5 * B + 0.03 * x) || dm < -12.0 * (0.5 * B + 0.03 * x)) return false;
    Aa = wkArmAmp(i, x, ay);
    return true;
}
float4 wkArmT(int i, float2 p, float aa, float x, float y, float2 gx, float2 gy) {
    float L = wkB[i].x, k0 = wkB[i].w, Fr = wkH[i].y, tA = wkH[i].x;
    if (x <= 0.0 || x > min(wkF[i].w, 4.0 * L)) return 0.0;
    float B = wkB[i].y, ka = wkKa(i), ay = abs(y), dm = ay - tA * x;   // metres across the cusp line
    if (dm > 4.0 * (0.5 * B + 0.03 * x) || dm < -12.0 * (0.5 * B + 0.03 * x)) return 0.0;   // v10 cost: > 4 band widths off the arm (< 1e-7)
    float wl0 = wkArmWl0(i, x), wb = 0.5 * B + 0.03 * x;
    float wq = dm / (dm < 0.0 ? 3.0 * wb : wb);
    float win = exp(-wq * wq);
    float hb = wkC[i].z;
    float fx = wkArmFx(i, x);
    float sp = smoothstep(0.10, 0.25, Fr);
    float kc = 1.2247 * k0, pc = kc * (x - ay * 0.7071);
    float foam = wkArmFoam(wkArmAmp(i, x, ay), dm, wl0, aa);
    float hA = 0.25 * hb * sp * fx * win * exp(-(kc * aa) * (kc * aa)), sn, cs; sincos(pc, sn, cs);
    // the fundamental slope is the derivative of the crest height (-sin: brightest on the lifted crest), the 3x chop stays normal only
    // v11: the arm is surface shape: its slope is the derivative of the crest (no extra slope term), a faint 3x chop
    float c = -hA * kc * sn + 0.03 * ka * sp * fx * win * exp(-9.0 * (kc * aa) * (kc * aa)) * cos(3.0 * pc + 1.3);
    float2 g = c * gx - c * 0.7071 * (y >= 0.0 ? 1.0 : -1.0) * gy;
    return float4(foam, g, hA * cs);
}
// v9: hull + Kelvin height and the arm crests of every ship, one path walk per ship (the sea VS): (h clamped as wkStruct, dh/dx, dh/dz)
float3 wkStructArms(float2 p, float aa) {
    float3 o = 0.0; float ha = 0.0;
    [loop] for (int i = 0; i < (int)wkHead.x; i++) {
        float2 q0 = p - wkE[i].xy;
        [branch] if (dot(q0, q0) < wkE[i].z) {
            float x, y; float2 gx, gy; wkTrail(i, p, x, y, gx, gy);
            o += wkShipT(i, p, aa, x, y, gx, gy);
            float4 am = wkArmT(i, p, aa, x, y, gx, gy); ha += am.w; o.yz += am.yz;
        }
    }
    o.x = clamp(o.x, -1.5, 4.5) + ha;
    return o;
}

// streaks along the course Fq: value-noise fbm stretched x6.7 along Fq, its across coordinate wiggled by a 9 m warp; ~uniform 0..1.
// fp = pixel footprint (m): octaves a pixel cannot resolve go to 0.5.
float wkStreak(float2 p, float2 Fq, float fp, float seed) {
    float al = dot(p, Fq) * 0.15, ac = dot(p, float2(-Fq.y, Fq.x)) + 3.0 * (wkNoiseD(p / 9.0 + seed * 0.37 + 40.0).x - 0.5);
    float2 q = float2(al, ac);
    float n1 = wkNoiseD(q / 2.5 + seed).x, n2 = wkNoiseD(q / 1.1 + seed + 7.3).x, n3 = wkNoiseD(q / 0.5 + seed + 13.1).x;
    float o2 = smoothstep(1.0 * fp, 3.0 * fp, 1.1), o3 = smoothstep(1.0 * fp, 3.0 * fp, 0.5), o4 = smoothstep(1.0 * fp, 3.0 * fp, 0.22);
    float n4 = o4 > 0.0 ? wkNoiseD(q / 0.22 + seed + 29.7).x : 0.5;   // v5: 0.22 m octave (War Thunder: fine lace), only where a pixel resolves it
    float nf = 0.45 * n1 + 0.28 * lerp(0.5, n2, o2) + 0.16 * lerp(0.5, n3, o3) + 0.11 * lerp(0.5, n4, o4);
    return saturate((nf - 0.5) * 2.98 + 0.5);
}

// ---- v7 (19/12, owner on B10.26: cartoonish, flickers, rigid; not bubbly). Flicker cause: the streak noise axes followed the nearest
// ship's heading, rotated about the world origin: a 0.1 deg wobble 3 km from the origin moved the noise 6 m -> 27 % of the lace pixels
// flipped per frame (wakeviz flicker.py). Now 4 world-fixed axes blended by the local flow angle (frozen in the foam history alpha).
// th = flow angle / pi (0..1, mod pi), stretch = along-flow scale (0.3 fresh .. 0.1 old: old foam = long streaks).
float wkStreakAxis(float2 p, float ang, float fp, float stretch) {
    float2 a = float2(cos(ang), sin(ang));
    float2 q = float2(dot(p, a) * stretch, dot(p, float2(-a.y, a.x)) + 3.0 * (wkNoiseD(p / 9.0 + 40.0).x - 0.5));
    float n1 = wkNoiseD(q / 2.5 + 1.0).x, n2 = wkNoiseD(q / 1.1 + 8.3).x, n3 = wkNoiseD(q / 0.5 + 14.1).x;
    float o2 = smoothstep(1.0 * fp, 3.0 * fp, 1.1), o3 = smoothstep(1.0 * fp, 3.0 * fp, 0.5), o4 = smoothstep(1.0 * fp, 3.0 * fp, 0.22);
    float n4 = o4 > 0.0 ? wkNoiseD(q / 0.22 + 30.7).x : 0.5;
    n1 = lerp(0.5, n1, wkSeen(2.5, fp));
    return 0.45 * n1 + 0.28 * lerp(0.5, n2, o2) + 0.16 * lerp(0.5, n3, o3) + 0.11 * lerp(0.5, n4, o4);
}
float wkStreakFixed(float2 p, float th, float fp, float stretch) {
    float k = frac(th) * 4.0, i0 = floor(k), w = k - i0;
    float nf = lerp(wkStreakAxis(p, i0 * 0.7853982, fp, stretch), wkStreakAxis(p, (i0 + 1.0) * 0.7853982, fp, stretch), w);
    return saturate((nf - 0.5) * 2.98 + 0.5);
}
// v8 (20/12) the root of the concentric rings (owner on B10.42: Burke at 1/4 speed, Enterprise from astern): v7 called wkStreakFixed with
// stretch = 0.3 - 0.2 age, i.e. a stretch that changes from pixel to pixel, multiplied by dot(p, a) = metres from the WORLD origin (km in a
// mission): d(q.x)/dp = stretch a + dot(p, a) grad(stretch), the second term ~ 1000 m x 0.2 x 0.02 /m = 4 /m -> the 2.5 m noise cycles every
// ~0.6 m across the iso-lines of the foam age, which follow the hull and the stern oval. Now each stretch is fixed (0.3 fresh, 0.1 old) and
// the two fields are blended by age (variance kept), so the noise never sees a spatially varying scale of world coordinates.
float wkStreakAged(float2 p, float th, float fp, float age) {
    float k = frac(th) * 4.0, i0 = floor(k), w = k - i0, a0 = i0 * 0.7853982, a1 = a0 + 0.7853982;
    float nF = 0.5, nO = 0.5;
    [branch] if (age < 0.98) nF = lerp(wkStreakAxis(p, a0, fp, 0.3), wkStreakAxis(p, a1, fp, 0.3), w);
    [branch] if (age > 0.02) nO = lerp(wkStreakAxis(p, a0, fp, 0.1), wkStreakAxis(p, a1, fp, 0.1), w);
    float nf = 0.5 + ((1.0 - age) * (nF - 0.5) + age * (nO - 0.5)) * rsqrt((1.0 - age) * (1.0 - age) + age * age);
    return saturate((nf - 0.5) * 2.98 + 0.5);
}
// v8: the stern wash of ship i where the foam history does not reach (camera > ~700 m from the water: owner's carrier at 1-2 km showed no
// wake). Same model as the CS on the trail: seed s_wash over 0.6 B at the transom, decay exp(-t / tau), spreading sqrt(w0^2 + 4 D t),
// t = seconds since the stern passed. Returns (thick, slick); fades with the age of the water, not with the camera distance.
// v9: t from the path age (each anchor keeps the time the midship passed it): a ship that slowed down in a turn leaves older water.
float2 wkFarWashT(int i, float x, float y, float age) {
    float L = wkB[i].x, B = wkB[i].y, V = wkB[i].z, sw = wkF[i].x, pl = wkF[i].y;
    if (sw <= 0.001) return 0.0;
    if (x < 0.9 * L || x > wkF[i].w) return 0.0;
    float t = max(age - 0.55 * L / max(V, 1.0), 0.0), ramp = smoothstep(0.9 * L, 1.0 * L, x);   // as the CS seed: in from 0.9 L
    float Hs = wkLight.w, tauT = 30.0 / (1.0 + Hs / 2.0), tauS = 150.0 / (1.0 + Hs / 3.0);
    float w0 = 0.6 * B * (1.0 + pl), wT = sqrt(w0 * w0 + 4.0 * (0.008 * B * V + 0.2) * t), wS = sqrt(w0 * w0 + 4.0 * (0.02 * B * V + 0.5) * t);   // D as the host (v8c)
    float th = saturate(sw * (1.0 + 0.8 * pl)) * ramp * exp(-t / tauT) * (w0 / wT) * exp(-(y * y) / (wT * wT));
    float sl = saturate(1.2 * sw) * ramp * exp(-t / tauS) * (w0 / wS) * exp(-(y * y) / (wS * wS));
    float end = 1.0 - smoothstep(0.8 * wkF[i].w, wkF[i].w, x);
    return float2(th, max(sl, th)) * end;
}
// ---- what the sea PS needs from the ships at one point (wakebuf 19/12: one struct for both paths)
//   hs = (h clamped as wkStruct, dh/dx, dh/dz) of the hulls + Kelvin; hbMax = max(0.2, h_bow of the ships whose circle covers p);
//   armF = (arm foam max, arm slope sum); nearF = near foam (max); nearDir = flow angle / pi (0..1) of the ship whose own foam is
//   strongest (v7; on the arms the path's angle there, v9); U = flow of the strongest wash (v11); fw = far wash (thick, slick, max),
//   fwDir = flow angle of the ship with the most thick far wash.
struct WkSum { float3 hs; float hbMax; float3 armF; float nearF; float nearDir; float2 U; float2 fw; float fwDir; };
WkSum wkSumZero() { WkSum o; o.hs = 0.0; o.hbMax = 0.2; o.armF = 0.0; o.nearF = 0.0; o.nearDir = 0.0; o.U = 0.0; o.fw = 0.0; o.fwDir = 0.0; return o; }
float wkAngle(float2 t) { return frac(atan2(t.y, t.x) / WK_PI + 1.0); }   // a direction as angle / pi, 0..1 (mod pi)
// J1 (22/12, owner: blocky / pixelated battleship foam): an axis stored as angle / pi (0..1, mod pi) is never interpolated as a number (0 and 1
// are the same axis) and no longer read from the nearest texel (the streaks turned at every texel edge: squares inside the foam). The 4
// texels of a bilinear footprint are blended as vectors of the DOUBLED angle (an axis, not a direction), w = their weights; angle / pi back.
float wkAxisBlend(float4 a, float4 w) {
    float4 s, c; sincos(a * (2.0 * WK_PI), s, c);
    float2 v = float2(dot(c, w) + 1e-7, dot(s, w));   // + 1e-7: never atan2(0, 0)
    return frac(atan2(v.y, v.x) / (2.0 * WK_PI) + 1.0);
}
// the 4 texels of a bilinear read at uv of an N-texel side: the bilinear weights (Gather order: x (i, j+1), y (i+1, j+1), z (i+1, j),
// w (i, j)) and the Gather coordinate = the shared corner of those 4 texels (exactly them, whatever the sampler's sub-texel rounding)
float4 wkGatherW(float2 uv, float N, out float2 corner) {
    float2 t = uv * N - 0.5, i = floor(t), f = t - i;
    corner = (i + 1.0) / N;
    return float4((1.0 - f.x) * f.y, f.x * f.y, f.x * (1.0 - f.y), (1.0 - f.x) * (1.0 - f.y));
}
// the per-ship loop of the sea PS (18/12 .. v12): one walk of the ship's trail map per ship and point serves the height, the arms, the
// flow and the far wash. farWash = 0: the far wash is skipped (the foam history covers the point). The loop PS calls it per pixel;
// CS_WakeBufCheck calls it as the reference of the wake buffer.
WkSum wkSumShips(float2 p, float aa, bool farWash) {
    WkSum o = wkSumZero(); float nearBest = 0.0, fwBest = 0.0; float3 u3 = 0.0;
    [loop] for (int wi = 0; wi < (int)wkHead.x; wi++) {
        float2 q0 = p - wkE[wi].xy;
        [branch] if (dot(q0, q0) < wkE[wi].z) {
            float tx, ty, tage; float2 tgx, tgy, ttg; wkTrailA(wi, p, tx, ty, tgx, tgy, tage, ttg);
            o.hs += wkShipT(wi, p, aa, tx, ty, tgx, tgy);
            float nf = wkNearFoam(wi, p);
            float4 am = wkArmT(wi, p, aa, tx, ty, tgx, tgy);
            o.nearF = max(o.nearF, nf);
            o.armF = float3(max(o.armF.x, am.x), o.armF.yz + am.yz);
            o.hbMax = max(o.hbMax, wkC[wi].z);
            // v7: the flow angle of the ship whose own foam is here; v9: on the arms that of the path there (not the heading now)
            float own = max(nf, am.x);
            if (own > nearBest) { nearBest = own; o.nearDir = frac(atan2(nf >= am.x ? wkA[wi].w : ttg.y, nf >= am.x ? wkA[wi].z : ttg.x) / WK_PI + 1.0); }
            float3 uf = wkFlow(wi, tx, ty, tage, ttg); if (uf.z > u3.z) u3 = uf;
            [branch] if (farWash) {
                float2 fo = wkFarWashT(wi, tx, ty, tage); o.fw = max(o.fw, fo);
                if (fo.x > fwBest) { fwBest = fo.x; o.fwDir = frac(atan2(ttg.y, ttg.x) / WK_PI + 1.0); }
            }
        }
    }
    o.hs.x = clamp(o.hs.x, -1.5, 4.5);   // as wkStruct: no wave climbs over a deck
    o.U = u3.xy;
    return o;
}
// nearest point of a jittered grid (3 x 3), q in cells: x = F1 distance, y = 0..1 id of that point. uneven > 0: every point has its own size (its
// squared distance starts at 0 .. uneven), so the holes are of all sizes and some points make none.
float2 wkWorley(float2 q, float seed, float uneven) {
    float2 iq = floor(q); float f1 = 9.0, id = 0.0;
    [unroll] for (int dz = -1; dz <= 1; dz++) [unroll] for (int dx = -1; dx <= 1; dx++) {
        float2 c = iq + float2(dx, dz), h = wkHash2L(c + seed);   // seed: an integer at every call
        float2 d = q - c - h; float dd = dot(d, d) + uneven * frac(h.x * 13.7 + h.y * 5.3);
        if (dd < f1) { f1 = dd; id = h.x * 0.618 + h.y * 0.382; }
    }
    return float2(sqrt(f1), id);
}
float2 wkTurn(float2 q) { return float2(0.8 * q.x + 0.6 * q.y, 0.8 * q.y - 0.6 * q.x); }   // 37 deg: two octaves never share their grid lines
// bubbly break-up: the foam film opened by round holes of water (random radius 0.10-0.42 cell, 35 % of the points none), 2 octaves
// 0.45 / 0.18 m, more and larger holes with age, none in the fresh core; it drifts 0.25 m/s along the flow with a 2-phase cross-fade
// (flow-map style: the offset never grows, no swimming); an octave a pixel cannot resolve gives its mean cover (no shimmer).
// v11: u = flow of the water (m/s, world): two phases of 1 s, half a period apart, each restarting while hidden, with a noisy phase so the
// restarts do not pulse in step (flow maps, Vlachos 2010 "Water Flow in Portal 2")
float wkBubbles(float2 p, float age, float core, float fp, float t, float2 u) {
    float amt = (0.35 + 0.6 * age) * (1.0 - core), out_ = 0.0, ph0 = wkNoiseD(p / 7.0 + 3.1).x;
    [unroll] for (int ph = 0; ph < 2; ph++) {
        float f = frac(t + ph0 + 0.5 * ph), wgt = 1.0 - abs(2.0 * f - 1.0);
        float2 q = p - u * f + float2(37.0 * ph, 0.0);
        float b = 1.0;
        [unroll] for (int o = 0; o < 2; o++) {
            float cell = o == 0 ? 0.45 : 0.18, w8 = o == 0 ? 1.0 : 0.7, res = smoothstep(1.0 * fp, 3.0 * fp, cell), hole = 0.0;
            [branch] if (res > 0.0) {
                float2 wv = wkWorley((o == 0 ? q : wkTurn(q)) / cell, 3.0 + 4.0 * o, 0.0);
                float r = (0.10 + 0.32 * frac(wv.y * 7.13)) * (0.7 + 0.6 * age);
                hole = (wv.y > 0.35 ? 1.0 : 0.0) * (1.0 - smoothstep(r - 0.06, r + 0.04, wv.x));
            }
            b *= 1.0 - w8 * amt * (res * hole + (1.0 - res) * 0.22);
        }
        out_ += wgt * b;
    }
    return out_;
}

// soft lace: wide threshold band (no hard-edged cow spots), solid only in the core; thin foam is translucent; fades with the pixel size
// v12 (coordinator on the replay sheets: fix4 foam = flat opaque slabs with hard, stepped edges): foam density -> COVERAGE of a froth
// pattern, not a dimmer white. P = froth pattern in 0..1 (cell borders and streaks high, hole centres low); a pixel is foam where
// P > 1 - density, with a soft band w (no hard threshold: no stair steps of the 2 m history texels). Thin foam = lace along the cell
// borders, dense foam = a film with a few holes. Where a pixel spans several cells the pattern averages out: the coverage tends to the density.
// 25.12 the stars (owner: from above the wake is a grid of one star / cross): both octaves were round holes of ONE size round points that kept within
// +-0.35 cell of the SAME axis-aligned grid; each coarse hole was cut by the four fine points round it = a cross in every cell, in rows and columns
// (a perfect hash shows the same). Now the plane is bent (about half a cell over 2.7 cells), the points take their whole cell and their own size, and the
// fine octave is turned by 37 degrees. A fine octave the pixels cannot resolve gives its mean (0.663). 1.476 / 0.234 and 1.485 / 0.340 keep the
// mean and the spread of the old pattern: the amount of foam for a density is the old one to 0.01.
float2 wkFrothCells(float2 q, float ratio, float seed, float fp) {   // q, fp in coarse cells; ratio = size of the fine cells
    q += wkNoise2(q / 2.7 + seed * 0.31) - 0.5;
    float b = 0.663, k = wkSeen(ratio, fp);
    [branch] if (k > 0.0) b = lerp(b, saturate(wkWorley(wkTurn(q) / ratio, seed + 3.0, 0.45).x / 0.95), k);
    return float2(saturate(wkWorley(q, seed, 0.45).x / 0.95), b);
}
float wkFroth(float2 p, float cell, float seed, float s, float fp) {   // Worley lace (F1: 0 in a hole, high on the borders) + streaks s
    return saturate(1.476 * dot(wkFrothCells(p / cell, 0.42, seed, fp / cell), float2(0.45, 0.25)) - 0.234 + 0.30 * s);
}
// v12b (coordinator on fix9: the Iowa race = round dark holes on white, a cow pattern): the race froth is churned and drawn out by the
// flow. Cells stretched 2.5:1 along the flow + a fine isotropic octave (0.35 cell). The flow axis is quantised to 4 fixed angles and
// blended (as wkStreakAged): never a world coordinate rotated by a per-pixel angle (the v8 rings).
float wkFrothAxis(float2 p, float a, float cell, float seed, float fp) {   // both octaves stretched: no round holes from an isotropic octave
    float c = cos(a), sn = sin(a);
    float2 q = float2((c * p.x + sn * p.y) / 2.5, -sn * p.x + c * p.y);
    return saturate(1.485 * dot(wkFrothCells(q / cell, 0.35, seed, fp / cell), float2(0.62, 0.38)) - 0.340);
}
float wkFrothFlow(float2 p, float th, float cell, float seed, float s, float fp) {   // streaks weigh most: churned streaky froth, not spots
    float k = frac(th) * 4.0, i0 = floor(k), w = k - i0, a0 = i0 * 0.7853982;
    float A = lerp(wkFrothAxis(p, a0, cell, seed, fp), wkFrothAxis(p, a0 + 0.7853982, cell, seed, fp), w);
    return saturate(0.55 * A + 0.45 * s);
}
float wkCover(float D, float P, float fp, float cell, float soft) {   // soft = half width of the edge band in pattern units
    float far_ = smoothstep(0.18 * cell, 0.55 * cell, fp);       // fewer than ~2 pixels a cell: the pattern is not resolved (25.12: was 1 pixel: dots)
    float w = soft + 0.12 * far_;
    float a = smoothstep(1.0 - D - w, 1.0 - D + w, P);
    a = lerp(a, smoothstep(0.02 - 0.44 * (soft - 0.12), 0.78 + 0.75 * (soft - 0.12), D), far_);   // 25.12: the mean cover of the drawn pattern (was 0.9 D: a third too thin from far at D 0.5)
    return a * smoothstep(0.03, 0.22 + 2.0 * (soft - 0.12), D);   // thin edge of the foam: fades out, never a hard rim
}
#endif
