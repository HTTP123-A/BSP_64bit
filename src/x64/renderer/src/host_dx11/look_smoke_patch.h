// look_smoke_patch.h (lookrender 23/12) - [v] look_smoke 0 / 1 / 2 = Off / Low / High: the smoke of the Blender menu renders (soft, lit volumes:
// lighter toward the sun, darker dense core, slow billow, flat into the haze far away) by a text patch of the stock particle pixel shaders.
// Pure C++ (std::string only): bsp_r4host.cpp compileCached() calls it, tools/checks/smoke_look.py compiles it into a small driver and proves
//   level 0 = the stock text (so the stock blob), every target patched at 1 / 2, each level a fixed text (the Linux shader cache can hold it).
//
// Which stock PS draw smoke (assets/effects/particles/*.pes: "Param PerPixelNormal n" + "Param SoftParticle s" pick particleaxialsprite_n<n>s<s>,
// the combiner number after it is the render mode, shaders_bin/passes.tsv: 0 / 8 / 9 = main view "particle", 1 reflect, 3 / 10 / 11 underwater, 6 shadow):
//   family 0  n1s10 F3/T3  PerPixelNormal 1, SoftParticle 1 (102 effects): ship_engine_smoke_* (funnels), gunshot_* (cordite), ship_damage_smoke*,
//                          ship_damage_fire* (smoke part), smokescreen_*, smoke_giant*, smoke_building, flak*, starshell_smoke*, msl_vls_smoke
//   family 1  n0s18/19     PerPixelNormal 0, SoftParticle 1 (104): firefx_fire_column_* (vfire smoke columns), firefx_oil_smoke_far,
//                          background_smoke1, the splash / dye splash sets, plane_jetengine*
//   family 2  n0s08/09     PerPixelNormal 0, SoftParticle 0 (20): plane_gun_smoke*, plane_windsmoke, plane_damage_fire_min, fireteam_hose_segment
//   (n1s00 = particle_n1_s0, a debug red combiner of 2 effects, and the reflect / underwater / shadow modes are left alone.)
// Scene depth: no host plumbing. The game binds its own depth map (sampler s1 "depthMap", view z / 20000) to every one of these PS already;
//   families 0 / 1 fade by it in the stock text (soft particles), family 2 had an all-or-nothing test that the patch turns into a smooth fade.
// Sun: cbuffer b6 cbLookSmoke (bsp_r4host_look_smoke.inl): direction to the sun in pixel-view space. Unbound (w = 0): no directional term,
//   the density shading only (the stock tangent-space light of family 0 has its axes 90 degrees off the sprite corners: not used).
#pragma once
#include <string>

namespace looksmoke {

constexpr int kVersion = 2;   // in the cache suffix: a change of the patch text must not read blobs of the old one

// -1 = not a smoke shader; else the family above
inline int family(const std::string& file) {
    static const char* const k[3][4] = {
        {"particleaxialsprite_n1s10F3.pso.hlsl", "particleaxialsprite_n1s10T3.pso.hlsl", nullptr, nullptr},
        {"particleaxialsprite_n0s18F3.pso.hlsl", "particleaxialsprite_n0s18T3.pso.hlsl", "particleaxialsprite_n0s19F3.pso.hlsl", "particleaxialsprite_n0s19T3.pso.hlsl"},
        {"particleaxialsprite_n0s08F3.pso.hlsl", "particleaxialsprite_n0s08T3.pso.hlsl", "particleaxialsprite_n0s09F3.pso.hlsl", "particleaxialsprite_n0s09T3.pso.hlsl"},
    };
    for (int f = 0; f < 3; f++)
        for (const char* n : k[f]) if (n && file == n) return f;
    return -1;
}
// the level compileCached patches this file with: 0 = the stock text (Off, other shaders, vertex shaders)
inline int levelFor(const std::string& file, bool pixelShader, int setting) {
    if (setting <= 0 || !pixelShader || family(file) < 0) return 0;
    return setting >= 2 ? 2 : 1;
}
// cache name suffix of a level (the shipped cso_v4 has the stock blob under the plain name)
inline std::string suffix(int level) { return ".smoke" + std::to_string(level) + "v" + std::to_string(kVersion); }
inline const char* levelName(int level) { return level >= 2 ? "High" : (level == 1 ? "Low" : "Off"); }

// HLSL put in front of main(); LS_FAM / LS_LEVEL / LS_HARD_DEPTH are defined above it. Interpolators (the stock VS outputs):
//   all: t0 colour (w = 0 for additive particles), t1 = texel uv of the two blended animation frames, t2.x = blend of the frames
//   family 0: t2.y NeedNormal (0 additive / axial), t2.zw / t3.y screen pos, t3.x view z / 20000, t3.zw t4.x stock light, t4.yz sprite corner (+-1), t5.y fog
//   family 1, 2: t2.yz / t3.x screen pos, t2.w view z / 20000, t3.y radius / 20000, t3.z fade, t3.w fog
static const char* const kHlsl = R"LS(// ---- look_smoke (renderer host_dx11/look_smoke_patch.h): soft, lit smoke; level LS_LEVEL (1 Low, 2 High), family LS_FAM
cbuffer cbLookSmoke : register(b6) { float4 lsSun; float4 lsPad; };   // lsSun.xyz: direction to the sun, pixel-view axes (x right, y down, z forward); w = 1 when the host set it
struct LsCtx { float2 uvA, uvB, duvx, duvy, jx, jy, n2; float rpx, jOk, clipBias; };
LsCtx lsBegin(DX9V IN) {
    LsCtx c = (LsCtx)0;
    c.uvA = IN.t1.xy; c.uvB = IN.t1.zw; c.duvx = ddx(IN.t1.xy); c.duvy = ddy(IN.t1.xy);
    c.clipBias = LS_FAM == 2 ? 0.49 : 0.0;
#if LS_FAM == 0
    const float2 T = IN.t4.yz, tx = ddx(T), ty = ddy(T);   // sprite corner coordinates: +-1 at the corners, linear over the quad
    const float det = tx.x * ty.y - tx.y * ty.x;
    if (abs(det) > 1e-12) {
        const float inv = 1.0 / det;
        const float2 sx = float2(ty.y, -tx.y) * inv, sy = float2(-ty.x, tx.x) * inv;   // screen pixels per unit of T.x / T.y
        c.jx = c.duvx * sx.x + c.duvy * sx.y; c.jy = c.duvx * sy.x + c.duvy * sy.y;   // texel uv per unit of T.x / T.y
        c.rpx = rsqrt(abs(det));                                                       // sprite half size in pixels
        c.n2 = (sx * T.x + sy * T.y) / c.rpx;                                          // place in the sprite on screen axes, 1 = edge
        c.jOk = 1;
    }
#if LS_LEVEL >= 2
    {   // slow billow: the two frames are read along a fixed flow (outward + a curl) by the frame blend, so frame k ends where frame k+1 starts
        const float2 fl = (0.05 * T + 0.03 * float2(sin(3.7 * T.y + 1.3), sin(4.1 * T.x + 0.7))) * saturate(1.0 - 0.5 * dot(T, T));
        const float2 d = c.jx * fl.x + c.jy * fl.y;
        c.uvA = IN.t1.xy - d * IN.t2.x; c.uvB = IN.t1.zw + d * (1.0 - IN.t2.x);
    }
#endif
#endif
    return c;
}
float lsTap(LsCtx c, float2 o, float t) {   // density of the blended frames at an offset (explicit gradients: fine in branches)
    return lerp(T0.SampleGrad(S0, c.uvA + o, c.duvx, c.duvy).w, T0.SampleGrad(S0, c.uvB + o, c.duvx, c.duvy).w, t);
}
#if LS_LEVEL >= 2
// High: dark smoke (its colour against the scene's fog colour) covers more and lets less light through; steam, spray and dust keep the stock density.
// The texel is premultiplied (the stock text ends in ONE / INVSRCALPHA with alpha 0 for flames), so colour and alpha grow together.
float4 lsDense(float4 tx, float4 vtx, float3 fogC, float blend) {
    const float3 w = float3(0.2126, 0.7152, 0.0722);
    const float lum = dot(tx.rgb * LS_HDR * vtx.rgb, w) / max(tx.w * vtx.w, 1e-3), ref = max(dot(fogC, w), 1e-4);
    const float dark = (1.0 - smoothstep(0.35, 0.9, lum / ref)) * blend;
    const float a = saturate(tx.w), a2 = 1.0 - pow(1.0 - a, 1.0 + LS_DENSE * dark);
    tx *= a > 1e-3 ? a2 / a : 1.0;
    tx.rgb *= 1.0 - LS_BLACK * dark * a2;   // the core goes toward black
    return tx;
}
#endif
float4 lsShade(LsCtx c, float4 tx, DX9V IN) {   // tx = the blended texel (linear colour, alpha); runs where the stock text has just made it
#if LS_LEVEL >= 2
#if LS_FAM == 0
    tx = lsDense(tx, IN.t0, float3(IN.t5.zw, IN.t6.x), IN.t2.y != 0 ? 1.0 : 0.0);
#else
    tx = lsDense(tx, IN.t0, IN.t4.xyz, saturate(IN.t0.w * 64.0));
#endif
#endif
    const float a = tx.w, dens = smoothstep(0.15, 0.95, a), t = IN.t2.x, sunOk = saturate(lsSun.w);
    const float k = lerp(1.0, 0.8, dens) * (1.0 + 0.1 * (1.0 - dens));   // dense core darker, thin edges a little lighter
#if LS_FAM == 0
    const float fog = saturate(IN.t5.y);
    if (IN.t2.y != 0) {   // NeedNormal: alpha-blended smoke; additive flames and axial streaks keep the stock colour
        const float2 T = IN.t4.yz;
        const float stockF = saturate(saturate(dot(float3(IN.t3.zw, IN.t4.x), dx9_nrm(float3(T, 1.0 - dot(T, T))))) + 0.5);   // the stock text multiplies by this below
        float light = 0.85;
        if (c.jOk * sunOk > 0) {
            const float3 n = float3(c.n2, -sqrt(saturate(1.0 - dot(c.n2, c.n2))));   // a ball facing the camera
            const float wrap = saturate(dot(n, lsSun.xyz) * 0.5 + 0.5);
            light = lerp(0.6, 1.2, wrap);
#if LS_LEVEL >= 2
            const float2 o = (c.duvx * lsSun.x + c.duvy * lsSun.y) * c.rpx;   // uv of one sprite half size toward the sun (shorter when the sun is along the view)
            const float tr = exp2(-2.5 * (0.6 * lsTap(c, o * 0.22, t) + 0.4 * lsTap(c, o * 0.5, t)));   // 2-tap self-shadow
            light = lerp(0.5, 1.25, wrap * lerp(0.35, 1.0, tr)) + 0.3 * pow(saturate(lsSun.z), 3.0) * (1.0 - dens) * tr;   // + thin edges glow against the sun
#endif
        }
        tx.rgb *= lerp(light * k, 0.85, 0.75 * fog) / stockF;   // far away: flat into the haze (the stock fog follows)
    }
#else
    const float fog = saturate(IN.t3.w), blend = saturate(IN.t0.w * 64.0);   // additive particles have vertex alpha 0: stock colour
    float light = 1.0;
#if LS_LEVEL >= 2
    if (sunOk > 0) {
        const float2 dir = c.duvx * lsSun.x + c.duvy * lsSun.y; const float len = length(dir);
        if (len > 1e-10) {
            const float2 o = dir * (length(lsSun.xy) / len);   // toward the sun on screen, 1 uv long
            light = lerp(0.6, 1.2, exp2(-2.5 * (0.6 * lsTap(c, o * 0.012, t) + 0.4 * lsTap(c, o * 0.03, t))));   // 2-tap self-shadow
        }
    }
#endif
    tx.rgb *= lerp(1.0, lerp(light * k, 1.0, 0.75 * fog), blend);
#if LS_FAM == 2
    {   // the stock 0.5 alpha cut becomes a soft edge (the clip below keeps alpha >= 0.01) and the all-or-nothing depth test a smooth fade
        const float e = smoothstep(0.1, 0.6, a), r = IN.t3.y;
        float f = saturate((T1.Sample(S1, IN.t2.yz / IN.t3.x).x - (IN.t2.w - r)) / max(2.0 * r, 1e-7));
        tx *= e * (f * f * (3.0 - 2.0 * f));
    }
#endif
#endif
    return tx;
}
// ---- end look_smoke
)LS";

// The patch. true = src is the patched text; false = src untouched (why says what was missing). Anchors (all must be there exactly once):
//   "PSOUT OUT = (PSOUT)0;", the two frame reads "T0.Sample(S0, (v1.xyzw).xy)" / "T0.Sample(S0, (v1.zwzw).xy)", the frame blend
//   "rN.xyzw = lerp(rA.xyzw, rB.xyzw, v2.xxxx);", "// DX9 alpha test", "PSOUT main("; family 2: the clip after the blend, the "if ((" after T1.Sample.
inline bool apply(const std::string& file, std::string& src, int level, std::string* why = nullptr) {
    const int fam = family(file);
    auto no = [&](const char* w) { if (why) *why = w; return false; };
    if (fam < 0) return no("not a smoke shader");
    if (level < 1 || level > 2) return no("level not 1 or 2");
    const std::string eol = src.find("\r\n") != std::string::npos ? "\r\n" : "\n";
    auto lines = [&](std::string t) { if (eol == "\n") return t; std::string o; for (char ch : t) { if (ch == '\n') o += '\r'; o += ch; } return o; };
    std::string s = src;
    auto one = [&](const std::string& what, size_t from = 0) -> size_t {   // position of the only occurrence (npos: none or several)
        const size_t a = s.find(what, from); return a == std::string::npos || s.find(what, a + 1) != std::string::npos ? std::string::npos : a;
    };
    const std::string out0 = "PSOUT OUT = (PSOUT)0;", rdA = "T0.Sample(S0, (v1.xyzw).xy)", rdB = "T0.Sample(S0, (v1.zwzw).xy)", at = "    // DX9 alpha test", mainAt = "PSOUT main(";
    size_t p = one(rdA); if (p == std::string::npos) return no("frame A read");
    s.replace(p, rdA.size(), "T0.Sample(S0, ls_.uvA)");
    p = one(rdB); if (p == std::string::npos) return no("frame B read");
    s.replace(p, rdB.size(), "T0.Sample(S0, ls_.uvB)");
    // the frame blend "    rN.xyzw = lerp(rA.xyzw, rB.xyzw, v2.xxxx);"
    const std::string blendTail = ".xyzw, v2.xxxx);";
    p = one(" = lerp(r"); if (p == std::string::npos) return no("frame blend");
    const size_t ls = s.rfind('\n', p) + 1, le = s.find('\n', p);
    if (le == std::string::npos) return no("frame blend line");
    std::string line = s.substr(ls, le - ls); if (!line.empty() && line.back() == '\r') line.pop_back();
    const size_t rs = line.find_first_not_of(' ');
    if (rs == std::string::npos || line.size() < blendTail.size() || line.compare(line.size() - blendTail.size(), blendTail.size(), blendTail) || line[rs] != 'r') return no("frame blend form");
    const std::string reg = line.substr(rs, line.find('.', rs) - rs);   // "r2"
    if (reg.size() < 2 || line.compare(rs, reg.size() + 14, reg + ".xyzw = lerp(r")) return no("frame blend register");
    const std::string call = "    " + reg + " = lsShade(ls_, " + reg + ", IN);   // look_smoke" + eol;
    s.insert(le + 1, call);
    const size_t afterBlend = le + 1 + call.size();
    if (fam == 2) {   // the 0.5 alpha cut (first clip after the blend) and the all-or-nothing depth test (the if after the depth read)
        const std::string clip = "    clip((";
        const size_t c = s.find(clip, afterBlend); if (c == std::string::npos) return no("alpha clip");
        s.replace(c, clip.size(), "    clip(ls_.clipBias + (");
        const size_t d = one("T1.Sample(S1,"); if (d == std::string::npos) return no("depth read");
        const std::string iff = "    if ((";
        const size_t f = s.find(iff, d); if (f == std::string::npos) return no("depth test");
        size_t nl = 0; for (size_t i = d; i < f; i++) nl += s[i] == '\n';
        if (nl > 3) return no("depth test not right after the depth read");
        s.replace(f, iff.size(), "    if (LS_HARD_DEPTH && (");
    }
    p = one(at); if (p == std::string::npos) return no("alpha test block");
    s.insert(p, "    if (max(max(abs(oC0.x), abs(oC0.y)), max(abs(oC0.z), abs(oC0.w))) < 0.002) discard;   // look_smoke: nothing to blend" + eol);
    p = one(out0); if (p == std::string::npos) return no("OUT init");
    s.insert(p + out0.size(), " const LsCtx ls_ = lsBegin(IN);   // look_smoke");
    p = one(mainAt); if (p == std::string::npos) return no("main");
    s.insert(p, lines("#define LS_FAM " + std::to_string(fam) + "\n#define LS_LEVEL " + std::to_string(level) + "\n#define LS_HARD_DEPTH 0\n#define LS_DENSE 1.2\n#define LS_BLACK 0.45\n#define LS_HDR " + std::string(fam == 0 ? "1.0" : "C[34].z") + "\n" + kHlsl));
    src.swap(s);
    return true;
}

}   // namespace looksmoke
