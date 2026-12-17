// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_approach_steer_to_point_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_bot_approach_steer_to_point {
namespace {
// 9F9D90
void BotApproach_SteerToPoint(BotApproach* self, Object_2* point) {
    auto* entityPose_4 = self->field_0->entityPose_4.get();
    if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4);
    float x = 1.5707964f - float(std::atan2(double(point->field_4 - entityPose_4->field_104), double(point->field_0 - entityPose_4->field_FC)));
    if (0.0f > x) x += 6.2831855f;
    auto* child_18 = self->field_0->field_18.get();
    child_18->field_2C0 = x;
    child_18->field_2CC = 2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BotApproach_SteerToPoint), "ai_bot_approach_steer_to_point", "BotApproach_SteerToPoint", GAME_MEMBER(BotApproach_SteerToPoint)},
};
extern "C" const x32::Fn k3a_009F9D90 = GAME_MEMBER(BotApproach_SteerToPoint); extern "C" void k3_009F9D90(x32::Cpu& c) { k3a_009F9D90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
