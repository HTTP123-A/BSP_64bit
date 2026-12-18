// A3 tasks: state handlers (state object vtable slots: enter +4, tick +0Ch, helpers). Ports from the exe asm.
// A state object holds its approach at +4h; approach+4h = unit, +8h = class block, +0Ch = pilot control block,
// +18h = plan (pilot command block). Session claude2, 08/12/2026.
#pragma once
#include "a3mem.h"

namespace a3 {

// ---------------------------------------------------------------- takeoff states
// 009CE160 BSP_TakeoffStateSlow_Step: thiscall(state, dt unused), RET 4 -> writes the plan's throttle/speed slots
template <class M> uint32_t to_slowstep_9ce160(M& m, uint32_t s, const uint32_t*) {
    m.w32(m.u32(s + 4) + 0x38, 0);
    uint32_t p = m.u32(m.u32(s + 4) + 0x18);
    m.wf(p + 0x2C4, 0.0f);
    m.w32(p + 0x2CC, 1);
    p = m.u32(m.u32(s + 4) + 0x18);
    m.w32(p + 0x284, x87_pass(m.u32(s + 0x24)));
    m.w8(p + 0x288, 1);
    m.w32(p + 0x2D4, 0);
    p = m.u32(m.u32(s + 4) + 0x18);
    m.w32(p + 0x2B4, m.u32(::game::exe::var::rdata::rdata_CE3930));            // 20.0
    m.w8(p + 0x2B0, 0);
    m.w32(p + 0x2D8, 1);
    return 0;
}

// 009CE1D0 BSP_TakeoffStateSlow_Enter: thiscall(state), RET
template <class M> uint32_t to_slowenter_9ce1d0(M& m, uint32_t s, const uint32_t*) {
    uint32_t e = m.u32(m.u32(s + 4) + 4);
    if (m.u8(e + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, e);
    m.w32(s + 0x18, x87_pass(m.u32(e + 0xFC)));
    m.w32(s + 0x1C, x87_pass(m.u32(e + 0x100)));
    m.w32(s + 0x20, x87_pass(m.u32(e + 0x104)));
    m.wf(s + 0x24, m.callf(::game::exe::fn::random::between, 1, {m.u32(::game::exe::var::rdata::rdata_D06888), m.u32(::game::exe::var::rdata::rdata_CE69C8)}));   // U(-0.3, 0.3)
    return 0;
}

// 009CE270 BSP_TakeoffStateTakeoff_Enter: thiscall(state), tail jump to 007C17D0(unit)
template <class M> uint32_t to_takeoffenter_9ce270(M& m, uint32_t s, const uint32_t*) {
    uint32_t a = m.u32(s + 4);
    m.w32(s + 0x18, m.u32(::game::exe::var::rdata::rdata_D7A260));
    m.wf(s + 0x1C, 0.0f);
    m.tail(::game::exe::fn::planes::BSP_Plane_NotifyTakeoffStart, m.u32(a + 4));
    return 0;
}

// 009CDD10 BSP_TakeoffStatePrepare_SitePermission: thiscall(state) -> al (latched in state+18h)
template <class M> uint32_t to_prepperm_9cdd10(M& m, uint32_t s, const uint32_t*) {
    if (m.u8(s + 0x18)) return 1;
    uint32_t a = m.u32(m.u32(s + 4) + 4);
    uint32_t site = m.u32(a + 0xBF4);
    if (!site) { m.w8(s + 0x18, 1); return 1; }
    uint32_t c = m.u32(m.u32(site + 4) + 0x3C);
    uint32_t al = m.call(m.u32(m.u32(c) + 0x20), c, {a});
    m.w8(s + 0x18, (uint8_t)al);
    return al;
}

// 009CDD50 BSP_TakeoffStatePrepare_Enter: thiscall(state), RET
template <class M> uint32_t to_prepenter_9cdd50(M& m, uint32_t s, const uint32_t*) {
    m.w8(s + 0x19, 0);
    m.w8(s + 0x18, 0);
    m.wf(s + 0x1C, 0.0f);
    m.wf(s + 0x20, m.callf(::game::exe::fn::random::between, 1, {fbits(0.0f), m.u32(::game::exe::var::rdata::rdata_CE3D9C)}));       // U(0, 2pi)
    uint32_t tun = m.call(::game::exe::fn::settings::tuning, 0);
    float v = m.f32(tun + 0x4DC);
    if (m.f64(::game::exe::var::rdata::rdata_CE3D78) > (double)v) v = m.f32(::game::exe::var::rdata::rdata_CE380C);                       // max(v, 1.5)
    float q = (float)m.r((double)v / m.f64(::game::exe::var::rdata::rdata_CE3828));                          // fdiv qword 2pi, fstp dword
    float r2 = m.callf(::game::exe::fn::random::between, 1, {fbits(0.0f), fbits(1.0f)});
    uint32_t sign = (r2 > m.f32(::game::exe::var::rdata::rdata_CE3800)) ? m.u32(::game::exe::var::rdata::rdata_D7A260) : m.u32(::game::exe::var::rdata::rdata_D7A24C);  // fxch; fcompi; jbe
    float hi = (float)m.r((double)q * m.f64(::game::exe::var::rdata::rdata_CEFFB0));                         // * 0.95
    float lo = (float)m.r((double)q * m.f64(::game::exe::var::rdata::rdata_CEFF98));                         // * 0.6
    float r3 = m.callf(::game::exe::fn::random::between, 1, {fbits(lo), fbits(hi)});
    m.wf(s + 0x24, (float)m.r((double)r3 * bitsf(sign)));
    return 0;
}

// ---------------------------------------------------------------- moveto / follow helpers
// 009C1850 BSP_BotStateMoveTo_SetDesiredSpeed / 009C1BC0 ..._SetSpeedFromMaxSpd: thiscall(state, float v), RET 4
template <class M> uint32_t mt_speed_common(M& m, uint32_t s, const uint32_t* a, bool maxspd) {
    uint32_t ap = m.u32(s + 4);
    uint32_t base = maxspd ? m.u32(m.u32(ap + 8) + 0x188) : m.u32(m.u32(ap + 0xC) + 0x3A0);
    float r = m.callf(::game::exe::fn::planes::levelSpeed, m.u32(ap + 8));
    uint32_t plan = m.u32(m.u32(s + 4) + 0x18);
    float sp = m.callf(::game::exe::fn::other::BSP_BotState_BlendDesiredSpeed, s, {x87_pass(base), fbits(r), x87_pass(a[0])});
    m.wf(plan + 0x2B4, sp);
    m.w8(plan + 0x2B0, 0);
    m.w32(plan + 0x2D8, 1);
    return 0;
}
template <class M> uint32_t mt_speed_9c1850(M& m, uint32_t s, const uint32_t* a) { return mt_speed_common(m, s, a, false); }
template <class M> uint32_t mt_speedmax_9c1bc0(M& m, uint32_t s, const uint32_t* a) { return mt_speed_common(m, s, a, true); }

// 009C18C0 BSP_BotStateMoveTo_Tick: thiscall(state, float dt), RET 4. The cruise/patrol leg: distance to the
// target entity -> speed slot (vtable+1Ch), altitude above the target / terrain floor, pitch gain from 00419010,
// then heading toward the target (0099B630 / 009A1A20 / 009FABE0).
template <class M> uint32_t mt_statetick_9c18c0(M& m, uint32_t s, const uint32_t*) {
    float dist = 0.0f;
    uint32_t tgt = m.u32(s + 0x2C);
    uint32_t P = m.local(12);
    if (tgt) {
        if (m.u8(tgt + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, tgt);
        m.w32(P, m.u32(tgt + 0xFC)); m.w32(P + 4, m.u32(tgt + 0x100)); m.w32(P + 8, m.u32(tgt + 0x104));
        uint32_t u = m.u32(m.u32(s + 4) + 4);
        if (m.u8(u + 0xC8) == 0) m.call(::game::exe::fn::entity::refreshWorld, u);
        float dx = m.f32(P) - m.f32(u + 0xFC);
        float dz = m.f32(P + 8) - m.f32(u + 0x104);
        float d2 = (float)m.r(m.r((double)dz * dz) + m.r((double)dx * dx));
        if ((double)d2 > m.f64(::game::exe::var::rdata::rdata_CE3820)) dist = (float)std::sqrt((double)d2);   // 00BF7030 _CIsqrt (native)
    }
    m.call(m.u32(m.u32(s) + 0x1C), s, {fbits(dist)});
    uint32_t a = m.u32(s + 4);
    uint32_t unit = m.u32(a + 4);
    if (m.u8(unit + 0xC25)) {
        uint32_t p = m.u32(a + 0x18);
        m.wf(p + 0x2BC, 0.0f); m.w32(p + 0x2D0, 2);
        p = m.u32(m.u32(s + 4) + 0x18);
        m.wf(p + 0x2C4, 0.0f); m.w32(p + 0x2CC, 1);
        return 0;
    }
    if (!m.u32(s + 0x2C)) {
        uint32_t p = m.u32(a + 0x18);
        m.wf(p + 0x2C4, 0.0f); m.w32(p + 0x2CC, 1);
        p = m.u32(m.u32(s + 4) + 0x18);
        m.wf(p + 0x2BC, 0.0f); m.w32(p + 0x2D0, 2);
        uint32_t q = m.u32(s + 4);
        if (m.u32(q + 0x10)) m.w8(m.u32(q + 0x10) + 0x7C, 1);
        return 0;
    }
    float y1 = x87_addf(m.f32(s + 0x34), m.f32(P + 4));   // fld [s+34]; fadd [P+4]: NaN pair follows x87
    float y0 = m.f32(s + 0x30);
    float alt = y0 > y1 ? y0 : y1;
    uint32_t ecx419 = a;                               // ECX left from `mov ecx,[edi+4]` unless 00414DB0 ran
    if (m.u8(unit + 0xC8) == 0) { m.call(::game::exe::fn::entity::refreshWorld, unit); ecx419 = 0; }
    float k4 = m.f32(::game::exe::var::rdata::rdata_CEB4D4);
    float t1 = (float)m.r(m.f64(::game::exe::var::rdata::rdata_D1F8D0) - m.f32(unit + 0x100));
    double c2 = m.f64(::game::exe::var::rdata::rdata_CE3938);
    float t2 = c2 > (double)t1 ? k4 : t1;
    float v = (float)m.r((double)dist - m.f64(::game::exe::var::rdata::rdata_CE47A0));
    float w = c2 > (double)v ? k4 : v;
    float w2 = m.f64(::game::exe::var::rdata::rdata_CF0DD8) > (double)w ? w : m.f32(::game::exe::var::rdata::rdata_CFFD60);
    float q = (float)m.r((double)t2 / w2);
    float g = m.callf(::game::exe::fn::math::rampThroughTwo, ecx419, {m.u32(::game::exe::var::rdata::rdata_CE7638), m.u32(::game::exe::var::rdata::rdata_CF6560), m.u32(::game::exe::var::rdata::rdata_CE7804), m.u32(::game::exe::var::rdata::rdata_D06BB4), fbits(q)});
    m.call(::game::exe::fn::planes::BSP_PilotBot_CommandCruiseAltitude, s + 4, {fbits(alt), x87_pass(m.u32(s + 0x38)), fbits(dist), fbits(g)});
    m.call(::game::exe::fn::planes::BSP_PilotBot_CommandHeadingToPoint, s + 4, {P});
    uint32_t tun = m.call(::game::exe::fn::settings::tuning, 0);
    m.w32(m.u32(m.u32(s + 4) + 0x1C) + 0x40, x87_pass(m.u32(tun + 0x670)));
    uint32_t e = m.u32(s + 4);
    uint32_t plan = m.u32(e + 0x18), app = m.u32(e + 0x1C);
    float r = m.callf(::game::exe::fn::planes::BSP_PilotCommand_GetPitchTargetOrLive, plan);
    float hd = m.callf(::game::exe::fn::ai::BSP_BotTask_CommandedHeading, plan, {fbits(r)});
    m.call(::game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, app, {fbits(hd), fbits(r)});
    return 0;
}

// 009A7E80 dogfight avoid_roll tick: thiscall(state, float dt), RET 4
template <class M> uint32_t df_avoidroll_9a7e80(M& m, uint32_t s, const uint32_t* a) {
    m.call(::game::exe::fn::ai::BSP_BotStateDogfightAvoid_CommonTick, s, {a[0]});
    uint32_t p = m.u32(m.u32(s + 4) + 0x18);
    uint8_t flag = m.u8(s + 0x24);
    m.w32(p + 0x290, x87_pass(m.u32(s + 0x1C)));
    m.w8(p + 0x294, 1);
    m.w32(p + 0x2CC, 0);
    if (flag) {
        p = m.u32(m.u32(s + 4) + 0x18);
        m.w32(p + 0x2BC, m.u32(::game::exe::var::rdata::rdata_CE3800));
        m.w32(p + 0x2D0, 2);
        return 0;
    }
    uint32_t ap = m.u32(s + 4);
    float x1 = m.f32(ap + 0xF8), x2 = m.f32(ap + 0xFC);
    auto sgn = [](float x) { return 0.0f > x ? -1 : (x > 0.0f ? 1 : 0); };   // comiss pairs, NaN -> 0
    p = m.u32(m.u32(s + 4) + 0x18);
    m.wf(p + 0x284, (float)(-sgn(x1)));
    m.w8(p + 0x288, 1);
    m.w32(p + 0x2D4, 0);
    p = m.u32(m.u32(s + 4) + 0x18);
    m.wf(p + 0x29C, (float)(-sgn(x2)));
    m.w8(p + 0x2A0, 1);
    m.w32(p + 0x2D0, 0);
    return 0;
}

// 009C7270 BSP_BotStateDiveBombDone_Tick: thiscall(state, dt) -> the shared follow tick 009C1FD0
template <class M> uint32_t db_donetick_9c7270(M& m, uint32_t s, const uint32_t* a) {
    m.call(::game::exe::fn::other::BSP_BotStateFollow_Tick, s, {a[0]});
    return 0;
}

}  // namespace a3
