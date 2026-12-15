#pragma once
#include "h4294f0_types.h"

namespace game::h4294f0 {

namespace exe {
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4293F0, self, {a1, a2, a3, a4, a5}); }
}
}
