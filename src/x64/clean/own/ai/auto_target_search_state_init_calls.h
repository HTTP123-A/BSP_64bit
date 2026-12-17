#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "auto_target_search_state_init_types.h"

namespace game::ai_auto_target_search_state_init {

namespace exe {
inline s32 AutoTarget_BuildPriorityList(Word a1, Word a2) { return callVia<s32>(k3_009F65E0, game::exe::fn::ai::BSP_AutoTarget_BuildPriorityList, 0, {a1, a2}); }
}
}
