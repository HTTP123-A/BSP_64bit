#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "avoid_zone_circle_arc_hit_types.h"

namespace game::ai_avoid_zone_circle_arc_hit {

namespace exe {
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline s32 Geometry_CircleSegmentIntersections(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_004F3BA0, game::exe::fn::other::BSP_Geometry_CircleSegmentIntersections_004F3BA0, self, edx_, {a1, a2, a3}); }
}
}
