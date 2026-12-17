// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_task_drop_kamikaze_destruct_body_calls.h"

namespace game::ai_bot_task_drop_kamikaze_destruct_body {
namespace {
// 9AEB80
void BotTaskDropKamikaze_DestructBody(BotTaskDropKamikaze* self) {
    auto* botTaskDropKamikaze = !self ? nullptr : advance(self, 1016);
    exe::BotTaskDropKamikaze_DestructApproachBlock(botTaskDropKamikaze);
    exe::BotTask_DestructBase(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_BotTaskDropKamikaze_DestructBody), "ai_bot_task_drop_kamikaze_destruct_body", "BotTaskDropKamikaze_DestructBody", GAME_MEMBER(BotTaskDropKamikaze_DestructBody)},
};
const bool installed = install(rows);
}  // namespace
}
