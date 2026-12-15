#pragma once
#include "h41a200_types.h"

namespace game::h41a200 {

namespace exe {
inline float Vector2f_ReciprocalLength(Word self) { return callFloat(0x419260, self); }
inline bool AvoidZone_DeriveCornerGeometryAndWinding(Word self, Word a1) { return call<bool>(0x41A200, self, {a1}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
}
}
