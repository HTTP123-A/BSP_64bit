#pragma once
#include "h9d84e0_types.h"

namespace game::h9d84e0 {

namespace exe {
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
}
}
