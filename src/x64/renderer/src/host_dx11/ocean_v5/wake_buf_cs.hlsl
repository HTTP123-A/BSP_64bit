// wake_buf_cs.hlsl - wakebuf (19/12, ocean step 3): CS_WakeBuf fills the world-space wake buffer (wake_buf.hlsli) once per frame;
// CS_WakeBufCheck is the startup self-test (BSPCHECK wakebuf): (mode 0) the buffer read back through the PS's own reconstruction against
// the analytic per-ship loop (wkSumShips) at texel centres of every cascade, with the same aa; (mode 1) the PS read (wbSample) at a list
// of points, run once on a full fill and once on a culled fill (host compares bit for bit); (mode 2) a scan of the tile mask (every
// neighbour of a CORE tile written).
// Host (bsp_r4host_wake.inl): b3 = cbWake, t15 = trail maps (CS_WakeTrail ran for this upload), b4 = cbWakeBuf, s13 = linear clamp;
// CS_WakeBuf: u0 = the buffer (RWTexture2DArray, 6 N slices), u1 = the tile mask, Dispatch(S / 8, S / 8, N) = one group per tile;
// CS_WakeBufCheck: t16 = the buffer, t17 = the mask (SRVs), t18 = points (mode 1), u2 = RWStructuredBuffer<float4>, u3 = counters.
#include "wake_s2.hlsli"
SamplerState sWake : register(s13);   // linear clamp (wbSampleC)
#include "wake_buf.hlsli"
RWTexture2DArray<float4> wbOut : register(u0);
RWTexture2DArray<uint> wbMaskOut : register(u1);
RWStructuredBuffer<float4> wbChk : register(u2);
RWByteAddressBuffer wbCnt : register(u3);
StructuredBuffer<float4> wbPts : register(t18);
groupshared uint gsBits[9];

// one thread per texel of cascade z: the per-ship loop of the sea PS (wkSumShips) with the bake aa of the cascade, but the sharp
// near-foam and arm lines kept as parts of the DOMINANT ship (largest roll / hull line, largest arm foam) so the PS draws them from
// interpolated linear coordinates. A ship whose circle covers the texel but has no line here still lends its coordinates (key -0.5), so
// the bilinear read between a texel with the line and one without stays within one ship's coordinates.
// wakebuf v2: one group per 8 x 8 tile; the tile's texels are computed and stored only when it or a neighbour is CORE (wbTileBits),
// its mask byte always (WRITTEN + its own bits). Dispatch(S / 8, S / 8, N) is exact: no thread leaves before the barrier.
[numthreads(8, 8, 1)]
void CS_WakeBuf(uint3 id : SV_DispatchThreadID, uint3 gid : SV_GroupID, uint gi : SV_GroupIndex) {
    int c = (int)id.z;
    if (gi < 9u) gsBits[gi] = wbTileBits(c, int2(gid.xy) + int2((int)(gi % 3u) - 1, (int)(gi / 3u) - 1));
    GroupMemoryBarrierWithGroupSync();
    bool wr = false; [unroll] for (int nk = 0; nk < 9; nk++) wr = wr || (gsBits[nk] & WB_M_CORE) != 0u;
#ifdef WAKEBUF_PLANT_NODILATE
    wr = (gsBits[4] & WB_M_CORE) != 0u;   // fault proof: only the core tile itself (the border taps of a core tile read stale texels)
#endif
    if (gi == 0u) wbMaskOut[uint3(gid.xy, (uint)c)] = gsBits[4] | (wr ? WB_M_WRITTEN : 0u);
    if (!wr) return;
    float2 p = wbC[c].xy + (float2(id.xy) + 0.5) * wbC[c].z;
    float aa = wbAa[c];
    float4 k0 = float4(0.0, 0.0, 0.0, 0.2), k1 = 0.0, k2 = float4(0.0, 100.0, 0.0, 100.0), k3 = float4(1000.0, 1.0, 0.0, 0.0), k4 = 0.0, k5 = 0.0;
    [branch] if (wkHead.x > 0.5 && all(p >= wkBox.xy) && all(p <= wkBox.zw)) {
        float3 hs = 0.0, u3 = 0.0; float2 armS = 0.0, fw = 0.0; float hbMax = 0.2, rest = 0.0, nearKey = -1.0, armKey = -1.0, fwBest = 0.0;
        float thNear = 0.0, thArm = 0.0, thFw = 0.0;
        [loop] for (int wi = 0; wi < (int)wkHead.x; wi++) {
            float2 q0 = p - wkE[wi].xy;
            [branch] if (dot(q0, q0) < wkE[wi].z) {
                float tx, ty, tage; float2 tgx, tgy, ttg; wkTrailA(wi, p, tx, ty, tgx, tgy, tage, ttg);
                hs += wkShipT(wi, p, aa, tx, ty, tgx, tgy);
                float Ar, qR, Ah, qH, rs;
                bool inN = wkNearParts(wi, p, Ar, qR, Ah, qH, rs);
                rest = max(rest, rs);
                float nk = inN ? max(wkNearEval(Ar, qR, 0.0, 100.0, 0.0), wkNearEval(0.0, 100.0, Ah, qH, 0.0)) : -0.5;
                if (nk > nearKey) { nearKey = nk; k2 = float4(Ar, qR, Ah, qH); thNear = wkAngle(wkA[wi].zw); }
                float Aa, dm, wl0;
                bool inA = wkArmParts(wi, tx, ty, Aa, dm, wl0);
                float ak = inA ? wkArmFoam(Aa, dm, wl0, aa) : (tx > 0.0 ? -0.5 : -1.0);
                if (ak > armKey) { armKey = ak; k1.w = Aa; k3.xy = float2(dm, wl0); thArm = wkAngle(ttg); }
                armS += wkArmT(wi, p, aa, tx, ty, tgx, tgy).yz;
                hbMax = max(hbMax, wkC[wi].z);
                float3 uf = wkFlow(wi, tx, ty, tage, ttg); if (uf.z > u3.z) u3 = uf;
                float2 fo = wkFarWashT(wi, tx, ty, tage); fw = max(fw, fo);
                if (fo.x > fwBest) { fwBest = fo.x; thFw = wkAngle(ttg); }
            }
        }
        hs.x = clamp(hs.x, -1.5, 4.5);   // as wkSumShips
        k0 = float4(hs, hbMax); k1.xyz = float3(armS, rest); k3.zw = u3.xy; k4 = float4(fw, 0.0, 0.0); k5 = float4(thNear, thArm, thFw, 0.0);
    }
    uint b = (uint)c * WB_SLICES;
    wbOut[uint3(id.xy, b)] = k0; wbOut[uint3(id.xy, b + 1)] = k1; wbOut[uint3(id.xy, b + 2)] = k2;
    wbOut[uint3(id.xy, b + 3)] = k3; wbOut[uint3(id.xy, b + 4)] = k4; wbOut[uint3(id.xy, b + 5)] = k5;
}

// self-test (BSPCHECK wakebuf), wbTest.y = mode:
// 0: point k (k < wbTest.x <= 64) round ship 0 (the host's synthetic ship), snapped to a texel centre of cascade c (points 0-39:
//    cascade 0, 40-55: 1, 56-63: 2): [2k] = the analytic loop (wkSumShips), [2k + 1] = the buffer through wbSampleC, both with the bake
//    aa: (hs.x, near foam, arm foam, |arm slope|). Cascades the host did not fill (c >= N) give zeros on both sides.
// 1: the sea PS's read wbSample at point k = wbPts[k] (xy, aa in z), k < wbTest.x <= 256: [3k] hs, hbMax, [3k + 1] armF, nearF,
//    [3k + 2] U, fw. The host runs it on a full fill and on a culled fill (+ the buffer cleared to NaN): every point must be bit-equal.
// 2: tile k of all (S / 8)^2 N: its mask byte must be this frame's (wbTileBits, + WRITTEN) and every neighbour of a CORE tile WRITTEN.
//    Counters (u3): +0 broken neighbours, +4 stale / wrong mask bytes, +8 CORE tiles, +12 WRITTEN tiles.
[numthreads(64, 1, 1)]
void CS_WakeBufCheck(uint3 id : SV_DispatchThreadID) {
    int k = (int)id.x;
    [branch] if (wbTest.y > 1.5) {
        int nT = (int)wbHead.x / 8, c = k / (nT * nT), r = k - c * nT * nT; int2 T = int2(r % nT, r / nT);
        if (c >= (int)wbHead.y) return;
        uint b = tWakeMask.Load(int4(T, c, 0)), w = wbTileBits(c, T);
        if ((b & ~WB_M_WRITTEN) != w || ((w & WB_M_CORE) != 0u && (b & WB_M_WRITTEN) == 0u)) wbCnt.InterlockedAdd(4, 1u);
        if (b & WB_M_CORE) {
            wbCnt.InterlockedAdd(8, 1u);
            [loop] for (int j = 0; j < 9; j++) {
                int2 U = T + int2(j % 3 - 1, j / 3 - 1);
                if (all(U >= 0) && all(U < nT) && (tWakeMask.Load(int4(U, c, 0)) & WB_M_WRITTEN) == 0u) wbCnt.InterlockedAdd(0, 1u);
            }
        }
        if (b & WB_M_WRITTEN) wbCnt.InterlockedAdd(12, 1u);
        return;
    }
    [branch] if (wbTest.y > 0.5) {
        if (k >= (int)wbTest.x || k >= 256) return;
        float4 P = wbPts[k]; WkSum q = wbSample(P.xy, P.z);
        wbChk[3 * k] = float4(q.hs, q.hbMax); wbChk[3 * k + 1] = float4(q.armF, q.nearF); wbChk[3 * k + 2] = float4(q.U, q.fw);
        return;
    }
    if (k >= (int)wbTest.x || k >= 64) return;
    int N = (int)wbHead.y, c = k < 40 ? 0 : (k < 56 ? 1 : 2);
    float4 ref = 0.0, buf = 0.0;
    [branch] if (c < N && wkHead.x > 0.5) {
        float L = wkB[0].x, B = wkB[0].y; float2 F = wkA[0].zw, n = float2(F.y, -F.x);
        float u = (-0.1 * L + (float)(k % 8) * 0.2 * L) * exp2((float)c), v = ((float)((k / 8) % 5) - 2.0) * 0.6 * B + 0.15 * B;
        v *= c == 0 ? 1.0 : (c == 1 ? 3.0 : 9.0);
        float2 p = wkA[0].xy - F * u + n * v;
        float S = wbHead.x, t = wbC[c].z;
        float2 f = clamp(floor((p - wbC[c].xy) / t), wbHead.w + 1.0, S - wbHead.w - 2.0);
        p = wbC[c].xy + (f + 0.5) * t;
        float aa = wbAa[c];
        WkSum r = wkSumShips(p, aa, true), q = wbSampleC(c, p, aa);
        ref = float4(r.hs.x, r.nearF, r.armF.x, length(r.armF.yz));
        buf = float4(q.hs.x, q.nearF, q.armF.x, length(q.armF.yz));
    }
    wbChk[2 * k] = ref; wbChk[2 * k + 1] = buf;
}
