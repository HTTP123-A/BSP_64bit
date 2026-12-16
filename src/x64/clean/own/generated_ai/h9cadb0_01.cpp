// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9cadb0_calls.h"

namespace game::h9cadb0 {
namespace {
// the heading of a direction: 0 = along z, clockwise, 0 .. 2 pi
float headingOf(float x, float z) {
    const float angle = std::atan2(double(z), double(x));
    const float heading = 1.5707964f - angle;
    return 0.0f > heading ? heading + 6.2831855f : heading;
}



// 9CADB0
// flies at the target and leaves its line for planes that are too near
void BotStateStrafeAttackRun_Tick(BotStateStrafeAttackRun* self, float seconds) {
    auto* pilotBot = &self->field_4;
    auto* approach = pilotBot->botApproachStrafe_0.get();
    auto* pose = approach->entityPose_4.get();
    if (pose->worldValid == 0) exe::EntityPose_RefreshWorld(pose);
    Vec3 place{};
    const auto* aim = callVirtual<Vec3*>(approach, 0 /* GetTargetPoint */, {&place});
    const float heading = headingOf(aim->x - pose->field_FC, aim->z - pose->field_104);
    if (seconds >= self->field_1C) {
        self->field_1C = double(self->field_18) - seconds + self->field_1C;
        Vec3 size{100.0f, 60.0f, 120.0f}, offset{}, side{}, weight{};
        approach = pilotBot->botApproachStrafe_0.get();
        exe::Bot_NearFieldUnitAvoidanceProbe(approach->bot_C, approach->entityPose_4, &size, &side, &weight, &offset, 0);
        const float strength = -double(side.x) * weight.y * weight.z;
        self->field_20 = strength * 0.5235988f;        // 30 degrees
    }
    else {
        self->field_1C -= seconds;
    }
    const float wanted = exe::Math_AddWrappedAngle(heading, self->field_20);
    auto* command = pilotBot->botApproachStrafe_0->pilotCommand_18.get();
    command->field_2C0 = wanted;
    command->field_2CC = 2;
    const float distance = exe::BotApproachStrafe_HorizontalDistanceToAim(pilotBot->botApproachStrafe_0);
    auto* tuning = exe::GameTuning_GetSingleton(0);
    pose = pilotBot->botApproachStrafe_0->entityPose_4.get();
    if (pose->worldValid == 0) exe::EntityPose_RefreshWorld(pose);
    float below = double(tuning->field_210) * 0.9f - pose->field_100;
    if (0.0f > below) below = 0.0f;
    else if (below > 400.0f) below = 400.0f;
    float away = exe::GameTuning_GetSingleton(0)->field_658;
    if (away > distance) away = distance;
    approach = pilotBot->botApproachStrafe_0.get();
    const float steepness = exe::Math_InterpolateClamped(0.1f, 0.3f, 0.5f, 1.0f, below / away);
    exe::PilotBot_CommandCruiseAltitude(pilotBot, approach->field_40, approach->field_38, distance, steepness);
    command = pilotBot->botApproachStrafe_0->pilotCommand_18.get();
    command->field_278 = 0.98f;
    command->field_27C = 1;
    command->field_2A8 = 0.0f;
    command->field_2AC = 1;
    command->field_2D8 = 0;
    const float turnRate = exe::GameTuning_GetSingleton(0)->field_670;
    pilotBot->botApproachStrafe_0->bot_1C->field_40 = turnRate;
    approach = pilotBot->botApproachStrafe_0.get();
    command = approach->pilotCommand_18.get();
    auto* bot = approach->bot_1C.get();
    const float pitch = exe::PilotCommand_GetPitchTargetOrLive(command);
    exe::Bot_SetDirectionFromHeadingPitch(bot, exe::BotTask_CommandedHeading(command), pitch);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateStrafeAttackRun_Tick), "auto_ai", "BotStateStrafeAttackRun_Tick", GAME_MEMBER(BotStateStrafeAttackRun_Tick)},
};
const bool installed = install(rows);
}  // namespace
}
