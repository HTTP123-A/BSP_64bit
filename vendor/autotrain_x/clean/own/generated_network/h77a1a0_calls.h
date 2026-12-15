#pragma once
#include "h77a1a0_types.h"

namespace game::h77a1a0 {

namespace exe {
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429070, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 BitCursor_WriteNumericFloatArray(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0x429790, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return call<s32>(0x75B480, self, {a1}); }
}
}
