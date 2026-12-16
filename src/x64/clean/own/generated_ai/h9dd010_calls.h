#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9dd010_types.h"

namespace game::h9dd010 {

namespace exe {
inline Object_5* ShipAi_ObstacleNodeClosestPoint(Word self, Word a1, Word a2) { return callVia<Object_5*>(k3_009D8A30, 0x9D8A30, self, {a1, a2}); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 Geometry_CircleSegmentIntersections(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_004F3BA0, 0x4F3BA0, self, edx_, {a1, a2, a3}); }
}
}
