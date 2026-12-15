#pragma once
#include "h5c5860_types.h"

namespace game::h5c5860 {

namespace exe {
inline void STL_CheckedNativeStringVector_Append(Word self, Word a1) { call(0x450540, self, {a1}); }
inline void STL_CheckedNativeStringVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { call(0x4954F0, self, {a1, a2, a3, a4, a5}); }
}
}
