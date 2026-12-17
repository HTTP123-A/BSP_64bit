#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9f69c0_types.h"

namespace game::h9f69c0 {

namespace exe {
inline s32 AutoTarget_BuildPriorityList(Word a1, Word a2) { return callVia<s32>(k3_009F65E0, game::exe::fn::ai::BSP_AutoTarget_BuildPriorityList, 0, {a1, a2}); }
}
}
