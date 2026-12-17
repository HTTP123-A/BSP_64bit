// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_state_dogfight_maneuver_expire_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_bot_state_dogfight_maneuver_expire {
namespace {
// 9A86F0
void BotStateDogfightManeuver_Expire(BotStateDogfightManeuver* self) {
    self->field_18 = 0;
    float uniformFloatRange = exe::Random_UniformFloatRange(1, 0, 1.0f);
    auto* child_4 = self->field_4.get();
    auto* unit_B4 = child_4->unit_B4.get();
    if (unit_B4 && exe::Unit_PilotTargetIs(unit_B4, child_4->unit_4)) {
        auto* child_42 = self->field_4.get();
        if (at<u8>(child_42->unit_B4, g_F876B8 * 8 + 2496) == 0 || exe::Unit_CanDropOrdnance(child_42->unit_4, 0)) {
            uniformFloatRange += uniformFloatRange;
        }
    }
    auto* child_43 = self->field_4.get();
    auto* child_14 = child_43->field_14.get();
    const float x_218 = child_14->field_218;
    if (!(x_218 > uniformFloatRange)) {
        exe::BotStateDogfightManeuver_ArmFromAim(self);
        return;
    }
    const float interpolateClamped = exe::Math_InterpolateClamped(0, 0.25f, s32(floatBits(0.4f)), -0x42333333, x_218 - uniformFloatRange);
    self->field_34 = double(child_14->field_20C) * child_43->field_24 * interpolateClamped;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BotStateDogfightManeuver_Expire), "ai_bot_state_dogfight_maneuver_expire", "BotStateDogfightManeuver_Expire", GAME_MEMBER(BotStateDogfightManeuver_Expire)},
};
extern "C" const x32::Fn k3a_009A86F0 = GAME_MEMBER(BotStateDogfightManeuver_Expire); extern "C" void k3_009A86F0(x32::Cpu& c) { k3a_009A86F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
