#pragma once
#include "h4f4520_types.h"

namespace game::h4f4520 {
inline float& g_E0830C = global<float>(0xE0830C);
namespace exe {
inline float Vector2f_ReciprocalLength(Word self) { return callFloat(0x419260, self); }
inline bool Math_RelativeEqualFloat(Word a1, Word a2) { return call<bool>(0x4F3560, 0, {a1, a2}); }
}
}
