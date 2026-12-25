// port_ai_1211 (claude3, 11/12/2026): AI cluster ports, batch 2 (target value, merge, formation shape, auto-target
// score, follow checks). Translated from bsp_vanilla.exe machine code (work\asm\<VA>.asm). CHƯA THỬ trong game.
#pragma once
#include "ports_ai_core.h"

namespace aip {

// STL vector<T> as laid out by this exe (16 bytes: allocator word, first, last, end)
template <class M> inline uint32_t vec_local(M& m) {
    uint32_t v = m.local(16);
    m.w32(v + 4, 0); m.w32(v + 8, 0); m.w32(v + 12, 0);
    return v;
}
static const uint32_t CRT_FREE = ::game::exe::fn::ship::deleteSlot;

// 00A250A0 BSP_AiPlanner_CaptureThreatValue: thiscall(planner, group, entity), RET 8 -> ST0 (float).
// Value of the group's records (A07E40) against the threats near the entity (A24870), ComposeAttackValue weight 1.0.
template <class M> uint32_t aip_capthreat_a250a0(M& m, uint32_t t, const uint32_t* a) {
    uint32_t va = vec_local(m), vb = vec_local(m);
    m.callr(::game::exe::fn::other::BSP_AiGroup_BuildEntityRecords, a[0], va, {1});
    m.call(::game::exe::fn::ai::BSP_AiPlanner_CollectThreatRecordsNear, t, {a[1], vb});
    float v = m.callrf(::game::exe::fn::aiGroup::composeAttackValue, va, vb, {0, x87_pass(m.u32(::game::exe::var::rdata::rdata_D7A260)), 0, 0, 0x3F800000u});
    uint32_t b = m.u32(vb + 4);
    if (b) m.call(CRT_FREE, 0, {b});
    uint32_t p = m.u32(va + 4);
    if (p) m.call(CRT_FREE, 0, {p});
    return x87_pass(a3::fbits(v));
}

// 00A0F970 BSP_AiGroup_TargetValueAgainstGroup: fastcall(ecx = group, edx = other, a0..a4), RET 14h -> ST0.
// a[5] = edx. 0.0 when either group is empty (+5644h member count).
template <class M> uint32_t aig_valuevs_a0f970(M& m, uint32_t g, const uint32_t* a) {
    uint32_t o = a[5];
    if (m.u32(g + 0x5644) == 0 || m.u32(o + 0x5644) == 0) return 0;
    uint32_t va = vec_local(m), vb = vec_local(m);
    m.callr(::game::exe::fn::other::BSP_AiGroup_BuildEntityRecords, g, va, {1});
    m.callr(::game::exe::fn::other::BSP_AiGroup_BuildEntityRecords, o, vb, {1});
    float v = m.callrf(::game::exe::fn::aiGroup::composeAttackValue, va, vb, {a[0], x87_pass(a[1]), a[2], a[3], x87_pass(a[4])});
    uint32_t b = m.u32(vb + 4);
    if (b) m.call(CRT_FREE, 0, {b});
    uint32_t p = m.u32(va + 4);
    if (p) m.call(CRT_FREE, 0, {p});
    return x87_pass(a3::fbits(v));
}

// 00A1D010 BSP_AiPlanner_TryMergeNearbyGroups: thiscall(planner, g1, g2), RET 8. Merge two small (sum <= 3) groups
// of the same kind (+5638h), both mergeable (+5648h), no member matching 009FE0B0, closer than sqrt(K CE4C08) and
// whose leaders agree on vcall +5Ch(6).
template <class M> uint32_t aip_trymerge_a1d010(M& m, uint32_t, const uint32_t* a) {
    uint32_t g1 = a[0], g2 = a[1];
    if (m.u32(g1 + 0x5644) == 0 || m.u32(g2 + 0x5644) == 0) return 0;
    if (!m.u8(g1 + 0x5648) || !m.u8(g2 + 0x5648)) return 0;
    if (m.u32(g1 + 0x5638) != m.u32(g2 + 0x5638)) return 0;
    if ((uint8_t)m.call(::game::exe::fn::other::BSP_AiGroup_AnyMemberMatches009FE0B0, g1)) return 0;
    if ((uint8_t)m.call(::game::exe::fn::other::BSP_AiGroup_AnyMemberMatches009FE0B0, g2)) return 0;
    if (m.u32(g1 + 0x5644) + m.u32(g2 + 0x5644) > 3) return 0;
    uint32_t p2 = m.call(::game::exe::fn::other::BSP_AiGroup_LeaderPoint, g2);
    uint32_t d = m.local(12);
    uint32_t p1 = m.call(::game::exe::fn::other::BSP_AiGroup_LeaderPoint, g1);
    m.call(::game::exe::fn::other::BSP_Vector3f_SubtractTo, p1, {d, p2});
    m.w32(d + 4, 0);                                      // y = 0: horizontal distance
    double l2 = m.callf(::game::exe::fn::other::BSP_Vector3f_LengthSquared_00427e30, d);
    if (!(m.f64(::game::exe::var::rdata::rdata_CE4C08) > l2)) return 0;
    uint32_t o1 = m.call(::game::exe::fn::other::fn_A10C00, g1);
    uint8_t k1 = (uint8_t)m.call(m.u32(m.u32(o1) + 0x5C), o1, {6});
    uint32_t o2 = m.call(::game::exe::fn::other::fn_A10C00, g2);
    uint8_t k2 = (uint8_t)m.call(m.u32(m.u32(o2) + 0x5C), o2, {6});
    if (k1 == k2) m.call(::game::exe::fn::other::BSP_AiGroup_Merge, g1, {g2});
    return 0;
}

// 0070EFD0 BSP_UnitGroup_ApplyFormationShape: thiscall(group, shape), RET 4. Slot i (stride 34h from +18h) gets the
// offset table E08FE0[shape*25 + j] (x, z) * spacing (settings +42Ch; z also * K CE3D78); the leader slot gets 0.
template <class M> uint32_t grp_formshape_70efd0(M& m, uint32_t t, const uint32_t* a) {
    uint32_t n = m.u32(t + 0x4F8);
    int32_t lead = -1;
    if ((int32_t)n > 0) {
        uint32_t ld = m.u32(t + 0x14);
        for (int32_t i = 0; i < (int32_t)n; ++i)
            if (m.u32(t + 0x18 + 0x34 * (uint32_t)i) == ld) { lead = i; break; }
    }
    uint32_t st = m.call(::game::exe::fn::settings::get, n);
    float s = m.f32(st + 0x42C);
    if ((int32_t)m.u32(t + 0x4F8) <= 0) return 0;
    double k = m.f64(::game::exe::var::rdata::rdata_CE3D78);
    double sk = m.r((double)s * k);
    uint32_t j = 1;
    // memreview: there are 3 shapes; 0 is asked by callers that set the places themselves. Shipped: SetFormationShape(group, 4) in chg_2_java, chg_9_coup: the game read behind the table
    const uint32_t shape = a[0] <= 3 ? a[0] : 1;
    uint32_t e = t + 0x28;
    for (int32_t i = 0; i < (int32_t)m.u32(t + 0x4F8); ++i, e += 0x34) {
        if (m.u32(e - 0x10) == 0) continue;
        if (i == lead) { m.w32(e, 0); m.w32(e + 0x10, 0); continue; }
        uint32_t c = (shape * 0x19 + j) * 8 - 0xC8;
        ++j;
        m.wf(e, (float)((double)m.f32(c + ::game::exe::var::data::data_E08FE0) * s));
        m.wf(e + 0x10, (float)x87_reg(m, (double)m.f32(c + ::game::exe::var::data::data_E08FE4) * sk));
    }
    return 0;
}

// 009F7BA0 BSP_AutoTargetFilter_ScoreTarget: thiscall(filter, target), RET 4 -> ST0 (float).
// score = K(D7A280) / max(D7A24C, filter.vt+18h(target)) + (int)filter.vt+14h(target, vt+10h()).
template <class M> uint32_t at_score_9f7ba0(M& m, uint32_t t, const uint32_t* a) {
    uint32_t e = a[0];
    if (!e) return 0;
    if (!(uint8_t)m.call(m.u32(m.u32(e) + 0x5C), e, {5})) {
        if (!(uint8_t)m.call(m.u32(m.u32(e) + 0x5C), e, {0x18})) return 0;
        e = m.u32(e + 0x3D0);
        if (!e) return 0;
    }
    if (!(uint8_t)m.call(m.u32(m.u32(t) + 0xC), t, {e})) return 0;
    if (!(uint8_t)m.callr(::game::exe::fn::other::BSP_Unit_SensorsDetectUnit, m.u32(m.u32(m.u32(t + 4) + 8) + 0x3D0), e, {0xFF})) return 0;
    uint32_t vt = m.u32(t);
    uint32_t r1 = m.call(m.u32(vt + 0x10), t);
    int32_t r2 = (int32_t)m.call(m.u32(vt + 0x14), t, {e, r1});
    if (r2 == 0) return 0;
    uint32_t vs = m.local(4), lo = m.local(4);
    float v = m.callf(m.u32(m.u32(t) + 0x18), t, {e});
    m.w32(vs, x87_pass(a3::fbits(v)));
    m.w32(lo, m.u32(::game::exe::var::rdata::rdata_D7A24C));
    float mx = m.callrf(::game::exe::fn::other::BSP_Math_MaxFloatByRef, lo, vs, {});
    float q;
    double kk = m.f64(::game::exe::var::rdata::rdata_D7A280);
    if (mx != mx) q = a3::bitsf(a3::x87_quiet(a3::fbits(mx)));
    else q = (float)m.r(kk / (double)mx);
    double s = (double)q + (double)r2;
    return x87_pass(a3::fbits((float)m.r(s)));
}

// 00779D50 BSP_Entity_MayFollowTarget: thiscall(entity, name, target), RET 8 -> AL.
template <class M> uint32_t ent_mayfollow_779d50(M& m, uint32_t t, const uint32_t* a) {
    if (m.u8(t + 0x5D)) return 0;
    if (m.callr(::game::exe::fn::cString::compareInsensitive, a[0], ::game::exe::var::text::follow_CFB52C, {})) return 0;
    uint32_t g = a[1];
    if (!g) return 0;
    auto vq = [&](uint32_t o, uint32_t k) { return (uint8_t)m.call(m.u32(m.u32(o) + 0x5C), o, {k}) != 0; };
    if (!vq(g, 2)) return 0;
    if (m.u8(t + 0x5D) || m.u8(g + 0x5D)) return 0;
    if (m.callr(::game::exe::fn::entity::areHostile, m.u32(t + 0x54), m.u32(g + 0x54), {})) return 0;
    if ((uint8_t)m.call(::game::exe::fn::ai::Entity_SharesUnitGroup, t, {g})) return 0;
    uint32_t k = m.u32(g + 0x188);
    if (m.u32(t + 0x188) != k && k != 9) return 0;
    if (!vq(t, 6) || vq(t, 8)) return 0;
    if (!vq(g, 6) || vq(g, 8)) return 0;
    return 1;
}

// 0077C8D0 BSP_Entity_RequestJoinFormation: thiscall(entity, leader), RET 4. Sends message 76h (vtbl D02D30) with the
// leader's net id (+174h) through 0077C2A0 (route 7).
template <class M> uint32_t ent_joinform_77c8d0(M& m, uint32_t t, const uint32_t* a) {
    uint32_t ld = a[0];
    if (!(uint8_t)m.call(m.u32(m.u32(t) + 0x16C), t, {::game::exe::var::text::follow_CFB52C, ld})) return 0;
    uint32_t c = 0;
    uint32_t k = m.u32(t + 0x1AC);
    if (k <= 7) m.call(::game::exe::fn::other::BSP_SlotCounter_Increment, m.u32(m.u32(::game::exe::var::theGame) + 0x21A0), {k});
    (void)c;
    uint32_t msg = m.local(0x24);
    m.call(::game::exe::fn::message::construct, msg, {0x76});
    uint16_t id = m.u16(ld + 0x174);
    w16(m, msg + 0x18, 0);
    m.w8(msg + 0x1A, 0);
    m.w32(msg + 4, 1);
    m.w8(msg + 0x1C, 0);
    m.w32(msg, ::game::exe::var::rdata::rdata_D02D30);
    w16(m, msg + 0x20, id);
    m.call(::game::exe::fn::message::sendToHost, t, {msg, 7, 0});
    return 0;
}
}  // namespace aip
