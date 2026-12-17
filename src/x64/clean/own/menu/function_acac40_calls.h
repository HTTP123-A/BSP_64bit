#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "function_acac40_types.h"

namespace game::menu_function_acac40 {

namespace exe {
inline s32 function_AAE230(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00ACAA10, game::exe::fn::shared::fn_ACAA10, 0, {a1, a2, a3}); }
}
}
