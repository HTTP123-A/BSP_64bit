// port_ai_1211 (claude3, 11/12/2026): AI cluster ports, batch 6 (small target / command helpers, retreat arm).
// Translated from bsp_vanilla.exe machine code (work\asm\<VA>.asm). CHƯA THỬ trong game.
#pragma once
#include "ports_ai_b5.h"

namespace aip {

// st0 (register) op dword [mem] at the current precision, x87 NaN-pair rule for memory operands
template <class M> inline double rm_mul(M& m, double a, float b) {
    if (a != a && b != b) { float r; a3::x87_nan2((float)a, b, r, true); return r; }
    return m.r(a * (double)b);
}

// 00922B10 BSP_Entity_IsAirborneTarget: thiscall -> EAX (1 when kind 0Fh or 18h)
template <class M> uint32_t ent_isairborne_922b10(M& m, uint32_t e, const uint32_t*) {
    if (!e || m.u8(e + 0x5D)) return 0;
    if ((uint8_t)m.call(m.u32(m.u32(e) + 0x5C), e, {0xF})) return 1;
    if ((uint8_t)m.call(m.u32(m.u32(e) + 0x5C), e, {0x18})) return 1;
    return 0;
}

// 00927880 BSP_ControlledTarget: thiscall -> EAX = vt+114h() ? that->vt+18h() (tail jump) : 0
template <class M> uint32_t ctl_target_927880(M& m, uint32_t t, const uint32_t*) {
    uint32_t r = m.call(m.u32(m.u32(t) + 0x114), t);
    if (!r) return 0;
    return m.tail(m.u32(m.u32(r) + 0x18), r);
}

// 006D1FF0 BSP_Unit_StampAttackTimes: thiscall(unit, attacker, unused), RET 8.
template <class M> uint32_t unit_stampatk_6d1ff0(M& m, uint32_t u, const uint32_t* a) {
    m.w32(u + 0x700, m.u32(::game::exe::var::gameTime));
    if (a[0]) {
        uint32_t k = m.u32(m.u32(a[0] + 0x354) + 0x80);
        if (k == 2 || k == 3 || k == 4 || k == 6) m.w32(u + 0x708, x87_pass(m.u32(u + 0x700)));
    }
    return 0;
}

// 0099B710 BSP_BotTask_AttackAuthorised: AL = 1
template <class M> uint32_t bot_atkauth_99b710(M&, uint32_t, const uint32_t*) { return 1; }

// 009BDED0 BSP_BotApproachMoveTo_SetObservedTarget: thiscall(approach, target), RET 4 (observer pair at +18h)
template <class M> uint32_t bot_setobserved_9bded0(M& m, uint32_t t, const uint32_t* a) {
    uint32_t o = a[0], c = m.u32(t + 0x2C);
    if (o == c) return 0;
    if (c) m.callr(::game::exe::fn::entity::watchEnds, c, t + 0x18, {});
    m.w32(t + 0x2C, o);
    if (o) m.callr(::game::exe::fn::entity::watch, o, t + 0x18, {});
    return 0;
}

// 009F7910 BSP_AutoTargetSelector_Update: thiscall(selector, float dt), RET 4.
template <class M> uint32_t at_selupdate_9f7910(M& m, uint32_t s, const uint32_t* a) {
    uint32_t c = m.u32(s + 4);
    if ((uint8_t)m.call(m.u32(m.u32(c) + 4), c)) { m.call(::game::exe::fn::autoTargetSelector::pickBestReconTarget, s, {x87_pass(a[0])}); return 0; }
    m.w32(s + 8, 0);
    return 0;
}

// 00A15490 BSP_AiCommand_CloseAttack_Tick: thiscall(command), RET 0 (ends with a tail jump to 00A11AF0).
template <class M> uint32_t aic_closeatk_tick_a15490(M& m, uint32_t t, const uint32_t*) {
    uint32_t g = m.u32(t + 0x1C);
    uint32_t c = t;
    uint32_t pos = group_lead_pos(m, g, c, false);
    m.call(::game::exe::fn::aiCommand::closeAttackTargetPass, t, {x87_pass(m.u32(::game::exe::var::rdata::rdata_CE380C)), pos, g, 1});
    m.call(::game::exe::fn::planes::BSP_AiCommand_TransportLandingApproach, t, {m.u32(t + 0x1C)});
    m.tail(::game::exe::fn::weapons::BSP_AiCommand_CloseAttackEnableShipTorpedoes, t);
    return 0;
}

// 00A12E30 BSP_AiCommand_CloseAttack_CloneForGroup: thiscall(command, group), RET 4 -> new command (vtbl D22C44/D22C2C)
template <class M> uint32_t aic_closeatk_clone_a12e30(M& m, uint32_t t, const uint32_t* a) {
    uint32_t p = m.call(::game::exe::fn::crt::newMemory, t, {0x20});
    if (!p) return 0;
    m.call(::game::exe::fn::ai::BSP_AiCommandAttack_ConstructBase, p, {a[0], m.u32(t + 0x1C)});
    m.w32(p, ::game::exe::vtable::CloseAttack);
    m.w32(p + 8, ::game::exe::vtable::CloseAttackObserver);
    return p;
}

// 007B5350 BSP_BotApproachTargetRef_SetProjTimeClamped: thiscall(ref, float t), RET 4. +44h = clamp(t, 0, K CE7630)
// (above K: the float at CE38C8; negative: 0; NaN kept).
template <class M> uint32_t bot_setprojtime_7b5350(M& m, uint32_t t, const uint32_t* a) {
    float x = a3::bitsf(a[0]);
    if (0.0f > x) { m.w32(t + 0x44, 0); return 0; }
    if ((double)x > m.f64(::game::exe::var::rdata::rdata_CE7630)) { m.w32(t + 0x44, m.u32(::game::exe::var::rdata::rdata_CE38C8)); return 0; }
    m.w32(t + 0x44, a[0]);
    return 0;
}

// 009F7FE0 BSP_Bot_WithinGuardDistance: thiscall(bot, CommandTarget*, float scale), RET 8 -> AL.
// true when there is no current path point, or |target - point|^2 (XZ) < (tuning+594h)^2 * scale^2.
template <class M> uint32_t bot_withinguard_9f7fe0(M& m, uint32_t t, const uint32_t* a) {
    uint32_t L = m.local(16);
    m.call(::game::exe::fn::weaponDirector::currentPathPoint, m.u32(t + 4), {L});
    if (m.u8(L + 0xC) == 0) return 1;
    uint32_t lx = m.u32(L), lz = m.u32(L + 8);
    uint32_t ct = a[0];
    uint32_t px, pz, c;
    if (m.u8(ct)) {
        uint32_t o = m.call(::game::exe::fn::crew::orderedTarget, ct);
        if (m.u8(o + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, o);
        px = m.u32(o + 0xFC); pz = m.u32(o + 0x104);
        c = 0;
    } else {
        uint32_t p = m.u8(ct + 1) ? ct + 8 : ::game::exe::var::nowhere;
        px = m.u32(p); pz = m.u32(p + 8);
        c = ct;
    }
    float dx = q(qb(x_sub(q(px), a3::bitsf(lx), true)));
    float dz = q(qb(x_sub(q(pz), a3::bitsf(lz), true)));
    uint32_t t1 = m.call(::game::exe::fn::settings::tuning, c);
    uint32_t t2 = m.call(::game::exe::fn::settings::tuning, 0);
    double xx = rr_mul(m, dx, dx);
    double s0 = rr_add(m, xx, 0.0);
    double zz = rr_mul(m, dz, dz);
    float d2 = q(qb((float)rr_add(m, s0, zz)));
    double r = rm_mul(m, (double)q(m.u32(t1 + 0x594)), m.f32(t2 + 0x594));
    double sc = q(a[1]);
    double R = rr_mul(m, rr_mul(m, r, sc), sc);
    return R > (double)d2 ? 1u : 0u;
}

// 009C9FB0 BSP_BotTaskRetreat_Arm: thiscall(task, float dt), RET 4. Count down +560h; when it expires (dt >= timer)
// reload by +55Ch and step the retreat state machine (states +4C4h / +478h / +494h / +4ACh).
template <class M> uint32_t bot_retreatarm_9c9fb0(M& m, uint32_t t, const uint32_t* a) {
    float v = q(m.u32(t + 0x560));
    float dt = q(a[0]);
    if (!((double)dt >= (double)v)) {                       // fcomi; jb (less or unordered)
        float r;
        if (!a3::x87_nan2(v, dt, r, false)) r = (float)m.r((double)v - dt);
        m.w32(t + 0x560, qb(r));
        return 0;
    }
    float p = m.f32(t + 0x55C);
    double pm;
    { float r; pm = a3::x87_nan2(dt, p, r, true) ? (double)r : m.r((double)p - dt); }
    double nv = rr_add(m, (double)v, pm);
    m.w32(t + 0x560, qb((float)nv));
    uint32_t st = m.u32(t + 0x310);
    if (st == t + 0x4C4) {
        if (!(uint8_t)m.call(::game::exe::fn::plane::isLeader, m.u32(t + 0x3FC))) return 0;
        uint32_t s = (uint8_t)m.call(::game::exe::fn::plane::isLeader, m.u32(t + 0x3FC)) ? t + 0x478 : t + 0x4C4;
        m.call(::game::exe::fn::stateMachine::setCurrentState, t + 0x30C, {s});
        return 0;
    }
    if (st == t + 0x478) {
        if (m.u8(t + 0x458)) { m.call(::game::exe::fn::weapons::BotTaskRetreat_SetState, t, {t + 0x4AC}); return 0; }
        if (0.0f > m.f32(t + 0x478 + 0x18) || m.u8(m.u32(t + 0x47C) + 0x61)) m.call(::game::exe::fn::weapons::BotTaskRetreat_SetState, t, {t + 0x494});
        return 0;
    }
    if (st == t + 0x494) {
        if ((uint8_t)m.call(::game::exe::fn::ai::BSP_BotTaskRetreat_InsideEnterZone, t + 0x494)) m.call(::game::exe::fn::weapons::BotTaskRetreat_SetState, t, {t + 0x4AC});
    }
    return 0;
}
}  // namespace aip
