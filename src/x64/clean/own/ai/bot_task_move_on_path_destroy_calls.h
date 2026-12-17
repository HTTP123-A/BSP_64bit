#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "bot_task_move_on_path_destroy_types.h"

namespace game::ai_bot_task_move_on_path_destroy {

namespace exe {
inline s32 BotApproachMoveOnPath_Destroy(Word self) { return callVia<s32>(k3_009BCB70, game::exe::fn::other::BSP_BotApproachMoveOnPath_Destroy, self); }
inline s32 BotTask_DestructBase(Word self) { return callVia<s32>(k3_007B4030, game::exe::fn::ai::BSP_BotTask_DestructBase_007b4030, self); }
}
}
