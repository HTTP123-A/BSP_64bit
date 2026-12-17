// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_task_dogfight_destruct_body_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_bot_task_dogfight_destruct_body {
namespace {
// 9AB370
void BotTaskDogfight_DestructBody(BotTaskDogfight* self) {
    auto* botTaskDogfight = !self ? nullptr : advance(self, 1016);
    exe::BotTaskDogfight_DestructApproachBlock(botTaskDogfight);
    exe::BotTask_DestructBase(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_BotTaskDogfight_DestructBody), "ai_bot_task_dogfight_destruct_body", "BotTaskDogfight_DestructBody", GAME_MEMBER(BotTaskDogfight_DestructBody)},
};
extern "C" const x32::Fn k3a_009AB370 = GAME_MEMBER(BotTaskDogfight_DestructBody); extern "C" void k3_009AB370(x32::Cpu& c) { k3a_009AB370(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
