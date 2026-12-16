// by hand: fix_ai, 15.12.2026; the judge: weak
#include "h9af610_calls.h"

namespace game::h9af610 {
namespace {
// 9AF610
void BotTaskKamikaze_DestructBody(BotTaskKamikaze* self) {
    auto* botTaskKamikaze = !self ? nullptr : advance(self, 1016);
    exe::BotTaskKamikaze_DestructApproachBlock(botTaskKamikaze);
    exe::BotTask_DestructBase(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_BotTaskKamikaze_DestructBody), "auto_ai", "BotTaskKamikaze_DestructBody", GAME_MEMBER(BotTaskKamikaze_DestructBody)},
};
const bool installed = install(rows);
}  // namespace
}
