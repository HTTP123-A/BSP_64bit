// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_condition_turn_to_test_calls.h"

namespace game::ai_bot_condition_turn_to_test {
namespace {
// 996270
s32 BotConditionTurnTo_Test(BotConditionTurnTo* self) {
    auto* entityPose_18 = self->entityPose_18.get();
    if (entityPose_18->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_18);
    const float x = self->field_1C - entityPose_18->field_FC;
    const float x2 = self->field_24 - entityPose_18->field_104;
    const float subtractWrappedAngle = exe::Math_SubtractWrappedAngle(float(std::atan2(double(x), double(x2))), callVirtualFloat(self->entityPose_18.get(), 20));
    if (!(self->field_28 > std::fabs(subtractWrappedAngle))) return 0;
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotConditionTurnTo_Test), "ai_bot_condition_turn_to_test", "BotConditionTurnTo_Test", GAME_MEMBER(BotConditionTurnTo_Test)},
};
const bool installed = install(rows);
}  // namespace
}
