#pragma once
#include "h7b2780_types.h"

namespace game::h7b2780 {

namespace exe {
inline s32 STL_CheckedVector12_Resize(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x4D1510, self, {a1, a2, a3, a4}); }
}
}
