#pragma once
#include "../generated_shared_layouts/xlayout428df0e_calls.h"

namespace game::xlayout428df0e::exe {
inline bool BitCursor_ReadBits(Word self, Word a1, Word a2) { return callVia<bool>(k3_00428BB0, game::exe::fn::other::BSP_BitCursor_ReadBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428F50, game::exe::fn::other::BSP_BitCursor_WriteBits, self, {a1, a2}); }
}
