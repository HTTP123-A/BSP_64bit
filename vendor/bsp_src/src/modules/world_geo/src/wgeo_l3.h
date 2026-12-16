// wgeo_l3.h - world_geo port, luot 3 (port_world_geo_1211, claude3, 11/12/2026). CHUA THU trong game.
// capstone listings: MOD\agents\claude3\port_world_geo_1211\asm. x87 chains: rnd3() = one rounding at the caller's
// precision (PC24 keeps the 15-bit exponent), st() = FSTP dword.
#pragma once
#include "wgeo_geo.h"

namespace wgeo {

inline double rnd3(double v) {
    if (pc_mode() != PC24 || !(v == v) || v == 0.0 || std::isinf(v)) return v;
    if (const double a = std::fabs(v); a >= 0x1p-126 && a < 0x1p127) return static_cast<double>(static_cast<float>(v));   // L 12/12: same 24-bit rounding for every normal float, ~20x cheaper
    int ex = 0;
    const double m = std::frexp(v, &ex);
    return std::ldexp(std::nearbyint(std::ldexp(m, 24)), ex - 24);
}

// ------------------------------------------------------------------ 00722FB0 PowerOfTwoTree_LeafIndex (ECX n, EDX d) -> eax
// k = _ftol(ceil(log(n / d) / [E19BE0] + 1)); p = 1 << (k - 1); x = 2n - p; x < p ? x + p - 1 : 2p - 1.
// CRT: _CIlog 0xBFA910 and _ftol2 0xBF7420 take ST0 (Env::call_st0in), ceil 0xBFA7B0 takes a double on the stack.
template <class E>
u32 pot_leaf_index_722fb0(E& e, u32 n, u32 d) {
    const float q = st(rnd3((double)(i32)n / (double)(i32)d));
    const float L = st(e.call_st0in(::game::exe::fn::other::LIBCRT_unmatched_00bfa910, 0, (double)q, nullptr, 0, RET_ST0).st0);
    const float t = st(rnd3(rnd3((double)L / (double)e.rf(::game::exe::var::data::data_E19BE0)) + 1.0));
    const double td = t;
    u32 a[2];
    std::memcpy(a, &td, 8);
    const float c = st(e.call_crt(::game::exe::fn::other::LIBCRT_unmatched_00bfa7b0, a, 2).st0);
    const i32 k = (i32)e.call_st0in(::game::exe::fn::other::LIBCRT_unmatched_00bf7420, 0, (double)c, nullptr, 0, RET_EAX).eax;
    const u32 p = 1u << ((u32)(k - 1) & 31u);
    const u32 x = n + n - p;
    if ((i32)x < (i32)p) return x + p - 1u;
    return p + p - 1u;
}

// ------------------------------------------------------------------ 00AEC120 vsub_cell_walk(out float3) (ret 4) -> al
// Walks the cells of segment a = sub+60 -> b = sub+68 with the 0x78-byte iterator (local), see HOOK_NOTES lot 2.
// Children through the exe: AEB430 init, AEBDE0 ground (ST0), AEB680 crosses, AEAB30 snap, AEB6D0 step,
// AEC090 edge, AEC050 last, AEBFF0 whole.
template <class E>
u32 vsub_cell_walk_aec120(E& e, u32 s, u32 out) {
    const u32 a = s + 0x60, b = s + 0x68;
    if ((double)e.rf(a) == (double)e.rf(b) && (double)e.rf(a + 4) == (double)e.rf(b + 4)) return 0;
    const u32 mark = e.local_mark();
    const u32 I = e.local(0x78);
    e.w32(I + 0x0, e.r32(a));
    e.w32(I + 0x4, e.r32(a + 4));
    e.w32(I + 0x8, e.r32(b));
    e.w32(I + 0xC, e.r32(b + 4));
    call_v(e, ::game::exe::fn::scene::vsub_iter_init, I, {});                                       // vsub_iter_init
    e.w32(I + 0x34, 0);
    e.w32(I + 0x38, e.r32(I + 0x20));
    e.w32(I + 0x3C, e.r32(I + 0x24));
    e.w32(I + 0x48, e.r32(I + 0x0));
    e.w32(I + 0x40, 0);
    e.w32(I + 0x44, 0);
    e.w32(I + 0x4C, e.r32(I + 0x4));
    float g = st(call_d(e, ::game::exe::fn::other::vsub_ground_00aebde0, s, {a}));                        // vsub_ground
    const u32 s70 = e.r32(s + 0x70);
    if ((double)g > (double)fbits(s70)) {
        e.w32(out, e.r32(a));
        e.wf(out + 4, g);
        e.w32(out + 8, e.r32(s + 0x64));
        e.local_release(mark);
        return 1;
    }
    u32 hit;
    if (!(0.001 >= (double)e.rf(I + 0x30)) && (call_i(e, ::game::exe::fn::scene::vsub_iter_crosses, I, {}) & 0xFF)) {   // vsub_iter_crosses
        call_v(e, ::game::exe::fn::other::vsub_iter_snap_00aeab30, I, {});                                   // vsub_iter_snap
        if ((i32)e.r32(I + 0x74) > 0) g = st(call_d(e, ::game::exe::fn::other::vsub_ground_00aebde0, s, {I + 0x48}));
        e.w32(s + 0x08, e.r32(I + 0x48));
        e.w32(s + 0x0C, e.r32(I + 0x4C));
        e.wf(s + 0x2C, g);
        e.w32(s + 0x34, s70);
        for (;;) {
            const float i38 = e.rf(I + 0x38), i3c = e.rf(I + 0x3C);
            const float m = (i3c > i38) ? i38 : i3c;
            if (!(e.rf(I + 0x30) >= m)) {
                hit = call_i(e, ::game::exe::fn::scene::vsub_cell_last, s, {b, x87copy(e.r32(s + 0x74))});   // vsub_cell_last
                break;
            }
            call_v(e, ::game::exe::fn::scene::vsub_iter_step, I, {});                               // vsub_iter_step
            e.w32(s + 0x18, e.r32(I + 0x60));
            e.w32(s + 0x1C, e.r32(I + 0x64));
            e.w32(s + 0x24, e.r32(I + 0x6C));
            e.w32(s + 0x20, e.r32(I + 0x68));
            e.w32(s + 0x28, e.r32(I + 0x70));
            const float h = st(rnd3(rnd3((double)e.rf(s + 0x78) * (double)e.rf(I + 0x34)) + (double)e.rf(s + 0x70)));
            if (call_i(e, ::game::exe::fn::scene::vsub_cell_edge, s, {I + 0x50, x87copy(bitsf(h))}) & 0xFF) {  // vsub_cell_edge
                hit = 1;
                break;
            }
            e.w32(s + 0x08, x87copy(e.r32(s + 0x10)));
            e.w32(I + 0x48, e.r32(I + 0x50));
            e.w32(s + 0x0C, x87copy(e.r32(s + 0x14)));
            e.w32(I + 0x4C, e.r32(I + 0x54));
            e.w32(s + 0x2C, x87copy(e.r32(s + 0x30)));
            e.w32(s + 0x34, x87copy(e.r32(s + 0x38)));
        }
    } else {
        hit = call_i(e, ::game::exe::fn::other::vsub_cell_whole_00aebff0, s, {a, b, x87copy(s70), x87copy(e.r32(s + 0x74))});   // vsub_cell_whole
    }
    e.local_release(mark);
    if (!(hit & 0xFF)) return 0;
    e.w32(out, e.r32(s + 0x3C));
    e.w32(out + 4, e.r32(s + 0x40));
    e.w32(out + 8, e.r32(s + 0x44));
    return 1;
}

// ------------------------------------------------------------------ 00AEC3F0 vsub_tile (ret 0) -> al
// Cell [s30, s34] of grid [s]: if cell top (cell+18 + s+C) is above min(s40, s44), build the cell-local box
// (x 32 * (s20/s28 - i30), y s40/s44, z 32 * (s24/s2C - i34)), clip it to [0,32]^2 (AEBD20), build the walk object
// (AEAE70 copy of {cell, s+C, 16 stack dwords}, box at +48, AEB7E0) and walk it (AEC120). Hit -> s+48..50 world point.
// The 0x48-byte source of AEAE70 is the exe's uninitialised stack past {cell, s+C}; the port passes its own local.
template <class E>
u32 vsub_tile_aec3f0(E& e, u32 s) {
    const u32 g = e.r32(s);
    const u32 idx = e.r32(s + 0x34) * e.r32(g + 0x38) + e.r32(s + 0x30);
    const u32 cell = e.r32(e.r32(g + 0x40) + idx * 4);
    if (!cell) return 0;
    const float top = st(rnd3((double)e.rf(cell + 0x18) + (double)e.rf(s + 0xC)));
    const float a = fbits(x87copy(e.r32(s + 0x40))), b = fbits(x87copy(e.r32(s + 0x44)));
    const float m = (b > a) ? a : b;
    if (!(top > m)) return 0;
    const float fi30 = st((double)(i32)e.r32(s + 0x30)), fi34 = st((double)(i32)e.r32(s + 0x34));
    const float A = st(rnd3((double)e.rf(s + 0x20) - fi30)), B = st(rnd3((double)e.rf(s + 0x24) - fi34));
    const float C = st(rnd3((double)e.rf(s + 0x28) - fi30)), D = st(rnd3((double)e.rf(s + 0x2C) - fi34));
    const float A32 = st(rnd3((double)A * 32.0)), B32 = st(rnd3((double)B * 32.0));
    const float C32 = st(rnd3((double)C * 32.0)), D32 = st(rnd3((double)D * 32.0));
    const u32 mark = e.local_mark();
    const u32 lo = e.local(8), hi = e.local(8), out = e.local(12), box = e.local(0x18), src = e.local(0x48),
              w = e.local(0x7C);
    e.wf(lo, 0.0f);
    e.wf(lo + 4, 0.0f);
    e.wf(hi, 32.0f);
    e.wf(hi + 4, 32.0f);
    e.wf(box + 0x00, A32);
    e.w32(box + 0x04, e.r32(s + 0x40));
    e.w32(box + 0x08, x87copy(bitsf(B32)));
    e.w32(box + 0x0C, x87copy(bitsf(C32)));
    e.w32(box + 0x10, e.r32(s + 0x44));
    e.w32(box + 0x14, x87copy(bitsf(D32)));
    call_i(e, ::game::exe::fn::other::vsub_clip_00aebd20, box, {lo, hi});                               // vsub_clip box to [0,32]^2 (al unused)
    e.w32(src, cell);
    e.w32(src + 4, e.r32(s + 0xC));
    call_v(e, ::game::exe::fn::scene::function_AEAE70, w, {src});                                    // walk object copy-construct
    for (u32 k = 0; k < 0x18; k += 4) e.w32(w + 0x48 + k, e.r32(box + k));
    call_v(e, ::game::exe::fn::scene::function_AEB7E0, w, {});                                       // segment a/b/len from the box
    const u32 hit = call_i(e, ::game::exe::fn::other::vsub_cell_walk_00aec120, w, {out}) & 0xFF;             // vsub_cell_walk
    u32 r = 0;
    if (hit) {
        e.w32(s + 0x4C, e.r32(out + 4));
        e.wf(s + 0x48, st(rnd3(rnd3((double)e.rf(out) / 32.0) + (double)fi30)));
        e.wf(s + 0x50, st(rnd3(rnd3((double)e.rf(out + 8) / 32.0) + (double)fi34)));
        r = 1;
    }
    e.local_release(mark);
    return r;
}

// ------------------------------------------------------------------ 00AEC7C0 vsub_tile_walk(out float3) (ret 4) -> al
// Same walk as AEC120 one level up: segment a = s+6C -> b = s+74 over the tiles, per tile vsub_tile AEC3F0.
// s+7C below -1000 -> out = (a.x, -1000, s+70) at once. Children through the exe: AEB430 init, AEB680 crosses,
// AEAB30 snap, AEB6D0 step, AEC3F0 tile, AEC700 last, AEC660 whole.
template <class E>
u32 vsub_tile_walk_aec7c0(E& e, u32 s, u32 out) {
    const u32 a = s + 0x6C, b = s + 0x74;
    if ((double)e.rf(a) == (double)e.rf(b) && (double)e.rf(a + 4) == (double)e.rf(b + 4)) return 0;
    const u32 mark = e.local_mark();
    const u32 I = e.local(0x78);
    e.w32(I + 0x0, e.r32(a));
    e.w32(I + 0x4, e.r32(a + 4));
    e.w32(I + 0x8, e.r32(b));
    e.w32(I + 0xC, e.r32(b + 4));
    call_v(e, ::game::exe::fn::scene::vsub_iter_init, I, {});                                       // vsub_iter_init
    e.w32(I + 0x34, 0);
    e.w32(I + 0x38, e.r32(I + 0x20));
    e.w32(I + 0x3C, e.r32(I + 0x24));
    e.w32(I + 0x48, e.r32(I + 0x0));
    e.w32(I + 0x4C, e.r32(I + 0x4));
    const u32 s7c = e.r32(s + 0x7C);
    e.w32(I + 0x40, 0);
    e.w32(I + 0x44, 0);
    if (-1000.0 > (double)fbits(s7c)) {
        e.w32(out, e.r32(a));
        e.wf(out + 4, -1000.0f);
        e.w32(out + 8, e.r32(s + 0x70));
        e.local_release(mark);
        return 1;
    }
    u32 hit;
    if (!(0.001 >= (double)e.rf(I + 0x30)) && (call_i(e, ::game::exe::fn::scene::vsub_iter_crosses, I, {}) & 0xFF)) {   // vsub_iter_crosses
        call_v(e, ::game::exe::fn::other::vsub_iter_snap_00aeab30, I, {});                                   // vsub_iter_snap
        e.w32(s + 0x10, e.r32(I + 0x48));
        e.w32(s + 0x14, e.r32(I + 0x4C));
        e.w32(s + 0x20, e.r32(I + 0x48));
        e.w32(s + 0x24, e.r32(I + 0x4C));
        e.wf(s + 0x38, -1000.0f);
        e.w32(s + 0x40, s7c);
        for (;;) {
            const float i38 = e.rf(I + 0x38), i3c = e.rf(I + 0x3C);
            const float m = (i3c > i38) ? i38 : i3c;
            if (!(e.rf(I + 0x30) >= m)) {
                hit = call_i(e, ::game::exe::fn::scene::vsub_tile_last, s, {b, x87copy(e.r32(s + 0x80))});   // vsub_tile_last
                break;
            }
            call_v(e, ::game::exe::fn::scene::vsub_iter_step, I, {});                               // vsub_iter_step
            e.w32(s + 0x34, e.r32(I + 0x5C));
            e.w32(s + 0x30, e.r32(I + 0x58));
            e.wf(s + 0x44, st(rnd3(rnd3((double)e.rf(s + 0x84) * (double)e.rf(I + 0x34)) + (double)e.rf(s + 0x7C))));
            e.w32(s + 0x28, e.r32(I + 0x50));
            e.w32(s + 0x2C, e.r32(I + 0x54));
            if (call_i(e, ::game::exe::fn::other::vsub_tile_00aec3f0, s, {}) & 0xFF) {                  // vsub_tile
                hit = 1;
                break;
            }
            e.w32(s + 0x20, x87copy(e.r32(s + 0x28)));
            e.w32(I + 0x48, e.r32(I + 0x50));
            e.w32(s + 0x24, x87copy(e.r32(s + 0x2C)));
            e.w32(I + 0x4C, e.r32(I + 0x54));
            e.w32(s + 0x38, x87copy(e.r32(s + 0x3C)));
            e.w32(s + 0x40, x87copy(e.r32(s + 0x44)));
        }
    } else {
        hit = call_i(e, ::game::exe::fn::scene::vsub_tile_whole, s, {a, b, x87copy(s7c), x87copy(e.r32(s + 0x80))});   // vsub_tile_whole
    }
    e.local_release(mark);
    if (!(hit & 0xFF)) return 0;
    e.w32(out, e.r32(s + 0x48));
    e.w32(out + 4, e.r32(s + 0x4C));
    e.w32(out + 8, e.r32(s + 0x50));
    return 1;
}

// ------------------------------------------------------------------ 00AECC40 vsub_vertical(ECX s, EDX p, q, out) (ret 8) -> al
// Segment p -> q (world). Both above s+14 -> 0. Else both points to node-local (vfn 40 -> B6E0D0 inverse world,
// 4142E0), local a/b = ((x - s80) / s18, y, (z - s84) / s18). Same x and z: vertical, height vfn 48 (x, z) between
// the two y -> out = (a.x, height, a.z), 1. Otherwise AECA60 (EDX a, b, hit) and the hit back to world (B6DB70 when
// node+5C bit 2 is clear, 4142E0 with node+F0), al of AECA60.
template <class E>
u32 vsub_vertical_aecc40(E& e, u32 s, u32 p, u32 q, u32 out) {
    const float h = fbits(x87copy(e.r32(s + 0x14)));
    if ((double)e.rf(p + 4) > (double)h && (double)e.rf(q + 4) > (double)h) return 0;
    const u32 mark = e.local_mark();
    const u32 v = e.local(12), A = e.local(12), B = e.local(12), O = e.local(12);
    auto to_local = [&](u32 pt) {
        const u32 node = call_i(e, vfn(e, s, 0x40), s, {});
        const u32 M = call_i(e, ::game::exe::fn::physics::matrixToPart, node, {});                   // Node_GetInverseWorldMatrix
        return call_i(e, ::game::exe::fn::ship::showImpact, pt, {v, M});                        // Vector3f_TransformAffinePoint -> out
    };
    u32 r = to_local(p);
    const float plx = fbits(x87copy(e.r32(r))), plz = fbits(x87copy(e.r32(r + 8)));
    const u32 ply = e.r32(r + 4);
    r = to_local(q);
    const float s80 = fbits(x87copy(e.r32(s + 0x80)));
    const u32 qlx = e.r32(r), qlz = e.r32(r + 8), qly = e.r32(r + 4);
    const float s84 = fbits(x87copy(e.r32(s + 0x84)));
    const float X1 = st(rnd3((double)plx - s80)), Z1 = st(rnd3((double)plz - s84));
    const float X2 = st(rnd3((double)fbits(qlx) - s80)), Z2 = st(rnd3((double)fbits(qlz) - s84));
    const float sc = fbits(x87copy(e.r32(s + 0x18)));
    const float inv = st(rnd3(1.0 / (double)sc));
    const float ax = st(rnd3((double)inv * X1)), az = st(rnd3((double)inv * Z1));
    const float bx = st(rnd3((double)inv * X2)), bz = st(rnd3((double)inv * Z2));
    e.wf(A, ax);
    e.w32(A + 4, ply);
    e.wf(A + 8, az);
    e.wf(B, bx);
    e.w32(B + 4, qly);
    e.wf(B + 8, bz);
    if ((double)bx == (double)ax && (double)bz == (double)az) {
        const float H = st(call_d(e, vfn(e, s, 0x48), s, {x87copy(bitsf(ax)), x87copy(bitsf(az))}));
        const float py = fbits(ply), qy = fbits(qly);
        const float lo = (qy > py) ? py : qy, hi = (qy > py) ? qy : py;
        if ((double)H > (double)lo && (double)hi > (double)H) {
            e.wf(out, ax);
            e.wf(out + 4, H);
            e.wf(out + 8, az);
            e.local_release(mark);
            return 1;
        }
    }
    const u32 hit = e.call(::game::exe::fn::scene::vsub_subwalk, s, std::initializer_list<u32>{B, O}.begin(), 2, RET_EAX, A).eax & 0xFF;   // vsub_subwalk
    e.wf(O, st(rnd3(rnd3((double)e.rf(O) * sc) + (double)fbits(x87copy(e.r32(s + 0x80))))));
    e.wf(O + 8, st(rnd3(rnd3((double)e.rf(O + 8) * sc) + (double)e.rf(s + 0x84))));
    const u32 node = call_i(e, vfn(e, s, 0x40), s, {});
    if (!(e.r8(node + 0x5C) & 2)) call_v(e, ::game::exe::fn::node::refreshWorld, node, {});         // Transform_RefreshWorldMatrix
    r = call_i(e, ::game::exe::fn::ship::showImpact, O, {v, node + 0xF0});
    const u32 w0 = e.r32(r), w1 = e.r32(r + 4), w2 = e.r32(r + 8);
    e.w32(out, w0);
    e.w32(out + 4, w1);
    e.w32(out + 8, w2);
    e.local_release(mark);
    return hit;
}

}  // namespace wgeo
