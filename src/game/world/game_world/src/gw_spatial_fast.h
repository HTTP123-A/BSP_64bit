// gw_spatial_fast.h - 0x98BC70 SpatialIndex_RefreshNode and everything below it in one piece (claude_sub world_motion, 14/12/2026).
// Always on. Once per fixed step for every unit that moved, on the game thread. The port of gw_world.h makes
// 10 calls through the exe address / dcall tables per node (2 matrix copies, pose refresh, bounds 98A750 = 3 x 722C20 + 4142E0, 2 x 98AD60);
// here they are inline (SSE for the rows). Only the rare parts still go out: inverse B63D50, and leaving / entering a cell (98A3D0, 98A310).
// Same memory written, same order of the float operations as the ports that run today: matrix product ((a0b0+a1b1)+a2b2)+a3b3 (413920),
// point ((Mx+My)+Mz)+T (4142E0), extents |row| * scale + sum (722C20). Float per operation = x87 at PC24: the caller checks PC24.
#pragma once
#include <emmintrin.h>
#include <intrin.h>
#include "gw_world.h"
#include "../../fast_lists/src/fast_lists.h"

namespace gw {
namespace spf {
inline float* P(u32 a) { return reinterpret_cast<float*>(static_cast<uintptr_t>(a)); }
inline __m128 L4(u32 a) { return _mm_loadu_ps(P(a)); }
inline void Copy64(u32 d, u32 s) {
    const __m128 a = L4(s), b = L4(s + 16), c = L4(s + 32), e = L4(s + 48);
    _mm_storeu_ps(P(d), a); _mm_storeu_ps(P(d + 16), b); _mm_storeu_ps(P(d + 32), c); _mm_storeu_ps(P(d + 48), e);
}
inline void Product(float* out, const float* a, u32 b) {          // out = a * b (0x413920)
    const __m128 b0 = L4(b), b1 = L4(b + 16), b2 = L4(b + 32), b3 = L4(b + 48);
    for (int i = 0; i < 4; ++i, a += 4, out += 4)
        _mm_storeu_ps(out, _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_set1_ps(a[0]), b0), _mm_mul_ps(_mm_set1_ps(a[1]), b1)), _mm_mul_ps(_mm_set1_ps(a[2]), b2)),
                                      _mm_mul_ps(_mm_set1_ps(a[3]), b3)));
}
// 0x414DB0 EntityPose_RefreshWorld: world +CCh = local +74h * parent's world; parents first
template <class E> void RefreshPose(E& e, u32 p) {
    if (e.r8(p + 0xC8)) return;
    if (const u32 up = e.r32(p + 0x3C)) {
        RefreshPose(e, up);
        float r[16];
        Product(r, P(p + 0x74), up + 0xCC);
        memcpy(P(p + 0xCC), r, 64);
    } else {
        Copy64(p + 0xCC, p + 0x74);
    }
    e.w8(p + 0xC8, 1);
    e.w8(p + 0x10C, 0);
}
// centre - / + half extents of the node's box (+124h centre, +130h scale) under its matrix +50h, as 98A750 computes them
inline void Bounds(u32 s, float* lo, float* hi) {
    const __m128 m0 = L4(s + 0x50), m1 = L4(s + 0x60), m2 = L4(s + 0x70), m3 = L4(s + 0x80);
    const __m128 abs = _mm_castsi128_ps(_mm_set1_epi32(0x7FFFFFFF));
    const float* c = P(s + 0x124); const float* k = P(s + 0x130);
    __m128 h = _mm_add_ps(_mm_mul_ps(_mm_and_ps(m0, abs), _mm_set1_ps(k[0])), _mm_setzero_ps());
    h = _mm_add_ps(_mm_mul_ps(_mm_and_ps(m1, abs), _mm_set1_ps(k[1])), h);
    h = _mm_add_ps(_mm_mul_ps(_mm_and_ps(m2, abs), _mm_set1_ps(k[2])), h);
    const __m128 ctr = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(m0, _mm_set1_ps(c[0])), _mm_mul_ps(m1, _mm_set1_ps(c[1]))), _mm_mul_ps(m2, _mm_set1_ps(c[2]))), m3);
    float a[4], b[4];
    _mm_storeu_ps(a, _mm_sub_ps(ctr, h)); _mm_storeu_ps(b, _mm_add_ps(ctr, h));
    for (int i = 0; i < 3; ++i) { lo[i] = a[i]; hi[i] = b[i]; }
}
inline u32 Cell(float v) {                                        // 0x98AD60, one coordinate
    if (g_grid.cell != kGridCell) return cell_coord(bitsf(v));    // the scene's cell size (gw_world.h grid_follow_border)
    const float q = v / 400.0f;
    if (!(q > -1.0e9f && q < 1.0e9f)) return cell_coord(bitsf(v));
    const int i = static_cast<int>(q);
    const u32 c = static_cast<u32>(i - (static_cast<float>(i) > q ? 1 : 0)) + 0x4Bu;
    return c < static_cast<u32>(kGridCells) ? c : cell_coord(bitsf(v));   // beyond the grid: clamped and counted there
}
struct Cells { u32 lo[2], hi[2]; u32 Key() const { return (((((hi[1] << 8) + hi[0]) << 8) + lo[1]) << 8) + lo[0]; } };
inline Cells CellsOf(const float* lo, const float* hi) { return Cells{{Cell(lo[0]), Cell(lo[2])}, {Cell(hi[0]), Cell(hi[2])}}; }

template <class E> void RefreshNode(E& e, u32 s, u32 stamp) {
    const u32 p = e.r32(s + 0x4C);
    RefreshPose(e, p);
    Copy64(s + 0x50, p + 0xCC);
    if (!e.r8(p + 0x10C)) {                                       // the exe refreshes again here: a no-op, +C8h is set
        e.w8(p + 0x10C, 1);
        e.call(::game::exe::fn::math::invertAffine, p + 0x110, nullptr, 0, RET_VOID, p + 0xCC);
    }
    Copy64(s + 0x90, p + 0x110);
    if (e.r32(s + 0x154) != stamp) {
        float lo[3], hi[3];
        Bounds(s, lo, hi);
        e.w32(s + 0x154, stamp);
        memcpy(P(s + 0x13C), lo, 12); memcpy(P(s + 0x148), hi, 12);
    }
    if (e.r32(s + 0x40)) {
        const Cells c = CellsOf(P(s + 0x13C), P(s + 0x148));
        if (c.Key() != e.r32(s + 0x3C)) {
            const u32 mk = e.local_mark();
            const u32 hi = e.local(8), lo = e.local(8);
            for (u32 k = 0; k < 2; ++k) { e.w32(lo + 4 * k, c.lo[k]); e.w32(hi + 4 * k, c.hi[k]); }
            u32 si = call_i(e, ::game::exe::fn::hit::space, 0, {});
            e.call(::game::exe::fn::other::BSP_SpatialIndex_UnregisterNodeCells, si, nullptr, 0, RET_VOID, s);
            si = call_i(e, ::game::exe::fn::hit::space, 0, {});
            const u32 a[2] = {lo, hi};
            e.call(::game::exe::fn::other::BSP_SpatialIndex_RegisterNodeCells, si, a, 2, RET_VOID, s);
            e.local_release(mk);
        }
    }
    const u32 b = e.r32(s + 0xFC), end = b + e.r32(s + 0x100) * 4u;
    for (u32 q = b; q != end; q += 4) RefreshNode(e, e.r32(q), stamp);
}
template <class E> void RefreshNode(E& e, u32 s) { RefreshNode(e, s, e.r32(e.r32(kGame) + 0x648)); }

// gw_spatial_fast.cpp
struct Counters { volatile long nodes, general, steps; };       // general: x87 not at PC24, done by the port in gw_world.h
extern Counters cnt;
void Install();                                                  // log only

inline bool Pc24() { return pc_bits_now() == 0; }
template <class E> void Run(E& e, u32 s) {                        // one node, as 0x98BC70
    ++cnt.nodes;
    if (Pc24()) { RefreshNode(e, s); return; }
    ++cnt.general; spatial_refresh_node_98bc70(e, s);
}
template <class E> void Moved(E& e, u32 s) {                      // the moved list, as 0x98BDB0
    if (fast_lists::world_on) fast_lists::spatial_moved(e, s, fast_lists::movedTrail, [&](u32 n) { Run(e, n); });
    else for (u32 n = e.r32(s + 0x16014); n; n = e.r32(n + 0x48)) if (!e.r8(n + 8)) Run(e, n);
    ++cnt.steps;
}
}  // namespace spf
}  // namespace gw
