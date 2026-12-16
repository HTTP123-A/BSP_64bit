// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9cbe90_calls.h"

namespace game::h9cbe90 {
namespace {
// 9CBE90
void BotTaskStrafe_DestructApproachBlock(BotTaskStrafe* self) {
    exe::LandSharedState_Destroy(&self->field_2E0);
    exe::LandSharedState_Destroy(&self->field_298);
    exe::LandSharedState_Destroy(&self->field_278);
    exe::LandSharedState_Destroy(&self->field_254);
    auto* landSharedState = &self->field_1BC;
    exe::FollowObserverMember_Destroy(&landSharedState->field_18);
    exe::LandSharedState_Destroy(landSharedState);
    auto* landSharedState2 = &self->field_124;
    exe::FollowObserverMember_Destroy(&landSharedState2->field_18);
    exe::LandSharedState_Destroy(landSharedState2);
    exe::LandMoveToState_Destroy(&self->field_E8);
    exe::BotStateRegistry_Destroy(self ? &self->field_D4 : nullptr);
    exe::CallbackOwner_Destroy(&self->field_58);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_BotTaskStrafe_DestructApproachBlock), "auto_ai", "BotTaskStrafe_DestructApproachBlock", GAME_MEMBER(BotTaskStrafe_DestructApproachBlock)},
};
const bool installed = install(rows);
}  // namespace
}
