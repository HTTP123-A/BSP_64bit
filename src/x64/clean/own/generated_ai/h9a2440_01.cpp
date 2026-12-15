// by hand: fix_ai, 15.12.2026; the judge: weak
#include "h9a2440_calls.h"

namespace game::h9a2440 {
namespace {
// 9A2440
void BotApproachCloseToShip_DestructBody(BotApproachCloseToShip* self) {
    exe::LandSharedState_Destroy(&self->field_138);
    exe::FollowObserverMember_Destroy(&self->followed.observer);
    exe::LandSharedState_Destroy(&self->followed.shared);
    exe::LandMoveToState_Destroy(&self->field_64);
    exe::BotStateRegistry_Destroy(&self->field_50);
    self->field_0 = kTable_BotApproachCloseToShip;
    exe::ObservedOwnerBase_Destroy(&self->field_2C);
}

x32::Rep rows[] = {
    {0x9A2440, "auto_ai", "BotApproachCloseToShip_DestructBody", GAME_MEMBER(BotApproachCloseToShip_DestructBody)},
};
const bool installed = install(rows);
}  // namespace
}
