#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "function_bb6440_types.h"

namespace game::scene_function_bb6440 {

namespace exe {
inline s32 function_AAE230(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BB5EA0, game::exe::fn::shared::fn_BB5EA0, 0, {a1, a2, a3}); }
}
}
