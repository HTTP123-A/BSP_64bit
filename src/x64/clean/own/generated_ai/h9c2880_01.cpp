// by hand: fix_ai, 15.12.2026; the judge: weak
#include "h9c2880_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h9c2880 {
namespace {
// 9C2880
void BotTaskMoveTo_DestructApproachBlock(BotTaskMoveTo* self) {
    exe::LandSharedState_Destroy(&self->field_134);
    exe::FollowObserverMember_Destroy(&self->followed.observer);
    exe::LandSharedState_Destroy(&self->followed.shared);
    exe::LandSharedState_Destroy(&self->field_84);
    exe::BotStateRegistry_Destroy(&self->field_70);
    self->field_0 = kTable_BotApproachMoveTo;
    exe::TargetObserver_Destruct(&self->field_30);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_BotTaskMoveTo_DestructApproachBlock), "auto_ai", "BotTaskMoveTo_DestructApproachBlock", GAME_MEMBER(BotTaskMoveTo_DestructApproachBlock)},
};
extern "C" const x32::Fn k3a_009C2880 = GAME_MEMBER(BotTaskMoveTo_DestructApproachBlock); extern "C" void k3_009C2880(x32::Cpu& c) { k3a_009C2880(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
