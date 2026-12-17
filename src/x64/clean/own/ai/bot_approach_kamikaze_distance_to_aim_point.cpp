// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_approach_kamikaze_distance_to_aim_point_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_bot_approach_kamikaze_distance_to_aim_point {
namespace {
// 9AC0B0
float BotApproachKamikaze_DistanceToAimPoint(BotApproachKamikaze* self) {
    auto* profile = self->profile.get();
    if (profile->worldValid == 0) exe::EntityPose_RefreshWorld(profile);
    Vec3 local{};
    auto* result = callVirtual<Vec3*>(self, 0, {&local});
    const float x = result->x - profile->field_FC;
    const float x2 = result->y - profile->field_100;
    const float x3 = result->z - profile->field_104;
    const float x4 = double(x) * x + double(x2) * x2 + double(x3) * x3;
    if (!(x4 > 1e-10)) return 0.0f;
    return std::sqrt(x4);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BotApproachKamikaze_DistanceToAimPoint), "ai_bot_approach_kamikaze_distance_to_aim_point", "BotApproachKamikaze_DistanceToAimPoint", GAME_MEMBER(BotApproachKamikaze_DistanceToAimPoint)},
};
extern "C" const x32::Fn k3a_009AC0B0 = GAME_MEMBER(BotApproachKamikaze_DistanceToAimPoint); extern "C" void k3_009AC0B0(x32::Cpu& c) { k3a_009AC0B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
