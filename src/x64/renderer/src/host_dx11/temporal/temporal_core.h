// temporal_core.h - the temporal foundation of the r4 renderer (taa 22/12): what every temporal upscaler needs, without D3D.
// Header only, no state, so renderer/tests/temporal_test.cpp checks exactly what the host runs.
//   - upscaler / quality words of d3d9.ini ([d3d9] upscaler=off|fsr1|taa|fsr2|dlss, upscaler_quality=native|quality|balanced|performance|ultra;
//     [v] dlss=off|quality|balanced|performance: DLSS asked at that quality, wins over upscaler=)
//   - availability: every backend is probed before use (Windows and Linux); unavailable -> next in dlss -> fsr2 -> taa -> fsr1 -> off, one log line
//   - sub-pixel jitter (Halton 2,3), phase count as FSR2 / DLSS want it (8 * (display / render)^2)
//   - matrices in the game's register convention (row i of a VS constant block = row i of the matrix, clip_i = dot(row_i, v))
//   - camera motion vector of a pixel from its depth (the reference of PS_CameraMV in temporal.hlsl)
//   - object tracker: previous-frame world matrix of a draw (key = mesh, nearest translation among the copies of last frame)
// Motion vector convention (FSR2 and DLSS both take it with a scale): mv = uv_previous - uv_current, uv in [0,1] of the render target,
// unjittered. FSR2: motionVectorScale = (renderW, renderH) (pixels); DLSS: InMVScaleX/Y = renderW/H. Jitter is in render pixels,
// +x right, +y down (the D3D11 viewport moves by it), handed to both as is (FSR2 jitterOffset, DLSS InJitterOffsetX/Y).
#pragma once
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <cctype>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>

namespace temporal {

// ---- upscaler and quality words
enum Upscaler : int { U_OFF = 0, U_FSR1 = 1, U_TAA = 2, U_FSR2 = 3, U_DLSS = 4, U_COUNT = 5 };
inline const char* upscalerName(int u) { static const char* n[U_COUNT] = {"off", "fsr1", "taa", "fsr2", "dlss"}; return u >= 0 && u < U_COUNT ? n[u] : "?"; }
inline std::string lowerTrim(const char* s) {
    std::string t; if (!s) return t;
    for (const char* p = s; *p && *p != ';' && *p != ','; ++p) if (!isspace((unsigned char)*p)) t += (char)tolower((unsigned char)*p);
    return t;
}
// word or number; -1 = not given / not understood (the caller keeps its default)
inline int parseUpscaler(const char* s) {
    const std::string t = lowerTrim(s); if (t.empty()) return -1;
    if (isdigit((unsigned char)t[0])) { const int v = atoi(t.c_str()); return v >= 0 && v < U_COUNT ? v : -1; }
    for (int i = 0; i < U_COUNT; i++) if (t == upscalerName(i)) return i;
    if (t == "none" || t == "0ff") return U_OFF;
    return -1;
}
// quality modes (the ratios FSR2 and DLSS use): native = 1.0 (DLAA / TAA only), quality 1.5, balanced 1.7, performance 2.0, ultra 3.0
enum Quality : int { Q_NATIVE = 0, Q_QUALITY = 1, Q_BALANCED = 2, Q_PERFORMANCE = 3, Q_ULTRA = 4, Q_COUNT = 5 };
inline const char* qualityName(int q) { static const char* n[Q_COUNT] = {"native", "quality", "balanced", "performance", "ultra"}; return q >= 0 && q < Q_COUNT ? n[q] : "?"; }
inline int parseQuality(const char* s) {
    const std::string t = lowerTrim(s); if (t.empty()) return -1;
    if (isdigit((unsigned char)t[0])) { const int v = atoi(t.c_str()); return v >= 0 && v < Q_COUNT ? v : -1; }
    for (int i = 0; i < Q_COUNT; i++) if (t == qualityName(i)) return i;
    if (t == "dlaa") return Q_NATIVE;
    if (t == "ultra_performance" || t == "ultraperformance") return Q_ULTRA;
    return -1;
}
// [v] dlss=off|quality|balanced|performance (or 0..3), the Options menu's DLSS row (dlss_linux 23/12). Not off = DLSS asked at that quality and it
// wins over upscaler= / upscaler_quality= (the fallback chain dlss -> fsr2 -> taa -> fsr1 -> off keeps that quality = render size). -1 = not given.
inline int parseDlss(const char* s) {
    const std::string t = lowerTrim(s); if (t.empty()) return -1;
    if (isdigit((unsigned char)t[0])) { const int v = atoi(t.c_str()); return v >= 0 && v <= 3 && t.size() == 1 ? v : -1; }
    if (t == "off" || t == "0ff" || t == "none") return 0;
    if (t == "quality") return 1;
    if (t == "balanced") return 2;
    if (t == "performance") return 3;
    return -1;
}
inline int dlssQuality(int level) { return level == 1 ? Q_QUALITY : level == 2 ? Q_BALANCED : level == 3 ? Q_PERFORMANCE : -1; }   // -1: dlss off / not given
// want / quality after upscaler= and upscaler_quality= were read (quality -1 = not given): a dlss level that is not off replaces both
inline void applyDlss(int level, int& want, int& quality) { if (dlssQuality(level) >= 0) { want = U_DLSS; quality = dlssQuality(level); } }
// the DLSS runtime file NGX loads (the SDK's lib/<os>/rel): Linux libnvidia-ngx-dlss.so.<version> (version in the name; not dlssd / dlssg, the
// ray reconstruction / frame generation ones), Windows nvngx_dlss.dll (any case). Checked before NGX starts: without it DLSS cannot run.
inline bool isDlssRuntimeName(const char* f, bool linuxName) {
    if (!f) return false;
    if (linuxName) { static const char k[] = "libnvidia-ngx-dlss.so"; const size_t n = sizeof k - 1; return strncmp(f, k, n) == 0 && (f[n] == 0 || f[n] == '.'); }
    std::string t; for (const char* p = f; *p; ++p) t += (char)tolower((unsigned char)*p);
    return t == "nvngx_dlss.dll";
}
inline float qualityRatio(int q) { static const float r[Q_COUNT] = {1.f, 1.5f, 1.7f, 2.f, 3.f}; return q >= 0 && q < Q_COUNT ? r[q] : 1.f; }
inline uint32_t renderSize(uint32_t display, int q) { return (std::max)(1u, (uint32_t)std::lround(display / qualityRatio(q))); }
// Mip LOD bias of the scene's textures under a temporal upscaler: log2(render / display), minus 1 for DLSS and FSR 2, as both vendors' guides ask: without it
// the textures come from the mips of the small render size. TAA has no such advice: the size alone. Measured (IJN11 at night, frame 120, 1080p Quality): next
// to no difference (picture detail 5.854 -> 5.862). It is NOT what makes distant moving ships soft: that was the limit on object vectors, see kObjectPx1000 below.
inline float mipBiasRatio(int run, float ratio) { return run < U_TAA ? 0.f : -std::log2((std::max)(1.f, ratio)) - (run == U_DLSS || run == U_FSR2 ? 1.f : 0.f); }   // ratio = output / render width
inline float mipBias(int run, int q) { return mipBiasRatio(run, qualityRatio(q)); }

// ---- scaling 25.12: the size of the finished picture. ONE step from the drawn scene to the pixels of the window: the game thinks in its own resolution (game), draws
// the scene at `render`, and the picture (upscaler, HUD, text) is made at the size that is really shown (window: shownSize; 0 = not known: the game's size). Before, the
// upscaler stopped at the game's size and a plain filter stretched that once more: 2560x1440 -> 3840x2160 -> 5120x2880 on a desktop scaled to 150 %.
struct Size2 { uint32_t w = 0, h = 0; bool operator==(const Size2& o) const { return w == o.w && h == o.h; } bool operator!=(const Size2& o) const { return !(*this == o); } };
// a scaled Linux desktop (GNOME on X11, 125 / 150 / 175 %) is a bigger picture (desk, 5120x2880) that the driver scales down to the panel (3840x2160). A window that fills it
// is best given a picture of the panel's own pixels, spread by repeating them: the driver's scaling then undoes the spreading. Anything finer is only blurred away again
// (measured: ship sharpness 10.1 against 9.1 for a 5120x2880 picture, 10.9 for a panel shown as it is) and costs an upscale to 1.8 times the pixels.
inline bool panelPixels(Size2 window, Size2 desk, Size2 panel) { return panel.w && panel.h && window == desk && desk.w > panel.w && desk.h > panel.h; }
inline Size2 shownSize(Size2 window, Size2 desk, Size2 panel) { return panelPixels(window, desk, panel) ? panel : window; }
inline float maxUpscale(int run) { return run == U_DLSS ? 2.f : 3.f; }   // DLSS takes no less than half of its output outside its fixed Ultra mode; FSR 2 no less than a third
inline Size2 outputSize(Size2 game, Size2 render, Size2 window, int run) {
    if (!window.w || !window.h) return game;
    auto one = [&](uint32_t r, uint32_t w) { return (std::min)((std::max)(w, r), (uint32_t)((float)r * maxUpscale(run))); };   // never smaller than the scene, never more than the upscaler can
    return {one(render.w, window.w), one(render.h, window.h)};
}
inline Size2 renderSize2(Size2 game, float scale) { return {(std::max)(1u, (uint32_t)std::lround(game.w * scale)), (std::max)(1u, (uint32_t)std::lround(game.h * scale))}; }
inline int qualityOf(uint32_t renderW, uint32_t outW) {   // the quality word that fits what is really scaled (DLSS wants it with the sizes)
    const float s = outW ? (float)renderW / (float)outW : 1.f; return s > 0.95f ? Q_NATIVE : s > 0.62f ? Q_QUALITY : s > 0.54f ? Q_BALANCED : s > 0.42f ? Q_PERFORMANCE : Q_ULTRA;
}

// ---- availability. A probe fills one entry per backend; resolve() walks the fallback chain from the wanted one.
struct Avail { bool ok[U_COUNT] = {true, false, false, false, false}; std::string why[U_COUNT]; };
// fallback order (owner 22/12): dlss -> fsr2 -> taa -> fsr1 -> off
inline int nextFallback(int u) { switch (u) { case U_DLSS: return U_FSR2; case U_FSR2: return U_TAA; case U_TAA: return U_FSR1; case U_FSR1: return U_OFF; default: return U_OFF; } }
// the backend to run for `want`; *chain gets "dlss (why) -> fsr2 (why) -> taa" for the log line
inline int resolve(int want, const Avail& a, std::string* chain = nullptr) {
    int u = want < 0 || want >= U_COUNT ? U_OFF : want;
    if (chain) chain->clear();
    while (u != U_OFF && !a.ok[u]) {
        if (chain) { *chain += upscalerName(u); *chain += " ("; *chain += a.why[u].empty() ? "unavailable" : a.why[u]; *chain += ") -> "; }
        u = nextFallback(u);
    }
    if (chain) *chain += upscalerName(u);
    return u;
}
// DLSS gives up for the session (fallback chain): it never worked, or kBad evaluations in a row gave no picture. In DXVK's command stream NGX answers a frame
// late: evaluate() hands out its picture before NGX has said anything of it, so frames shown prove nothing. good = the evaluations NGX has confirmed.
struct DlssWatch {
    static constexpr uint32_t kBad = 30;
    uint64_t seen = 0; uint32_t bad = 0;
    bool giveUp(bool feature, uint64_t good) { if (good != seen) { seen = good; bad = 0; } return !feature || good == 0 || ++bad >= kBad; }   // on an evaluate() without a picture
};
// host caps word for the menu (R4Header::reserved[kUpscalerCapsIndex]; 36 is free: 0..6 ocean mailbox, 16..31 perf, 37 r7s caps):
// bits 0..4 = backend available (U_* index), bits 8..11 = backend running, bit 15 = word valid
// 32 / 33: the game's resolution and the size really shown (packSize), for the sizes in the menu
constexpr uint32_t kGameSizeIndex = 32, kShownSizeIndex = 33; inline uint32_t packSize(Size2 s) { return s.w << 16 | (s.h & 0xFFFFu); } inline Size2 unpackSize(uint32_t v) { return {v >> 16, v & 0xFFFFu}; }
constexpr uint32_t kUpscalerCapsIndex = 36, kCapsValid = 1u << 15;
inline uint32_t capsWord(const Avail& a, int running) { uint32_t w = kCapsValid | ((uint32_t)(running & 15) << 8); for (int i = 0; i < U_COUNT; i++) if (a.ok[i]) w |= 1u << i; return w; }

// ---- jitter
inline float halton(uint32_t index, uint32_t base) {   // index >= 1
    float f = 1.f, r = 0.f;
    while (index > 0) { f /= (float)base; r += f * (float)(index % base); index /= base; }
    return r;
}
// FSR2 ffxFsr2GetJitterPhaseCount: 8 * (display / render)^2, at least 8
inline uint32_t phaseCount(uint32_t renderW, uint32_t displayW) { const float r = (float)displayW / (float)(std::max)(1u, renderW); return (std::max)(8u, (uint32_t)std::ceil(8.f * r * r)); }
// jitter of frame n in render pixels, each component in [-0.5, 0.5)
inline void jitter(uint32_t frame, uint32_t phases, float& x, float& y) {
    const uint32_t i = (frame % (std::max)(1u, phases)) + 1;
    x = halton(i, 2) - 0.5f; y = halton(i, 3) - 0.5f;
}

// ---- matrices (row-major 4x4, rows = VS constant registers)
struct M4 { float m[16]; };
inline M4 mul(const M4& a, const M4& b) { M4 r{}; for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) { float s = 0; for (int k = 0; k < 4; k++) s += a.m[i * 4 + k] * b.m[k * 4 + j]; r.m[i * 4 + j] = s; } return r; }
inline void xform(const M4& a, const float v[4], float o[4]) { for (int i = 0; i < 4; i++) o[i] = a.m[i * 4] * v[0] + a.m[i * 4 + 1] * v[1] + a.m[i * 4 + 2] * v[2] + a.m[i * 4 + 3] * v[3]; }
inline bool finite(const M4& a) { for (float f : a.m) if (!std::isfinite(f)) return false; return true; }
inline M4 identity() { M4 r{}; r.m[0] = r.m[5] = r.m[10] = r.m[15] = 1.f; return r; }
inline bool inverseD(const M4& in, double out[16]) {
    double a[4][8];
    for (int i = 0; i < 4; i++) for (int j = 0; j < 8; j++) a[i][j] = j < 4 ? in.m[i * 4 + j] : (j - 4 == i ? 1.0 : 0.0);
    for (int c = 0; c < 4; c++) {
        int p = c; for (int r = c + 1; r < 4; r++) if (std::fabs(a[r][c]) > std::fabs(a[p][c])) p = r;
        if (std::fabs(a[p][c]) < 1e-20) return false;
        if (p != c) for (int j = 0; j < 8; j++) std::swap(a[p][j], a[c][j]);
        const double d = a[c][c]; for (int j = 0; j < 8; j++) a[c][j] /= d;
        for (int r = 0; r < 4; r++) if (r != c) { const double f = a[r][c]; if (f != 0) for (int j = 0; j < 8; j++) a[r][j] -= f * a[c][j]; }
    }
    for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) out[i * 4 + j] = a[i][j + 4];
    for (int i = 0; i < 16; i++) if (!std::isfinite((float)out[i])) return false;
    return true;
}
inline bool inverse(const M4& in, M4& out) { double d[16]; if (!inverseD(in, d)) return false; for (int i = 0; i < 16; i++) out.m[i] = (float)d[i]; return true; }
// a * b in double, rounded once at the end. rtx3080 24.12: the terms of a view-projection and of its inverse some km from the map's origin nearly
// cancel; every step of that sum done in float (shader or CPU) leaves noise of a good part of a pixel in the motion vectors
template <class A, class B> inline M4 mulD(const A* a, const B* b) {
    M4 r{}; for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) { double s = 0; for (int k = 0; k < 4; k++) s += (double)a[i * 4 + k] * (double)b[k * 4 + j]; r.m[i * 4 + j] = (float)s; } return r;
}
// this frame's clip space -> last frame's (PS_CameraMV g_reproj); a camera that stands still gives the identity
inline bool reprojection(const M4& curVP, const M4& prevVP, M4& out) { double inv[16]; if (!inverseD(curVP, inv)) return false; out = mulD(prevVP.m, inv); return finite(out); }
// shimmer 25.12: this frame's clip position of a point fixed to a mesh -> last frame's, the mesh and the camera both moved (PS_RigidVel); double as above
inline bool rigidReprojection(const float curW[16], const float prevW[16], const M4& curVP, const M4& prevVP, M4& out) {
    M4 w; for (int i = 0; i < 16; i++) w.m[i] = curW[i];
    double iw[16], iv[16], a[16], b[16], c[16]; if (!inverseD(w, iw) || !inverseD(curVP, iv)) return false;
    auto mulTo = [](const auto* x, const double* y, double* o) { for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) { double q = 0; for (int n = 0; n < 4; n++) q += (double)x[i * 4 + n] * y[n * 4 + j]; o[i * 4 + j] = q; } };
    mulTo(iw, iv, a); mulTo(prevW, a, b); mulTo(prevVP.m, b, c); for (int i = 0; i < 16; i++) out.m[i] = (float)c[i];
    return finite(out);
}
// D3D perspective, row-vector-free form (clip = P * view_pos), left-handed, depth 0..1 (what the game's cViewProjMat holds)
inline M4 perspective(float fovY, float aspect, float zn, float zf) {
    M4 r{}; const float ys = 1.f / std::tan(fovY * 0.5f), xs = ys / aspect;
    r.m[0] = xs; r.m[5] = ys; r.m[10] = zf / (zf - zn); r.m[11] = -zn * zf / (zf - zn); r.m[14] = 1.f; return r;
}
// view of an eye at e looking along yaw (radians about +y, 0 = +z)
inline M4 lookYaw(const float e[3], float yaw) {
    const float c = std::cos(yaw), s = std::sin(yaw);
    M4 r = identity(); // rows: right, up, forward
    r.m[0] = c; r.m[1] = 0; r.m[2] = -s; r.m[4] = 0; r.m[5] = 1; r.m[6] = 0; r.m[8] = s; r.m[9] = 0; r.m[10] = c;
    for (int i = 0; i < 3; i++) r.m[i * 4 + 3] = -(r.m[i * 4] * e[0] + r.m[i * 4 + 1] * e[1] + r.m[i * 4 + 2] * e[2]);
    return r;
}
inline M4 translation(float x, float y, float z) { M4 r = identity(); r.m[3] = x; r.m[7] = y; r.m[11] = z; return r; }

// ---- camera motion: pixel uv (unjittered, 0..1, +v down) with depth z (0..1) -> uv_prev - uv
inline bool cameraMotion(const M4& invCurVP, const M4& prevVP, float u, float v, float z, float& mx, float& my) {
    const float ndc[4] = {u * 2.f - 1.f, 1.f - v * 2.f, z, 1.f};
    float w[4]; xform(invCurVP, ndc, w); if (std::fabs(w[3]) < 1e-30f) return false;
    for (float& c : w) c /= w[3];
    float p[4]; xform(prevVP, w, p); if (p[3] <= 1e-30f) { mx = my = 0; return false; }
    const float pu = (p[0] / p[3]) * 0.5f + 0.5f, pv = 0.5f - (p[1] / p[3]) * 0.5f;
    mx = pu - u; my = pv - v; return true;
}
// projected uv and depth of a world point through a view-projection
inline bool project(const M4& vp, const float wp[3], float& u, float& v, float& z) {
    const float p4[4] = {wp[0], wp[1], wp[2], 1.f}; float c[4]; xform(vp, p4, c); if (c[3] <= 1e-6f) return false;
    u = c[0] / c[3] * 0.5f + 0.5f; v = 0.5f - c[1] / c[3] * 0.5f; z = c[2] / c[3]; return true;
}

// ---- object tracker: world matrix of the same draw last frame
// key = what makes a mesh (VB, IB, start index, primitives, VS); several copies of one mesh in a frame (two equal destroyers, a salvo of shells)
// get the previous copy whose translation is nearest, each previous copy used once. No match (new object) -> its own world (camera motion only).
struct ObjectTracker {
    struct Seen { float w[16]; bool used; };
    std::unordered_map<uint64_t, std::vector<Seen>> prev, cur;
    float maxJump = 1e9f;   // a match farther than this is a different object (units of the world matrix)
    // world = 4 rows of 4 (the VS registers); prevOut gets the previous world (or world itself); returns true when a previous copy was found
    bool track(uint64_t key, const float world[16], float prevOut[16]) {
        cur[key].push_back(Seen{}); memcpy(cur[key].back().w, world, 64);
        auto it = prev.find(key); int best = -1; float bd = maxJump * maxJump;
        if (it != prev.end()) for (int i = 0; i < (int)it->second.size(); i++) {
            const Seen& s = it->second[i]; if (s.used) continue;
            const float dx = s.w[3] - world[3], dy = s.w[7] - world[7], dz = s.w[11] - world[11], d = dx * dx + dy * dy + dz * dz;
            if (d <= bd) { bd = d; best = i; }
        }
        if (best < 0) { memcpy(prevOut, world, 64); return false; }
        it->second[best].used = true; memcpy(prevOut, it->second[best].w, 64); return true;
    }
    void endFrame() { prev.swap(cur); cur.clear(); for (auto& [k, v] : prev) for (auto& s : v) s.used = false; }
    void reset() { prev.clear(); cur.clear(); }
};
// look_dlss 24.12, distant moving ships were soft with DLSS and FSR 2: a mesh got a vector of its own only from 0.10 px a frame. A ship at 5 km and 15 m/s moves
// 0.055 px a frame (1080p Quality, 60 fps): it kept the camera's vector, and the error adds up over all the frames the upscaler keeps. In IJN11 48 % of the
// moved meshes (405 a frame) fell under it, others of the same ship did not: the comb look. Measured with FSR 2 (tests/temporal_test.cpp, mean error of the picture,
// still 0.026): no vector at 0.002 px a frame 0.037, 0.005 px 0.079, 0.01 px 0.153, 0.08 px 0.330; with vectors 0.027 .. 0.070.
inline constexpr int kObjectPx1000 = 1;   // [v] taa_object_px default: smaller moves than this keep the camera's vector, 1/1000 render pixel a frame; 0 = no object vectors at all
// eps is relative: 1e-5 took a move of 0.1 m at 10 km from the map's origin for standing still; 5e-7 is 4 steps of a float
inline bool sameWorld(const float a[16], const float b[16], float eps = 5e-7f) { for (int i = 0; i < 16; i++) if (std::fabs(a[i] - b[i]) > eps * (1.f + std::fabs(a[i]))) return false; return true; }

// ---- the inputs every backend gets (opaque handles: ID3D11ShaderResourceView* on Windows / DXVK)
struct UpscaleInputs {
    void *color = nullptr, *depth = nullptr, *motion = nullptr, *reactive = nullptr, *output = nullptr;   // output: UAV/RTV of the backend
    uint32_t renderW = 0, renderH = 0, displayW = 0, displayH = 0;
    float jitterX = 0, jitterY = 0;            // render pixels, +x right, +y down
    float mvScaleX = 1, mvScaleY = 1;          // multiply mv (uv units) by this for pixels: = renderW / renderH
    float sharpness = 0.5f, frameMs = 16.7f;
    bool reset = false, depthInverted = false, hdr = false;
};

}  // namespace temporal
