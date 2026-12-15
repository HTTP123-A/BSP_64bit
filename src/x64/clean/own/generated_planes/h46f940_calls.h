#pragma once
#include "h46f940_types.h"

namespace game::h46f940 {

namespace exe {
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline Vec3* Geometry_ClosestPointOnLine(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<Vec3*>(0x46F550, self, edx_, {a1, a2, a3}); }
}
}
