#pragma once
#include "h9dd010_types.h"

namespace game::h9dd010 {

namespace exe {
inline Object_5* ShipAi_ObstacleNodeClosestPoint(Word self, Word a1, Word a2) { return call<Object_5*>(0x9D8A30, self, {a1, a2}); }
inline float Math_AddWrappedAngle(Word a1, Word a2) { return callFloat(0x438AA0, 0, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 Geometry_CircleSegmentIntersections(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0x4F3BA0, self, edx_, {a1, a2, a3}); }
}
}
