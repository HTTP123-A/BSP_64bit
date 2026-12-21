// xlayout8e6e00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout8e6e00e_types.h"

namespace game::xlayout8e6e00e {
constexpr u32 kText_Yv = game::exe::var::text::Yv;   // " Yv"
constexpr u32 kText__0Xv = game::exe::vtable::MessagePowerup;   // "0Xv"
namespace exe {
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, self, {a1, a2}); }
inline s32 BitCursor_ReadByteLengthString(Word self, Word a1) { return callVia<s32>(k3_00428DF0, game::exe::fn::other::BSP_BitCursor_ReadByteLengthString, self, {a1}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004293F0, game::exe::fn::reader::float32, self, {a1, a2, a3, a4, a5}); }
}
}
