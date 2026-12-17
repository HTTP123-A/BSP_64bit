#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h41a200_types.h"

namespace game::h41a200 {

namespace exe {
inline float Vector2f_ReciprocalLength(Word self) { return callFloatVia(k3_00419260, game::exe::fn::other::BSP_Vector2f_ReciprocalLength, self); }
inline bool AvoidZone_DeriveCornerGeometryAndWinding(Word self, Word a1) { return callVia<bool>(k3_0041A200, game::exe::fn::ai::BSP_AvoidZone_DeriveCornerGeometryAndWinding, self, {a1}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
}
}
