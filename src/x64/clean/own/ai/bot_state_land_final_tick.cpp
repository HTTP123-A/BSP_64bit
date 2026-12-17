// by hand: fix_network, 15.12.2026; the judge: proven
#include "bot_state_land_final_tick_calls.h"

namespace game::ai_bot_state_land_final_tick {
namespace {
// 9B1ED0
void BotStateLandFinal_Tick(BotApproachLand* self, float elapsed) {
    float local = elapsed;
    self->botApproachLand_4->field_B4 = 0;
    self->botApproachLand_4->field_1C->field_40 = 0.0f;
    auto* botApproachLand_4 = self->botApproachLand_4->botApproachLand_4.get();
    if (!call<bool>(u32(botApproachLand_4->field_72C->field_38), &botApproachLand_4->field_72C)) self->field_20 = 1;
    if (self->field_20 == 0) {
        exe::BotStateLandBegin_Steer(self, local);
        local = exe::BotApproachLand_MinSpeed(self->botApproachLand_4);
        auto* botApproachLand_42 = self->botApproachLand_4.get();
        const float x_5C = botApproachLand_42->field_5C;
        const s32 value_A8 = botApproachLand_42->field_A8;
        auto* singleton = exe::GameTuning_GetSingleton(0);
        auto* botApproachLand_43 = self->botApproachLand_4.get();
        const float x = singleton->field_4F0 * botApproachLand_43->field_24 * 0.4f;
        auto* singleton2 = exe::GameTuning_GetSingleton(botApproachLand_43);
        auto* botApproachLand_44 = self->botApproachLand_4.get();
        auto* command = botApproachLand_44->field_18.get();
        const float local2 = local;
        const float interpolateClamped = exe::Math_InterpolateClamped(botApproachLand_44->field_24 * singleton2->field_4EC, local2, x, (x_5C + local2) * 0.5f, value_A8);
        const float local3 = local;
        const float x_4C = botApproachLand_44->field_4C;
        command->field_2B0 = 1;
        command->field_2D8 = 1;
        const float x2 = (interpolateClamped - local3) * x_4C + local3;
        command->field_2B4 = x2;
        exe::landingSpeedLimit(command);
    }
    else {
        auto* child_182 = self->botApproachLand_4->field_18.get();
        child_182->field_29C = 0.0f;
        child_182->field_2A0 = 1;
        child_182->field_2D0 = 0;
        auto* child_183 = self->botApproachLand_4->field_18.get();
        child_183->field_2C4 = 0.0f;
        child_183->field_2CC = 1;
        auto* botApproachLand_45 = self->botApproachLand_4.get();
        float x3{};
        Object_5* child_184{};
        if (botApproachLand_45->field_30 && callVirtual<bool>(botApproachLand_45->field_30.get(), 23, {9})) {
            child_184 = self->botApproachLand_4->field_18.get();
            child_184->field_278 = 0.0f;
            x3 = 1.0f;
        }
        else {
            child_184 = self->botApproachLand_4->field_18.get();
            child_184->field_278 = 0.0f;
            x3 = 0.2f;
        }
        child_184->field_27C = 1;
        child_184->field_2A8 = x3;
        child_184->field_2AC = 1;
        child_184->field_2D8 = 0;
    }
    auto* botApproachLand_46 = self->botApproachLand_4->botApproachLand_4.get();
    if (botApproachLand_46->field_BF8 != 0 && botApproachLand_46->airOpsHolder_BF4) {
        const bool gearIsDown = exe::Plane_GearIsDown(botApproachLand_46);
        if (!gearIsDown) {
            auto* botApproachLand_47 = self->botApproachLand_4->botApproachLand_4.get();
            if (botApproachLand_47->field_C8 == gearIsDown) exe::EntityPose_RefreshWorld(botApproachLand_47);
            auto* botApproachLand_48 = self->botApproachLand_4.get();
            auto* botApproachLand_49 = botApproachLand_48->botApproachLand_4.get();
            auto* airOpsHolder = botApproachLand_49->field_BF8 == 0 ? nullptr : botApproachLand_49->airOpsHolder_BF4.get();
            exe::AirOpsHolder_OverRunway(airOpsHolder, &botApproachLand_47->field_FC, &local);
            const float x_1FC = botApproachLand_48->botApproachLand_4->field_538->field_1FC;
            if (x_1FC + x_1FC > local) part<u8>(self->field_18, 0) = 1;
            if (-5.0f > botApproachLand_48->field_94) part<u8>(self->field_18, 0) = 1;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateLandFinal_Tick), "ai_bot_state_land_final_tick", "BotStateLandFinal_Tick", GAME_MEMBER(BotStateLandFinal_Tick)},
};
const bool installed = install(rows);
}  // namespace
}
