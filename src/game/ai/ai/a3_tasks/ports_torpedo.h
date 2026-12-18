// A3 tasks: torpedo task (kind Eh, vtable 00D213C8). Ports from the exe asm. Session claude2, 08/12/2026.
#pragma once
#include "a3mem.h"

namespace a3 {

template <class M> inline void set_state_tailjmp(M& m, uint32_t t, uint32_t ns) {   // same, enter is a tail jump
    uint32_t cur = m.u32(t + 0x310);
    if (ns == cur) return;
    if (cur) m.call(m.u32(m.u32(cur) + 8), cur);
    m.w32(t + 0x310, ns);
    m.tail(m.u32(m.u32(ns) + 4), ns);
}

// 009D4850 BSP_BotTaskTorpedo_TickArm: thiscall(task, float dt), RET 4
template <class M> uint32_t tp_arm_9d4850(M& m, uint32_t t, const uint32_t* a) {
    uint32_t dt = a[0];
    uint32_t ap = t + 0x3F8;
    m.w32(t + 0x49C, 0xFF);
    m.call(::game::exe::fn::weapons::BSP_BotApproachTorpedo_Update, ap, {dt});
    float x = m.f32(ap + 0x134);
    uint32_t v = (m.f64(::game::exe::var::rdata::rdata_CF3F20) > (double)x) ? m.u32(ap + 0x80) : m.u32(ap + 0x7C);   // fcompi; jbe
    float s = x87_addf(m.f32(ap + 0x78), m.f32(ap + 0x74));   // fld; fadd mem
    m.call(::game::exe::fn::other::BSP_BotStateMoveTo_SetRanges, t + 0x544, {fbits(s), fbits(s), x87_pass(v)});   // fld/fstp: SNaN -> quiet
    m.call(::game::exe::fn::weapons::BSP_BotTaskTorpedo_TransitionRule, t, {dt});
    uint32_t st = m.u32(t + 0x310);
    m.call(m.u32(m.u32(st) + 0xC), st, {dt});
    int32_t cnt = (int32_t)m.u32(t + 0x424);
    m.w32(t + 0x2E4, m.u32(t + 0x49C));
    if (cnt <= 0) return 0;
    uint32_t unit = m.u32(t + 0x3FC);
    if (!unit) return 0;
    if (!(uint8_t)m.call(m.u32(m.u32(unit + 0x72C) + 0x38), unit + 0x72C)) return 0;
    st = m.u32(t + 0x310);
    if (st == t + 0x710 || st == t + 0x6B4 || st == t + 0x740) return 0;
    m.call(::game::exe::fn::planes::releaseOrdnance, m.u32(t + 0x3FC));
    m.w32(t + 0x424, m.u32(t + 0x424) - 1);
    return 0;
}

// 009D4030 BSP_BotTaskTorpedo_TransitionRule: thiscall(task, dt unused), RET 4
template <class M> uint32_t tp_rule_9d4030(M& m, uint32_t t, const uint32_t*) {
    uint32_t st = m.u32(t + 0x310);
    bool attack = st == t + 0x710 || st == t + 0x618 || st == t + 0x6D8 || st == t + 0x6B4 || st == t + 0x740;
    if (!attack) {
        if ((uint8_t)m.call(::game::exe::fn::weapons::BSP_BotTaskTorpedo_IsEngaged, t)) { m.call(::game::exe::fn::weapons::BSP_BotTaskTorpedo_ChooseEntryState, t); return 0; }
        uint8_t lead = (uint8_t)m.call(::game::exe::fn::plane::isLeader, m.u32(t + 0x3FC));
        set_state_inline(m, t, lead ? t + 0x544 : t + 0x580);
        return 0;
    }
    if (!(uint8_t)m.call(::game::exe::fn::weapons::BSP_BotTaskTorpedo_IsEngaged, t)) {
        uint8_t lead = (uint8_t)m.call(::game::exe::fn::plane::isLeader, m.u32(t + 0x3FC));
        set_state_inline(m, t, lead ? t + 0x544 : t + 0x580);
        return 0;
    }
    if (m.u32(m.u32(t + 0x404) + 0x370) == 0) { m.call(::game::exe::fn::network::BotTaskTorpedo_SetState, t, {t + 0x740}); return 0; }
    uint32_t cur = m.u32(t + 0x310);
    if (cur == t + 0x618) return 0;
    if ((uint8_t)m.call(::game::exe::fn::ai::BotTaskTorpedo_IsAttackState, t, {cur}) && (uint8_t)m.call(m.u32(m.u32(t) + 0x1C), t)) {
        m.call(::game::exe::fn::network::BotTaskTorpedo_SetState, t, {t + 0x618});
        return 0;
    }
    cur = m.u32(t + 0x310);
    if (cur == t + 0x740) { m.call(::game::exe::fn::weapons::BSP_BotTaskTorpedo_ChooseEntryState, t); return 0; }
    if (cur == t + 0x6B4) {
        if (m.u8(t + 0x529) == 0) return 0;
        m.call(::game::exe::fn::network::BotTaskTorpedo_SetState, t, {t + 0x710});
        return 0;
    }
    if (cur == t + 0x710) {
        if (m.u8(t + 0x52A) != 0 && !(uint8_t)m.call(::game::exe::fn::ai::BotStateTorpedoAim_HoldFlag, t + 0x710)) return 0;
        m.call(::game::exe::fn::network::BotTaskTorpedo_SetState, t, {t + 0x6D8});
        return 0;
    }
    if (cur == t + 0x6D8) {
        if (!(uint8_t)m.call(::game::exe::fn::ai::BotStateTorpedoGoAway_IsComplete, t + 0x6D8)) return 0;
        m.call(::game::exe::fn::network::BotTaskTorpedo_SetState, t, {m.u8(t + 0x52A) ? t + 0x710 : t + 0x618});
    }
    return 0;
}

// 009D4A70 torpedo cruise profile (slot +54h): thiscall(task); tail jumps to 0099B740
template <class M> uint32_t tp_cruise_9d4a70(M& m, uint32_t t, const uint32_t*) {
    m.call(::game::exe::fn::ai::BSP_BotTask_UpdateCruiseProfileBase, t);
    uint32_t ecx = 0;
    if ((uint8_t)m.call(::game::exe::fn::plane::isLeader, m.u32(t + 0x3FC))) {
        uint32_t v = m.u32(m.u32(t + 0x40C));
        if (m.f64(::game::exe::var::rdata::rdata_D7A370) > (double)bitsf(v)) v = m.u32(::game::exe::var::rdata::rdata_CE3850);
        uint32_t tun = m.call(::game::exe::fn::settings::tuning, 0);
        uint32_t c = m.u32(t + 0x404) + 0x37C;
        alt_slot(m, c, 0x11, 4, 0x2D, 0x18, m.u32(tun + 0x430));
        alt_slot(m, m.u32(t + 0x404) + 0x37C, 0x10, 0, 0x2E, 0x1C, v);
        alt_slot(m, m.u32(t + 0x404) + 0x37C, 0x12, 8, 0x2F, 0x20, m.u32(::game::exe::var::rdata::rdata_CE4C04));
        m.w32(t + 0x46C, x87_pass(m.u32(m.u32(t + 0x404) + 0x398)));
        ecx = c;
    }
    uint32_t tun = m.call(::game::exe::fn::settings::tuning, ecx);
    float p = x87_mulf(m.f32(tun + 0x434), m.f32(t + 0x41C));
    float old = m.f32(t + 0x484);
    m.wf(t + 0x484, old > p ? old : p);
    uint32_t ap = t + 0x3F8;
    float x = m.f32(ap + 0x12C);
    if (x > 0.0f) m.wf(ap + 0x12C, m.f32(::game::exe::var::rdata::rdata_D7A208) - x);
    uint32_t k = m.u32(::game::exe::var::rdata::rdata_CF87D0);
    m.w32(ap + 0xB0, k);
    m.w32(ap + 0xAC, k);
    m.w32(ap + 0x60, 0);
    m.w32(ap + 0x6C, 0);
    m.w32(ap + 0x68, 0);
    m.w32(ap + 0x64, 0);
    m.call(::game::exe::fn::weapons::BSP_BotApproachTorpedo_Update, ap, {fbits(0.0f)});
    m.tail(::game::exe::fn::ai::BSP_BotTask_AbandonIfStale, t);
    return 0;
}

// 009D4C10 torpedo break-off test (slot +1Ch): thiscall(task) -> al
template <class M> uint32_t tp_breakoff_9d4c10(M& m, uint32_t t, const uint32_t*) {
    if (!(uint8_t)m.call(::game::exe::fn::ai::BSP_BotTask_BreakOffAllowedForUnit, t)) return 0;
    uint32_t tg = m.u32(t + 0x4C4);
    if (!tg || m.u8(tg + 0x5D)) return 1;
    if (m.u8(m.u32(t + 0x404) + 0x369) != 0 && m.u8(::game::exe::var::ai::squadronsStayValue) != 0) return 0;
    if ((uint8_t)m.call(::game::exe::fn::ai::BotTaskTorpedo_IsAttackState, t, {m.u32(t + 0x310)}) && m.u8(t + 0x52A) != 0) return 0;
    float r = m.f32(t + 0x488);
    uint32_t tun = m.call(::game::exe::fn::settings::tuning, 0);
    double thr = m.r((double)m.f32(tun + 0x438) * m.f32(t + 0x41C));
    return thr > (double)r ? 0 : 1;
}

// 009D3F60 BSP_BotTaskTorpedo_ChooseEntryState: thiscall(task), RET
template <class M> uint32_t tp_entry_9d3f60(M& m, uint32_t t, const uint32_t*) {
    uint32_t ctl = m.u32(t + 0x404);
    if (m.u32(ctl + 0x370) == 0) { set_state_tailjmp(m, t, t + 0x740); return 0; }
    if (m.u8(t + 0x52A) == 0 && !(m.u8(ctl + 0x369) != 0 && m.u8(::game::exe::var::ai::squadronsStayValue) != 0)) {
        m.call(::game::exe::fn::network::BotTaskTorpedo_SetState, t, {t + 0x618});
        return 0;
    }
    set_state_tailjmp(m, t, m.u8(t + 0x529) ? t + 0x710 : t + 0x6B4);
    return 0;
}

// 009D49E0 torpedo step result (slot +50h): thiscall(task) -> eax
template <class M> uint32_t tp_step_9d49e0(M& m, uint32_t t, const uint32_t*) {
    uint32_t st = m.u32(t + 0x310);
    if (st == t + 0x710 || st == t + 0x618 || st == t + 0x6D8 || st == t + 0x6B4 || st == t + 0x740)
        return m.u8(t + 0x528) ? 2u : 0u;
    return 1;
}

}  // namespace a3
