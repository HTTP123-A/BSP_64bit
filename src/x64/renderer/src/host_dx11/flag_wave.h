// flag_wave.h - GPU flags (vflag 22/12): the math of one flag, shared by the sender (clean/own/fx/flags.cpp), the renderer
// (bsp_r4host_flags.inl, which runs kFlagHlsl below) and the offline check (tools/flags/check_flags.cpp, with plants).
//
// A flag is the game's rest grid of the cloth (FlagCloth: columns x rows points, column 0 on the staff) through the world matrix of its FlagModel:
//   P(s, t) = hoist + t * down + s * flyDir(t) + wave(s, t) * n       s = 0 at the staff .. 1 at the fly end, t = 0 top .. 1 bottom
// wave(s, t) = amp * s^1.3 * (sin(a) + 0.35 sin(2.1 a + 1.3)),  a = 2 pi (waves * s - freq * time) + phase + 0.7 t
// so the hoist edge (s = 0) never moves and amp = 0 (no relative wind) gives a flat flag that only hangs down by `droop`.
// The fly edge is first turned about the staff toward the relative wind (true wind minus the ship's own velocity), then hangs by droop.
#pragma once
#include <cmath>
#include <cstdint>
#include "flag_packet.h"

namespace flagw {
struct V3 { float x, y, z; };
inline V3 add(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline V3 sub(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline V3 mul(V3 a, float k) { return {a.x * k, a.y * k, a.z * k}; }
inline float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline V3 cross(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
inline float len(V3 a) { return std::sqrt(dot(a, a)); }
inline V3 unit(V3 a) { const float l = len(a); return l > 1e-12f ? mul(a, 1.0f / l) : V3{0, 0, 0}; }
inline float clamp01(float x) { return x < 0 ? 0 : x > 1 ? 1 : x; }
inline float smooth(float a, float b, float x) { const float t = clamp01((x - a) / (b - a)); return t * t * (3 - 2 * t); }

// row-vector matrix of the game (point * M, place in row 3)
struct M4 { float r[4][4]; };
inline V3 point(const M4& m, V3 p) { return {p.x * m.r[0][0] + p.y * m.r[1][0] + p.z * m.r[2][0] + m.r[3][0], p.x * m.r[0][1] + p.y * m.r[1][1] + p.z * m.r[2][1] + m.r[3][1],
                                             p.x * m.r[0][2] + p.y * m.r[1][2] + p.z * m.r[2][2] + m.r[3][2]}; }
inline V3 vec(const M4& m, V3 v) { return {v.x * m.r[0][0] + v.y * m.r[1][0] + v.z * m.r[2][0], v.x * m.r[0][1] + v.y * m.r[1][1] + v.z * m.r[2][1],
                                           v.x * m.r[0][2] + v.y * m.r[1][2] + v.z * m.r[2][2]}; }

// the cloth's rest frame in model space: top of the staff, fly edge, staff edge (FlagCloth place[0], place[w-1] - place[0], place[(h-1) w] - place[0])
struct Rest { V3 origin, fly, down; float uv[4]; };

// wind -> wave parameters. rel = relative wind speed (m/s), flyLen = length of the flag (m)
struct Wave { float amp, freq, droop, waves; };
inline Wave waveFor(float rel, float flyLen) {
    Wave w;
    const float L = flyLen > 0.05f ? flyLen : 0.05f;
    w.amp = 0.11f * L * smooth(0.0f, 10.0f, rel) * (rel > 0.0f ? 1.0f : 0.0f);          // 0 in a calm, ~11 % of the length in a fresh breeze
    const float f = (0.45f + 0.13f * rel) * std::sqrt(2.5f / (L > 0.3f ? L : 0.3f));     // small flags flutter faster
    w.freq = f < 0.2f ? 0.2f : f > 5.0f ? 5.0f : f;
    w.droop = 1.25f * (1.0f - smooth(0.5f, 5.0f, rel));                                    // hangs along the staff in a calm
    w.waves = 1.15f + 0.35f * smooth(2.0f, 14.0f, rel);
    return w;
}

// the instance of one flag this frame: world matrix of the FlagModel, its cloth's rest frame, the relative wind (world, m/s)
inline flagpk::Inst build(uint32_t id, uint32_t slot, const M4& world, const Rest& rest, V3 relWind, float time, float fade, uint32_t quality) {
    flagpk::Inst in{};
    in.id = id; in.slot = slot; in.time = time; in.fade = clamp01(fade); in.quality = quality;
    const V3 hoist = point(world, rest.origin), down = vec(world, rest.down), fly0 = vec(world, rest.fly);
    const float flyLen = len(fly0);
    // turn the fly edge about the staff toward the relative wind (in the plane square to the staff)
    const V3 dn = unit(down), f0 = unit(sub(fly0, mul(dn, dot(fly0, dn))));
    const V3 wp = sub(relWind, mul(dn, dot(relWind, dn)));
    const float wl = len(wp);
    V3 dir = f0;
    if (wl > 0.05f && len(f0) > 0.5f) {
        const V3 b = cross(dn, f0), wu = mul(wp, 1.0f / wl);
        const float ang = std::atan2(dot(wu, b), dot(wu, f0)) * smooth(0.3f, 3.0f, wl);   // light airs leave the flag where the model put it
        dir = add(mul(f0, std::cos(ang)), mul(b, std::sin(ang)));
    }
    const V3 fly = mul(dir, flyLen);
    const Wave w = waveFor(len(relWind), flyLen);
    in.hoist[0] = hoist.x; in.hoist[1] = hoist.y; in.hoist[2] = hoist.z; in.amp = w.amp;
    in.down[0] = down.x; in.down[1] = down.y; in.down[2] = down.z; in.freq = w.freq;
    in.fly[0] = fly.x; in.fly[1] = fly.y; in.fly[2] = fly.z;
    in.phase = float(((id >> 4) * 2654435761u) >> 8) * (6.2831853f / 16777216.0f);   // every flag its own phase
    for (int i = 0; i < 4; ++i) in.uv[i] = rest.uv[i];
    in.droop = w.droop; in.waves = w.waves;
    return in;
}

// CPU copy of the vertex shader (kHlsl FlagPos): world position of grid point (s, t)
inline float waveAt(const flagpk::Inst& in, float s, float t) {
    const float a = 6.2831853f * (in.waves * s - in.freq * in.time) + in.phase + 0.7f * t;
    return in.amp * std::pow(s, 1.3f) * (std::sin(a) + 0.35f * std::sin(2.1f * a + 1.3f));
}
inline V3 pos(const flagpk::Inst& in, float s, float t) {
    const V3 h{in.hoist[0], in.hoist[1], in.hoist[2]}, d{in.down[0], in.down[1], in.down[2]}, f{in.fly[0], in.fly[1], in.fly[2]};
    const float fl = len(f); const V3 dn = unit(d), fn = unit(f);
    const float c = std::cos(in.droop), sn = std::sin(in.droop);
    const V3 flyDir = add(mul(fn, c), mul(dn, sn));                                       // hangs toward the bottom of the staff
    const V3 n = unit(cross(flyDir, dn));
    return add(add(add(h, mul(d, t)), mul(flyDir, s * fl * (1.0f - 0.05f * clamp01(in.amp / (0.11f * fl + 1e-6f)) * s))), mul(n, waveAt(in, s, t)));
}

// levels of detail and the draws of a frame: one instanced draw per level that has flags, never one per flag
struct Quality { int nearCols, nearRows; float lodM, cullM; };
inline Quality qualityOf(uint32_t q) {
    if (q <= 1) return {12, 6, 250.0f, 2500.0f};
    if (q == 2) return {20, 10, 400.0f, 4000.0f};
    return {32, 16, 600.0f, 6000.0f};
}
// instances are uploaded near first, then far; each draw takes a run of them (base, count) with the grid of its level
struct Draw { uint32_t base, count; bool farLevel; };
inline int plan(uint32_t nearCount, uint32_t farCount, Draw out[2]) {
    int n = 0;
    if (nearCount) out[n++] = {0, nearCount, false};
    if (farCount) out[n++] = {nearCount, farCount, true};
    return n;
}

// ---- coverage (flaggpu2 24/12): flags the renderer put on the picture against the flags the game had in its main view.
// B20.10 - B20.12 drew 0.05 - 0.43 flags a frame of ~4 in view: the records held a world matrix nobody had brought up to date, so the flags stood at the
// origin of the map and were left out by distance. No record was bad and no draw failed; only this number shows it.
// vp: rows as the vertex shader uses them, clip[i] = dot(p, vp[i])
inline bool onScreen(const float vp[4][4], const flagpk::Inst& in) {
    const V3 c{in.hoist[0] + 0.5f * (in.fly[0] + in.down[0]), in.hoist[1] + 0.5f * (in.fly[1] + in.down[1]), in.hoist[2] + 0.5f * (in.fly[2] + in.down[2])};
    const float r = 0.5f * (len({in.fly[0], in.fly[1], in.fly[2]}) + len({in.down[0], in.down[1], in.down[2]}));
    auto clip = [&](int i) { return c.x * vp[i][0] + c.y * vp[i][1] + c.z * vp[i][2] + vp[i][3]; };
    auto reach = [&](int i) { return r * len({vp[i][0], vp[i][1], vp[i][2]}); };
    const float w = clip(3) + reach(3);
    return w > 0.0f && std::fabs(clip(0)) <= w + reach(0) && std::fabs(clip(1)) <= w + reach(1);
}
constexpr uint32_t kCoverageLeast = 300;                                                   // flags x frames in view before a window is judged
constexpr double kCoverageRatio = 0.8;
enum class Coverage { tooFew, ok, fail };
inline Coverage judgeCoverage(uint64_t shown, uint64_t inView) {
    return inView < kCoverageLeast ? Coverage::tooFew : double(shown) < kCoverageRatio * double(inView) ? Coverage::fail : Coverage::ok;
}

// the shader the renderer compiles (D3DCompile vs_5_0 / ps_5_0). b0 = Cb below, t0 (VS) = instances, t1 (PS) = flag texture array.
// Lighting, fog and the HDR output are those of the game's flag0F3 shaders (registers copied from the last world draw of the frame).
static const char kHlsl[] = R"HLSL(
struct Inst { uint id, slot; float time, fade; float4 hoistAmp, downFreq, flyPhase, uv; float droop, waves; uint quality; float spare; };
StructuredBuffer<Inst> gInst : register(t0);
Texture2DArray gTex : register(t1); SamplerState gSmp : register(s0);
cbuffer Cb : register(b0) { float4 vp[4]; float4 eye; float4 fogA, fogB, fogSky; float4 skyDir[4]; float4 sunCol, sunDir; float4 amb[6]; float4 hdr; float4 base; };
struct VO { float4 pos : SV_Position; float3 uvs : TEXCOORD0; float3 litF : TEXCOORD1; float3 litB : TEXCOORD2; float4 fog : TEXCOORD3; float2 fadeFacing : TEXCOORD4; };
float waveAt(Inst I, float s, float t) {
    float a = 6.2831853 * (I.waves * s - I.downFreq.w * I.time) + I.flyPhase.w + 0.7 * t;
    return I.hoistAmp.w * pow(max(s, 0.0), 1.3) * (sin(a) + 0.35 * sin(2.1 * a + 1.3));
}
float3 flagPos(Inst I, float s, float t, float3 flyDir, float3 n, float fl) {
    float shrink = 1.0 - 0.05 * saturate(I.hoistAmp.w / (0.11 * fl + 1e-6)) * s;
    return I.hoistAmp.xyz + I.downFreq.xyz * t + flyDir * (s * fl * shrink) + n * waveAt(I, s, t);
}
float3 ambient(float3 N) {   // the game's ambient cube (VS c46..c51): the squared normal picks +/- per axis
    float3 q = N * N;
    return q.x * (N.x < 0 ? amb[1].xyz : amb[0].xyz) + q.y * (N.y < 0 ? amb[3].xyz : amb[2].xyz) + q.z * (N.z < 0 ? amb[5].xyz : amb[4].xyz);
}
float3 light(float3 N) { return ambient(N) + saturate(dot(N, sunDir.xyz)) * sunCol.xyz; }
VO vs(float2 st : TEXCOORD0, uint iid : SV_InstanceID) {
    Inst I = gInst[iid + (uint)base.x];
    float3 d = I.downFreq.xyz, f = I.flyPhase.xyz;
    float fl = length(f); float3 dn = normalize(d), fn = normalize(f);
    float3 flyDir = fn * cos(I.droop) + dn * sin(I.droop);
    float3 n = normalize(cross(flyDir, dn));
    float s = st.x, t = st.y, e = 1.0 / 64.0;
    float3 P = flagPos(I, s, t, flyDir, n, fl);
    float3 Ps = flagPos(I, min(s + e, 1.0), t, flyDir, n, fl) - flagPos(I, max(s - e, 0.0), t, flyDir, n, fl);
    float3 Pt = flagPos(I, s, min(t + e, 1.0), flyDir, n, fl) - flagPos(I, s, max(t - e, 0.0), flyDir, n, fl);
    float3 N = normalize(cross(Ps, Pt)); if (dot(N, n) < 0) N = -N;
    VO o;
    float4 wp = float4(P, 1);
    o.pos = float4(dot(wp, vp[0]), dot(wp, vp[1]), dot(wp, vp[2]), dot(wp, vp[3]));
    o.uvs = float3(lerp(I.uv.x, I.uv.z, s), lerp(I.uv.y, I.uv.w, t), (float)I.slot);
    o.litF = light(N); o.litB = light(-N);
    // fog as flag0F3.vso: height fog (c36) max distance fog (c35), colour from the sky by the view direction (c38..c41) and c37 by its height
    float3 v = P - eye.xyz; float dist = length(v); float3 vd = v / max(dist, 1e-3);
    float hf = saturate((fogB.x - P.y) / fogB.x) * fogB.y;
    float df = (1.0 - saturate((fogA.y - dist) / (fogA.y - fogA.x))) * fogA.z;
    float2 q = vd.xz * vd.xz;
    float3 sky = q.x * (vd.x < 0 ? skyDir[1].xyz : skyDir[0].xyz) + q.y * (vd.z < 0 ? skyDir[3].xyz : skyDir[2].xyz);
    o.fog = float4(lerp(sky, fogSky.xyz, abs(vd.y)), max(hf, df));
    o.fadeFacing = float2(I.fade, dot(N, eye.xyz - P));                                // which side the camera sees (winding-free)
    return o;
}
float4 ps(VO i) : SV_Target {
    float4 sp = i.pos; bool front = i.fadeFacing.y >= 0;
    // the game's distance fade as a screen-door (no blending, no sorting): a 4 x 4 ordered pattern
    static const float bayer[16] = {0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5};
    uint2 p = (uint2)sp.xy & 3; if (i.fadeFacing.x < (bayer[p.y * 4 + p.x] + 0.5) / 16.0) discard;
    float3 tex = pow(abs(gTex.Sample(gSmp, i.uvs).rgb), 2.2);
    float3 lit = tex * (front ? i.litF : i.litB) * (front ? 1.0 : 0.82);                 // the back shows the cloth a little darker (light through)
    float3 c = max(lerp(lit, i.fog.xyz, i.fog.w), 0.0);
    if (0.5 < hdr.y) c = min(c * 120.0, pow(c, 0.25) * 23.0);                              // flag0F3.pso: HDR target encode (c34.y)
    return float4(c, 1);
}
)HLSL";
}  // namespace flagw
