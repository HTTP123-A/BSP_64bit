// phy_phyc.h - [physics] phyc switch: the physics_port entries as thin adapters over phyc:: (clean/phys_clean.h).
// stage11_wire_1412 agent A (14/12/2026). CHUA THU trong game.
//
// g_phyc_mode (set ONCE by ultra::physport::Install before any hook, or by the Unicorn harness):
//   0 = today's code (phy_dispatch.h dispatch0, untouched); 1 = the wired entries below run phyc:: (bit-exact vs exe at
//   PC24 and PC53 in the stage11_math harness); 2 = compare: old body first, its outputs snapshotted, the output memory
//   put back to the inputs, phyc:: body on the same inputs, bit compare (NaN by bits), then the OLD outputs are written
//   back and the OLD eax / st0 returned (the game keeps today's result). First 20 differences go to g_phyc_log.
// Adapters: raw u32 loads (e.r32) into the phyc structs (memcpy, no float by value -> sNaN bits kept), phyc::fn<R> with
// R = float at PC24 / double at PC53 (pc_mode(), set by the caller's PcScope), stores in exe order (e.w32).
// Wired: B650B0 B65BA0 B999F0 B651E0 C48170 C51740 6D2040 9F9ED0 99B940 9D80C0 (the entries phy::dispatch owns).
// Not wired (no physics_port entry, owned by x32 lift / dyn_physics_lift): C482B0 9D92E0 C37F40 C31FC0 C35360 401FE0.
#pragma once
#include "../clean/phys_clean.h"
#include <atomic>
#include <cstdio>
#include <vector>

namespace phy {

inline int g_phyc_mode = 0;                         // 0 | 1 | 2, see above
inline std::atomic<long long> g_phyc_calls{0};      // calls that went through a phyc adapter (mode 1 and 2)
inline std::atomic<long long> g_phyc_diff{0};       // mode 2: calls where old != phyc (any output bit)
inline std::atomic<int> g_phyc_logged{0};           // lines written to g_phyc_log (max 20)
inline void (*g_phyc_log)(const char* line) = nullptr;
constexpr int kPhycFns = 10;
constexpr u32 kPhycFn[kPhycFns] = {::game::exe::fn::weapons::Plane_Normalize, ::game::exe::fn::planes::BSP_Plane_Transform, ::game::exe::fn::planes::BSP_Plane_IntersectSegment, ::game::exe::fn::planes::BSP_NativePlaneSet_ClassifySphere, ::game::exe::fn::ships::DYN_ConvexHull_TriangleNormal_00C48170,
                                   ::game::exe::fn::ships::DYN_ConvexHull_PointAboveTriangle_00C51740, ::game::exe::fn::shared::AirField_GetHeading, ::game::exe::fn::planes::BSP_PilotBot_CommandPitchToPoint_Provisional, ::game::exe::fn::planes::BSP_PilotAvoidBands_Search, ::game::exe::fn::ships::BSP_ShipAi_ObstacleNodePointInNearBox};
inline std::atomic<long long> g_phyc_fn_diff[kPhycFns];   // per-function differences (mode 2)

inline int phyc_index(u32 fn) {
    for (int i = 0; i < kPhycFns; ++i) if (kPhycFn[i] == fn) return i;
    return -1;
}

namespace phyc_ad {
using mgf::Mat44f;
using mgf::Vec2f;
using mgf::Vec3f;
using mgf::Vec4f;

template <class T, class E> inline T load(E& e, u32 a) {   // raw dwords -> struct (bits kept)
    static_assert(sizeof(T) % 4 == 0, "dword struct");
    u32 w[sizeof(T) / 4];
    for (u32 i = 0; i < sizeof(T) / 4; ++i) w[i] = e.r32(a + 4 * i);
    T t;
    std::memcpy(&t, w, sizeof(T));
    return t;
}
template <class T, class E> inline void store(E& e, u32 a, const T& t) {   // dword by dword, ascending (exe order)
    u32 w[sizeof(T) / 4];
    std::memcpy(w, &t, sizeof(T));
    for (u32 i = 0; i < sizeof(T) / 4; ++i) e.w32(a + 4 * i, w[i]);
}
template <class E> inline float ldf(E& e, u32 a) { return mgf::float_of(e.r32(a)); }

// one wired entry at precision R. a = the dispatch args (same slots as dispatch0). Returns 0 (handled).
template <class R, class E>
int run(E& e, u32 fn, u32 self, const u32* a, int n, u32* eax, float* st0) {
    auto A = [&](int i) { return i < n ? a[i] : 0u; };
    *eax = 0;
    *st0 = 0.0f;
    switch (fn) {
    case ::game::exe::fn::weapons::Plane_Normalize: {   // Plane_Normalize(ecx = plane) in place -> eax = plane
        Vec4f p = load<Vec4f>(e, self);
        phyc::plane_normalize<R>(p);
        store(e, self, p);
        *eax = self;
        return 0;
    }
    case ::game::exe::fn::planes::BSP_Plane_Transform: {   // Plane_Transform(ecx = plane, [4] out, [8] M) -> eax = out
        const Vec4f pl = load<Vec4f>(e, self);
        const Mat44f M = load<Mat44f>(e, A(1));
        Vec4f out;
        phyc::plane_transform<R>(out, pl, M);
        store(e, A(0), out);
        *eax = A(0);
        return 0;
    }
    case ::game::exe::fn::planes::BSP_Plane_IntersectSegment: {   // Plane_IntersectSegment(ecx = plane, [4] out, [8] p0, [C] p1) -> eax = out
        const Vec4f pl = load<Vec4f>(e, self);
        const Vec3f p0 = load<Vec3f>(e, A(1)), p1 = load<Vec3f>(e, A(2));
        Vec3f out;
        phyc::plane_intersect_segment<R>(out, pl, p0, p1);
        store(e, A(0), out);
        *eax = A(0);
        return 0;
    }
    case ::game::exe::fn::planes::BSP_NativePlaneSet_ClassifySphere: {   // NativePlaneSet_ClassifySphere(ecx = set, [4] sphere*, [8] mask) -> eax; count +140h, stride 14h
        const int count = (int)e.r32(self + 0x140);
        if (count <= 0) { *eax = A(1); return 0; }
        const Vec4f s = load<Vec4f>(e, A(0));
        phyc::PlaneRecord fixed[16];
        std::vector<phyc::PlaneRecord> big;
        phyc::PlaneRecord* pr = fixed;
        if (count > 16) { big.resize((size_t)count); pr = big.data(); }   // inline array holds 16; exe has no cap
        for (int i = 0; i < count; ++i) pr[i] = load<phyc::PlaneRecord>(e, self + 0x14u * (u32)i);
        *eax = phyc::classify_sphere<R>(pr, count, s, A(1));
        return 0;
    }
    case ::game::exe::fn::ships::DYN_ConvexHull_TriangleNormal_00C48170: {   // ConvexHull_TriangleNormal(ecx = a, eax = b, edx = c, esi = out) -> eax = out; args {b, c, out}
        const Vec3f pa = load<Vec3f>(e, self), pb = load<Vec3f>(e, A(0)), pc = load<Vec3f>(e, A(1));
        Vec3f out;
        phyc::triangle_normal<R>(out, pa, pb, pc);
        store(e, A(2), out);
        *eax = A(2);
        return 0;
    }
    case ::game::exe::fn::ships::DYN_ConvexHull_PointAboveTriangle_00C51740: {   // ConvexHull_PointAboveTriangle(ecx = int tri[3], edx = verts, ebx = p, [4] eps); args {edx, ebx, eps}
        const u32 i0 = e.r32(self), i1 = e.r32(self + 4), i2 = e.r32(self + 8);
        const Vec3f v0 = load<Vec3f>(e, A(0) + 12u * i0), v1 = load<Vec3f>(e, A(0) + 12u * i1),
                    v2 = load<Vec3f>(e, A(0) + 12u * i2), p = load<Vec3f>(e, A(1));
        *eax = phyc::point_above_triangle<R>(v0, v1, v2, p, mgf::float_of(A(2))) ? 1u : 0u;
        return 0;
    }
    case ::game::exe::fn::shared::AirField_GetHeading:   // AirField_GetHeading(ecx = field) -> ST0 = atan2(+94h, +9Ch)
        *st0 = phyc::airfield_heading(ldf(e, self + 0x94), ldf(e, self + 0x9C));
        return 0;
    case ::game::exe::fn::planes::BSP_PilotBot_CommandPitchToPoint_Provisional: {   // PilotBot_CommandPitchToPoint(ecx = ctx, a, b): [[ctx]+18h]+2BCh = min(h, limit), +2D0h = 2
        const u32 c = e.r32(self), t8 = e.r32(c + 8), bot = e.r32(c + 0x18);
        const float r = phyc::pitch_command<R>(mgf::float_of(A(0)), mgf::float_of(A(1)), ldf(e, t8 + 0x1E4));
        e.w32(bot + 0x2BC, mgf::bits_of(r));
        e.w32(bot + 0x2D0, 2);
        *eax = t8 + 0x1E4;   // exe leaves &limit in eax (same as phy_flight1.h pilot_command_pitch)
        return 0;
    }
    case ::game::exe::fn::planes::BSP_PilotAvoidBands_Search: {   // PilotAvoidBands_Search(ecx = bands, [4] float* v) -> al; count +C4h, bands at +4 (8 bytes)
        const int count = (int)e.r32(self + 0xC4);
        if (count <= 0) { *eax = 1; return 0; }
        phyc::AvoidBand fixed[24];
        std::vector<phyc::AvoidBand> big;
        phyc::AvoidBand* b = fixed;
        if (count > 24) { big.resize((size_t)count); b = big.data(); }   // Insert keeps <= 24
        for (int i = 0; i < count; ++i) b[i] = load<phyc::AvoidBand>(e, self + 4 + 8u * (u32)i);
        const u32 v0 = e.r32(A(0));
        float v = mgf::float_of(v0);
        *eax = phyc::avoid_bands_search<R>(b, count, v) ? 1u : 0u;
        if (mgf::bits_of(v) != v0) e.w32(A(0), mgf::bits_of(v));   // exe writes only when it moves v
        return 0;
    }
    case ::game::exe::fn::ships::BSP_ShipAi_ObstacleNodePointInNearBox: {   // ShipAi_ObstacleNodePointInNearBox(ecx = node, [4] p) -> al; +68h disabled, box +20h..+3Ch
        if (e.r8(self + 0x68)) { *eax = 0; return 0; }
        const phyc::NearBox box = load<phyc::NearBox>(e, self + 0x20);
        const Vec2f p = load<Vec2f>(e, A(0));
        *eax = phyc::near_box_contains<R>(false, box, p) ? 1u : 0u;
        return 0;
    }
    }
    return 1;
}

// mode 2: memory each entry may write (dword ranges). Read BEFORE the old body runs (inputs only).
struct OutSpan { u32 addr, words; };
template <class E> inline int outputs(E& e, u32 fn, u32 self, const u32* a, int n, OutSpan* o) {
    auto A = [&](int i) { return i < n ? a[i] : 0u; };
    switch (fn) {
    case ::game::exe::fn::weapons::Plane_Normalize: o[0] = {self, 4}; return 1;
    case ::game::exe::fn::planes::BSP_Plane_Transform: o[0] = {A(0), 4}; return 1;
    case ::game::exe::fn::planes::BSP_Plane_IntersectSegment: o[0] = {A(0), 3}; return 1;
    case ::game::exe::fn::ships::DYN_ConvexHull_TriangleNormal_00C48170: o[0] = {A(2), 3}; return 1;
    case ::game::exe::fn::planes::BSP_PilotAvoidBands_Search: if ((int)e.r32(self + 0xC4) <= 0) return 0; o[0] = {A(0), 1}; return 1;
    case ::game::exe::fn::planes::BSP_PilotBot_CommandPitchToPoint_Provisional: {
        const u32 bot = e.r32(e.r32(self) + 0x18);
        o[0] = {bot + 0x2BC, 1}; o[1] = {bot + 0x2D0, 1}; return 2;
    }
    default: return 0;   // B651E0 C51740 6D2040 9D80C0: no memory writes (results in eax / ST0 only)
    }
}
// mode 2, first kPhycDetail DIFF lines: input words read BEFORE the old body runs. Slot 0 = self, 1..3 = a[0..2];
// only pointers the entry really dereferences, and only as many dwords as that struct has (max 4), so no new reads
// outside what old/phyc read anyway. C48170: a, b, c = 3 words each (the 9 input floats).
constexpr int kPhycDetail = 5;
struct InSnap { u32 addr[4], words[4], w[4][4]; };
inline void in_layout(u32 fn, u32 self, const u32* a, int n, InSnap& s) {
    auto A = [&](int i) { return i < n ? a[i] : 0u; };
    u32 w0 = 4, w1 = 0, w2 = 0, w3 = 0;   // dwords at self, a[0], a[1], a[2]
    switch (fn) {
    case ::game::exe::fn::planes::BSP_Plane_Transform: w1 = 4; w2 = 4; break;               // plane, out, M
    case ::game::exe::fn::planes::BSP_Plane_IntersectSegment: w1 = 3; w2 = 3; w3 = 3; break;       // plane, out, p0, p1
    case ::game::exe::fn::planes::BSP_NativePlaneSet_ClassifySphere: w1 = 4; break;                       // set, sphere
    case ::game::exe::fn::ships::DYN_ConvexHull_TriangleNormal_00C48170: w0 = 3; w1 = 3; w2 = 3; break;       // a, b, c (a[2] = out)
    case ::game::exe::fn::ships::DYN_ConvexHull_PointAboveTriangle_00C51740: w0 = 3; w1 = 3; w2 = 3; break;       // tri, verts, p (a[2] = eps, a float)
    case ::game::exe::fn::planes::BSP_PilotBot_CommandPitchToPoint_Provisional: w0 = 1; break;                       // ctx (a[0], a[1] = floats)
    case ::game::exe::fn::planes::BSP_PilotAvoidBands_Search: w1 = 1; break;                       // bands, float* v
    case ::game::exe::fn::ships::BSP_ShipAi_ObstacleNodePointInNearBox: w1 = 2; break;                       // node, vec2 p
    default: break;                                     // B650B0 plane, 6D2040 field: self only
    }
    const u32 ad[4] = {self, A(0), A(1), A(2)}, wd[4] = {w0, w1, w2, w3};
    for (int i = 0; i < 4; ++i) { s.addr[i] = ad[i]; s.words[i] = ad[i] ? wd[i] : 0u; }
}
template <class E> inline void in_read(E& e, InSnap& s) {
    for (int i = 0; i < 4; ++i) for (u32 k = 0; k < s.words[i]; ++k) s.w[i][k] = e.r32(s.addr[i] + 4 * k);
}
// appends "fmt" to buf[0..cap) at *at; never writes past cap (snprintf truncates, *at clamps)
inline void cat(char* buf, size_t cap, size_t* at, const char* fmt, u32 v) {
    if (*at >= cap) return;
    const int k = std::snprintf(buf + *at, cap - *at, fmt, v);
    if (k > 0) *at = (*at + (size_t)k < cap) ? *at + (size_t)k : cap - 1;
}
inline void log_line(int slot, const char* s) {
    if (!g_phyc_log || slot >= 20) return;
    g_phyc_log(s);
}
}  // namespace phyc_ad

// The phyc path for a wired fn. old = the today body (dispatch0). Returns what dispatch returns.
template <class E, class Old>
int phyc_entry(E& e, u32 fn, u32 self, const u32* a, int n, u32* eax, float* st0, Old old) {
    g_phyc_calls.fetch_add(1, std::memory_order_relaxed);
    const bool d = pc_mode() == PC53;
    if (g_phyc_mode != 2) return d ? phyc_ad::run<double>(e, fn, self, a, n, eax, st0) : phyc_ad::run<float>(e, fn, self, a, n, eax, st0);
    // compare: snapshot the output memory (inputs), old, snapshot, restore, new, compare, put old back
    phyc_ad::OutSpan sp[2];
    const int ns = phyc_ad::outputs(e, fn, self, a, n, sp);
    u32 in[2][4] = {}, wo[2][4] = {}, wn[2][4] = {};
    for (int s = 0; s < ns; ++s) for (u32 k = 0; k < sp[s].words; ++k) in[s][k] = e.r32(sp[s].addr + 4 * k);
    phyc_ad::InSnap is;
    const bool want = g_phyc_logged.load(std::memory_order_relaxed) < phyc_ad::kPhycDetail;
    if (want) { phyc_ad::in_layout(fn, self, a, n, is); phyc_ad::in_read(e, is); }
    u32 eo = 0, en = 0;
    float so = 0.0f, sn = 0.0f;
    const int ro = old(e, fn, self, a, n, &eo, &so);
    for (int s = 0; s < ns; ++s) for (u32 k = 0; k < sp[s].words; ++k) wo[s][k] = e.r32(sp[s].addr + 4 * k);
    for (int s = 0; s < ns; ++s) for (u32 k = 0; k < sp[s].words; ++k) e.w32(sp[s].addr + 4 * k, in[s][k]);
    if (d) phyc_ad::run<double>(e, fn, self, a, n, &en, &sn); else phyc_ad::run<float>(e, fn, self, a, n, &en, &sn);
    for (int s = 0; s < ns; ++s) for (u32 k = 0; k < sp[s].words; ++k) wn[s][k] = e.r32(sp[s].addr + 4 * k);
    for (int s = 0; s < ns; ++s) for (u32 k = 0; k < sp[s].words; ++k) e.w32(sp[s].addr + 4 * k, wo[s][k]);   // game keeps OLD
    char what[160] = {0};
    if (eo != en) std::snprintf(what, sizeof what, "eax old %08X new %08X", eo, en);
    else if (bitsf(so) != bitsf(sn)) std::snprintf(what, sizeof what, "st0 old %08X new %08X", bitsf(so), bitsf(sn));
    else
        for (int s = 0; s < ns && !what[0]; ++s)
            for (u32 k = 0; k < sp[s].words; ++k)
                if (wo[s][k] != wn[s][k]) {
                    std::snprintf(what, sizeof what, "mem %08X (in %08X) old %08X new %08X", sp[s].addr + 4 * k, in[s][k], wo[s][k], wn[s][k]);
                    break;
                }
    if (what[0]) {
        g_phyc_diff.fetch_add(1, std::memory_order_relaxed);
        const int i = phyc_index(fn);
        if (i >= 0) g_phyc_fn_diff[i].fetch_add(1, std::memory_order_relaxed);
        const int slot = g_phyc_logged.fetch_add(1, std::memory_order_relaxed);
        char line[640];
        size_t at = (size_t)std::snprintf(line, 256, "phyc DIFF fn=%06X pc=%s self=%08X a=%08X,%08X,%08X: %s", fn, d ? "53" : "24",
                                          self, n > 0 ? a[0] : 0u, n > 1 ? a[1] : 0u, n > 2 ? a[2] : 0u, what);
        if (at >= 256) at = 255;
        if (want && slot < phyc_ad::kPhycDetail) {   // first 5: inputs (+ every output word old/new)
            static const char* const kTag[4] = {" in self", " a0", " a1", " a2"};
            static const char* const kTagTri[4] = {" in a", " b", " c", " out"};
            for (int q = 0; q < 4; ++q) {
                if (!is.words[q]) continue;
                phyc_ad::cat(line, sizeof line, &at, fn == ::game::exe::fn::ships::DYN_ConvexHull_TriangleNormal_00C48170 ? kTagTri[q] : kTag[q], 0);
                for (u32 k = 0; k < is.words[q]; ++k) phyc_ad::cat(line, sizeof line, &at, k ? ",%08X" : "=%08X", is.w[q][k]);
            }
            for (int s = 0; s < ns; ++s) {
                phyc_ad::cat(line, sizeof line, &at, " out%u old", (u32)s);
                for (u32 k = 0; k < sp[s].words; ++k) phyc_ad::cat(line, sizeof line, &at, k ? ",%08X" : "=%08X", wo[s][k]);
                phyc_ad::cat(line, sizeof line, &at, " new", 0);
                for (u32 k = 0; k < sp[s].words; ++k) phyc_ad::cat(line, sizeof line, &at, k ? ",%08X" : "=%08X", wn[s][k]);
            }
        }
        phyc_ad::cat(line, sizeof line, &at, " (CHUA THU)", 0);
        phyc_ad::log_line(slot, line);
    }
    *eax = eo;
    *st0 = so;
    return ro;
}

}  // namespace phy
