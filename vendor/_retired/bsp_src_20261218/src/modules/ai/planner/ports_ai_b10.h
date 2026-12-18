// port_ai_1211 lượt 4A (claude3, 11/12/2026): AI cluster ports, batch 10: BSP_AiPlanner_DefendThink (00A28A60,
// 1486 insns) and BSP_Ai_TargetWeight (00A08460). Translated from bsp_vanilla.exe machine code (work\asm\A28A60.asm,
// work\asm\A08460.asm, capstone). CHƯA THỬ trong game.
// Local STL objects stay exe helper calls (same rule as lượt 2/3): vector of 34h-byte defend records
// {entity, StrategicGain out[7] +4..+1Ch, inner vector +20h, value +30h} (push_back A28710, size A186F0, sort A28300,
// destroy A23320), vector of 8-byte {group, capture point} (push_back A22EA0), map<entity, list<group>> (buyhead
// A1C140, operator[] A27A00, ++it A1B130, erase-range A230F0), lists (4C1630 / A168A0 head, A16AB0 node, A172A0 size,
// A1D1D0 remove, A16B60 clear, 4C4900 destroy). Checked-iterator _invalid_parameter calls that cannot fire on a
// well-formed container (iterator == end inside a loop, container pointer self-compare) are left out.
#pragma once
#include "ports_ai_b9.h"

namespace aip {

// count of a vector of 34h-byte records: (last - first) / 34h, toward zero (imul by reciprocal + sign fix)
template <class M> inline int32_t b10_cnt34(M& m, uint32_t v) {
    uint32_t f = m.u32(v + 4);
    return f ? (int32_t)(m.u32(v + 8) - f) / 0x34 : 0;
}
// list<T>::push_back through the exe helpers: node = A16AB0(head, head->prev, &val), size += 1 (A172A0), link
template <class M> inline uint32_t b10_list_push(M& m, uint32_t obj, uint32_t pval) {
    uint32_t head = m.u32(obj + 4);
    uint32_t node = m.call(::game::exe::fn::ai::function_A16AB0, obj, {head, m.u32(head + 4), pval});
    m.call(::game::exe::fn::other::fn_A172A0, obj, {1});
    m.w32(head + 4, node);
    m.w32(m.u32(node + 4), node);
    return node;
}
// inline ~list: unlink everything, size 0, free every node then the head
template <class M> inline void b10_list_free(M& m, uint32_t obj) {
    uint32_t head = m.u32(obj + 4);
    uint32_t n = m.u32(head);
    m.w32(head, head);
    m.w32(head + 4, head);
    m.w32(obj + 8, 0);
    while (n != head) {
        uint32_t nx = m.u32(n);
        m.call(CRT_FREE_, 0, {n});
        n = nx;
    }
    m.call(CRT_FREE_, 0, {head});
}
// position of a group's first member (+5640h list, +5644h count) or F87574; pose refresh by call (414DB0) only
template <class M> inline uint32_t b10_lead_pos(M& m, uint32_t g) {
    if (m.u32(g + 0x5644) == 0) return ::game::exe::var::nowhere;
    uint32_t mh = m.u32(g + 0x5640);
    uint32_t mn = m.u32(mh);
    if (mn == mh) m.call(CRT_INVPARAM, 0);
    uint32_t le = m.u32(mn + 8);
    if (!m.u8(le + 0xC8)) m.call(::game::exe::fn::entity::refreshWorld, le);
    return le + 0xFC;
}
// same with the inline full pose refresh (414DB0 on the parent, 413920 matrix product)
template <class M> inline uint32_t b10_lead_pos_inline(M& m, uint32_t g, uint32_t tmp) {
    if (m.u32(g + 0x5644) == 0) return ::game::exe::var::nowhere;
    uint32_t mh = m.u32(g + 0x5640);
    uint32_t mn = m.u32(mh);
    if (mn == mh) m.call(CRT_INVPARAM, 0);
    uint32_t le = m.u32(mn + 8);
    pose_refresh_inline(m, le, tmp);
    return le + 0xFC;
}
// NativeString {len, buf} release: pool (419CC0, ECX = len + 1) -> ReturnBlock(buf, len + 1, 1)
template <class M> inline void b10_str_free(M& m, uint32_t s) {
    uint32_t p = m.u32(s + 4);
    if (!p) return;
    uint32_t n1 = m.u32(s) + 1;
    uint32_t pool = m.call(::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, n1);
    m.call(::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {p, n1, 1});
}
// planner +1Ch -> +0Ch (owner planner) takes group g: list push (value at pval), g+5654h = owner,
// Observer_RegisterPair(ECX = g, EDX = owner), owner+2Ch = 1. `keep_node`: the exe stores the node in *pval.
template <class M> inline void b10_claim(M& m, uint32_t own, uint32_t g, uint32_t pval, bool keep_node) {
    uint32_t head = m.u32(own + 0x24);
    uint32_t node = m.call(::game::exe::fn::ai::function_A16AB0, own + 0x20, {head, m.u32(head + 4), pval});
    if (keep_node) m.w32(pval, node);
    m.call(::game::exe::fn::other::fn_A172A0, own + 0x20, {1});
    m.w32(head + 4, node);
    m.w32(m.u32(node + 4), node);
    m.w32(g + 0x5654, own);
    m.callr(::game::exe::fn::entity::watch, g, own);
    m.w8(own + 0x2C, 1);
}

// 00A28A60 BSP_AiPlanner_DefendThink: thiscall(planner), RET 0.
// 1. Members of every group of the planner (list +20h) in the planner's world set (A2DEF0, side +30h) -> list L.
// 2. One record per member: StrategicGain(side, member, &rec+4, 0) (A243D0, EDX = member), rec+30h = rec+1Ch;
//    records with rec+10h <= 0 are dropped again.
// 3. Groups with a groupable combatant, not in the world set, whose anchor (PickAnchorEntity A1CF10) is no record
//    entity -> free list F. No record at all: such groups -> F, the others IssueDefendPosition.
// 4. Every group of F is handed to the owner planner (+1Ch -> +0Ch) unless it owns it already (A1C8B0).
// 5. No records: free everything, return. Else sort the records (A28300), then per planner group:
//    anchor = A1CF10; none -> first non-own capture point the group patrols to (A2C230) goes to vector P {group, cp},
//    else the nearest record entity to the group leader (XZ, start [CE4970]); record(anchor).+30h -= ResourceSum(g);
//    OrderPatrolTo(anchor pos) or IssueDefendPosition; map[anchor].push_back(g).
// 6. P: hand the group to the owner (as 4) and OrderCaptureGroup(g, cp).
// 7. Per anchor with >= 2 groups: groups g1 within tuning+1DCh of the anchor merge every later g2 whose leader is
//    within tuning+1E0h of g1's leader (Merge A2DB80, list remove A1D1D0).
// 8. Spawn: SumRequestValue(team) <= 0 -> avail = cap(team) * F8A8BC[mode] - OwnedResourceSum; avail >= 1 -> first
//    record with +30h > 0: TrySpawnGroup(pos, min(+30h, avail), &rec+20h, "[defend]" + id, 1). Then free all.
template <class M> uint32_t aip_defend_a28a60(M& m, uint32_t t, const uint32_t*) {
    // ---- 1: member list L (+78h)
    uint32_t L = m.local(12);
    uint32_t hL = m.call(::game::exe::fn::other::fn_4C1630, L);
    m.w32(L + 4, hL);
    m.w32(L + 8, 0);
    for (uint32_t n = m.u32(m.u32(t + 0x24)); n != m.u32(t + 0x24); n = m.u32(n))
        m.call(::game::exe::fn::other::BSP_AiGroup_CollectMembersInWorldSet, m.u32(n + 8), {m.u32(t + 0x30), L});
    // ---- 2: records V (+1Ch)
    uint32_t V = m.local(16);
    m.w32(V + 4, 0); m.w32(V + 8, 0); m.w32(V + 12, 0);
    uint32_t tmp = m.local(0x34);
    for (uint32_t nd = m.u32(m.u32(L + 4)); nd != m.u32(L + 4); nd = m.u32(nd)) {
        m.w32(tmp + 0x24, 0); m.w32(tmp + 0x28, 0); m.w32(tmp + 0x2C, 0);
        for (uint32_t o = 4; o <= 0x1C; o += 4) m.w32(tmp + o, 0);
        m.call(::game::exe::fn::other::fn_A28710, V, {tmp});
        if (uint32_t p = m.u32(tmp + 0x24)) m.call(CRT_FREE_, 0, {p});
        uint32_t last = m.u32(V + 8);
        if (m.u32(V + 4) > last) m.call(CRT_INVPARAM, 0);
        uint32_t rec = last - 0x34;
        if (rec > m.u32(V + 8) || rec < m.u32(V + 4)) m.call(CRT_INVPARAM, 0);
        if (rec >= m.u32(V + 8)) m.call(CRT_INVPARAM, 0);
        uint32_t ent = m.u32(nd + 8);
        m.w32(rec, ent);
        m.callrf(::game::exe::fn::ai::BSP_AiPlanner_StrategicGain, m.u32(t + 0x30), ent, {rec + 4, 0});
        m.w32(rec + 0x30, fcopy(m.u32(rec + 0x1C)));
        if (m.f32(rec + 0x10) <= 0.0f && m.u32(V + 4) && b10_cnt34(m, V) != 0) {   // comiss 0, +10h: drop
            uint32_t l = m.u32(V + 8);
            for (uint32_t r = l - 0x34; r != l; r += 0x34) {
                if (uint32_t p = m.u32(r + 0x24)) m.call(CRT_FREE_, 0, {p});
                m.w32(r + 0x24, 0); m.w32(r + 0x28, 0); m.w32(r + 0x2C, 0);
            }
            m.w32(V + 8, l - 0x34);
        }
    }
    // ---- 3: free groups F (+54h)
    uint32_t F = m.local(12);
    uint32_t hF = m.call(::game::exe::fn::other::fn_A168A0, F);
    m.w32(F + 4, hF);
    m.w32(F + 8, 0);
    uint32_t gv = m.local(4);                                     // [esp+10h]
    for (uint32_t n = m.u32(m.u32(t + 0x24)); n != m.u32(t + 0x24); n = m.u32(n)) {
        uint32_t g = m.u32(n + 8);
        m.w32(gv, g);
        if (!(m.call(::game::exe::fn::other::BSP_AiGroup_HasGroupableCombatant, g) & 0xFF)) continue;
        if (m.call(::game::exe::fn::other::BSP_AiGroup_HasMemberInWorldSet, g, {m.u32(t + 0x30)}) & 0xFF) continue;
        uint32_t anchor = m.call(::game::exe::fn::other::BSP_AiGroup_PickAnchorEntity, t, {g, L});
        if (!anchor) continue;
        bool found = false;
        for (uint32_t i = 0; i < m.call(::game::exe::fn::other::fn_A186F0, V); ++i) {
            if (!m.u32(V + 4) || i >= (uint32_t)b10_cnt34(m, V)) m.call(CRT_INVPARAM, 0);
            if (m.u32(m.u32(V + 4) + 0x34 * i) == anchor) { found = true; break; }
        }
        if (!found) b10_list_push(m, F, gv);
    }
    if (!m.u32(V + 4) || b10_cnt34(m, V) == 0) {
        for (uint32_t n = m.u32(m.u32(t + 0x24)); n != m.u32(t + 0x24); n = m.u32(n)) {
            uint32_t g = m.u32(n + 8);
            m.w32(gv, g);
            if ((m.call(::game::exe::fn::other::BSP_AiGroup_HasGroupableCombatant, g) & 0xFF) && !(m.call(::game::exe::fn::other::BSP_AiGroup_HasMemberInWorldSet, g, {m.u32(t + 0x30)}) & 0xFF))
                b10_list_push(m, F, gv);
            else
                m.call(::game::exe::fn::other::BSP_AiGroup_IssueDefendPosition, g);
        }
    }
    // ---- 4: hand the free groups to the owner planner
    uint32_t g14 = m.local(4);                                    // [esp+14h]
    for (uint32_t nd = m.u32(m.u32(F + 4)); nd != m.u32(F + 4); nd = m.u32(nd)) {
        m.call(m.u32(m.u32(t) + 0x24), t, {m.u32(nd + 8)});
        uint32_t g = m.u32(nd + 8);
        m.w32(g14, g);
        uint32_t own = m.u32(m.u32(t + 0x1C) + 0xC);
        m.call(::game::exe::fn::other::BSP_AiGroup_AnyMemberMatches009FE0B0, g);
        if (!(m.call(::game::exe::fn::ai::BSP_AiPlanner_OwnsGroup, own, {g}) & 0xFF)) b10_claim(m, own, g, g14, false);
    }
    // ---- 5a: no record -> free everything
    if (!m.u32(V + 4) || b10_cnt34(m, V) == 0) {
        b10_list_free(m, F);
        m.w32(F + 4, 0);
        uint32_t first = m.u32(V + 4);
        if (first) {
            uint32_t last = m.u32(V + 8);
            for (uint32_t r = first; r != last; r += 0x34) {
                if (uint32_t p = m.u32(r + 0x24)) m.call(CRT_FREE_, 0, {p});
                m.w32(r + 0x24, 0); m.w32(r + 0x28, 0); m.w32(r + 0x2C, 0);
            }
            m.call(CRT_FREE_, 0, {first});
        }
        m.w32(V + 4, 0); m.w32(V + 8, 0); m.w32(V + 12, 0);
        b10_list_free(m, L);
        return 0;
    }
    // ---- 5b: sort, anchors
    {
        uint32_t first = m.u32(V + 4), last = m.u32(V + 8);
        if (first > last) {
            m.call(CRT_INVPARAM, 0);
            first = m.u32(V + 4); last = m.u32(V + 8);
            if (first > last) m.call(CRT_INVPARAM, 0);
        }
        m.callr(::game::exe::fn::other::STL_IntroSortLoop52_00a28300, first, last, {(uint32_t)((int32_t)(last - first) / 0x34)});
    }
    uint32_t P = m.local(16);                                     // vector<{group, cp}> (+68h)
    m.w32(P + 4, 0); m.w32(P + 8, 0); m.w32(P + 12, 0);
    uint32_t A = m.local(12);                                     // map<entity, list<group>> (+38h)
    uint32_t hA = m.call(::game::exe::fn::other::fn_A1C140, A);
    m.w32(A + 4, hA);
    m.w8(hA + 0x1D, 1);
    m.w32(hA + 4, hA); m.w32(hA, hA); m.w32(hA + 8, hA);
    m.w32(A + 8, 0);
    uint32_t s2c = t + 0x20;                                      // [esp+2Ch]: pushed (unused) to A23320 at the end
    uint32_t g18 = m.local(4), tmp1 = m.local(64), tmp2 = m.local(64), tmp3 = m.local(64), tmp4 = m.local(64);
    for (uint32_t n = m.u32(m.u32(t + 0x24)); n != m.u32(t + 0x24); n = m.u32(n)) {
        uint32_t g = m.u32(n + 8);
        m.w32(g18, g);
        uint32_t anchor = m.call(::game::exe::fn::other::BSP_AiGroup_PickAnchorEntity, t, {g, L});
        m.w32(g14, anchor);
        if (!anchor) {
            uint32_t cp = 0;
            bool patrol = false;
            for (uint32_t cn = m.u32(m.u32(m.u32(::game::exe::var::theGame) + 0x19CC) + 0x16C); cn; cn = m.u32(cn + 4)) {
                cp = m.u32(cn + 8);
                if (m.u32(cp + 0x54) == m.u32(t + 0x30)) continue;
                pose_refresh_inline(m, cp, tmp1);
                if (m.call(::game::exe::fn::other::BSP_AiGroup_IsPatrollingTo, g, {cp + 0xFC}) & 0xFF) { patrol = true; break; }
            }
            if (patrol) {
                uint32_t p8 = m.local(8);
                m.w32(p8, 0); m.w32(p8 + 4, 0);
                m.call(::game::exe::fn::other::fn_A22EA0, P, {p8});
                uint32_t last = m.u32(P + 8);
                if (m.u32(P + 4) > last) m.call(CRT_INVPARAM, 0);
                uint32_t r = last - 8;
                if (r > m.u32(P + 8) || r < m.u32(P + 4)) m.call(CRT_INVPARAM, 0);
                if (r >= m.u32(P + 8)) m.call(CRT_INVPARAM, 0);
                m.w32(r, g);
                m.w32(r + 4, cp);
                continue;
            }
            uint32_t best = m.u32(::game::exe::var::rdata::rdata_CE4970);                      // movss: bits kept
            for (uint32_t i = 0;; ++i) {
                uint32_t first = m.u32(V + 4);
                if (!first || i >= (uint32_t)b10_cnt34(m, V)) break;
                uint32_t e = m.u32(first + 0x34 * i);
                uint32_t pos = b10_lead_pos_inline(m, g, tmp2);
                pose_refresh_inline(m, e, tmp3);
                float dx = x_sub(m.f32(e + 0xFC), m.f32(pos), true);
                float dz = x_sub(m.f32(e + 0x104), m.f32(pos + 8), true);
                uint32_t d2 = fst(xr_add(m, xr_mul(m, dx, dx), xr_mul(m, dz, dz)));
                if (a3::bitsf(best) > q(d2)) { best = d2; anchor = e; }
            }
            m.w32(g14, anchor);
            if (!anchor) continue;
        }
        for (uint32_t i = 0;; ++i) {
            uint32_t first = m.u32(V + 4);
            if (!first || i >= (uint32_t)b10_cnt34(m, V)) break;
            uint32_t rec = first + 0x34 * i;
            if (m.u32(rec) != anchor) continue;
            double v = dq(m.u32(rec + 0x30));
            double rs = (double)q(qb(m.callf(::game::exe::fn::files::BSP_AiGroup_ResourceSum, g)));
            m.w32(rec + 0x30, fst(xr_sub(m, v, rs)));
        }
        if (m.call(::game::exe::fn::other::BSP_AiGroup_HasGroupableCombatant, g) & 0xFF) {
            pose_refresh_inline(m, anchor, tmp4);
            m.call(::game::exe::fn::other::BSP_AiGroup_OrderPatrolTo, g, {anchor + 0xFC});
        } else {
            m.call(::game::exe::fn::other::BSP_AiGroup_IssueDefendPosition, g);
        }
        uint32_t lst = m.call(::game::exe::fn::ai::function_A27A00, A, {g14});
        b10_list_push(m, lst, g18);
    }
    // ---- 6: patrol pairs
    uint32_t e44 = m.local(4);
    for (uint32_t i = 0;; ++i) {
        uint32_t f = m.u32(P + 4);
        if (!f || i >= (uint32_t)((int32_t)(m.u32(P + 8) - f) >> 3)) break;
        uint32_t ent = f + 8 * i;
        m.call(m.u32(m.u32(t) + 0x24), t, {m.u32(ent)});
        uint32_t g = m.u32(ent);
        m.w32(e44, g);
        uint32_t own = m.u32(m.u32(t + 0x1C) + 0xC);
        m.call(::game::exe::fn::other::BSP_AiGroup_AnyMemberMatches009FE0B0, g);
        if (!(m.call(::game::exe::fn::ai::BSP_AiPlanner_OwnsGroup, own, {g}) & 0xFF)) b10_claim(m, own, g, e44, true);
        m.call(::game::exe::fn::ai::BSP_AiPlanner_OrderCaptureGroup, m.u32(m.u32(t + 0x1C) + 0xC), {m.u32(ent), m.u32(ent + 4)});
    }
    // ---- 7: merge groups that share an anchor
    uint32_t it = m.local(8), g10 = m.local(4);
    m.w32(it, A);
    m.w32(it + 4, m.u32(m.u32(A + 4)));
    for (;;) {
        uint32_t node = m.u32(it + 4);
        if (node == m.u32(A + 4)) break;
        uint32_t anchor = m.u32(node + 0xC);
        uint32_t lst = node + 0x10;
        if (m.u32(node + 0x18) > 1) {
            for (uint32_t a = m.u32(m.u32(lst + 4)); a != m.u32(lst + 4); a = m.u32(a)) {
                uint32_t g1 = m.u32(a + 8);
                uint32_t r1 = fcopy(m.u32(m.call(TUNING, 0) + 0x1DC));
                uint32_t rr = fst(xr_mul(m, q(r1), q(r1)));
                pose_refresh_inline(m, anchor, tmp4);
                uint32_t pos = b10_lead_pos(m, g1);
                float dx = x_sub(m.f32(pos), m.f32(anchor + 0xFC), true);
                float dz = x_sub(m.f32(pos + 8), m.f32(anchor + 0x104), true);
                uint32_t d2 = fst(xr_add(m, xr_mul(m, dz, dz), xr_mul(m, dx, dx)));
                if (q(d2) > q(rr)) continue;
                for (uint32_t b = m.u32(a); b != m.u32(lst + 4);) {
                    uint32_t g2 = m.u32(b + 8);
                    m.w32(g10, g2);
                    b = m.u32(b);
                    uint32_t r2 = fcopy(m.u32(m.call(TUNING, 0) + 0x1E0));
                    uint32_t rr2 = fst(xr_mul(m, q(r2), q(r2)));
                    s2c = rr2;
                    uint32_t p2 = b10_lead_pos(m, g2);
                    uint32_t p1 = b10_lead_pos(m, g1);
                    float ddx = x_sub(m.f32(p1), m.f32(p2), true);
                    float ddz = x_sub(m.f32(p1 + 8), m.f32(p2 + 8), true);
                    uint32_t dd = fst(xr_add(m, xr_mul(m, ddx, ddx), xr_mul(m, ddz, ddz)));
                    if (q(rr2) > q(dd)) {
                        m.call(::game::exe::fn::other::BSP_AiGroup_Merge, g1, {g2});
                        m.call(::game::exe::fn::ai::function_A1D1D0, lst, {g10});
                    }
                }
            }
        }
        m.call(::game::exe::fn::other::fn_A1B130, it);
    }
    // ---- 8: spawn for the best record, then free everything
    uint32_t ret48 = m.local(8);
    float sum = q(qb(m.callf(::game::exe::fn::spawnManager::sumRequestValue, m.u32(::game::exe::var::units::spawnManager), {m.u32(m.u32(t + 0x1C) + 0x20)})));
    if (!(sum > 0.0f)) {
        uint32_t k = m.call(::game::exe::fn::ai::BSP_Ai_EffectiveGameModeIndex, 0);
        uint32_t f = fcopy(m.u32(::game::exe::var::data::data_F8A8BC + 4 * k));
        double cap = (double)q(qb(m.callf(::game::exe::fn::units::highestPoints, m.u32(m.u32(t + 0x1C) + 0x20))));
        uint32_t prod = fst(xm_mul(m, cap, q(f)));
        s2c = prod;
        double own = (double)q(qb(m.callf(::game::exe::fn::ai::BSP_AiPlanner_OwnedResourceSum, t)));
        uint32_t avail = fst(xr_sub(m, dq(prod), own));
        if (!(1.0f > q(avail))) {
            for (uint32_t i = 0, off = 0;; ++i, off += 0x34) {
                uint32_t first = m.u32(V + 4);
                if (!first || i >= (uint32_t)b10_cnt34(m, V)) break;
                uint32_t rec = first + off;
                uint32_t f30 = m.u32(rec + 0x30);
                if (!(a3::bitsf(f30) > m.f32(::game::exe::var::rdata::rdata_D7A218))) continue;
                uint32_t val = fcopy(f30);
                uint32_t use = q(val) > q(avail) ? avail : val;
                uint32_t s48 = m.local(8), s60 = m.local(8);
                uint32_t sr = m.call(::game::exe::fn::other::BSP_NativeString_Assign, s48, {::game::exe::var::text::defend});
                m.call(::game::exe::fn::other::BSP_NativeString_ConcatInt, sr, {s60, (uint32_t)m.u16(m.u32(rec) + 0x174)});
                b10_str_free(m, s48);
                uint32_t ent = m.u32(rec);
                if (!m.u8(ent + 0xC8)) m.call(::game::exe::fn::entity::refreshWorld, ent);
                m.call(::game::exe::fn::ai::BSP_AiPlanner_TrySpawnGroup, t, {ent + 0xFC, fcopy(use), rec + 0x20, s60, 1});
                b10_str_free(m, s60);
                break;
            }
        }
    }
    {
        uint32_t head = m.u32(A + 4);
        m.call(::game::exe::fn::other::fn_A230F0, A, {ret48, A, m.u32(head), A, head});
    }
    m.call(CRT_FREE_, 0, {m.u32(A + 4)});
    m.w32(A + 8, 0);
    m.w32(A + 4, 0);
    if (uint32_t f = m.u32(P + 4)) m.call(CRT_FREE_, 0, {f});
    m.w32(P + 4, 0); m.w32(P + 8, 0); m.w32(P + 12, 0);
    m.call(::game::exe::fn::other::fn_A16B60, F);
    if (uint32_t f = m.u32(V + 4)) {
        m.callr(::game::exe::fn::AI::fn_A23320, f, m.u32(V + 8), {V, s2c});
        m.call(CRT_FREE_, 0, {m.u32(V + 4)});
    }
    m.w32(V + 4, 0); m.w32(V + 8, 0); m.w32(V + 12, 0);
    m.call(::game::exe::fn::other::fn_4C4900, L);
    return 0;
}

// ------------------------------------------------------------------------------------------------ TargetWeight
// x87 helpers not in b9: st0 / st(i) (both registers), dword [mem] / st0 (fdivr), [mem] - st0 (fsubr), st0 * int
template <class M> inline double b10_xr_div(M& m, double a, double b) {
    float r; if (a3::x87_nan2((float)a, (float)b, r, false)) return r; return x87_reg(m, a / b);
}
template <class M> inline double b10_xm_divr(M& m, double a, float b) {
    float r; if (a3::x87_nan2((float)a, b, r, true)) return r; return x87_reg(m, (double)b / a);
}
template <class M> inline double b10_xm_subr(M& m, double a, float b) {
    float r; if (a3::x87_nan2((float)a, b, r, true)) return r; return x87_reg(m, (double)b - a);
}
template <class M> inline double b10_xi_mul(M& m, double a, int32_t i) { return a != a ? a : x87_reg(m, a * (double)i); }
// vtable +18h HasFlag(f) of an object (thiscall, 1 arg) -> AL
template <class M> inline uint8_t b10_flag(M& m, uint32_t o, uint32_t f) {
    return (uint8_t)m.call(m.u32(m.u32(o) + 0x18), o, {f});
}
// checked operator[] of the 14h-byte weight vector done inline: index < size, else _invalid_parameter
template <class M> inline void b10_vcheck20(M& m, uint32_t v, uint32_t i) {
    uint32_t f = m.u32(v + 4);
    if (!f || i >= (uint32_t)((int32_t)(m.u32(v + 8) - f) / 20)) m.call(CRT_INVPARAM, 0);
}

// 00A08460 BSP_Ai_TargetWeight: fastcall (ECX = attacker, EDX = weapon slot), stack (target, mode), RET 8 -> ST0.
// a[2] = EDX. Cache: static map F8A734 keyed {attacker, slot, target, mode} (find A03B90 / operator[] A079B0).
// Miss: 0 when attacker or target is null; ForcedTargetWeightLookup (A31DB0) wins when it answers. Else
// attacker flag F (vt+18h): one weight record per usable weapon (slot loadout list 9552E0 -> gun/bullet, by bullet
// type 0Ah/0Bh/0Dh/0Fh/12h/9 with tuning+50h ratios) and per enabled mount (+94h[+98h]) into a local vector of
// 14h-byte records {gun, bullet, -, kind tag E08Fxx, weight}; then sum ExpectedHitDamage (9FE200) *
// BulletTypeAccuracy (9FE270) * weight by kind. Otherwise sum over the mounts' ammo records the best
// damage * accuracy per mount (+ the stock term), clamp by tuning+50h+0Ch * target+48h, plus the type-1Ch bonus.
// Result = clamp(sum (x3 for flag F without 14h) / target+48h, 0, tuning+50h+0Ch), stored in the cache.
template <class M> uint32_t ai_targetweight_a08460(M& m, uint32_t att, const uint32_t* a) {
    const uint32_t tgt = a[0], mode = a[1], slot = a[2];
    const double K2 = m.f64(::game::exe::var::rdata::rdata_D7A280);
    uint32_t key = m.local(16);
    m.w32(key, att); m.w32(key + 4, slot); m.w32(key + 8, tgt); m.w32(key + 12, mode);
    uint32_t it = m.local(8);
    m.call(::game::exe::fn::ai::function_A03B90, ::game::exe::var::data::data_F8A734, {it, key});
    uint32_t head = m.u32(::game::exe::var::data::data_F8A738);
    if (m.u32(it) == 0 || m.u32(it) != ::game::exe::var::data::data_F8A734) m.call(CRT_INVPARAM, 0);
    if (m.u32(it + 4) != head) {
        if (m.u32(it) == 0) m.call(CRT_INVPARAM, 0);
        if (m.u32(it + 4) == m.u32(m.u32(it) + 4)) m.call(CRT_INVPARAM, 0);
        return fcopy(m.u32(m.u32(it + 4) + 0x1C));
    }
    if (!att || !tgt) return 0;
    uint32_t s94 = m.local(4);
    if (m.callr(::game::exe::fn::ai::BSP_Ai_ForcedTargetWeightLookup, att, slot, {tgt, mode, s94}) & 0xFF) {
        uint32_t p = m.call(::game::exe::fn::ai::function_A079B0, ::game::exe::var::data::data_F8A734, {key});
        m.w32(p, m.u32(s94));
        return fcopy(m.u32(s94));
    }
    const uint32_t T50 = m.call(TUNING, 0) + 0x50;
    m.call(m.u32(m.u32(att) + 0x1C), att);
    const uint32_t ttype = m.call(m.u32(m.u32(tgt) + 0x1C), tgt);
    const uint32_t s68 = m.u32(tgt + 0x48), s70 = m.u32(tgt + 0x4C);
    uint32_t s48 = s70;
    const uint8_t aF = b10_flag(m, att, 0xF);
    b10_flag(m, att, 6);
    const bool s1e = mode == 1;
    uint32_t s24 = 0;
    if (b10_flag(m, tgt, 6)) s48 = qb(m.callf(m.u32(m.u32(tgt) + 0x24), tgt));
    uint32_t V = m.local(16);
    m.w32(V + 4, 0); m.w32(V + 8, 0); m.w32(V + 12, 0);
    uint32_t n = 0;
    uint32_t L20 = m.local(4), L18 = m.local(4), L30 = m.local(4), L14 = m.local(4);
    uint32_t L6c = m.local(4), L84 = m.local(4), L74 = m.local(4), L7c = m.local(4), L88 = m.local(4), L80 = m.local(4);
    uint8_t s13 = 0, s12 = 0, s11 = 0, s2b = 0, s1f = 0;
    if (aF) {
        s13 = b10_flag(m, tgt, 0xF) ? 1 : 0;
        s12 = b10_flag(m, tgt, 8) ? 1 : 0;
        s11 = s1e ? 0 : 1;
        s2b = (int32_t)slot > 0 ? 1 : 0;
        if ((int32_t)slot > 0) {
            uint32_t rec = m.call(::game::exe::fn::rack::loadoutOf, att, {slot});
            uint32_t s20 = m.u32(::game::exe::var::rdata::rdata_CE4C04), gun0 = 0, bul = 0, s18 = 0;
            for (uint32_t nd = m.u32(rec + 4); nd; nd = m.u32(nd + 4)) {
                uint32_t ent = m.u32(nd + 8);
                uint32_t gun = m.callr(::game::exe::fn::gun::loadedClass, m.u32(ent + 4), 0);
                if (!gun || !b10_flag(m, gun, 0x25)) continue;
                uint32_t b = m.call(::game::exe::fn::weapons::BSP_Gun_CurrentBullet, gun);
                if (!bul) { bul = b; gun0 = gun; }
                uint32_t v = fcopy(m.u32(ent + 0xC));
                if (q(s20) > q(v)) s20 = v;
                s18 += m.u32(ent + 8);
            }
            uint32_t tag = 0;
            bool push = false;
            do {
                if (!bul) break;
                uint32_t typ = m.u32(bul + 8);
                double st = 0;
                int tail;                                         // 1: fstp s18, 2: s11 = 0, 3: Min(s20, s18) * T10, 4: st0
                auto stdf = [&](uint32_t o1, uint32_t o2) {       // X / (K2 * t + s20) -> s20; U / t on st0
                    uint32_t t = fcopy(m.u32(T50 + o1));
                    double X = (double)(int32_t)s18;
                    double k = xm_add(m, xr_mul(m, K2, q(t)), a3::bitsf(s20));
                    s20 = fst(b10_xr_div(m, X, k));
                    return b10_xm_divr(m, q(t), m.f32(T50 + o2));
                };
                if (typ == 0xA) {
                    if (!b10_flag(m, tgt, 6)) break;
                    if (!(m.f32(gun0 + 0xF4) > m.f32(::game::exe::var::rdata::rdata_D7A218)) && s12) break;
                    st = stdf(0x64, 0x68); tag = ::game::exe::var::ai::withValue; tail = 1;
                } else if (typ == 0xB) {
                    if (!s12) break;
                    st = stdf(0x70, 0x74); tag = ::game::exe::var::ai::captureAttack; tail = 1;
                } else if (typ == 0xD) {
                    if (s13 || s12) break;
                    double x = q(m.u32(T50 + 0x58));
                    s18 = fst(b10_xr_div(m, 1.0, x));
                    s20 = fst(xm_div(m, 1.0, a3::bitsf(s20)));
                    tag = ::game::exe::var::ai::withValue2; tail = 2;
                } else if (typ == 0xF) {
                    if (!b10_flag(m, tgt, 0x1C)) break;
                    uint32_t s3c = fst((double)(int32_t)s18);
                    double xk = x87_reg(m, (double)q(m.u32(T50 + 0x58)) * K2);
                    s11 = 0;
                    s20 = fst(b10_xr_div(m, q(s3c), xr_add(m, q(s20), xk)));
                    uint32_t s14 = fst(b10_xm_subr(m, xk, m.f32(T50 + 0x10)));
                    m.w32(L30, 0); m.w32(L14, s14);
                    double mx = q(qb(m.callrf(::game::exe::fn::other::BSP_Math_MaxFloatByRef, L30, L14, {})));
                    st = xm_add(m, xm_mul(m, mx, a3::bitsf(s20)), a3::bitsf(s3c));
                    tag = ::game::exe::var::ai::cmdBombDive; tail = 4;
                } else if (typ == 0x12) {
                    if (m.call(::game::exe::fn::ai::BSP_TargetState_FieldE0NotPositive, bul) & 0xFF) {
                        s2b = 0;
                        uint8_t f1 = (s13 && (m.call(::game::exe::fn::ai::BSP_Target_FlagE4SetOrGlobalF874FD, bul) & 0xFF)) ? 1 : 0;
                        uint8_t c = (uint8_t)m.call(::game::exe::fn::ai::BSP_Target_FlagE4ClearOrGlobalF874FD, bul);
                        uint8_t e = (c && !s13 && !s12) ? 1 : 0;
                        if (!(e | f1)) break;
                        s20 = fst(xm_div(m, (double)(int32_t)s18, a3::bitsf(s20)));
                        s11 = 1;
                        tag = ::game::exe::var::ai::withValue3;
                        s18 = s13 ? fst(xm_div(m, q(m.u32(T50 + 0x30)), m.f32(T50 + 0x28)))
                                  : fst(xm_div(m, q(m.u32(T50 + 0x3C)), m.f32(T50 + 0x34)));
                        tail = 3;
                    } else {
                        if (s13 || s12) break;
                        st = stdf(0x7C, 0x80); tag = ::game::exe::var::ai::withValue3; tail = 1;
                    }
                } else if (typ == 9) {
                    if (s13 || s12) break;
                    if (b10_flag(m, att, 0x10)) {
                        if (!b10_flag(m, tgt, 6)) break;
                        uint32_t t5c = fcopy(m.u32(T50 + 0x5C));
                        s11 = 0;
                        uint32_t i = m.call(::game::exe::fn::shared::Math_MinFloatToInt, s18, {t5c});
                        double y = xm_add(m, x87_reg(m, (double)q(m.u32(T50 + 0x58)) * K2), a3::bitsf(s20));
                        s20 = fst(b10_xr_div(m, (double)(int32_t)i, y));
                        st = xm_mul(m, q(m.u32(T50 + 0x10)), a3::bitsf(s20));
                        tag = ::game::exe::var::ai::cmdBombDive; tail = 4;
                    } else {
                        st = stdf(0x4C, 0x50); tag = ::game::exe::var::ai::cmdBomb; tail = 1;
                    }
                } else {
                    break;
                }
                if (tail == 1) { s18 = fst(st); tail = 2; }
                if (tail == 2) { s11 = 0; tail = 3; }
                if (tail == 3) {
                    m.w32(L20, s20); m.w32(L18, s18);
                    st = xm_mul(m, q(qb(m.callrf(::game::exe::fn::other::BSP_Math_MinFloatByRef, L20, L18, {}))), m.f32(T50 + 0x10));
                }
                s18 = fst(st);
                if (s1e && m.u32(bul + 8) != 0xF) break;
                push = true;
            } while (0);
            if (push) {
                m.call(::game::exe::fn::ai::function_A07A60, V, {1});
                m.w32(m.call(::game::exe::fn::shared::function_A001D0, V, {0}), gun0);
                m.w32(m.call(::game::exe::fn::shared::function_A001D0, V, {0}) + 4, bul);
                m.w32(m.call(::game::exe::fn::shared::function_A001D0, V, {0}) + 0x10, s18);
                m.w32(m.call(::game::exe::fn::shared::function_A001D0, V, {0}) + 0xC, tag);
                n = 1;
            }
        } else if (s12) {
            s11 = 0;
        } else if ((b10_flag(m, att, 0x17)) && !s13) {
            m.call(::game::exe::fn::ai::function_A07A60, V, {1});
            m.w32(m.call(::game::exe::fn::shared::function_A001D0, V, {0}), 0);
            m.w32(m.call(::game::exe::fn::shared::function_A001D0, V, {0}) + 4, 0);
            m.w32(m.call(::game::exe::fn::shared::function_A001D0, V, {0}) + 0x10, m.u32(::game::exe::var::rdata::rdata_D7A24C));
            m.w32(m.call(::game::exe::fn::shared::function_A001D0, V, {0}) + 0xC, ::game::exe::var::ai::withValue2);
            s11 = 0;
            n = 1;
        }
        // ---- A08B21: one record per enabled mount
        s12 = 0;
        s1f = 0;
        if (s11 && (int32_t)m.u32(att + 0x98) > 0) {
            const uint32_t s14 = n;
            uint32_t nb = n;
            for (int32_t i = 0; i < (int32_t)m.u32(att + 0x98); ++i) {
                uint32_t mt = m.u32(m.u32(att + 0x94) + 4 * (uint32_t)i);
                if (!mt || m.u32(mt + 0x38) == 0xFFFFFFFFu || m.u32(mt + 0x18) != 1) continue;
                uint32_t gun = m.u32(m.call(::game::exe::fn::ai::function_A03B00, mt + 0x1C));
                if (!gun || !b10_flag(m, gun, 0x20) || b10_flag(m, gun, 0x25)) continue;
                uint32_t md = m.call(::game::exe::fn::weapons::BSP_Gun_CurrentModeRecord, gun);
                if (!md || m.u32(md + 0x34) == 0) continue;
                if (m.u8(mt + 0xC)) {
                    if (s1f) nb = s14;
                    uint32_t nn = nb + 1;
                    s12 = 1;
                    m.call(::game::exe::fn::ai::function_A07A60, V, {nn});
                    m.w32(m.call(::game::exe::fn::shared::function_A001D0, V, {nb}), gun);
                    uint32_t b = m.u32(md + 0x34);
                    m.w32(m.call(::game::exe::fn::shared::function_A001D0, V, {nb}) + 4, b);
                    uint32_t e3 = m.call(::game::exe::fn::shared::function_A001D0, V, {nb});
                    m.w32(e3 + 0xC, s13 ? ::game::exe::var::ai::land : ::game::exe::var::script::setTurnsValue);
                    uint32_t o1 = s13 ? 0x28 : 0x34, o2 = s13 ? 0x2C : 0x38;
                    uint32_t s30 = fst(xm_mul(m, xm_div(m, q(m.u32(T50 + 0x10)), m.f32(T50 + o1)), m.f32(T50 + o2)));
                    s30 = fst(xm_div(m, q(s30), m.f32(md + 0x2C)));
                    m.w32(m.call(::game::exe::fn::shared::function_A001D0, V, {nb}) + 0x10, fcopy(s30));
                    nb = nn;
                } else {
                    if (m.u32(gun + 0x80) != 1) continue;
                    s1f = 1;
                    if (!s13 || s12) continue;
                    uint32_t nn = nb + 1;
                    m.call(::game::exe::fn::ai::function_A07A60, V, {nn});
                    m.w32(m.call(::game::exe::fn::shared::function_A001D0, V, {nb}), gun);
                    uint32_t b = m.u32(md + 0x34);
                    m.w32(m.call(::game::exe::fn::shared::function_A001D0, V, {nb}) + 4, b);
                    uint32_t s30 = fst(xm_mul(m, xm_div(m, q(m.u32(T50 + 0x10)), m.f32(T50 + 0x40)), m.f32(T50 + 0x44)));
                    s30 = fst(xm_div(m, q(s30), m.f32(md + 0x2C)));
                    m.w32(m.call(::game::exe::fn::shared::function_A001D0, V, {nb}) + 0x10, fcopy(s30));
                    m.w32(m.call(::game::exe::fn::shared::function_A001D0, V, {nb}) + 0xC, ::game::exe::var::ai::land);
                    nb = nn;
                }
            }
            n = nb;
        }
        // ---- A08D44: weighted damage of the records
        if (b10_flag(m, att, 0x14)) n = 0;
        for (uint32_t i = 0; (int32_t)i < (int32_t)n; ++i) {
            const uint32_t off = 20 * i;
            b10_vcheck20(m, V, i);
            const uint32_t tag = m.u32(m.u32(V + 4) + off + 0xC);
            b10_vcheck20(m, V, i);
            const uint32_t b = m.u32(m.u32(V + 4) + off + 4);
            double st;
            if (tag == ::game::exe::var::ai::withValue2) {
                uint32_t y = m.u32((b ? m.u32(b + 0xDC) : att) + 0x210);
                double dmg = q(qb(m.callf(::game::exe::fn::ai::BSP_Ai_ExpectedHitDamage, 0, {fcopy(m.u32(y + 0xB4)), fcopy(m.u32(y + 0xB8)), fcopy(s70),
                                                       fcopy(s68)})));
                uint32_t s14 = fst(dmg);
                b10_vcheck20(m, V, i);
                uint32_t e = m.u32(V + 4) + off;
                double acc = q(qb(m.callrf(::game::exe::fn::shared::Ai_BulletTypeAccuracyForTarget, att, y, {tgt})));
                s14 = fst(xm_mul(m, xm_mul(m, acc, m.f32(e + 0x10)), a3::bitsf(s14)));
                st = q(s14);
            } else if (tag == ::game::exe::var::ai::cmdBombDive && m.u32(b + 8) == 0xF) {
                uint32_t e = m.call(::game::exe::fn::shared::function_A001D0, V, {i});
                float v = q(m.u32(e + 0x10));
                uint32_t T = m.call(TUNING, 0);
                uint32_t s3c = fst(xm_mul(m, q(m.u32(T + 0x14C)), v));
                st = xm_mul(m, xm_mul(m, q(m.u32(b + (s1e ? 0xD8 : 0xFC))), a3::bitsf(s3c)), m.f32(b + 0xF8));
            } else if (tag == ::game::exe::var::ai::cmdBombDive || tag == ::game::exe::var::ai::cmdBomb || tag == ::game::exe::var::ai::withValue3) {
                uint32_t s2c = fcopy(m.u32(b + 0xB8));
                uint32_t s88 = m.u32(b + 0xB4), s80 = m.u32(b + 0xAC);
                uint32_t s3c = fcopy(m.u32(b + 0xB0));
                uint32_t s44 = q(s3c) > q(s2c) ? s3c : s2c;
                uint32_t s20 = q(s80) > q(s88) ? s80 : s88;
                double dmg = q(qb(m.callf(::game::exe::fn::ai::BSP_Ai_ExpectedHitDamage, 0, {fcopy(s20), fcopy(s44), fcopy(s70), fcopy(s68)})));
                uint32_t s14 = fst(dmg);
                b10_vcheck20(m, V, i);
                uint32_t e = m.u32(V + 4) + off;
                double acc = q(qb(m.callrf(::game::exe::fn::shared::Ai_BulletTypeAccuracyForTarget, att, b, {tgt})));
                s14 = fst(xm_mul(m, xm_mul(m, acc, m.f32(e + 0x10)), a3::bitsf(s14)));
                st = q(s14);
            } else if (tag == ::game::exe::var::ai::withValue || tag == ::game::exe::var::ai::captureAttack) {
                m.w32(L6c, m.u32(b + 0xB8)); m.w32(L84, m.u32(b + 0xB0));
                m.w32(L74, m.u32(b + 0xB4)); m.w32(L7c, m.u32(b + 0xAC));
                float acc = q(qb(m.callrf(::game::exe::fn::shared::Ai_BulletTypeAccuracyForTarget, att, b, {tgt})));
                double mx1 = q(qb(m.callrf(::game::exe::fn::other::BSP_Math_MaxFloatByRef, L84, L6c, {})));
                double mx2 = q(qb(m.callrf(::game::exe::fn::other::BSP_Math_MaxFloatByRef, L7c, L74, {})));
                double dmg = q(qb(m.callf(::game::exe::fn::ai::BSP_Ai_ExpectedHitDamage, 0, {fst(mx2), fst(mx1), fcopy(s48), fcopy(s68)})));
                uint32_t s14 = fst(dmg);
                uint32_t e = m.call(::game::exe::fn::shared::function_A001D0, V, {i});
                s14 = fst(xm_mul(m, xm_mul(m, q(m.u32(e + 0x10)), acc), a3::bitsf(s14)));
                st = q(s14);
            } else if (tag == ::game::exe::var::script::setTurnsValue || tag == ::game::exe::var::ai::land) {
                uint32_t s14 = fcopy(m.u32(b + 0xB0)), s30 = fcopy(m.u32(b + 0xAC));
                float acc = q(qb(m.callrf(::game::exe::fn::shared::Ai_BulletTypeAccuracyForTarget, att, b, {tgt})));
                double dmg = q(qb(m.callf(::game::exe::fn::ai::BSP_Ai_ExpectedHitDamage, 0, {fcopy(s30), fcopy(s14), fcopy(s70), fcopy(s68)})));
                s14 = fst(dmg);
                uint32_t e = m.call(::game::exe::fn::shared::function_A001D0, V, {i});
                uint32_t s2c = fst(xm_mul(m, xm_mul(m, q(m.u32(e + 0x10)), acc), a3::bitsf(s14)));
                if (s2b) s2c = fst(xm_mul(m, q(m.u32(T50 + 8)), a3::bitsf(s2c)));
                st = q(s2c);
            } else {
                continue;
            }
            s24 = fst(xm_add(m, st, a3::bitsf(s24)));
        }
    } else {
        // ---- A09228: attacker without flag F
        uint8_t bl = b10_flag(m, att, 0xC) ? 1 : 0;
        if (bl) bl = m.u8(att + 0x809) == 0 ? 1 : 0;
        if (!s1e) {
            s2b = (b10_flag(m, tgt, 0xF) || b10_flag(m, tgt, 0xE) || b10_flag(m, tgt, 0xC)) ? 1 : 0;
            s13 = b10_flag(m, tgt, 0xF) ? 1 : 0;
            s11 = (!b10_flag(m, tgt, 0xF) || b10_flag(m, tgt, 8)) ? 1 : 0;
            s1f = (b10_flag(m, tgt, 6) && !b10_flag(m, tgt, 8)) ? 1 : 0;
            s12 = b10_flag(m, tgt, 8) ? 1 : 0;
        }
        uint32_t s44 = 0;
        for (int32_t i = 0; i < (int32_t)m.u32(att + 0x98); ++i) {
            uint32_t mt = m.u32(m.u32(att + 0x94) + 4 * (uint32_t)i);
            if (!mt || m.u32(mt + 0x38) == 0xFFFFFFFFu || m.u32(mt + 0x18) != 1) continue;
            uint32_t gun = m.u32(m.call(::game::exe::fn::ai::function_A03B00, mt + 0x1C));
            if (!gun || !b10_flag(m, gun, 0x20) || b10_flag(m, gun, 0x25)) continue;
            uint32_t s20 = 0;
            for (int32_t j = 0; j < (int32_t)m.u32(gun + 0x78); ++j) {
                uint32_t rec = m.u32(gun + 0x74) + 0x48 * (uint32_t)j;
                uint32_t b = m.u32(rec + 0x34);
                uint32_t typ = m.u32(b + 8);
                uint8_t ok;
                if (typ == 0xA) ok = s1f;
                else if (typ == 4 || typ == 5 || typ == 6 || typ == 7 || typ == 0x12) ok = s11;
                else if (typ == 1 || typ == 2 || typ == 3) ok = s2b;
                else if (typ == 0xB) ok = s12;
                else if (typ == 0x10) ok = s13;
                else continue;
                if (!ok) continue;
                uint32_t s2c = typ == 0xA ? s48 : s70;
                m.w32(L88, m.u32(b + 0xB4)); m.w32(L80, m.u32(b + 0xAC));
                uint32_t s8c = qb(m.callrf(::game::exe::fn::other::BSP_Math_MaxFloatByRef, L80, L88, {}));
                m.w32(L7c, m.u32(b + 0xB8)); m.w32(L74, m.u32(b + 0xB0));
                uint32_t s6c = qb(m.callrf(::game::exe::fn::other::BSP_Math_MaxFloatByRef, L74, L7c, {}));
                if (q(s2c) > q(s6c)) continue;
                uint32_t s3c = qb(m.callrf(::game::exe::fn::shared::Ai_BulletTypeAccuracyForTarget, att, b, {tgt}));
                if (0.0f >= q(s3c)) continue;
                int32_t mc = (int32_t)m.call(::game::exe::fn::weapons::BSP_GunClass_MuzzleCount, gun);
                uint32_t s84 = m.u32(rec + 0x2C);
                uint32_t s98 = a3::bitsf(s84) > m.f32(::game::exe::var::rdata::rdata_D7A218)
                                   ? fst(xm_div(m, q(m.u32(T50 + 0x10)), a3::bitsf(s84))) : a3::fbits(1.0f);
                uint32_t s78 = fst(b10_xi_mul(m, xm_mul(m, q(s98), a3::bitsf(s3c)), mc));
                double dmg = q(qb(m.callf(::game::exe::fn::ai::BSP_Ai_ExpectedHitDamage, 0, {fcopy(s8c), fcopy(s6c), fcopy(s2c), fcopy(s68)})));
                s6c = fst(xr_mul(m, dmg, q(s78)));
                if (q(s6c) > q(s20)) s20 = s6c;
                s44 = fst(xm_add(m, xm_mul(m, q(s78), m.f32(b + 0xBC)), a3::bitsf(s44)));
            }
            s24 = fst(xm_add(m, q(s20), a3::bitsf(s24)));
        }
        uint32_t t10 = fcopy(m.u32(T50 + 0x10));
        uint32_t s14 = q(s44) > q(t10) ? t10 : s44;
        uint32_t gs = m.call(::game::exe::fn::settings::get, 0);
        s24 = fst(xm_add(m, xm_mul(m, q(m.u32(gs + 0x3B0)), a3::bitsf(s14)), a3::bitsf(s24)));
        uint32_t c = fcopy(m.u32(T50 + 0xC));
        double h = q(s68);
        if (b10_xr_div(m, q(s24), h) > (double)q(c)) s24 = fst(xr_mul(m, q(c), h));
        if (ttype == 0x1C && b10_flag(m, att, 6)) {
            uint32_t x48 = 0, ec = 0;
            if (bl) {
                x48 = m.u32(::game::exe::var::rdata::rdata_D7A24C);
                ec = att;
            } else {
                if (uint32_t p = m.u32(att + 0x78C)) {
                    double d = xm_div(m, (double)(int32_t)m.u32(att + 0x794), m.f32(T50 + 0x10));
                    double r = b10_xr_div(m, (double)(int32_t)m.u32(att + 0x790), d);
                    x48 = fst(xm_mul(m, r, m.f32(T50 + 0x18)));
                    ec = p;
                }
                if (att != ec)
                    s24 = fst(xm_add(m, xm_mul(m, xm_mul(m, q(m.u32(att + 0x804)), m.f32(T50 + 0x10)), m.f32(T50 + 0x1C)),
                                     a3::bitsf(s24)));
            }
            if (ec) {
                double x = q(x48);
                if (!s1e) {
                    uint32_t s60 = fst((double)(int32_t)m.u32(ec + 0x80C));
                    if (q(s60) > q(s70)) {
                        double d = xr_mul(m, xr_sub(m, q(s60), q(s70)), x);
                        d = xm_mul(m, xm_mul(m, d, m.f32(T50 + 0x10)), m.f32(T50 + 0x24));
                        s24 = fst(xm_add(m, d, a3::bitsf(s24)));
                    }
                }
                double y = b10_xi_mul(m, x, (int32_t)m.u32(ec + 0x810));
                y = xm_mul(m, xm_mul(m, y, m.f32(T50 + 0x10)), m.f32(T50 + 0x20));
                s24 = fst(xm_add(m, y, a3::bitsf(s24)));
            }
        }
    }
    // ---- A09737: result, cache
    uint32_t res = 0;
    if (a3::bitsf(s24) > 0.0f) {
        if (b10_flag(m, att, 0xF) && !b10_flag(m, att, 0x14)) s24 = fst(x87_reg(m, (double)q(s24) * m.f64(::game::exe::var::rdata::rdata_D7A2B0)));
        uint32_t s60 = m.u32(T50 + 0xC);
        uint32_t s14 = fst(xm_div(m, q(s24), a3::bitsf(s68)));
        if (0.0f > q(s14)) res = 0;
        else if (q(s14) > q(s60)) res = s60;
        else res = s14;
    }
    uint32_t p = m.call(::game::exe::fn::ai::function_A079B0, ::game::exe::var::data::data_F8A734, {key});
    m.w32(p, res);
    if (uint32_t f = m.u32(V + 4)) m.call(CRT_FREE_, 0, {f});
    return fcopy(res);
}

}  // namespace aip
