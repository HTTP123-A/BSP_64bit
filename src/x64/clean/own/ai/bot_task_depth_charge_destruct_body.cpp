// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_task_depth_charge_destruct_body_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_bot_task_depth_charge_destruct_body {
namespace {
// 9A67C0
void BotTaskDepthCharge_DestructBody(BotTaskDepthCharge* self) {
    exe::BotTaskDepthCharge_DestructApproachBlock(self ? &self->approach : nullptr);
    exe::BotTask_DestructBase(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_BotTaskDepthCharge_DestructBody), "ai_bot_task_depth_charge_destruct_body", "BotTaskDepthCharge_DestructBody", GAME_MEMBER(BotTaskDepthCharge_DestructBody)},
};
extern "C" const x32::Fn k3a_009A67C0 = GAME_MEMBER(BotTaskDepthCharge_DestructBody); extern "C" void k3_009A67C0(x32::Cpu& c) { k3a_009A67C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
