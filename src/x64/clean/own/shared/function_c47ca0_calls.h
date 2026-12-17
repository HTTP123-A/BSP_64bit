#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "function_c47ca0_types.h"

namespace game::shared_function_c47ca0 {

namespace exe {
inline float Math_SqrtFloat(Word a1) { return callFloatVia(k3_004011D0, game::exe::fn::other::BSP_Math_SqrtFloat, 0, {a1}); }
}
}
