// scd_port3.h - scene_data port, LUOT 3 (port_scene_data_1211, claude3, 11/12/2026). CHUA THU trong game.
// Included at the end of scd_port.h. Same rules: translation of the capstone listing asm\<addr>_*.asm, Env by u32
// address, unported children through e.call, no SEH frame. x87 code: template R = float (PC24) / double (PC53), one
// rounded op per x87 instruction in exe order; checked with ULP/rel thresholds (user rule 11/12).
#pragma once
#include <limits>

namespace scd {

// ---------------------------------------------------------------- x87 / CRT helpers used by the exe code
// _ftol2 0xBF7420 with SSE2 (game: [0x109EEA4] != 0) = cvttsd2si: NaN / out of int32 -> 0x80000000.
inline u32 ftol_sse2(double v) {
    if (!(v > -2147483649.0 && v < 2147483648.0)) return 0x80000000u;
    return (u32)(i32)v;
}
// x87 FSIN: |x| >= 2^63 leaves the operand unchanged (C2 = 1), inf -> invalid (default NaN).
inline double fsin_x87(double x) {
    if (std::isinf(x)) return -std::numeric_limits<double>::quiet_NaN();
    if (!(std::fabs(x) < 9223372036854775808.0)) return x;
    return std::sin(x);
}
// FIADD m32int: one rounded op (PC24: exact sum rounded to 24 bits)
template <class R>
inline R fiadd_(R a, u32 k) { return (R)((double)a + (double)(i32)k); }
// _CIfmod 0xBF857A (ST1 mod ST0): exact remainder (same as fprem loop); the operands here are floats.
inline float fmod_x87(float x, float y) { return (float)std::fmod((double)x, (double)y); }

// 00484660 (thiscall, u32 vector): h = h * 1091h + v[i] over the vector (checked index like the exe)
template <class E>
inline u32 vec_hash_484660(E& e, u32 v) {
    u32 h = 0;
    auto size = [&]() -> u32 { const u32 b = e.r32(v + 4); return b ? (u32)((i32)(e.r32(v + 8) - b) >> 2) : 0u; };
    for (u32 i = 0; i < size(); ++i) {
        const u32 b = e.r32(v + 4);
        h *= 0x1091u;
        if (!b || !(i < (u32)((i32)(e.r32(v + 8) - b) >> 2))) invalid_param(e);
        h += e.r32(e.r32(v + 4) + i * 4);
    }
    return h;
}
// LCG of the traffic code: (h * 7B913h + 67933h) mod 5A1C9h
inline u32 traffic_lcg(u32 h) { return (h * 0x7B913u + 0x67933u) % 0x5A1C9u; }

template <class E>
inline void ident4x4(E& e, u32 m) {
    for (u32 k = 0; k < 16; ++k) e.w32(m + 4 * k, (k % 5 == 0) ? 0x3F800000u : 0u);
}
template <class E>
inline void copy_dwords(E& e, u32 dst, u32 src, u32 n) {
    for (u32 k = 0; k < n; ++k) e.w32(dst + 4 * k, e.r32(src + 4 * k));
}
// checked "index < size" test inlined by the exe (begin == 0 or index >= size -> _invalid_parameter_noinfo)
template <class E>
inline void chk_idx(E& e, u32 vec_begin_addr, u32 i, int shift) {
    const u32 b = e.r32(vec_begin_addr);
    if (!b || !(i < (u32)((i32)(e.r32(vec_begin_addr + 4) - b) >> shift))) invalid_param(e);
}
// std::list node unlink (exe inline order) + free
template <class E>
inline void list_unlink_free(E& e, u32 n) {
    e.w32(e.r32(n + 4), e.r32(n));
    const u32 nx = e.r32(n), pv = e.r32(n + 4);
    e.w32(nx + 4, pv);
    call_v(e, kFree, 0, {n});
}

// ================================================================== 00496BD0 BSP_SceneTraffic_UpdateMembers (ret 0)
// Per frame: trims the "dead slot" list (+78h, int key at node+8) and the member list (+6Ch, entity at node+8) up to the
// slot counter derived from the clock (+84h / period), then walks time L28 from the path start to the end in steps of
// the period (+38h): samples the camera path (7B04C0 / 7B03C0), culls the AABB, and for every member slot places
// (Matrix_Copy4x4X87) or spawns (factory vt[8], vt[98h], list insert, StartAnimation) the member entity with a seeded
// lateral offset (LCG over a small u32 vector hashed by 484660) and a sine wobble (FSIN x4).
// Locals: V = vector at esp+34h {proxy, begin, end, cap}; M1 = camera matrix esp+B8h; M2 = member matrix esp+58h.
template <class E, class R>
void traffic_update_members_body(E& e, u32 s) {
    const u32 V = e.local(0x10), IT1 = e.local(8), IT2 = e.local(8), CNT = e.local(4), VAL = e.local(4);
    const u32 ITE = e.local(8), SMP = e.local(0x10), M1 = e.local(0x40), BOX = e.local(0x18), M2 = e.local(0x40);
    const u32 NRM = e.local(0x10), MID = e.local(0x40);
    const u32 POS = M1 + 0x30, DIR = M1 + 0x20;

    const float c44 = e.rf(s + 0x44);
    const float L100 = st<R>(((R)e.rf(s + 0x48) * (R)c44) * (R)e.rf(s + 0x130));
    const float T = st<R>((R)e.rf(s + 0x38) / (R)c44);                       // fdivr
    u32 lim = ftol_sse2((double)((R)e.rf(s + 0x84) / (R)T)) * e.r32(s + 0x34);
    if (e.r8(s + 0x2C) != 0) lim = 0;

    if ((i32)e.r32(s + 0x88) < (i32)lim) {
        // dead slots below the counter
        while (e.r32(s + 0x80) != 0) {
            u32 h = e.r32(s + 0x7C), f = e.r32(h);
            if (f == h) invalid_param(e);
            if ((i32)e.r32(f + 8) >= (i32)e.r32(s + 0x88)) break;
            h = e.r32(s + 0x7C);
            f = e.r32(h);
            if (f == h) {
                invalid_param(e);
                if (f == e.r32(s + 0x7C)) continue;
            }
            list_unlink_free(e, f);
            e.w32(s + 0x80, e.r32(s + 0x80) - 1);
        }
        while ((i32)e.r32(s + 0x88) < (i32)lim) {
            bool done = false;
            if (e.r32(s + 0x80) != 0) {
                const u32 h = e.r32(s + 0x7C), f = e.r32(h);
                if (f == h) invalid_param(e);
                if (e.r32(f + 8) == e.r32(s + 0x88)) {
                    const u32 lst = s + 0x78;
                    call_v(e, ::game::exe::fn::scene::fn_4887A0, lst, {ITE, lst, e.r32(e.r32(lst + 4))});   // list erase(first)
                    done = true;
                }
            }
            if (!done && e.r32(s + 0x74) != 0) {
                u32 h = e.r32(s + 0x70), f = e.r32(h);
                if (f == h) invalid_param(e);
                u32 ent = e.r32(f + 8);
                call_v(e, vfn(e, ent, 0x114), ent, {0});
                h = e.r32(s + 0x70);
                f = e.r32(h);
                if (f == h) invalid_param(e);
                call_v(e, ::game::exe::fn::entity::remove, e.r32(f + 8), {2});                              // MissionEntity_Kill
                h = e.r32(s + 0x70);
                f = e.r32(h);
                bool skip = false;
                if (f == h) {
                    invalid_param(e);
                    skip = f == e.r32(s + 0x70);
                }
                if (!skip) {
                    list_unlink_free(e, f);
                    e.w32(s + 0x74, e.r32(s + 0x74) - 1);
                }
            }
            e.w32(s + 0x88, e.r32(s + 0x88) + 1);
        }
    }

    // 496D6C: time window [L2C .. L44]
    e.w32(CNT, e.r32(s + 0x88));
    const float L54 = e.r8(s + 0x144) == 0 ? 1.0f : -1.0f;
    float L2C, L44;
    if (e.r8(s + 0x2C) == 0) {
        float fr = st<R>((R)e.rf(s + 0x84) / (R)T);
        fr = fmod_x87(fr, 1.0f);
        const double r1 = call_d(e, ::game::exe::fn::shared::fn_7B05E0, e.r32(s + 0x20), {e.r32(s + 0x28)});
        L2C = st<R>((R)r1 + (((R)fr - (R)1.0) * (R)L54) * (R)e.rf(s + 0x38));
        L44 = st<R>((R)call_d(e, ::game::exe::fn::shared::fn_7B05E0, e.r32(s + 0x20), {e.r32(s + 0x24)}));
    } else {
        const float la0 = e.rf(s + 0x148);
        const R B = ((R)e.rf(s + 0x84) * (R)L54) * (R)c44;
        L2C = st<R>(B + (R)la0);
        L44 = st<R>((R)L2C - (R)L54 * ((R)la0 - (R)1e-4f));
    }
    u32 cur78 = e.r32(e.r32(s + 0x7C));
    u32 cur6C = e.r32(e.r32(s + 0x70));
    u32 lst6C = s + 0x6C;
    float L28 = L2C;

    for (;;) {
        const bool go = e.r8(s + 0x144) != 0 ? (L44 >= L28) : (L28 >= L44);
        if (!go) break;
        e.w32(V + 4, 0);
        e.w32(V + 8, 0);
        e.w32(V + 12, 0);
        call_v(e, ::game::exe::fn::other::fn_441F30, V, {IT1, V, 0, CNT});                                   // u32vector insert(begin, &counter)
        {
            const u32 b = e.r32(V + 4), en = e.r32(V + 8);
            e.w32(VAL, 0x2A);
            if (b != 0 && (u32)((i32)(en - b) >> 2) < (u32)((i32)(e.r32(V + 12) - b) >> 2)) {
                e.w32(en, 0x2A);
                e.w32(V + 8, en + 4);
            } else {
                if (b > en) invalid_param(e);
                call_v(e, ::game::exe::fn::other::fn_441F30, V, {IT2, V, en, VAL});
            }
        }
        const u32 rem = traffic_lcg(vec_hash_484660(e, V));
        const u8 c2c = e.r8(s + 0x2C);
        const float rnd = st<R>((R)(i32)rem / (R)369097.0);
        float L18 = st<R>(((R)rnd - (R)0.5) * (R)e.rf(s + 0x4C) + (R)L28);
        if (c2c != 0) {
            const float la0 = e.rf(s + 0x148);
            L18 = fmod_x87(L18, la0);
            if (0.0f > L18) L18 = st<R>((R)L18 + (R)la0);
        } else {
            const float hi = st<R>((R)e.rf(s + 0x148) - (R)1e-4f);
            if (0.0f > L18) L18 = 0.0f;
            else if (L18 > hi) L18 = hi;
        }
        ident4x4(e, M1);
        {
            const u32 a[4] = {x87copy(bitsf(L18)), SMP, 0, c2c == 0 ? 1u : 0u};
            e.call(::game::exe::fn::camera::BSP_CameraPath_SampleWorld_007b04c0, e.r32(s + 0x20), a, 4, RET_VOID);                       // CameraPath_SampleWorld_007b04c0
        }
        {
            const float x = e.rf(SMP), y = e.rf(SMP + 4), z = e.rf(SMP + 8);
            const float mx = st<R>((R)x + (R)e.rf(s + 0x138));
            const float my = st<R>((R)e.rf(s + 0x13C) + (R)y);
            const float mz = st<R>((R)e.rf(s + 0x140) + (R)z);
            const float nx = st<R>((R)x - (R)e.rf(s + 0x138));
            const float ny = st<R>((R)y - (R)e.rf(s + 0x13C));
            const float nz = st<R>((R)z - (R)e.rf(s + 0x140));
            e.wf(BOX, nx);
            e.wf(BOX + 4, ny);
            e.wf(BOX + 8, nz);
            e.wf(BOX + 12, mx);
            e.wf(BOX + 16, my);
            e.wf(BOX + 20, mz);
        }
        const u8 vis = (u8)call_i(e, ::game::exe::fn::scene::gameSees, e.r32(::game::exe::var::theGame), {BOX});             // Game_IsAabbInView
        if (vis) {
            const u32 a[4] = {x87copy(bitsf(L18)), POS, DIR, e.r8(s + 0x2C) == 0 ? 1u : 0u};
            e.call(::game::exe::fn::camera::BSP_CameraPath_SampleWorld, e.r32(s + 0x20), a, 4, RET_VOID);                       // CameraPath_SampleWorld
            if (e.r8(s + 0x144) != 0) {
                static volatile double kNeg1 = -1.0;                                  // fmul by -1 (NaN keeps its sign)
                const R m1 = (R)kNeg1;
                for (u32 k = 0; k < 3; ++k) e.wf(DIR + 4 * k, st<R>((R)e.rf(DIR + 4 * k) * m1));
            }
            e.w32(M1 + 0x10, e.r32(::game::exe::var::data::data_F8758C));
            e.w32(M1 + 0x14, e.r32(::game::exe::var::data::data_F87590));
            e.w32(M1 + 0x18, e.r32(::game::exe::var::data::data_F87594));
            call_v(e, ::game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ, M1, {});                                              // Matrix_OrthonormalizeFromRowYThenZ
        }
        if ((i32)e.r32(s + 0x34) > 0) {
            const u32 cnt0 = e.r32(CNT);
            u32 k53 = cnt0 * 0x53, k36 = cnt0 * 0x36, k61 = cnt0 * 0x61, k2A = cnt0 * 0x2A;
            u32 i = 0;
            do {
                bool skip = false;
                {
                    const u32 head = e.r32(s + 0x7C), c = cur78;
                    if (c != head) {
                        if (c == e.r32(s + 0x7C)) invalid_param(e);
                        if (e.r32(c + 8) == e.r32(CNT)) {
                            if (c == e.r32(s + 0x7C)) invalid_param(e);
                            cur78 = e.r32(c);
                            skip = true;
                        }
                    }
                }
                if (!skip) {
                    if (vis) {
                        copy_dwords(e, M2, M1, 16);
                        if ((i32)e.r32(s + 0x34) > 1 || e.rf(s + 0x50) > 0.0f) {
                            const u32 b = e.r32(V + 4);
                            if (!b || !((u32)((i32)(e.r32(V + 8) - b) >> 2) > 1u)) invalid_param(e);
                            e.w32(e.r32(V + 4) + 4, i);
                            const u32 rr = traffic_lcg(vec_hash_484660(e, V));
                            const float r1 = st<R>((R)(i32)rr / (R)369097.0);
                            const R A = ((R)r1 - (R)0.5) * (R)e.rf(s + 0x50);
                            const R H = (R)0.5 * ((R)(i32)e.r32(s + 0x34) - (R)1.0);
                            const R D = (R)(i32)i - H;
                            const float off = st<R>(A + D * (R)e.rf(s + 0x3C));
                            const float t0 = st<R>((R)off * (R)e.rf(M2));
                            const float t1 = st<R>((R)e.rf(M2 + 4) * (R)off);
                            const float t2 = st<R>((R)off * (R)e.rf(M2 + 8));
                            e.wf(M2 + 0x30, st<R>((R)e.rf(M2 + 0x30) + (R)t0));
                            e.wf(M2 + 0x34, st<R>((R)e.rf(M2 + 0x34) + (R)t1));
                            e.wf(M2 + 0x38, st<R>((R)e.rf(M2 + 0x38) + (R)t2));
                        }
                        float a = st<R>(fiadd_<R>((R)L28 * (R)0.12f, k2A));
                        const float s1 = (float)fsin_x87((double)a);
                        a = st<R>(fiadd_<R>((R)L28 * (R)0.11f, k61));
                        const float s2 = (float)fsin_x87((double)a);
                        e.wf(M2 + 0x30, st<R>((((R)s1 * (R)L100) * (R)s2) + (R)e.rf(M2 + 0x30)));
                        a = st<R>(fiadd_<R>((R)L28 * (R)0.13f, k36));
                        const float s3 = (float)fsin_x87((double)a);
                        a = st<R>(fiadd_<R>((R)L28 * (R)0.14f, k53));
                        const float s4 = (float)fsin_x87((double)a);
                        e.wf(M2 + 0x38, st<R>((((R)s3 * (R)L100) * (R)s4) + (R)e.rf(M2 + 0x38)));
                        const u32 ls = e.r32(s + 0xD8);
                        if (ls) {
                            const u32 ah[2] = {x87copy(e.r32(M2 + 0x30)), x87copy(e.r32(M2 + 0x38))};
                            const double hgt = e.call(::game::exe::fn::ocean::BSP_Landscape_ForwardLocalHeight, ls, ah, 2, RET_ST0).st0;      // Landscape_ForwardLocalHeight
                            const u8 dc = e.r8(s + 0xDC);
                            e.wf(M2 + 0x34, st<R>((R)hgt - (R)e.rf(ls + 0xA8)));
                            if (dc == 0) {
                                const u32 an[3] = {NRM, x87copy(e.r32(M2 + 0x30)), x87copy(e.r32(M2 + 0x38))};
                                const u32 p = e.call(::game::exe::fn::ocean::BSP_Landscape_ForwardLocalNormal, e.r32(s + 0xD8), an, 3, RET_EAX).eax;   // ForwardLocalNormal
                                e.w32(M2 + 0x10, e.r32(p));
                                e.w32(M2 + 0x14, e.r32(p + 4));
                                e.w32(M2 + 0x18, e.r32(p + 8));
                                call_v(e, ::game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ, M2, {});
                            }
                        }
                    }
                    // 497604: member slot = list cursor (+6Ch) or a new entity
                    const u32 lp = lst6C, head6 = e.r32(s + 0x70);
                    if (lp == 0 || lp != s + 0x6C) invalid_param(e);
                    u32 ent;
                    bool place = false;          // reached 4979BD (vis)
                    const u32 c = cur6C;
                    if (c != head6) {
                        if (lp == 0) invalid_param(e);
                        if (c == e.r32(lp + 4)) invalid_param(e);
                        ent = e.r32(c + 8);
                        if (c == e.r32(lp + 4)) invalid_param(e);
                        cur6C = e.r32(c);
                        if (vis) {
                            if (e.r8(ent + 0x5C) != 0) call_v(e, ::game::exe::fn::other::BSP_Matrix_Copy4x4X87, ent + 0x74, {M2});   // Matrix_Copy4x4X87
                            place = true;
                        }
                    } else {
                        const u32 cnt = e.r32(CNT);
                        const u8 dc = e.r8(s + 0xDC);
                        u32 idx, vb;
                        idx = e.call(::game::exe::fn::other::BSP_WeightedIndex_PickBySeed, cnt, nullptr, 0, RET_EAX, s + 0x100).eax;     // WeightedIndex_PickBySeed
                        if (dc) {
                            chk_idx(e, s + 0xF4, idx, 2);
                            vb = e.r32(s + 0xF4);
                        } else {
                            chk_idx(e, s + 0xE4, idx, 2);
                            vb = e.r32(s + 0xE4);
                        }
                        const u32 fac = e.r32(vb + idx * 4);
                        ent = call_i(e, vfn(e, fac, 8), fac, {});
                        ident4x4(e, MID);
                        const u32 vt = e.r32(ent);
                        e.w32(VAL, ent);
                        const u32 g1 = path_get_entity_7aca30(e, e.r32(s + 0x20));
                        const u32 a1 = e.r32(g1 + 0x30);
                        const u32 g2 = path_get_entity_7aca30(e, e.r32(s + 0x20));
                        const u32 a0 = e.r32(g2 + 0x3C);
                        call_v(e, e.r32(vt + 0x98), ent, {a0, a1, MID});
                        const u32 h6 = e.r32(s + 0x70);
                        const u32 node = call_i(e, ::game::exe::fn::scene::fn_485920, s + 0x6C, {h6, e.r32(h6 + 4), VAL});   // list buy node
                        call_v(e, ::game::exe::fn::other::fn_48FFB0, s + 0x6C, {1});                                  // list inc size
                        e.w32(h6 + 4, node);
                        e.w32(e.r32(node + 4), node);
                        call_v(e, vfn(e, ent, 0x114), ent, {s});
                        call_v(e, vfn(e, ent, 0xA0), ent, {});
                        if (e.r8(s + 0xDC) != 0 && e.r32(s + 0x114) != 0 &&
                            ((i32)(e.r32(s + 0x118) - e.r32(s + 0x114)) >> 3) != 0) {
                            const u32 b = e.r32(V + 4);
                            if (!b || !((u32)((i32)(e.r32(V + 8) - b) >> 2) > 1u)) invalid_param(e);
                            e.w32(e.r32(V + 4) + 4, 0x54);
                            const u32 hh = vec_hash_484660(e, V);
                            const u32 ai = e.call(::game::exe::fn::other::BSP_WeightedIndex_PickBySeed, hh, nullptr, 0, RET_EAX, s + 0x120).eax;
                            chk_idx(e, s + 0x114, ai, 3);
                            call_v(e, ::game::exe::fn::soldier::plays, ent, {e.r32(s + 0x114) + ai * 8, 1, 0});    // Soldier_StartAnimation
                        }
                        lst6C = s + 0x6C;
                        cur6C = e.r32(s + 0x70);
                        if (vis) {
                            copy_dwords(e, ent + 0x74, M2, 16);
                            place = true;
                        }
                    }
                    if (place) {
                        if (e.r8(ent + 0x5C) == 0) {
                            call_v(e, vfn(e, ent, 0x11C), ent, {});
                            copy_dwords(e, ent + 0x74, M2, 16);
                        }
                        const u32 c0 = e.r32(ent + 0x48);
                        e.w8(ent + 0xC8, 0);
                        e.w8(ent + 0x10C, 0);
                        for (u32 n = c0; n; n = e.r32(n + 0x44)) node_invalidate_pose_42ed50(e, n);
                        call_v(e, vfn(e, ent, 0xD8), ent, {});
                    } else if (e.r8(ent + 0x5C) != 0) {
                        call_v(e, vfn(e, ent, 0x118), ent, {});
                    }
                }
                e.w32(CNT, e.r32(CNT) + 1);
                k2A += 0x2A;
                k61 += 0x61;
                k36 += 0x36;
                k53 += 0x53;
                ++i;
            } while ((i32)i < (i32)e.r32(s + 0x34));
        }
        L28 = st<R>((R)L28 - (R)e.rf(s + 0x38) * (R)L54);
        const u32 b = e.r32(V + 4);
        if (b) call_v(e, kFree, 0, {b});
        e.w32(V + 4, 0);
        e.w32(V + 8, 0);
        e.w32(V + 12, 0);
    }
}
template <class E>
void traffic_update_members_496bd0(E& e, u32 s) {
    if (pc_mode() == PC53) traffic_update_members_body<E, double>(e, s);
    else traffic_update_members_body<E, float>(e, s);
}

// ================================================================== 008F5A00 BSP_ScenePropertyBag_Parse (ret 0Ch)
// (tokenizer, strict byte, scene database or 0). Text format:  [ "(" base names ")" ] "{" { name ( "=" type value ";"
// | "{" sub bag "}" ) } "}". Types: I F S B E LUA_S R* V3 BIN FA IA V3A. Values are parsed by the exe tokenizer
// children; this function only routes them (format = bit-exact: the harness compares every child call + its args).
// Locals: name = esp+40h (strcpy, 80h bytes in the exe), tok = esp+C0h; ok byte esp+12h is written by ReadInt/ReadFloat.
// memreview: a token has up to 1023 letters, the frame blocks 80h places (the exe wrote on over its frame): a longer name or enum word is cut
constexpr u32 kNamePlaces = 0x80;
template <class E>
inline void strcpy_(E& e, u32 dst, u32 src) {
    for (u32 n = 0; n < kNamePlaces; ++n) {
        const u8 c = n + 1 < kNamePlaces ? e.r8(src + n) : 0;
        e.w8(dst + n, c);
        if (!c) return;
    }
}
// memreview: what a property holds (+4), and the type letters of the text. Whole numbers, floats and yes/no share one plain word; every other kind
// holds an address (text, group, list) or belongs to a table: a template's value of one kind must not be filled from a value of another
enum PropertyKind : u32 { kInteger = 0, kFloat = 1, kText = 2, kYesNo = 3, kEnum = 4, kGroup = 6, kNoLetter = 0xFFFFFFFF };
inline bool oneWord(u32 kind) { return kind == kInteger || kind == kFloat || kind == kYesNo; }
// an enum also takes its word as a text (8F3370 looks it up)
inline bool fits(u32 written, u32 has) { return written == has || (oneWord(written) && oneWord(has)) || (written == kText && has == kEnum); }
template <class E>
u32 kindOfLetter(E& e, u32 token) {
    static constexpr struct { const char* letter; u32 kind; } kLetters[] = {{"I", 0}, {"F", 1}, {"S", 2}, {"B", 3}, {"E", 4}, {"LUA_S", 4}, {"V3", 7}, {"BIN", 8}, {"FA", 9}, {"IA", 10}, {"V3A", 11}};
    for (const auto& l : kLetters) {
        u32 i = 0;
        for (;; ++i) {
            u8 c = e.r8(token + i);
            if (c >= 'a' && c <= 'z') c = u8(c - 32);
            if (c != u8(l.letter[i])) break;
            if (!c) return l.kind;
        }
    }
    return kNoLetter;
}
// Recursion into a sub bag: the x86 adapter calls the exe entry (hooked -> a fresh entry with its own Env/locals); the
// harness (and later native64) recurses directly (the exe side runs the real 8F5A00 recursively).
template <class E> struct scd_direct_rec { static constexpr bool value = false; };
template <> struct scd_direct_rec<HarnessEnv> { static constexpr bool value = true; };
template <class E>
void bag_parse_8f5a00(E& e, u32 bag, u32 tk, u32 strict, u32 db) {
    const u32 NAME = e.local(kNamePlaces), TOK = e.local(kNamePlaces),   // 80h each like the exe frame
               OK = e.local(4), V3 = e.local(0x10), STR = e.local(8);
    auto peek = [&]() { return call_i(e, ::game::exe::fn::text::peekWord, tk, {}); };
    auto cmpi = [&](u32 str, u32 k) { return e.call(::game::exe::fn::cString::compareInsensitive, str, nullptr, 0, RET_EAX, k).eax; };   // fastcall
    auto expect = [&](u32 k) { return call_i(e, ::game::exe::fn::text::expectWord, tk, {k}); };
    auto readtok = [&]() { return call_i(e, ::game::exe::fn::text::readWord, tk, {}); };
    auto consume = [&]() { call_v(e, ::game::exe::fn::text::takeWord, tk, {}); };
    auto match = [&](u32 k) { return (u8)call_i(e, ::game::exe::fn::text::acceptWord, tk, {k}) != 0; };
    auto equals = [&](u32 k) { return (u8)call_i(e, ::game::exe::fn::scene::SceneToken_Equals, tk, {k}) != 0; };
    auto readint = [&]() { return call_i(e, ::game::exe::fn::text::readInteger, tk, {OK}); };
    const auto textEnds = [&]() { peek(); return e.r8(tk + 5) == 0 && e.r8(tk + 4) == 0; };
    // memreview: the number of values of a list, from the file: each takes a letter at least, so more than the letters left is a broken file
    auto readcount = [&]() {
        const u32 n = readint(), left = e.r32(tk + 0x830) - e.r32(tk + 0x834) + 1;
        if (n <= left) return n;
        x32::glog("scene text, line %u: a list of %d values is longer than the text, it stays empty", e.r32(tk + 0x81C), i32(n));
        return 0u;
    };
    auto readflt = [&]() { return bitsf((float)call_d(e, ::game::exe::fn::text::readFloat, tk, {OK})); };   // fstp dword
    auto free2 = [&](u32 p) { call_v(e, kFree2, 0, {p}); };
    auto newc = [&](u32 n) { return call_i(e, kOperatorNew2, 0, {n}); };
    auto ovf = [&](u32 n, u32 m) { const u64 r = (u64)n * m; return (r >> 32) ? 0xFFFFFFFFu : (u32)r; };   // mul/seto/neg/or

    if (cmpi(peek(), ::game::exe::var::rdata::rdata_CE5850) == 0 && db != 0) {                     // "(" base bags ")"
        expect(::game::exe::var::rdata::rdata_CE5850);
        for (;;) {
            peek();
            if (e.r8(tk + 0x80A) != 0) break;
            if (e.r8(tk + 5) == 0 && e.r8(tk + 4) == 0) break;        // inline strlen(token) == 0
            if (cmpi(peek(), ::game::exe::var::rdata::rdata_CE584C) == 0) break;
            const u32 v = call_i(e, ::game::exe::fn::other::BSP_SceneDatabase_LookupNameTableValue, db, {readtok()});       // SceneDatabase_LookupNameTableValue
            call_v(e, ::game::exe::fn::other::BSP_ScenePropertyBag_MergeFrom, bag, {v, 0});                         // MergeFrom
        }
        expect(::game::exe::var::rdata::rdata_CE584C);
    }
    expect(::game::exe::var::rdata::rdata_CE4D38);                                                 // "{"
    while (cmpi(peek(), ::game::exe::var::rdata::rdata_CE4CD4) != 0) {                             // until "}"
        e.w8(OK, 0);
        strcpy_(e, NAME, readtok());
        const u32 pr = call_i(e, ::game::exe::fn::scenePropertyBag::find, bag, {NAME});              // ScenePropertyBag_Find (existing property)
        if (cmpi(peek(), ::game::exe::var::rdata::rdata_CE55BC) != 0) {                            // no "=": "{" sub bag or nothing
            if (cmpi(peek(), ::game::exe::var::rdata::rdata_CE4D38) == 0) {
                u32 sb;
                if (pr && e.r32(pr + 4) != kGroup) {                  // memreview: the template has a plain value of that name: the exe took it for the address of a bag
                    x32::glog("scene text, line %u: \"%s\" is no group, its { } is passed over", e.r32(tk + 0x81C), reinterpret_cast<const char*>(uintptr_t(NAME)));
                    u32 depth = 0;
                    do {
                        if (cmpi(peek(), ::game::exe::var::rdata::rdata_CE4D38) == 0) ++depth;
                        else if (cmpi(peek(), ::game::exe::var::rdata::rdata_CE4CD4) == 0) --depth;
                        consume();
                    } while (depth != 0 && !textEnds());
                    continue;
                }
                if (pr) sb = e.r32(pr + 0xC);
                else {
                    sb = call_i(e, kOperatorNew, 0, {0x114});
                    if (sb) {
                        e.w32(sb, ::game::exe::var::rdata::rdata_D16504);
                        e.w32(sb + 4, ::game::exe::vtable::ScenePropertyBag);
                        e.w32(sb + 8, 0);
                        for (u32 k = 0; k < 0x40; ++k) e.w32(sb + 0xC + 4 * k, 0);
                        e.w32(sb + 0x110, 0);
                        e.w32(sb + 0x10C, 0);
                    }
                    call_v(e, ::game::exe::fn::other::BSP_ScenePropertyBag_AddSubBagProperty, bag, {NAME, sb});             // AddSubBagProperty
                }
                if (scd_direct_rec<E>::value) {
                    const u32 m = e.local_mark();
                    bag_parse_8f5a00(e, sb, tk, strict, 0);
                    e.local_release(m);
                } else call_v(e, ::game::exe::fn::other::BSP_ScenePropertyBag_Parse, sb, {tk, strict, 0});     // Parse(sub bag): exe entry (hooked)
            }
            continue;
        }
        consume();
        if (pr) {                                                     // memreview: see PropertyKind
            const u32 token = peek(), has = e.r32(pr + 4), written = e.r8(tk + 4) != 0 ? u32(kNoLetter) : kindOfLetter(e, token);
            if (written != kNoLetter && !fits(written, has)) {
                x32::glog("scene text, line %u: \"%s\" is written as %s, its template has another type: the template's value stays", e.r32(tk + 0x81C),
                          reinterpret_cast<const char*>(uintptr_t(NAME)), reinterpret_cast<const char*>(uintptr_t(token)));
                while (!textEnds() && cmpi(peek(), ::game::exe::var::rdata::rdata_CE5698) != 0) consume();
                e.w8(OK, (u8)expect(::game::exe::var::rdata::rdata_CE5698));
                continue;
            }
        }
        const bool st = (u8)strict != 0;
        auto type_is = [&](u32 t) { return pr != 0 && e.r32(pr + 4) == t; };
        // I / F / S: "letter" compared with CompareInsensitive; an existing property of that type skips the test, and
        // with a property the letter is consumed again if it is still there (exe order, 8F5B48..8F5B92)
        auto sel_cmp = [&](u32 t, u32 k) -> bool {
            if (!type_is(t)) {
                if (cmpi(peek(), k) != 0) return false;
                consume();
            }
            if (pr && cmpi(peek(), k) == 0) consume();
            return true;
        };
        auto sel_kw = [&](bool tm, u32 k) -> bool {
            if (!tm && !match(k)) return false;
            if (pr) match(k);
            return true;
        };
        if (sel_cmp(0, ::game::exe::var::rdata::rdata_D16528)) {                                   // I
            u32 v = 0;
            if (st || (u8)call_i(e, ::game::exe::fn::text::isInteger, tk, {}) != 0) v = readint();
            if (pr) {
                if (e.r8(OK)) e.w32(pr + 0xC, v);
            } else call_v(e, ::game::exe::fn::bag::addInt, bag, {NAME, v});
        } else if (sel_cmp(1, ::game::exe::var::rdata::rdata_CFAD04)) {                            // F
            u32 v = 0;
            if (st || (u8)call_i(e, ::game::exe::fn::text::isFloat, tk, {}) != 0) v = readflt();
            if (pr) {
                if (e.r8(OK)) e.w32(pr + 0xC, v);
            } else call_v(e, ::game::exe::fn::bag::addFloat, bag, {NAME, x87copy(v)});
        } else if (sel_cmp(2, ::game::exe::var::rdata::rdata_D16524)) {                            // S
            peek();
            if (e.r8(tk + 4) != 0) {
                const u32 q = call_i(e, ::game::exe::fn::other::BSP_SceneTokenizer_ReadQuotedStringRuns, bag, {tk});         // ReadQuotedStringRuns (malloc'd)
                if (pr) call_v(e, ::game::exe::fn::sceneProperty::setFromWord, pr, {q});
                else call_v(e, ::game::exe::fn::other::BSP_ScenePropertyBag_AddStringProperty, bag, {NAME, q});
                free2(q);
            } else if (!pr) call_v(e, ::game::exe::fn::other::BSP_ScenePropertyBag_AddStringProperty, bag, {NAME, ::game::exe::var::strings::empty});
        } else if (sel_kw(type_is(3), ::game::exe::var::rdata::rdata_CE60E4)) {                    // B
            u8 val = 0, got = 0;
            if (match(::game::exe::var::text::true_)) {
                val = 1;
                got = 1;
            } else if (match(::game::exe::var::text::false_)) got = 1;
            if (pr) {
                if (got) e.w8(pr + 0xC, val);
            } else call_v(e, ::game::exe::fn::other::BSP_ScenePropertyBag_AddBoolProperty, bag, {NAME, val});             // dword arg: exe sets only the low byte
        } else if (sel_kw(type_is(4) && (u8)call_i(e, ::game::exe::fn::scene::ScenePropertyDecl_IsEnumLetter, e.r32(pr + 0x28), {}) != 0, ::game::exe::var::rdata::rdata_D162D4)) {   // E
            strcpy_(e, TOK, readtok());
            if (pr) {
                if (match(::game::exe::var::rdata::rdata_CF00B0)) strcpy_(e, TOK, readtok());
                call_v(e, ::game::exe::fn::sceneProperty::setFromWord, pr, {TOK});
            } else {
                const u32 ce = call_i(e, ::game::exe::fn::namedTable::valueOf, e.r32(::game::exe::var::data::data_E1867C), {TOK});   // EnumTable_ReadWord
                if (match(::game::exe::var::rdata::rdata_CF00B0)) {
                    const u32 word = readtok();
                    if (ce) call_v(e, ::game::exe::fn::scene::ScenePropertyBag_AddEnumPropertyFromSymbol, bag, {NAME, ce, word});
                    else call_v(e, ::game::exe::fn::bag::addInt, bag, {NAME, 0});   // memreview: no enum of that name (logged by 48E960): its readers find the number 0
                }
            }
        } else if (sel_kw(type_is(4) && (u8)call_i(e, ::game::exe::fn::script::ScenePropertyDecl_IsLuaSLetter, e.r32(pr + 0x28), {}) != 0, ::game::exe::var::text::LUA_S)) {   // LUA_S
            strcpy_(e, TOK, readtok());
            if (pr) {
                if (match(::game::exe::var::rdata::rdata_CF00B0)) strcpy_(e, TOK, readtok());
                call_v(e, ::game::exe::fn::sceneProperty::setFromWord, pr, {TOK});
            } else {
                u32 ce;
                if ((u8)call_i(e, ::game::exe::fn::namedTable::contains, e.r32(::game::exe::var::data::data_E1867C), {TOK}) == 0) {   // EnumTable_ContainsName
                    const u32 m = call_i(e, kOperatorNew, 0, {0x19C});
                    ce = m ? call_i(e, ::game::exe::fn::other::BSP_CEnum_ConstructStorage, m, {}) : 0u;          // CEnum_ConstructStorage
                    call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, STR, {TOK});                    // NativeString_Assign (by-value temporary)
                    call_v(e, ::game::exe::fn::script::SceneEnum_DeclareSymbolsFromLua, ce, {e.r32(STR), e.r32(STR + 4)});   // DeclareSymbolsFromLua(NativeString)
                    call_v(e, ::game::exe::fn::namedTable::replaceValue, e.r32(::game::exe::var::data::data_E1867C), {TOK, ce});    // InsertOrReplaceCEnumByName
                } else ce = call_i(e, ::game::exe::fn::namedTable::valueOf, e.r32(::game::exe::var::data::data_E1867C), {TOK});
                if (match(::game::exe::var::rdata::rdata_CF00B0)) {
                    const u32 word = readtok();
                    if (ce) call_v(e, ::game::exe::fn::scene::ScenePropertyBag_AddEnumPropertyFromSymbol, bag, {NAME, ce, word});
                    else call_v(e, ::game::exe::fn::bag::addInt, bag, {NAME, 0});   // memreview: no enum of that name (logged by 48E960): its readers find the number 0
                }
            }
        } else if (type_is(5)) {                                      // existing reference property
            static constexpr u32 kK[7] = {::game::exe::var::rdata::rdata_CE60EC, ::game::exe::var::text::RPath, ::game::exe::var::text::RPlane, ::game::exe::var::text::RPlnShp, ::game::exe::var::text::RLPlnShp, ::game::exe::var::text::RLand, ::game::exe::var::text::RFort};
            static const u32 kV[7] = {0, 7, 4, 5, 6, 1, 2};
            u32 code = 0;
            int k = 0;
            for (; k < 7; ++k)
                if (match(kK[k])) {
                    code = kV[k];
                    break;
                }
            if (k == 7) code = match(::game::exe::var::text::RShip) ? 3u : 0u;
            peek();
            if (e.r8(tk + 4) != 0) {
                const u32 t = readtok();
                call_v(e, ::game::exe::fn::scene::SceneProperty_SetReference, pr, {t, 0, code});                // SetReference
            }
        } else if (!pr && [&]() {
                       static constexpr u32 kEq[9] = {::game::exe::var::text::RPath, ::game::exe::var::rdata::rdata_CE60EC, ::game::exe::var::text::RShip, ::game::exe::var::text::RPlane, ::game::exe::var::text::RPlnShp,
                                                  ::game::exe::var::text::RLand, ::game::exe::var::text::RLPlnShp, ::game::exe::var::text::RFort, ::game::exe::var::text::RLPlnShp};
                       for (int k = 0; k < 9; ++k)
                           if (equals(kEq[k])) return true;
                       return false;
                   }()) {                                             // new reference property
            static constexpr u32 kK[8] = {::game::exe::var::rdata::rdata_CE60EC, ::game::exe::var::text::RPath, ::game::exe::var::text::RPlane, ::game::exe::var::text::RPlnShp, ::game::exe::var::text::RLPlnShp, ::game::exe::var::text::RLand, ::game::exe::var::text::RFort, ::game::exe::var::text::RShip};
            static const u32 kV[8] = {0, 7, 4, 5, 6, 1, 2, 3};
            u32 code = 0;
            int k = 0;
            for (; k < 8; ++k)
                if (match(kK[k])) {
                    code = kV[k];
                    break;
                }
            if (k == 8) code = match(::game::exe::var::text::RLPlnShp) ? 6u : 0u;
            peek();
            if (e.r8(tk + 4) != 0) {
                const u32 t = readtok();
                call_v(e, ::game::exe::fn::planes::addReference, bag, {NAME, t, 0, code});         // AddReferenceProperty
            } else call_v(e, ::game::exe::fn::planes::addReference, bag, {NAME, ::game::exe::var::strings::empty, 0, code});
        } else if (sel_kw(type_is(7), ::game::exe::var::rdata::rdata_D16520)) {                    // V3
            e.w32(V3 + 8, 0);
            e.w32(V3 + 4, 0);
            e.w32(V3, 0);
            if ((u8)call_i(e, ::game::exe::fn::text::isFloat, tk, {}) != 0) {
                e.w32(V3, readflt());
                e.w32(V3 + 4, readflt());
                e.w32(V3 + 8, readflt());
            }
            if (pr) {
                const u32 x = e.r32(V3), y = e.r32(V3 + 4), z = e.r32(V3 + 8);
                e.w32(pr + 0xC, x);
                e.w32(pr + 0x10, y);
                e.w32(pr + 0x14, z);
            } else call_v(e, ::game::exe::fn::other::BSP_ScenePropertyBag_AddVector3Property, bag, {NAME, V3});
        } else if (sel_kw(type_is(8), ::game::exe::var::text::BIN)) {                    // BIN
            u32 n = 0, data = 0;
            if (!equals(::game::exe::var::rdata::rdata_CE5698)) {
                n = readcount();
                data = newc(n);
                for (u32 i = 0; i < n; ++i) {
                    const u32 t = readtok();
                    const u8 b = (u8)e.call(::game::exe::fn::other::BSP_SceneProperty_ParseHexByte, t, nullptr, 0, RET_EAX).eax;   // ParseHexByte(ecx = token)
                    e.w8(data + i, b);
                }
            }
            if (pr) {
                if (e.r32(pr + 0x20)) {
                    free2(e.r32(pr + 0x20));
                    e.w32(pr + 0x20, 0);
                }
                e.w32(pr + 0x24, n);
                e.w32(pr + 0x20, data);
            } else call_v(e, ::game::exe::fn::other::BSP_ScenePropertyBag_AddByteArrayProperty, bag, {NAME, data, n, 0});
        } else if (sel_kw(type_is(9), ::game::exe::var::text::FA)) {                    // FA
            u32 n = 0, data = 0;
            if (!equals(::game::exe::var::rdata::rdata_CE5698)) {
                n = readcount();
                data = newc(ovf(n, 4));
                for (u32 i = 0; i < n; ++i) {
                    const u32 v = readflt();
                    e.w32(data + i * 4, v);
                }
            }
            if (pr) {
                if (e.r32(pr + 0x20)) {
                    free2(e.r32(pr + 0x20));
                    e.w32(pr + 0x20, 0);
                }
                e.w32(pr + 0x24, n * 4);
                e.w32(pr + 0x20, data);
            } else call_v(e, ::game::exe::fn::other::BSP_ScenePropertyBag_AddFloatArrayProperty, bag, {NAME, data, n, 0});
        } else if (sel_kw(type_is(0xA), ::game::exe::var::text::IA)) {                  // IA
            u32 n = 0, data = 0;
            if (!equals(::game::exe::var::rdata::rdata_CE5698)) {
                n = readcount();
                data = newc(ovf(n, 4));
                for (u32 i = 0; i < n; ++i) {
                    const u32 v = readint();
                    e.w32(data + i * 4, v);
                }
            }
            if (pr) {
                if (e.r32(pr + 0x20)) {
                    free2(e.r32(pr + 0x20));
                    e.w32(pr + 0x20, 0);
                }
                e.w32(pr + 0x24, n * 4);
                e.w32(pr + 0x20, data);
            } else call_v(e, ::game::exe::fn::other::BSP_ScenePropertyBag_AddIntArrayProperty, bag, {NAME, data, n, 0});
        } else if (sel_kw(type_is(0xB), ::game::exe::var::text::V3A)) {                  // V3A
            u32 n = 0, data = 0;
            if (!equals(::game::exe::var::rdata::rdata_CE5698)) {
                n = readcount();
                data = newc(ovf(n, 12));
                u32 d = data;
                for (u32 k = n; k != 0; --k) {
                    expect(::game::exe::var::rdata::rdata_CE5850);
                    e.w32(V3, readflt());
                    e.w32(V3 + 4, readflt());
                    e.w32(V3 + 8, readflt());
                    expect(::game::exe::var::rdata::rdata_CE584C);
                    const u32 x = e.r32(V3), y = e.r32(V3 + 4), z = e.r32(V3 + 8);
                    e.w32(d, x);
                    e.w32(d + 4, y);
                    e.w32(d + 8, z);
                    d += 12;
                }
            }
            if (pr) call_v(e, ::game::exe::fn::scene::SceneProperty_AssignTwelveByteArray, pr, {n, data, 0});            // AssignTwelveByteArray
            else call_v(e, ::game::exe::fn::other::BSP_ScenePropertyBag_AddVector3ArrayProperty, bag, {NAME, data, n, 0});
        }
        e.w8(OK, (u8)expect(::game::exe::var::rdata::rdata_CE5698));                               // ";"
    }
    expect(::game::exe::var::rdata::rdata_CE4CD4);                                                 // "}"
}

// ================================================================== 004CB420 BSP_SceneEnvironmentBlock_ConstructDefault
// (ret 0, returns this). Straight-line defaults: constant stores into the block and into the global default block
// (E188E0..E18990, E18804) + 10 NativeString members set from literals. Body generated from the exe by
// tools/gen_envblock.py (concrete Unicorn run, stores checked input-independent) -> src/scd_envblock.inc.
// str_lit = exe block "NativeString tmp(lit); dst = tmp; ~tmp" (Resize(tmp, n, 1), memcpy(lit, n+1), Resize(dst, len, 1),
// memcpy, pool return).
template <class E>
inline void str_lit(E& e, u32 tmp, u32 dst, u32 lit, u32 n) {
    e.w32(tmp, 0);
    e.w32(tmp + 4, 0);
    call_v(e, kStringResize, tmp, {n, 1});
    const u32 d = e.r32(tmp + 4);
    if (d) call_v(e, kMemcpy, 0, {d, lit, e.r32(tmp) + 1});
    const u32 len = e.r32(tmp);
    if (dst != tmp) {
        call_v(e, kStringResize, dst, {len, 1});
        if (len != 0) call_v(e, kMemcpy, 0, {e.r32(dst + 4), d, e.r32(dst)});
    }
    if (d) pool_release(e, d, e.r32(tmp));
}
template <class E>
u32 env_block_default_4cb420(E& e, u32 s) {
    const u32 T = e.local(8);
#include "scd_envblock.inc"
    return s;
}

// ================================================================== small SceneProperty switches (jump tables, LUOT 3)
// 008F0640 BSP_SceneProperty_ReleaseValue (ret 0): type-2 -> byte table 8F06F4 -> case table 8F06E0
template <class E>
void prop_release_value_8f0640(E& e, u32 s) {
    static const u8 kIdx[10] = {0, 4, 4, 1, 2, 4, 3, 3, 3, 3};
    const u32 t = e.r32(s + 4) - 2;
    switch (t <= 9 ? kIdx[t] : 4) {
        case 0: {                                                     // string: free(+0Ch)
            const u32 p = e.r32(s + 0xC);
            if (p) {
                call_v(e, kFree2, 0, {p});
                e.w32(s + 0xC, 0);
            }
            break;
        }
        case 1: {                                                     // reference: free(+1Ch), +18h = 0
            const u32 p = e.r32(s + 0x1C);
            if (p) {
                call_v(e, kFree2, 0, {p});
                e.w32(s + 0x1C, 0);
            }
            e.w32(s + 0x18, 0);
            break;
        }
        case 2: {                                                     // sub bag: scalar deleting destructor
            const u32 b = e.r32(s + 0xC);
            if (b) {
                call_v(e, e.r32(e.r32(b)), b, {1});
                e.w32(s + 0xC, 0);
            }
            break;
        }
        case 3:
            call_v(e, ::game::exe::fn::other::BSP_SceneProperty_ReleaseArrayBlock, s + 0x20, {});                        // ReleaseArrayBlock
            break;
        default:
            break;
    }
    e.w32(s + 4, 0);
    e.w32(s + 0xC, 0);
    e.w32(s + 0x28, 0);
    e.w32(s + 8, 0);
}

// 008F1960 BSP_SceneReference_GetTypeLetter (ret 4): out = "R" / "RLand" / ... by [ecx+8] (0..7), else returns it
template <class E>
u32 ref_type_letter_8f1960(E& e, u32 s, u32 out) {
    static constexpr u32 kLit[8] = {::game::exe::var::rdata::rdata_CE60EC, ::game::exe::var::text::RLand, ::game::exe::var::text::RFort, ::game::exe::var::text::RShip, ::game::exe::var::text::RPlane, ::game::exe::var::text::RPlnShp, ::game::exe::var::text::RLPlnShp, ::game::exe::var::text::RPath};
    const u32 t = e.r32(s + 8);
    if (t > 7) return t;
    return call_i(e, ::game::exe::fn::other::BSP_NativeString_AssignCString, out, {kLit[t]});                       // NativeString_AssignCString
}

// 008F4F60 BSP_SceneProperty_Clone (ret 0): new(38h) + constructor by type, copies +34h; type > 11 -> 0
template <class E>
u32 prop_clone_8f4f60(E& e, u32 s) {
    const u32 t = e.r32(s + 4);
    if (t > 0xB) return 0;
    const u32 p = call_i(e, kOperatorNew, 0, {0x38});
    u32 r = 0;
    if (p) {
        switch (t) {
            case 0: r = call_i(e, ::game::exe::fn::other::BSP_ScenePropertyRecord_ConstructType0, p, {e.r32(s + 0xC)}); break;
            case 1: r = call_i(e, ::game::exe::fn::other::BSP_SceneFloatProperty_Construct, p, {x87copy(e.r32(s + 0xC))}); break;
            case 2: r = call_i(e, ::game::exe::fn::sceneProperty::constructText, p, {e.r32(s + 0xC)}); break;
            case 3: r = call_i(e, ::game::exe::fn::other::BSP_ScenePropertyRecord_ConstructType3Byte, p, {(u32)e.r8(s + 0xC)}); break;
            case 4: r = call_i(e, ::game::exe::fn::other::BSP_SceneProperty_ConstructType4RawStorage, p, {e.r32(s + 0x28), e.r32(s + 0xC)}); break;
            case 5: r = call_i(e, ::game::exe::fn::other::BSP_SceneProperty_ConstructType5RawStorage, p, {e.r32(s + 0x1C), e.r32(s + 0x18), e.r32(s + 8)}); break;
            case 6: {
                const u32 b = call_i(e, ::game::exe::fn::scenePropertyBag::clone, e.r32(s + 0xC), {});    // ScenePropertyBag_Clone
                r = call_i(e, ::game::exe::fn::other::BSP_ScenePropertyRecord_Type6ConstructRawStorage, p, {b});
                break;
            }
            case 7: r = call_i(e, ::game::exe::fn::other::BSP_SceneProperty_ConstructType7RawStorage, p, {s + 0xC}); break;
            case 8: r = call_i(e, ::game::exe::fn::other::BSP_SceneProperty_ConstructType8RawStorage, p, {e.r32(s + 0x20), e.r32(s + 0x24), 1}); break;
            default: {                                                // 9 / 10 / 11: (ArrayElementCount(), data, 1)
                const u32 d = e.r32(s + 0x20);
                const u32 n = call_i(e, ::game::exe::fn::sceneProperty::elementCount, s, {});
                static constexpr u32 kCtor[3] = {::game::exe::fn::other::BSP_SceneProperty_ConstructFourByteArrayRawStora, ::game::exe::fn::other::BSP_SceneProperty_ConstructType10RawStorage, ::game::exe::fn::other::BSP_SceneProperty_ConstructType11RawStorage};
                r = call_i(e, kCtor[t - 9], p, {n, d, 1});
                break;
            }
        }
    }
    e.w32(r + 0x34, e.r32(s + 0x34));                                 // (new failed: the exe writes [34h])
    return r;
}

// ================================================================== 008F6FC0 BSP_PropTreeLibrary_LoadExtension (ret 8)
// (dir, ext): list = Vfs_EnumerateResourceList(dir, ext, 1); for each popped name: CPropTreeLibrary_Load(name or "").
// Locals like the exe frame: A = esp+4 (NativeString), B = esp+0Ch (NativeString), L = esp+14h (pooled list {?, head, n}).
template <class E>
void proptree_load_extension_8f6fc0(E& e, u32 s, u32 a0, u32 a1) {
    const u32 A = e.local(8), B = e.local(8), L = e.local(0x10);
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, B, {a1});                                     // NativeString_Assign
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, A, {a0});
    call_v(e, ::game::exe::fn::mission::listFiles, e.r32(::game::exe::var::mission::fileSystem), {L, A, B, 1});              // Vfs_EnumerateResourceList (list returned in L)
    if (e.r32(A + 4)) pool_release(e, e.r32(A + 4), e.r32(A));
    if (e.r32(B + 4)) pool_release(e, e.r32(B + 4), e.r32(B));
    while (e.r32(L + 8) != 0) {
        const u32 p = call_i(e, ::game::exe::fn::other::BSP_PooledStringList_PopFront, L, {A});                    // PooledStringList_PopFront(&A)
        u32 name = e.r32(p + 4);
        if (!name) name = ::game::exe::var::data::emptyPropertyName;
        call_v(e, ::game::exe::fn::scene::CPropTreeLibrary_Load, s, {name});                               // CPropTreeLibrary_Load
        if (e.r32(A + 4)) pool_release(e, e.r32(A + 4), e.r32(A));
    }
    call_v(e, ::game::exe::fn::other::BSP_PooledStringList_ClearStorage, L, {});                                       // PooledStringList_ClearStorage
    call_v(e, kFree, 0, {e.r32(L + 4)});
}

}  // namespace scd
