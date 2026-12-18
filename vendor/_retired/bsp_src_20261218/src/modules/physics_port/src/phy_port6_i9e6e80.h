// phy_port6_i9e6e80.h - luot 6 port_physics_1211. Dich tu ma may bsp_vanilla.exe (capstone). CHUA THU trong game.
#pragma once
#include "phy_math.h"
#include "phy_port5.h"

namespace phy {

namespace p6i9e6e80 {
using p5::xr;
// SSE "x > 0 ? x : -0.0f - x" (exe 81E1F4...): |x|, NaN giu NaN.
inline float sse_abs(float x) { return x > 0.0f ? x : -0.0f - x; }

// Khoi inline cua exe (81DFDE / 81E0F4, lap 2 lan y het): neu b[+C8h] == 0 dung ma tran the gioi +CCh
// (parent: 414DB0(parent) + 413920 Multiply4x4(self+74h; tmp, parent+CCh) -> eax; copy 16 float fld/fstp), roi
// b[+10Ch] = 1 + B63D50 BuildOrthogonalScaledAffineInverse(ecx = obj+110h, edx = obj+CCh) (fastcall, ret 0).
template <class E> void ensure_inverse(E& e, u32 o, u32 tmp) {
    if (e.r8(o + 0xC8) == 0) {
        if (e.r32(o + 0x3C)) call_v(e, ::game::exe::fn::entity::refreshWorld, e.r32(o + 0x3C), {});
        const u32 par = e.r32(o + 0x3C);
        const u32 src = par ? call_i(e, ::game::exe::fn::ship::multiplied, o + 0x74, {tmp, par + 0xCC}) : o + 0x74;
        for (u32 i = 0; i < 16; ++i) e.w32(o + 0xCC + 4 * i, x87copy(e.r32(src + 4 * i)));
        e.w8(o + 0xC8, 1);
        e.w8(o + 0x10C, 0);
    }
    e.w8(o + 0x10C, 1);
    e.call(::game::exe::fn::math::invertAffine, o + 0x110, nullptr, 0, RET_VOID, o + 0xCC);
}
}  // namespace p6i9e6e80

// =====================================================================================================================
// 0081DE10 ship_in_shipyard_hangar thiscall(self) ret 0 -> al. self = tau (ShipUnit).
//  self[1130h] > 0 (co dau) -> 1. Duyet danh sach [[[E188A8]+19CCh]+364h] (nut: +4 ke tiep, +8 shipyard):
//   (b[C8h] == 0 -> 414DB0, kiem 3 lan nhu exe); L = f[[+538h]+A0h]; P1 = M(0,0,L/2), P2 = M(0,0,-L/2) qua
//   4142E0 TransformAffinePoint(ma tran +CCh); 848410 CollectLiveHangarObjects(&vector) -> mang con tro hangar obj.
//   Moi obj: W = f[[o+538h]+A0h]*0.6, H = f[..+A4h]*0.75; (b[10Ch] == 0 -> lam lai nghich dao +110h, xem ensure_inverse;
//   exe kiem 2 lan, lan 2 thuc te chet); Q1/Q2 = P1/P2 trong he obj (4142E0, ma tran +110h).
//   Q1 hoac Q2 co W > |x| && H > |z| -> _free(mang), tra 1. Het obj -> _free(mang) (neu != 0), nut ke tiep. Het -> 0.
// Bien cuc bo theo khung exe: V (S+38h), O1 (S+5Ch), O2 (S+68h), P1 (S+74h), P2 (S+50h), VEC (S+24h std::vector:
// +4 dau, +8 cuoi, +0Ch cap), Q1 (S+8Ch), Q2 (S+80h), T1 (S+98h), T2 (S+D8h).
template <class E> u32 ship_in_shipyard_hangar(E& e, u32 s) {
    using namespace p6i9e6e80;
    if ((i32)e.r32(s + 0x1130) > 0) return 1;
    u32 node = e.r32(e.r32(e.r32(::game::exe::var::theGame) + 0x19CC) + 0x364);
    if (!node) return 0;
    const u32 mk = e.local_mark();
    const u32 V = e.local(12), O1 = e.local(12), O2 = e.local(12), P1 = e.local(12), P2 = e.local(12);
    const u32 VEC = e.local(16), Q1 = e.local(12), Q2 = e.local(12), T1 = e.local(0x40), T2 = e.local(0x40);
    e.w32(V + 4, 0);
    e.w32(V, 0);
    u32 res = 0;
    while (node) {
        if (e.r8(s + 0xC8) == 0) call_v(e, ::game::exe::fn::entity::refreshWorld, s, {});
        const u32 yard = e.r32(node + 8);
        const float L1 = e.rf(e.r32(s + 0x538) + 0xA0);
        e.wf(V + 8, (float)((double)L1 * 0.5));
        if (e.r8(s + 0xC8) == 0) call_v(e, ::game::exe::fn::entity::refreshWorld, s, {});
        call_v(e, ::game::exe::fn::ship::showImpact, V, {O1, s + 0xCC});
        const float L2 = e.rf(e.r32(s + 0x538) + 0xA0);
        for (u32 i = 0; i < 3; ++i) e.w32(P1 + 4 * i, e.r32(O1 + 4 * i));   // movss
        e.wf(V + 8, (float)(-(double)L2 * 0.5));
        if (e.r8(s + 0xC8) == 0) call_v(e, ::game::exe::fn::entity::refreshWorld, s, {});
        call_v(e, ::game::exe::fn::ship::showImpact, V, {O2, s + 0xCC});
        for (u32 i = 0; i < 3; ++i) e.w32(P2 + 4 * i, e.r32(O2 + 4 * i));
        e.w32(VEC + 4, 0); e.w32(VEC + 8, 0); e.w32(VEC + 0xC, 0);
        call_v(e, ::game::exe::fn::ships::BSP_Shipyard_CollectLiveHangarObjects, yard, {VEC});
        u32 first = e.r32(VEC + 4);
        bool hit = false;
        for (u32 idx = 0; first && idx < (u32)((i32)(e.r32(VEC + 8) - first) >> 2); ++idx) {   // sar 2 / jae
            const u32 o = e.r32(first + 4 * idx);
            const u32 dim = e.r32(o + 0x538);
            const float W = (float)xr((double)e.rf(dim + 0xA0) * 0.60000002384185791);
            const float H = (float)xr((double)e.rf(dim + 0xA4) * 0.75);
            if (e.r8(o + 0x10C) == 0) { ensure_inverse(e, o, T1); first = e.r32(VEC + 4); }
            call_v(e, ::game::exe::fn::ship::showImpact, P1, {Q1, o + 0x110});
            if (e.r8(o + 0x10C) == 0) { ensure_inverse(e, o, T2); first = e.r32(VEC + 4); }
            call_v(e, ::game::exe::fn::ship::showImpact, P2, {Q2, o + 0x110});
            if (W > sse_abs(e.rf(Q1)) && H > sse_abs(e.rf(Q1 + 8))) { hit = true; break; }
            if (W > sse_abs(e.rf(Q2)) && H > sse_abs(e.rf(Q2 + 8))) { hit = true; break; }
        }
        if (first) call_v(e, ::game::exe::fn::ship::deleteSlot, 0, {first});
        if (hit) { res = 1; break; }
        node = e.r32(node + 4);
    }
    e.local_release(mk);
    return res;
}

// =====================================================================================================================
// 009E6E80 BSP_ShipAi_ApproachChooseStandoffRange thiscall(self) ret 0. self = ShipAi ([+0] = unit). R = f[+11E4h].
//  954940 RangeCurveClear(bien cuc bo S+40h, F0h byte, khong dung lai) -> inline (xoa 0 bien cuc bo).
//  b[11D4h] && b[11D5h] -> R = -1000. Khac: x = f[[unit+AB0h]+1Ch] >= 0 -> R = x. Khac: mode = [+1234h]: 1/3 -> -1000;
//  c = [unit+B20h]: c && c.vt5C(8) && !827F70(unit[AACh]) -> -1000. Roi theo mode:
//   4: a = (c && c.vt5C(1Ch) && c' ? int c'[7C4h] - 300 : 1000) (- 200 neu 778890 IsOccupantOwner); b = a + 250;
//      R > b || a > R -> R = BD2F10 Random(ecx 1; a, b).
//   2: A = c && vt5C(1Ch) && c' ? 419010(100, .5, 300, .75, f[unit[AA8h]+9C8h]) * int c'[7A0h] : 800;
//      B = c' ? int c'[7A0h] * 0.85 : 1200; owner -> B *= 0.8, A = min(A, 0.9 B); R > B || A > R -> R = Random(A, B).
//   khac: b[1208h]: x = f[unit[AA8h]+490h], lo = .92x, hi = .98x; R > hi || lo > R -> R = Random(lo, hi).
//         b[1208h] == 0: R = 952530(+13B0h) + 300; peak = 9523C0(+12C0h); t = 50, buoc 25, 119 lan: s1 = 955A40(+12C0h; t),
//         s2 = 955A40(+13B0h; t); s1 > 0: w = 419010(0, 2, 1, 1, s1/peak), sc = max(1, s2) [415550 inline] *
//         (f[+1284h]/s1) * w; best >= sc -> best = sc, R = t.
//  Duoi: m = max(811A30(unit[AA8h]; 1.0) * 1.5, 250) (NaN -> NaN); b[12BAh] && f[12B4h] > 0 && 80DF40 > 0 ->
//  R = min(R, f[12B4h] - m) [415510 inline]. u = (f[11E0h] - R)/m (b[1208h]: +-1.25 ra xa 0); k = 419010(.3, .4363,
//  1.3, 0, |u|); goc: b[1208h] && mode 0 -> u < 0 ? pi ([+1204h] = 0) : 0 ([+1204h] = 2); khac c = min(|u|, 1),
//  u < 0 ? (pi + pi*(c+c*c)/2)/2 : 0. Tham so {goc, k, f[11DCh], f[[unit+AB0h]+4]} -> 9E6870 ScoreSlotArc cho 60 o
//  (self+4 + 4Ch*i).
template <class E> void shipai_approach_choose_standoff(E& e, u32 s) {
    using namespace p6i9e6e80;
    const u32 mk = e.local_mark();
    const u32 CUR = e.local(0xF0), ARC = e.local(16);
    for (u32 o = 0; o < 0xF0; o += 4) e.w32(CUR + o, 0);   // 954940 inline (rep stosd 3Ch)
    const u32 R = s + 0x11E4;
    const auto unit = [&]() { return e.r32(s); };
    const auto rnd = [&](float lo, float hi) {
        e.wf(R, (float)call_d(e, ::game::exe::fn::random::between, 1, {fu(lo), fu(hi)}));
    };
    enum { SET_M1000, TAIL, MODE } st = MODE;
    if (e.r8(s + 0x11D4) && e.r8(s + 0x11D5)) {
        st = SET_M1000;
    } else {
        const u32 x = e.r32(e.r32(unit() + 0xAB0) + 0x1C);
        if (fbits(x) >= 0.0f) {
            e.w32(R, x);
            st = TAIL;
        } else {
            const u32 md = e.r32(s + 0x1234);
            if (md == 1 || md == 3) st = SET_M1000;
            else if (const u32 c = e.r32(unit() + 0xB20)) {
                if ((u8)call_i(e, vfn(e, c, 0x5C), c, {8}) && !(u8)call_i(e, ::game::exe::fn::mission::isSmallBoat, e.r32(unit() + 0xAAC), {}))
                    st = SET_M1000;
            }
        }
    }
    if (st == SET_M1000) e.w32(R, ::game::exe::floatBits(-1e+03f));   // -1000.0f
    if (st == MODE) {
        const u32 md = e.r32(s + 0x1234);
        if (md == 4) {
            double v = 1000.0;
            const u32 c = e.r32(unit() + 0xB20);
            if (c && (u8)call_i(e, vfn(e, c, 0x5C), c, {0x1C})) {
                const u32 c2 = e.r32(unit() + 0xB20);
                if (c2) v = xr((double)(i32)e.r32(c2 + 0x7C4) - 300.0);
            }
            float a = (float)v;
            if ((u8)call_i(e, ::game::exe::fn::entity::isOccupantOwner, e.r32(unit() + 0xAA8), {})) a = (float)xr((double)a - 200.0);
            const float b = (float)xr(250.0 + (double)a);
            const float r = fbits(x87copy(e.r32(R)));
            if (r > b || a > r) rnd(a, b);
        } else if (md == 2) {
            double va = 800.0;
            u32 c2 = 0;
            const u32 c = e.r32(unit() + 0xB20);
            if (c && (u8)call_i(e, vfn(e, c, 0x5C), c, {0x1C})) {
                c2 = e.r32(unit() + 0xB20);
                if (c2) {
                    const u32 sp = x87copy(e.r32(e.r32(unit() + 0xAA8) + 0x9C8));
                    const double ip = call_d(e, ::game::exe::fn::math::rampThroughTwo, 0, {::game::exe::floatBits(1e+02f), 0x3F000000u, ::game::exe::floatBits(3e+02f), ::game::exe::floatBits(0.75f), sp});
                    va = xr(ip * (double)(i32)e.r32(c2 + 0x7A0));
                }
            }
            float A = (float)va;
            float B = (float)(c2 ? xr((double)(i32)e.r32(c2 + 0x7A0) * 0.85000002384185791) : 1200.0);
            if ((u8)call_i(e, ::game::exe::fn::entity::isOccupantOwner, e.r32(unit() + 0xAA8), {})) {
                B = (float)xr((double)B * 0.800000011920929);
                const double t = xr(0.89999997615814209 * (double)B);
                if ((double)A > t) A = (float)t;
            }
            const float r = fbits(x87copy(e.r32(R)));
            if (r > B || A > r) rnd(A, B);
        } else if (e.r8(s + 0x1208)) {
            const float x = fbits(x87copy(e.r32(e.r32(unit() + 0xAA8) + 0x490)));
            const float lo = (float)xr(0.92000001668930054 * (double)x);
            const float hi = (float)xr((double)x * 0.98000001907348633);
            const float r = fbits(x87copy(e.r32(R)));
            if (r > hi || lo > r) rnd(lo, hi);
        } else {
            const u32 c13 = s + 0x13B0, c12 = s + 0x12C0;
            e.wf(R, (float)xr(call_d(e, ::game::exe::fn::shipAi::rangeCurveEffectiveRange, c13, {}) + 300.0));
            float t = 50.0f;
            const float step = 25.0f;
            float best = fbits(0x7F7FFFFFu);
            const float peak = (float)call_d(e, ::game::exe::fn::shipAi::rangeCurvePeak, c12, {});
            for (int k = 0; k < 0x77; ++k) {
                const float s1 = (float)call_d(e, ::game::exe::fn::shipAi::rangeCurveSample, c12, {fu(t)});
                const float s2 = (float)call_d(e, ::game::exe::fn::shipAi::rangeCurveSample, c13, {fu(t)});
                if (s1 > 0.0f) {
                    const float q = (float)xr((double)s1 / (double)peak);
                    const float w = (float)call_d(e, ::game::exe::fn::math::rampThroughTwo, 0, {0u, 0x40000000u, 0x3F800000u, 0x3F800000u, x87copy(fu(q))});
                    const float a1 = 1.0f, b1 = fbits(x87copy(fu(s2)));
                    const float mx = a1 > b1 ? a1 : b1;                 // 415550 MaxFloatByRef inline
                    const float ks = (float)xr((double)e.rf(s + 0x1284) / (double)s1);
                    const float cc = (float)xr((double)mx * (double)ks);
                    const float sc = (float)xr((double)cc * (double)w);
                    if (best >= sc) {                                   // fcompi + jb (NaN -> bo qua)
                        best = sc;
                        e.wf(R, t);
                    }
                }
                t = (float)xr((double)step + (double)t);
            }
        }
    }
    // ---- duoi 9E6FBD
    const double tc = call_d(e, ::game::exe::fn::unit::turnCircleRadiusAtThrottle, e.r32(unit() + 0xAA8), {0x3F800000u});
    const float tr = (float)xr(tc * 1.5);
    const float m = 250.0f > tr ? 250.0f : tr;
    if (e.r8(s + 0x12BA) && e.rf(s + 0x12B4) > 0.0f &&
        (i32)call_i(e, ::game::exe::fn::unitInstance::readyTorpedoBarrels, e.r32(unit() + 0xAA8), {}) > 0) {
        const float d = (float)xr((double)e.rf(s + 0x12B4) - (double)m);
        const float a = fbits(x87copy(e.r32(R))), b = fbits(x87copy(fu(d)));
        e.wf(R, b > a ? a : b);                                        // 415510 MinFloatByRef inline
    }
    const bool bl = e.r8(s + 0x1208) != 0;
    float u = (float)xr(xr((double)e.rf(s + 0x11E0) - (double)e.rf(R)) / (double)m);
    if (bl) u = (float)(0.0f > u ? xr((double)u - 1.25) : xr((double)u + 1.25));
    const float au = fbits(fu(u) & 0x7FFFFFFFu);
    const float k = (float)call_d(e, ::game::exe::fn::math::rampThroughTwo, 0, {::game::exe::floatBits(0.3f), 0x3EDF66F3u, ::game::exe::floatBits(1.3f), 0u, x87copy(fu(au))});
    float ang = 0.0f;
    if (bl && e.r32(s + 0x1234) == 0) {
        if (0.0f > u) { ang = fbits(0x40490FDBu); e.w32(s + 0x1204, 0); }
        else e.w32(s + 0x1204, 2);
    } else {
        const float c = au > 1.0f ? 1.0f : au;
        if (0.0f > u) {
            const double pi = 3.1415927410125732;
            const float h = (float)xr(0.5 * xr((double)c + xr((double)c * (double)c)));
            ang = (float)xr(0.5 * xr(pi + xr((double)h * pi)));
        }
    }
    e.wf(ARC, ang);
    e.wf(ARC + 4, k);
    e.w32(ARC + 8, e.r32(s + 0x11DC));
    e.w32(ARC + 0xC, e.r32(e.r32(unit() + 0xAB0) + 4));
    for (u32 i = 0; i < 60; ++i) call_v(e, ::game::exe::fn::ships::BSP_ShipAi_ApproachScoreSlotArc, s + 4 + 0x4C * i, {ARC});
    e.local_release(mk);
}

template <class E>
int dispatch6_i9e6e80(E& e, u32 fn, u32 self, const u32* a, int n, u32* eax, float* st0) {
    auto A = [&](int i) { return i < n ? a[i] : 0u; };
    auto F = [&](int i) { return fbits(A(i)); };
    (void)e; (void)self; (void)eax; (void)st0; (void)A; (void)F;
    switch (fn) {
    case ::game::exe::fn::ai::ship_in_shipyard_hangar: *eax = ship_in_shipyard_hangar(e, self); return 0;
    case ::game::exe::fn::ships::BSP_ShipAi_ApproachChooseStandoffRange: shipai_approach_choose_standoff(e, self); return 0;
    default: return 1;
    }
}

}  // namespace phy
