// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_task_rocket_destruct_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_bot_task_rocket_destruct {
namespace {
// 7B7E10
void BotTaskRocket_Destruct(BotTaskRocket* self) {
    exe::BotTaskRocket_DestroyStates(self ? &self->approach : nullptr);
    exe::BotTask_DestructBase(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_BotTaskRocket_Destruct), "ai_bot_task_rocket_destruct", "BotTaskRocket_Destruct", GAME_MEMBER(BotTaskRocket_Destruct)},
};
extern "C" const x32::Fn k3a_007B7E10 = GAME_MEMBER(BotTaskRocket_Destruct); extern "C" void k3_007B7E10(x32::Cpu& c) { k3a_007B7E10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
