// bsp_r4host_look_terrain.inl - look_terrain (lookrender 23.12): islands closer to the menu renders (newmis_pics PW02 / WW2RPLT / WW2SAVO):
// atmospheric perspective (the sea's horizon haze, thinner with height, so ridges read as layers), muted vegetation, wet sand at the waterline;
// High adds an animated swash foam band on the beach and bluer far ridges.
//   [v] look_terrain = 0 Off (the stock shader text, byte for byte) | 1 Low | 2 High   (render.look_terrain, Video menu "Terrain look")
// What it changes: the main-view terrain pixel shaders (RM_NORMAL = mode 0 of bterrain.shfx / bterrain2b.shfx / bterrain2c.shfx, T3 and F3; the
// .pso texts are the same but for the name line). Reflection / refraction / underwater / map / shadow / height passes stay stock.
// How: compileCached() runs patch() on the stock text (after patchAlphaTest) and keeps the blob under its own cache name (.look1 / .look2):
//   - the cbFix declaration of the PS gets g_look in the place of g_clip[0] (no stock PS reads g_clip; cbFixPS grows from 16 to 32 bytes),
//   - lt_shade() (kFuncs) goes in before "struct DX9V",
//   - the two stock fog lines  rO = rA * (-rB) + FOG;  rO = rF.x * rO + rL;  (= lerp(albedo * light, fog colour, fog amount)) become one call
//     rO.xyz = lt_shade(albedo rA, light rB, fog colour FOG, fog amount rF.x, position - eye, world height).
// Inputs of each family (VS outputs, read from the stock .vso texts; tools/checks/terrain_look.py asserts them against the VS):
//   position - eye (C[6] = eye): bterrain0 v2.yzw, bterrain2b0 v4.xyz, bterrain2c0 v3.yzw; world height (m, sea level 0): the input of the stock
//   water clip "(-C[36].zzzz) + vN.cccc" (bterrain0 v5.z, 2b0 v7.y, 2c0 v6.z); fog colour = the sky colour along the view (C[38..41] / C[37], the
//   same source as the ocean VS's fog colour), fog amount = max(height fog C[36], linear distance fog C[35]); sun = C[52] / C[44] (used by the stock part).
// g_look (host, psConst on a terrain draw; kept between draws so cbFixPS changes at most once a frame):
//   x = seconds (sum of cElapsedTime PSC[34].x, mod 1 h; foam motion), y = 1 / haze distance in m (the sea preset's haze.y when the V5 sea
//   draws its horizon haze, else 8 km; times kLand), z w = eye x z (world position of the foam noise).
// Linux (DXVK-native) has no compiler: the .look1 / .look2 texts must be in the shader cache (BSP_SHADER_CACHE=dump on Windows).
// Check: python -B tools/checks/terrain_look.py (compiles levels 0/1/2, level 0 = the stock blob byte for byte, plants, instruction counts).
#pragma once
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <mutex>
#include <regex>
#include <set>
#include <string>
#include <string_view>

namespace lookt {
static std::atomic<int> g_level{0};   // [v] look_terrain (parseV): 0 off, 1 low, 2 high (atomic: hh prewarm compiles on its own thread, started before parseV)
static float g_look[4];   // cbFix (PS) g_look, see above
// family (file name without T3/F3.pso.hlsl) -> its "position - eye" input
static const char* const kTargets[][2] = {{"bterrain0", "v2.yzw"}, {"bterrain2b0", "v4.xyz"}, {"bterrain2c0", "v3.yzw"}};
static const char kCbOld[] = "cbuffer cbFix : register(b1) { float4 g_fix; float4 g_clip[6]; };";
static const char kCbNew[] = "cbuffer cbFix : register(b1) { float4 g_fix; float4 g_look; };   // look_terrain: g_look (host lookt::psConst)";
static const char kInsertBefore[] = "struct DX9V ";
// the stock fog lines (once in every target): rO = rA * (-rB) + FOG; rO = rF.x * rO + rL;
static const char kFogRe[] = R"RE(\n    (r\d+)\.xyz = \((r\d+)\.xyzw \* \(-(r\d+)\.xyzw\) \+ ([rv]\d+)\.xyzw\)\.xyz;\n    \1\.xyz = \((r\d+)\.xxxx \* \1\.xyzw \+ (r\d+)\.xyzw\)\.xyz;\n)RE";
// the stock water clip (once): its input is the world height
static const char kClipRe[] = R"RE(\(-C\[36\]\.zzzz\) \+ (v\d)\.([xyzw])\2\2\2;)RE";
static const char kFuncs[] = R"HLSL(// ---- look_terrain (host: bsp_r4host_look_terrain.inl). g_look = (seconds, 1 / haze distance m (0 = 1/8000), eye x, eye z)
float lt_hash(float2 p) { float3 q = frac(p.xyx * 0.1031); q += dot(q, q.yzx + 33.33); return frac((q.x + q.y) * q.z); }
float lt_noise(float2 p) {
    float2 i = floor(p), f = frac(p); f = f * f * (3.0 - 2.0 * f);
    return lerp(lerp(lt_hash(i), lt_hash(i + float2(1, 0)), f.x), lerp(lt_hash(i + float2(0, 1)), lt_hash(i + float2(1, 1)), f.x), f.y);
}
// alb = linear albedo, light = sun + ambient light, fogC / fogF = the game's fog colour and amount (VS), rel = position - eye (m), wy = world height (m, sea 0)
float3 lt_shade(float3 alb, float3 light, float3 fogC, float fogF, float3 rel, float wy) {
    // vegetation: green-dominant albedo loses most of its saturation and leans to olive (no saturated green)
    float lum = dot(alb, float3(0.2126, 0.7152, 0.0722));
    float green = saturate((alb.g - max(alb.r, alb.b)) / max(alb.g, 1e-4) * 2.5);
    alb = lerp(alb, lerp(lum.xxx, alb, 0.45) * float3(1.05, 1.0, 0.88), green * 0.6);
    // wet sand: the last 1.5 m above the sea darker (not the green ground; nothing below -1 m)
    float wet = saturate(1.0 - wy * (1.0 / 1.5)) * saturate(wy + 1.0) * (1.0 - green);
    alb *= 1.0 - 0.4 * wet;
    float3 c = alb * light;
    float d = length(rel);
#if LT_LEVEL >= 2
    // swash foam: a thin bright band running up and down the beach, broken by noise, wider (and dimmer) where a pixel spans more height, gone past 1.5 km
    float w = max(0.25, fwidth(wy) * 1.5);   // outside the branch (gradient)
    [branch] if (wy < 2.0 && wy > -0.2 && d < 1500.0) {   // the beach strip only: the rest of the island skips the noise
        float2 xz = rel.xz + g_look.zw;
        float t = g_look.x;
        float edge = 0.2 + 0.3 * sin(t * 0.8 + lt_noise(xz * 0.02) * 6.2832);
        float x = (wy - edge) / w;
        float foam = exp2(-3.0 * x * x) * (0.25 / w) * saturate(lt_noise(xz * 0.7 + t * float2(0.21, 0.13)) * 2.0 - 0.4);
        foam *= saturate(1.0 - d * (1.0 / 1500.0)) * saturate(wy * 8.0 + 1.0);
        c = lerp(c, 0.85 * light, saturate(foam));
    }
#endif
    c = lerp(c, fogC, fogF);   // the game's own fog, as the stock shader
    // atmospheric perspective: the V5 sea's horizon haze (fog = 1 - (1 - fog) * exp(-dist / haze)) with the haze thinning upward
    // (scale height 700 m: mean density from the sea up to the point), so the lower slopes fade more than the ridges
    float hz = g_look.y > 0.0 ? g_look.y : (1.0 / 8000.0);
    float h = max(wy, 0.0);
    float od = h > 1.0 ? (1.0 - exp(-h * (1.0 / 700.0))) * (700.0 / h) : 1.0;
    float a = 1.0 - exp(-d * od * hz);
    float3 hc = fogC;
#if LT_LEVEL >= 2
    hc *= lerp(float3(1.0, 1.0, 1.0), float3(0.9, 0.97, 1.1), saturate(a * 1.5));   // far ridges a little bluer
#endif
    return lerp(c, hc, a);
}
)HLSL";

// ---- the objects that stand on the land (look_dlss 24/12). With the haze on the ground only, the far trees and houses kept the game's thin fog and
// floated as dark dots on a pale shore (Pearl Harbor replay). Their VS works out the fog amount per vertex: o = max(height fog, distance fog); the same
// haze goes in there, 1 - (1 - fog) * exp(-haze), so ground and trees fade alike. One text for Low and High; g_fix.z of the VS (no stock VS reads it) =
// 1 / haze distance, 0 = the stock amount.
static const char* const kVsTargets[] = {"airfield0", "alphatest0", "alphatestnomip0", "building0", "bush0", "bush_lores8", "foliage0", "foliagenomip0",
                                         "instanced0", "nightsimplebuilding0", "simplebuilding0", "texturedvcalphatestnomip0", "tree0"};
static const char kVsRelRe[] = R"RE(\n    r\d+\.(xyz|yzw|xzw) = \((r\d+)\.(xyzw|xxyz|xyyz) \+ \(-C\[6\]\.(xyzw|xxyz|xyyz)\)\)\.(xyz|yzw|xzw);\n)RE";   // position - eye (once): r = the world position
static const char kVsFogRe[] = R"RE(\n    (o\d)\.([xyzw]) = \(max\((r\d+\.[xyzw]{4}), (r\d+\.[xyzw]{4})\)\)\.\2;\n)RE";   // the fog amount (once)
static const char kVsFunc[] = R"HLSL(// ---- look_terrain (host: bsp_r4host_look_terrain.inl): lt_shade's haze for an object on the land; hz = 1 / haze distance (m), 0 = off
float lt_fog(float fog, float3 rel, float wy, float hz) {
    float h = max(wy, 0.0);
    float od = h > 1.0 ? (1.0 - exp(-h * (1.0 / 700.0))) * (700.0 / h) : 1.0;
    return 1.0 - (1.0 - fog) * exp(-length(rel) * od * hz);
}
)HLSL";
static bool isVsTarget(const std::string& file) {   // "tree0T3.vso.hlsl" or "tree0T3.vso"
    for (auto* t : kVsTargets) {
        const size_t n = std::strlen(t);
        if (file.size() <= n || file.compare(0, n, t) != 0) continue;
        const std::string_view rest(file.data() + n, file.size() - n);
        if (rest == "T3.vso" || rest == "F3.vso" || rest == "T3.vso.hlsl" || rest == "F3.vso.hlsl") return true;
    }
    return false;
}
static bool patchVs(std::string& s0, std::string& err) {
    std::string s; s.reserve(s0.size()); for (const char c : s0) if (c != '\r') s += c;
    static const std::regex relRe(kVsRelRe), fogRe(kVsFogRe);
    std::smatch a, b, x;
    if (!std::regex_search(s, a, relRe)) { err = "position - eye line not found"; return false; }
    { std::string rest = a.suffix().str(); if (std::regex_search(rest, x, relRe)) { err = "position - eye line found twice"; return false; } }
    if (!std::regex_search(s, b, fogRe)) { err = "fog amount line not found"; return false; }
    { std::string rest = b.suffix().str(); if (std::regex_search(rest, x, fogRe)) { err = "fog amount line found twice"; return false; } }
    const size_t ins = s.find(kInsertBefore), ra = (size_t)(a.position(0) + a.length(0)), fb = (size_t)b.position(0), fe = fb + (size_t)b.length(0);
    if (ins == std::string::npos || !(ins < ra && ra <= fb + 1)) { err = "unexpected order of struct DX9V / position / fog lines"; return false; }
    const std::string w = a[2].str(), o = b[1].str() + "." + b[2].str();
    s0 = s.substr(0, ins) + kVsFunc + s.substr(ins, ra - ins) + "    const float3 lt_rel = " + w + ".xyz - C[6].xyz; const float lt_wy = " + w + ".y;   // look_terrain\n" +
         s.substr(ra, fe - ra) + "    " + o + " = lt_fog(" + o + ", lt_rel, lt_wy, g_fix.z);   // look_terrain (stock: the game's fog only)\n" + s.substr(fe);
    return true;
}
static const char* relOf(const std::string& file) {   // file = "bterrain2b0T3.pso.hlsl" or the shader name "bterrain2b0T3.pso" (no allocation: per draw)
    if (file.compare(0, 8, "bterrain") != 0) return nullptr;
    for (auto& t : kTargets) {
        const size_t n = std::strlen(t[0]);
        if (file.size() <= n || file.compare(0, n, t[0]) != 0) continue;
        const std::string_view rest(file.data() + n, file.size() - n);
        if (rest == "T3.pso" || rest == "F3.pso" || rest == "T3.pso.hlsl" || rest == "F3.pso.hlsl") return t[1];
    }
    return nullptr;
}
static bool isTarget(const std::string& file) { return relOf(file) != nullptr; }

// The patched text of level 1 / 2; false (text unchanged, err set) when the stock text is not the expected one.
static bool patch(std::string& s0, const std::string& file, int level, std::string& err) {
    const char* rel = relOf(file);
    if (!rel || level <= 0) return true;   // Off / not a target: the stock text untouched
    // lookrender_lx 23.12: the shipped texts (assets/shaders/shaders_sm5) are CRLF and the patterns below are LF: the patch works on the text
    // without CR and gives the LF text (s0 untouched when refused)
    std::string s; s.reserve(s0.size()); for (const char c : s0) if (c != '\r') s += c;
    static const std::regex fogRe(kFogRe), clipRe(kClipRe);
    const size_t cb = s.find(kCbOld);
    if (cb == std::string::npos || s.find(kCbOld, cb + 1) != std::string::npos) { err = "cbFix declaration not found once"; return false; }
    const size_t ins = s.find(kInsertBefore);
    if (ins == std::string::npos) { err = "struct DX9V not found"; return false; }
    std::smatch m, mc;
    if (!std::regex_search(s, m, fogRe)) { err = "fog lines not found"; return false; }
    { std::string rest = m.suffix().str(); std::smatch m2; if (std::regex_search(rest, m2, fogRe)) { err = "fog lines found twice"; return false; } }
    if (!std::regex_search(s, mc, clipRe)) { err = "water clip not found"; return false; }
    { std::string rest = mc.suffix().str(); std::smatch m2; if (std::regex_search(rest, m2, clipRe)) { err = "water clip found twice"; return false; } }
    if (s.find("    " + m[6].str() + ".xyz = (" + m[2].str() + ".xyzw * " + m[3].str() + ".xyzw).xyz;\n") == std::string::npos) { err = "albedo * light line not found"; return false; }
    const std::string wy = mc[1].str() + "." + mc[2].str();
    const std::string call = "\n    " + m[1].str() + ".xyz = lt_shade(" + m[2].str() + ".xyz, " + m[3].str() + ".xyz, " + m[4].str() + ".xyz, " + m[5].str() + ".x, " + rel + ", " + wy +
                             ");   // look_terrain (stock: lerp(albedo * light, fog colour, fog))\n";
    const size_t at = (size_t)m.position(0), len = (size_t)m.length(0);
    if (!(cb < ins && ins < at)) { err = "unexpected order of cbFix / struct DX9V / fog lines"; return false; }
    std::string out = s.substr(0, cb) + kCbNew + s.substr(cb + sizeof kCbOld - 1, ins - cb - (sizeof kCbOld - 1));
    out += "#define LT_LEVEL " + std::to_string(level) + "\n" + kFuncs;
    out += s.substr(ins, at - ins) + call + s.substr(at + len);
    s0.swap(out);
    return true;
}
// compileCached: the level this file is compiled at (0 = stock text, stock cache names); a file whose patch failed once stays stock
static std::mutex g_failMu; static std::set<std::string> g_failed;
static int levelFor(const std::string& file) {
    const int lv = g_level.load();
    if (lv <= 0) return 0;
    const bool vs = !isTarget(file) && isVsTarget(file);   // one VS text for both levels: 1
    if (!vs && !isTarget(file)) return 0;
    std::lock_guard<std::mutex> l(g_failMu);
    return g_failed.count(file) ? 0 : vs ? 1 : lv;
}
// 1 / haze distance of the land and what stands on it: hazeM = the sea's haze distance (0 = 8 km). kLand < 1: the land already has the game's fog
// under the haze and the far ridges must stay readable as layers.
static constexpr float kLand = 0.4f;
static float hazeOf(float hazeM) { return kLand / (hazeM > 1.f ? hazeM : 8000.f); }
static void failed(const std::string& file) { std::lock_guard<std::mutex> l(g_failMu); g_failed.insert(file); }
// prepareDraw, on a draw with a target PS (level > 0): g_look; dt = cElapsedTime (PSC[34].x), eye = VSC[6] (the terrain VS's eye), hazeM = the
// sea's haze distance (0 = none)
static void psConst(float dt, uint32_t frame, const float eye[4], float hazeM) {
    static double t = 0.0; static uint32_t last = ~0u;
    if (frame != last) { last = frame; if (dt >= 0.f && dt < 0.5f) t += dt; }
    float v[4] = {(float)std::fmod(t, 3600.0), hazeOf(hazeM), eye[0], eye[2]};
    for (float& x : v) if (!std::isfinite(x)) x = 0.f;
    for (int i = 0; i < 4; i++) g_look[i] = v[i];
}
}   // namespace lookt
