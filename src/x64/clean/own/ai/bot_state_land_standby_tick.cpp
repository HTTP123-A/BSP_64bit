// by hand: fix_network, 15.12.2026; the judge: proven
#include "bot_state_land_standby_tick_calls.h"

namespace game::ai_bot_state_land_standby_tick {
namespace {
// 9B0FE0
void BotStateLandStandby_Tick(BotApproachLand* self, u32) {
    auto* child_0 = self->field_4.field_0.get();
    const s32 value_44 = child_0->field_44;
    auto* botApproach = &self->field_4;
    auto* p = &child_0->field_38;
    const s32 value_48 = child_0->field_48;
    Object_3 local{};
    local.field_0 = child_0->field_38.x;
    local.field_4 = p->z;
    local.field_0 = exe::BotApproach_CircleSteer(botApproach, &local, value_48, value_44, 0);
    float y = p->y;
    float x = local.field_0 - 1e+02f;
    if (0.0f > x) x = 0.0f;
    auto* child_02 = botApproach->field_0.get();
    const float x2 = child_02->entityPose_4->field_538->field_1F0 * x * 0.5f;
    local.field_0 = x2;
    float x_60 = child_02->field_60;
    if (!(x_60 > local.field_0)) x_60 = local.field_0;
    local.field_0 = x_60;
    auto* entityPose_4 = child_02->entityPose_4.get();
    float x_0 = local.field_0 + y;
    if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4);
    local.field_0 = entityPose_4->field_100;
    if (!(local.field_0 > x_0)) x_0 = local.field_0;
    local.field_0 = x_0;
    if (!(y > local.field_0)) y = x_0;
    auto* entityPose_42 = botApproach->field_0->entityPose_4.get();
    float x3{};
    if (!callVirtual<bool>(entityPose_42, 23, {16}) && !callVirtual<bool>(entityPose_42, 23, {22})) {
        x3 = 65.0f;
    }
    else {
        x3 = 4e+01f;
    }
    auto* entityPose_43 = botApproach->field_0->entityPose_4.get();
    const s32 worldValid = entityPose_43->worldValid;
    local.field_0 = x3;
    if (worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_43);
    local.field_0 = (entityPose_43->field_100 - y) / local.field_0;
    const float x_02 = local.field_0;
    const float x4 = !(0.8f > x_02) ? (!(x_02 > 1.6f) ? local.field_0 : 1.6f) : 0.8f;
    exe::PilotBot_CommandPitchFromAltitude(botApproach, y, x4);
    auto* planeClass_8 = botApproach->field_0->planeClass_8.get();
    local.field_0 = planeClass_8->travelSpeed;
    const float levelFlightSpeed = exe::PlaneClass_LevelFlightSpeed(planeClass_8);
    auto* child_03 = botApproach->field_0.get();
    auto* pilotCommand_18 = child_03->pilotCommand_18.get();
    const float x5 = local.field_0 - levelFlightSpeed;
    const float x_4C = child_03->field_4C;
    pilotCommand_18->field_2B0 = 0;
    pilotCommand_18->field_2D8 = 1;
    const float x6 = x5 * x_4C + levelFlightSpeed;
    pilotCommand_18->field_2B4 = x6;
    exe::landingSpeedLimit(pilotCommand_18);
    auto* singleton = exe::GameTuning_GetSingleton(0);
    auto* child_04 = botApproach->field_0.get();
    auto* bot_1C = child_04->bot_1C.get();
    auto* pilotCommand_182 = child_04->pilotCommand_18.get();
    bot_1C->field_40 = singleton->field_66C;
    const float pitchTargetOrLive = exe::PilotCommand_GetPitchTargetOrLive(pilotCommand_182);
    exe::Bot_SetDirectionFromHeadingPitch(bot_1C, exe::BotTask_CommandedHeading(pilotCommand_182), pitchTargetOrLive);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateLandStandby_Tick), "ai_bot_state_land_standby_tick", "BotStateLandStandby_Tick", GAME_MEMBER(BotStateLandStandby_Tick)},
};
const bool installed = install(rows);
}  // namespace
}
