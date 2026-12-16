// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9a8b20_calls.h"

namespace game::h9a8b20 {
namespace {
// the heading of a direction: 0 = along z, clockwise, 0 .. 2 pi
float headingOf(float x, float z) {
    const float angle = std::atan2(double(z), double(x));
    const float heading = 1.5707964f - angle;
    return 0.0f > heading ? heading + 6.2831855f : heading;
}


float sizeOf(float x) { return x > 0.0f ? x : -x; }

// 9A8B20
// one manoeuvre of a dogfight: 0 = turn towards the target, 1 = roll over, 2 = pull up or through
void BotStateDogfightManeuver_Tick(BotStateDogfightManeuver* self, float seconds) {
    self->field_38 -= seconds;
    if (0.0f > self->field_38) {
        exe::BotStateDogfightManeuver_Expire(self);
        callVirtual(self, 1 /* Enter */);
    }
    auto* unit = self->approach->unit.get();
    if (unit->worldValid == 0) exe::EntityPose_RefreshWorld(unit);
    const bool outside = exe::Game_PointOutsideMapBounds(g_E188A8, &unit->place);
    if (self->field_3C != 0 || self->approach->field_D4 > self->field_34 || outside) {
        bool again = self->field_3C == 0 || outside;
        const double left = self->field_2C;
        if (seconds >= left) {
            self->field_2C = left + self->field_28 - seconds;
            again |= self->phase != 2;
        }
        else {
            self->field_2C = left - seconds;
        }
        if (again) {
            auto* approach = self->approach.get();
            unit = approach->unit.get();
            if (unit->worldValid == 0) exe::EntityPose_RefreshWorld(unit);
            Vec3 place{};
            const auto* aim = callVirtual<Vec3*>(approach, 0, {&place});
            Vec3 way{aim->x - unit->place.x, aim->y - unit->place.y, aim->z - unit->place.z};
            if (outside) {        // back to the middle of the map
                unit = self->approach->unit.get();
                if (unit->worldValid == 0) exe::EntityPose_RefreshWorld(unit);
                way = {-unit->place.x, unit->place.y, -unit->place.z};
            }
            approach = self->approach.get();
            if (approach->field_D8 > approach->settings->field_230 * 3.0 && !outside) {        // far away: first up to the height for the fight
                const auto* tuning = exe::GameTuning_GetSingleton(0);
                unit = self->approach->unit.get();
                if (unit->worldValid == 0) exe::EntityPose_RefreshWorld(unit);
                const float climb = tuning->field_210 - (unit->place.y + 50.0);
                self->field_20 = climb > 300.0f ? 300.0f : climb;
                self->field_24 = 500.0f;
            }
            else {
                self->field_20 = way.y;
                self->field_24 = approach->field_D8;
            }
            self->pitch = headingOf(self->field_20, self->field_24);
            self->field_20 = way.x;
            self->field_24 = way.z;
        }
        self->field_3C = 1;
        self->field_34 = 0.0f;
        self->field_38 = outside ? 16.0f : 10.0f;
    }
    if (self->field_3C == 0 && (self->approach->command->field_268 & 4)) self->field_38 = self->field_38 * 0.6f;
    const float wanted = headingOf(self->field_20, self->field_24);
    const float turn = exe::Math_SubtractWrappedAngle(callVirtualFloat(self->approach->unit.get(), 20), wanted);
    const float turnSize = sizeOf(turn);
    if (self->phase == 0) {
        if (0.87266463f > turnSize) {        // 50 degrees
            auto* command = self->approach->command.get();
            command->field_2C0 = wanted;
            command->field_2CC = 2;
            command = self->approach->command.get();
            command->field_2BC = self->pitch;
            command->field_2D0 = 2;
        }
        else if (2.1816616f > turnSize) {        // 125 degrees
            self->phase = 1;
            self->roll = turn > 0.0f ? 1.3f : -1.3f;
        }
        else {
            unit = self->approach->unit.get();
            if (unit->worldValid == 0) exe::EntityPose_RefreshWorld(unit);
            auto* approach = self->approach.get();
            const float height = unit->place.y - approach->unit->groundBelow;
            float least = exe::Math_InterpolateClamped(400.0f, 0.2f, 900.0f, 1.45f, height);
            auto* planeClass = approach->planeClass.get();
            const double speed = callVirtualFloat(approach->unit.get(), 14);
            const float share = speed / exe::PlaneClass_LevelFlightSpeed(planeClass);
            const float bySpeed = exe::Math_InterpolateClamped(1.0f, 1.45f, 1.8f, 0.2f, share);
            if (!(least > bySpeed)) least = bySpeed;
            self->phase = 1;
            const float most = exe::Math_InterpolateClamped(300.0f, 1.5f, 700.0f, 2.0f, height);
            const float roll = exe::Random_UniformFloatRange(1, least, most);
            self->roll = 0.0f > turn ? -roll : roll;
        }
    }
    if (self->phase == 1) {
        self->approach->flags &= 0xFBu;
        if (0.43633232f > exe::Math_SubtractWrappedAngle(self->approach->unit->field_C68, self->roll)) {        // 25 degrees
            self->phase = 2;
            self->roll = 0.5f > float(sizeOf(self->roll) - 1.5f) ? 1.0f : -1.0f;
        }
        else {
            auto* command = self->approach->command.get();
            command->field_2C4 = self->roll;
            command->field_2CC = 1;
            command = self->approach->command.get();
            command->field_2BC = self->pitch;
            command->field_2D0 = 2;
        }
    }
    if (self->phase == 2) {
        self->approach->flags &= 0xFBu;
        auto* command = self->approach->command.get();
        command->field_29C = 1.0f;
        command->field_2A0 = 1;
        command->field_2D0 = 0;
        const float bank = self->approach->unit->field_C68;
        command = self->approach->command.get();
        command->field_2CC = 1;
        if (self->roll >= 0.0f) {
            command->field_2C4 = bank > 0.0f ? 1.5f : -1.5f;
            if (0.5235988f > turnSize) self->phase = 0;        // 30 degrees
        }
        else {
            command->field_2C4 = 1.5707964f > sizeOf(bank) ? 0.0f : 3.1415927f;
            if (1.0471976f > turnSize) {        // 60 degrees
                const float climb = exe::Math_SubtractWrappedAngle(self->approach->unit->field_C64, self->pitch);
                if (0.5235988f > sizeOf(climb)) self->phase = 0;
            }
        }
    }
    auto* command = self->approach->command.get();
    command->field_278 = 1.0f;
    command->field_27C = 1;
    command->field_2A8 = 0.0f;
    command->field_2AC = 1;
    command->field_2D8 = 0;
    self->approach->field_DC = 1.5f;
    self->approach->field_E0 = 0.1f;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateDogfightManeuver_Tick), "auto_ai", "BotStateDogfightManeuver_Tick", GAME_MEMBER(BotStateDogfightManeuver_Tick)},
};
const bool installed = install(rows);
}  // namespace
}
