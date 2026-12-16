// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9a71e0_calls.h"

namespace game::h9a71e0 {
namespace {
// the heading of a direction: 0 = along z, clockwise, 0 .. 2 pi
float headingOf(float x, float z) {
    const float angle = std::atan2(double(z), double(x));
    const float heading = 1.5707964f - angle;
    return 0.0f > heading ? heading + 6.2831855f : heading;
}


// 9A71E0
// flies at the target and leaves its line for planes that are too near
void BotStateDogfightAttackRun_Tick(BotStateDogfightAttackRun* self, float seconds) {
    auto* pilotBot = &self->field_4;
    auto* approach = pilotBot->field_0.get();
    auto* pose = approach->entityPose_4.get();
    if (pose->worldValid == 0) exe::EntityPose_RefreshWorld(pose);
    Vec3 place{};
    const auto* aim = callVirtual<Vec3*>(approach, 0, {&place});
    const float heading = headingOf(aim->x - pose->field_FC, aim->z - pose->field_104);
    if (seconds >= self->field_1C) {
        self->field_1C = double(self->field_18) - seconds + self->field_1C;
        Vec3 size{100.0f, 60.0f, 120.0f}, offset{}, side{}, weight{};
        approach = pilotBot->field_0.get();
        exe::Bot_NearFieldUnitAvoidanceProbe(approach->bot_C, approach->entityPose_4, &size, &side, &weight, &offset, 0);
        const float strength = -double(side.x) * weight.y * weight.z;
        self->field_20 = strength * 0.5235988f;        // 30 degrees
    }
    else {
        self->field_1C -= seconds;
    }
    const float wanted = exe::Math_AddWrappedAngle(heading, self->field_20);
    auto* command = pilotBot->field_0->pilotCommand_18.get();
    command->field_2C0 = wanted;
    command->field_2CC = 2;
    approach = pilotBot->field_0.get();
    float distance = approach->field_D8;
    if (distance > 2000.0f) distance = 2000.0f;
    pose = approach->entityPose_4.get();
    if (pose->worldValid == 0) exe::EntityPose_RefreshWorld(pose);
    float below = 1400.0f - pose->field_100;
    if (50.0f > below) below = 50.0f;
    const float steepness = exe::Math_InterpolateClamped(0.1f, 0.35f, 0.4f, 1.0f, below / distance);
    exe::PilotBot_CommandPitchFromAltitude(pilotBot, pilotBot->field_0->bot_C->field_394, steepness);
    command = pilotBot->field_0->pilotCommand_18.get();
    command->field_278 = 0.98f;
    command->field_27C = 1;
    command->field_2A8 = 0.0f;
    command->field_2AC = 1;
    command->field_2D8 = 0;
    const float turnRate = exe::GameTuning_GetSingleton(1)->field_670;
    pilotBot->field_0->bot_1C->field_40 = turnRate;
    approach = pilotBot->field_0.get();
    command = approach->pilotCommand_18.get();
    auto* bot = approach->bot_1C.get();
    const float pitch = exe::PilotCommand_GetPitchTargetOrLive(command);
    exe::Bot_SetDirectionFromHeadingPitch(bot, exe::BotTask_CommandedHeading(command), pitch);
    pilotBot->field_0->field_DC = 1.0f;
    pilotBot->field_0->field_E0 = 0.1f;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateDogfightAttackRun_Tick), "auto_ai", "BotStateDogfightAttackRun_Tick", GAME_MEMBER(BotStateDogfightAttackRun_Tick)},
};
const bool installed = install(rows);
}  // namespace
}
