#pragma once
#include "hc4de40_types.h"

namespace game::hc4de40 {

namespace exe {
inline float Math_AbsFloat(Word a1) { return callFloat(0x401170, 0, {a1}); }
inline float Math_SqrtFloat(Word a1) { return callFloat(0x4011D0, 0, {a1}); }
}
}
