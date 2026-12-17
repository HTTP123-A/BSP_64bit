// by hand: fix_ai, 15.12.2026; the judge: proven
#include "bot_task_move_on_path_destroy_calls.h"

namespace game::ai_bot_task_move_on_path_destroy {
namespace {
// 9BD9D0
void BotTaskMoveOnPath_Destroy(BotTaskMoveOnPath* self) {
    exe::BotApproachMoveOnPath_Destroy(self ? &self->field_3F8 : nullptr);
    exe::BotTask_DestructBase(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_BotTaskMoveOnPath_Destroy), "ai_bot_task_move_on_path_destroy", "BotTaskMoveOnPath_Destroy", GAME_MEMBER(BotTaskMoveOnPath_Destroy)},
};
const bool installed = install(rows);
}  // namespace
}
