#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "function_bb6b60_types.h"

namespace game::scene_function_bb6b60 {

namespace exe {
inline s32 function_AAE2A0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BB6800, game::exe::fn::shared::fn_BB6800, 0, {a1, a2, a3}); }
}
}
