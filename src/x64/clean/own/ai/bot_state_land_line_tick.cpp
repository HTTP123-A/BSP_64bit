// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_state_land_line_tick_calls.h"

namespace game::ai_bot_state_land_line_tick {
namespace {
// the heading of a direction: 0 = along z, clockwise, 0 .. 2 pi
float headingOf(float x, float z) {
    const float angle = std::atan2(double(z), double(x));
    const float heading = 1.5707964f - angle;
    return 0.0f > heading ? heading + 6.2831855f : heading;
}


// 9B0300
// flies along the line to the landing place: a point behind it while the plane is far, then the heading of the place itself
void BotStateLandLine_Tick(BotApproachLand* self, float) {
    auto* pilotBot = &self->pilotBot;
    auto* task = pilotBot->task.get();
    auto* unit = task->unit.get();
    auto* goal = task->bot->landingPlace.get();
    const auto refresh = [](Unit* pose) { if (pose->worldValid == 0) exe::EntityPose_RefreshWorld(pose); };
    refresh(unit);
    refresh(goal);
    const float wayX = goal->place.x - unit->place.x, wayZ = goal->place.z - unit->place.z;
    const float goalHeading = callVirtualFloat(goal, 20 /* GetHullHeading */);
    unit = pilotBot->task->unit.get();
    refresh(unit);
    float angle = 1.5707963705062866 - goalHeading;
    if (0.0f > angle) angle += 6.2831854820251465;
    float behindX = std::cos(double(angle)), behindZ = std::sin(double(angle));
    behindX *= 100.0f, behindZ *= 100.0f;
    refresh(goal);
    const float pointX = behindX + goal->place.x, pointZ = goal->place.z + behindZ;
    const float pointWayX = pointX - unit->place.x, pointWayZ = pointZ - unit->place.z;
    const float direct = headingOf(wayX, wayZ);
    float heading = headingOf(pointWayX, pointWayZ);
    const float turn = exe::Math_SubtractWrappedAngle(direct, callVirtualFloat(pilotBot->task->unit.get(), 20 /* GetHullHeading */));
    const float turnSize = turn > 0.0f ? turn : -turn;
    const float square = double(wayX) * wayX + double(wayZ) * wayZ;
    const float distance = square > 1e-10 ? float(std::sqrt(double(square))) : 0.0f;
    const float near = 1.3962634f > turnSize ? exe::Math_InterpolateClamped(0.5235988f, 40.0f, 1.3962634f, 100.0f, turnSize) : exe::Math_InterpolateClamped(1.3962634f, 100.0f, 2.6179938f, 500.0f, turnSize);
    float share = 1.0f;
    if (!(distance > near)) {
        heading = callVirtualFloat(goal, 20 /* GetHullHeading */);
        share = 0.01f;
    }
    task = pilotBot->task.get();
    Vec3 size{70.0f, 50.0f, 80.0f}, offset{}, side{}, weight{};
    exe::Bot_NearFieldUnitAvoidanceProbe(task->bot, task->unit, &size, &side, &weight, &offset, 0);
    if (std::abs(side.x) > 0.05f) {
        const float strength = -double(side.x) * weight.y * weight.z;
        const float aside = strength > 0.03f ? (double(strength) - double(0.03f)) / double(0.97f) : -0.03f > strength ? (double(0.03f) + strength) / double(0.97f) : 0.0;
        heading = exe::Math_AddWrappedAngle(heading, aside * 1.0471976f);        // at most 60 degrees
    }
    auto* command = pilotBot->task->command.get();
    command->heading = heading;
    command->field_2CC = 2;
    refresh(goal);
    task = pilotBot->task.get();
    const double ground = goal->place.y;
    const float safe = task->field_60 + task->field_3C;
    float above = 0.06f * distance, below = distance * 0.25f;
    if (!(50.0f > above)) above = 50.0f;
    if (!(50.0f > below)) below = 50.0f;
    const float highest = ground + 10.0 + above;
    const float lowest = (safe > ground ? double(safe) : ground) - (10.0 + below);
    unit = task->unit.get();
    refresh(unit);
    const float height = unit->place.y;
    exe::PilotBot_CommandPitchFromAltitude(pilotBot, lowest > height ? lowest : height > highest ? highest : height, 1.0f);
    const float slow = exe::PlaneClass_LevelFlightSpeed(pilotBot->task->unit->planeClass) * 0.9f;
    task = pilotBot->task.get();
    const float limit = task->field_4C > share ? share : task->field_4C;
    command = task->command.get();
    command->field_2B0 = 0;
    command->field_2D8 = 1;
    command->speed = (double(task->unit->planeClass->travelSpeed) - slow) * limit + slow;
    exe::landingSpeedLimit(command);
    const float turnRate = exe::GameTuning_GetSingleton(0)->field_66C;
    task = pilotBot->task.get();
    auto* steering = task->steering.get();
    steering->field_40 = turnRate;
    const float pitch = exe::PilotCommand_GetPitchTargetOrLive(task->command);
    exe::Bot_SetDirectionFromHeadingPitch(steering, heading, pitch);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateLandLine_Tick), "ai_bot_state_land_line_tick", "BotStateLandLine_Tick", GAME_MEMBER(BotStateLandLine_Tick)},
};
const bool installed = install(rows);
}  // namespace
}
