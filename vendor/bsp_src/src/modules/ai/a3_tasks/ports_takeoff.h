// A3 tasks: takeoff task (built by 0099A4A0 -> 009CFF40, ctor 009CF8E0). Ports from the exe asm.
// Session claude2, 08/12/2026.
#pragma once
#include "a3mem.h"

namespace a3 {

// 009CFD70 BSP_TakeoffTask_Tick: thiscall(task, float dt), RET 4
template <class M> uint32_t to_tick_9cfd70(M& m, uint32_t t, const uint32_t* a) {
    uint32_t dt = a[0];
    m.w32(t + 0x430, 0xFF);
    m.call(::game::exe::fn::planes::BSP_TakeoffTask_UpdateAltitudeFloor, t + 0x3F8, {dt});
    m.call(::game::exe::fn::planes::BSP_TakeoffTask_Rule, t, {dt});
    uint32_t st = m.u32(t + 0x310);
    m.call(m.u32(m.u32(st) + 0xC), st, {dt});
    m.w32(t + 0x2E4, m.u32(t + 0x430));
    return 0;
}

// 009CFC70 BSP_TakeoffTask_Rule: thiscall(task, dt unused), RET 4
template <class M> uint32_t to_rule_9cfc70(M& m, uint32_t t, const uint32_t*) {
    bool retire = false;
    uint32_t unit = m.u32(t + 0x3FC);
    if (!unit) retire = true;
    else if ((uint8_t)m.call(m.u32(m.u32(unit + 0x72C) + 0x38), unit + 0x72C)) {
        uint32_t u = m.u32(t + 0x3FC);
        if (m.f32(u + 0x908) > m.f32(::game::exe::var::rdata::rdata_CE3850)) {                      // comiss; jbe
            if (m.u8(u + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, u);
            if (m.f32(u + 0x100) > m.f32(t + 0x424)) retire = true;     // fcompi; ja
            else {
                uint32_t u2 = m.u32(t + 0x3FC);
                uint32_t cls = m.u32(t + 0x400);
                double d1 = (double)m.callf(m.u32(m.u32(u2) + 0x38), u2);   // fstp qword
                float d2 = m.callf(::game::exe::fn::planes::BSP_PlaneClass_MinControlSpeed, cls);
                if (d1 > (double)d2) retire = true;
            }
        }
    }
    if (retire) m.call(::game::exe::fn::ai::BSP_BotTask_Retire, t);
    uint32_t cur = m.u32(t + 0x310);
    if (cur == t + 0x448) {
        if (m.u8(cur + 0x19) == 0) return 0;
        set_state_inline(m, t, t + 0x490);
        return 0;
    }
    if (cur == t + 0x490 && (uint8_t)m.call(::game::exe::fn::ai::TakeoffStateSlow_ShouldLeave, cur)) m.call(::game::exe::fn::stateMachine::setCurrentState, t + 0x30C, {t + 0x470});
    return 0;
}

// 009CFA80 BSP_TakeoffTask_UpdateAltitudeFloor: thiscall(approach = task+3F8h, dt unused), RET 4
template <class M> uint32_t to_alt_9cfa80(M& m, uint32_t ap, const uint32_t*) {
    uint32_t e = m.u32(ap + 4);
    if (m.u8(e + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, e);
    uint32_t x = x87_pass(m.u32(e + 0xFC)), z = x87_pass(m.u32(e + 0x104));
    uint32_t ctl = m.u32(ap + 0xC);
    float h = m.callf(::game::exe::fn::planes::groundForPilots, m.u32(ctl + 0x350), {x, z});
    float w = m.f32(ap + 0x30);
    float s1 = x87_addrr(h, w);                      // faddp st(2) (dest h): PC24, NaN pair per x87
    float s2 = x87_addf(w, m.f32(ap + 0x34));        // fadd [ap+34] (dest w)
    m.wf(ap + 0x2C, s2 > s1 ? s2 : s1);              // fcompi; jbe
    uint32_t c = m.u32(ap + 0xC);
    uint32_t q = m.call(m.u32(m.u32(c) + 0x114), c);
    if (!q || m.u32(q + 0x54) != ::game::exe::var::ai::moveOrder) return 0;
    uint32_t r = m.call(::game::exe::fn::crew::orderedTarget, q + 0x58);
    if (!r || r != m.u32(m.u32(ap + 0xC) + 0x404)) return 0;
    m.call(::game::exe::fn::weaponDirector::endCommand, q, {::game::exe::var::ai::moveOrder, 0});
    return 0;
}

// 009CFB60 BSP_TakeoffStateSlow_ShouldLeave: thiscall(state), RET -> al. Sends message 7Ah when far enough.
template <class M> uint32_t to_slow_9cfb60(M& m, uint32_t s, const uint32_t*) {
    uint32_t c = m.u32(m.u32(s + 4) + 4);
    if (!(m.f32(c + 0xAA0) > m.f32(::game::exe::var::rdata::rdata_D7A218))) return 1;               // comiss; ja
    if (m.u8(c + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, c);
    float dx = m.f32(c + 0xFC) - m.f32(s + 0x18);
    float dz = m.f32(c + 0x104) - m.f32(s + 0x20);
    double sx = m.r(m.r((double)dx * dx) + 0.0);     // fmulp, fldz*fldz, faddp
    float d2 = (float)m.r(sx + m.r((double)dz * dz));  // fmul, faddp, fstp dword
    if (!(d2 > m.f64(::game::exe::var::rdata::rdata_CE3D70))) return 0;          // fcompi; jbe
    uint32_t msg = m.local(0x24);
    m.call(::game::exe::fn::message::construct, msg, {0x7A});
    m.w32(msg + 0, ::game::exe::vtable::LeaveShipyardMessage);
    m.w32(msg + 4, 1);
    m.w8(msg + 0x18, 0); m.w8(msg + 0x19, 0);
    m.w8(msg + 0x1A, 0);
    m.w8(msg + 0x1C, 0);
    m.w8(msg + 0x20, 0);
    m.call(::game::exe::fn::message::sendToHost, m.u32(m.u32(s + 4) + 4), {msg, 0, 0});
    return 1;
}

}  // namespace a3
