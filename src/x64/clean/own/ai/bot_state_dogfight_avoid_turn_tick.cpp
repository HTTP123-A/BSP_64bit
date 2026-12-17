// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_state_dogfight_avoid_turn_tick_calls.h"

namespace game::ai_bot_state_dogfight_avoid_turn_tick {
namespace {
// 9A80E0
void BotStateDogfightAvoidTurn_Tick(BotTaskDogfight* self, float x1) {
    exe::BotStateDogfightAvoid_CommonTick(self, x1);
    auto* child_4 = self->field_4.get();
    if (self->field_24 != 0) {
        auto* child_18 = child_4->field_18.get();
        const float x_1E4 = child_4->field_8->field_1E4;
        child_18->field_2D0 = 2;
        child_18->field_2BC = x_1E4;
        const float x_20 = self->field_20;
        if (x_20 > 0.1f) self->field_20 = x_20 - x1 * 0.5f;
        const float x = (1.0f - x1) * self->field_1C;
        self->field_1C = x;
        auto* child_182 = self->field_4->field_18.get();
        child_182->field_2C4 = x;
        child_182->field_2CC = 1;
        auto* child_42 = self->field_4.get();
        float x_C68 = child_42->field_4->field_C68;
        if (!(x_C68 > 0.0f)) x_C68 = -x_C68;
        auto* child_183 = child_42->field_18.get();
        const float interpolateClamped = exe::Math_InterpolateClamped(0x3eb2b8c3, s32(floatBits(0.1f)), 0x3f5f66f3, self->field_20, x_C68);
        child_183->field_2A0 = 1;
        child_183->field_29C = interpolateClamped;
        child_183->field_2D0 = 0;
        return;
    }
    const float x_F8 = child_4->field_F8;
    float x_FC = child_4->field_FC;
    auto* child_184 = child_4->field_18.get();
    child_184->field_2A0 = 1;
    if (!(0.3f > x_FC)) {
        child_184->field_29C = -1.0f;
        child_184->field_2D0 = 0;
        auto* child_185 = self->field_4->field_18.get();
        child_185->field_290 = exe::Math_InterpolateClamped(0.5f, 1.0f, -0.5f, -1.0f, x_F8 / x_FC);
        child_185->field_294 = 1;
        child_185->field_2CC = 0;
        return;
    }
    child_184->field_29C = 1.0f;
    child_184->field_2D0 = 0;
    if (0.0f > x_FC) {
        auto* child_43 = self->field_4.get();
        auto* child_186 = child_43->field_18.get();
        child_186->field_290 = exe::Math_InterpolateClamped(s32(floatBits(0.8f)), 1.0f, -0x40B33333, -1.0f, x_F8 / x_FC);
        child_186->field_294 = 1;
        child_186->field_2CC = 0;
        return;
    }
    if (0.001f > x_FC) x_FC = 0.001f;
    auto* child_187 = self->field_4->field_18.get();
    child_187->field_290 = exe::Math_InterpolateClamped(s32(floatBits(0.01f)), -1.0f, -0x43DC28F6, 1.0f, x_F8 / x_FC);
    child_187->field_294 = 1;
    child_187->field_2CC = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateDogfightAvoidTurn_Tick), "ai_bot_state_dogfight_avoid_turn_tick", "BotStateDogfightAvoidTurn_Tick", GAME_MEMBER(BotStateDogfightAvoidTurn_Tick)},
};
const bool installed = install(rows);
}  // namespace
}
