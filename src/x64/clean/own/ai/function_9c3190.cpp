// by hand: fix_ai, 15.12.2026; the judge: proven
#include "function_9c3190_calls.h"

namespace game::ai_function_9c3190 {
namespace {
// 9C3190
BotTaskMoveTo* function_9C3190(BotTaskMoveTo* self, u32 arg1) {
    auto* botTaskMoveTo = advance(self, -1016);
    exe::BotTaskMoveTo_DestructBody(botTaskMoveTo);
    if (arg1 & 1) exe::free(botTaskMoveTo);
    return botTaskMoveTo;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::function_9C3190), "ai_function_9c3190", "function_9C3190", GAME_MEMBER(function_9C3190)},
};
const bool installed = install(rows);
}  // namespace
}
