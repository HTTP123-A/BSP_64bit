// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9ac0b0_calls.h"

namespace game::h9ac0b0 {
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
    {0x9AC0B0, "auto_ai", "BotApproachKamikaze_DistanceToAimPoint", GAME_MEMBER(BotApproachKamikaze_DistanceToAimPoint)},
};
const bool installed = install(rows);
}  // namespace
}
