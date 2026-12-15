// by hand: fix_ai, 15.12.2026; the judge: weak
#include "h9cf850_calls.h"

namespace game::h9cf850 {
namespace {
// 9CF850
void BotTaskTakeoff_DestructApproachBlock(BotTaskTakeoff* self) {
    exe::LandSharedState_Destroy(&self->field_C0);
    exe::LandSharedState_Destroy(&self->field_98);
    exe::LandSharedState_Destroy(&self->field_78);
    exe::LandSharedState_Destroy(&self->field_50);
    exe::BotStateRegistry_Destroy(&self->field_3C);
    self->field_0 = kTable_Vt00D21148;
}

x32::Rep rows[] = {
    {0x9CF850, "auto_ai", "BotTaskTakeoff_DestructApproachBlock", GAME_MEMBER(BotTaskTakeoff_DestructApproachBlock)},
};
const bool installed = install(rows);
}  // namespace
}
