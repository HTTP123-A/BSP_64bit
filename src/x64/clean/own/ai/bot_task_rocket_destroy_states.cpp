// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_task_rocket_destroy_states_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_bot_task_rocket_destroy_states {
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
    {EXE_ROW(fn::weapons::BSP_BotTaskRocket_DestroyStates), "ai_bot_task_rocket_destroy_states", "BotTaskRocket_DestroyStates", GAME_MEMBER(BotTaskRocket_DestroyStates)},
};
extern "C" const x32::Fn k3a_007B6680 = GAME_MEMBER(BotTaskRocket_DestroyStates); extern "C" void k3_007B6680(x32::Cpu& c) { k3a_007B6680(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
