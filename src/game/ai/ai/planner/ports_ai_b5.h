// port_ai_1211 (claude3, 11/12/2026): AI cluster ports, batch 5 (target choice of the planner).
// Translated from bsp_vanilla.exe machine code (work\asm\<VA>.asm). CHƯA THỬ trong game.
#pragma once
#include "ports_ai_b4.h"
#include <cmath>

namespace aip {

// product of two x87 registers at the current precision, with the x87 rule for two NaNs
template <class M> inline double rr_mul(M& m, double a, double b) {
    if (a != a && b != b) { float r; a3::x87_nan2((float)a, (float)b, r, false); return r; }
    return m.r(a * b);
}
template <class M> inline double rr_add(M& m, double a, double b) {
    if (a != a && b != b) { float r; a3::x87_nan2((float)a, (float)b, r, false); return r; }
    return m.r(a + b);
}

// position of the first member of a group (+5640h list, +5644h count) or the static origin F87574;
// mirrors the inlined block of the planner functions (pose refresh when +C8h is clear). c = ECX tracker.
template <class M> inline uint32_t group_lead_pos(M& m, uint32_t g, uint32_t& c, bool setc) {
    if (m.u32(g + 0x5644) == 0) return ::game::exe::var::nowhere;
    uint32_t mh = m.u32(g + 0x5640);
    if (setc) c = mh;
    uint32_t mn = m.u32(mh);
    if (mn == mh) { m.call(CRT_INVPARAM, c); c = 0; }
    uint32_t le = m.u32(mn + 8);
    if (m.u8(le + 0xC8) == 0) { m.call(::game::exe::fn::entity::refreshWorld, le); c = 0; }
    return le + 0xFC;
}

// 00A1CB80 BSP_AiPlanner_ChooseAttackTarget: thiscall(planner, group, float weight, bool record), RET 0Ch.
// For every enemy group of side +34h (list F8AA48[side*3]): value = TargetValueAgainstGroup(group, enemy, 0, K, 0, 0, 1)
// * InterpolateClamped(tuning+1D0h, 1, tuning+1D4h, D7A2F0, XZ distance between leaders) * w18 (tuning+1CCh when the
// enemy is in the planner's world set, else D7A24C) * w1C (tuning+1D8h for the group's current target). record:
// resets the group's score list and inserts the terms (ScoreList_InsertSorted). Attack the best (A2CBD0).
template <class M> uint32_t aip_chooseatk_a1cb80(M& m, uint32_t t, const uint32_t* a) {
    uint32_t g = a[0];
    uint32_t wArg = a[1];
    uint8_t mark = 0;
    if ((uint8_t)a[2]) {
        m.w32(g + 0x5624, 0);
        m.w32(g + 0x5628, 0xFFFFFFFFu);
        uint32_t gen = m.u32(::game::exe::var::data::data_F8A9E4);
        mark = (m.u32(g + 0x5658) == gen || (int32_t)gen <= 0) ? 1 : 0;
    }
    uint32_t o = m.u32(g + 0x564C);
    uint32_t cur = 0;
    if ((uint8_t)m.call(m.u32(m.u32(o) + 8), o, {6})) cur = m.u32(m.u32(g + 0x564C) + 0x1C);
    uint32_t side = m.u32(t + 0x34);
    uint32_t lst = ::game::exe::var::ai::groupsOfSideValue + side * 12;
    if (m.u32(::game::exe::var::data::data_F8AA50 + side * 12) == 0) return 0;
    uint32_t bestv = m.u32(::game::exe::var::rdata::rdata_D22CC4);
    uint32_t bestg = 0;
    for (uint32_t it = m.u32(m.u32(lst + 4)); it != m.u32(lst + 4); ) {
        uint32_t e = m.u32(it + 8);
        if (m.u32(e + 0x5644) != 0) {
            float v = m.callrf(::game::exe::fn::ai::BSP_AiGroup_TargetValueAgainstGroup, g, e, {0, x87_pass(m.u32(::game::exe::var::rdata::rdata_D7A260)), 0, 0, 0x3F800000u});
            float vf = q(qb(v));
            uint32_t w18 = m.u32(::game::exe::var::rdata::rdata_D7A24C), w1c = w18;
            uint32_t c = 0;
            uint32_t pa = group_lead_pos(m, e, c, false);
            uint32_t pb = group_lead_pos(m, g, c, true);
            float dx = q(qb(x_sub(q(m.u32(pb)), m.f32(pa), true)));
            float dz = q(qb(x_sub(q(m.u32(pb + 8)), m.f32(pa + 8), true)));
            float d2 = q(qb((float)rr_add(m, rr_mul(m, dz, dz), rr_mul(m, dx, dx))));
            uint32_t dist = 0;
            if (d2 > m.f64(::game::exe::var::rdata::rdata_CE3820)) {
                m.call(::game::exe::fn::libcrt::sqrt, 0);                               // _CIsqrt (ECX not compared)
                dist = qb((float)std::sqrt((double)d2));
            }
            uint32_t lo = x87_pass(m.u32(m.call(::game::exe::fn::ai::activeModeTuning, 0) + 0x1D0));
            uint32_t hi = x87_pass(m.u32(m.call(::game::exe::fn::ai::activeModeTuning, 0) + 0x1D4));
            float s = m.callf(::game::exe::fn::math::rampThroughTwo, 0, {lo, 0x3F800000u, hi, x87_pass(m.u32(::game::exe::var::rdata::rdata_D7A2F0)), x87_pass(dist)});
            double sd = q(qb(s));
            if ((uint8_t)m.call(::game::exe::fn::other::BSP_AiGroup_HasMemberInWorldSet, e, {m.u32(m.u32(t + 0x1C) + 0x24)})) w18 = m.u32(m.call(::game::exe::fn::ai::activeModeTuning, 0) + 0x1CC);
            if (e == cur) w1c = m.u32(m.call(::game::exe::fn::ai::activeModeTuning, 0) + 0x1D8);
            double sv = rr_mul(m, sd, (double)vf);
            double svw = rr_mul(m, sv, (double)q(w18));
            double sc = rr_mul(m, svw, (double)q(w1c));         // ((s*v)*w18)*w1c, all in registers
            uint32_t score = qb((float)sc);
            if (mark) {
                std::initializer_list<uint32_t> args = {
                    e, 5, x87_pass(score), ::game::exe::var::rdata::rdata_D08B78, qb(vf), ::game::exe::var::rdata::rdata_CEB488, qb((float)sd), ::game::exe::var::rdata::rdata_CEB488, x87_pass(w18), ::game::exe::var::rdata::rdata_CEB488,
                    x87_pass(w1c), ::game::exe::var::rdata::rdata_CE584C, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
                m.call(::game::exe::fn::other::BSP_AiGroup_ScoreList_InsertSorted, g + 0x24, args);
            }
            if (q(score) > q(bestv)) { bestv = score; bestg = e; }
        }
        it = m.u32(it);
    }
    if (bestg) {
        m.call(::game::exe::fn::aiGroup::orderAttackOnGroup, g, {bestg, x87_pass(wArg)});
        if (mark) m.call(::game::exe::fn::other::BSP_AiGroup_ScoreList_MarkChosen, g + 0x24, {bestg});
    }
    return 0;
}
}  // namespace aip
