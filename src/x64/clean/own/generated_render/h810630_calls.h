#pragma once
#include "h810630_types.h"

namespace game::h810630 {

namespace exe {
inline float Math_AddWrappedAngle(float a, float b) { return callFloat(game::exe::fn::math::addWrappedAngle, 0, {a, b}); }
inline float Math_SubtractWrappedAngle(float a, float b) { return callFloat(game::exe::fn::math::turnBetween, 0, {a, b}); }
}
}
