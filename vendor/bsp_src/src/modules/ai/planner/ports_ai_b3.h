// port_ai_1211 (claude3, 11/12/2026): AI cluster ports, batch 3 (DuelThink, command availability).
// Translated from bsp_vanilla.exe machine code (work\asm\<VA>.asm). CHƯA THỬ trong game.
#pragma once
#include "ports_ai_b2.h"

namespace aip {

// x87 float ops with the exe's NaN-pair rule. rr: both operands in registers; rm: st0 op dword [mem].
inline float x_mul(float a, float b, bool mem) { float r; return a3::x87_nan2(a, b, r, mem) ? r : (float)((double)a * b); }
inline float x_add(float a, float b, bool mem) { float r; return a3::x87_nan2(a, b, r, mem) ? r : (float)((double)a + b); }
inline float x_sub(float a, float b, bool mem) { float r; return a3::x87_nan2(a, b, r, mem) ? r : (float)((double)a - b); }
inline float q(uint32_t bits) { return a3::bitsf(a3::x87_pass(bits)); }   // fld dword (quiets an sNaN on the CPU)
inline uint32_t qb(float f) { return a3::x87_pass(a3::fbits(f)); }

// 00A25F70 BSP_AiPlanner_DuelThink: thiscall(planner), RET 0.
// No group yet: QuickSpawn("…" D23000, 1, 0, session+2030h) and reschedule. Else: nearest enemy group of team +34h
// from the first member's position; attack it (A2CBD0) when closer than K D22FF8 or the side has <= 1 group
// (F8AA50[side*3]); otherwise move cautiously to lerp(enemy centroid, own centroid, t) where
// t = InterpolateClamped(CE397C, 0, CFFD60, 1, horizontal distance leader - own centroid). No enemy: move to own centroid.
template <class M> uint32_t aip_duel_a25f70(M& m, uint32_t t, const uint32_t*) {
    if (m.u32(t + 0x28) == 0) {
        uint32_t str = m.local(8);
        m.call(::game::exe::fn::other::BSP_NativeString_Assign, str, {::game::exe::var::text::duel});
        m.call(::game::exe::fn::ai::BSP_AiPlanner_QuickSpawn, t, {str, 1, 0, m.u32(m.u32(::game::exe::var::theGame) + 0x2030)});
        uint32_t buf = m.u32(str + 4);
        if (buf) {
            uint32_t len1 = m.u32(str) + 1;
            uint32_t pool = m.call(::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, buf);
            m.call(::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {buf, len1, 1});
        }
        m.call(::game::exe::fn::other::BSP_AiParty_ScheduleThinkWithin, m.u32(::game::exe::var::ai::whoseValue), {x87_pass(m.u32(::game::exe::var::rdata::rdata_CE3800))});
        return 0;
    }
    uint32_t head = m.u32(t + 0x24);
    uint32_t side = m.u32(t + 0x30);
    uint32_t first = m.u32(head);
    int32_t ngroups = (int32_t)m.u32(::game::exe::var::data::data_F8AA50 + side * 12);
    uint32_t c = head;
    if (first == head) { m.call(CRT_INVPARAM, head); c = 0; }
    uint32_t g = m.u32(first + 8);
    uint32_t pos;
    if (m.u32(g + 0x5644) == 0) {
        pos = ::game::exe::var::nowhere;
    } else {
        uint32_t mh = m.u32(g + 0x5640);
        uint32_t mn = m.u32(mh);
        if (mn == mh) m.call(CRT_INVPARAM, c);
        uint32_t e = m.u32(mn + 8);
        if (m.u8(e + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, e);
        pos = e + 0xFC;
    }
    uint32_t dist = m.local(4);
    uint32_t enemy = m.callr(::game::exe::fn::ai::BSP_AiPlanner_NearestGroupOfTeam, pos, m.u32(t + 0x34), {dist});
    if (enemy == 0) {
        uint32_t c3 = m.local(12);
        m.callr(::game::exe::fn::ai::BSP_AiPlanner_TeamWeightedCentroid, c3, m.u32(t + 0x30), {0});
        m.call(::game::exe::fn::other::BSP_AiGroup_OrderCautiousMove, g, {c3, 0x3F800000u});
        return 0;
    }
    double d = q(m.u32(dist));
    if (m.f64(::game::exe::var::rdata::rdata_D22FF8) > d || ngroups <= 1) {
        m.call(::game::exe::fn::aiGroup::orderAttackOnGroup, g, {enemy, 0x3F800000u});
        return 0;
    }
    uint32_t lp = m.call(::game::exe::fn::other::BSP_AiGroup_LeaderPoint, g);
    float L[3] = {q(m.u32(lp)), q(m.u32(lp + 4)), q(m.u32(lp + 8))};
    uint32_t c1 = m.local(12), c2 = m.local(12), dv = m.local(12), p = m.local(12);
    m.callr(::game::exe::fn::ai::BSP_AiPlanner_TeamWeightedCentroid, c1, m.u32(t + 0x30), {0});
    m.callr(::game::exe::fn::ai::BSP_AiPlanner_TeamWeightedCentroid, c2, m.u32(t + 0x34), {0});
    float C1[3], C2[3];
    for (int i = 0; i < 3; ++i) { C1[i] = m.f32(c1 + 4 * i); C2[i] = m.f32(c2 + 4 * i); }
    for (int i = 0; i < 3; ++i) m.w32(dv + 4 * i, qb(x_sub(L[i], C1[i], true)));
    float hl = m.callf(::game::exe::fn::other::BSP_Math_HorizontalLength, dv);
    float tt = m.callf(::game::exe::fn::math::rampThroughTwo, 0, {x87_pass(m.u32(::game::exe::var::rdata::rdata_CE397C)), 0, x87_pass(m.u32(::game::exe::var::rdata::rdata_CFFD60)), 0x3F800000u, qb(hl)});
    tt = q(qb(tt));                                        // fstp / fld dword
    float u = q(qb(x_sub(1.0f, tt, false)));               // fld1; fsubrp (registers), stored
    float a[3], b[3];
    a[0] = q(qb(x_mul(q(a3::fbits(C2[0])), u, false)));
    a[1] = q(qb(x_mul(q(a3::fbits(C2[1])), u, false)));
    a[2] = q(qb(x_mul(u, C2[2], true)));
    b[0] = q(qb(x_mul(q(a3::fbits(C1[0])), tt, false)));
    b[1] = q(qb(x_mul(q(a3::fbits(C1[1])), tt, false)));
    b[2] = q(qb(x_mul(tt, C1[2], true)));
    for (int i = 0; i < 3; ++i) m.w32(p + 4 * i, qb(x_add(b[i], a[i], true)));
    m.call(::game::exe::fn::other::BSP_AiGroup_OrderCautiousMove, g, {p, 0x3F800000u});
    return 0;
}

// 008162B0 BSP_Entity_CommandAvailableAgainstTarget: thiscall(entity, name, target), RET 8 -> AL.
template <class M> uint32_t ent_cmdavail_8162b0(M& m, uint32_t t, const uint32_t* a) {
    uint32_t name = a[0], g = a[1];
    if ((uint8_t)m.call(::game::exe::fn::planes::mayFollow, t, {name, g})) return 1;
    if (!(uint8_t)m.call(m.u32(m.u32(t) + 0x168), t, {name})) return 0;
    auto vq = [&](uint32_t o, uint32_t k) { return (uint8_t)m.call(m.u32(m.u32(o) + 0x5C), o, {k}) != 0; };
    if (!g) {
        uint32_t c = m.call(::game::exe::fn::commandRegistry::findByName, name);
        return (uint8_t)m.call(m.u32(m.u32(c) + 8), c) == 0 ? 1u : 0u;
    }
    if (!vq(g, 5) && !vq(g, 0x18) && !vq(g, 0x1A)) return 0;
    if (m.u8(g + 0x5D)) return 0;
    if (m.callr(::game::exe::fn::cString::compareInsensitive, name, ::game::exe::var::strings::attackMove, {})) return 1;
    if (!m.callr(::game::exe::fn::entity::areHostile, m.u32(t + 0x54), m.u32(g + 0x54), {})) return 0;
    if (vq(t, 8)) {
        if (!vq(g, 6)) return 0;
        if (vq(g, 8)) return 1;
        if ((uint8_t)m.call(::game::exe::fn::mission::isSmallBoat, m.u32(g + 0x538))) return 0;
    }
    if ((uint8_t)m.call(::game::exe::fn::planes::isFlyingTarget, g)) return 0;
    if (!vq(g, 8)) return 1;
    if ((uint8_t)m.call(::game::exe::fn::entity::isAtTorpedoDepth, g)) return 1;
    for (uint32_t s = m.u32(t + 0x48); s; s = m.u32(s + 0x44)) {
        uint32_t k = m.call(::game::exe::fn::other::BSP_Unit_CastToKind20, s);
        if (k && (uint8_t)m.call(::game::exe::fn::weapons::BSP_GunDevice_FunctionIs8Or9, k)) return 1;
    }
    return 0;
}
}  // namespace aip
