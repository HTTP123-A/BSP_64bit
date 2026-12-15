#pragma once
#include "h810630_types.h"

namespace game::h810630 {

namespace exe {
inline float Math_AddWrappedAngle(float a, float b) { return callFloat(0x438AA0, 0, {a, b}); }
inline float Math_SubtractWrappedAngle(float a, float b) { return callFloat(0x438B10, 0, {a, b}); }
}
}
