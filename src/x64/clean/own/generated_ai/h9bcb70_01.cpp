// by hand: fix_ai, 15.12.2026; the judge: weak
#include "h9bcb70_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h9bcb70 {
namespace {
// 9BCB70
void BotApproachMoveOnPath_Destroy(BotApproachMoveOnPath* self) {
    exe::LandSharedState_Destroy(&self->field_104);
    exe::FollowObserverMember_Destroy(&self->followed.observer);
    exe::LandSharedState_Destroy(&self->followed.shared);
    exe::LandSharedState_Destroy(&self->field_54);
    exe::BotStateRegistry_Destroy(&self->field_40);
    self->field_0 = kTable_BotApproachMoveOnPath;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BotApproachMoveOnPath_Destroy), "auto_ai", "BotApproachMoveOnPath_Destroy", GAME_MEMBER(BotApproachMoveOnPath_Destroy)},
};
extern "C" const x32::Fn k3a_009BCB70 = GAME_MEMBER(BotApproachMoveOnPath_Destroy); extern "C" void k3_009BCB70(x32::Cpu& c) { k3a_009BCB70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
