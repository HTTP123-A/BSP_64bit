#pragma once
#include "h422500_types.h"

namespace game::h422500 {

namespace exe {
inline bool AvoidZoneManager_SegmentHitPoint(Word self, Word a1, Word a2, Word a3, Word a4) { return call<bool>(0x417EF0, self, {a1, a2, a3, a4}); }
inline float Vector2f_ReciprocalLength(Word self) { return callFloat(0x419260, self); }
inline AvoidZoneManager* AvoidZoneManager_GetSingleton(Word self) { return call<AvoidZoneManager*>(0x4218E0, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
}
}
