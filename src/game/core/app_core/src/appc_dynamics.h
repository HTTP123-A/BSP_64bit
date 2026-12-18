// appc_dynamics.h - app_core: GameDynamicsList per-frame update (floating wreck / debris bodies).
// port_app_core_1211 (claude3, 11/12/2026). CHUA THU trong game. Translated from bsp_vanilla.exe (capstone,
// asm\00447b80_BSP_GameDynamicsList_UpdateFrame.asm), every checked-iterator test (0xBF6713) kept at its place.
// List (thiscall self):
//   +04/+08 vector<Pending{obj, float timer}> (8 bytes)    -> timer -= dt; <0 -> ModelGroups_SelectVisibleGroup(last
//            group) + erase by swap-with-last
//   +10: +14/+18 vector<Body{node, float timer, .., body +0C, pos +10..+18, +1C float fade}> (32 bytes)
// x87: the 3x3 rotate of the body position is ((a*m0 + b*m3) + c*m6) etc. evaluated in R; FLD/FSTP copies of the
// position into locals are x87copy (only used as operands, so equal to the float value).
#pragma once
#include <climits>
#include "appc_env.h"
#include "appc_frame.h"
#include "appc_unit.h"

namespace appc {

inline i32 cvtt_ss2si(float f) {   // cvttss2si: NaN / out of range -> 0x80000000
    if (!(f >= -2147483648.0f && f < 2147483648.0f)) return INT_MIN;
    return (i32)f;
}

// checked index i in vector<T> {+04 begin, +08 end} of `sh`-byte elements (exe: test ecx; je bad; sar; cmp; jb ok)
template <class E>
inline void vchk(E& e, u32 vec, u32 i, int sh) {
    const u32 c = e.r32(vec + 4);
    if (!c || i >= (u32)((i32)(e.r32(vec + 8) - c) >> sh)) invalid_param(e);
}

// erase element i of vector<T> (T = n dwords) by copying the last element over it and popping the back
// (exe sequence with its 4 checks, copy = mov/mov (8 bytes) or rep movsd (32 bytes), then end -= size)
template <class E>
inline void erase_swap_last(E& e, u32 vec, u32 i, int sh) {
    const u32 sz = 1u << sh;
    u32 last = e.r32(vec + 8);
    if (e.r32(vec + 4) > last) invalid_param(e);
    const u32 lm = last - sz;
    if (lm > e.r32(vec + 8) || lm < e.r32(vec + 4)) invalid_param(e);
    last -= sz;
    if (last >= e.r32(vec + 8)) invalid_param(e);
    vchk(e, vec, i, sh);
    const u32 dst = e.r32(vec + 4) + (i << sh);
    for (u32 k = 0; k < sz; k += 4) e.w32(dst + k, e.r32(last + k));
    const u32 a = e.r32(vec + 4);
    if (!a) return;
    const u32 en = e.r32(vec + 8);
    if (((i32)(en - a) >> sh) != 0) e.w32(vec + 8, en - sz);
}

// 00447B80 BSP_GameDynamicsList_UpdateFrame (thiscall, (float dt), ret 4)
template <class R, class E>
void dynamics_update_447b80(E& e, u32 s, u32 dtb) {
    const R dt = (R)fbits(dtb);
    // ---------------- pending list
    u32 i = 0;
    for (;;) {
        const u32 c0 = e.r32(s + 4);
        const u32 cnt = c0 ? (u32)((i32)(e.r32(s + 8) - c0) >> 3) : 0u;   // 445DB0 PendingCount
        if (!(i < cnt)) break;
        vchk(e, s, i, 3);
        {
            const u32 p = e.r32(s + 4) + i * 8u + 4;
            e.wf(p, st<R>((R)e.rf(p) - dt));
        }
        vchk(e, s, i, 3);
        if (!(0.0f > e.rf(e.r32(s + 4) + i * 8u + 4))) { ++i; continue; }
        vchk(e, s, i, 3);
        const u32 obj = e.r32(e.r32(s + 4) + i * 8u);
        const u32 gc = e.r32(obj + 0x16C);
        u32 idx = 0;
        if (gc) {
            const i32 n = (i32)(e.r32(obj + 0x170) - gc) >> 4;
            if (n) idx = (u32)(((i32)(e.r32(obj + 0x170) - gc) >> 4) - 1);
        }
        vchk(e, s, i, 3);
        call_v(e, ::game::exe::fn::models::BSP_ModelGroups_SelectVisibleGroup, e.r32(e.r32(s + 4) + i * 8u), {idx});
        erase_swap_last(e, s, i, 3);
    }
    // ---------------- bodies
    const u32 h = e.r32(e.r32(kGameSingleton) + 0x18);
    const u32 gbits = e.r32(::game::exe::var::stepSeconds);
    const u32 v = s + 0x10;
    const u32 mk = e.local_mark();
    const u32 m3 = e.local(48), m4 = e.local(64), vel = e.local(16), hnd = e.local(4), out = e.local(4),
              slot = e.local(4), vecl = e.local(16);
    u32 j = 0;
    for (;;) {
        const u32 c = e.r32(v + 4);
        if (!c || j >= (u32)((i32)(e.r32(v + 8) - c) >> 5)) break;
        vchk(e, v, j, 5);
        const u32 so = j * 32u;
        const u32 body = e.r32(so + e.r32(v + 4) + 0xC);
        vchk(e, v, j, 5);
        {
            const u32 p = e.r32(v + 4) + so + 4;
            e.wf(p, st<R>((R)e.rf(p) - dt));
        }
        const float q = st<R>((R)fbits(gbits) / (R)0.0500000007f);   // fdiv dword [0D0DE84]
        call_v(e, ::game::exe::fn::shared::fn_C43EA0, body, {m3, bitsf(q)});
        call_v(e, ::game::exe::fn::other::Dyn_Transform_Expand3x4To4x4, m3, {m4});
        vchk(e, v, j, 5);
        u32 rec = e.r32(v + 4) + so;
        const R ry = (R)e.rf(rec + 0x14), rx = (R)e.rf(rec + 0x10), rz = (R)e.rf(rec + 0x18);
        const u32 t13 = e.r32(m4 + 0x34);
        e.w32(vecl, e.r32(m4 + 0x30));       // exe copies the ORIGINAL translation (M12, M13, M14) to a local
        e.w32(vecl + 4, t13);                // before subtracting the rotated position (447DE1..447E24)
        e.w32(vecl + 8, e.r32(m4 + 0x38));
        auto M = [&](int k) { return (R)e.rf(m3 + 4u * (u32)k); };
        const float p0 = st<R>((rx * M(0) + ry * M(3)) + rz * M(6));
        const float p1 = st<R>((M(1) * rx + M(4) * ry) + rz * M(7));
        const float p2 = st<R>((rx * M(2) + ry * M(5)) + rz * M(8));
        e.wf(m4 + 0x30, st<R>((R)e.rf(m4 + 0x30) - (R)p0));
        e.wf(m4 + 0x34, st<R>((R)e.rf(m4 + 0x34) - (R)p1));
        e.wf(m4 + 0x38, st<R>((R)e.rf(m4 + 0x38) - (R)p2));
        vchk(e, v, j, 5);
        const u32 n1 = e.r32(e.r32(v + 4) + so);
        if (!(e.r8(n1 + 0x5C) & 2)) call_v(e, ::game::exe::fn::node::refreshWorld, n1, {});
        vchk(e, v, j, 5);
        const u32 n2 = e.r32(e.r32(v + 4) + so);
        if (!(e.r8(n2 + 0x5C) & 2)) call_v(e, ::game::exe::fn::node::refreshWorld, n2, {});
        vchk(e, v, j, 5);
        vchk(e, v, j, 5);
        rec = e.r32(v + 4) + so;
        {
            const R z = (R)e.rf(rec + 0x18), y = (R)e.rf(rec + 0x14), x = (R)e.rf(rec + 0x10);
            const float w = st<R>(((R)e.rf(n2 + 0xF4) * x + (R)e.rf(n2 + 0x104) * y) + (R)e.rf(n2 + 0x114) * z);
            const float hh = st<R>((R)e.rf(n1 + 0x124) + (R)w);
            if (hh > 0.0f && 0.0f > fbits(t13)) {
                call_v(e, ::game::exe::fn::ship::velocity, body, {vel});
                const u32 gs = call_i(e, ::game::exe::fn::settings::get, 0, {});
                const float vy = e.rf(vel + 4);
                i32 id;
                bool go = true;
                if (-e.rf(gs + 0x24) > vy) {
                    id = cvtt_ss2si(e.rf(gs + 0x2C));
                } else if (-e.rf(gs + 0x20) > vy) {
                    id = cvtt_ss2si(e.rf(gs + 0x28));
                } else {
                    go = false;
                    id = 0;
                }
                if (go && id > -1) {
                    e.call(::game::exe::fn::units::effectByName, hnd, std::initializer_list<u32>{1}.begin(), 1, RET_EAX, (u32)id);
                    const u32 parent = e.r32(e.r32(kGameSingleton) + 0x19EC);
                    e.w32(slot, 0);
                    const u32 hv = e.r32(hnd);
                    if (hv) {
                        e.w32(slot, hv);
                        const u32 h2 = e.r32(hnd);
                        if (h2) e.xinc(h2 + 4);
                    }
                    const u32 a4[4] = {e.r32(slot), vecl, 0, 0};
                    e.call(::game::exe::fn::effect::startAtPlace, out, a4, 4, RET_EAX, parent);   // returns out (both exe return paths)
                    const u32 fx = e.r32(out);
                    const u32 o = e.r32(out);
                    if (o) {
                        if (e.xdec(o + 4) == 0) call_v(e, vfn(e, o, 0), o, {});
                        e.w32(out, 0);
                    }
                    if (fx) e.w8(fx + 9, 1);
                    const u32 hv2 = e.r32(hnd);
                    if (hv2) {
                        if (e.xdec(hv2 + 4) == 0) call_v(e, vfn(e, hv2, 0), hv2, {});
                        e.w32(hnd, 0);
                    }
                }
            }
        }
        vchk(e, v, j, 5);
        {
            const u32 nd = e.r32(so + e.r32(v + 4));
            call_v(e, vfn(e, nd, 0x34), nd, {m4});
        }
        vchk(e, v, j, 5);
        bool remove = 0.0f >= e.rf(so + e.r32(v + 4) + 4);   // comiss 0, t; jae (NaN -> keep)
        if (!remove && -50.0 > (double)fbits(t13)) remove = true;
        if (remove) {
            vchk(e, v, j, 5);
            call_v(e, ::game::exe::fn::effects::endNode, e.r32(so + e.r32(v + 4)), {});
            call_v(e, ::game::exe::fn::ship::releaseBody, h, {body});
            erase_swap_last(e, v, j, 5);
            continue;
        }
        vchk(e, v, j, 5);
        if (5.0f > e.rf(e.r32(v + 4) + so + 4)) {
            vchk(e, v, j, 5);
            if (1.0f > e.rf(so + e.r32(v + 4) + 0x1C)) {
                vchk(e, v, j, 5);
                e.w32(e.r32(v + 4) + so + 0x1C, 0x3FC00000u);   // 1.5f
            }
            vchk(e, v, j, 5);
            const u32 r2 = e.r32(v + 4) + so;
            vchk(e, v, j, 5);
            const float fade = st<R>((R)e.rf(r2 + 4) / (R)5.0);
            call_v(e, ::game::exe::fn::node::setVisibility, e.r32(so + e.r32(v + 4)), {bitsf(fade), 0});
        }
        ++j;
    }
    e.local_release(mk);
}

}  // namespace appc
