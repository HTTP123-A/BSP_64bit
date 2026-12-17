#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h46f940_types.h"

namespace game::h46f940 {

namespace exe {
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
inline Vec3* Geometry_ClosestPointOnLine(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<Vec3*>(k3_0046F550, game::exe::fn::other::BSP_Geometry_ClosestPointOnLine, self, edx_, {a1, a2, a3}); }
}
}
