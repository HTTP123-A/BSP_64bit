// wake_trail_cs.hlsl - v9b (Lenovo B10.49): the trail map of every ship. One thread per texel of a 128 x 128 grid over the ship's footprint
// (wkM, slice = ship): the exact walk along the sailed path (wkTrailPath: 31 pieces) once here instead of per pixel and vertex. Out: x (metres
// behind the bow along the path), y (metres from the path toward n), age (s). Run by bsp_r4host_wake.inl after every cbWake upload.
// Not beside the path: ahead of the bow / past the last anchor = the straight continuation (continuous, so the bilinear read stays right
// at the bow line); a gap of the sweep (deep inside a very tight turn) = x -1e4 (no wake there, as the exact walk).
#include "wake_s2.hlsli"
RWTexture2DArray<float4> wkTrailOut : register(u0);

[numthreads(8, 8, 1)]
void CS_WakeTrail(uint3 id : SV_DispatchThreadID) {
    int i = (int)id.z;
    if (i >= (int)wkHead.x || id.x >= WAKE_TRAIL_N || id.y >= WAKE_TRAIL_N) return;
    float2 p = wkM[i].xy + float2(id.xy) * wkM[i].z;
    float x, y, age; float2 gx, gy, tg; wkTrailPath(i, p, x, y, gx, gy, age, tg);
    if (x < 0.0) {
        int b = i * WAKE_PTS, n = (int)wkH[i].w;
        float4 A = wkP[b], E = wkP[b + max(n - 1, 0)]; float V = max(wkB[i].z, 1.0);
        float2 dA = p - A.xy, dE = p - E.xy;
        if (dot(dA, A.zw) > 0.0) { x = -dot(dA, A.zw); y = dot(dA, float2(A.w, -A.z)); age = wkQ[b].y + x / V; }   // ahead of the bow
        else if (n > 1 && dot(dE, E.zw) < 0.0) { float4 Q = wkQ[b + n - 1]; x = Q.x - dot(dE, E.zw); y = dot(dE, float2(E.w, -E.z)); age = Q.y + (x - Q.x) / V; }
        else { x = -1e4; y = 0.0; age = 0.0; }
    }
    wkTrailOut[uint3(id.xy, i)] = float4(x, y, age, 0.0);
}
