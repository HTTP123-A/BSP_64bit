// by hand: fix_network, 15.12.2026; the judge: proven
#include "bot_approach_circle_steer_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_bot_approach_circle_steer {
namespace {
// 9FBB20
float BotApproach_CircleSteer(BotApproach* self, Circle2D* circle2D, float x2, s32 arg3, Object_3* object) {
    auto* entityPose_4 = self->field_0->entityPose_4.get();
    if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4);
    const float x_FC = entityPose_4->field_FC;
    const float x_104 = entityPose_4->field_104;
    const float x_0 = circle2D->field_0;
    const float x = x_FC - x_0;
    const float x_4 = circle2D->field_4;
    const float x3 = x_104 - x_4;
    const float x4 = x3 * x3 + x * x;
    const float x5 = !(x4 > 1e-10) ? 0.0f : std::sqrt(x4);
    const float x6 = x / x5;
    const float x7 = x3 / x5;
    const float x8 = x5 / x2;
    if (0.001f > x5) return x2;
    auto* child_0 = self->field_0.get();
    Object_4 local{};
    local.field_0 = x_FC;
    const float x9 = x2 - x5;
    local.field_4 = x_104;
    const float x_340 = child_0->entityPose_4->field_340;
    float x10 = x_340 + x_340;
    if (1e+01f > x10) x10 = 1e+01f;
    float x11 = !(x9 >= 0.0f) ? -x9 : x9 * 0.9f;
    if (x10 > x11) x11 = x10;
    const float x12 = x11 + x2;
    local.field_0 = x_0 + x6 * x12;
    local.field_4 = x_4 + x12 * x7;
    struct { Object_5 part; u8 rest[4]; } local2_{};
    Object_5& local2 = local2_.part;
    exe::Circle2D_TangentPointsFrom(circle2D, &local, x2, &local2, &local2.field_8);
    const s32 value = u8(arg3);
    const bool yes = u8(value) != 0;
    const float x13 = at<float>(&local2, yes * 8) - x_FC;
    const float x14 = at<float>(&local2, yes * 8 + 4) - x_104;
    float x15 = self->field_0->entityPose_4->field_340 * 0.4f;
    auto* singleton = exe::GameTuning_GetSingleton(0);
    if (1.0f > x15) x15 = 1.0f;
    float x16 = singleton->pilotGeneralMoveCircleFollowedDist * x15 / x2;
    auto* p = &exe::GameTuning_GetSingleton(singleton)->pilotGeneralMoveCircleMaxAngle;
    auto* singleton2 = exe::GameTuning_GetSingleton(0);
    const float pilotGeneralMoveCircleMinAngle = singleton2->pilotGeneralMoveCircleMinAngle;
    if (pilotGeneralMoveCircleMinAngle > x16) {
        x16 = pilotGeneralMoveCircleMinAngle;
    }
    else {
        const float p2 = *p;
        if (x16 > p2) x16 = p2;
    }
    if (u8(value) != 0) x16 *= -1.0f;
    const float x17 = std::sin(x16);
    const float x18 = std::cos(x16);
    const float x19 = circle2D->field_0 + (x18 * x6 + -x7 * x17) * x2 - x_FC;
    const float x20 = circle2D->field_4 + x2 * (x18 * x7 + x17 * x6) - x_104;
    float x21 = (x8 - 1.0f) / 0.2f;
    if (0.0f > x21) {
        x21 = 0.0f;
    }
    else if (x21 > 1.0f) x21 = 1.0f;
    auto* child_18 = self->field_0->field_18.get();
    const float x22 = 1.0f - x21;
    const float x23 = x13 * x21 + x19 * x22;
    const float x24 = x21 * x14 + x22 * x20;
    child_18->field_2C0 = std::atan2(x23, x24);
    child_18->field_2CC = 2;
    if (object) {
        local.field_0 = x_FC + x23;
        local.field_4 = x_104 + x24;
        object->field_0 = local.field_0;
        object->field_4 = local.field_4;
    }
    const float x25 = x5 - x2;
    if (!(x25 > 0.0f)) return -0.0f - x25;
    return x25;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BotApproach_CircleSteer), "ai_bot_approach_circle_steer", "BotApproach_CircleSteer", GAME_MEMBER(BotApproach_CircleSteer)},
};
extern "C" const x32::Fn k3a_009FBB20 = GAME_MEMBER(BotApproach_CircleSteer); extern "C" void k3_009FBB20(x32::Cpu& c) { k3a_009FBB20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
