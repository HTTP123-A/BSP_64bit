// by hand: like, 15.12.2026; the judge: proven
#include "bot_task_make_torpedo_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_bot_task_make_torpedo {
namespace {
// 9C8C70
s32 BotTask_MakeTorpedo(BotTask* self, s32 extra) {
    auto* allocate2 = as<BotTaskTorpedo>(allocate(2016u));
    if (!allocate2) return 0;
    return exe::BotTaskTorpedo_Construct(allocate2, self, extra);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_BotTask_MakeDiveBomb), "ai_bot_task_make_torpedo", "BotTask_MakeTorpedo", GAME_REGISTERS(BotTask_MakeTorpedo)},
};
extern "C" const x32::Fn k3a_009C8C70 = GAME_REGISTERS(BotTask_MakeTorpedo); extern "C" void k3_009C8C70(x32::Cpu& c) { k3a_009C8C70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
