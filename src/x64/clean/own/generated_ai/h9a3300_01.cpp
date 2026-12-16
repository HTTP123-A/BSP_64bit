// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9a3300_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h9a3300 {
namespace {
// 9A3300
void BotApproachDepthCharge_UpdateFallLead(BotApproachDepthCharge* self) {
    auto* dropBalance2c = self->dropBalance2c.get();
    if (dropBalance2c->worldValid == 0) exe::EntityPose_RefreshWorld(dropBalance2c);
    const float dropFallTime = exe::Weapon_DropFallTime(self->dropBalance2c, dropBalance2c->field_100);
    Vec3 local{};
    auto* result = callVirtual<Vec3*>(self, 0, {&local});
    float x_4 = result->y;
    if (x_4 > 0.0f) x_4 = 0.0f;
    self->field_64 = 0.15f - x_4 * 0.02f + dropFallTime;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BotApproachDepthCharge_UpdateFallLead), "auto_ai", "BotApproachDepthCharge_UpdateFallLead", GAME_MEMBER(BotApproachDepthCharge_UpdateFallLead)},
};
extern "C" const x32::Fn k3a_009A3300 = GAME_MEMBER(BotApproachDepthCharge_UpdateFallLead); extern "C" void k3_009A3300(x32::Cpu& c) { k3a_009A3300(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
