// port_ai_1211 (claude3, 11/12/2026): AI cluster ports, batch 1 (planner think, attack command, formation, scheduler).
// Every function is translated from the bsp_vanilla.exe machine code (capstone listings in
// MOD\agents\claude3\port_ai_1211\work\asm\<VA>.asm). Same template style as ..\a3_tasks: f<M>(M& m, ecx, a[])
// where a[] = stack args then entry register args (order given in HOOK_NOTES.md). M = ReplayMem (harness),
// GameMem (x86 hook) or a native adapter. Calls keep the exe's ECX and argument order so the harness can compare them.
// CHƯA THỬ trong game.
#pragma once
#include "../a3_tasks/a3mem.h"

namespace aip {
using a3::x87_pass;

// helper: 16-bit write through byte writes (adapter has w8/w32 only)
template <class M> inline void w16(M& m, uint32_t a, uint16_t v) { m.w8(a, (uint8_t)v); m.w8(a + 1, (uint8_t)(v >> 8)); }

// x87 register result at the thread precision with the 80-bit exponent range (lượt 2): under PC24 a result below
// FLT_MIN keeps 24 mantissa bits (no denormal step); the later fstp dword rounds a second time. m.r() alone rounds
// straight to a float denormal (1-ULP miss seen in 70EFD0). PC53 is detected through m.r (adapter-neutral).
template <class M> inline double x87_reg(M& m, double v) {
    bool pc24 = m.r(1.0 + 1e-10) == 1.0;
    if (pc24 && v == v && v != 0.0 && std::fabs(v) < 1.1754943508222875e-38) {
        const double S = 18446744073709551616.0;   // 2^64: exact scaling
        return (double)(float)(v * S) / S;
    }
    return m.r(v);
}

// IAT slots used by the scheduler (kernel32)
static const uint32_t IAT_ENTERCS = ::game::exe::var::imports::enterCriticalSection, IAT_RELSEM = ::game::exe::var::import::kernel32_ReleaseSemaphore, IAT_LEAVECS = ::game::exe::var::imports::leaveCriticalSection, IAT_WAIT = ::game::exe::var::import::kernel32_WaitForSingleObject;
static const uint32_t CRT_NEW = ::game::exe::fn::memory::takeBytes, CRT_FREE_C33 = ::game::exe::fn::crt::free, CRT_INVPARAM = ::game::exe::fn::crt::invalidParameter;

// 00C33140 Dyn_TaskScheduler_RunBatchAndWait: custom conv (esi = scheduler, eax = task**), stack n, RET 4.
// a[0] = n, a[1] = eax (tasks), a[2] = esi (scheduler). Appends n tasks to the pending vector (+0Ch data, +10h size,
// +14h cap; grows to exactly size+n), tags each task (+4) with the first free completion slot k (+30h + 4k == 0),
// releases the work semaphore (+350h) n times, stores n in slot k, leaves the lock, waits on event +1C0h + 4k.
template <class M> uint32_t sch_runbatch_c33140(M& m, uint32_t ecx, const uint32_t* a) {
    uint32_t n = a[0], tasks = a[1], s = a[2];
    m.call(m.u32(IAT_ENTERCS), ecx, {s + 0x18});
    uint32_t old = m.u32(s + 0x10);
    uint32_t want = old + n;
    uint32_t c = 0;                                      // ECX as the exe leaves it (0 = clobbered by a callee)
    if (want > old) {
        if (want > m.u32(s + 0x14)) {
            m.w32(s + 0x14, want);
            uint32_t nb = m.call(CRT_NEW, 0, {want * 4});
            uint32_t i = 0;
            if (m.u32(s + 0x10) > 0) {
                c = nb;
                do {
                    if (c) m.w32(c, m.u32(m.u32(s + 0xC) + i * 4));
                    ++i; c += 4;
                } while (i < m.u32(s + 0x10));
            }
            uint32_t ob = m.u32(s + 0xC);
            if (ob) { m.call(CRT_FREE_C33, c, {ob}); c = 0; }
            m.w32(s + 0xC, nb);
        }
        for (uint32_t i = m.u32(s + 0x10); i < want; ++i) {
            c = m.u32(s + 0xC) + i * 4;
            if (c) m.w32(c, 0);
        }
    }
    m.w32(s + 0x10, want);
    uint32_t dst = m.u32(s + 0xC) + old * 4;
    uint32_t k = 0;
    c = s + 0x30;
    while (m.u32(c) != 0) { c += 4; ++k; }
    if ((int32_t)n > 0) {
        for (uint32_t i = 0; i < n; ++i) {
            uint32_t t = m.u32(tasks + 4 * i);
            m.w32(t + 4, k);
            m.w32(dst, m.u32(tasks + 4 * i));
            dst += 4;
        }
        c = 0;
    }
    m.call(m.u32(IAT_RELSEM), c, {m.u32(s + 0x350), n, 0});
    m.w32(s + k * 4 + 0x30, n);
    m.call(m.u32(IAT_LEAVECS), 0, {s + 0x18});
    uint32_t ev = m.u32(s + k * 4 + 0x1C0);
    return m.call(m.u32(IAT_WAIT), ev, {ev, 0xFFFFFFFFu});
}

// 00A265F0 BSP_AiPlanner_CompetitiveThink: thiscall(planner), RET 0.
template <class M> uint32_t aip_competitive_a265f0(M& m, uint32_t t, const uint32_t*) {
    if (m.u32(t + 0x28) == 0) {
        uint32_t str = m.local(8);                       // NativeString {len, buf}
        m.call(::game::exe::fn::other::BSP_NativeString_Assign, str, {::game::exe::var::text::competitive});
        m.call(::game::exe::fn::ai::BSP_AiPlanner_QuickSpawn, t, {str, 0, 1, 0xFFFFFFFFu});   // QuickSpawn(name, 0, 1, -1)
        uint32_t buf = m.u32(str + 4);
        uint32_t c = 0;
        if (buf) {
            uint32_t len1 = m.u32(str) + 1;
            uint32_t pool = m.call(::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, len1);      // singleton getter (args below are for ReturnBlock)
            m.call(::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {buf, len1, 1});
        }
        (void)c;
        m.call(::game::exe::fn::other::BSP_AiParty_ScheduleThinkWithin, m.u32(::game::exe::var::ai::whoseValue), {x87_pass(m.u32(::game::exe::var::rdata::rdata_CE3800))});
        return 0;
    }
    uint32_t head = m.u32(t + 0x24);
    uint32_t first = m.u32(head);
    if (first == head) m.call(CRT_INVPARAM, head);
    m.call(::game::exe::fn::aiPlanner::chooseAttackTarget, t, {m.u32(first + 8), 0x3F800000u, 0});   // ChooseAttackTarget(group, 1.0f, 0)
    return 0;
}

// 00A1CF90 BSP_AiPlanner_AttackThink: thiscall(planner), RET 0. Weight = table F8A8D0[mode*7] (28-byte rows).
template <class M> uint32_t aip_attackthink_a1cf90(M& m, uint32_t t, const uint32_t*) {
    uint32_t mode = m.u32(m.u32(t + 0x1C) + 0x20);
    uint32_t w = m.u32(::game::exe::var::data::data_F8A8D0 + mode * 28);
    uint32_t lst = t + 0x20;
    uint32_t it = m.u32(m.u32(t + 0x24));
    uint32_t c = mode * 7;                               // ECX left by lea/sub (row index)
    for (;;) {
        uint32_t end = m.u32(lst + 4);
        if (lst == 0) m.call(CRT_INVPARAM, c);
        if (it == end) break;
        if (it == m.u32(lst + 4)) m.call(CRT_INVPARAM, c);
        m.call(::game::exe::fn::aiPlanner::chooseAttackTarget, t, {m.u32(it + 8), x87_pass(w), 0});
        c = 0;
        if (it == m.u32(lst + 4)) m.call(CRT_INVPARAM, 0);
        it = m.u32(it);
    }
    return 0;
}

// 00A1D1A0 BSP_AiPlanner_CompetitiveNeedsReplan: thiscall, returns AL. Clears the replan flag +2Ch.
template <class M> uint32_t aip_needsreplan_a1d1a0(M& m, uint32_t t, const uint32_t*) {
    uint8_t flag = m.u8(t + 0x2C);
    m.w8(t + 0x2C, 0);
    if (m.u32(t + 0x28) == 0) return flag;
    uint32_t head = m.u32(t + 0x24);
    uint32_t first = m.u32(head);
    if (first == head) m.call(CRT_INVPARAM, t);
    if ((uint8_t)m.call(::game::exe::fn::other::BSP_AiGroup_CommandIsEngaged, m.u32(first + 8)) == 0) return 1;   // group no longer engaged
    return flag;
}


// 00A01230 BSP_Ai_NetDangerAtPoint: fastcall(ecx = point, edx = side) -> ST0 (float) = cost(edx) - cost(edx == 0).
// a[0] = edx. Callee 00A010F0 BSP_Ai_DangerCostAtPoint is fastcall(ecx, edx) -> ST0.
template <class M> uint32_t ai_netdanger_a01230(M& m, uint32_t ecx, const uint32_t* a) {
    uint32_t side = a[0];
    float c1 = m.callrf(::game::exe::fn::ai::BSP_Ai_DangerCostAtPoint, ecx, side, {});
    float c2 = m.callrf(::game::exe::fn::ai::BSP_Ai_DangerCostAtPoint, ecx, side == 0 ? 1u : 0u, {});
    float r;
    if (!a3::x87_nan2(c2, c1, r, false)) r = (float)((double)c1 - (double)c2);
    return a3::fbits(r);
}

// 00A00020 BSP_Ai_EntityRecordConstruct: thiscall(rec, entity, w10, f14, w1C, f18, b0C, vec2*), RET 1Ch, returns rec.
// A negative f18 means "random": uniform(tuning+50h, tuning+54h) via 00BD2F10.
template <class M> uint32_t ai_recordctor_a00020(M& m, uint32_t t, const uint32_t* a) {
    uint32_t xy = a[6];
    m.w32(t, a[0]);
    m.w32(t + 4, x87_pass(m.u32(xy)));
    m.w32(t + 8, x87_pass(m.u32(xy + 4)));
    m.w32(t + 0x14, a[2]);
    m.w8(t + 0xC, (uint8_t)a[5]);
    m.w32(t + 0x10, a[1]);
    m.w32(t + 0x1C, a[3]);
    float f18 = a3::bitsf(a[4]);
    if (0.0f > f18) {
        uint32_t tu1 = m.call(::game::exe::fn::ai::activeModeTuning, (t & 0xFFFFFF00u) | (a[5] & 0xFF));
        uint32_t hi = x87_pass(m.u32(tu1 + 0x54));
        uint32_t tu2 = m.call(::game::exe::fn::ai::activeModeTuning, 0);
        uint32_t lo = x87_pass(m.u32(tu2 + 0x50));
        float v = m.callf(::game::exe::fn::random::between, 1, {lo, hi});
        m.w32(t + 0x18, x87_pass(a3::fbits(v)));
    } else {
        m.w32(t + 0x18, a[4]);
    }
    return t;
}

// 007788D0 BSP_Unit_FormationLeader: thiscall -> formation (+284h) ? formation+14h : 0
template <class M> uint32_t unit_formleader_7788d0(M& m, uint32_t t, const uint32_t*) {
    uint32_t f = m.u32(t + 0x284);
    return f ? m.u32(f + 0x14) : 0;
}
// 007788B0 BSP_Unit_IsFormationFollower: thiscall -> AL = formation && leader != this
template <class M> uint32_t unit_isfollower_7788b0(M& m, uint32_t t, const uint32_t*) {
    uint32_t f = m.u32(t + 0x284);
    return f ? (m.u32(f + 0x14) != t ? 1u : 0u) : 0u;
}

// 00A24870 BSP_AiPlanner_CollectThreatRecordsNear: thiscall(planner, entity, vector<Rec32>*), RET 8.
// Query {vtbl D22CC0, pos xyz, r^2} with r = tuning+1A4h; empty result -> push the entity's own record.
template <class M> uint32_t aip_threatsnear_a24870(M& m, uint32_t t, const uint32_t* a) {
    uint32_t e = a[0], vec = a[1];
    uint32_t c = t;                                      // ECX: planner, or clobbered by the pose refresh
    if (m.u8(e + 0xC8) == 0) { m.call(::game::exe::fn::entity::refreshWorld, e); c = 0; }
    uint32_t tu = m.call(::game::exe::fn::ai::activeModeTuning, c);
    float r = a3::bitsf(x87_pass(m.u32(tu + 0x1A4)));
    uint32_t q = m.local(20);
    m.w32(q + 4, m.u32(e + 0xFC));
    m.w32(q + 8, m.u32(e + 0x100));
    m.w32(q + 16, a3::fbits((float)((double)r * (double)r)));
    m.w32(q, ::game::exe::var::rdata::rdata_D22CC0);
    m.w32(q + 12, m.u32(e + 0x104));
    m.callr(::game::exe::fn::ai::BSP_Ai_CollectTeamEntityRecords, m.u32(t + 0x34), vec, {q, 0});
    uint32_t b = m.u32(vec + 4);
    if (b == 0 || ((int32_t)(m.u32(vec + 8) - b) >> 5) == 0) {
        uint32_t rec = m.local(32);
        uint32_t p = m.callr(::game::exe::fn::ai::BSP_Ai_EntityRecordBuild, rec, e, {1});
        m.call(::game::exe::fn::other::fn_A078F0, vec, {p});
    }
    return 0;
}

// 007EEC00 BSP_Unit_AttackCommandAppliesWithLoadout: thiscall(unit, cmd, target, b, out*), RET 10h -> AL.
template <class M> uint32_t unit_atkapplies_lo_7eec00(M& m, uint32_t t, const uint32_t* a) {
    uint32_t lo = (m.u8(t + 0x369) && m.u8(::game::exe::var::ai::squadronsStayValue)) ? 1u : 0u;
    if ((uint8_t)m.call(::game::exe::fn::unit::attackCommandApplies, t, {a[0], a[1], a[2], lo})) { m.w32(a[3], a[0]); return 1; }
    return 0;
}

// 007EEC50 BSP_Unit_ChooseAttackCommand: thiscall(unit, target, allowPrimary, allowFallback), RET 0Ch -> command*.
// Order of the exe's command table: E08F28, E08F30, E08F20, E08F18, E08F48, E08F50, E08F38; fallback E08F58, E08F40.
template <class M> uint32_t unit_chooseatk_7eec50(M& m, uint32_t t, const uint32_t* a) {
    if (m.u32(t + 0x3D0) == 0) return ::game::exe::var::ai::moveOrder;
    uint32_t e = a[0];
    if (e == 0) return 0;
    uint32_t side = m.u32(e + 0x54);
    if (m.u32(t + 0x54) == side || side == 2) {
        if ((uint8_t)m.call(m.u32(m.u32(e) + 0x5C), e, {0x1C}) == 0) return 0;
        if (m.u32(e + 0x54) == m.u32(t + 0x54)) return 0;
    }
    uint8_t surf = (uint8_t)m.call(::game::exe::fn::entity::isSurfaceTargetThunk, e);
    uint32_t ebp = (t & 0xFFFFFF00u) | surf;          // dword of the pushed ECX slot whose low byte got AL
    uint32_t out = m.local(4);
    m.w32(out, 0);
    uint32_t r;
    if ((uint8_t)m.call(::game::exe::fn::planes::isFlyingTarget, e)) {
        r = 0;
    } else {
        static constexpr uint32_t CMDS[7] = {::game::exe::var::ai::cmdBombDive, ::game::exe::var::ai::cmdBombKamikaze, ::game::exe::var::ai::cmdBomb, ::game::exe::var::ai::withValue, ::game::exe::var::ai::withValue3, ::game::exe::var::ai::withValue2, ::game::exe::var::ai::captureAttack};
        for (uint32_t c : CMDS)
            if ((uint8_t)m.call(::game::exe::fn::ai::BSP_Unit_AttackCommandAppliesWithLoadout, t, {c, e, ebp, out})) break;
        r = m.u32(out);
    }
    if ((uint8_t)a[1] && r) return r;
    uint32_t out2 = m.local(4);
    m.w32(out2, 0);
    if (!(uint8_t)m.call(::game::exe::fn::ai::BSP_Unit_AttackCommandAppliesWithLoadout, t, {::game::exe::var::ai::land, e, ebp, out2})) m.call(::game::exe::fn::ai::BSP_Unit_AttackCommandAppliesWithLoadout, t, {::game::exe::var::script::setTurnsValue, e, ebp, out2});
    if ((uint8_t)a[2] && m.u32(out2)) return m.u32(out2);
    return 0;
}

// 00A1A6D0 BSP_AiPlanner_OrderDefendGroup: stdcall(group, entity), RET 8.
template <class M> uint32_t aip_orderdefend_a1a6d0(M& m, uint32_t, const uint32_t* a) {
    uint32_t g = a[0], e = a[1];
    if ((uint8_t)m.call(::game::exe::fn::other::BSP_AiGroup_HasGroupableCombatant, g)) {
        if (m.u8(e + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, e);
        m.call(::game::exe::fn::other::BSP_AiGroup_OrderPatrolTo, g, {e + 0xFC});
    } else {
        m.call(::game::exe::fn::other::BSP_AiGroup_IssueDefendPosition, g);
    }
    return 0;
}

// 0077C880 BSP_UnitGroup_BroadcastFormation: thiscall(group, msg), RET 4.
template <class M> uint32_t grp_bcastform_77c880(M& m, uint32_t t, const uint32_t* a) {
    uint32_t msg = a[0];
    if (m.u32(m.u32(::game::exe::var::theGame) + 0x1FE4) != 2) { m.call(::game::exe::fn::unit::sendToOthers, t, {msg, 0}); return 0; }
    w16(m, msg + 0x18, m.u16(t + 0x174));
    m.tail(::game::exe::fn::planes::sendBySecondWay, m.u32(::game::exe::var::theGame) + 0x1EF0, {msg});
    return 0;
}

// 009F52F0 BSP_AutoTarget_SwitchAllowed: stdcall(float cur, float cand) -> EAX = cand * k > cur (k = double CE3D40).
template <class M> uint32_t at_switchallowed_9f52f0(M& m, uint32_t, const uint32_t* a) {
    double cur = a3::bitsf(a[0]);
    double v = m.r((double)a3::bitsf(a[1]) * m.f64(::game::exe::var::rdata::rdata_CE3D40));
    return v > cur ? 1u : 0u;
}

// 00A1A7A0 BSP_AiPlanner_FindContestedCapturePoint: thiscall(planner, group), RET 4 -> capture point entity or 0.
// Walks the session's capture-point list (E188A8 -> +19CCh -> +16Ch) skipping points of the planner's side (+30h).
template <class M> uint32_t aip_contested_a1a7a0(M& m, uint32_t t, const uint32_t* a) {
    uint32_t g = a[0];
    for (uint32_t n = m.u32(m.u32(m.u32(::game::exe::var::theGame) + 0x19CC) + 0x16C); n; n = m.u32(n + 4)) {
        uint32_t p = m.u32(n + 8);
        if (m.u32(p + 0x54) == m.u32(t + 0x30)) continue;
        if ((uint8_t)m.call(::game::exe::fn::ai::BSP_AiGroup_IsAttackingTarget, g, {m.u32(p + 0x16C)})) return p;
        if (m.u8(p + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, p);
        if ((uint8_t)m.call(::game::exe::fn::other::BSP_AiGroup_IsMovingTo, g, {p + 0xFC})) return p;
        if (m.u8(p + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, p);
        if ((uint8_t)m.call(::game::exe::fn::other::BSP_AiGroup_IsPatrollingTo, g, {p + 0xFC})) return p;
        if (m.u8(p + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, p);
        if ((uint8_t)m.call(::game::exe::fn::other::BSP_AiGroup_IsRegroupingTo, g, {p + 0xFC})) return p;
    }
    return 0;
}
}  // namespace aip
