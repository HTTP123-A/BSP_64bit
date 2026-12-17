// xnetwork75cfe0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork75cfe0e_types.h"

namespace game::xnetwork75cfe0e {
constexpr u32 kTable_Session = game::exe::var::rdata::rdata_D0300C;   // table of functions
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D02C68;   // table of functions
constexpr u32 kTable_SessionMessage04 = game::exe::var::rdata::rdata_D03048;   // table of functions
constexpr u32 kTable_SessionMessage05 = game::exe::var::rdata::rdata_D02FF8;   // table of functions
constexpr u32 kTable_SessionMessage17 = game::exe::var::rdata::rdata_D03020;   // table of functions
constexpr u32 kTable_Session_ = game::exe::var::rdata::rdata_D03034;   // table of functions
inline Ref<Object_3>& g_E188A8 = global<Ref<Object_3>>(game::exe::var::theGame);
namespace exe {
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, self, {a1, a2}); }
inline s32 BitCursor_ReadSignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C80, game::exe::fn::other::BSP_BitCursor_ReadSignedByte, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_ReadByteLengthString(Word self, Word a1) { return callVia<s32>(k3_00428DF0, game::exe::fn::other::BSP_BitCursor_ReadByteLengthString, self, {a1}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, game::exe::fn::other::BSP_BitCursor_WriteByteBits, self, {a1, a2}); }
inline s32 BitCursor_WriteSignedByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429010, game::exe::fn::other::BSP_BitCursor_WriteSignedByteBits, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_WriteByteLengthString(Word self, Word a1) { return callVia<s32>(k3_004290D0, game::exe::fn::other::BSP_BitCursor_WriteByteLengthString, self, {a1}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004293F0, game::exe::fn::reader::float32, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004295C0, game::exe::fn::other::BSP_BitCursor_WriteNumericFloat, self, {a1, a2, a3, a4, a5}); }
}
}
