#pragma once
#include "h51dce0_types.h"

namespace game::h51dce0 {

namespace exe {
inline s32 StringVector_Assign(Word self, Word a1) { return call<s32>(0x506C80, self, {a1}); }
}
}
