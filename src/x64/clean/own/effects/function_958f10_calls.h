#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "function_958f10_types.h"

namespace game::effects_function_958f10 {

namespace exe {
inline s32 function_955030(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00955030, game::exe::fn::effects::fn_955030, 0, {a1, a2, a3}); }
}
}
