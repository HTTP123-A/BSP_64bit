// A3 tasks: attack tasks strafe (kind Ah, vtable 00D210E0) and rocket/strike (kind Bh, vtable 00D05918).
// The two classes are the same code with different offsets, so one template per function takes the layout.
// Ports from the exe asm. Session claude2, 08/12/2026.
#pragma once
#include "a3mem.h"

namespace a3 {

struct AttackLayout {
    uint32_t update, moveto, rule, setstate, engaged, gotowards_done, cruise_tun, cruise_extra;
    uint32_t s_moveto, s_follow, s_prepare, s_gotowards, s_aim, s_goaway, s_attackrun;
    uint32_t f_flag, f_ptr1, f_ptr2, f_goaway_done, f_aim_a, f_aim_b;
};
// strafe: states moveto 4E0, follow 51C, prepare 5B4, gotowards 64C, aim 670, goaway 690, attackrun 6D8
static const AttackLayout STRAFE = {::game::exe::fn::other::BSP_BotApproachStrafe_UpdateRange, 0x4E0, ::game::exe::fn::ai::BSP_BotTaskStrafe_StateRule, ::game::exe::fn::ai::BotTaskStrafe_SetState, ::game::exe::fn::ai::BotTaskStrafe_EnterEngaged, ::game::exe::fn::ai::BSP_BotTaskStrafe_ReadyForRun, 0x654, ::game::exe::fn::other::BSP_BotApproachStrafe_SeedGlide,
                                    0x4E0, 0x51C, 0x5B4, 0x64C, 0x670, 0x690, 0x6D8,
                                    0x448, 0x44C, 0x468, 0x6B4, 0x68D, 0x68C};
// rocket: moveto 4E4, follow 520, prepare 5B8, gotowards 650, aim 674, goaway 694, attackrun 6E4 (no +44Ch test)
static const AttackLayout ROCKET = {::game::exe::fn::ai::BotApproachRocket_Update, 0x4E4, ::game::exe::fn::weapons::BSP_BotTaskRocket_Rule, ::game::exe::fn::ai::BotTaskRocket_SetState, ::game::exe::fn::weapons::BSP_BotTaskRocket_EnterEngagedState, ::game::exe::fn::ai::BotStateRocketGoTowards_Ready, 0x660, ::game::exe::fn::weapons::BSP_BotApproachRocket_SeedGlide,
                                    0x4E4, 0x520, 0x5B8, 0x650, 0x674, 0x694, 0x6E4,
                                    0x444, 0, 0x468, 0x6B8, 0x691, 0x690};

// 009CD170 strafe tick / 007B7C40 rocket tick: thiscall(task, float dt), RET 4
template <class M> uint32_t atk_tick(M& m, uint32_t t, const uint32_t* a, const AttackLayout& L) {
    uint32_t dt = a[0];
    m.call(L.update, t + 0x3F8, {dt});
    uint32_t r = m.u32(t + 0x438);
    m.call(::game::exe::fn::other::BSP_BotStateMoveTo_SetRanges, t + L.moveto, {x87_pass(r), x87_pass(r), x87_pass(m.u32(t + 0x430))});   // fld/fstp
    m.call(L.rule, t, {dt});
    uint32_t st = m.u32(t + 0x310);
    m.call(m.u32(m.u32(st) + 0xC), st, {dt});
    m.w32(t + 0x2E4, 0xFF);
    return 0;
}

// 009CC690 strafe rule / 007B7050 rocket rule: thiscall(task, dt unused), RET 4
template <class M> uint32_t atk_rule(M& m, uint32_t t, const uint32_t*, const AttackLayout& L) {
    uint32_t st = m.u32(t + 0x310);
    auto eng = [&]() {
        if (m.u8(t + L.f_flag)) return true;
        if (m.u32(m.u32(t + 0x404) + 0x370) != 2) return false;
        if (L.f_ptr1 && m.u32(t + L.f_ptr1)) return true;
        return m.u32(t + L.f_ptr2) != 0;
    };
    bool attack = st == t + L.s_aim || st == t + L.s_goaway || st == t + L.s_attackrun || st == t + L.s_prepare ||
                  st == t + L.s_gotowards;
    if (!attack) {
        if (eng()) { m.call(L.engaged, t); return 0; }
    } else {
        uint8_t flag = m.u8(t + L.f_flag);
        if (eng()) {
            if (m.u32(m.u32(t + 0x404) + 0x370) == 0) { m.call(L.setstate, t, {t + L.s_prepare}); return 0; }
            if (st == t + L.s_prepare) { m.call(L.engaged, t); return 0; }
            if (st == t + L.s_attackrun) {
                if (flag) m.call(L.setstate, t, {t + L.s_gotowards});
                return 0;
            }
            if (st == t + L.s_goaway) {
                if (m.u8(t + L.f_goaway_done)) m.call(L.setstate, t, {t + L.s_gotowards});
                return 0;
            }
            if (st == t + L.s_gotowards) {
                if ((uint8_t)m.call(L.gotowards_done, t + L.s_gotowards)) m.call(L.setstate, t, {t + L.s_aim});
                return 0;
            }
            if (m.u8(t + L.f_aim_a) || m.u8(t + L.f_aim_b)) m.call(L.setstate, t, {t + L.s_goaway});   // st == aim
            return 0;
        }
    }
    uint8_t lead = (uint8_t)m.call(::game::exe::fn::plane::isLeader, m.u32(t + 0x3FC));
    set_state_inline(m, t, lead ? t + L.s_moveto : t + L.s_follow);
    return 0;
}

// 009CD020 strafe cruise / 007B7AF0 rocket cruise (slot +54h): thiscall(task); tail jumps to 0099B740
template <class M> uint32_t atk_cruise(M& m, uint32_t t, const uint32_t*, const AttackLayout& L) {
    m.call(::game::exe::fn::ai::BSP_BotTask_UpdateCruiseProfileBase, t);
    if ((uint8_t)m.call(::game::exe::fn::plane::isLeader, m.u32(t + 0x3FC))) {
        uint32_t tun = m.call(::game::exe::fn::settings::tuning, 0);
        uint32_t c = m.u32(t + 0x404) + 0x37C;
        alt_slot(m, c, 0x11, 4, 0x2D, 0x18, m.u32(tun + L.cruise_tun));
        uint32_t tun2 = m.call(::game::exe::fn::settings::tuning, c);
        alt_slot(m, m.u32(t + 0x404) + 0x37C, 0x10, 0, 0x2E, 0x1C, m.u32(tun2 + L.cruise_tun));
        m.call(L.cruise_extra, t + 0x3F8);
    }
    m.call(L.update, t + 0x3F8, {fbits(0.0f)});
    m.tail(::game::exe::fn::ai::BSP_BotTask_AbandonIfStale, t);
    return 0;
}

// 007B6FB0 BSP_BotTaskRocket_EnterEngagedState: thiscall(task), RET
template <class M> uint32_t rk_engaged_7b6fb0(M& m, uint32_t t, const uint32_t*) {
    uint32_t ns;
    if (m.u32(m.u32(t + 0x404) + 0x370) == 0) ns = t + 0x5B8;
    else ns = m.u8(t + 0x444) ? t + 0x650 : t + 0x6E4;
    set_state_tailjmp(m, t, ns);
    return 0;
}

template <class M> uint32_t sf_tick_9cd170(M& m, uint32_t t, const uint32_t* a) { return atk_tick(m, t, a, STRAFE); }
template <class M> uint32_t sf_rule_9cc690(M& m, uint32_t t, const uint32_t* a) { return atk_rule(m, t, a, STRAFE); }
template <class M> uint32_t sf_cruise_9cd020(M& m, uint32_t t, const uint32_t* a) { return atk_cruise(m, t, a, STRAFE); }
template <class M> uint32_t rk_tick_7b7c40(M& m, uint32_t t, const uint32_t* a) { return atk_tick(m, t, a, ROCKET); }
template <class M> uint32_t rk_rule_7b7050(M& m, uint32_t t, const uint32_t* a) { return atk_rule(m, t, a, ROCKET); }
template <class M> uint32_t rk_cruise_7b7af0(M& m, uint32_t t, const uint32_t* a) { return atk_cruise(m, t, a, ROCKET); }

}  // namespace a3
