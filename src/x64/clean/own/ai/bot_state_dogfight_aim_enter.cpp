// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_state_dogfight_aim_enter_calls.h"

namespace game::ai_bot_state_dogfight_aim_enter {
namespace {
// 9A75C0
bool BotStateDogfightAim_Enter(BotTaskDogfight* self) {
    self->field_18 = 0.0f;
    auto* child_14 = self->field_4->field_14.get();
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, s32(floatBits(0.8f)), s32(floatBits(1.4f)));
    auto* child_4 = self->field_4.get();
    self->field_1C = uniformFloatRange * child_14->field_210;
    auto* child_142 = child_4->field_14.get();
    const float x_24 = child_4->field_24;
    self->field_20 = double(exe::Random_UniformFloatRange(1, 0.5f, s32(floatBits(0.8f)))) * child_142->field_20C * x_24;
    self->field_24 = 0;
    self->field_25 = 0;
    return false;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateDogfightAim_Enter), "ai_bot_state_dogfight_aim_enter", "BotStateDogfightAim_Enter", GAME_MEMBER(BotStateDogfightAim_Enter)},
};
const bool installed = install(rows);
}  // namespace
}
