// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_task_move_to_destruct_body_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_bot_task_move_to_destruct_body {
namespace {
// 9C2920
void BotTaskMoveTo_DestructBody(BotTaskMoveTo* self) {
    auto* botTaskMoveTo = !self ? nullptr : advance(self, 1016);
    exe::BotTaskMoveTo_DestructApproachBlock(botTaskMoveTo);
    exe::BotTask_DestructBase(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_BotTaskMoveTo_DestructBody), "ai_bot_task_move_to_destruct_body", "BotTaskMoveTo_DestructBody", GAME_MEMBER(BotTaskMoveTo_DestructBody)},
};
extern "C" const x32::Fn k3a_009C2920 = GAME_MEMBER(BotTaskMoveTo_DestructBody); extern "C" void k3_009C2920(x32::Cpu& c) { k3a_009C2920(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
