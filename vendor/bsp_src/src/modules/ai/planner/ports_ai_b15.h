// port_ai_1211 lượt 5 (claude3, 11/12/2026): AI cluster ports, batch 15 (bot A: bot task / bot state ticks).
// Translated from bsp_vanilla.exe machine code (work/asm5/<VA>.asm, capstone). CHƯA THỬ trong game.
#pragma once
#include "ports_ai_b13.h"

namespace aip {

// ---------------------------------------------------------------- helpers (b15_ prefix: batches build independently)
static const uint32_t B15_SQRT = ::game::exe::fn::libcrt::sqrt, B15_ATAN2 = ::game::exe::fn::libcrt::atan2, B15_ACOS = ::game::exe::fn::other::LIBCRT_unmatched_00bf9940;

// CRT _CIatan2 00BF701A: st0 = atan2(st1, st0) of two stored floats; result stored as a float. The harness stub runs
// fpatan (Unicorn/QEMU 5: host atan2 in double). m.call(B15_ATAN2, 0) is an order marker: the hook drops it.
inline float b15_atan2f(float y, float x) { return (float)std::atan2((double)y, (double)x); }
// CRT unary 00BF9940 (acos): with the default MXCSR / x87 masks it takes the SSE2 path (C11410: double acos, not the
// thread precision). The harness stub computes atan2(sqrt(1 - x*x), x) at PC64. Marker call as for atan2.
inline float b15_acosf(float x) { return (float)std::acos((double)x); }

// SSE subss a - b (NaN: a when a is NaN, else b; quieted)
inline uint32_t b15_subss(uint32_t a, uint32_t b) {
    if (a3::x87_isnan(a)) return a | 0x400000u;
    if (a3::x87_isnan(b)) return b | 0x400000u;
    return a3::fbits(a3::bitsf(a) - a3::bitsf(b));
}
// fsubr / fdivr dword [mem]: st0 = mem op st0 (a = st0, b = memory float), x87 NaN-pair rule
template <class M> inline double b15_xm_subr(M& m, double a, float b) {
    float r; if (a3::x87_nan2((float)a, b, r, true)) return r; return x87_reg(m, (double)b - a);
}
template <class M> inline double b15_xm_divr(M& m, double a, float b) {
    float r; if (a3::x87_nan2((float)a, b, r, true)) return r; return x87_reg(m, (double)b / a);
}
// fsubr / fdivr qword [mem] (b = a double in memory: constant or a spilled register)
template <class M> inline double b15_xq_subr(M& m, double a, double b) {
    float r; if (a != a && b != b && a3::x87_nan2((float)a, (float)b, r, true)) return r; return x87_reg(m, b - a);
}
template <class M> inline double b15_xq_divr(M& m, double a, double b) {
    float r; if (a != a && b != b && a3::x87_nan2((float)a, (float)b, r, true)) return r; return x87_reg(m, b / a);
}
// x87 register value at the thread precision with the full extended exponent range (x87_reg only keeps the range below
// FLT_MIN): under PC24 a product of floats above FLT_MAX stays finite in the register (24-bit mantissa).
template <class M> inline double b15_xreg(M& m, double v) {
    bool pc24 = m.r(1.0 + 1e-10) == 1.0;
    if (!pc24 || v != v || v == 0.0 || std::isinf(v)) return m.r(v);
    int e;
    double f = std::frexp(v, &e);
    return std::ldexp((double)(float)f, e);
}
template <class M> inline double b15_xm_mul(M& m, double a, float b) {
    float r; if (a3::x87_nan2((float)a, b, r, true)) return r; return b15_xreg(m, a * (double)b);
}
// clamp to [K D7A260 (-1), K D7A24C (1)]: (-1 > v) -> -1, (v > 1) -> 1, else v (NaN stays)
template <class M> inline uint32_t b15_clamp1(M& m, uint32_t v) {
    float f = a3::bitsf(v);
    if (m.f32(::game::exe::var::rdata::rdata_D7A260) > f) return m.u32(::game::exe::var::rdata::rdata_D7A260);
    if (f > m.f32(::game::exe::var::rdata::rdata_D7A24C)) return m.u32(::game::exe::var::rdata::rdata_D7A24C);
    return v;
}
// |d| of a 3-vector of stored floats: d2 = (y*y + x*x) + z*z (fstp dword); > K CE3820 -> sqrt (_CIsqrt marker), else 0
template <class M> inline uint32_t b15_len3(M& m, uint32_t dx, uint32_t dy, uint32_t dz) {
    double x = dq(dx), y = dq(dy), z = dq(dz);
    uint32_t d2 = fst(xr_add(m, xr_add(m, xr_mul(m, y, y), xr_mul(m, x, x)), xr_mul(m, z, z)));
    if ((double)a3::bitsf(d2) > m.f64(::game::exe::var::rdata::rdata_CE3820)) {
        m.call(B15_SQRT, 0);
        return qb((float)std::sqrt((double)a3::bitsf(d2)));
    }
    return 0;
}

// 009BAFC0 BSP_BotTaskPullUp_Construct: thiscall(task, a0, target), RET 8 -> EAX = this (SEH frame only).
// Base ctor 99C6F0(a0, 0Fh); +3F8h = target; vtable D20568. Pull-up angle +400h: v = pilot y (+2F4h, +100h) - K CF8850;
// v > 0: ratio = (v / K CE3DC0) / pilot->vt+38h() (ST0); ratio > 1 -> 0, ratio < K D7A260 (-1) -> K D7A264 (pi), else
// acos(ratio) (CRT 00BF9940); +400h = K D7A208 (-0.0) - that (SSE). v <= 0: +400h = class (+2F8h) +1ECh.
// +3FCh = (pitch +C64h > +400h) ? pitch : +400h; byte +404h = pitch > +400h.
template <class M> uint32_t bot_pullup_ctor_9bafc0(M& m, uint32_t t, const uint32_t* a) {
    m.call(::game::exe::fn::ai::BSP_BotTask_ConstructBase, t, {a[0], 0xF});
    m.w32(t + 0x3F8, a[1]);
    uint32_t A = m.u32(t + 0x2F4);
    m.w32(t, ::game::exe::var::rdata::rdata_D20568);
    if (m.u8(A + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, A);
    float v = a3::bitsf(fst(x87_reg(m, dq(m.u32(A + 0x100)) - m.f64(::game::exe::var::rdata::rdata_CF8850))));
    if (v > 0.0f) {
        uint32_t w = fst(x87_reg(m, (double)v / m.f64(::game::exe::var::rdata::rdata_CE3DC0)));
        uint32_t A2 = m.u32(t + 0x2F4);
        float s = m.callf(m.u32(m.u32(A2) + 0x38), A2);
        float ratio = (float)b15_xm_divr(m, (double)s, a3::bitsf(w));
        uint32_t xm;
        if (ratio > 1.0f) {
            xm = 0;
        } else if (m.f32(::game::exe::var::rdata::rdata_D7A260) > ratio) {
            xm = m.u32(::game::exe::var::rdata::rdata_D7A264);
        } else {
            m.call(B15_ACOS, 0);
            xm = ratio != ratio ? (a3::fbits(ratio) | 0x400000u) : qb(b15_acosf(ratio));
        }
        m.w32(t + 0x400, b15_subss(m.u32(::game::exe::var::rdata::rdata_D7A208), xm));
    } else {
        uint32_t P = m.u32(t + 0x2F8);
        m.w32(t + 0x400, a3::x87_pass(m.u32(P + 0x1EC)));
    }
    uint32_t A3 = m.u32(t + 0x2F4);
    uint32_t c64 = a3::x87_pass(m.u32(A3 + 0xC64)), b400 = a3::x87_pass(m.u32(t + 0x400));
    m.w32(t + 0x3FC, a3::bitsf(c64) > a3::bitsf(b400) ? c64 : b400);
    m.w8(t + 0x404, m.f32(A3 + 0xC64) > m.f32(t + 0x400) ? 1 : 0);
    return t;
}

// 009B9CA0 BSP_BotTaskSplitS_Tick: thiscall(task, float dt unused), RET 4.
// Roll command +2B8h = +400h. State +3F8h: 0 = level: pitch +294h = +3FCh, roll rate 0; w = SubtractWrappedAngle
// 00438B10(K D7A264 (pi), heading rate +C68h); |w| (w > 0 ? w : -0.0 - w) < 2 * (class +1A8h / +1BCh) -> state 1.
// 1, 2: +2A0h = 1.0, RollStep 9B94E0(state == 1); state 1 and bank (+C64h) < K D20338 -> state 2 (return);
// state 2 and bank > K CECA08 -> Retire 99B690. Always clears bit 2 of +2E4h.
template <class M> uint32_t bot_splits_tick_9b9ca0(M& m, uint32_t t, const uint32_t*) {
    m.w32(t + 0x2B8, a3::x87_pass(m.u32(t + 0x400)));
    m.w8(t + 0x2B4, 0);
    m.w32(t + 0x2DC, 1);
    uint32_t st = m.u32(t + 0x3F8);
    if (st == 0) {
        m.w32(t + 0x294, a3::x87_pass(m.u32(t + 0x3FC)));
        m.w8(t + 0x298, 1);
        m.w32(t + 0x2D0, 0);
        m.w32(t + 0x2A0, 0);
        m.w8(t + 0x2A4, 1);
        m.w32(t + 0x2D4, 0);
        uint32_t A = m.u32(t + 0x2F4);
        uint32_t p = a3::x87_pass(m.u32(A + 0xC68));
        uint32_t y = qb(m.callf(::game::exe::fn::math::turnBetween, 0, {a3::x87_pass(m.u32(::game::exe::var::rdata::rdata_D7A264)), p}));
        uint32_t x = a3::bitsf(y) > 0.0f ? y : b15_subss(m.u32(::game::exe::var::rdata::rdata_D7A208), y);
        uint32_t P = m.u32(t + 0x2F8);
        double l = xm_div(m, dq(m.u32(P + 0x1A8)), m.f32(P + 0x1BC));
        uint32_t L = fst(xr_add(m, l, l));
        if (a3::bitsf(L) > a3::bitsf(x)) m.w32(t + 0x3F8, 1);
    } else if (st - 1 <= 1) {
        m.w32(t + 0x2A0, m.u32(::game::exe::var::rdata::rdata_D7A24C));
        m.w8(t + 0x2A4, 1);
        m.w32(t + 0x2D4, 0);
        m.call(::game::exe::fn::ai::BSP_BotTaskSplitS_RollStep, t, {st == 1 ? 1u : 0u});
        if (m.u32(t + 0x3F8) == 1) {
            uint32_t A = m.u32(t + 0x2F4);
            if (m.f32(::game::exe::var::rdata::rdata_D20338) > m.f32(A + 0xC64)) {
                m.w32(t + 0x2E4, m.u32(t + 0x2E4) & 0xFBu);
                m.w32(t + 0x3F8, 2);
                return 0;
            }
        } else {
            uint32_t A = m.u32(t + 0x2F4);
            if (m.f32(A + 0xC64) > m.f32(::game::exe::var::rdata::rdata_CECA08)) m.call(::game::exe::fn::ai::BSP_BotTask_Retire, t);
        }
    }
    m.w32(t + 0x2E4, m.u32(t + 0x2E4) & 0xFBu);
    return 0;
}

// 009BA2F0 BSP_BotTaskGainAltitude_Tick: thiscall(task, float dt unused), RET 4.
// Target +3F8h set: d = target - pilot (x, z); |d| > K CE47A0 -> heading +2C4h = atan2(dx, dz), +2D0h = 2; else
// +2C8h = 0, +2D0h = 1. No target: pitch +294h = (clamp1(+C68h / K D03DD0) + 0 + clamp1(rand(-0.1, 0.1)) +
// clamp1(+9ECh)) / (K D7A210 + 1 + 1) (0 when the divisor is 0), +2D0h = 0. Then throttle +2C0h = clamp(
// (speed vt+38h - MinControlSpeed) / (class +18Ch - MinControlSpeed), 0, 1) * K CEDCD0, +2D4h = 2, and the retire
// test: pilot y > target y + +3FCh (or > +3FCh without target) -> Retire 99B690.
template <class M> uint32_t bot_gainalt_tick_9ba2f0(M& m, uint32_t t, const uint32_t*) {
    m.w32(t + 0x2E4, m.u32(t + 0x2E4) & 0xFBu);
    if (m.u32(t + 0x3F8) != 0) {
        uint32_t A = m.u32(t + 0x2F4);
        if (m.u8(A + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, A);
        float sx = m.f32(A + 0xFC), sz = m.f32(A + 0x104);
        uint32_t G = m.u32(t + 0x3F8);
        if (m.u8(G + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, G);
        uint32_t gx = a3::x87_pass(m.u32(G + 0xFC)), gz = a3::x87_pass(m.u32(G + 0x104));
        uint32_t dx = fst(xm_sub(m, dq(gx), sx)), dz = fst(xm_sub(m, dq(gz), sz));
        double X = dq(dx), Z = dq(dz);
        uint32_t d2 = fst(xr_add(m, xr_mul(m, X, X), xr_mul(m, Z, Z)));
        uint32_t dist = 0;
        if ((double)a3::bitsf(d2) > m.f64(::game::exe::var::rdata::rdata_CE3820)) {
            m.call(B15_SQRT, 0);
            dist = qb((float)std::sqrt((double)a3::bitsf(d2)));
        }
        if ((double)a3::bitsf(dist) > m.f64(::game::exe::var::rdata::rdata_CE47A0)) {
            m.call(B15_ATAN2, 0);
            uint32_t h = a3::fbits(b15_atan2f(a3::bitsf(dx), a3::bitsf(dz)));
            m.w32(t + 0x2D0, 2);
            m.w32(t + 0x2C4, h);
        } else {
            m.w32(t + 0x2C8, 0);
            m.w32(t + 0x2D0, 1);
        }
    } else {
        uint32_t A = m.u32(t + 0x2F4);
        uint32_t v = b15_clamp1(m, fst(x87_reg(m, dq(m.u32(A + 0xC68)) / m.f64(::game::exe::var::rdata::rdata_D03DD0))));
        double vc = dq(v);
        uint32_t dxp = fst(xr_add(m, vc, 0.0));
        uint32_t dzp = fst(x87_reg(m, 0.0 + m.f64(::game::exe::var::rdata::rdata_D7A210)));
        float r = m.callf(::game::exe::fn::random::between, 1, {a3::x87_pass(m.u32(::game::exe::var::rdata::rdata_CE3CB4)), a3::x87_pass(m.u32(::game::exe::var::rdata::rdata_D7A2F0))});
        uint32_t rc = b15_clamp1(m, qb(r));
        uint32_t A2 = m.u32(t + 0x2F4);
        uint32_t dxpp = fst(xm_add(m, dq(rc), a3::bitsf(dxp)));
        uint32_t w = m.u32(A2 + 0x9EC);
        uint32_t dzpp = fst(xr_add(m, dq(dzp), 1.0));
        uint32_t wc = b15_clamp1(m, w);
        uint32_t dx3 = fst(xm_add(m, dq(wc), a3::bitsf(dxpp)));
        uint32_t dz3 = fst(xm_add(m, 1.0, a3::bitsf(dzpp)));
        uint32_t o = a3::bitsf(dz3) == 0.0f ? 0u : fst(b15_xm_divr(m, dq(dz3), a3::bitsf(dx3)));
        m.w32(t + 0x294, o);
        m.w8(t + 0x298, 1);
        m.w32(t + 0x2D0, 0);
    }
    uint32_t A = m.u32(t + 0x2F4);
    double D1 = dq(qb(m.callf(m.u32(m.u32(A) + 0x38), A)));
    uint32_t Pl = m.u32(t + 0x2F8);
    double num = b15_xq_subr(m, (double)m.callf(::game::exe::fn::planes::BSP_PlaneClass_MinControlSpeed, Pl), D1);
    uint32_t Pl2 = m.u32(t + 0x2F8);
    double D2 = dq(m.u32(Pl2 + 0x18C));
    double den = b15_xq_subr(m, (double)m.callf(::game::exe::fn::planes::BSP_PlaneClass_MinControlSpeed, Pl2), D2);
    uint32_t ratio = fst(b15_xq_divr(m, den, num));
    float rfv = a3::bitsf(ratio);
    uint32_t c = 0.0f > rfv ? 0u : (rfv > m.f32(::game::exe::var::rdata::rdata_D7A24C) ? m.u32(::game::exe::var::rdata::rdata_D7A24C) : ratio);
    m.w32(t + 0x2D4, 2);
    m.w32(t + 0x2C0, fst(x87_reg(m, dq(c) * m.f64(::game::exe::var::rdata::rdata_CEDCD0))));
    m.w32(t + 0x27C, m.u32(::game::exe::var::rdata::rdata_D7A24C));
    m.w8(t + 0x280, 1);
    m.w32(t + 0x2AC, 0);
    m.w8(t + 0x2B0, 1);
    m.w32(t + 0x2DC, 0);
    if (m.u32(t + 0x3F8) != 0) {
        uint32_t P = m.u32(t + 0x2F4);
        if (m.u8(P + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, P);
        uint32_t G = m.u32(t + 0x3F8);
        if (m.u8(G + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, G);
        double ay = dq(m.u32(P + 0x100));
        double gy = xm_add(m, dq(m.u32(G + 0x100)), m.f32(t + 0x3FC));
        if (ay > gy) m.call(::game::exe::fn::ai::BSP_BotTask_Retire, t);
    } else {
        uint32_t P = m.u32(t + 0x2F4);
        if (m.u8(P + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, P);
        if (dq(m.u32(P + 0x100)) > dq(m.u32(t + 0x3FC))) m.call(::game::exe::fn::ai::BSP_BotTask_Retire, t);
    }
    return 0;
}

// Shared head of 9A71E0 / 9CADB0 (attack-run state ticks, this = state, +4 = pilot bot P).
// Heading to the aim point (P->vt+0 (out buffer) -> float3*): h = K CE3830 - atan2(dz, dx) (+ K CE3828 when < 0).
// Timer +1Ch: dt < +1Ch (or NaN) -> +1Ch -= dt; else +1Ch += +18h - dt and the near-field probe 7F0280 (ecx = P+0Ch;
// P+4, in {K CE3D08, K CEB4B0, K D05804}, out a, out b, {0,0,0}, 0) sets +20h = -a.x * b.y * b.z * K CEC730.
// Command heading (P+18h)+2C0h = AddWrappedAngle 00438AA0(h, +20h), +2CCh = 2.
template <class M> inline void b15_runhead(M& m, uint32_t t, uint32_t dtb) {
    uint32_t P = m.u32(t + 4);
    uint32_t E = m.u32(P + 4);
    if (m.u8(E + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, E);
    uint32_t buf = m.local(12);
    uint32_t pos = m.call(m.u32(m.u32(P)), P, {buf});
    uint32_t dz = fst(xm_sub(m, dq(m.u32(pos + 8)), m.f32(E + 0x104)));
    uint32_t dx = fst(xm_sub(m, dq(m.u32(pos)), m.f32(E + 0xFC)));
    m.call(B15_ATAN2, 0);
    uint32_t h = a3::fbits(b15_atan2f(a3::bitsf(dz), a3::bitsf(dx)));
    uint32_t hd = fst(b15_xq_subr(m, dq(h), m.f64(::game::exe::var::rdata::rdata_CE3830)));
    if (0.0f > a3::bitsf(hd)) hd = fst(x87_reg(m, dq(hd) + m.f64(::game::exe::var::rdata::rdata_CE3828)));
    double T = dq(m.u32(t + 0x1C));
    double dt = dq(dtb);
    if (dt < T || dt != dt || T != T) {
        m.w32(t + 0x1C, fst(xr_sub(m, T, dt)));
    } else {
        m.w32(t + 0x1C, fst(xr_add(m, T, b15_xm_subr(m, dt, m.f32(t + 0x18)))));
        uint32_t in = m.local(12), ob = m.local(12), zb = m.local(12);
        m.w32(in, m.u32(::game::exe::var::rdata::rdata_CE3D08));
        m.w32(in + 4, m.u32(::game::exe::var::rdata::rdata_CEB4B0));
        m.w32(in + 8, m.u32(::game::exe::var::rdata::rdata_D05804));
        m.w32(zb, 0);
        m.w32(zb + 4, 0);
        m.w32(zb + 8, 0);
        uint32_t P2 = m.u32(t + 4);
        m.call(::game::exe::fn::ai::BSP_Bot_NearFieldUnitAvoidanceProbe, m.u32(P2 + 0xC), {m.u32(P2 + 4), in, buf, ob, zb, 0});
        double v = b15_xm_mul(m, b15_xm_mul(m, -dq(m.u32(buf)), m.f32(ob + 4)), m.f32(ob + 8));
        m.w32(t + 0x20, fst(x87_reg(m, dq(fst(v)) * m.f64(::game::exe::var::rdata::rdata_CEC730))));
    }
    float r = m.callf(::game::exe::fn::math::addWrappedAngle, 0, {hd, a3::x87_pass(m.u32(t + 0x20))});
    uint32_t C = m.u32(m.u32(t + 4) + 0x18);
    m.w32(C + 0x2C0, qb(r));
    m.w32(C + 0x2CC, 2);
}
// Shared tail: command (P+18h) roll {+278h = K CE6650, +27Ch = 1, +2A8h = 0, +2ACh = 1, +2D8h = 0}; (P+1Ch)+40h =
// GameTuning +670h; SetDirectionFromHeadingPitch 9FABE0(ecx = P+1Ch; CommandedHeading 9A1A20(C), pitch 99B630(C)).
template <class M> inline void b15_runtail(M& m, uint32_t t) {
    uint32_t C = m.u32(m.u32(t + 4) + 0x18);
    m.w32(C + 0x278, m.u32(::game::exe::var::rdata::rdata_CE6650));
    m.w8(C + 0x27C, 1);
    m.w32(C + 0x2A8, 0);
    m.w8(C + 0x2AC, 1);
    m.w32(C + 0x2D8, 0);
    uint32_t TU = m.call(::game::exe::fn::settings::tuning, 0);
    m.w32(m.u32(m.u32(t + 4) + 0x1C) + 0x40, a3::x87_pass(m.u32(TU + 0x670)));
    uint32_t P = m.u32(t + 4);
    uint32_t C2 = m.u32(P + 0x18), B = m.u32(P + 0x1C);
    float pitch = m.callf(::game::exe::fn::planes::BSP_PilotCommand_GetPitchTargetOrLive, C2);
    float hdg = m.callf(::game::exe::fn::ai::BSP_BotTask_CommandedHeading, C2);
    m.call(::game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, B, {qb(hdg), qb(pitch)});
}

// 009A71E0 BSP_BotStateDogfightAttackRun_Tick: thiscall(state, float dt), RET 4. Head (b15_runhead); then
// speed s = P+D8h (> K CF0DD8 -> K CFFD60), altitude gap u = K D1F8D0 - pilot y (< K CE3938 -> K CEB4D4);
// CommandPitchFromAltitude 9FB800(ecx = this+4; (P+0Ch)+394h, InterpolateClamped 419010(K D7A2F0, K CF6560,
// K CE7804, 1, u / s)); tail; P+DCh = 1.0, P+E0h = K D7A2F0.
template <class M> uint32_t bot_dogfightrun_9a71e0(M& m, uint32_t t, const uint32_t* a) {
    b15_runhead(m, t, a[0]);
    uint32_t P = m.u32(t + 4);
    uint32_t s = a3::x87_pass(m.u32(P + 0xD8));
    uint32_t spd = (double)a3::bitsf(s) > m.f64(::game::exe::var::rdata::rdata_CF0DD8) ? m.u32(::game::exe::var::rdata::rdata_CFFD60) : s;
    uint32_t E = m.u32(P + 4);
    if (m.u8(E + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, E);
    uint32_t w = fst(b15_xq_subr(m, dq(m.u32(E + 0x100)), m.f64(::game::exe::var::rdata::rdata_D1F8D0)));
    uint32_t u = m.f64(::game::exe::var::rdata::rdata_CE3938) > (double)a3::bitsf(w) ? m.u32(::game::exe::var::rdata::rdata_CEB4D4) : w;
    uint32_t qv = a3::x87_pass(fst(xm_div(m, dq(u), a3::bitsf(spd))));
    float r = m.callf(::game::exe::fn::math::rampThroughTwo, 0, {a3::x87_pass(m.u32(::game::exe::var::rdata::rdata_D7A2F0)), a3::x87_pass(m.u32(::game::exe::var::rdata::rdata_CF6560)),
                                    a3::x87_pass(m.u32(::game::exe::var::rdata::rdata_CE7804)), 0x3F800000u, qv});
    uint32_t Q = m.u32(m.u32(t + 4) + 0xC);
    m.call(::game::exe::fn::planes::BSP_PilotBot_CommandPitchFromAltitude, t + 4, {a3::x87_pass(m.u32(Q + 0x394)), qb(r)});
    b15_runtail(m, t);
    m.w32(m.u32(t + 4) + 0xDC, m.u32(::game::exe::var::rdata::rdata_D7A24C));
    m.w32(m.u32(t + 4) + 0xE0, m.u32(::game::exe::var::rdata::rdata_D7A2F0));
    return 0;
}

// 009CADB0 BSP_BotStateStrafeAttackRun_Tick: thiscall(state, float dt), RET 4. Head (b15_runhead); then
// d = HorizontalDistanceToAim 9CAD00(P); u = clamp(GameTuning +210h * K D7A390 - pilot y, 0, K CE3D90 -> K CFD710);
// m = (tuning +658h > d) ? d : +658h; CommandCruiseAltitude 9FBA50(ecx = this+4; P+40h, P+38h, d,
// InterpolateClamped 419010(K D7A2F0, K CE69C8, K CE3800, 1, u / m)); tail.
template <class M> uint32_t bot_strafeerun_9cadb0(M& m, uint32_t t, const uint32_t* a) {
    b15_runhead(m, t, a[0]);
    uint32_t hb = qb(m.callf(::game::exe::fn::other::BSP_BotApproachStrafe_HorizontalDistanceToAim, m.u32(t + 4)));
    uint32_t TU = m.call(::game::exe::fn::settings::tuning, 0);
    uint32_t E = m.u32(m.u32(t + 4) + 4);
    if (m.u8(E + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, E);
    uint32_t alt = fst(xm_sub(m, x87_reg(m, dq(m.u32(TU + 0x210)) * m.f64(::game::exe::var::rdata::rdata_D7A390)), m.f32(E + 0x100)));
    double al = (double)a3::bitsf(alt);
    uint32_t u = 0.0 > al ? 0u : (al > m.f64(::game::exe::var::rdata::rdata_CE3D90) ? m.u32(::game::exe::var::rdata::rdata_CFD710) : alt);
    uint32_t TU2 = m.call(::game::exe::fn::settings::tuning, 0);
    uint32_t T6 = a3::x87_pass(m.u32(TU2 + 0x658));
    uint32_t mn = a3::bitsf(T6) > a3::bitsf(hb) ? hb : T6;
    uint32_t qv = a3::x87_pass(fst(xm_div(m, dq(u), a3::bitsf(mn))));
    uint32_t P = m.u32(t + 4);
    float r = m.callf(::game::exe::fn::math::rampThroughTwo, 0, {a3::x87_pass(m.u32(::game::exe::var::rdata::rdata_D7A2F0)), a3::x87_pass(m.u32(::game::exe::var::rdata::rdata_CE69C8)),
                                    a3::x87_pass(m.u32(::game::exe::var::rdata::rdata_CE3800)), 0x3F800000u, qv});
    m.call(::game::exe::fn::planes::BSP_PilotBot_CommandCruiseAltitude, t + 4, {a3::x87_pass(m.u32(P + 0x40)), a3::x87_pass(m.u32(P + 0x38)), hb, qb(r)});
    b15_runtail(m, t);
    return 0;
}

// 009C8F40 BSP_BotApproachZone_RefreshTarget: thiscall(zone), RET 0, void. Box x [+40h, +48h], z [+44h, +4Ch],
// margin R = +30h; pilot entity +4. x0 != x1 (x slab): +64h = clamp(px, lo + 2R, hi - 2R), +68h = +44h, inside =
// lo + 2R - R < px < hi - 2R + R. Else (z slab): +64h = x0, +68h = clamp(pz, lo, hi), inside = lo - R < pz < hi + R
// (lo/hi = min/max of the pair as the exe picks them). +61h = inside, +60h = 0; when PointOutsideMapBounds
// 71C4F0(session, {px, 0, pz}) and 489C40(session, {px, 0, pz}) == +3Ch: +60h = 1.
template <class M> uint32_t bot_approach_refresh_9c8f40(M& m, uint32_t z, const uint32_t*) {
    uint32_t R = m.u32(z + 0x30);
    uint32_t E = m.u32(z + 4);
    if (m.u8(E + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, E);
    uint32_t a40 = a3::x87_pass(m.u32(z + 0x40));
    uint32_t X = m.u32(E + 0xFC), Z = m.u32(E + 0x104);
    double r = dq(R);
    bool flag;
    if (!(a3::bitsf(a40) == q(m.u32(z + 0x48)))) {
        uint32_t x0 = a3::x87_pass(m.u32(z + 0x40)), x1 = a3::x87_pass(m.u32(z + 0x48));
        uint32_t lo = a3::bitsf(x1) > a3::bitsf(x0) ? x0 : x1;
        double r2 = xr_add(m, r, r);
        uint32_t lo2 = fst(xr_add(m, dq(lo), r2));
        uint32_t hi = a3::bitsf(x0) > a3::bitsf(x1) ? x0 : x1;
        uint32_t hi2 = fst(b15_xm_subr(m, r2, a3::bitsf(hi)));
        m.w32(z + 0x68, m.u32(z + 0x44));
        double xv = dq(X);
        uint32_t o = (double)a3::bitsf(lo2) > xv ? lo2 : (xv > (double)a3::bitsf(hi2) ? hi2 : X);
        m.w32(z + 0x64, o);
        flag = xv > xr_sub(m, dq(lo2), r) && xr_add(m, dq(hi2), r) > xv;
    } else {
        uint32_t z0 = a3::x87_pass(m.u32(z + 0x44)), z1 = a3::x87_pass(m.u32(z + 0x4C));
        uint32_t lo = a3::bitsf(z1) > a3::bitsf(z0) ? z0 : z1;
        uint32_t hi = a3::bitsf(z0) > a3::bitsf(z1) ? z0 : z1;
        m.w32(z + 0x64, a40);
        double zv = dq(Z);
        uint32_t o = (double)a3::bitsf(lo) > zv ? lo : (zv > (double)a3::bitsf(hi) ? hi : Z);
        m.w32(z + 0x68, o);
        flag = zv > xr_sub(m, dq(lo), r) && xr_add(m, dq(hi), r) > zv;
    }
    m.w8(z + 0x61, flag ? 1 : 0);
    m.w8(z + 0x60, 0);
    uint32_t G = m.u32(::game::exe::var::theGame);
    uint32_t v = m.local(12);
    m.w32(v, X);
    m.w32(v + 4, 0);
    m.w32(v + 8, Z);
    if ((uint8_t)m.call(::game::exe::fn::planes::isOutsideMap, G, {v})) {
        m.w32(v, X);
        m.w32(v + 4, 0);
        m.w32(v + 8, Z);
        if (m.call(::game::exe::fn::border::exitAt, G, {v}) == m.u32(z + 0x3C)) m.w8(z + 0x60, 1);
    }
    return 0;
}

// 0099C3C0 BSP_Bot_LeadPointOnTarget: thiscall(lead {shooter +0, speed +4, byte lead +8, dist +0Ch, out +10h..+18h},
// target), RET 4, void. t = |target - shooter| / speed; P = target + vel * t, with vel = target->vt+34h(out buffer)
// (when !+8 the exe first calls target->vt+38h() and drops ST0); then t2 = |P - shooter| / speed (+0Ch = |P - shooter|),
// out = target + vel * t2 (vt+34h again). _CIsqrt (> K CE3820, else 0) is a harness marker.
template <class M> uint32_t bot_leadpoint_99c3c0(M& m, uint32_t L, const uint32_t* a) {
    uint32_t S = m.u32(L);
    if (m.u8(S + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, S);
    uint32_t sx = m.u32(S + 0xFC), sy = m.u32(S + 0x100), sz = m.u32(S + 0x104);
    uint32_t Tg = a[0];
    if (m.u8(Tg + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, Tg);
    uint32_t tx = a3::x87_pass(m.u32(Tg + 0xFC)), ty = a3::x87_pass(m.u32(Tg + 0x100));
    uint32_t tz = a3::x87_pass(m.u32(Tg + 0x104));
    uint32_t dx = fst(xm_sub(m, dq(tx), a3::bitsf(sx)));
    uint32_t dy = fst(xm_sub(m, dq(ty), a3::bitsf(sy)));
    uint32_t dz = fst(xm_sub(m, dq(tz), a3::bitsf(sz)));
    uint32_t dist = b15_len3(m, dx, dy, dz);
    double T = dq(fst(xm_div(m, dq(dist), m.f32(L + 4))));
    uint32_t buf = m.local(12);
    uint32_t ox, oy, oz;
    if (m.u8(L + 8)) {
        uint32_t vel = m.call(m.u32(m.u32(Tg) + 0x34), Tg, {buf});
        ox = fst(xr_mul(m, dq(m.u32(vel)), T));
        oy = fst(xr_mul(m, dq(m.u32(vel + 4)), T));
        oz = fst(xm_mul(m, T, m.f32(vel + 8)));
    } else {
        m.callf(m.u32(m.u32(Tg) + 0x38), Tg);
        uint32_t vel = m.call(m.u32(m.u32(Tg) + 0x34), Tg, {buf});
        ox = fst(xm_mul(m, T, m.f32(vel)));
        oy = fst(xr_mul(m, dq(m.u32(vel + 4)), T));
        oz = fst(xm_mul(m, T, m.f32(vel + 8)));
    }
    uint32_t px = fst(xm_add(m, dq(ox), a3::bitsf(tx)));
    uint32_t py = fst(xm_add(m, dq(oy), a3::bitsf(ty)));
    uint32_t pz = fst(xm_add(m, dq(oz), a3::bitsf(tz)));
    uint32_t ex = fst(xm_sub(m, dq(px), a3::bitsf(sx)));
    uint32_t ey = fst(xm_sub(m, dq(py), a3::bitsf(sy)));
    uint32_t ez = fst(xm_sub(m, dq(pz), a3::bitsf(sz)));
    uint32_t d2 = b15_len3(m, ex, ey, ez);
    m.w32(L + 0xC, d2);
    double T2 = dq(fst(xm_div(m, dq(d2), m.f32(L + 4))));
    uint32_t buf2 = m.local(12);
    uint32_t vel = m.call(m.u32(m.u32(Tg) + 0x34), Tg, {buf2});
    uint32_t qx = fst(xr_mul(m, dq(m.u32(vel)), T2));
    uint32_t qy = fst(xr_mul(m, dq(m.u32(vel + 4)), T2));
    uint32_t qz = fst(xm_mul(m, T2, m.f32(vel + 8)));
    m.w32(L + 0x10, fst(xm_add(m, dq(qx), a3::bitsf(tx))));
    m.w32(L + 0x14, fst(xm_add(m, dq(qy), a3::bitsf(ty))));
    m.w32(L + 0x18, fst(xm_add(m, dq(qz), a3::bitsf(tz))));
    return 0;
}

}  // namespace aip
