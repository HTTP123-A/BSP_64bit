// xnetwork75faa0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork75faa0e_types.h"

namespace game::xnetwork75faa0e {
constexpr u32 kTable_Session = game::exe::var::rdata::rdata_CEB138;   // table of functions
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D02C68;   // table of functions
constexpr u32 kTable_SessionMessage_ = game::exe::var::rdata::rdata_D0328C;   // table of functions
constexpr u32 kTable_SessionMessage__ = game::exe::vtable::HealthMessage;   // table of functions
inline Ref<Object_4>& g_E188A8 = global<Ref<Object_4>>(game::exe::var::theGame);
namespace exe {
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428E30, game::exe::fn::reader::bits, self, {a1, a2}); }
inline s32 BitCursor_ReadWordArray(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00428E50, game::exe::fn::other::BSP_BitCursor_ReadWordArray, self, {a1, a2, a3}); }
inline s32 BitCursor_ReadQword(Word self, Word a1) { return callVia<s32>(k3_00428E90, game::exe::fn::other::BSP_BitCursor_ReadQword, self, {a1}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, game::exe::fn::other::BSP_BitCursor_WriteByteBits, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429120, game::exe::fn::other::BSP_BitCursor_WriteWordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteWordArray(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00429140, game::exe::fn::other::BSP_BitCursor_WriteWordArray, self, {a1, a2, a3}); }
}
}
