// wake_foam_cs.hlsl - S3 foam history of the ship wake (16/12). One camera-centred, world-aligned texture (RGBA8: r = thick foam,
// g = thin / breaking foam, b = slick = calm water left by the wash), ping-pong, run once per frame by bsp_r4host_wake.inl:
//   scroll by the snapped camera offset -> spread (D dt / texel^2 per channel) -> decay exp(-dt / tau) -> max with this frame's seeds.
// tau: thick 30 s, thin 3 s (18/12, was 8), slick 150 s, divided by (1 + Hs/2) / (1 + Hs/3) by the host (rough sea = foam goes faster).
// Seeds = foam_seed() of the offline study (README of MOD\agents\claude1\wake_viz_1612): bow cushion, side band (v12: no bow ridge), quarter,
// stern wash, the outer band of a turn; thin foam where the wake slope breaks (|grad h| 0.28 .. 0.45, 17/12: thin Kelvin lines). Stored with a dither so the slow
// decay (0.9993 a frame) does not stall in 8 bits.
// V6 (22/12, visual_realism_1222.md J6): shell splashes (OP_SPLASH_FOAM of clean/own/fx/splash_foam.cpp) leave a white disc in this history,
// which then scrolls, spreads and decays like the wake foam. Seeds of this run in cbSplash (b5, host wakeh::splashPrep), in texels of THIS run's
// origin (the output texel p covers [p, p + 1)). Cost: no seed = spHead.x 0 = one uniform branch per thread, nothing else; with seeds one
// group test per seed against its 8 x 8 tile (groupshared list), then each texel loops only over the seeds that touch its tile.
#include "wake_s2.hlsli"
Texture2D<float4> wkPrev : register(t0);
RWTexture2D<float4> wkOut : register(u0);
#define SPLASH_MAX 32   // = splash::kMaxSeeds (renderer/src/host_dx11/splash_foam_packet.h) = fx::splash_foam::kMostSeedsPerUpdate
cbuffer cbSplash : register(b5) {
    float4 spHead;                // x = seeds this run (0 = none), y = texel size (m), zw = unused
    float4 spSeed[SPLASH_MAX];    // xy = centre (texels of this run's history), z = radius (texels), w = strength 0..1
};
groupshared uint gsSpN;
groupshared uint gsSpI[SPLASH_MAX];
float spEdge(float r) { return max(0.4 * r, 0.75); }   // soft rim: 40 % of the radius, at least 0.75 texel (1.5 m)

float3 wkSeed(int i, float2 p) {
    float L = wkB[i].x, B = wkB[i].y, V = wkB[i].z;
    float2 F = wkA[i].zw, n = float2(F.y, -F.x), d = p - wkA[i].xy;
    float u = -dot(d, F), v = dot(d, n), av = abs(v);
    if (u < -0.2 * L || u > 2.7 * L || av > 1.1 * L + 2.0 * B) return 0.0;
    float sb = wkE[i].w, sw = wkF[i].x, pl = wkF[i].y, tf = wkD[i].z, wr = wkD[i].x;
    float hbw = wkHalfBeam(u, L, B), out_ = max(av - hbw, 0.0);
    [branch] if (u < 1.2 * L && av < 2.5 * B + 0.4 * L) {
        float bu = (u - 0.06 * L) / (0.04 * L + 0.25 * B), bv = v / (0.6 * B);
        float cushion = 0.75 * sb * exp(-bu * bu - bv * bv) * smoothstep(0.02 * L, 0.05 * L, u);          // bow cushion (25/12: from the stem aft, none ahead of the ship)
        float so = 0.12 * B + 0.3;
        float side = sb * 0.7 * exp(-(out_ * out_) / (so * so)) * smoothstep(0.02 * L, 0.07 * L, u) * (1.0 - smoothstep(0.45 * L, 0.75 * L, u));
        float sq = 0.15 * B + 0.3, uq = (u - 0.88 * L) / (0.1 * L);
        float quarter = 0.5 * sw * exp(-(out_ * out_) / (sq * sq) - uq * uq);
        // turning: the outer side (away from the turn, -sign(Rs) n) gets a thicker band and the skid of the stern
        float outer = (wkD[i].y != 0.0 && (v >= 0.0 ? 1.0 : -1.0) != (wkD[i].y > 0.0 ? 1.0 : -1.0)) ? 1.0 : 0.0;
        side *= outer > 0.5 ? 1.0 + 1.5 * tf : 1.0 - 0.6 * tf;
        // v11 (references: a broad foam fan outside a hard turn): the hull turns about its pivot point (~0.3 L from the bow) at a drift angle
        // beta ~ 0.3 L / R = 0.15 turn, so the after body sweeps outward by beta (u - 0.3 L): the skid band is that wide
        float sk = 0.25 * B + 0.5 + min(0.15 * tf, 0.25) * max(u - 0.3 * L, 0.0);
        float skid = tf * sw * exp(-(out_ * out_) / (sk * sk)) * smoothstep(0.25 * L, 0.5 * L, u) * (1.0 - smoothstep(0.95 * L, 1.1 * L, u)) * outer;
        float vw = v / (0.35 * B * (1.0 + 0.5 * pl));   // v12: the propeller race ~ the beam wide (was 0.6 B (1 + pl): up to 2.4 B)
        float wash = sw * (1.0 + 0.8 * pl) * smoothstep(0.9 * L, 1.0 * L, u) * (1.0 - smoothstep(1.06 * L, 1.15 * L, u)) * exp(-vw * vw);   // v12: Gaussian edge (the 4th power cut a hard rim into the history)
        // 18/12 (owner: "cow spots"): bow cushion, ridge and side move with the ship; kept 30 s they painted a filled band on both
        // sides. Long-lived (r) = the propeller wash, the stern quarter and the turn skid only; bow / ridge / side = breaking foam (g, 3 s)
        // v12 (render_replay B10.63: a carpet ~2.5 B wide from bow to stern): the history keeps only what stays where it was laid, the stem
        // cushion and the white line at the hull side (within ~0.25 B). The bow-wave crest (ridge) moves outward with the ship: kept here 3 s
        // it painted parallel stripes out to ~1 B that filled into a sheet; it is drawn per pixel from the ship (wkNearFoam roll) instead
        float brk = saturate(max(cushion, side)) * exp(-pow(max(out_ - 0.15 * B, 0.0) / (0.12 * B), 2.0));
        float thick = saturate(max(0.5 * quarter, max(skid, wash)));
        float slick = max(thick, saturate(wash * 1.2));
        // thin foam from the slope of the wake (only behind the bow and within 2.6 L), the near field + Kelvin of this ship
        // v8 (owner on B10.42: a beige stain much wider than the beam): only within 0.6 B of the hull side; the arms get their foam line
        // from wkArm (on the crest only), not from this slope test
        float nearEnv = exp(-pow(max(out_ - 0.15 * B, 0.0) / (0.1 * B), 2.0));   // v12: within ~0.25 B (was 0.6 B)
        float thin = 0.0;
        [branch] if (u > 0.05 * L && V > 2.0) {
            float3 hs = wkShip(i, p, wkMap.z * 0.6);
            thin = smoothstep(0.28, 0.45, length(hs.yz)) * smoothstep(2.0, 6.0, V) * smoothstep(0.05 * L, 0.25 * L, u) * 0.7 * nearEnv;
        }
        return float3(thick, max(thin, 0.8 * brk), slick);
    }
    return 0.0;   // v8: no slope foam away from the hull (was: Kelvin slope > 0.28 out to 2.6 L = the wide stain); the arms draw their own crest foam
}

[numthreads(8, 8, 1)]
void CS_WakeFoam(uint3 id : SV_DispatchThreadID, uint3 gid : SV_GroupID, uint gi : SV_GroupIndex) {
    int N = (int)wkDecay.w;
    int2 p = int2(id.xy);
    const uint ns = min((uint)spHead.x, (uint)SPLASH_MAX);   // V6: splash seeds of this run, never more than the cbuffer holds
    [branch] if (ns > 0) {   // early-out: uniform (cbuffer), no splash = no cull, no barrier
        if (gi == 0) gsSpN = 0;
        GroupMemoryBarrierWithGroupSync();
        if (gi < ns) {   // thread gi tests seed gi against this group's 8 x 8 tile
            float4 s = spSeed[gi];
            float2 lo = float2(gid.xy * 8), d = max(max(lo - s.xy, s.xy - (lo + 8.0)), 0.0);
            float reach = s.z + 0.5 * spEdge(s.z);
            if (s.w > 0.0 && dot(d, d) < reach * reach) { uint k; InterlockedAdd(gsSpN, 1u, k); gsSpI[k] = gi; }
        }
        GroupMemoryBarrierWithGroupSync();
    }
    if (p.x >= N || p.y >= N) return;
    int2 s = p + int2(wkMap2.xy);                                    // the same water in the previous texture
    float3 c = 0.0, nb = 0.0; float ang = 0.0;
    if (all(s >= 1) && all(s < N - 1)) {
        float4 pv = wkPrev.Load(int3(s, 0));
        c = pv.rgb; ang = pv.a;                                      // v7: a = flow angle / pi of the ship that laid this foam (kept, not spread)
        nb = wkPrev.Load(int3(s + int2(1, 0), 0)).rgb + wkPrev.Load(int3(s - int2(1, 0), 0)).rgb
           + wkPrev.Load(int3(s + int2(0, 1), 0)).rgb + wkPrev.Load(int3(s - int2(0, 1), 0)).rgb;
        c += wkDiff.xyz * (nb - 4.0 * c);
        c *= wkDecay.xyz;
    }
    float2 w = wkMap.xy + (float2(p) + 0.5) * wkMap.z;               // texel (x, y) -> world (x, z): y grows with z
    // v7: seeds blend in over ~0.08 s (not max at once): a ship moving a fraction of a texel per frame no longer makes the fresh edge crawl
    const float ks = 1.0 - exp(-wkMap2.z / 0.08);
    float best = 0.0;
    float3 original = c;
    float clear = 0.0;
    [loop] for (int i = 0; i < (int)wkHead.x; i++) {
        float2 q0 = w - (wkA[i].xy - wkA[i].zw * (1.25 * wkB[i].x));
        float r = 1.7 * wkB[i].x + wkB[i].y;
        if (dot(q0, q0) > r * r) continue;
        // At the speed floor, fade the foam around this hull over two seconds.
        if (wkB[i].z <= 1.0) {
            float2 d = w - wkA[i].xy;
            float u = -dot(d, wkA[i].zw);
            float v = abs(dot(d, float2(wkA[i].w, -wkA[i].z)));
            float L = wkB[i].x, B = wkB[i].y;
            clear = max(clear, (1.0 - smoothstep(1.4*L, 1.7*L, abs(u-1.1*L))) *
                               (1.0 - smoothstep(B, B+0.25*L, v)));
            continue;
        }
        float3 sd = wkSeed(i, w);
        c = max(c, c + (sd - c) * ks);
        float m = max(sd.r, sd.g);
        if (m > 0.05 && m > best) { best = m; ang = frac(atan2(wkA[i].w, wkA[i].z) / WK_PI + 1.0); }   // fresh foam takes its ship's course
    }
    if (clear > 0.0) c -= min(c, original) * (1.0 - exp(-3.5 * wkMap2.z * clear));
    [branch] if (ns > 0) {   // V6: splash discs (max: a splash on old foam keeps the brighter of both), thick + breaking foam + a slick
        uint nt = min(gsSpN, ns);
        float2 tc = float2(p) + 0.5;
        [loop] for (uint k = 0; k < nt; k++) {
            float4 s = spSeed[gsSpI[k]];
            float e = spEdge(s.z), dd = length(tc - s.xy);
            float f = s.w * (1.0 - smoothstep(max(s.z - e, 0.0), s.z + 0.5 * e, dd)) * saturate(s.z * s.z);   // a disc smaller than a texel: less foam
            c = max(c, float3(f, f, 0.8 * f));
        }
    }
    float dz = (wkHash(float2(p) + wkMap2.w * float2(37.0, 71.0)) - 0.5) / 255.0;   // dithered rounding to 8 bits: no stall of the slow decay
    wkOut[p] = float4(saturate(c + dz), ang);
}
