// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9c5180_calls.h"

namespace game::h9c5180 {
namespace {
// the heading of a direction: 0 = along z, clockwise, 0 .. 2 pi
float headingOf(float x, float z) {
    const float angle = std::atan2(double(z), double(x));
    const float heading = 1.5707964f - angle;
    return 0.0f > heading ? heading + 6.2831855f : heading;
}


float lengthOf(float x, float z) {
    const float square = double(x) * x + double(z) * z;
    return square > 1e-10 ? float(std::sqrt(double(square))) : 0.0f;
}
float sizeOf(float x) { return x > 0.0f ? x : -x; }
float zeroToOne(float x) { return 0.0f > x ? 0.0f : x > 1.0f ? 1.0f : x; }
Unit* refreshed(const Ref<Unit>& ref) {
    auto* unit = ref.get();
    if (unit->worldValid == 0) exe::EntityPose_RefreshWorld(unit);
    return unit;
}

// 9C5180
// the last glide of a dive bomber: holds the course to the target and lets the bombs go
void BotStateDiveBombAimGlide_Tick(BotTaskDiveBomb* self, float seconds) {
    if (self->releaseWait >= 0.0f) self->releaseWait -= seconds;
    const float aimHeading = exe::BotDiveBomb_AimHeading(self);
    const auto aimPoint = [](BotTask* task, Vec3& place) { return callVirtual<Vec3*>(task, 0, {&place}); };
    Vec3 place{}, place2{}, place3{};
    auto* task = self->task.get();
    const auto* unit = refreshed(task->unit);
    const auto* aim = aimPoint(task, place);
    const float wayX = aim->x - unit->place.x, wayZ = aim->z - unit->place.z;
    unit = refreshed(self->task->unit);
    task = self->task.get();
    const float flownX = task->glideStart.x - unit->place.x, flownZ = task->glideStart.z - unit->place.z;
    aim = aimPoint(task, place2);
    const float glideX = aim->x - task->glideStart.x, glideZ = aim->z - task->glideStart.z;
    task = self->task.get();
    unit = refreshed(task->unit);
    const float unitHeight = unit->place.y;
    const float height = unitHeight - aimPoint(task, place3)->y;
    const float distance = lengthOf(wayX, wayZ), flown = lengthOf(flownX, flownZ), glide = lengthOf(glideX, glideZ);
    const float share = distance / flown;
    const float heading = headingOf(wayX, wayZ);
    const float turn = exe::Math_SubtractWrappedAngle(heading, aimHeading);
    const float turnSize = sizeOf(turn);
    task = self->task.get();
    if (140.0f > glide) {
        task->field_CC = 3;
        auto* command = self->task->command.get();
        command->field_2C4 = 0.0f;
        command->field_2CC = 1;
        command = self->task->command.get();
        command->field_284 = turn * 8.0f;
        command->field_288 = 1;
        command->field_2D4 = 0;
    }
    else {
        task->command->field_2C0 = heading;
        task->command->field_2CC = 2;
        const float strength = exe::Math_InterpolateClamped(100.0f, 1.0f, 250.0f, 1.5f, glide);
        self->task->command->field_2E8 = strength;
    }
    task = self->task.get();
    const float releaseHeight = task->settings->field_40 * task->field_A8;
    float ahead = std::abs(distance - flown);
    if (1.0f > ahead) ahead = 1.0f;
    float dive = (double(releaseHeight) - height) / ahead;
    dive = std::atan(double(dive));
    if (dive > task->planeClass->steepestDive) dive = task->planeClass->steepestDive;
    const float pitchByWay = exe::Math_InterpolateClamped(0.75f, -1.0f, 1.15f, dive, share);
    const float pitchByHeight = exe::Math_InterpolateClamped(releaseHeight * 0.7f, 0.0f, 1.1f * releaseHeight, -1.0f, height);
    task->command->field_2BC = pitchByWay > pitchByHeight ? pitchByWay : pitchByHeight;
    task->command->field_2D0 = 2;
    auto* command = self->task->command.get();
    const auto* settings = self->task->settings.get();
    const float throttle = exe::Math_InterpolateClamped(0.8f, settings->field_48, 1.3f, settings->field_44, share);
    command->field_278 = zeroToOne(throttle);
    command->field_27C = 1;
    command->field_2A8 = zeroToOne(-throttle);
    command->field_2AC = 1;
    command->field_2D8 = 0;
    if (0.0f > self->releaseWait && 0.5235988f > turnSize && releaseHeight + 50.0 > height && 120.0f > sizeOf(flown - distance)) {
        const double lead = self->field_20;
        const float along = float(std::cos(double(turnSize))) * double(flown);
        const float missed = double(distance) - along + lead + 5.0;
        if (lead > missed && missed > -lead * 3.0) {
            const s32 bombs = std::min(exe::Unit_CountRemainingOrdnanceRounds(self->task->unit), 2);
            for (s32 i = 0; i < bombs; ++i) {
                exe::Unit_RequestOrdnanceRelease(self->task->unit);
                --self->task->field_2C;
            }
            self->releaseWait = exe::Random_UniformFloatRange(1, 0.2f, 0.5f);
            self->field_20 = self->task->field_A4 * double(0.35f) + self->field_20;
        }
    }
    if (turnSize > 1.5f || (0.6f > share && 0.0f > self->task->unit->field_C64 && pitchByHeight > pitchByWay)) self->finished = 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateDiveBombAimGlide_Tick), "auto_ai", "BotStateDiveBombAimGlide_Tick", GAME_MEMBER(BotStateDiveBombAimGlide_Tick)},
};
const bool installed = install(rows);
}  // namespace
}
