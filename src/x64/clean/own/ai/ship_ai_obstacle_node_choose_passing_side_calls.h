#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ship_ai_obstacle_node_choose_passing_side_types.h"

namespace game::ai_ship_ai_obstacle_node_choose_passing_side {

namespace exe {
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
}
}
