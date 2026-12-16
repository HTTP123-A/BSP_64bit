#pragma once
#include "hc47ca0_types.h"

namespace game::hc47ca0 {

namespace exe {
inline float Math_SqrtFloat(Word a1) { return callFloat(game::exe::fn::other::BSP_Math_SqrtFloat, 0, {a1}); }
}
}
