// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_task_dive_bomb_construct_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_bot_task_dive_bomb_construct {
namespace {
// 9C7710
BotTaskDiveBomb* BotTaskDiveBomb_Construct(BotTaskDiveBomb* self, s32 arg1, s32 arg2) {
    exe::BotTask_ConstructBase(self, arg1, 8);
    auto* botTaskDiveBomb = advance(self, 1016);
    exe::BotTaskDiveBomb_ConstructApproachBlock(botTaskDiveBomb, arg1, arg2);
    auto* unit_3FC = self->unit_3FC.get();
    self->side18 = game::exe::var::rdata::rdata_D20E18;
    botTaskDiveBomb->side18 = game::exe::var::rdata::rdata_D20E10;
    self->field_4DC = game::exe::var::rdata::rdata_D20E0C;
    auto* object = exe::Unit_IsSquadronFlightLeader(unit_3FC) ? &self->field_4F0 : &self->field_52C;
    self->field_310.address = addressOf(object);
    callVirtual(object, 1);
    exe::BotApproach_BindToTask(botTaskDiveBomb, self);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_BotTaskDiveBomb_Construct), "ai_bot_task_dive_bomb_construct", "BotTaskDiveBomb_Construct", GAME_MEMBER(BotTaskDiveBomb_Construct)},
};
extern "C" const x32::Fn k3a_009C7710 = GAME_MEMBER(BotTaskDiveBomb_Construct); extern "C" void k3_009C7710(x32::Cpu& c) { k3a_009C7710(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
