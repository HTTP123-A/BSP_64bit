// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9c7710_calls.h"

namespace game::h9c7710 {
namespace {
// 9C7710
BotTaskDiveBomb* BotTaskDiveBomb_Construct(BotTaskDiveBomb* self, s32 arg1, s32 arg2) {
    exe::BotTask_ConstructBase(self, arg1, 8);
    auto* botTaskDiveBomb = advance(self, 1016);
    exe::BotTaskDiveBomb_ConstructApproachBlock(botTaskDiveBomb, arg1, arg2);
    auto* unit_3FC = self->unit_3FC.get();
    self->side18 = kTable_BotTaskDiveBomb;
    botTaskDiveBomb->side18 = kTable_BotTaskDiveBomb_;
    self->field_4DC = kTable_BotTaskDiveBomb__;
    auto* object = exe::Unit_IsSquadronFlightLeader(unit_3FC) ? &self->field_4F0 : &self->field_52C;
    self->field_310.address = addressOf(object);
    callVirtual(object, 1);
    exe::BotApproach_BindToTask(botTaskDiveBomb, self);
    return self;
}

x32::Rep rows[] = {
    {0x9C7710, "auto_ai", "BotTaskDiveBomb_Construct", GAME_MEMBER(BotTaskDiveBomb_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
