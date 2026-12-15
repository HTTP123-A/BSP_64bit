#pragma once
#include "h41ac60_types.h"

namespace game::h41ac60 {

namespace exe {
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 Geometry_CircleSegmentIntersections(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0x4F3BA0, self, edx_, {a1, a2, a3}); }
}
}
