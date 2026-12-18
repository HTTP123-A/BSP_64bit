// phy_port3.h - luot 3 cua port_physics_1211 (11/12/2026): DriveOrderRing 9F3F80 (AI tau) + cac ham lon con lai.
// Dich tu ma may bsp_vanilla.exe (capstone, work/asm3). Kiem theo NGUONG. CHUA THU trong game.
#pragma once
#include <climits>
#include <vector>
#include "phy_math.h"

namespace phy {

// =====================================================================================================================
// 009F3F80 BSP_ShipAi_DriveOrderRing(blk, float dt)  thiscall, ret 4.
// Cung thuat toan voi MOD/migrate/ai/src/ship_drive.cpp (ocean-64 A1, khop bit PC24/PC53 voi exe 08/12) - o day viet lai
// tren Env (e.r32/e.wf) de chay chung dispatch (Game32Env / HarnessEnv / Legacy32), va goi dung nhu exe:
//   - huong than tau = vcall unit.vt[+50h] (6DFD60 o tau thuong) thay vi doc thang +1050h;
//   - ShipGlobals = call 424C40 (ecx = blk) o dau moi lan 9EC7C0.
// Inline (khong goi exe): 92D730, 438AA0/B10, 419010, 42AC60, 415550, 415690, 9EC7C0, 9D6B40, 9DA250, 9D8B90,
// 80E170/80E190. KHONG gom hanh vi SHIPSTUCK (hybrid features/shipstuck.cpp boc ham nay; xem HOOK_NOTES).
// R = float (PC24) / double (PC53): gia tri nam trong ST tinh bang R, lam tron float tai fstp dword nhu asm.
namespace drv {
inline float fabs_bits(float x) { return fbits(bitsf(x) & 0x7FFFFFFFu); }
inline float neg0(float x) { return -0.0f - x; }   // SUBSS tu [D7A208] (-0)
inline i32 ftol(double d) {                         // BF7420 nhanh SSE2
    if (!(d > -2147483649.0 && d < 2147483648.0)) return INT32_MIN;
    return (i32)d;
}
const float kNegPi = -3.1415927410125732f;
inline float wrap(float d) {                        // duoi chung 438AA0 / 438B10
    if (kNegPi >= d) { do d = d + k2Pi; while (kNegPi >= d); return d; }
    while (d > kPi) d = d - k2Pi;
    return d;
}
inline float add_wrapped(float a, float b) { return wrap(a + b); }
inline float sub_wrapped(float a, float b) { return wrap(a - b); }
template <class R> float interp419(float x0, float y0, float x1, float y1, float x) {
    if (x1 == x0) return y0;
    const R t = (R(x) - R(x0)) / (R(x1) - R(x0));
    const float y = (float)((R(y1) - R(y0)) * t + R(y0));
    const float hi = (y0 > y1) ? y0 : y1;
    const float lo = (y1 > y0) ? y0 : y1;
    if (lo > y) return lo;
    if (y > hi) return hi;
    return y;
}
template <class E> void clamp415690(E& e, u32 va, float lo, float hi) {
    const float x = e.rf(va);
    if (lo > x) { e.wf(va, lo); return; }
    e.wf(va, (x > hi) ? hi : x);
}
inline float slew(float cur, float goal, float step) {   // 42AC60
    const float gap = fabs_bits(cur - goal);
    if (step > gap) return goal;
    return !(goal <= cur) ? cur + step : cur - step;
}
template <class E> void slew_at(E& e, u32 va, float goal, float step) { e.wf(va, slew(e.rf(va), goal, step)); }
// 92D730 UnitController_GetBodyAxisSpeed
template <class R, class E> float axis_speed(E& e, u32 ctrl) {
    const u32 body = e.r32(ctrl + 0x2C), tr = body + 8, mot = e.r32(body + 4);
    const float vx = e.rf(mot), vy = e.rf(mot + 4), vz = e.rf(mot + 8);
    return (float)((R(vy) * R(e.rf(tr + 0x1C)) + R(vx) * R(e.rf(tr + 0x18))) + R(vz) * R(e.rf(tr + 0x20)));
}
// 9DA250 ShipAi_RudderFromHeadingError
template <class R, class E> float rudder(E& e, u32 blk, float err) {
    const u32 unit = e.r32(blk + 0x3FC);
    const float x = -err;
    const float k = e.rf(e.r32(unit + 0x538) + 0x524) * 1.2000000476837158f;
    const float r = x / k;
    float rr = (-1.0f > r) ? -1.0f : ((r > 1.0f) ? 1.0f : r);
    const i32 dir = (i32)e.r32(blk + 0x35C);
    if (dir == 2) rr = neg0(rr);
    const float s = axis_speed<R>(e, e.r32(unit + 0x1018));
    const float a = fabs_bits(s);
    if (0.4000000059604645f > a) return 0.0f;
    float mm = a - 0.4000000059604645f;
    if (0.0f > mm) mm = 0.0f;
    else if (mm > 1.0f) mm = 1.0f;
    float res = mm * rr;
    if ((dir == 2 && s > 0.0f) || (dir == 1 && 0.0f > s)) res = neg0(res);
    return res;
}
// 9D8B90 ShipAi_NeighbourClosingSpeed
template <class R, class E> float closing(E& e, u32 node, u32 pos, i32 kind) {
    const u32 u = e.r32(node + 0x14);
    if (!u || e.r8(u + 0x5E) != 0 || e.r8(node + 0x68) != 0) return 0.0f;
    const float s = axis_speed<R>(e, e.r32(u + 0x1018));
    const float dx = e.rf(pos) - e.rf(node + 0x44);
    const float dz = e.rf(pos + 4) - e.rf(node + 0x48);
    const float d = (float)(R(dx) * R(e.rf(node + 0x54)) + R(e.rf(node + 0x58)) * R(dz));
    if (d > 0.0f) return kind == 1 ? neg0(s) : s;
    return kind == 2 ? neg0(s) : s;
}
// 9EC7C0 UnitBot_ComputeThrottleCeiling(blk; a, b, cc)
template <class R, class E> float ceiling(E& e, u32 blk, float a, float b, float cc) {
    // exe goi GameSettings_GetSingleton 424C40 truoc MOI lan doc truong (7 lan), ecx = blk
    auto G = [&](u32 off) { return e.rf(call_i(e, ::game::exe::fn::settings::get, blk, {}) + off); };
    const float g6ec = G(0x6EC);
    const float r1 = interp419<R>(0.0f, 1.0f, 1.0f, g6ec, b) * a;
    const float ar1 = (r1 > 0.0f) ? r1 : neg0(r1);
    const float g6d0 = G(0x6D0), g6cc = G(0x6CC);
    const float v2 = interp419<R>(g6cc, 1.0f, g6d0, 0.0f, ar1);
    const float g6e4 = G(0x6E4), g6e0 = G(0x6E0);
    const float v3 = interp419<R>(g6e0, 1.0f, g6e4, 0.0f, ar1);
    const float v4 = interp419<R>(1.0f, cc, 0.0f, G(0x6D4), v2);
    const float v5 = interp419<R>(1.0f, cc, 0.0f, G(0x6E8), v3);
    const u32 unit = e.r32(blk + 0x3FC);
    const float thr = e.rf(unit + 0x980);
    const float at = (thr > 0.0f) ? thr : neg0(thr);
    float val = (v4 > at) ? v4 : ((at > v5) ? v5 : at);
    float r = val;
    const u32 lim = e.r32(unit + 0x73C);
    const float l28 = e.rf(lim + 0x28);
    if (!(l28 < 0.0f) && !std::isnan(l28)) {          // COMISS l28, 0 ; JB
        const float q = e.rf(lim + 0x24) / e.rf(blk + 0x3C4);
        if (val > q) r = q;
    }
    if (e.r8(blk + 0x364) != 0) return r;
    const float nr = -r;
    return (-0.625f > nr) ? -0.625f : nr;
}
// 9D6B40 ShipAi_SnapThrottleToProfile(obj = blk+4; float* out, lo, hi)
template <class R, class E> void snap(E& e, u32 obj, u32 outA, float lo, float hi) {
    if (e.r8(obj + 0x41) == 0) {
        if (!(lo < hi)) {
            e.wf(outA, (float)((R(hi) + R(lo)) * R(0.5)));
            return;
        }
        const float v = e.rf(outA);
        i32 iv = ftol((R(v) + R(2)) * R(16) + R(0.5));
        const i32 ihi = ftol((R(hi) + R(2)) * R(16) + R(0.5));
        const i32 ilo = ftol((R(lo) + R(2)) * R(16) + R(0.5));
        if (iv < ilo) iv = ilo;
        else if (iv > ihi) iv = ihi;
        const u8 c0 = e.r8(obj + (u32)iv);
        if (c0 == 0) return;
        i32 downBest = ilo, upBest = ihi, downIdx = iv, upIdx = iv;
        u8 al = c0, bl = c0;
        i32 k = iv;
        if (iv > ilo) {
            do {
                if (al == 0) break;
                const u8 d = e.r8(obj + (u32)(k - 1));
                k -= 1;
                if (d < al) { al = d; downIdx = k; }
                else if (d > c0 && k > downBest) downBest = k;
            } while (k > ilo);
        }
        i32 q = iv;
        if (iv < ihi) {
            do {
                if (bl == 0) break;
                const u8 d = e.r8(obj + (u32)(q + 1));
                q += 1;
                if (d < bl) { bl = d; upIdx = q; }
                else if (d > c0 && q < upBest) upBest = q;
            } while (q < ihi);
        }
        i32 idx;
        if (bl > al) idx = downIdx;
        else if (bl < al) idx = upIdx;
        else if (al < c0) idx = (iv - downIdx >= upIdx - iv) ? upIdx : downIdx;
        else {
            bool lt;
            if (downBest == ilo && upBest == ihi) lt = (iv - downBest) < (upBest - iv);
            else lt = downBest < 0x40 - upBest;
            idx = lt ? downBest : upBest;
        }
        e.wf(outA, (float)idx * 0.0625f - 2.0f);
    }
    const float v = e.rf(outA);
    if (lo > v) { e.wf(outA, lo); return; }
    if (v > hi) { e.wf(outA, hi); return; }
    e.wf(outA, v);
}

template <class R, class E> void drive_impl(E& e, u32 blk, float dt) {
    {   // 9F3F89 dem nguoc lui
        const float t = e.rf(blk + 0x380);
        if (!(t < 0.0f) && !std::isnan(t)) {
            if (3.0f > e.rf(blk + 0x354)) e.wf(blk + 0x354, 3.0f);
            const float t2 = t - dt;
            e.wf(blk + 0x380, t2);
            if (0.0f > t2) { e.wf(blk + 0x380, -1.0f); e.wf(blk + 0x384, 0.0f); }
        }
    }
    if (e.r8(blk + 0x3F5) != 0) return;
    const u32 unit = e.r32(blk + 0x3FC);
    const i32 slot = (i32)e.r32(unit + 0x97C);
    float prevRud = e.rf(unit + 0x83C + (u32)slot * 32u);
    float prevThr = e.rf(unit + 0x838 + (u32)slot * 32u);
    const float s = axis_speed<R>(e, e.r32(unit + 0x1018));
    const bool notAstern = s > -0.4000000059604645f;
    const bool notAhead = 0.4000000059604645f > s;
    float hdg = vcf(e, e.r32(blk + 0x3FC), 0x50);     // 9F407B vt+50h (6DFD60), fstp dword
    const i32 dir = (i32)e.r32(blk + 0x35C);
    if (dir == 2) hdg = add_wrapped(hdg, kPi);
    float err = sub_wrapped(e.rf(blk + 0x324), hdg);
    const bool b364 = e.r8(blk + 0x364) != 0;
    const bool movingOk = dir == 0 || (dir == 1 && notAstern) || (dir == 2 && notAhead);
    const bool dirFlag = dir == 0 || (dir == 1 && b364) || (dir == 2 && !b364);
    const bool f16 = dir == 0 || (b364 ? notAstern : notAhead);
    const bool mism = (dir == 1 && e.r8(blk + 0x36C) != e.r8(blk + 0x364)) ||
                      (dir == 2 && e.r8(blk + 0x36C) == e.r8(blk + 0x364));
    const float ratio = e.rf(blk + 0x37C) / e.rf(unit + 0x9CC);
    const float g = interp419<R>(1.0f, 1.0f, 4.0f, 0.0f, ratio);

    const u32 A84 = blk + 0xA84, A88 = blk + 0xA88, A8C = blk + 0xA8C;
    const float a84 = e.rf(A84);
    if (R(g) > R(a84) + R(0.05f)) {
        if (1.0f > e.rf(A88)) e.wf(A88, (float)(R(dt) * R(2) + R(e.rf(A88))));
        if (e.rf(A8C) > 0.0f) e.wf(A8C, e.rf(A8C) - dt);
        if (!(e.rf(A88) < 1.0f) && !std::isnan(e.rf(A88))) slew_at(e, A84, g, 2.0f * dt);
    } else if (R(a84) - R(0.05f) > R(g)) {
        if (1.0f > e.rf(A8C)) e.wf(A8C, e.rf(A8C) + dt);
        if (e.rf(A88) > 0.0f) e.wf(A88, e.rf(A88) - dt);
        if (!(e.rf(A8C) < 1.0f) && !std::isnan(e.rf(A8C))) slew_at(e, A84, g, dt);
    } else {
        slew_at(e, A84, g, 2.0f * dt);
        if (e.rf(A8C) > 0.0f) e.wf(A8C, e.rf(A8C) - dt);
        if (e.rf(A88) > 0.0f) e.wf(A88, e.rf(A88) - dt);
    }
    {   // 9F4332
        const float x = e.rf(A84);
        if (x > 0.009999999776482582f) {
            const float x2 = x + x;
            const float v = (x2 > 1.5f) ? 1.5f : x2;
            if (v > e.rf(unit + 0x102C)) e.wf(unit + 0x102C, v);
        }
    }
    const float hdgSel = movingOk ? hdg : add_wrapped(hdg, kPi);
    const u32 T1D0 = blk + 0x1D0, R1D4 = blk + 0x1D4;
    if (dir == 0) {
        e.wf(T1D0, 0.0f);
    } else if (e.r32(blk + 0x1C8) != 0) {
        const float b344m = e.rf(blk + 0x344);
        const float mx = 1.0f > b344m ? 1.0f : b344m;   // 415550 max(1, b344)
        const float T = ceiling<R>(e, blk, err, e.rf(A84), mx);
        e.wf(T1D0, T);
        if (mism) {
            const float b344 = e.rf(blk + 0x344);
            if (b364) { if (T > b344) e.wf(T1D0, b344); }
            else { const float nb = -b344; if (nb > T) e.wf(T1D0, nb); }
        }
    }
    snap<R>(e, blk + 4, T1D0, -1.5f, 1.5f);
    const i32 side = !notAstern ? 1 : (!notAhead ? 0 : (b364 ? 0 : 1));
    if (e.r32(blk + 0x1C4) != 0) e.wf(R1D4, rudder<R>(e, blk, err));
    if (movingOk && dirFlag) {
        if (0.0f > e.rf(blk + 0x33C)) clamp415690(e, R1D4, neg0(e.rf(blk + 0x348)), e.rf(blk + 0x348));
    }
    i32 col;
    {
        const float r = e.rf(R1D4);
        if (r > 0.6499999761581421f) col = 0;
        else if (r > 0.25f) col = 1;
        else if (r > -0.25f) col = 2;
        else if (r > -0.6499999761581421f) col = 3;
        else col = 4;
    }
    if (!notAstern) col = 4 - col;
    const u32 rec = blk + (u32)((side * 6 + col) * 0x2C);
    if (e.r8(rec + 0x81C) != 0 || e.r8(rec + 0x848) != 0) {
        if (3.0f > e.rf(blk + 0x354)) e.wf(blk + 0x354, 3.0f);
        if (1.5f > e.rf(unit + 0x1034)) e.wf(unit + 0x1034, 1.5f);
        if (1.5f > e.rf(unit + 0x102C)) e.wf(unit + 0x102C, 1.5f);
        if (col <= 2) { if (e.r8(rec + 0x81C) == 0) col += 1; }
        else { if (e.r8(rec + 0x848) != 0) col += 1; }
        const u32 rec2 = blk + (u32)((side * 6 + col) * 0x2C);
        const float h2 = e.rf(rec2 + 0x828);
        const u32 node = e.r32(rec2 + 0x82C);
        const i32 kind = (i32)e.r32(rec2 + 0x830);
        err = sub_wrapped(h2, hdgSel);
        e.wf(R1D4, rudder<R>(e, blk, err));
        if (dir == 0) {
            if (notAstern) {
                if (!notAhead) clamp415690(e, T1D0, -1.0f, 0.0f);
            } else {
                if (notAhead) clamp415690(e, T1D0, 0.0f, 1.0f);
            }
        } else {
            if (movingOk && dirFlag && node) {
                const u32 nu = e.r32(node + 0x14);
                if (nu && e.r8(nu + 0x5E) == 0) {
                    bool stall = false;
                    if ((i32)e.r32(node + 0x88) != kind) stall = true;
                    else if (e.r8(nu + 0x184) != 0) {
                        const float cs = closing<R>(e, node, blk + 0x184, kind);
                        if (R(cs) > R(e.rf(blk + 0x3C4)) * R(0.75f)) stall = true;
                    }
                    if (stall) {
                        e.wf(blk + 0x380, 1.0f);
                        const float os = axis_speed<R>(e, e.r32(nu + 0x1018));
                        const float a = fabs_bits(os);
                        if (2.0f > a) e.wf(blk + 0x384, (float)((R(2) - R(a)) + R(e.rf(blk + 0x384))));
                    }
                }
            }
            if (e.rf(blk + 0x380) > 0.0f) {
                snap<R>(e, blk + 4, T1D0, -1.0f, 0.0f);
            } else {
                const float T2 = ceiling<R>(e, blk, err, 1.0f, 1.0f);
                e.wf(T1D0, T2);
                if (!(T2 < 0.0f) && !std::isnan(T2)) snap<R>(e, blk + 4, T1D0, -0.5f, T2);
                else snap<R>(e, blk + 4, T1D0, T2, 0.5f);
            }
        }
    }
    // 9F4880 thoat ket / doi chieu (SHIPSTUCK chi doc/ghi lai blk+384h quanh ham nay, khong o day)
    if (dir != 0 && ((0.0f > e.rf(blk + 0x380)) || e.rf(blk + 0x384) > 10.0f)) {
        i32 mode = 0;
        bool bAll0 = true, bAll1 = true;
        for (int k = 0; k < 4; ++k) {
            if (e.r8(blk + 0x848 + 0x2C * k) == 0) bAll0 = false;
            if (e.r8(blk + 0x950 + 0x2C * k) == 0) bAll1 = false;
        }
        const bool allBlocked = side == 0 ? bAll0 : bAll1;
        if (allBlocked) {
            if (1.5f > e.rf(unit + 0x1034)) e.wf(unit + 0x1034, 1.5f);
            if (side == 0) {
                if (e.rf(T1D0) > 0.0f) e.wf(T1D0, 0.0f);
                if (b364 && 0.4000000059604645f > s) mode = 1;
            } else {
                if (0.0f > e.rf(T1D0)) e.wf(T1D0, 0.0f);
                if (!b364 && s > -0.4000000059604645f) mode = 1;
            }
        }
        const float b384 = e.rf(blk + 0x384);
        if (!dirFlag) {
            if (e.r8(blk + 0x36C) == 0 && e.r32(blk + 0x370) == 0 && e.r32(blk + 0x1C8) != 0) {
                const bool x = b364 ? bAll1 : bAll0;
                if (!x) mode = 2;
            }
        } else if (movingOk && !(b384 < 10.0f) && !std::isnan(b384)) {
            if (notAstern && notAhead) mode = 3;
        } else if (f16) {
            const i32 e370 = (i32)e.r32(blk + 0x370);
            if (e370 == 0) {
                if (mode == 0) e.w32(blk + 0x378, 0);
            } else if (e.r32(blk + 0x378) == 0) {
                if (e370 == 1 || e370 == 3 || e.rf(blk + 0x384) > 10.0f) {
                    mode = 4;
                    if (0.5f > e.rf(unit + 0x102C)) e.wf(unit + 0x102C, 0.5f);
                }
            }
        }
        bool go;
        if (e.r8(blk + 0x36C) != 0 && dirFlag && !allBlocked && mode == 0)
            go = !((i32)e.r32(blk + 0x378) == (b364 ? 2 : 1));
        else
            go = mode != 0;
        if (go) {
            if (0.5f > e.rf(unit + 0x1034)) e.wf(unit + 0x1034, 0.5f);
            if (b364) {
                if (e.rf(T1D0) > 0.0f) e.wf(T1D0, 0.0f);
                if (0.4000000059604645f > s) {
                    if (0.0f > e.rf(blk + 0x368)) {
                        e.wf(blk + 0x384, 0.0f);
                        e.w8(blk + 0x364, 0);
                        e.wf(blk + 0x374, -1.0f);
                        e.wf(blk + 0x368, 1.0f);
                    }
                    e.w32(blk + 0x378, 1);
                }
            } else {
                if (0.0f > e.rf(T1D0)) e.wf(T1D0, 0.0f);
                if (s > -0.4000000059604645f) {
                    if (0.0f > e.rf(blk + 0x368)) {
                        e.wf(blk + 0x384, 0.0f);
                        e.w8(blk + 0x364, 1);
                        e.wf(blk + 0x374, -1.0f);
                        e.wf(blk + 0x368, 1.0f);
                    }
                    e.w32(blk + 0x378, 2);
                }
            }
        }
    }
    // 9F4B99 vung chet + slew ga / banh lai -> ring lenh (80E190 / 80E170)
    if (0.05f > fabs_bits(e.rf(T1D0))) {
        const float s2 = axis_speed<R>(e, e.r32(unit + 0x1018));
        if (1.0f > fabs_bits(s2)) e.wf(R1D4, 0.0f);
    }
    const float st = dt * 1.5f;
    prevThr = slew(prevThr, e.rf(T1D0), st);
    prevRud = slew(prevRud, e.rf(R1D4), st);
    e.wf(unit + 0x83C + e.r32(unit + 0x97C) * 32u, prevRud);
    e.wf(unit + 0x838 + e.r32(unit + 0x97C) * 32u, prevThr);
}
}  // namespace drv

template <class E> void shipai_drive_order_ring(E& e, u32 blk, float dt) {
    if (pc_mode() == PC53) drv::drive_impl<double>(e, blk, dt);
    else drv::drive_impl<float>(e, blk, dt);
}

// =====================================================================================================================
// 007F35C0 BSP_PlaneSquadron_GetDisplayName (thiscall, ret) -> eax = char*. Chuoi native {len, ptr} (8 byte).
// +358h != 0: tra +160h (neu +15Ch) hoac +158h, null -> "" (F87445).
// Nguoc lai: chuoi tinh F87448 {len, ptr} (guard F87450 bit 0, atexit CDDE70) = name + "<D08B40>" ... :
//   S2 = Assign(name: +15Ch ? (+160h | "") : [+35Ch].+54h); S1 = Assign(D08B40); S6 = Assign(CE3A70);
//   S5 = S6.ConcatInt(+3CCh); S4 = S5.Concat(S1); S3 = S4.Concat(S2); static = S3 (Resize 41DD40 + memcpy);
//   tra ve static.ptr (hoac ""), giai phong S3,S4,S5,S6,S1,S2 (419CC0 pool + BD1510(ptr, len+1, 1)).
template <class E> u32 squadron_display_name(E& e, u32 s) {
    if (e.r8(s + 0x358) != 0) {
        u32 p = e.r32(s + 0x15C) ? e.r32(s + 0x160) : e.r32(s + 0x158);
        return p ? p : ::game::exe::var::data::data_F87445;
    }
    if ((e.r32(::game::exe::var::data::data_F87450) & 1u) == 0) {
        e.w32(::game::exe::var::data::data_F87450, e.r32(::game::exe::var::data::data_F87450) | 1u);
        e.w32(::game::exe::var::data::data_F87448, 0);
        e.w32(::game::exe::var::data::data_F8744C, 0);
        call_v(e, ::game::exe::fn::scene::atEnd, 0, {::game::exe::fn::shared::fn_CDDE70});           // atexit (cdecl)
    }
    u32 name;
    if (e.r32(s + 0x15C) != 0) {
        name = e.r32(s + 0x160);
        if (!name) name = ::game::exe::var::data::data_F87445;
    } else {
        name = e.r32(e.r32(s + 0x35C) + 0x54);
    }
    u32 mk = e.local_mark();
    u32 S1 = e.local(8), S2 = e.local(8), S3 = e.local(8), S4 = e.local(8), S5 = e.local(8), S6 = e.local(8);
    call_i(e, ::game::exe::fn::other::BSP_NativeString_Assign, S2, {name});
    call_i(e, ::game::exe::fn::other::BSP_NativeString_Assign, S1, {::game::exe::var::rdata::rdata_D08B40});
    u32 r = call_i(e, ::game::exe::fn::other::BSP_NativeString_Assign, S6, {::game::exe::var::strings::dot});
    r = call_i(e, ::game::exe::fn::other::BSP_NativeString_ConcatInt, r, {S5, e.r32(s + 0x3CC)});
    r = call_i(e, ::game::exe::fn::other::BSP_NativeString_Concat, r, {S4, S1});
    u32 src = call_i(e, ::game::exe::fn::other::BSP_NativeString_Concat, r, {S3, S2});
    if (src != ::game::exe::var::data::data_F87448) {
        call_v(e, ::game::exe::fn::other::BSP_NativeString_Resize, ::game::exe::var::data::data_F87448, {e.r32(src), 1});
        if (e.r32(src) != 0) call_v(e, ::game::exe::fn::other::memcpy, 0, {e.r32(::game::exe::var::data::data_F8744C), e.r32(src + 4), e.r32(::game::exe::var::data::data_F87448)});   // memcpy cdecl
    }
    for (u32 str : {S3, S4, S5, S6, S1, S2}) {
        u32 p = e.r32(str + 4);
        if (p) {
            u32 pool = call_i(e, ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0, {});
            call_v(e, ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {p, e.r32(str) + 1, 1});
        }
    }
    e.local_release(mk);
    u32 res = e.r32(::game::exe::var::data::data_F8744C);
    return res ? res : ::game::exe::var::data::data_F87445;
}
// =====================================================================================================================
// 00609620 BSP_HudPlaneScreen_UpdateDropIndicator (thiscall, ret). 3 vector CUC BO cua exe (vector<bool> A "co the
// tha", vector<bool> B "dat goc tha", vector<float> F "muc") chi song trong ham, khong lo ra ngoai -> dung container
// C++ (khong goi new/free cua exe: hanh vi quan sat duoc = cac vcall, giong exe). Truy cap ngoai co -> invalid_param
// (BF6713, khong tro ve trong game) roi thoi.
// plane = +168h; 604C80 GetPayloadFrame -> 0..5 (switch, edx giu = plane); danh sach may bay con plane+48h (next +44h):
//   0,1,2,3,5: con co kind 25h: A += vt210(2Ah,0); B += plane.vt5C(10h) ? 7C7750(plane,0) : 7CC8E0(plane,0);
//              F += 1 - (+490h / +48Ch).
//   4: con dau tien co kind 26h: moi muc j < +488h: A += (byte +654h+j || dword +514h+4j); B += 1; F += 1 - (+5B4h+4j)/+48Ch;
//      hoac kind 25h: nhu tren voi 7CC8E0 -> dung lai o con dau tien khop.
// Moi widget i cua +98h: vt34(byte +190h); A[i] ? (vt88(!B[i],0,1.0) ; A8h[i].vt34(0))
//                                              : (vt88(2,0,1.0) ; A8h[i].vt34(byte +190h) ; ABE6E0(A8h[i]; F[i],0,0,1.0)).
template <class E> void hud_plane_drop_indicator(E& e, u32 h) {
    std::vector<u8> A, B;
    std::vector<float> F;
    auto frac = [&](u32 num, u32 den) { return (float)(1.0 - (double)e.rf(num) / (double)e.rf(den)); };
    auto vsz = [&](u32 off) { u32 f = e.r32(h + off); return f ? (e.r32(h + off + 4) - f) >> 2 : 0u; };
    if (e.r32(h + 0x168) == 0) return;
    const u32 frame = call_i(e, ::game::exe::fn::weapons::BSP_HudPlaneScreen_GetPayloadFrame, h, {});
    const u32 plane = e.r32(h + 0x168);
    if (frame <= 5) {
        u32 p = e.r32(plane + 0x48);
        if (frame != 4) {
            for (; p; p = e.r32(p + 0x44)) {
                if (!vcb(e, p, 0x5C, {0x25})) continue;
                A.push_back((u8)(vc(e, p, 0x210, {0x2A, 0}) & 0xFF));
                u32 g = vcb(e, e.r32(h + 0x168), 0x5C, {0x10}) ? call_i(e, ::game::exe::fn::weapons::BSP_Plane_LevelBombAttitudeGate, e.r32(h + 0x168), {0})
                                                               : call_i(e, ::game::exe::fn::planes::BSP_Plane_DropAttitudeGate, e.r32(h + 0x168), {0});
                B.push_back((u8)(g & 0xFF));
                F.push_back(frac(p + 0x490, p + 0x48C));
            }
        } else {
            for (; p; p = e.r32(p + 0x44)) {
                if (vcb(e, p, 0x5C, {0x26})) {
                    for (i32 j = 0; j < (i32)e.r32(p + 0x488); ++j) {
                        A.push_back((e.r8(p + 0x654 + j) != 0 || e.r32(p + 0x514 + 4 * j) != 0) ? 1 : 0);
                        B.push_back(1);
                        F.push_back(frac(p + 0x5B4 + 4 * j, p + 0x48C));
                    }
                    break;
                }
                if (vcb(e, p, 0x5C, {0x25})) {
                    A.push_back((u8)(vc(e, p, 0x210, {0x2A, 0}) & 0xFF));
                    B.push_back((u8)(call_i(e, ::game::exe::fn::planes::BSP_Plane_DropAttitudeGate, e.r32(h + 0x168), {0}) & 0xFF));
                    F.push_back(frac(p + 0x490, p + 0x48C));
                    break;
                }
            }
        }
    }
    const i32 n = (i32)vsz(0x98);
    if (!e.r32(h + 0x98) || n <= 0) return;
    for (i32 i = 0; i < n; ++i) {
        if ((u32)i >= vsz(0x98)) { invalid_param(e); return; }
        vc(e, e.r32(e.r32(h + 0x98) + 4 * i), 0x34, {e.r8(h + 0x190)});
        if ((size_t)i >= A.size()) { invalid_param(e); return; }
        if (A[i]) {
            if ((u32)i >= vsz(0x98)) { invalid_param(e); return; }
            const u32 w = e.r32(e.r32(h + 0x98) + 4 * i);
            if ((size_t)i >= B.size()) { invalid_param(e); return; }
            vc(e, w, 0x88, {B[i] ? 0u : 1u, 0, fu(1.0f)});
            if ((u32)i >= vsz(0xA8)) { invalid_param(e); return; }
            vc(e, e.r32(e.r32(h + 0xA8) + 4 * i), 0x34, {0});
        } else {
            if ((u32)i >= vsz(0x98)) { invalid_param(e); return; }
            vc(e, e.r32(e.r32(h + 0x98) + 4 * i), 0x88, {2, 0, fu(1.0f)});
            if ((u32)i >= vsz(0xA8)) { invalid_param(e); return; }
            vc(e, e.r32(e.r32(h + 0xA8) + 4 * i), 0x34, {e.r8(h + 0x190)});
            if ((size_t)i >= F.size()) { invalid_param(e); return; }
            if ((u32)i >= vsz(0xA8)) { invalid_param(e); return; }
            call_v(e, ::game::exe::fn::hud::BSP_GuiWidget_SetQuadFloats, e.r32(e.r32(h + 0xA8) + 4 * i), {fu(F[i]), fu(0.0f), fu(0.0f), fu(1.0f)});
        }
    }
}
// =====================================================================================================================
// 00C35E80 DYN_ConvexHull_CleanupPoints (Stan Melax HullLibrary::CleanupVertices). Quy uoc RIENG: edx = vertices (out,
// float[3] lien tiep), ecx khong dung; stack (svcount, svertices, stride, u32* vcount, float normalepsilon, float* scale
// hoac 0), ret 18h; tra al = 1 (moi nhanh). EPS = 1e-6, FLT_MAX.
namespace hull {
template <class E> void add_box(E& e, u32 out, u32 pcount, float cx, float cy, float cz, float dx, float dy, float dz) {
    const float x1 = cx - dx, x2 = cx + dx, y1 = cy - dy, y2 = cy + dy, z1 = cz - dz, z2 = cz + dz;
    const float P[8][3] = {{x1, y1, z1}, {x2, y1, z1}, {x2, y2, z1}, {x1, y2, z1},
                           {x1, y1, z2}, {x2, y1, z2}, {x2, y2, z2}, {x1, y2, z2}};
    for (int i = 0; i < 8; ++i)
        for (int k = 0; k < 3; ++k) e.wf(out + 12 * i + 4 * k, P[i][k]);
    e.w32(pcount, 8);
}
// duong "hop" khi dai bao qua mong / it diem: len = canh nho nhat > EPS; khong co -> 0.01, co -> canh mong = len*0.05
inline void box_dims(float& dx, float& dy, float& dz) {
    const float EPS = 9.99999997e-07f, FMAX = 3.40282347e+38f;
    float len = FMAX;
    if (dx > EPS && len > dx) len = dx;
    if (dy > EPS && len > dy) len = dy;
    if (dz > EPS && len > dz) len = dz;
    if (len == FMAX) {
        dx = dy = dz = 0.00999999978f;
    } else {
        if (EPS > dx) dx = (float)((double)len * 0.05000000074505806);
        if (EPS > dy) dy = (float)((double)len * 0.05000000074505806);
        if (EPS > dz) dz = (float)((double)len * 0.05000000074505806);
    }
}
}  // namespace hull

template <class E>
u32 hull_cleanup_points(E& e, u32 out, u32 svcount, u32 sv, u32 stride, u32 pcount, float neps, u32 scale) {
    const float EPS = 9.99999997e-07f, FMAX = 3.40282347e+38f;
    e.w32(pcount, 0);
    if (scale) { e.wf(scale, 1.0f); e.wf(scale + 4, 1.0f); e.wf(scale + 8, 1.0f); }
    float bmin[3] = {FMAX, FMAX, FMAX}, bmax[3] = {-FMAX, -FMAX, -FMAX};
    for (u32 i = 0, p = sv; i < svcount; ++i, p += stride)
        for (int k = 0; k < 3; ++k) {
            const float v = e.rf(p + 4 * k);
            if (bmin[k] > v) bmin[k] = v;
            if (v > bmax[k]) bmax[k] = v;
        }
    float d[3], c[3];
    for (int k = 0; k < 3; ++k) {
        d[k] = bmax[k] - bmin[k];
        c[k] = (float)((double)d[k] * 0.5 + (double)bmin[k]);
    }
    if (EPS > d[0] || EPS > d[1] || EPS > d[2] || svcount < 3) {
        hull::box_dims(d[0], d[1], d[2]);
        hull::add_box(e, out, pcount, c[0], c[1], c[2], d[0], d[1], d[2]);
        return 1;
    }
    float rc[3] = {0, 0, 0};
    if (scale) {
        for (int k = 0; k < 3; ++k) {
            e.wf(scale + 4 * k, d[k]);
            rc[k] = (float)(1.0 / (double)d[k]);
            c[k] = rc[k] * c[k];
        }
    }
    for (u32 i = 0, p = sv; i < svcount; ++i, p += stride) {
        float px = e.rf(p), py = e.rf(p + 4), pz = e.rf(p + 8);
        if (scale) { px = px * rc[0]; py = py * rc[1]; pz = pz * rc[2]; }
        const u32 n = e.r32(pcount);
        u32 j = 0;
        for (; j < n; ++j) {
            const u32 v = out + 12 * j;
            const float vx = e.rf(v), vy = e.rf(v + 4), vz = e.rf(v + 8);
            if (neps > drv::fabs_bits(vx - px) && neps > drv::fabs_bits(vy - py) && neps > drv::fabs_bits(vz - pz)) {
                // x87: |p-c|^2 va |v-c|^2 deu fstp dword roi so (tong trong ST: PC24 float, PC53 double)
                bool rep;
                if (pc_mode() == PC53) {
                    const double ax = c[0] - px, ay = c[1] - py, az = c[2] - pz, bx = vx - c[0], by = vy - c[1], bz = vz - c[2];
                    rep = (float)((ay * ay + ax * ax) + az * az) > (float)((bx * bx + by * by) + bz * bz);
                } else {
                    const float ax = c[0] - px, ay = c[1] - py, az = c[2] - pz, bx = vx - c[0], by = vy - c[1], bz = vz - c[2];
                    rep = (ax * ax + ay * ay) + az * az > (bx * bx + by * by) + bz * bz;
                }
                if (rep) { e.wf(v, px); e.wf(v + 4, py); e.wf(v + 8, pz); }
                break;
            }
        }
        if (j == n) {
            const u32 v = out + 12 * n;
            e.wf(v, px); e.wf(v + 4, py); e.wf(v + 8, pz);
            e.w32(pcount, n + 1);
        }
    }
    const u32 vc_ = e.r32(pcount);
    for (int k = 0; k < 3; ++k) { bmin[k] = FMAX; bmax[k] = -FMAX; }
    for (u32 i = 0; i < vc_; ++i)
        for (int k = 0; k < 3; ++k) {
            const float v = e.rf(out + 12 * i + 4 * k);
            if (bmin[k] > v) bmin[k] = v;
            if (v > bmax[k]) bmax[k] = v;
        }
    for (int k = 0; k < 3; ++k) d[k] = bmax[k] - bmin[k];
    if (EPS > d[0] || EPS > d[1] || EPS > d[2] || vc_ < 3) {
        for (int k = 0; k < 3; ++k) c[k] = (float)((double)d[k] * 0.5 + (double)bmin[k]);
        hull::box_dims(d[0], d[1], d[2]);
        hull::add_box(e, out, pcount, c[0], c[1], c[2], d[0], d[1], d[2]);
    }
    return 1;
}
// =====================================================================================================================
// 009DE5B0 BSP_ShipAi_HeadingTargetFinalPass(blk; 1 tham so stack KHONG doc), ret 4. Hieu chinh huong dich blk+324h:
// (1) +160h: re theo huong +150h khi lech goc lon; (2) TorpedoAvoidanceAllowed (9DA1D0) && +354h < 0: huong theo +34Ch;
// (3) +604h lang gieng (+608h[]): lực day tach, gioi han +3D0h*1.8; (4) neu khong (1): dung bo tim huong trong
// 9DC2E0 (ecx = blk+A44h, hoac blk+A64h khi doi vung) voi cau truc S {pos, dir, ext0, ext1, r, out, key}.
// Inline: 92D730, 438AA0/B10, 419010, 4155x0/415620, 414EB0, 414C60, 6BC0C0, sqrt/atan2. Goi exe: vt+50h, 9DA1D0,
// 778890, 7788B0, 70D400, 70D5D0, 70E450, 9DC2E0.
namespace hdg {
inline float heading_of(float x, float z) {   // 414EB0: pi/2 - atan2(z, x), [0, 2pi)
    float a = (float)(1.5707963705062866 - (double)(float)std::atan2((double)z, (double)x));
    if (0.0f > a) a = (float)((double)a + 6.2831854820251465);
    return a;
}
inline float clamp3(float v, float lo, float hi) { return lo > v ? lo : (v > hi ? hi : v); }   // 415620
}  // namespace hdg

template <class E> void shipai_heading_final_pass(E& e, u32 b, u32 /*unused*/) {
    using namespace drv;
    const u32 unit0 = e.r32(b + 0x3FC);
    if (!(fabs_bits(axis_speed<double>(e, e.r32(unit0 + 0x1018))) > 1.0f)) return;
    const float hdgT = e.rf(b + 0x324);
    const float a75 = (float)((double)e.rf(b + 0x318) * 0.75);
    const float l32c = e.rf(b + 0x32C);
    u32 mk = e.local_mark();
    const u32 S = e.local(0x24);
    e.w32(S + 0x20, e.r32(b + 0x30C));
    e.w32(S + 0, e.r32(b + 0x184));
    e.w32(S + 4, e.r32(b + 0x188));
    e.wf(S + 0x18, a75 > l32c ? l32c : a75);
    e.wf(S + 0x14, 0.0f);
    e.wf(S + 0x10, 0.0f);
    bool fin = true;
    const float sp = axis_speed<double>(e, e.r32(e.r32(b + 0x3FC) + 0x1018));
    const bool neg = (sp < 0.0f) ? (e.r32(b + 0x35C) == 1) : (e.r32(b + 0x35C) == 2);
    float hdg = vcf(e, e.r32(b + 0x3FC), 0x50);
    if (e.r32(b + 0x35C) == 2) hdg = add_wrapped(hdg, kPi);
    if (e.r8(b + 0x160) != 0) {
        fin = false;
        const float ad = fabs_bits(sub_wrapped(hdg, e.rf(b + 0x324)));
        float f = interp419<double>(0.785398185f, 1.0f, 1.39626348f, 0.0f, ad);
        if (f > 0.0f) {
            if (3.0f > e.rf(b + 0x354)) e.wf(b + 0x354, 3.0f);
            const u32 u = e.r32(b + 0x3FC);
            const float u9c8 = e.rf(u + 0x9C8);
            const float mx = 100.0f > u9c8 ? 100.0f : u9c8;
            const float r = (float)((double)e.rf(b + 0x330) / (double)mx);
            const float t1 = (float)((double)interp419<double>(3.0f, 0.0f, 5.0f, 1.0f, r) * (double)f);
            f = (float)((double)interp419<double>(0.0f, 0.150000006f, e.rf(b + 0x3C8), 1.0f, e.rf(b + 0x14C)) * (double)t1);
            if (f > 0.0f) {
                const float t = (float)(1.5 * (double)f);
                if (t > e.rf(u + 0x102C)) e.wf(u + 0x102C, t);
                const float mag = (float)((double)f * 0.52359879016876221);
                float d = sub_wrapped(hdg::heading_of(e.rf(b + 0x150), e.rf(b + 0x154)), e.rf(b + 0x324));
                if (neg) d = neg0(d);
                e.wf(b + 0x324, add_wrapped(e.rf(b + 0x324), hdg::clamp3(d, neg0(mag), mag)));
            }
        }
    }
    if ((call_i(e, ::game::exe::fn::weapons::BSP_ShipAi_TorpedoAvoidanceAllowed, b, {}) & 0xFF) != 0 && 0.0f > e.rf(b + 0x354)) {
        const float x = e.rf(b + 0x34C), z = e.rf(b + 0x350);
        const float n2 = (float)((double)x * x + (double)z * z);
        if ((double)n2 > 9.9999997473787516e-05) {
            const float h = hdg::heading_of(x, z);
            e.wf(b + 0x324, h);
            if (e.r32(b + 0x35C) == 2) e.wf(b + 0x324, add_wrapped(h, kPi));
        }
    }
    if ((i32)e.r32(b + 0x604) > 0) {
        float sx = 0.0f, sz = 0.0f;
        const float spd = axis_speed<double>(e, e.r32(e.r32(b + 0x3FC) + 0x1018));
        const u32 u = e.r32(b + 0x3FC);
        float s = spd / e.rf(e.r32(u + 0x538) + 0x500);
        if (-0.5f > s) s = -0.5f;
        else if (s > 0.5f) s = 0.5f;
        const float dx = e.rf(b + 0x174) - e.rf(b + 0x184), dz = e.rf(b + 0x178) - e.rf(b + 0x188);
        const float px = e.rf(b + 0x184) + s * dx, pz = e.rf(b + 0x188) + s * dz;
        for (i32 k = 0; k < (i32)e.r32(b + 0x604); ++k) {
            const u32 nd = e.r32(b + 0x608 + 4 * k);
            const u32 o = e.r32(nd + 0x14);
            if (!o || !(e.rf(nd + 0x78) > 0.0f) || e.r8(o + 0x5C) == 0 || e.r8(o + 0x5D) != 0 || e.r8(o + 0x60) != 0 ||
                e.r8(o + 0x5E) != 0)
                continue;
            const float R = (float)(((double)e.rf(e.r32(nd + 0x14) + 0x9C8) + (double)e.rf(u + 0x9C8)) / 1.5);
            const float ddx = px - e.rf(nd + 0x20), ddz = pz - e.rf(nd + 0x24);
            const float d2 = (float)((double)ddz * ddz + (double)ddx * ddx);
            if (!(d2 > 1.0f)) continue;
            if (!((double)R * R > (double)d2)) continue;
            const float l2 = (float)((double)ddx * ddx + (double)ddz * ddz);
            const float L = (double)l2 > 1e-10 ? (float)std::sqrt((double)l2) : 0.0f;
            const float q = L / R;
            const float kk = (float)((double)interp419<double>(0.400000006f, 100.0f, 1.0f, 0.0f, q) / (double)L);
            sx = ddx * kk + sx;
            sz = kk * ddz + sz;
        }
        const float n2 = (float)((double)sx * sx + (double)sz * sz);
        if ((double)n2 > 1e-10) {
            const float L = (float)std::sqrt((double)n2);
            if (L > 1.0f) {
                if ((double)L > 100.0) {
                    const float k = (float)((double)L / 100.0);
                    sx = sx / k;
                    sz = sz / k;
                }
                float v = sub_wrapped(hdg::heading_of(sx, sz), hdg);
                if ((double)v > 1.5707963705062866) v = (float)(3.1415927410125732 - (double)v);
                else if (-1.5707963705062866 > (double)v) v = (float)(-3.1415927410125732 - (double)v);
                v = (float)((double)v / 7.0);
                const float m = (float)((double)e.rf(b + 0x3D0) * 1.7999999523162842);
                v = hdg::clamp3(v, -m, m);
                if (neg) v = neg0(v);
                const u32 mode = e.r32(b + 0x304);
                if (mode == 1) {
                    if (v > 0.0f) {
                        float q = sub_wrapped(hdgT, e.rf(b + 0x324));
                        if (0.0f > q) q = 0.0f;
                        v = (q > v) ? v : q;
                    }
                } else if (mode == 2 && 0.0f > v) {
                    const float q = sub_wrapped(hdgT, e.rf(b + 0x324));
                    const float mn = q > 0.0f ? 0.0f : q;
                    v = v > mn ? v : mn;
                }
                e.wf(b + 0x324, add_wrapped(e.rf(b + 0x324), v));
            }
        }
    }
    if (!fin) { e.local_release(mk); return; }
    u32 srch = b + 0xA44;
    bool cs = true;
    const u32 u = e.r32(b + 0x3FC);
    if (call_i(e, ::game::exe::fn::entity::isOccupantOwner, u, {}) & 0xFF) {
        auto ext0 = [&]() { return (float)call_d(e, ::game::exe::fn::ships::BSP_ShipGroup_StationExtent_0070d400, e.r32(e.r32(b + 0x3FC) + 0x284), {}); };
        auto ext1 = [&]() { return (float)call_d(e, ::game::exe::fn::ships::BSP_ShipGroup_StationExtent_0070d5d0, e.r32(e.r32(b + 0x3FC) + 0x284), {}); };
        const float e0 = ext0(), e1 = ext1();
        const float mx = e1 > e0 ? e1 : e0;
        float r = (float)((double)mx * 2.5);
        const float L = e.rf(e.r32(b + 0x3FC) + 0x9C8);
        const float r8 = (float)(8.0 * (double)L);
        if (!(r > r8)) r = r8;
        const float q = L + e.rf(b + 0x32C);
        if (!(q > r)) r = q;
        const u32 key = call_i(e, ::game::exe::fn::ships::BSP_ShipGroup_ControllerAreaKey, e.r32(e.r32(b + 0x3FC) + 0x284), {});
        if (key != e.r32(S + 0x20)) {
            e.w32(S + 0, e.r32(b + 0x184));
            e.w32(S + 4, e.r32(b + 0x188));
            float a = (float)(1.5707963705062866 - (double)e.rf(b + 0x324));
            if (0.0f > a) a = (float)((double)a + 6.2831854820251465);
            e.wf(S + 8, (float)std::cos((double)a));
            e.wf(S + 0xC, (float)std::sin((double)a));
            e.w32(S + 0x20, call_i(e, ::game::exe::fn::ships::BSP_ShipGroup_ControllerAreaKey, e.r32(e.r32(b + 0x3FC) + 0x284), {}));
            srch = b + 0xA64;
            cs = false;
        }
        e.wf(S + 0x18, r);
        if (e.r32(b + 0x35C) == 2) {
            e.wf(S + 0x10, (float)((double)ext1() + 50.0));
            e.wf(S + 0x14, (float)((double)ext0() + 50.0));
        } else {
            e.wf(S + 0x10, (float)((double)ext0() + 50.0));
            e.wf(S + 0x14, (float)((double)ext1() + 50.0));
        }
    } else if ((call_i(e, ::game::exe::fn::unit::isFormationFollower, e.r32(b + 0x3FC), {}) & 0xFF) && e.r8(b + 0x3A5) != 0) {
        const float r = (float)((double)e.rf(e.r32(b + 0x3FC) + 0x9CC) * 2.5);
        e.wf(S + 0x14, r);
        e.wf(S + 0x10, r);
    }
    if (cs) {
        float a = (float)(1.5707963705062866 - (double)e.rf(b + 0x324));
        if (0.0f > a) a = (float)((double)a + 6.2831854820251465);
        e.wf(S + 8, (float)std::cos((double)a));
        e.wf(S + 0xC, (float)std::sin((double)a));
    }
    if (call_i(e, ::game::exe::fn::ships::BSP_ShipAiAvoidZoneSearcher_FreeBearing, srch, {S}) & 0xFF) e.w32(b + 0x324, e.r32(S + 0x1C));
    e.local_release(mk);
}
// =====================================================================================================================
// 00609BD0 BSP_HudPlaneScreen_UpdateInstruments(hud; float dt, u8 ordnanceView, u8 aimView)  thiscall, ret 0Ch.
// BAN VA HYBRID (4 byte o 609DA7): lenh call 609DA6 (HudDigitGauge_Update 43B370 cua dong ho toc do) bi doi sang ALTHUD
// (MOD/tools/scripts/althud_build.py: goi 43B370 roi ve 4 so do cao). Port goi DICH CUA CHINH LENH CALL do trong exe dang
// chay: target = [609DA7] + 609DABh -> vanilla = 43B370, hybrid = ALTU. Moi ham con khac goi qua exe.
namespace ins {
constexpr u32 kSpeedGaugeCallSite = ::game::exe::fn::other::fn_609DA6;
template <class E> u32 call_target(E& e, u32 site) { return e.r32(site + 1) + site + 5; }
}  // namespace ins

template <class E> void hud_plane_instruments(E& e, u32 s, float dt, u32 a1, u32 a2) {
    call_v(e, ::game::exe::fn::planes::BSP_HudPlaneScreen_HideIndicatorGrid, s, {});
    if (e.r8(e.r32(gGame) + 0x61F) != 0) return;
    const u32 g98c4 = ::game::exe::var::view;
    {
        const u32 ob = e.r32(e.r32(g98c4) + 0x6C);
        const u32 w = e.r32(ob + 0xB8);
        if (w && !vcb(e, w, 0x5C, {0x10}) && !vcb(e, w, 0x5C, {0x16}) && e.r32(ob + 0xFC) == 1)
            call_v(e, ::game::exe::fn::planes::fn_64A530, s + 0x16C, {});
        else
            call_v(e, ::game::exe::fn::planes::fn_64A520, s + 0x16C, {});
    }
    call_v(e, ::game::exe::fn::hud::BSP_HudWidgetQuadFade_Update, s + 0x16C, {fu(dt)});
    u32 plane = e.r32(s + 0x168);
    world_pose(e, plane);
    const float alt = e.rf(plane + 0x100);
    call_i(e, ::game::exe::fn::hud::BSP_HudGaugeNeedle_SetValue, e.r32(s + 0x150), {fu(alt)});
    u32 r = call_i(e, ::game::exe::fn::hud::BSP_HudGaugeNeedle_SetValue, e.r32(s + 0x154), {fu(alt)});
    r = vc(e, e.r32(s + 0xE8), 0x34, {(r & 0xFFFFFF00u) | (50.0 > (double)alt ? 1u : 0u)});
    r = vc(e, e.r32(s + 0xEC), 0x34, {(r & 0xFFFFFF00u) | (50.0 > (double)alt ? 1u : 0u)});
    {   // ucomiss f600, 0 ; lahf ; al = (f600 != 0) -> eax = r.hi16 | ah<<8 | al
        const float f6 = e.rf(e.r32(e.r32(s + 0x168) + 0x538) + 0x600);
        const bool un = std::isnan(f6);
        const u32 ah = 0x02u | ((un || f6 == 0.0f) ? 0x40u : 0u) | (un ? 0x04u : 0u) | ((un || f6 < 0.0f) ? 0x01u : 0u);
        const u32 al = (!un && f6 == 0.0f) ? 0u : 1u;
        vc(e, e.r32(s + 0xD4), 0x34, {(r & 0xFFFF0000u) | (ah << 8) | al});
    }
    float spd = (float)(vcf(e, e.r32(s + 0x168), 0x204) * 1.9459999799728394);
    spd = (float)((double)e.rf(call_i(e, ::game::exe::fn::settings::tuning, 0, {}) + 0x6A0) * (double)spd);
    if (e.r8(::game::exe::var::script::miles) != 0) spd = (float)((double)spd * 0.621);
    const float disp = (999.0 > (double)spd) ? spd : 999.0f;
    {   // L 12/12 (A19g): exe 0x609DA6 has esi = s (mov esi, ecx at entry); the ALTHUD cave reads esi (+108h/+B4h/+168h)
        const u32 ga[2] = {fu(disp), fu(dt)};
        e.call(ins::call_target(e, ins::kSpeedGaugeCallSite), e.r32(s + 0x108), ga, 2, RET_VOID, 0, 0, s);
    }
    plane = e.r32(s + 0x168);
    if (e.r32(plane + 0x970) != 0) {
        const i32 n = (i32)call_i(e, ::game::exe::fn::other::BSP_Unit_CountRemainingOrdnanceRounds, plane, {fu(dt)});   // ret 0: dt o lai tren stack = tham so 2 cua 43B370
        call_v(e, ::game::exe::fn::hud::BSP_HudDigitGauge_Update, e.r32(s + 0x10C), {fu((float)n), fu(dt)});
    }
    call_v(e, ::game::exe::fn::planes::BSP_HudPlaneScreen_UpdateDropIndicator, s, {});
    {
        const float f = e.rf(e.r32(s + 0x168) + 0x9F0);
        const float f2 = f * f;
        call_v(e, ::game::exe::fn::hud::BSP_GuiWidget_SetLocalY, e.r32(s + 0xC8), {fu((float)((double)e.rf(s + 0x114) - (double)f2 * 0.104))});
    }
    if ((e.r32(::game::exe::var::data::data_E19690) & 1u) == 0) {
        e.w32(::game::exe::var::data::data_E19690, e.r32(::game::exe::var::data::data_E19690) | 1u);
        e.w32(::game::exe::var::data::data_E1968C, e.r32(::game::exe::var::rdata::rdata_CF4870));
    }
    {
        float c = e.rf(e.r32(s + 0x168) + 0xE84);
        c = 0.0f > c ? 0.0f : (c > 1.0f ? 1.0f : c);
        const double K = e.rf(::game::exe::var::data::data_E1968C);
        vc(e, e.r32(s + 0xDC), 0x44, {fu((float)(K * 0.5 - (double)c * K))});
    }
    {
        const u32 w = e.r32(e.r32(s + 0xC4) + 0xEC);
        const float az = (float)((double)e.rf(e.r32(s + 0x168) + 0xC68) - 3.1415927410125732);
        const M4 mz = rot_z(az), mx = rot_x(e.rf(e.r32(s + 0x168) + 0xC64)), my = rot_y(e.rf(::game::exe::var::rdata::rdata_CE684C));
        const M4 m = mul(mul(my, mx), mz);
        u32 mk = e.local_mark();
        const u32 lm = e.local(64);
        wm(e, lm, m);
        vc(e, w, 0x38, {lm});
        e.local_release(mk);
    }
    // diem ngam T = vi tri may bay + 1000 * truc toi (+ECh..)
    plane = e.r32(s + 0x168);
    world_pose(e, plane);
    const float vx = (float)((double)e.rf(plane + 0xEC) * 1000.0), vy = (float)((double)e.rf(plane + 0xF0) * 1000.0),
                vz = (float)((double)e.rf(plane + 0xF4) * 1000.0);
    plane = e.r32(s + 0x168);
    world_pose(e, plane);
    const float T[3] = {vx + e.rf(plane + 0xFC), e.rf(plane + 0x100) + vy, e.rf(plane + 0x104) + vz};
    const bool aim = (a2 & 0xFF) != 0;
    u32 kind = 0;
    bool shown = false;
    const u32 tgt = e.r32(e.r32(e.r32(g98c4) + 0xCC) + 0x4C);
    u32 mk = e.local_mark();
    const u32 lT = e.local(16), scr = e.local(16), pos = e.local(16), P = e.local(16), tmp = e.local(16), ps = e.local(16);
    e.wf(lT, T[0]); e.wf(lT + 4, T[1]); e.wf(lT + 8, T[2]);
    auto show = [&](u32 off) { vc(e, e.r32(s + off), 0x34, {e.r8(s + 0x190)}); };
    auto rel = [&](u32 who) { return e.call(::game::exe::fn::side::relation, e.r32(e.r32(s + 0x168) + 0x54), nullptr, 0, RET_EAX, who).eax; };
    auto dist2 = [&](u32 a, u32 b) {   // 427EB0 x2 + 427C90 + 427E30
        const u32 pa = call_i(e, ::game::exe::fn::entity::worldPosition, a, {});
        const u32 pb = call_i(e, ::game::exe::fn::entity::worldPosition, b, {});
        const float dx = e.rf(pb) - e.rf(pa), dy = e.rf(pb + 4) - e.rf(pa + 4), dz = e.rf(pb + 8) - e.rf(pa + 8);
        return (double)dx * dx + (double)dy * dy + (double)dz * dz;
    };
    auto slot_tail = [&]() {   // 60A31B
        if (!shown) show(0x10 + kind * 0x14);
        const u32 mode = e.r32(e.r32(::game::exe::var::missionEvents) + 0x178);
        if (mode == 1 && e.r32(s + 0x18 + kind * 0x14)) show(0x18 + kind * 0x14);
        else if (mode == 2 && e.r32(s + 0x1C + kind * 0x14)) show(0x1C + kind * 0x14);
    };
    plane = e.r32(s + 0x168);
    bool ordn = (a1 & 0xFF) != 0;
    if (plane && !ordn) {
        bool go = true;
        if (!aim && !vcb(e, plane, 0x5C, {0x17})) go = false;
        if (go && e.call(::game::exe::fn::camera::BSP_Camera_ProjectWorldToScreen, lT, std::initializer_list<u32>{1, 1}.begin(), 2, RET_EAX, scr).eax != 7) go = false;
        if (go) {
            if (!aim && vcb(e, e.r32(s + 0x168), 0x5C, {0x17})) {
                const u32 w = e.r32(s + 0x38);
                if (w) {
                    vc(e, w, 0x88, {1, 0, fu(1.0f)});
                    const u32 rp = call_i(e, ::game::exe::fn::widget::place, e.r32(s + 0x38), {tmp});
                    e.w32(pos, e.r32(scr)); e.w32(pos + 4, e.r32(scr + 4)); e.w32(pos + 8, e.r32(rp + 8));
                    call_v(e, ::game::exe::fn::widget::setPlace, e.r32(s + 0x38), {pos});
                    show(0x38);
                }
            } else {
                if (tgt && e.r8(tgt + 0x5D) == 0) {
                    const double d2 = dist2(e.r32(s + 0x168), tgt);
                    if ((double)e.rf(e.r32(s + 0x168) + 0x49C) > d2) {
                        if (!vcb(e, tgt, 0x10C)) {
                            if (rel(tgt) == 1) { show(0x20); shown = true; }
                            else if (!vcb(e, tgt, 0x5C, {0x36})) show(0x14);
                        } else {
                            if (rel(tgt) != 1 && !vcb(e, tgt, 0x5C, {0x36}) && tgt != e.r32(s + 0x168)) show(0x14);
                        }
                    }
                }
                if (aim && !shown) {
                    const u32 t2 = e.r32(e.r32(e.r32(g98c4) + 0xCC) + 0x4C);
                    if (t2 && vcb(e, t2, 0x10C)) {
                        const float d2 = (float)dist2(t2, e.r32(s + 0x168));
                        if (e.rf(e.r32(s + 0x168) + 0x49C) > d2) { show(0x20); shown = true; }
                    }
                }
                call_i(e, ::game::exe::fn::widget::place, e.r32(s + 0x10), {ps});
                e.w32(ps, e.r32(scr)); e.w32(ps + 4, e.r32(scr + 4));
                for (u32 off : {0x10u, 0x20u, 0x18u, 0x1Cu, 0x14u})
                    if (e.r32(s + off)) call_v(e, ::game::exe::fn::widget::setPlace, e.r32(s + off), {ps});
                if (aim) slot_tail();
            }
        }
    } else if (!plane && !ordn) {
        if (aim) slot_tail();
    } else {
        // 60A42C che do vu khi (ecx = plane, ca khi plane = 0)
        bool proj = true;
        auto rdP = [&](u32 rp) { e.w32(P, e.r32(rp)); e.w32(P + 4, e.r32(rp + 4)); e.w32(P + 8, e.r32(rp + 8)); };
        if (call_i(e, ::game::exe::fn::armedPlane::carriesBombs, plane, {0}) & 0xFF) {
            kind = 2;
            rdP(call_i(e, ::game::exe::fn::weapons::BSP_Plane_PredictBombImpactPoint, e.r32(s + 0x168), {tmp}));
            vc(e, e.r32(s + 0x38), 0x88, {e.r32(e.r32(s + 0x168) + 0xC4) != 0x10 ? 1u : 0u, 0, fu(1.0f)});
            if (!(call_i(e, ::game::exe::fn::other::BSP_Unit_CanReleaseOrdnance, e.r32(s + 0x168), {}) & 0xFF)) { proj = false; shown = true; }
        } else if (call_i(e, ::game::exe::fn::armedPlane::carriesRocket, e.r32(s + 0x168), {0}) & 0xFF) {
            kind = 1;
            rdP(call_i(e, ::game::exe::fn::weapons::BSP_Plane_PredictRocketImpactPoint, e.r32(s + 0x168), {tmp}));
        } else if (call_i(e, ::game::exe::fn::armedPlane::carriesMen, e.r32(s + 0x168), {0}) & 0xFF) {
            kind = 4;
            rdP(call_i(e, ::game::exe::fn::planes::BSP_Plane_OrdnanceReleasePointWorld, e.r32(s + 0x168), {tmp}));
        } else if (call_i(e, ::game::exe::fn::armedPlane::carriesDepthCharge, e.r32(s + 0x168), {0}) & 0xFF) {
            kind = 5;
            rdP(call_i(e, ::game::exe::fn::weapons::BSP_Plane_PredictBombImpactPoint, e.r32(s + 0x168), {tmp}));
            if (tgt && rel(tgt) == 0 && !vcb(e, tgt, 0x5C, {0x36}) && tgt != e.r32(s + 0x168)) show(0x78);
        } else if (call_i(e, ::game::exe::fn::armedPlane::carriesTorpedo, e.r32(s + 0x168), {0}) & 0xFF) {
            kind = 3;
            proj = false;
            show(0x5C);
            float y = 0.25f;
            if ((double)alt > 45.0) {
                const float t = (float)(((double)alt - 45.0) * 0.0005);
                const float v = (t > 0.05000000074505806) ? 0.05f : t;
                y = (float)(0.25 - ((double)v + 0.015));
            }
            call_v(e, ::game::exe::fn::hud::BSP_GuiWidget_SetLocalY, e.r32(s + 0x5C), {fu(y)});
            if (tgt && rel(tgt) == 0 && !vcb(e, tgt, 0x5C, {0x36}) && tgt != e.r32(s + 0x168)) show(0x50);
            slot_tail();
        } else {
            proj = false;
            shown = true;
        }
        if (kind != 3) {
            if (proj && e.call(::game::exe::fn::camera::BSP_Camera_ProjectWorldToScreen, P, std::initializer_list<u32>{1, 1}.begin(), 2, RET_EAX, scr).eax != 7) {
                proj = false;
                shown = true;
            }
            if (proj) {
                const u32 base = s + kind * 0x14;
                const float x = (float)((double)e.rf(scr) + 0.25), yv = (float)((double)e.rf(scr + 4) + 0.25);
                call_v(e, ::game::exe::fn::hud::BSP_GuiWidget_SetLocalXYAndBounds, e.r32(base + 0x10), {fu(x), fu(yv)});
                for (u32 off : {0x18u, 0x1Cu, 0x14u, 0x20u})
                    if (e.r32(base + off)) call_v(e, ::game::exe::fn::hud::BSP_GuiWidget_SetLocalXYAndBounds, e.r32(base + off), {fu(x), fu(yv)});
                if (kind == 1) {
                    const u32 t = e.r32(e.r32(e.r32(g98c4) + 0xCC) + 0x4C);
                    if (t && e.r8(t + 0x5D) == 0 && e.r32(s + 0x168)) {
                        if (rel(t) == 1) { show(0x34); shown = true; }
                        else show(0x28);
                    }
                }
            }
            slot_tail();
        }
    }
    e.local_release(mk);
    // 60A37F
    {
        const u32 o = e.r32(s + 0x168) + 0x72C;
        if (vcb(e, o, 0x38)) {
            const u32 p = e.r32(s + 0x168);
            world_pose(e, p);
            call_v(e, ::game::exe::fn::planes::BSP_HudPlaneScreen_StepLowAltitudeBlink, s, {e.r32(p + 0x100)});
        }
    }
    {
        const float prev = e.rf(s + 0x138), cur = e.rf(e.r32(s + 0x168) + 0xE84);
        const u32 w = e.r32(s + 0xE0);
        if (prev > cur) {
            if (!vcb(e, w, 0x38)) vc(e, e.r32(s + 0xE0), 0x34, {1});
            call_v(e, ::game::exe::fn::planes::BSP_HudPlaneScreen_PulseAlpha, s, {});
        } else if (cur > prev) {
            if (vcb(e, w, 0x38)) {
                vc(e, e.r32(s + 0xE0), 0x34, {0});
                vc(e, e.r32(s + 0xE0), 0x4C, {fu(0.0f)});
                e.w8(s + 0x140, 0);
            }
        }
        e.w32(s + 0x138, e.r32(e.r32(s + 0x168) + 0xE84));
    }
    vc(e, e.r32(s + 0xBC), 0x34, {0});
    {
        const u32 pl = e.r32(s + 0x168);
        const double a194 = e.rf(call_i(e, ::game::exe::fn::settings::tuning, 0, {}) + 0x194);
        const double a198 = e.rf(call_i(e, ::game::exe::fn::settings::tuning, 0, {}) + 0x198);
        const float a19c = e.rf(call_i(e, ::game::exe::fn::settings::tuning, 0, {}) + 0x19C);
        const double t198 = (double)e.rf(pl + 0xBF0) * a198;
        float W[3] = {(float)(a194 * e.rf(pl + 0xBE8) + t198), (float)(a194 * e.rf(pl + 0xBEC) + t198), e.rf(::game::exe::var::data::data_F8757C)};
        const u32 cls = e.r32(pl + 0x538);
        const float q = (float)(vcf(e, e.r32(s + 0x168), 0x38) / (double)e.rf(cls + 0x188) - 1.0);
        if (q > 0.0f) {
            const float t = (float)((double)q * a19c);
            W[0] = W[0] + t; W[1] = W[1] + t; W[2] = t + W[2];
        }
        const float m = e.rf(call_i(e, ::game::exe::fn::settings::tuning, 0, {}) + 0x1A0);
        float L = len_thr((float)((double)W[0] * W[0] + (double)W[1] * W[1] + (double)W[2] * W[2]));
        if (L > m) L = m;
        const float t164 = e.rf(s + 0x164) - dt;
        e.wf(s + 0x164, t164);
        if (0.0f > t164) {
            const bool flip = e.r8(s + 0x160) == 0;
            e.w8(s + 0x160, flip ? 1 : 0);
            const u32 G1 = call_i(e, ::game::exe::fn::settings::tuning, 0, {}), G2 = call_i(e, ::game::exe::fn::settings::tuning, 0, {});
            const float v = flip ? drv::interp419<double>(0.0f, e.rf(G2 + 0x1B0), m, e.rf(G1 + 0x1B4), L)
                                 : drv::interp419<double>(0.0f, e.rf(G2 + 0x1AC), m, e.rf(G1 + 0x1A8), L);
            e.wf(s + 0x164, v);
            const u32 H1 = call_i(e, ::game::exe::fn::settings::tuning, 0, {}), H2 = call_i(e, ::game::exe::fn::settings::tuning, 0, {});
            const float sv = e.rf(s + 0x164);
            const float hi = (float)((double)e.rf(H1 + 0x1B8) * sv);
            const float lo = (float)(-(double)sv * e.rf(H2 + 0x1B8));
            const double rnd = call_d(e, ::game::exe::fn::random::between, 1, {fu(lo), fu(hi)});
            e.wf(s + 0x164, (float)(rnd + e.rf(s + 0x164)));
        }
        bool on = e.r8(s + 0x160) != 0 && L > 0.0f;
        if (!on) {
            const float thr = (float)((double)e.rf(call_i(e, ::game::exe::fn::settings::tuning, 0, {}) + 0x1BC) * m);
            on = !(L < thr) && !std::isnan(L) && !std::isnan(thr);   // jb: NaN -> tat
        }
        if (on) {
            if (e.r8(s + 0x160) == 0) L = (float)((double)L * 0.5);
            const u32 cam = e.r32(e.r32(gGame) + 0x1ED4);
            if (cam) call_v(e, ::game::exe::fn::camera::BSP_CameraMover_ClampZoom, cam, {fu((float)((double)e.rf(call_i(e, ::game::exe::fn::settings::tuning, 0, {}) + 0x1A4) * L))});
        } else {
            const u32 fx = e.r32(s + 0x15C);
            if (fx) {
                call_v(e, ::game::exe::fn::pointEffect::stopAllParts, fx, {});
                e.w8(fx + 9, 1);
                call_v(e, ::game::exe::fn::other::BSP_EffectReference_AdoptWithoutRetain, s + 0x15C, {0});
            }
        }
    }
    const u32 pl = e.r32(s + 0x168);
    vc(e, e.r32(s + 0x11C), 0x34, {(pl && e.r32(pl + 0xC30)) ? 1u : 0u});
}
// =====================================================================================================================
// 0049B1F0 BSP_PlaneDebris_Tick(self; float dt) thiscall, ret 4. Mau vo may bay roi: self+20h = vector<Piece 54h byte>
// (first +24h, last +28h); self+44h = entity nguon (0 = het nguon), +48h/+49h co, +4Ch bo dem sinh.
// Sinh (bo dem < 0 va con nguon): RNG BD2F10 (ecx = 0) nhu exe, 495D40 resize(n+1, Piece rong) + 47BE80 [n] qua exe,
// class = bang toan cuc E18760[pick 480A90]. Moi manh: trong luc -9.81*cls+58h, can +48h, vi tri +8h, van toc +14h,
// goc +20h, toc do goc +2Ch (giam dan +38h), song +44h; cham nuoc/dat -> hieu ung toe (8685E0, refptr qua
// InterlockedIncrement/Decrement IAT CE221C/CE2220) va het song. Entity hien thi tao bang cls.vt+8 (factory).
// Het manh + khong con nguon -> vt0(1) huy chinh no. Inline: 42B2F0, 419010, 413920 (M*M), 4134F0.
// 47C2A0 (euler: RotZ*RotX*RotY) inline.
namespace deb {
template <class E> float rnd(E& e, float lo, float hi) { return (float)call_d(e, ::game::exe::fn::random::between, 0, {fu(lo), fu(hi)}); }
template <class E> void ref_inc(E& e, u32 p) { call_i(e, e.r32(::game::exe::var::imports::interlockedIncrement), 0, {p + 4}); }
template <class E> void ref_release(E& e, u32 p) {
    if (call_i(e, e.r32(::game::exe::var::imports::interlockedDecrement), 0, {p + 4}) == 0) call_v(e, e.r32(e.r32(p)), p, {});
}
// 8685E0 PointEffect_CreateFromPosition(ecx = &out, edx = fx mgr; refptr cls (by value), pos*, 0, 0) -> handle trong out
template <class E> u32 create_fx(E& e, u32 out, u32 cls_ref, u32 pos) {
    if (cls_ref) ref_inc(e, cls_ref);
    return e.call(::game::exe::fn::effect::startAtPlace, out, std::initializer_list<u32>{cls_ref, pos, 0, 0}.begin(), 4, RET_EAX,
                  e.r32(e.r32(gGame) + 0x19EC)).eax;
}
inline float sgn(float s) { return 0.0f > s ? -1.0f : (s > 0.0f ? 1.0f : 0.0f); }
}  // namespace deb

template <class E> void plane_debris_tick(E& e, u32 s, float dt) {
    bool keep = false;
    if (e.r8(s + 0x49) == 0 && e.r32(s + 0x44) == 0) {
        e.w8(s + 0x49, 1);
        e.w32(::game::exe::var::data::data_E186E8, e.r32(::game::exe::var::data::data_E186E8) + 1);
    }
    if (e.r8(s + 0x48) != 0 || e.r8(s + 0x49) == 0) keep = true;
    const float t = e.rf(s + 0x4C) - dt;
    e.wf(s + 0x4C, t);
    u32 mk = e.local_mark();
    if (e.r32(s + 0x44) != 0 && e.r8(s + 0x49) == 0 && 0.0f > t) {
        e.wf(s + 0x4C, deb::rnd(e, e.rf(::game::exe::var::data::data_E186F8), e.rf(::game::exe::var::data::data_E186F4)));
        const u32 ent = e.r32(s + 0x44);
        world_pose(e, ent);
        const u32 vel = e.local(16);
        vc(e, ent, 0x34, {vel});
        const u32 m = ent + 0xCC;
        const bool is_small = (call_i(e, ::game::exe::fn::planes::turnsWell, ent, {}) & 0xFF) != 0;
        const u32 tf = e.r32(::game::exe::var::data::data_E18760);
        const i32 nt = tf ? (i32)((e.r32(::game::exe::var::data::data_E18764) - tf) >> 2) : 0;
        const u32 f = e.r32(s + 0x24);
        const i32 cnt = f ? (i32)(e.r32(s + 0x28) - f) / 0x54 : 0;
        {
            u32 a[22] = {(u32)(cnt + 1)};   // Piece truyen theo gia tri (exe: rac tren stack) -> 0
            e.call(::game::exe::fn::effects::fn_495D40, s + 0x20, a, 22, RET_VOID);
        }
        const u32 el = call_i(e, ::game::exe::fn::effects::fn_47BE80, s + 0x20, {(u32)cnt});
        i32 idx = (i32)e.call(::game::exe::fn::other::BSP_WeightedIndex_PickBySeed, s + 0xD, nullptr, 0, RET_EAX, ::game::exe::var::data::data_E1877C).eax;
        e.w32(el + 0x50, (u32)idx);
        if (idx < 0) idx = 0;
        else if (idx > nt - 1) idx = nt - 1;
        e.w32(el + 0x50, (u32)idx);
        if (!e.r32(::game::exe::var::data::data_E18760) || (u32)idx >= ((e.r32(::game::exe::var::data::data_E18764) - e.r32(::game::exe::var::data::data_E18760)) >> 2)) invalid_param(e);
        e.w32(el + 4, e.r32(e.r32(::game::exe::var::data::data_E18760) + 4 * (u32)idx));
        e.w32(el, 0);
        e.w8(el + 0x4C, 1);
        const float spd = deb::rnd(e, 0.0f, e.rf(is_small ? ::game::exe::var::data::data_E18748 : ::game::exe::var::data::data_E18744));
        const u32 dp = call_i(e, ::game::exe::fn::planes::randomDirection, e.local(16), {});
        float x = e.rf(dp) * spd, y = spd * e.rf(dp + 4), z = spd * e.rf(dp + 8);
        y = (float)((double)y * (double)0.1f);
        e.wf(el + 0xC, y);
        {
            const float a0 = x * e.rf(m), a1 = x * e.rf(m + 4), a2 = x * e.rf(m + 8);
            const float b0 = y * e.rf(m + 0x10), b1 = y * e.rf(m + 0x14), b2 = y * e.rf(m + 0x18);
            const float c0 = z * e.rf(m + 0x20), c1 = z * e.rf(m + 0x24), c2 = z * e.rf(m + 0x28);
            e.wf(el + 8, (c0 + b0) + a0);
            e.wf(el + 0xC, (c1 + b1) + a1);
            e.wf(el + 0x10, (c2 + b2) + a2);
            e.wf(el + 8, e.rf(el + 8) + e.rf(m + 0x30));
            e.wf(el + 0xC, e.rf(m + 0x34) + e.rf(el + 0xC));
            e.wf(el + 0x10, e.rf(m + 0x38) + e.rf(el + 0x10));
        }
        const float r1 = deb::rnd(e, e.rf(::game::exe::var::rdata::rdata_CE684C), e.rf(::game::exe::var::rdata::rdata_D7A264));
        const float r2 = deb::rnd(e, e.rf(::game::exe::var::rdata::rdata_CE684C), e.rf(::game::exe::var::rdata::rdata_D7A264));
        const float r3 = deb::rnd(e, e.rf(::game::exe::var::rdata::rdata_CE684C), e.rf(::game::exe::var::rdata::rdata_D7A264));
        e.wf(el + 0x20, r3); e.wf(el + 0x24, r2); e.wf(el + 0x28, r1);
        u32 cls = e.r32(el + 4);
        e.wf(el + 0x44, deb::rnd(e, e.rf(cls + 0x28), e.rf(cls + 0x2C)));
        const float s1 = deb::rnd(e, e.rf(::game::exe::var::rdata::rdata_CE6848), e.rf(::game::exe::var::rdata::rdata_CE38B8));
        const float s2 = deb::rnd(e, e.rf(::game::exe::var::rdata::rdata_CE6848), e.rf(::game::exe::var::rdata::rdata_CE38B8));
        const float s3 = deb::rnd(e, e.rf(::game::exe::var::rdata::rdata_CE6848), e.rf(::game::exe::var::rdata::rdata_CE38B8));
        cls = e.r32(el + 4);
        const float w1 = (float)((double)deb::rnd(e, e.rf(cls + 0x48), e.rf(cls + 0x4C)) * deb::sgn(s1));
        cls = e.r32(el + 4);
        const float w2 = (float)((double)deb::rnd(e, e.rf(cls + 0x48), e.rf(cls + 0x4C)) * deb::sgn(s2));
        cls = e.r32(el + 4);
        const float w3 = (float)((double)deb::rnd(e, e.rf(cls + 0x48), e.rf(cls + 0x4C)) * deb::sgn(s3));
        e.wf(el + 0x34, w1); e.wf(el + 0x2C, w3); e.wf(el + 0x30, w2);
        cls = e.r32(el + 4);
        const float d1 = deb::rnd(e, e.rf(cls + 0x50), e.rf(cls + 0x54));
        cls = e.r32(el + 4);
        const float d2 = deb::rnd(e, e.rf(cls + 0x50), e.rf(cls + 0x54));
        cls = e.r32(el + 4);
        const float d3 = deb::rnd(e, e.rf(cls + 0x50), e.rf(cls + 0x54));
        e.wf(el + 0x38, d3); e.wf(el + 0x3C, d2); e.wf(el + 0x40, d1);
        cls = e.r32(el + 4);
        e.wf(el + 0x48, deb::rnd(e, e.rf(cls + 0x40), e.rf(cls + 0x44)));
        cls = e.r32(el + 4);
        const float q = deb::rnd(e, e.rf(cls + 0x30), e.rf(cls + 0x34));
        cls = e.r32(el + 4);
        const float g1 = deb::rnd(e, e.rf(cls + 0x38), e.rf(cls + 0x3C));
        const float g2 = deb::rnd(e, e.rf(::game::exe::var::rdata::rdata_CE684C), e.rf(::game::exe::var::rdata::rdata_D7A264));
        const float c2 = (float)std::cos((double)g2), s2v = (float)std::sin((double)g2);
        float Dx = e.rf(m) * s2v + e.rf(m + 0x10) * c2;
        float Dy = e.rf(m + 4) * s2v + e.rf(m + 0x14) * c2;
        float Dz = e.rf(m + 8) * s2v + e.rf(m + 0x18) * c2;
        const float c1 = (float)std::cos((double)g1), s1v = (float)std::sin((double)g1);
        Dx = s1v * Dx + c1 * e.rf(m + 0x20);
        Dy = s1v * Dy + e.rf(m + 0x24) * c1;
        Dz = s1v * Dz + e.rf(m + 0x28) * c1;
        e.wf(el + 0x14, e.rf(vel) + Dx * q);
        e.wf(el + 0x18, e.rf(vel + 4) + Dy * q);
        e.wf(el + 0x1C, e.rf(vel + 8) + q * Dz);
    }
    // cuc bo cho vong (cap 1 lan: Game32Env.buf 512 byte)
    const u32 gh = e.local(16), P = e.local(16), fxo = e.local(16), I = e.local(64);
    for (u32 i = 0;; ++i) {
        const u32 f = e.r32(s + 0x24);
        if (!f || i >= (u32)((i32)(e.r32(s + 0x28) - f) / 0x54)) break;
        const u32 el = e.r32(s + 0x24) + 0x54 * i;
        if (e.r8(el + 0x4C) == 0) continue;
        const float life = e.rf(el + 0x44) - dt;
        e.wf(el + 0x44, life);
        if (0.0f > life) {
            const u32 ob = e.r32(el);
            e.w8(el + 0x4C, 0);
            if (ob) {
                vc(e, ob, 0x114, {0});
                call_v(e, ::game::exe::fn::entity::remove, ob, {2});
            }
            e.w32(el, 0);
            continue;
        }
        keep = true;
        const u32 cls = e.r32(el + 4);
        const float gd = (float)((double)e.rf(cls + 0x58) * (double)-9.81f * (double)dt);
        const u32 v = el + 0x14, p = el + 8;
        e.wf(v, e.rf(v) + 0.0f);
        e.wf(v + 4, gd + e.rf(v + 4));
        e.wf(v + 8, 0.0f + e.rf(v + 8));
        const float drag = e.rf(el + 0x48);
        if (drag > 0.0f) {
            const float L = len_thr(len2(rv(e, v)));
            const float k = (float)(((double)L - (double)drag * (double)dt) / (double)L);
            e.wf(v, k * e.rf(v)); e.wf(v + 4, k * e.rf(v + 4)); e.wf(v + 8, k * e.rf(v + 8));
        }
        e.wf(p, e.rf(v) * dt + e.rf(p));
        e.wf(p + 4, e.rf(v + 4) * dt + e.rf(p + 4));
        e.wf(p + 8, e.rf(v + 8) * dt + e.rf(p + 8));
        const float water = (float)call_d(e, ::game::exe::fn::sea::waveHeight, e.r32(e.r32(gGame) + 0x19F0), {e.r32(p), e.r32(p + 8)});
        e.w32(gh, e.r32(::game::exe::var::rdata::rdata_CE65D8));
        call_v(e, ::game::exe::fn::planes::groundHeight, e.r32(e.r32(gGame) + 0x19CC), {p, gh});
        const float py = e.rf(p + 4), ground = e.rf(gh);
        if (water > py || ground > py) {
            const u32 fxc = e.r32(e.r32(el + 4) + 0x5C);
            if (fxc && !(water < ground) && !std::isnan(water) && !std::isnan(ground) && !(call_i(e, ::game::exe::fn::render::BSP_SurfaceProbe_Kind6AboveWater, p, {}) & 0xFF)) {
                const u32 out = fxo;
                e.w32(P, e.r32(p)); e.wf(P + 4, water); e.w32(P + 8, e.r32(p + 8));
                const u32 hp = deb::create_fx(e, out, fxc, P);
                const u32 fx = e.r32(hp);
                const u32 h = e.r32(out);
                if (h) { deb::ref_release(e, h); e.w32(out, 0); }
                if (fx) e.w8(fx + 9, 1);
            }
            e.wf(el + 0x44, 0.0f);
        }
        auto spin = [&](u32 wo, u32 dec) {
            const float a = e.rf(el + wo);
            const double d = (double)e.rf(el + dec) * (double)dt;   // x87: tich khong lam tron
            e.wf(el + wo, (float)(a > 0.0f ? (double)a - d : d + (double)a));
        };
        spin(0x2C, 0x38); spin(0x30, 0x3C); spin(0x34, 0x40);
        e.wf(el + 0x20, e.rf(el + 0x2C) * dt + e.rf(el + 0x20));
        e.wf(el + 0x24, e.rf(el + 0x30) * dt + e.rf(el + 0x24));
        e.wf(el + 0x28, e.rf(el + 0x34) * dt + e.rf(el + 0x28));
        u32 ob = e.r32(el);
        if (!ob) {
            const u32 c = e.r32(el + 4);
            ob = c ? vc(e, c, 8) : 0;
            e.w32(el, ob);
            wm(e, I, identity());
            vc(e, ob, 0x98, {0, e.r32(e.r32(gGame) + 0x19CC), I});
            vc(e, e.r32(el), 0x114, {s});
            vc(e, e.r32(el), 0xA0);
            const u32 trail = e.r32(e.r32(el + 4) + 0x60);
            if (trail) {
                const u32 out = fxo;
                const u32 r = deb::create_fx(e, out, trail, p);
                call_v(e, ::game::exe::fn::effect::keepEffect, e.r32(el) + 0x188, {r});
                const u32 h = e.r32(out);
                if (h) { deb::ref_release(e, h); e.w32(out, 0); }
            }
            ob = e.r32(el);
            if (!ob) continue;
        }
        if (e.r32(ob + 0x188) != 0) call_v(e, ::game::exe::fn::shot::touchWater, e.r32(ob + 0x188), {p});
        M4 T = identity();
        T.m[12] = e.rf(p); T.m[13] = e.rf(p + 4); T.m[14] = e.rf(p + 8);
        // 47C2A0 BuildFromEulerYXZ = RotZ(c) * RotX(b) * RotY(a) (inline), roi * T (413920)
        const M4 Re = mul(mul(rot_z(e.rf(el + 0x28)), rot_x(e.rf(el + 0x24))), rot_y(e.rf(el + 0x20)));
        wm(e, e.r32(el) + 0x74, mul(Re, T));
        e.wf(e.r32(el) + 0x18C, drv::interp419<double>(0.0f, 0.0f, e.rf(::game::exe::var::rdata::rdata_CE3958), 1.0f, e.rf(el + 0x44)));
        vc(e, e.r32(el), 0xD8);
    }
    e.local_release(mk);
    e.w8(s + 0x48, 0);
    if (!keep) vc(e, s, 0, {1});
}
}  // namespace phy
