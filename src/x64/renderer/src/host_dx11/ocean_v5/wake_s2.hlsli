// wake_s2.hlsli - ship wake S2/S3 (16/12): one analytic height field per ship + a foam history texture.
// The formulas are the ones of the offline study MOD\agents\claude1\wake_viz_1612\README.md (wakeviz.py, same names):
//   height = near field (bow hump, bow ridge, hull trough, stern hump) + Kelvin(bow) - 0.6 Kelvin(stern), closed-form stationary phase
//   (19.47 deg cusp, transverse + divergent waves); the trail coordinates bend on a circle when the ship turns.
// Used by: the ocean VS (text injected by the host into the translated ocean_vertexsampler VS: Position.y += wkHeight), PS_OceanV5 with
// V5_WAKE=1 (exact normals + foam from the history texture) and CS_WakeFoam (wake_foam_cs.hlsl: seeds, decay, spreading of the foam).
// Everything reads cbWake at b3, filled by the host (bsp_r4host_wake.inl, wakeh::fill): no ship = wkHead.x = 0 = nothing happens.
#ifndef WAKE_S2_HLSLI
#define WAKE_S2_HLSLI
#define WAKE_MAX 16
cbuffer cbWake : register(b3) {
    float4 wkHead;           // x = ships, y = share of the game's own trail (ocean_v5_wake_oldtrail / 100), z = normal gain, w = camera fade start (m)
    float4 wkBox;            // world box round every footprint: min x, min z, max x, max z
    float4 wkLight;          // x = 1 / scene light luminance at which the foam is at full brightness, y = foam strength, z = vertex height on (0/1), w = Hs (m)
    float4 wkMap;            // foam history: xy = world x, z of texel (0, 0)'s corner, z = texel size (m), w = 1 / (texels * texel size)
    float4 wkMap2;           // CS: xy = shift of the origin since the last run (texels), z = dt (s), w = frame number (dither)
    float4 wkDecay;          // CS: xyz = exp(-dt / tau) of thick, thin, slick; w = texels per side
    float4 wkDiff;           // CS: xyz = D dt / texel^2 of thick, thin, slick; w = unused
    float4 wkA[WAKE_MAX];    // xy = bow (world x, z), zw = forward F (unit, the way the ship moves); the turn side is n = (F.y, -F.x)
    float4 wkB[WAKE_MAX];    // x = L, y = B, z = V (m/s), w = k0 = g / V^2
    float4 wkC[WAKE_MAX];    // x = C_K = 0.4 h_bow, y = sigma_h = 0.25 B, z = h_bow, w = h_mid
    float4 wkD[WAKE_MAX];    // x = w_r, y = signed turn radius Rs (> 0: turning toward n, 0 = straight), z = turn 0..1, w = a_churn
    float4 wkE[WAKE_MAX];    // xy = centre of the bounding circle (world), z = radius^2, w = s_bow
    float4 wkF[WAKE_MAX];    // x = s_wash, y = plane, z = 1 / L, w = reach of the Kelvin field (m)
};
static const float WK_PI = 3.14159265;

// ---- trail coordinates: x = metres behind the bow along the (bent) course, y = metres toward n; gx, gy = their world gradients
void wkTrail(int i, float2 p, out float x, out float y, out float2 gx, out float2 gy) {
    float2 F = wkA[i].zw, n = float2(F.y, -F.x), d = p - wkA[i].xy;
    float Rs = wkD[i].y;
    if (abs(Rs) < 1.0) { x = -dot(d, F); y = dot(d, n); gx = -F; gy = n; return; }
    float sg = Rs > 0.0 ? 1.0 : -1.0, R = abs(Rs);
    float2 q = d - n * Rs;                       // from the turn centre
    float r = max(length(q), 1e-3); float2 ur = q / r;
    float2 b0 = -n * sg;                         // unit radius from the centre to the bow
    float ang = atan2(b0.x * ur.y - b0.y * ur.x, dot(b0, ur));
    x = R * sg * ang; y = sg * (R - r);
    gx = R * sg * float2(-ur.y, ur.x) / r; gy = -sg * ur;
}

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

// half beam of the hull at u metres behind the bow
float wkHalfBeam(float u, float L, float B) {
    float uc = clamp(u, 0.0, L);
    return 0.5 * B * exp2(log2(max(saturate(uc / (0.3 * L)), 1e-6)) * 0.6) * (1.0 - 0.25 * smoothstep(0.75 * L, L, uc));
}

// ---- structural height of ship i at p: (h, dh/dx, dh/dz) in world space. Cheap reject outside the bounding circle.
float3 wkShip(int i, float2 p, float aa) {
    float2 q0 = p - wkE[i].xy;
    if (dot(q0, q0) > wkE[i].z) return 0.0;
    float L = wkB[i].x, B = wkB[i].y, k0 = wkB[i].w;
    float CK = wkC[i].x, sigh = wkC[i].y, hb = wkC[i].z, hm = wkC[i].w, wr = wkD[i].x;
    float2 F = wkA[i].zw, n = float2(F.y, -F.x);
    float3 o = 0.0;
    // Kelvin: bow source minus 0.6 x the stern source, in trail coordinates
    float x, y; float2 gx, gy; wkTrail(i, p, x, y, gx, gy);
    [branch] if (x > 0.0 && x < wkF[i].w) {
        float rn = 0.15 * L + 0.5 * B;
        float3 k = wkKelvin(x, y, k0, CK, sigh, aa, rn) - 0.6 * wkKelvin(x - L, y, k0, CK, sigh, aa, rn);
        float f = smoothstep(0.0, 0.02 * L + 1.0, x) * exp(-x / (15.0 * L)) * (1.0 - smoothstep(0.75 * wkF[i].w, wkF[i].w, x));
        o += f * float3(k.x, k.y * gx + k.z * gy);
    }
    // near field in hull coordinates (u from the bow to the stern, v toward n)
    float2 d = p - wkA[i].xy;
    float u = -dot(d, F), v = dot(d, n), sv = v >= 0.0 ? 1.0 : -1.0, av = abs(v);
    [branch] if (u > -0.3 * L && u < 1.4 * L && av < 2.0 * B + 0.3 * L) {
        float hbw = wkHalfBeam(u, L, B), out_ = max(av - hbw, 0.0);
        float su = 0.05 * L + 0.3 * B, du = u + 0.02 * L, b7 = 0.7 * B;
        float h1 = hb * exp(-(du * du) / (su * su) - (v * v) / (b7 * b7));
        float hu = h1 * (-2.0 * du / (su * su)), hv = h1 * (-2.0 * v / (b7 * b7)), h = h1;
        float dr = av - (0.15 * B + 0.30 * u), er = exp(-max(u, 0.0) / (0.3 * L)), ss = smoothstep(-0.03 * L, 0.02 * L, u);
        float h2 = 0.6 * hb * exp(-(dr * dr) / (wr * wr)) * er * ss, dd = -2.0 * dr / (wr * wr);
        h += h2; hv += h2 * dd * sv; hu += h2 * (dd * -0.30 - (u > 0.0 ? 1.0 / (0.3 * L) : 0.0));
        float w3 = smoothstep(0.05 * L, 0.25 * L, u) * (1.0 - smoothstep(0.75 * L, 0.98 * L, u));
        float h3 = -hm * w3 * exp(-out_ / (0.6 * B));
        h += h3; hv += h3 * (out_ > 0.0 ? -1.0 / (0.6 * B) : 0.0) * sv;
        float s2 = 0.08 * L + 0.3 * B, ds = u - 1.08 * L, b8 = 0.8 * B;
        float h4 = 0.35 * hb * exp(-(ds * ds) / (s2 * s2) - (v * v) / (b8 * b8));
        h += h4; hu += h4 * (-2.0 * ds / (s2 * s2)); hv += h4 * (-2.0 * v / (b8 * b8));
        o += float3(h, -hu * F + hv * n);
    }
    return o;
}

// sum over the ships: (h, dh/dx, dh/dz), height clamped so no wave climbs over a deck
float3 wkStruct(float2 p, float aa) {
    float3 o = 0.0;
    [loop] for (int i = 0; i < (int)wkHead.x; i++) o += wkShip(i, p, aa);
    o.x = clamp(o.x, -1.5, 4.5);
    return o;
}

// value noise with its derivative (world-fixed churn of the stern wash): (n 0..1, dn/dx, dn/dz)
float wkHash(float2 p) { p -= 512.0 * round(p / 512.0); p = frac(p * float2(123.34, 456.21)); p += dot(p, p + 45.32); return frac(p.x * p.y); }
float3 wkNoiseD(float2 p) {
    float2 i = floor(p), f = frac(p);
    float2 w = f * f * (3.0 - 2.0 * f), dw = 6.0 * f * (1.0 - f);
    float a = wkHash(i), b = wkHash(i + float2(1, 0)), c = wkHash(i + float2(0, 1)), e = wkHash(i + float2(1, 1));
    float k1 = b - a, k2 = c - a, k4 = a - b - c + e;
    return float3(a + k1 * w.x + k2 * w.y + k4 * w.x * w.y, dw.x * (k1 + k4 * w.y), dw.y * (k2 + k4 * w.x));
}
// churned water: height a_churn F^0.8 (2n - 1) with n at cells 4 m and 1.7 m (here: one weighted pair), returns (h, dh/dx, dh/dz)
float3 wkChurn(float2 p, float thick, float aChurn, float aa) {
    float3 n1 = wkNoiseD(p / 4.0), n2 = wkNoiseD(p / 1.7 + 17.0);
    float f2 = smoothstep(1.7, 0.6, aa);                         // the small cell only where a pixel/vertex resolves it
    float3 n = n1 * float3(0.6, 0.6 / 4.0, 0.6 / 4.0) + n2 * float3(0.4, 0.4 / 1.7, 0.4 / 1.7) * f2 + float3(0.2 * (1.0 - f2), 0, 0);
    float a = aChurn * pow(saturate(thick), 0.8) * 2.0;
    return float3(a * (n.x - 0.5), a * n.yz);
}

// ---- 18/12 (owner on B10.17: "cow spots", no Kelvin V, no bow wave, the stern wash a puddle). Offline: wakeviz.py mode v4, README 6.
// Foam fixed to the hull, at pixel resolution (the 2 m history cannot hold a 1 m hull line): bow roll on the outer face of the bow
// ridge, stem cushion, thin hull line, stern quarter. 0..1 before the lace.
float wkNearFoam(int i, float2 p) {
    float L = wkB[i].x, B = wkB[i].y, sb = wkE[i].w, sw = wkF[i].x, wr = wkD[i].x;
    float2 F = wkA[i].zw, n = float2(F.y, -F.x), d = p - wkA[i].xy;
    float u = -dot(d, F), v = dot(d, n), av = abs(v);
    if (u < -0.1 * L || u > 1.1 * L || av > 2.0 * B + 0.35 * L) return 0.0;
    float out_ = max(av - wkHalfBeam(u, L, B), 0.0);
    float dr = av - (0.15 * B + 0.30 * u), rq = (dr - 0.25 * wr) / (0.8 * wr);   // v5: wider, longer, stronger roll (USS Cooper photo: a white mound)
    float roll = 1.25 * sb * exp(-rq * rq) * exp(-max(u, 0.0) / (0.2 * L)) * smoothstep(-0.01 * L, 0.005 * L, u);
    float su = (u + 0.01 * L) / (0.025 * L + 0.1 * B), sv = v / (0.45 * B);
    float stem = sb * exp(-su * su - sv * sv);
    float hull = 1.0 * sb * exp(-out_ / (0.5 + 0.06 * B)) * smoothstep(0.03 * L, 0.12 * L, u) * (1.0 - smoothstep(0.9 * L, 1.02 * L, u)) * (av > 0.3 * B ? 1.0 : 0.0);
    float qo = out_ / (0.15 * B + 0.3), qu = (u - 0.92 * L) / (0.08 * L);
    float quarter = 0.6 * sw * exp(-qo * qo - qu * qu);
    return saturate(max(max(roll, stem), max(hull, quarter)));
}

// Kelvin arms as the references show them: a thin broken foam line on the cusp (19.47 deg, tan = 0.3536) with its echelon crests, and
// v5 (18/12, kelvin_avon photo: the arms are echelon crests, foam only when they break): the cusp crests (k = 1.2247 k0) + a fine chop (3x)
// in a band along the arm (normal only, not in the VS) from Fr 0.10; the foam line from Fr 0.20, full at 0.40. Returns (foam, dh/dx, dh/dz) world.
float3 wkArm(int i, float2 p, float aa) {
    float L = wkB[i].x, k0 = wkB[i].w, Fr = wkB[i].z * rsqrt(9.81 * L);
    float x, y; float2 gx, gy; wkTrail(i, p, x, y, gx, gy);
    if (x <= 0.0 || x > wkF[i].w) return 0.0;
    float ay = abs(y), T = ay / x, dT = T - 0.3536;
    float wq = dT / (dT < 0.0 ? 0.12 : 0.04), lq = dT / 0.016;
    float win = exp(-wq * wq), lineW = exp(-lq * lq);
    float fx = smoothstep(0.05 * L, 0.2 * L, x) * exp(-x / (3.0 * L));
    float sp = smoothstep(0.10, 0.25, Fr), spf = smoothstep(0.20, 0.40, Fr);
    float kc = 1.2247 * k0, pc = kc * (x - ay * 0.7071);
    float dsh = 0.5 + 0.5 * cos(2.0 * pc + 0.7854);
    float foam = 0.6 * spf * fx * lineW * (0.4 + 0.6 * dsh * dsh);
    float c = sp * fx * win * (0.12 * exp(-(kc * aa) * (kc * aa)) * cos(pc) + 0.05 * exp(-9.0 * (kc * aa) * (kc * aa)) * cos(3.0 * pc + 1.3));
    float2 g = c * gx - c * 0.7071 * (y >= 0.0 ? 1.0 : -1.0) * gy;
    return float3(foam, g);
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

// soft lace: wide threshold band (no hard-edged cow spots), solid only in the core; thin foam is translucent; fades with the pixel size
float wkLace(float F, float n, float fp, float ex) {
    float Fe = pow(saturate(F), ex);
    float vis = smoothstep(n - 0.30, n + 0.10, Fe) * smoothstep(0.02, 0.15, F);
    float core = smoothstep(0.65, 1.0, F) * (0.75 + 0.25 * n);
    return max(vis * 0.9, core) * (0.55 + 0.45 * saturate(F * 1.5)) * (1.0 - 0.5 * smoothstep(1.5, 6.0, fp));
}
#endif
