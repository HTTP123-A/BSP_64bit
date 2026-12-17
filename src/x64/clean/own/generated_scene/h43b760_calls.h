#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h43b760_types.h"

namespace game::h43b760 {

namespace exe {
inline u8 function_BF924E(Word a1) { return callVia<u8>(k3_00BF924E, game::exe::fn::other::fn_BF924E, 0, {a1}); }
}
}
