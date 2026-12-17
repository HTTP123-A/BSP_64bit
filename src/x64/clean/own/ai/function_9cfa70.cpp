// by hand: fix_ai, 15.12.2026; the judge: proven
#include "function_9cfa70_calls.h"

namespace game::ai_function_9cfa70 {
namespace {
// 9CFA70
BotTaskTakeoff* function_9CFA70(TakeoffTask* self, u32 arg1) {
    auto* botTaskTakeoff = as<BotTaskTakeoff>(advance(self, -1076));
    exe::BotTaskTakeoff_DestructBody(botTaskTakeoff);
    if (arg1 & 1) exe::free(botTaskTakeoff);
    return botTaskTakeoff;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::function_9CFA70), "ai_function_9cfa70", "function_9CFA70", GAME_MEMBER(function_9CFA70)},
};
const bool installed = install(rows);
}  // namespace
}
