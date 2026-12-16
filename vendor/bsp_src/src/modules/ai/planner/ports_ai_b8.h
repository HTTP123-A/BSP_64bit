// port_ai_1211 lượt 2 (claude3, 11/12/2026): AI cluster ports, batch 8: BSP_AiPlanner_CaptureThink (00A29FD0,
// 1751 insns), split into blocks (cap_*). Translated from bsp_vanilla.exe machine code (work\asm\A29FD0.asm,
// capstone). CHƯA THỬ trong game.
// The function keeps three local MSVC std::maps and two std::lists. Their helpers stay exe calls (op[] A22F60 /
// A287C0 / A22D10 / A27AE0, iterator ++ A19500 / A19480 / A1B360, erase-range A28950 / A20C00 / A231C0, list node
// A16AB0 / A172A0 / A168A0 / A16B60) so hybrid and native share one code; the inline tree walks (equal_range) and the
// inline list walks read the nodes like the exe. Map object = 12-byte local {alloc, head, size}; iterator = {cont, node}.
// Tree node: left +0, parent +4, right +8, key +0Ch, value +10h; isnil +31h (M1, M2) / +1Dh (M3) / +15h (nested).
#pragma once
#include "ports_ai_b7.h"

namespace aip {

static const uint32_t CRT_FREE_ = ::game::exe::fn::ship::deleteSlot, TUNING = ::game::exe::fn::ai::activeModeTuning;

// first member's position of a group (inline: full pose refresh of the member), F87574 when the group is empty
template <class M> inline uint32_t lead_pos_inline(M& m, uint32_t g, uint32_t tmp) {
    if (m.u32(g + 0x5644) == 0) return ::game::exe::var::nowhere;
    uint32_t mh = m.u32(g + 0x5640);
    uint32_t mn = m.u32(mh);
    if (mn == mh) m.call(CRT_INVPARAM, 0);
    uint32_t le = m.u32(mn + 8);
    pose_refresh_inline(m, le, tmp);
    return le + 0xFC;
}

// XZ distance (float) from a lead position to an entity, the exe's register order; 0 below K CE3820
template <class M> inline uint32_t xz_dist_sqrt(M& m, uint32_t lead, uint32_t e) {
    float dx = x_sub(m.f32(lead), m.f32(e + 0xFC), true);
    float dz = x_sub(m.f32(lead + 8), m.f32(e + 0x104), true);
    float d2 = q(qb((float)rr_add(m, rr_mul(m, dx, dx), rr_mul(m, dz, dz))));
    if (d2 > m.f64(::game::exe::var::rdata::rdata_CE3820)) {
        m.call(::game::exe::fn::libcrt::sqrt, 0);
        return fcopy(qb((float)std::sqrt((double)d2)));
    }
    return 0;
}

// st0 + dword [mem] at the current precision (fadd mem), x87 NaN-pair rule for a memory operand
template <class M> inline double rm_add(M& m, double a, float b) {
    if (a != a && b != b) { float r; a3::x87_nan2((float)a, b, r, true); return r; }
    return m.r(a + (double)b);
}

// equal_range(key) of a tree by the exe's inline walk; isnil at +nil. Returns {lower, upper}.
template <class M> inline void tree_equal_range(M& m, uint32_t head, uint32_t key, uint32_t nil, uint32_t& lo, uint32_t& hi) {
    uint32_t root = m.u32(head + 4);
    hi = head;
    for (uint32_t x = root; !m.u8(x + nil);) {
        if (key >= m.u32(x + 0xC)) x = m.u32(x + 8);
        else { hi = x; x = m.u32(x); }
    }
    lo = head;
    for (uint32_t x = root; !m.u8(x + nil);) {
        if (m.u32(x + 0xC) >= key) { lo = x; x = m.u32(x); }
        else x = m.u32(x + 8);
    }
}

// map object local {alloc, head, size} with a fresh head from buyhead `fn`, isnil byte at +nil set to 1
template <class M> inline uint32_t map_local(M& m, uint32_t fn, uint32_t nil) {
    uint32_t obj = m.local(12);
    uint32_t h = m.call(fn, obj);
    m.w32(obj + 4, h);
    m.w8(h + nil, 1);
    m.w32(h + 4, h); m.w32(h, h); m.w32(h + 8, h);
    m.w32(obj + 8, 0);
    return obj;
}

// push 0 / push float 0.0 pairs of the score-list calls
template <class M> inline void zeros(std::vector<uint32_t>& v, unsigned n) { v.insert(v.end(), n, 0u); }

template <class M> inline uint32_t call_v(M& m, uint32_t fn, uint32_t ecx, const std::vector<uint32_t>& a) {
    switch (a.size()) {   // ScoreList_InsertSorted takes 34 dwords
        case 34: return m.call(fn, ecx, {a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11], a[12],
                                          a[13], a[14], a[15], a[16], a[17], a[18], a[19], a[20], a[21], a[22], a[23],
                                          a[24], a[25], a[26], a[27], a[28], a[29], a[30], a[31], a[32], a[33]});
        default: return 0;
    }
}

// state shared by the blocks
struct CapState {
    uint32_t t, side_first, flag4f, m1, m2, m3, l88, l94, tmp, key, key2, it, ret;
};

// block A (00A29FD0..00A2A0DF): planner clock (+38h/+3Ch/+40h), replan threshold, first-pass flag
template <class M> inline void cap_clock(M& m, CapState& s) {
    uint32_t t = s.t;
    uint32_t now = m.u32(::game::exe::var::gameTime);
    float v40 = m.f32(t + 0x40);
    uint32_t dt = 0;
    if (!(v40 < 0.0f) && v40 == v40) {
        float d = q(qb(x_sub(q(now), v40, true)));
        dt = (0.0f > d) ? 0u : qb(d);
    }
    m.w32(t + 0x40, now);
    float tmp = q(qb((float)rr_add(m, (double)q(m.u32(t + 0x38)), (double)q(dt))));
    m.w32(t + 0x38, qb(tmp));
    m.w32(t + 0x3C, qb((float)rr_add(m, (double)q(dt), (double)q(m.u32(t + 0x3C)))));
    uint32_t c4 = x87_pass(m.u32(m.call(TUNING, 0) + 0x1C4));
    uint32_t c8 = x87_pass(m.u32(m.call(TUNING, 0) + 0x1C8));
    uint32_t c0 = x87_pass(m.u32(m.call(TUNING, 0) + 0x1C0));
    float thr = q(qb(m.callf(::game::exe::fn::math::rampThroughTwo, 0, {0, c0, c8, c4, qb(tmp)})));
    s.flag4f = q(m.u32(t + 0x3C)) > thr ? 1u : 0u;
    s.side_first = m.u32(::game::exe::var::ai::sessionGoalValue) == 1 ? 1u : 0u;
    if (s.side_first) m.w8(::game::exe::var::data::data_F8A9D9, 0);
}

// block B (..00A2A1F4): M1[cp] for every capture point not owned by the planner's side: CaptureTargetScore into
// rec+4, rec+1Ch = max(tuning+1A0h * UnitCaptureWeight(cp), tuning+19Ch * (rec+14h + rec+0Ch))
template <class M> inline void cap_score_points(M& m, CapState& s) {
    uint32_t t = s.t;
    for (uint32_t n = m.u32(m.u32(m.u32(::game::exe::var::theGame) + 0x19CC) + 0x16C); n; n = m.u32(n + 4)) {
        uint32_t cp = m.u32(n + 8);
        uint32_t g = m.u32(cp + 0x16C);
        m.w32(s.key, cp);
        if (s.side_first && g) { m.w32(g + 0x5624, 0); m.w32(g + 0x5628, 0xFFFFFFFFu); }
        if (m.u32(cp + 0x54) == m.u32(t + 0x30)) continue;
        uint32_t rec = m.call(::game::exe::fn::ai::function_A22F60, s.m1, {s.key});
        m.w32(rec, cp);
        m.callrf(::game::exe::fn::ai::BSP_AiPlanner_CaptureTargetScore, m.u32(m.u32(t + 0x1C) + 0x24), cp, {rec + 4, 0});
        double w = (double)q(m.u32(m.call(TUNING, 0) + 0x19C));
        double sum = rm_add(m, (double)q(m.u32(rec + 0x14)), m.f32(rec + 0xC));
        float v64 = q(qb((float)rr_mul(m, w, sum)));
        double cw = (double)m.callf(::game::exe::fn::ai::unitCaptureWeight, cp);
        float c = q(qb((float)rr_mul(m, (double)q(m.u32(m.call(TUNING, 0) + 0x1A0)), cw)));
        m.w32(rec + 0x1C, c > v64 ? qb(c) : qb(v64));
    }
}

// block C1: one capture point against group g (rec2 = M2[g]); enemy / neutral point
template <class M> inline void cap_group_point(M& m, CapState& s, uint32_t g, uint32_t rec2, uint32_t cp, uint32_t cg,
                                               uint32_t flag4e) {
    uint32_t t = s.t;
    uint32_t a = m.call(::game::exe::fn::ai::function_A22F60, s.m1, {s.key2});
    double d10 = (double)q(m.u32(a + 4));
    uint32_t b = m.call(::game::exe::fn::ai::function_A22F60, s.m1, {s.key2});
    uint32_t diffv = qb((float)rr_sub(m, d10, (double)q(m.u32(b + 0x18))));
    uint32_t c = m.call(::game::exe::fn::ai::function_A22F60, s.m1, {s.key2});
    uint32_t v38 = m.u32(c + 0x18);
    uint32_t tv = qb(m.callf(::game::exe::fn::ai::BSP_AiPlanner_CaptureThreatValue, t, {g, cp}));
    uint32_t wv = m.u32(::game::exe::var::rdata::rdata_D7A24C);
    if (cp == m.u32(rec2 + 8)) {
        pose_refresh_inline(m, cp, s.tmp);
        uint32_t lead = lead_pos_inline(m, g, s.tmp);
        uint32_t dist = xz_dist_sqrt(m, lead, cp);
        uint32_t a1a8 = x87_pass(m.u32(m.call(TUNING, 0) + 0x1A8));
        uint32_t a1b4 = x87_pass(m.u32(m.call(TUNING, 0) + 0x1B4));
        uint32_t a1ac = x87_pass(m.u32(m.call(TUNING, 0) + 0x1AC));
        uint32_t a1b0 = x87_pass(m.u32(m.call(TUNING, 0) + 0x1B0));
        wv = qb(m.callf(::game::exe::fn::math::rampThroughTwo, 0, {a1b0, a1ac, a1b4, a1a8, dist}));
    }
    uint32_t nm = rec2 + 0x14;
    uint32_t p = m.call(::game::exe::fn::ai::function_A22D10, nm, {s.key2});
    m.w32(p, qb(x_mul(q(wv), q(tv), true)));
    uint32_t k = fcopy(m.u32(m.call(TUNING, 0) + 0x1BC));
    uint32_t omk = qb((float)x87_reg(m, 1.0 - (double)q(k)));
    uint32_t p2 = m.call(::game::exe::fn::ai::function_A22D10, nm, {s.key2});
    double x = m.r((double)q(m.u32(p2)) * (double)q(omk));
    if (q(m.u32(p2)) != q(m.u32(p2)) && q(omk) != q(omk)) { float r; a3::x87_nan2(q(m.u32(p2)), q(omk), r, true); x = r; }
    uint32_t r3 = m.call(::game::exe::fn::ai::function_A22F60, s.m1, {s.key2});
    double ak = rr_mul(m, (double)q(m.u32(r3 + 4)), (double)q(k));
    uint32_t val60 = qb((float)rr_add(m, ak, x));
    if (!s.side_first) return;
    auto args = [&](uint32_t who, uint32_t kreg) {
        std::vector<uint32_t> v = {who, 7, val60, ::game::exe::var::rdata::rdata_D2302C, diffv, ::game::exe::var::rdata::rdata_D23030, x87_pass(v38), ::game::exe::var::rdata::rdata_D2303C, kreg, ::game::exe::var::rdata::rdata_D23034,
                                   tv, ::game::exe::var::menu::staysForEver, x87_pass(wv), ::game::exe::var::rdata::rdata_D2303C, omk, ::game::exe::var::rdata::rdata_CE584C};
        zeros<M>(v, 18);
        return v;
    };
    call_v(m, ::game::exe::fn::other::BSP_AiGroup_ScoreList_InsertSorted, cg + 0x24, args(g, k));
    m.w32(cg + 0x5628, 8);
    if (flag4e) call_v(m, ::game::exe::fn::other::BSP_AiGroup_ScoreList_InsertSorted, g + 0x24, args(cg, k));
}

// block C (..00A2AABC): M2[g] for every group of the planner (+20h list): resources, contested point, per point
// values into the nested map; own points: nearest one (rec2+0Ch / +10h)
template <class M> inline void cap_groups(M& m, CapState& s) {
    uint32_t t = s.t;
    for (uint32_t it = m.u32(m.u32(t + 0x24)); it != m.u32(t + 0x24); it = m.u32(it)) {
        uint32_t g = m.u32(it + 8);
        uint32_t gen = m.u32(g + 0x5658);
        m.w32(s.key, g);
        uint32_t flag4e = 0;
        if (s.side_first && (uint8_t)m.call(::game::exe::fn::other::BSP_AiGroup_HasGroupableCombatant, g) && gen == m.u32(::game::exe::var::data::data_F8A9E4)) flag4e = 1;
        if (s.side_first) { m.w32(g + 0x5624, 0); m.w32(g + 0x5628, 0xFFFFFFFFu); }
        uint32_t rec2 = m.call(::game::exe::fn::AI::fn_A287C0, s.m2, {s.key});
        m.w32(rec2, g);
        m.w32(rec2 + 4, qb(m.callf(::game::exe::fn::files::BSP_AiGroup_ResourceSum, g)));
        m.w32(rec2 + 8, m.call(::game::exe::fn::ai::BSP_AiPlanner_FindContestedCapturePoint, t, {g}));
        m.w32(rec2 + 0xC, 0);
        m.w32(rec2 + 0x10, m.u32(::game::exe::var::rdata::rdata_CE4970));
        for (uint32_t n = m.u32(m.u32(m.u32(::game::exe::var::theGame) + 0x19CC) + 0x16C); n; n = m.u32(n + 4)) {
            uint32_t cp = m.u32(n + 8);
            uint32_t cg = m.u32(cp + 0x16C);
            m.w32(s.key2, cp);
            if (cg == g) continue;
            if (m.u32(cp + 0x54) != m.u32(t + 0x30)) {
                cap_group_point(m, s, g, rec2, cp, cg, flag4e);
                continue;
            }
            pose_refresh_inline(m, cp, s.tmp);                  // own point: keep the nearest
            uint32_t lead = lead_pos_inline(m, g, s.tmp);
            float dx = x_sub(m.f32(lead), m.f32(cp + 0xFC), true);
            float dz = x_sub(m.f32(lead + 8), m.f32(cp + 0x104), true);
            float d2 = q(qb((float)rr_add(m, rr_mul(m, dz, dz), rr_mul(m, dx, dx))));
            if (q(m.u32(rec2 + 0x10)) > d2) { m.w32(rec2 + 0xC, cp); m.w32(rec2 + 0x10, qb(d2)); }
        }
    }
}

// block D (00A2AABC..00A2AF36): greedy assignment group -> capture point while M1 and M2 are not empty
template <class M> inline void cap_assign(M& m, CapState& s) {
    uint32_t t = s.t;
    if (m.u32(s.m1 + 8) == 0) return;
    for (;;) {
        if (m.u32(s.m2 + 8) == 0) return;
        uint32_t k0 = m.u32(::game::exe::var::rdata::rdata_CE4ADC);
        uint32_t b74 = 0, b78 = k0, b7c = k0, b80 = k0, b84 = 0;
        (void)b80; (void)b7c;
        uint32_t it1 = m.local(8), it2 = m.local(8);
        m.w32(it1, s.m1); m.w32(it1 + 4, m.u32(m.u32(s.m1 + 4)));
        while (m.u32(it1 + 4) != m.u32(s.m1 + 4)) {
            uint32_t n1 = m.u32(it1 + 4);
            uint32_t ent = m.u32(n1 + 0xC);
            m.w32(s.key, ent);
            uint32_t v14 = m.u32(n1 + 0x14);
            m.w32(it2, s.m2); m.w32(it2 + 4, m.u32(m.u32(s.m2 + 4)));
            while (m.u32(it2 + 4) != m.u32(s.m2 + 4)) {
                uint32_t n2 = m.u32(it2 + 4);
                uint32_t p = m.call(::game::exe::fn::ai::function_A22D10, n2 + 0x24, {s.key});
                uint32_t pv = m.u32(p);
                if (a3::bitsf(pv) > m.f32(::game::exe::var::rdata::rdata_D7A218)) {
                    double omk = x87_reg(m, 1.0 - (double)q(m.u32(m.call(TUNING, 0) + 0x1BC)));
                    double y = rr_mul(m, omk, (double)a3::bitsf(pv));
                    if (omk != omk && a3::bitsf(pv) != a3::bitsf(pv)) { float r; a3::x87_nan2((float)omk, a3::bitsf(pv), r, true); y = r; }
                    double kv = m.r((double)q(m.u32(m.call(TUNING, 0) + 0x1BC)) * (double)a3::bitsf(v14));
                    float sc = q(qb((float)rr_add(m, kv, y)));
                    if (sc > q(b78)) { b78 = qb(sc); b80 = pv; b74 = ent; b84 = m.u32(n2 + 0x10); b7c = v14; }
                }
                m.call(::game::exe::fn::other::fn_A19500, it2);
            }
            m.call(::game::exe::fn::other::fn_A19480, it1);
        }
        if (b74 == 0) return;
        uint32_t sgrp = m.u32(b74 + 0x16C);
        if (s.side_first && sgrp) {
            std::vector<uint32_t> v = {sgrp, 1, x87_pass(b78), 0};
            zeros<M>(v, 30);
            call_v(m, ::game::exe::fn::other::BSP_AiGroup_ScoreList_InsertSorted, b84 + 0x24, v);
            m.call(::game::exe::fn::other::BSP_AiGroup_ScoreList_MarkChosen, sgrp + 0x24, {b84});
        }
        m.call(::game::exe::fn::ai::BSP_AiPlanner_OrderCaptureGroup, t, {b84, b74});
        uint32_t k74 = m.local(4), k84 = m.local(4);
        m.w32(k74, b74); m.w32(k84, b84);
        uint32_t lst = m.call(::game::exe::fn::ai::function_A27AE0, s.m3, {k74});
        uint32_t lh = m.u32(lst + 4);
        uint32_t nd = m.call(::game::exe::fn::ai::function_A16AB0, lst, {lh, m.u32(lh + 4), k84});
        m.call(::game::exe::fn::other::fn_A172A0, lst, {1});
        m.w32(lh + 4, nd);
        m.w32(m.u32(nd + 4), nd);
        uint32_t r1 = m.call(::game::exe::fn::ai::function_A22F60, s.m1, {k74});
        uint32_t r2 = m.call(::game::exe::fn::AI::fn_A287C0, s.m2, {k84});
        m.w32(r1 + 0x1C, qb(x_sub(q(m.u32(r1 + 0x1C)), m.f32(r2 + 4), true)));
        uint32_t lo, hi;
        tree_equal_range(m, m.u32(s.m2 + 4), b84, 0x31, lo, hi);
        uint32_t itb = m.local(8);
        m.w32(itb, s.m2); m.w32(itb + 4, lo);
        while (m.u32(itb + 4) != hi) m.call(::game::exe::fn::other::fn_A19500, itb);
        m.call(::game::exe::fn::other::fn_A28950, s.m2, {s.ret, s.m2, lo, s.m2, hi});
        if (0.0f > m.f32(r1 + 0x1C)) {
            tree_equal_range(m, m.u32(s.m1 + 4), b74, 0x31, lo, hi);
            uint32_t ita = m.local(8);
            m.w32(ita, s.m1); m.w32(ita + 4, lo);
            while (m.u32(ita + 4) != hi) m.call(::game::exe::fn::other::fn_A19480, ita);
            m.call(::game::exe::fn::other::fn_A20C00, s.m1, {s.ret, s.m1, lo, s.m1, hi});
        }
        if (m.u32(s.m1 + 8) == 0) return;
    }
}

// list local {alloc, head, size} (A168A0 makes the head)
template <class M> inline uint32_t list_local(M& m) {
    uint32_t obj = m.local(12);
    m.w32(obj + 4, m.call(::game::exe::fn::other::fn_A168A0, obj));
    m.w32(obj + 8, 0);
    return obj;
}

// push_back of *pval into the list object `obj` through the exe helpers (buynode, incsize, link)
template <class M> inline void list_push(M& m, uint32_t obj, uint32_t head, uint32_t pval) {
    uint32_t nd = m.call(::game::exe::fn::ai::function_A16AB0, obj, {head, m.u32(head + 4), pval});
    m.call(::game::exe::fn::other::fn_A172A0, obj, {1});
    m.w32(head + 4, nd);
    m.w32(m.u32(nd + 4), nd);
}

// blocks G/H: groups of a list handed to planner P (planner+1Ch -> +4 / +8) unless P already owns them
template <class M> inline void cap_handover(M& m, CapState& s, uint32_t lobj, uint32_t poff) {
    uint32_t t = s.t;
    for (uint32_t n = m.u32(m.u32(lobj + 4)); n != m.u32(lobj + 4); n = m.u32(n)) {
        uint32_t g = m.u32(n + 8);
        m.call(m.u32(m.u32(t) + 0x24), t, {g});
        uint32_t P = m.u32(m.u32(t + 0x1C) + poff);
        m.w32(s.key, g);
        m.call(::game::exe::fn::other::BSP_AiGroup_AnyMemberMatches009FE0B0, g);
        if ((uint8_t)m.call(::game::exe::fn::ai::BSP_AiPlanner_OwnsGroup, P, {g})) continue;
        list_push(m, P + 0x20, m.u32(P + 0x24), s.key);
        m.w32(g + 0x5654, P);
        m.callr(::game::exe::fn::entity::watch, g, P);
        m.w8(P + 0x2C, 1);
    }
}

// inline list destructor: unlink, free every node, free the head
template <class M> inline void list_free_inline(M& m, uint32_t lobj) {
    uint32_t h = m.u32(lobj + 4);
    uint32_t n = m.u32(h);
    m.w32(h, h);
    m.w32(h + 4, h);
    m.w32(lobj + 8, 0);
    while (n != h) { uint32_t nx = m.u32(n); m.call(CRT_FREE_, 0, {n}); n = nx; }
    m.call(CRT_FREE_, 0, {h});
}

// the three erase-all + free of the maps (M3, M2, M1)
template <class M> inline void cap_free_maps(M& m, CapState& s) {
    uint32_t h3 = m.u32(s.m3 + 4);
    m.call(::game::exe::fn::other::fn_A231C0, s.m3, {s.ret, s.m3, m.u32(h3), s.m3, h3});
    m.call(CRT_FREE_, 0, {m.u32(s.m3 + 4)});
    uint32_t h2 = m.u32(s.m2 + 4);
    m.call(::game::exe::fn::other::fn_A28950, s.m2, {s.ret, s.m2, m.u32(h2), s.m2, h2});
    m.call(CRT_FREE_, 0, {m.u32(s.m2 + 4)});
    uint32_t h1 = m.u32(s.m1 + 4);
    m.call(::game::exe::fn::other::fn_A20C00, s.m1, {s.ret, s.m1, m.u32(h1), s.m1, h1});
    m.call(CRT_FREE_, 0, {m.u32(s.m1 + 4)});
}

// block J (00A2B477..): reinforcement spawn near the best unassigned point when the side has resources
template <class M> inline void cap_spawn(M& m, CapState& s) {
    uint32_t t = s.t;
    float v = m.callf(::game::exe::fn::spawnManager::sumRequestValue, m.u32(::game::exe::var::units::spawnManager), {m.u32(m.u32(t + 0x1C) + 0x20)});
    if (v > 0.0f || !s.flag4f) return;
    uint32_t mi = m.call(::game::exe::fn::ai::BSP_Ai_EffectiveGameModeIndex, 0);
    float f = q(qb((float)x87_reg(m, 1.0 - (double)q(m.u32(::game::exe::var::data::data_F8A8BC + mi * 4)))));
    float cap = m.callf(::game::exe::fn::units::highestPoints, m.u32(m.u32(t + 0x1C) + 0x20));
    float t10 = q(qb(x_mul(cap, f, true)));
    float own = m.callf(::game::exe::fn::ai::BSP_AiPlanner_OwnedResourceSum, t);
    float avail = q(qb((float)rr_sub(m, (double)t10, (double)own)));
    if (1.0f > avail) {
        m.call(::game::exe::fn::other::fn_A16B60, s.l94);
        m.call(::game::exe::fn::other::fn_A16B60, s.l88);
        s.flag4f = 2;                                            // caller: maps only
        return;
    }
    uint32_t best = 0, bestv = m.u32(::game::exe::var::rdata::rdata_CE4ADC);
    uint32_t it = m.local(8);
    m.w32(it, s.m1); m.w32(it + 4, m.u32(m.u32(s.m1 + 4)));
    while (m.u32(it + 4) != m.u32(s.m1 + 4)) {
        uint32_t n = m.u32(it + 4);
        uint32_t e = m.u32(n + 0xC);
        if (m.f32(n + 0x2C) > m.f32(::game::exe::var::rdata::rdata_D7A218)) {
            uint32_t v14 = fcopy(m.u32(n + 0x14));
            if (q(v14) > q(bestv)) { bestv = v14; best = e; }
        }
        m.call(::game::exe::fn::other::fn_A19480, it);
    }
    if (!best) return;
    uint32_t kb = m.local(4);
    m.w32(kb, best);
    uint32_t rec = m.call(::game::exe::fn::ai::function_A22F60, s.m1, {kb});
    uint32_t v1c = fcopy(m.u32(rec + 0x1C));
    uint32_t amount = q(v1c) > avail ? qb(avail) : v1c;
    uint32_t vec = m.local(16);
    m.w32(vec + 4, 0); m.w32(vec + 8, 0); m.w32(vec + 12, 0);
    m.call(::game::exe::fn::ai::BSP_AiPlanner_CollectThreatRecordsNear, t, {m.u32(rec), vec});
    uint32_t s38 = m.local(8), sa8 = m.local(8);
    uint32_t sr = m.call(::game::exe::fn::other::BSP_NativeString_Assign, s38, {::game::exe::var::text::capture});
    m.call(::game::exe::fn::other::BSP_NativeString_ConcatInt, sr, {sa8, (uint32_t)m.u16(m.u32(rec) + 0x174)});
    if (m.u32(s38 + 4)) {
        uint32_t l1 = m.u32(s38) + 1;
        uint32_t pool = m.call(::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, l1);
        m.call(::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {m.u32(s38 + 4), l1, 1});
    }
    uint32_t e = m.u32(rec);
    if (!m.u8(e + 0xC8)) m.call(::game::exe::fn::entity::refreshWorld, e);
    if ((uint8_t)m.call(::game::exe::fn::ai::BSP_AiPlanner_TrySpawnGroup, t, {e + 0xFC, x87_pass(amount), vec, sa8, 0})) m.w32(t + 0x3C, 0);
    if (uint32_t p = m.u32(sa8 + 4)) {
        uint32_t l1 = m.u32(sa8) + 1;
        uint32_t pool = m.call(::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, p);
        m.call(::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {p, l1, 1});
    }
    if (uint32_t p = m.u32(vec + 4)) m.call(CRT_FREE_, 0, {p});
}

// 00A29FD0 BSP_AiPlanner_CaptureThink: thiscall(planner), RET 0.
template <class M> uint32_t aip_capthink_a29fd0(M& m, uint32_t t, const uint32_t*) {
    CapState s{};
    s.t = t;
    s.tmp = m.local(64);
    s.key = m.local(4); s.key2 = m.local(4); s.ret = m.local(8);
    cap_clock(m, s);
    s.m1 = map_local(m, 0xA1C1D0, 0x31);
    cap_score_points(m, s);
    s.m2 = map_local(m, 0xA1C270, 0x31);
    cap_groups(m, s);
    s.m3 = map_local(m, 0xA1C2C0, 0x1D);
    cap_assign(m, s);
    s.l88 = list_local(m);
    s.l94 = list_local(m);
    // block E: groups with an own point to hold -> L2, the others -> L1
    uint32_t it = m.local(8);
    m.w32(it, s.m2); m.w32(it + 4, m.u32(m.u32(s.m2 + 4)));
    while (m.u32(it + 4) != m.u32(s.m2 + 4)) {
        uint32_t n2 = m.u32(it + 4);
        uint32_t L = m.u32(n2 + 0x1C) ? s.l94 : s.l88;
        list_push(m, L, m.u32(L + 4), n2 + 0x10);
        m.call(::game::exe::fn::other::fn_A19500, it);
    }
    // block F: groups sent to the same point: try to merge them pairwise
    m.w32(it, s.m3); m.w32(it + 4, m.u32(m.u32(s.m3 + 4)));
    while (m.u32(it + 4) != m.u32(s.m3 + 4)) {
        uint32_t n3 = m.u32(it + 4);
        m.w32(s.key, m.u32(n3 + 0xC));
        uint32_t lst = n3 + 0x10;
        m.call(::game::exe::fn::ai::function_A22F60, s.m1, {s.key});
        if (m.u32(lst + 8) > 1) {
            for (uint32_t a = m.u32(m.u32(lst + 4)); a != m.u32(lst + 4); a = m.u32(a)) {
                uint32_t ga = m.u32(a + 8);
                for (uint32_t b = m.u32(a); b != m.u32(lst + 4); b = m.u32(b))
                    m.call(::game::exe::fn::ai::BSP_AiPlanner_TryMergeNearbyGroups, t, {ga, m.u32(b + 8)});
            }
        }
        m.call(::game::exe::fn::other::fn_A1B360, it);
    }
    cap_handover(m, s, s.l88, 4);
    cap_handover(m, s, s.l94, 8);
    if (m.u32(s.m1 + 8) == 0) {
        list_free_inline(m, s.l94);
        list_free_inline(m, s.l88);
        cap_free_maps(m, s);
        return 0;
    }
    cap_spawn(m, s);
    if (s.flag4f != 2) {
        m.call(::game::exe::fn::other::fn_A16B60, s.l94);
        m.call(::game::exe::fn::other::fn_A16B60, s.l88);
    }
    cap_free_maps(m, s);
    return 0;
}

// 00A22920 BSP_AiPlanner_SplitGroupsByClass: thiscall(planner), RET 0. Every group of the planner (+20h list) with
// >= 2 members is emptied (RemoveEntity A2D9D0); members whose vt+5Ch(5) holds are sorted by class (+538h): the first
// member of each class goes back to the group (temporary list, 4C1630 / 4C2220 / 4CEE30), the k-th further member of a
// class goes to new group #k (operator new 5660h + AiGroup_Construct A2DFA0(member) + CopyCommandFrom(group), kept in
// a local list) or is added to it (A2D8E0). Afterwards the new groups the planner does not own yet are appended to its
// list (A16AB0 / A172A0), +5654h = planner, Observer_RegisterPair, planner+2Ch = 1. Class tables are stack arrays of
// 128 entries in the exe (+44h / +244h / +444h); the port keeps them in std::vector (no overflow check, as the exe).
template <class M> uint32_t aip_splitclass_a22920(M& m, uint32_t t, const uint32_t*) {
    if (m.u32(t + 0x28) == 0) return 0;
    uint32_t L = list_local(m);
    uint32_t key = m.local(4);
    uint32_t c = t + 0x20;
    for (uint32_t it = m.u32(m.u32(t + 0x24)); it != m.u32(t + 0x24); it = m.u32(it)) {
        uint32_t g = m.u32(it + 8);
        int32_t left = (int32_t)m.u32(g + 0x5644);
        if (left >= 2) {
            std::vector<uint32_t> cls, cnt, ng;
            uint32_t T = m.local(12);
            m.w32(T + 4, m.call(::game::exe::fn::other::fn_4C1630, T));
            m.w32(T + 8, 0);
            while (left > 0) {
                uint32_t mh = m.u32(g + 0x5640);
                uint32_t mn = m.u32(mh);
                if (mn == mh) m.call(CRT_INVPARAM, 0);
                uint32_t e = m.u32(mn + 8);
                m.w32(key, e);
                uint32_t keep = 0;
                if (e && (uint8_t)m.call(m.u32(m.u32(e) + 0x5C), e, {5})) keep = e;
                --left;
                m.call(::game::exe::fn::other::BSP_AiGroup_RemoveEntity, g, {e, 0});
                if (keep) {
                    uint32_t k = m.u32(keep + 0x538), i = 0;
                    while (i < cls.size() && cls[i] != k) ++i;
                    if (i != cls.size()) {
                        uint32_t n = cnt[i]++;
                        if (n == ng.size()) {
                            uint32_t mem = m.call(::game::exe::fn::crt::newMemory, 0, {0x5660});
                            uint32_t g2 = mem ? m.call(::game::exe::fn::aiGroup::construct, mem, {keep}) : 0;
                            m.w32(key, g2);
                            m.call(::game::exe::fn::ai::AiGroup_CopyCommandFrom, g2, {g});
                            if (n >= ng.size()) ng.resize(n + 1);
                            ng[n] = g2;
                            uint32_t h = m.u32(L + 4);
                            uint32_t nd = m.call(::game::exe::fn::ai::function_A16AB0, L, {h, m.u32(h + 4), key});
                            m.call(::game::exe::fn::other::fn_A172A0, L, {1});
                            m.w32(h + 4, nd);
                            m.w32(m.u32(nd + 4), nd);
                        } else {
                            m.call(::game::exe::fn::other::BSP_AiGroup_AddEntity, ng[n], {keep});
                        }
                        continue;
                    }
                    cls.push_back(k);
                    cnt.push_back(0);
                }
                uint32_t h = m.u32(T + 4);
                uint32_t nd = m.call(::game::exe::fn::shared::makeUnitNode, T, {h, m.u32(h + 4), key});
                m.call(::game::exe::fn::other::BSP_NativeUnitRegistry_GrowCount, T, {1});
                m.w32(h + 4, nd);
                m.w32(m.u32(nd + 4), nd);
            }
            for (uint32_t n = m.u32(m.u32(T + 4)); n != m.u32(T + 4); n = m.u32(n)) m.call(::game::exe::fn::other::BSP_AiGroup_AddEntity, g, {m.u32(n + 8)});
            list_free_inline(m, T);
        }
        if (it == m.u32(c + 4)) m.call(CRT_INVPARAM, 0);
    }
    if (m.u32(L + 8)) {
        for (uint32_t n = m.u32(m.u32(L + 4)); n != m.u32(L + 4); n = m.u32(n)) {
            uint32_t g2 = m.u32(n + 8);
            m.w32(key, g2);
            m.call(::game::exe::fn::other::BSP_AiGroup_AnyMemberMatches009FE0B0, g2);
            if ((uint8_t)m.call(::game::exe::fn::ai::BSP_AiPlanner_OwnsGroup, t, {g2})) continue;
            list_push(m, t + 0x20, m.u32(t + 0x24), key);
            m.w32(g2 + 0x5654, t);
            m.callr(::game::exe::fn::entity::watch, g2, t);
            m.w8(t + 0x2C, 1);
        }
    }
    list_free_inline(m, L);
    return 0;
}

}  // namespace aip
