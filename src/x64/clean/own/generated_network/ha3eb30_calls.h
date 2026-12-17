#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ha3eb30_types.h"

namespace game::ha3eb30 {

namespace exe {
inline s32 function_A4D482(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D482, game::exe::fn::network::fn_A4D482, 0, {a1, a2, a3}); }
}
}
