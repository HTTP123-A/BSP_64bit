// birds.hlsl - the birds of island life (J8, docs/proposals/visual_realism_1222.md): one instanced draw, no vertex buffer, no texture.
// The mesh (17 triangles: body, tail, two wings in two parts each) is in this file; the wings turn at the shoulder and the wrist by the flap angle.
// Instances: StructuredBuffer of island::Bird (island_life_packet.h) at VS t0. Constants: cbBirds at b0 (bsp_r4host_birds.inl).
// Drawn right after the sea draw into the scene target, depth test with the game's compare, opaque, both faces.
cbuffer cbBirds : register(b0) {
    float4 bVp[4];      // the sea draw's cViewProjMat as its VS reads it: clip.x = dot(world, bVp[0]) ...
    float4 bEye;        // xyz eye; w = smallest span on screen (pixels)
    float4 bSun;        // xyz direction to the sun; w = 2 / viewport height (pixels -> clip)
    float4 bSunCol;     // rgb sun colour of the scene (c44)
    float4 bHaze;       // rgb horizon colour (c37 of the sea PS); w = 1 / haze distance (m)
    float4 bFix;        // xy = the half-pixel move of the game's VS (g_fix.xy); z = ambient share; w unused
};
struct Bird { float4 a; float4 b; };   // a: x y z yaw; b: flap bank span kind (asuint)
StructuredBuffer<Bird> gBirds : register(t0);

// model: span 1, forward +z, right +x, up +y; w = part (0 body / tail, 1 inner wing, 2 outer wing), sign of x = side
static const uint kVerts = 51;
static const float4 kMesh[51] = {
    // body: nose N, tail T, sides L / R, back U, belly D (8 triangles)
    float4(0, 0, 0.30, 0), float4(0, 0.035, 0.02, 0), float4(0.04, 0, 0, 0),
    float4(0, 0, 0.30, 0), float4(-0.04, 0, 0, 0), float4(0, 0.035, 0.02, 0),
    float4(0, 0, 0.30, 0), float4(0.04, 0, 0, 0), float4(0, -0.03, 0.02, 0),
    float4(0, 0, 0.30, 0), float4(0, -0.03, 0.02, 0), float4(-0.04, 0, 0, 0),
    float4(0, 0.01, -0.30, 0), float4(0.04, 0, 0, 0), float4(0, 0.035, 0.02, 0),
    float4(0, 0.01, -0.30, 0), float4(0, 0.035, 0.02, 0), float4(-0.04, 0, 0, 0),
    float4(0, 0.01, -0.30, 0), float4(0, -0.03, 0.02, 0), float4(0.04, 0, 0, 0),
    float4(0, 0.01, -0.30, 0), float4(-0.04, 0, 0, 0), float4(0, -0.03, 0.02, 0),
    // tail (forked for frigatebirds by the VS)
    float4(0, 0.01, -0.28, 0), float4(-0.07, 0.01, -0.42, 0), float4(0.07, 0.01, -0.42, 0),
    // right wing: inner (shoulder x 0.04 .. wrist x 0.24), outer (wrist .. tip)
    float4(0.04, 0, 0.08, 1), float4(0.24, 0, 0.07, 1), float4(0.04, 0, -0.06, 1),
    float4(0.24, 0, 0.07, 1), float4(0.24, 0, -0.08, 1), float4(0.04, 0, -0.06, 1),
    float4(0.24, 0, 0.07, 2), float4(0.46, 0, 0.0, 2), float4(0.24, 0, -0.08, 2),
    float4(0.46, 0, 0.0, 2), float4(0.50, 0, -0.10, 2), float4(0.24, 0, -0.08, 2),
    // left wing
    float4(-0.04, 0, 0.08, 1), float4(-0.04, 0, -0.06, 1), float4(-0.24, 0, 0.07, 1),
    float4(-0.24, 0, 0.07, 1), float4(-0.04, 0, -0.06, 1), float4(-0.24, 0, -0.08, 1),
    float4(-0.24, 0, 0.07, 2), float4(-0.24, 0, -0.08, 2), float4(-0.46, 0, 0.0, 2),
    float4(-0.46, 0, 0.0, 2), float4(-0.24, 0, -0.08, 2), float4(-0.50, 0, -0.10, 2),
};
struct VOut { float4 pos : SV_Position; float3 col : COLOR0; float3 nrm : NORMAL0; float dist : TEXCOORD0; };

float2 rot(float2 v, float a) { float c = cos(a), s = sin(a); return float2(c * v.x - s * v.y, s * v.x + c * v.y); }

VOut VS_Birds(uint vid : SV_VertexID, uint iid : SV_InstanceID) {
    Bird b = gBirds[iid];
    float4 m = kMesh[vid];
    const uint kind = asuint(b.b.w);
    float side = m.x < 0 ? -1.0 : 1.0;
    float3 p = m.xyz, n = float3(0, 1, 0);
    if (vid < 24) n = normalize(float3(m.x * 4.0, m.y * 6.0 + 0.01, 0.2 * m.z));
    if (kind == 1 && vid >= 24 && vid < 27) p.z -= 0.12 * step(0.01, abs(m.x));     // frigatebird: long forked tail
    if (m.w > 0.5) {   // wing: wrist then shoulder, in the plane across the body (|x| out, y up)
        float flap = b.b.x;
        float2 q = float2(abs(m.x) - 0.04, m.y), nq = float2(0, 1);
        if (m.w > 1.5) { float2 e = float2(0.20, 0); q = e + rot(q - e, 0.6 * flap); nq = rot(nq, 0.6 * flap); }
        q = rot(q, flap); nq = rot(nq, flap);
        if (m.w > 0.5 && m.w < 1.5 && abs(m.x) > 0.2) nq = rot(float2(0, 1), flap * 1.3);   // wrist vertices of the inner part: between the two normals
        p.x = side * (0.04 + q.x); p.y = q.y; n = float3(side * nq.x, nq.y, 0);
    }
    // span, bank (about +z), heading (about +y), place
    float span = b.b.z;
    float3 c = b.a.xyz;
    float d = length(c - bEye.xyz);
    float clipW = abs(dot(float4(c, 1), bVp[3]));
    float p11 = length(bVp[1].xyz);
    float least = bEye.w * bSun.w * clipW / max(p11, 1e-4);   // world span that covers bEye.w pixels at this distance
    span = max(span, least);
    p *= span;
    p.xy = rot(p.xy, -b.b.y); n.xy = rot(n.xy, -b.b.y);
    float cy = cos(b.a.w), sy = sin(b.a.w);
    float3 w = float3(cy * p.x + sy * p.z, p.y, -sy * p.x + cy * p.z) + c;
    float3 nw = float3(cy * n.x + sy * n.z, n.y, -sy * n.x + cy * n.z);
    // colours: terns / boobies white with grey upper wings and dark tips; frigatebirds black-brown
    float3 col;
    if (kind == 1) col = float3(0.035, 0.032, 0.03);
    else if (m.w < 0.5) col = float3(0.80, 0.80, 0.78);
    else col = m.w > 1.5 && abs(m.x) > 0.40 ? float3(0.08, 0.08, 0.08) : float3(0.42, 0.42, 0.40);
    VOut o;
    o.pos = float4(dot(float4(w, 1), bVp[0]), dot(float4(w, 1), bVp[1]), dot(float4(w, 1), bVp[2]), dot(float4(w, 1), bVp[3]));
    o.pos.xy += bFix.xy * o.pos.w;
    o.col = col; o.nrm = nw; o.dist = d;
    return o;
}
float4 PS_Birds(VOut i, bool front : SV_IsFrontFace) : SV_Target {
    float3 n = normalize(i.nrm);
    float nl = abs(dot(n, normalize(bSun.xyz)));                              // thin wings: lit from either side
    float3 lit = i.col * (bSunCol.rgb * (bFix.z + (1.0 - bFix.z) * nl) + bHaze.rgb * 0.25);
    float haze = 1.0 - exp(-i.dist * bHaze.w);
    return float4(lerp(lit, bHaze.rgb, saturate(haze)), 1.0);
}
