// rt_shade.hlsl - the Windows (DXR 1.1, rt_dxr.cpp) port of rt_shade.comp MODE 1: one inline ray-query compute pass a frame over the depth
// (a R32_FLOAT copy of the D3D11 depth buffer made by rt_dxr_cs.hlsl CS_Depth) -> r32f sun shadow mask (1 lit .. 0 shadow).
// Line by line the same as rt_shade.comp MODE 1 (soft cone samples with the same pcg hash, depth normal, bias, q.w = 2 debug distance,
// q.w = 3 object motion). MODE 2 (reflections) is not ported: rtvk::init returns OFF for REFLECTIONS on Windows.
//   dxc -T cs_6_5 -E main -DMODE=1 -O3 -Vn g_rtShadowDxil -Fh rt_shadow_dxil.h rt_shade.hlsl   (renderer/build.py)
// Bindings (rt_dxr.cpp root signature): b0 = the 128-byte PC block as 32 root constants, t0 = TLAS (root SRV), t1 = InstInfo (root SRV),
// table 1 = t2 depth / u0 mask / u1 motion (per frame slot), table 2 = 64 alpha textures (space1) + raw index / uv buffers (space2), s0 static.
#ifndef MODE
#define MODE 1
#endif
#if MODE != 1
#error rt_shade.hlsl: only MODE 1 (shadows) is ported to DXR
#endif

RaytracingAccelerationStructure tlas : register(t0);
// rt_dxr.cpp InstInfo (80 bytes): ib / uvb = indices into bufs[] of the alpha mesh's index / uv buffer (instead of Vulkan device
// addresses), vb unused (reflections), tex: 0 opaque, n = alphaTex[n - 1]; prev: last frame's 3x4 rows (column-vector transform)
struct InstInfo { uint ib; uint uvb; uint vb; uint rgba; uint tex; uint pad0; uint pad1; uint pad2; float4 prev[3]; };
StructuredBuffer<InstInfo> inst : register(t1);
Texture2D<float> depthTex : register(t2);
RWTexture2D<float> outImg : register(u0);
RWTexture2D<float4> motionImg : register(u1);   // q.w = 3: last frame's world position of the surface minus this one
Texture2D<float> alphaTex[64] : register(t0, space1);   // R8_UNORM copies of the game's alpha-tested textures (alpha in .r)
ByteAddressBuffer bufs[] : register(t0, space2);
SamplerState alphaSmp : register(s0);                   // linear, wrap, LOD 0 (as rt_vk.cpp's alphaSampler)

// Matrix convention: rt_vk.h Frame::invViewProj is column-major memory for column vectors (GLSL mat4). HLSL column_major (the default,
// stated here) puts each 16-byte register = one column, so the same 64 bytes give the same matrix and mul(invVP, v) == GLSL invVP * v.
// Do not compile with -Zpr.
cbuffer PC : register(b0) {
    column_major float4x4 invVP;   // D3D NDC (z 0..1, y up) -> world
    float4 cam;                    // xyz camera, w = 1: invVP gives positions relative to the camera (0: world)
    float4 sun;                    // xyz towards the sun, w = cos(cone half angle) for soft samples
    int4 p;                        // x rays, y frame, z width, w height
    float4 q;                      // x water height, y bias (m), z bias per m of distance, w 2 = debug distance, 3 = + object motion
};

// alpha-tested (non-opaque) candidate: interpolate the UV, the texture's alpha decides (the game's alpha test is ~0.5)
bool alphaHit(uint id, uint prim, float2 b) {
    InstInfo ii = inst[id];
    if (ii.tex == 0u) return true;
    ByteAddressBuffer ib = bufs[NonUniformResourceIndex(ii.ib)];
    ByteAddressBuffer ub = bufs[NonUniformResourceIndex(ii.uvb)];
    uint3 t = ib.Load3(prim * 12u);
    float2 uv = asfloat(ub.Load2(t.x * 8u)) * (1.0 - b.x - b.y) + asfloat(ub.Load2(t.y * 8u)) * b.x + asfloat(ub.Load2(t.z * 8u)) * b.y;
    return alphaTex[NonUniformResourceIndex(ii.tex - 1u)].SampleLevel(alphaSmp, uv, 0.0) >= 0.5;
}

uint pcg(uint v) { uint s = v * 747796405u + 2891336453u; uint w = ((s >> ((s >> 28u) + 4u)) ^ s) * 277803737u; return (w >> 22u) ^ w; }
// sample i of this frame: the R2 low-discrepancy sequence (steps 1/g, 1/g^2 as 0.32 fixed point; uint wrap = exact mod 1) running on over the
// frames, shifted by a fixed hash per pixel. The mean over a few frames is nearly constant, so the temporal filter gets no white noise.
float2 rnd2(uint2 px, uint i) {
    uint hx = pcg(px.x + pcg(px.y)), hy = pcg(hx), k = uint(p.y) * uint(max(p.x, 1)) + i;
    return float2((uint2(hx, hy) + k * uint2(3242174889u, 2447445414u)) >> 8u) / 16777216.0;
}
float3 coneDir(float3 d, float cosMax, float2 u) {
    float c = lerp(1.0, cosMax, u.x), s = sqrt(max(0.0, 1.0 - c * c)), ph = 6.2831853 * u.y;
    float3 t = normalize(abs(d.y) < 0.99 ? cross(d, float3(0, 1, 0)) : cross(d, float3(1, 0, 0))), b = cross(d, t);
    return normalize(t * (cos(ph) * s) + b * (sin(ph) * s) + d * c);
}
static float g_hitT;   // debug (q.w = 2): distance to the blocker
bool occluded(float3 o, float3 d) {
    RayQuery<RAY_FLAG_SKIP_PROCEDURAL_PRIMITIVES> rq;
    RayDesc r; r.Origin = o; r.TMin = 0.0; r.Direction = d; r.TMax = 1.0e5;
    rq.TraceRayInline(tlas, RAY_FLAG_ACCEPT_FIRST_HIT_AND_END_SEARCH | RAY_FLAG_SKIP_CLOSEST_HIT_SHADER, 0xFF, r);
    while (rq.Proceed()) {   // only non-opaque (alpha-tested) geometry gets here; opaque triangles commit by themselves
        if (rq.CandidateType() == CANDIDATE_NON_OPAQUE_TRIANGLE && alphaHit(rq.CandidateInstanceID(), rq.CandidatePrimitiveIndex(), rq.CandidateTriangleBarycentrics()))
            rq.CommitNonOpaqueTriangleHit();
    }
    bool hit = rq.CommittedStatus() != COMMITTED_NOTHING;
    g_hitT = hit ? rq.CommittedRayT() : 1.0e5;
    return hit;
}
float3 worldAt(int2 px, float z) {
    float2 uv = (float2(px) + 0.5) / float2(p.zw);
    float4 w = mul(invVP, float4(uv.x * 2.0 - 1.0, 1.0 - uv.y * 2.0, z, 1.0));   // == GLSL invVP * v (see the cbuffer)
    return w.xyz / w.w + cam.xyz * cam.w;
}
float depthAt(int2 px) { return depthTex.Load(int3(px, 0)); }

[numthreads(8, 8, 1)]
void main(uint3 gid : SV_DispatchThreadID) {
    int2 px = int2(gid.xy);
    if (px.x >= p.z || px.y >= p.w) return;
    float z = depthAt(px);
    if (z >= 1.0) { outImg[px] = 1.0; return; }
    float3 wp = worldAt(px, z);
    // normal from the depth buffer (the neighbour with the smaller step on each axis, so edges do not tilt it); the ray starts off the
    // surface along that normal by bias + bias per m of distance (D24 depth at 3 km is good to ~0.5 m; meshes of other LODs than the drawn one)
    int2 sz = p.zw - 1;
    int2 pxr = min(px + int2(1, 0), sz), pxl = max(px - int2(1, 0), int2(0, 0)), pxd = min(px + int2(0, 1), sz), pxu = max(px - int2(0, 1), int2(0, 0));
    float3 wr = worldAt(pxr, depthAt(pxr)), wl = worldAt(pxl, depthAt(pxl));
    float3 wd = worldAt(pxd, depthAt(pxd)), wu = worldAt(pxu, depthAt(pxu));
    float3 dx = distance(wr, wp) < distance(wl, wp) ? wr - wp : wp - wl, dy = distance(wd, wp) < distance(wu, wp) ? wd - wp : wp - wu;
    float3 nrm = cross(dy, dx); float nl = length(nrm);
    float3 toCam = normalize(cam.xyz - wp);
    nrm = nl > 1e-12 ? nrm / nl : toCam; if (dot(nrm, toCam) < 0.0) nrm = -nrm;
    // + what one pixel covers: a quarter of the surface step between neighbour pixels, up to 3x where the sun grazes (a facet of the traced mesh
    // a little above the drawn one then hides a whole strip), at most 1 m. ~1 cm at 50 m, so near shadows keep their contact.
    float foot = 0.25 * max(length(dx), length(dy)) * (3.0 - 2.0 * min(abs(dot(nrm, sun.xyz)), 1.0));
    float bias = q.y + distance(wp, cam.xyz) * q.z + min(foot, 1.0);
    // (no early "faces away from the sun" = shadow: the game's N.L does that, and depth normals on foliage are too noisy for it)
    float3 o = wp + nrm * bias + sun.xyz * (0.25 * bias);
    int n = max(p.x, 1); float lit = 0.0;
    for (int i = 0; i < n; i++) {
        float3 d = n == 1 ? sun.xyz : coneDir(sun.xyz, sun.w, rnd2(uint2(px), uint(i)));
        lit += occluded(o, d) ? 0.0 : 1.0;
    }
    // debug: distance to the blocker / 256 m, q.w = 2 only (q.w = 3 is motion; rt_shade.comp had q.w > 1.5 and showed the debug picture
    // with motion on: fixed there too, branch rtwin 23.12)
    if (q.w > 1.5 && q.w < 2.5) { occluded(o, sun.xyz); outImg[px] = min(g_hitT / 256.0, 1.0); return; }
    outImg[px] = lit / float(n);
    if (q.w > 2.5) {   // object motion: the instance under the pixel (a ray from the eye to just past the surface), its object-space hit
        float3 dv = wp - cam.xyz; float dl = length(dv);   // through last frame's transform
        RayQuery<RAY_FLAG_SKIP_PROCEDURAL_PRIMITIVES> rq;
        RayDesc r; r.Origin = cam.xyz; r.TMin = 0.0; r.Direction = dv / dl; r.TMax = dl * 1.01 + 0.5;
        rq.TraceRayInline(tlas, RAY_FLAG_SKIP_CLOSEST_HIT_SHADER, 0xFF, r);
        while (rq.Proceed()) {
            if (rq.CandidateType() == CANDIDATE_NON_OPAQUE_TRIANGLE && alphaHit(rq.CandidateInstanceID(), rq.CandidatePrimitiveIndex(), rq.CandidateTriangleBarycentrics()))
                rq.CommitNonOpaqueTriangleHit();
        }
        float4 mo = float4(0.0, 0.0, 0.0, 0.0);
        if (rq.CommittedStatus() == COMMITTED_TRIANGLE_HIT) {
            float t = rq.CommittedRayT();
            if (abs(t - dl) < max(0.5, dl * 0.01)) {   // the instance hit is the surface of this pixel (not a nearer one)
                float3 hw = cam.xyz + dv / dl * t; float3x4 w2o = rq.CommittedWorldToObject3x4();
                float4 ob = float4(mul(w2o, float4(hw, 1.0)), 1.0);
                InstInfo ii = inst[rq.CommittedInstanceID()];
                float3 prevW = float3(dot(ii.prev[0], ob), dot(ii.prev[1], ob), dot(ii.prev[2], ob));
                mo = float4(prevW - hw, 1.0);
            }
        }
        motionImg[px] = mo;
    }
}
