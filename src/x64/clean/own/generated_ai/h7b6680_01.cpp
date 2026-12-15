// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h7b6680_calls.h"

namespace game::h7b6680 {
namespace {
// 7B6680
void BotTaskRocket_DestroyStates(BotTaskRocket* self) {
    exe::LandSharedState_Destroy(&self->field_2EC);
    exe::LandSharedState_Destroy(&self->field_29C);
    exe::LandSharedState_Destroy(&self->field_27C);
    exe::LandSharedState_Destroy(&self->field_258);
    auto* landSharedState = &self->field_1C0;
    exe::FollowObserverMember_Destroy(&landSharedState->field_18);
    exe::LandSharedState_Destroy(landSharedState);
    auto* landSharedState2 = &self->field_128;
    exe::FollowObserverMember_Destroy(&landSharedState2->field_18);
    exe::LandSharedState_Destroy(landSharedState2);
    exe::LandMoveToState_Destroy(&self->field_EC);
    exe::BotStateRegistry_Destroy(self ? &self->field_D8 : nullptr);
    exe::CallbackOwner_Destroy(&self->field_58);
}

x32::Rep rows[] = {
    {0x7B6680, "auto_ai", "BotTaskRocket_DestroyStates", GAME_MEMBER(BotTaskRocket_DestroyStates)},
};
const bool installed = install(rows);
}  // namespace
}
