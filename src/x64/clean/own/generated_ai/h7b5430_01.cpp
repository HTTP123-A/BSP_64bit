// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h7b5430_calls.h"

namespace game::h7b5430 {
namespace {
// 7B5430
void BotStateRocketAim_Tick(BotStateRocketAim* self, float seconds) {
    auto* pilotBot = &self->field_4;
    auto* approach = pilotBot->botApproachRocket_0.get();
    auto* command = approach->command.get();
    command->field_2B4 = approach->field_48;
    command->field_2B0 = 0;
    command->field_2D8 = 1;
    Vec3 aim{};
    callVirtual(pilotBot->botApproachRocket_0.get(), 0 /* AimPoint */, {&aim});
    exe::PilotBot_CommandHeadingToPoint(pilotBot, &aim);
    auto* unit = pilotBot->botApproachRocket_0->unit.get();
    if (unit->worldValid == 0) exe::EntityPose_RefreshWorld(unit);
    callVirtual(pilotBot->botApproachRocket_0.get(), 0 /* AimPoint */, {&aim});
    const Vec3 way{aim.x - unit->field_FC, aim.y - unit->field_100, aim.z - unit->field_104};
    const float flatSquared = double(way.x) * way.x + double(way.z) * way.z;
    const float flat = flatSquared > 1e-10 ? std::sqrt(flatSquared) : 0.0f;
    const float pitch = std::atan2(double(way.y), double(flat));
    command = pilotBot->botApproachRocket_0->command.get();
    command->field_2D0 = 1;
    command->field_2BC = pitch;
    // the target as the pilot sees it
    unit = pilotBot->botApproachRocket_0->unit.get();
    if (unit->clearedOnRefresh == 0) {
        exe::EntityPose_RefreshWorld(unit);
        unit->clearedOnRefresh = 1;
        exe::Matrix_BuildOrthogonalScaledAffineInverse(&unit->field_110, &unit->world);
    }
    callVirtual(pilotBot->botApproachRocket_0.get(), 0 /* AimPoint */, {&aim});
    Vec3 seen{};
    exe::Vector3f_TransformAffinePoint(&aim, &seen, &unit->field_110);
    const float squared = double(seen.y) * seen.y + double(seen.x) * seen.x + double(seen.z) * seen.z;
    const float length = squared > 1e-10 ? std::sqrt(squared) : 0.0f;
    float distance = length * 0.75f;
    if (!(distance > seen.z)) distance = seen.z;
    exe::BotApproachRocket_SetLeadFromFlightTime(pilotBot->botApproachRocket_0, distance);
    approach = pilotBot->botApproachRocket_0.get();
    const bool noRocket = approach->field_D4 == 0;
    const bool tooNear = 0.0f > seen.z || approach->field_3C > distance;
    self->noRocket = noRocket;
    self->tooNear = tooNear;
    self->field_18 -= seconds;
    if (0.0f > self->field_18 && approach->field_38 > distance && !noRocket && !tooNear) {
        Vec3 beside{seen.x, seen.y, 0.0f};
        const double off = exe::Vector3_LengthFloatThreshold(&beside);
        const auto* settings = approach->field_14.get();
        if (settings->field_110 > off / distance) {
            const s32 rocket = approach->field_D4, target = approach->field_70;
            const float homing = settings->field_108;
            const s32 offset = exe::BotApproachRocket_GetBodyAimOffset(approach, &beside);
            exe::Rocket_SetHomingTarget(rocket + 1128, target, offset, homing);
            exe::Unit_RequestOrdnanceRelease(pilotBot->botApproachRocket_0->unit);
            settings = pilotBot->botApproachRocket_0->field_14.get();
            self->field_18 = exe::Random_UniformFloatRange(1, 0.8f, 1.2f) * settings->field_10C;
        }
    }
    pilotBot->botApproachRocket_0->bot_1C->field_40 = 0.0f;
    approach = pilotBot->botApproachRocket_0.get();
    auto* bot = approach->bot_1C.get();
    exe::Bot_SetDirectionFromHeadingPitch(bot, exe::BotTask_CommandedHeading(approach->command), pitch);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateRocketAim_Tick), "auto_ai", "BotStateRocketAim_Tick", GAME_MEMBER(BotStateRocketAim_Tick)},
};
const bool installed = install(rows);
}  // namespace
}
