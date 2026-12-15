#pragma once
#include "h75cdb0_types.h"

namespace game::h75cdb0 {

namespace exe {
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return call<s32>(0x428C70, self, {a1, a2}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4293F0, self, {a1, a2, a3, a4, a5}); }
inline s32 SmoothedRemainderTriplet_Update(Word self, Word a1, Word a2) { return call<s32>(0x7862C0, self, {a1, a2}); }
}
}
