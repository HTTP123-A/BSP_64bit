#pragma once
#include "h794d60_types.h"

namespace game::h794d60 {

namespace exe {
inline float Vector2f_LengthWithCutoff(Word self) { return callFloat(0x414C60, self); }
inline Vec2* Vector2f_ScaleToLength(Word result, Word vector, float length) { return callRegisters<Vec2*>(0x793800, result, vector, {length}); }
}
}
