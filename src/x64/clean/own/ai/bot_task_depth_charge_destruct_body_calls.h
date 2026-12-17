#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "bot_task_depth_charge_destruct_body_types.h"

namespace game::ai_bot_task_depth_charge_destruct_body {

namespace exe {
inline s32 BotTaskDepthCharge_DestructApproachBlock(Word self) { return callVia<s32>(k3_009A4680, game::exe::fn::ai::BSP_BotTaskDepthCharge_DestructApproachBlock, self); }
inline s32 BotTask_DestructBase(Word self) { return callVia<s32>(k3_007B4030, game::exe::fn::ai::BSP_BotTask_DestructBase_007b4030, self); }
}
}
