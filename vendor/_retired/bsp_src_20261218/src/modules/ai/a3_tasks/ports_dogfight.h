// A3 tasks: dogfight task (kind 2, vtable 00D1F9B0). Ports from the exe asm. Session claude2, 08/12/2026.
#pragma once
#include "a3mem.h"

namespace a3 {

// 009AB1C0 dogfight per-tick arm (slot +64h): thiscall(task, float dt), RET 4
template <class M> uint32_t df_arm_9ab1c0(M& m, uint32_t t, const uint32_t* a) {
    uint32_t dt = a[0];
    m.w32(t + 0x4F8, 0xFF);
    m.call(::game::exe::fn::ai::BotTaskDogfight_UpdateApproach, t + 0x3F8, {dt});
    m.call(::game::exe::fn::ai::BSP_BotTaskDogfight_UpdateTransitions_Provisiona, t, {dt});
    uint32_t st = m.u32(t + 0x310);
    m.call(m.u32(m.u32(st) + 0xC), st, {dt});
    m.w32(t + 0x2E4, m.u32(t + 0x4F8));
    return 0;
}

// 009AAFA0 dogfight transitions: thiscall(task, dt unused), RET 4
template <class M> uint32_t df_rule_9aafa0(M& m, uint32_t t, const uint32_t*) {
    uint32_t st = m.u32(t + 0x310);
    auto eng = [&]() {
        return m.u8(t + 0x4C8) != 0 || (m.u32(m.u32(t + 0x404) + 0x370) == 2 && m.u32(t + 0x4C4) != 0);
    };
    if (st == t + 0x510 || st == t + 0x54C) {
        if (eng()) { m.call(::game::exe::fn::ai::BotTaskDogfight_EnterEngaged, t); return 0; }
        uint8_t lead = (uint8_t)m.call(::game::exe::fn::plane::isLeader, m.u32(t + 0x3FC));
        m.call(::game::exe::fn::ai::BSP_BotTaskDogfight_SwitchState, t, {lead ? t + 0x510 : t + 0x54C});
        return 0;
    }
    if (!eng()) {
        uint8_t lead = (uint8_t)m.call(::game::exe::fn::plane::isLeader, m.u32(t + 0x3FC));
        m.call(::game::exe::fn::ai::BSP_BotTaskDogfight_SwitchState, t, {lead ? t + 0x510 : t + 0x54C});
        return 0;
    }
    if (m.u32(m.u32(t + 0x404) + 0x370) == 0) { m.call(::game::exe::fn::ai::BSP_BotTaskDogfight_SwitchState, t, {t + 0x5E4}); return 0; }
    if (st == t + 0x5E4) { m.call(::game::exe::fn::ai::BotTaskDogfight_EnterEngaged, t); return 0; }
    if (st != t + 0x67C && (uint8_t)m.call(::game::exe::fn::ai::BotTaskDogfight_EarlyAimEdge, t)) { m.call(::game::exe::fn::ai::BSP_BotTaskDogfight_SwitchState, t, {t + 0x67C}); return 0; }
    uint32_t cur = m.u32(t + 0x310);
    if (cur == t + 0x6E4) {
        if (m.u8(t + 0x4C8) == 0) return 0;
        m.w32(t + 0x6A4 + 0x18, 0);
        m.wf(t + 0x6A4 + 0x34, 0.0f);
        m.call(::game::exe::fn::ai::BSP_BotTaskDogfight_SwitchState, t, {t + 0x6A4});
        return 0;
    }
    if (cur == t + 0x67C) {
        if (m.u8(t + 0x6A0)) {
            uint32_t ns = m.call(::game::exe::fn::ai::BSP_BotTaskDogfight_PickAvoidState, t);
            m.call(::game::exe::fn::ai::BSP_BotTaskDogfight_SwitchState, t, {ns});
            return 0;
        }
        if (!(uint8_t)m.call(::game::exe::fn::ai::BotStateDogfightAim_IsBored, t + 0x67C)) return 0;
        m.call(::game::exe::fn::other::BSP_BotStateDogfightManeuver_ArmFromAim, t + 0x6A4);
        m.call(::game::exe::fn::ai::BSP_BotTaskDogfight_SwitchState, t, {t + 0x6A4});
        return 0;
    }
    if (cur == t + 0x6A4) {
        if ((uint8_t)m.call(::game::exe::fn::ai::BotStateDogfightManeuver_TargetInCone, t + 0x6A4)) m.call(::game::exe::fn::ai::BSP_BotTaskDogfight_SwitchState, t, {t + 0x67C});
        return 0;
    }
    if ((cur == t + 0x708 && m.f32(t + 0x720) < 0.0f) || (cur == t + 0x730 && m.f32(t + 0x748) < 0.0f)) {
        m.call(::game::exe::fn::other::BSP_BotStateDogfightManeuver_Expire, t + 0x6A4);
        m.call(::game::exe::fn::ai::BSP_BotTaskDogfight_SwitchState, t, {t + 0x6A4});
    }
    return 0;
}

// 009AAF30 dogfight cruise profile (slot +54h): thiscall(task); tail jumps to 0099B740
template <class M> uint32_t df_cruise_9aaf30(M& m, uint32_t t, const uint32_t*) {
    m.call(::game::exe::fn::ai::BSP_BotTask_UpdateCruiseProfileBase, t);
    if ((uint8_t)m.call(::game::exe::fn::plane::isLeader, m.u32(t + 0x3FC))) {
        uint32_t tun = m.call(::game::exe::fn::settings::tuning, 0);
        alt_slot(m, m.u32(t + 0x404) + 0x37C, 0x11, 4, 0x2D, 0x18, m.u32(tun + 0x640));
    }
    m.call(::game::exe::fn::ai::BotTaskDogfight_UpdateApproach, t + 0x3F8, {fbits(0.0f)});
    m.tail(::game::exe::fn::ai::BSP_BotTask_AbandonIfStale, t);
    return 0;
}

}  // namespace a3
