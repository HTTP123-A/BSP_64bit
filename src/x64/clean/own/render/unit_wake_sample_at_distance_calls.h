#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "unit_wake_sample_at_distance_types.h"

namespace game::render_unit_wake_sample_at_distance {

namespace exe {
inline float Math_AddWrappedAngle(float a, float b) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a, b}); }
inline float Math_SubtractWrappedAngle(float a, float b) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a, b}); }
}
}
