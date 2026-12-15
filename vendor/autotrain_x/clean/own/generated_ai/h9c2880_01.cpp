// by hand: fix_ai, 15.12.2026; the judge: weak
#include "h9c2880_calls.h"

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
    {0x9C2880, "auto_ai", "BotTaskMoveTo_DestructApproachBlock", GAME_MEMBER(BotTaskMoveTo_DestructApproachBlock)},
};
const bool installed = install(rows);
}  // namespace
}
