// A3 tasks: moveto task (cruise / patrol leg; ctor 009C3000, kind of the generic MoveTo command). Ports from the
// exe asm. Session claude2, 08/12/2026.
#pragma once
#include "a3mem.h"

namespace a3 {

// 009C3950 BSP_BotTaskMoveTo_Tick: thiscall(task, float dt), RET 4
template <class M> uint32_t mt_tick_9c3950(M& m, uint32_t t, const uint32_t* a) {
    uint32_t dt = a[0];
    m.call(::game::exe::fn::other::BSP_BotApproachMoveTo_Update, t + 0x3F8, {dt});
    m.call(::game::exe::fn::ai::BSP_BotTaskMoveTo_SelectState, t, {dt});
    uint32_t st = m.u32(t + 0x310);
    m.call(m.u32(m.u32(st) + 0xC), st, {dt});
    return 0;
}

// countdown shared by 009C3310 / 009C3570: cell -= dt while dt < cell, else cell += (period - dt) (fcomi; jb)
template <class M> inline bool countdown(M& m, uint32_t cell, uint32_t period, float dt) {
    // NB: (period - dt) stays in a register before faddp, so it is rounded with the thread's precision
    float w = m.f32(cell);
    if (!(dt >= w)) {                                 // jb: CF=1 when dt < w or unordered
        m.wf(cell, w - dt);
        return false;
    }
    double p = m.r((double)m.f32(period) - dt);       // fsubr
    m.wf(cell, (float)m.r(w + p));                    // faddp, fstp dword
    return true;
}

// 009C3310 BSP_BotTaskMoveTo_SelectState: thiscall(task, float dt), RET 4
template <class M> uint32_t mt_select_9c3310(M& m, uint32_t t, const uint32_t* a) {
    if (!countdown(m, t + 0x54C, t + 0x548, bitsf(a[0]))) return 0;
    uint8_t lead = (uint8_t)m.call(::game::exe::fn::plane::isLeader, m.u32(t + 0x3FC));
    uint32_t ns = lead ? (m.u8(t + 0x454) ? t + 0x52C : t + 0x47C) : t + 0x494;
    set_state_inline(m, t, ns);
    return 0;
}

// 009C3570 BSP_BotApproachMoveTo_Update: thiscall(approach = task+3F8h, float dt), RET 4
template <class M> uint32_t mt_update_9c3570(M& m, uint32_t ap, const uint32_t* a) {
    float dt = bitsf(a[0]);
    if (countdown(m, ap + 0x58, ap + 0x54, dt)) m.call(::game::exe::fn::ai::BSP_BotApproach_RefreshTarget, ap);
    auto getcmd = [&]() { uint32_t c = m.u32(ap + 0xC); return m.call(m.u32(m.u32(c) + 0x114), c); };
    if (getcmd() && m.u32(getcmd() + 0x54) == ::game::exe::var::ai::moveOrder) m.w32(ap + 0x6C, m.u32(getcmd() + 0x6C));
    if (m.u8(ap + 0x5C) == 0) {
        uint32_t tun = m.call(::game::exe::fn::settings::tuning, 0);
        float x = m.f32(ap + 0x64);
        if (m.r((double)m.f32(tun + 0x370) * m.f32(ap + 0x24)) > (double)x) {
            m.w32(ap + 0x60, m.u32(::game::exe::var::rdata::rdata_D7A260));
        } else {
            uint32_t e = m.u32(ap + 8);
            uint32_t tun2 = m.call(::game::exe::fn::settings::tuning, 0);
            double thr = m.r(m.r((double)m.f32(tun2 + 0x370) * m.f32(ap + 0x24)) + m.f32(e + 0x268));
            if (thr > (double)m.f32(ap + 0x64)) m.wf(ap + 0x60, m.f32(ap + 0x60) - dt);
        }
        if (m.f32(ap + 0x60) < 0.0f) m.w8(ap + 0x5C, 1);
        if (m.u8(ap + 0x5C) == 0) return 0;
    }
    m.call(m.u32(m.u32(ap) + 8), ap);
    return 0;
}

// 009C3100 BSP_BotApproachMoveTo_EndCommandIfDone: thiscall(approach), RET
template <class M> uint32_t mt_end_9c3100(M& m, uint32_t ap, const uint32_t*) {
    uint32_t task = ap - 0x3F8;
    if (!m.call(m.u32(m.u32(task) + 0x40), task)) return 0;
    uint32_t c = m.u32(ap + 0xC);
    uint32_t q = m.call(m.u32(m.u32(c) + 0x114), c);
    m.call(::game::exe::fn::weaponDirector::endCommand, q, {::game::exe::var::ai::moveOrder, 0});
    return 0;
}

// 009C3650 BSP_BotTaskMoveTo_ActivateCruiseProfile: thiscall(task), RET
template <class M> uint32_t mt_cruise_9c3650(M& m, uint32_t t, const uint32_t*) {
    uint32_t tA = m.call(::game::exe::fn::settings::tuning, t);
    uint32_t tB = m.call(::game::exe::fn::settings::tuning, 0);
    m.wf(t + 0x460, m.callf(::game::exe::fn::random::between, 1, {x87_pass(m.u32(tB + 0x368)), x87_pass(m.u32(tA + 0x36C))}));
    uint32_t tC = m.call(::game::exe::fn::settings::tuning, 0);
    m.wf(t + 0x424, m.callf(::game::exe::fn::random::between, 1, {fbits(0.0f), x87_pass(m.u32(tC + 0x364))}));   // fld/fstp: SNaN -> quiet
    m.w32(t + 0x464, 0);
    m.call(::game::exe::fn::ai::BSP_BotApproach_RefreshTarget, t + 0x3F8);
    if (!(uint8_t)m.call(::game::exe::fn::plane::isLeader, m.u32(t + 0x3FC))) return 0;
    uint32_t tD = m.call(::game::exe::fn::settings::tuning, 0);
    float k = pc24((double)m.f32(tD + 0x364) * m.f64(::game::exe::var::rdata::rdata_CEFF98));
    uint32_t probe = 0, add = 0;                       // tuning offsets: equality probe, base altitude
    auto zero = [&](uint32_t off) {                    // ucomiss x, 0.0; lahf; test ah,44h; jnp -> x == 0
        uint32_t tun = m.call(::game::exe::fn::settings::tuning, 0);
        return m.f32(tun + off) == m.f32(::game::exe::var::rdata::rdata_D7A218);
    };
    bool fallback;
    uint32_t u = m.u32(t + 0x3FC);
    if ((uint8_t)m.call(::game::exe::fn::armedPlane::carriesTorpedo, u, {0})) { fallback = zero(0x43C); add = 0x430; }
    else if ((uint8_t)m.call(::game::exe::fn::armedPlane::carriesDepthCharge, m.u32(t + 0x3FC), {0})) { fallback = zero(0x4B4); add = 0x4A4; }
    else if (!(uint8_t)m.call(::game::exe::fn::armedPlane::carriesBombs, m.u32(t + 0x3FC), {0})) fallback = true;
    else if ((uint8_t)m.call(::game::exe::fn::planes::isParkBomber, m.u32(t + 0x3FC))) { fallback = zero(0x454); add = 0x444; }
    else { fallback = zero(0x4D4); add = 0x4C0; }
    (void)probe;
    uint32_t val;
    if (!fallback) {
        uint32_t tun = m.call(::game::exe::fn::settings::tuning, 0);
        val = fbits(x87_addf(m.f32(tun + add), k));
    } else {
        bool big = (uint8_t)m.call(::game::exe::fn::planes::turnsWell, m.u32(t + 0x3FC)) != 0;
        uint32_t tun = m.call(::game::exe::fn::settings::tuning, 0);
        val = x87_pass(m.u32(tun + (big ? 0x35C : 0x360)));
    }
    alt_slot(m, m.u32(t + 0x404) + 0x37C, 0x11, 4, 0x2D, 0x18, val);
    return 0;
}

}  // namespace a3
