// far_marks.hlsl - small discs that keep flak bursts and far planes visible (bsp_r4host_farmarks.inl; far_marks_packet.h). Compiled by
// renderer/build.py into far_marks_vs.h and far_marks_ps.h, which are kept in the source tree too: the Linux build (DXVK, no HLSL compiler) uses the
// same bytes. One instanced draw, no vertex buffer, no texture. A disc is a polygon, not a cut-out: MSAA smooths its edge.
// Light, fog and the HDR output are those of the game's flag0F3 shaders (registers of the main view's first draw), as flag_wave.h.
cbuffer cbFarMarks : register(b0) {
    float4 vp[4];       // the main view's cViewProjMat: clip.x = dot(world, vp[0]) ..
    float4 eye;         // xyz
    float4 fogA, fogB, fogSky, skyDir[4];
    float4 amb[6];      // ambient cube
    float4 hdr;         // y above 0.5: the target holds the encoded HDR colour
    float4 fix;         // xy = the half-pixel move of the game's VS; z = 1 with fog and light registers, else plain grey; w = width / height
};
struct Mark { float4 a; float4 b; };   // a: x y z size; b: least behind share kind (asuint)
StructuredBuffer<Mark> gMarks : register(t0);
static const uint kSides = 10;
struct VOut { float4 pos : SV_Position; float4 col : COLOR0; };         // col.a: 1 = a plane's solid disc; a burst: its strength, nothing at the rim

VOut VS_FarMarks(uint vid : SV_VertexID, uint iid : SV_InstanceID) {
    Mark m = gMarks[iid];
    VOut o;
    float3 v = m.a.xyz - eye.xyz;
    float dist = max(length(v), 1e-3);
    float4 wp = float4(m.a.xyz, 1);
    float clipW = dot(wp, vp[3]);
    float focal = length(vp[1].xyz) * 0.5;                                  // share of the height = metres * focal / clipW
    float body = m.a.w * focal / max(clipW, 1e-3);
    float least = m.b.x;
    const bool puff = asuint(m.b.w) == 1;
    const float room = saturate(2.0 - body / max(least, 1e-6)) * m.b.z;
    float size = puff ? least * 2.0 : least * room;                         // far_marks_packet.h discShare, puffDisc
    if (clipW <= 1.0 || room <= 0.0) { o.pos = float4(0, 0, -1, 1); o.col = 0; return o; }
    // the depth of a place a little behind; the disc itself stays on the line of sight
    float4 back = float4(m.a.xyz + v * (m.b.y / dist), 1);
    float backW = dot(back, vp[3]);
    float2 p = float2(dot(wp, vp[0]), dot(wp, vp[1])) / clipW;
    uint corner = vid % 3, side = vid / 3;
    if (corner != 0) {
        float turn = 6.2831853 * float(side + (corner == 2 ? 1 : 0)) / float(kSides);
        p += float2(cos(turn) / fix.w, sin(turn)) * size;                   // clip runs over 2, so the radius in clip units = the diameter as a share
    }
    p += fix.xy;
    o.pos = float4(p * backW, dot(back, vp[2]), backW);
    // colour: a dark body in the light of the scene, in the fog of its distance; not all of it, or the mark is lost
    float3 c = puff ? float3(0.035, 0.035, 0.04) : float3(0.10, 0.11, 0.12);
    if (fix.z > 0.5) {
        c *= max((amb[2].xyz + amb[3].xyz) * 0.5, 0.0);
        float3 vd = v / dist;
        float hf = saturate((fogB.x - m.a.y) / fogB.x) * fogB.y;
        float df = (1.0 - saturate((fogA.y - dist) / (fogA.y - fogA.x))) * fogA.z;
        float2 q = vd.xz * vd.xz;
        float3 sky = q.x * (vd.x < 0 ? skyDir[1].xyz : skyDir[0].xyz) + q.y * (vd.z < 0 ? skyDir[3].xyz : skyDir[2].xyz);
        c = lerp(c, lerp(sky, fogSky.xyz, abs(vd.y)), min(max(hf, df), 0.45));
    }
    if (0.5 < hdr.y) c = min(c * 120.0, pow(max(c, 0.0), 0.25) * 23.0);      // flag0F3.pso: HDR target encode (c34.y)
    o.col = float4(c, puff ? (corner != 0 ? 0.0 : 0.6 * room) : 1.0);
    return o;
}
float4 PS_FarMarks(VOut i) : SV_Target {
    clip(i.col.a - 0.05);                                                   // no depth where a burst is not seen: a plane behind its rim stays whole
    return i.col;
}
