// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9c2920_calls.h"

namespace game::h9c2920 {
namespace {
// 9C2920
void BotTaskMoveTo_DestructBody(BotTaskMoveTo* self) {
    auto* botTaskMoveTo = !self ? nullptr : advance(self, 1016);
    exe::BotTaskMoveTo_DestructApproachBlock(botTaskMoveTo);
    exe::BotTask_DestructBase(self);
}

x32::Rep rows[] = {
    {0x9C2920, "auto_ai", "BotTaskMoveTo_DestructBody", GAME_MEMBER(BotTaskMoveTo_DestructBody)},
};
const bool installed = install(rows);
}  // namespace
}
