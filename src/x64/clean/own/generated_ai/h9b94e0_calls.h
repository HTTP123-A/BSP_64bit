#pragma once
#include "h9b94e0_types.h"

namespace game::h9b94e0 {

namespace exe {
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(game::exe::fn::math::turnBetween, 0, {a1, a2}); }
}
}
