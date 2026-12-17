#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "bot_task_make_torpedo_types.h"

namespace game::ai_bot_task_make_torpedo {

namespace exe {
inline s32 BotTaskTorpedo_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C7710, game::exe::fn::weapons::BSP_BotTaskDiveBomb_Construct, self, {a1, a2}); }
}
}
