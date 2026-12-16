// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h9bd9d0_calls.h"

namespace game::h9bd9d0 {
namespace {
// 9BD9D0
void BotTaskMoveOnPath_Destroy(BotTaskMoveOnPath* self) {
    exe::BotApproachMoveOnPath_Destroy(self ? &self->field_3F8 : nullptr);
    exe::BotTask_DestructBase(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_BotTaskMoveOnPath_Destroy), "auto_ai", "BotTaskMoveOnPath_Destroy", GAME_MEMBER(BotTaskMoveOnPath_Destroy)},
};
const bool installed = install(rows);
}  // namespace
}
