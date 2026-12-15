#pragma once
#include "h429790_types.h"

namespace game::h429790 {

namespace exe {
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4295C0, self, {a1, a2, a3, a4, a5}); }
}
}
