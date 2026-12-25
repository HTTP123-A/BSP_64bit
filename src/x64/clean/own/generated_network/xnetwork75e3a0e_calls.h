// xnetwork75e3a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork75e3a0e_types.h"

namespace game::xnetwork75e3a0e {
constexpr u32 kTable_HudMovieScreen = game::exe::vtable::BlackBarsMessage;   // table of functions
constexpr u32 kTable_Session = game::exe::var::rdata::rdata_D03124;   // table of functions
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D02C68;   // table of functions
constexpr u32 kTable_SessionMessage10 = game::exe::var::rdata::rdata_D03138;   // table of functions
constexpr u32 kTable_SessionMessage11 = game::exe::var::rdata::rdata_D0314C;   // table of functions
constexpr u32 kTable_SessionMessage20 = game::exe::var::rdata::rdata_D03174;   // table of functions
constexpr u32 kTable_Session_ = game::exe::var::rdata::rdata_D03160;   // table of functions
inline Ref<Object_2>& g_E188A8 = global<Ref<Object_2>>(game::exe::var::theGame);
namespace exe {
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, self, {a1, a2}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, game::exe::fn::other::BSP_BitCursor_WriteByteBits, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
}
}
