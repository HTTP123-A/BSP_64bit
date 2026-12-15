#pragma once
#include "h490ce0_types.h"

namespace game::h490ce0 {
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_bool_too_long = 0xCE67B8;   // "vector<bool> too long"
namespace exe {
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return call<s32>(0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return call<s32>(0x411700, self, {a1}); }
}
}
