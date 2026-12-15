// by hand: fix_ai, 15.12.2026; the judge: weak
#include "h9bcb70_calls.h"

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
    {0x9BCB70, "auto_ai", "BotApproachMoveOnPath_Destroy", GAME_MEMBER(BotApproachMoveOnPath_Destroy)},
};
const bool installed = install(rows);
}  // namespace
}
