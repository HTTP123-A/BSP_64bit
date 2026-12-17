#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ship_ai_obstacle_node_clip_arc_types.h"

namespace game::ai_ship_ai_obstacle_node_clip_arc {

namespace exe {
inline Object_5* ShipAi_ObstacleNodeClosestPoint(Word self, Word a1, Word a2) { return callVia<Object_5*>(k3_009D8A30, game::exe::fn::ships::BSP_ShipAi_ObstacleNodeClosestPoint, self, {a1, a2}); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438AA0, game::exe::fn::math::addWrappedAngle, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 Geometry_CircleSegmentIntersections(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_004F3BA0, game::exe::fn::other::BSP_Geometry_CircleSegmentIntersections_004F3BA0, self, edx_, {a1, a2, a3}); }
}
}
