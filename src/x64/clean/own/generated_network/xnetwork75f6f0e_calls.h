// xnetwork75f6f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xnetwork75f6f0e_types.h"

namespace game::xnetwork75f6f0e {
constexpr u32 kTable_SessionMessage = 0xD02C68;   // table of functions
constexpr u32 kTable_SessionMessage39 = 0xD03250;   // table of functions
constexpr u32 kTable_SessionMessage40 = 0xD03264;   // table of functions
constexpr u32 kTable_SessionMessage_ = 0xD03278;   // table of functions
inline Ref<Object_4>& g_E188A8 = global<Ref<Object_4>>(0xE188A8);
namespace exe {
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return call<s32>(0x428C70, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return call<s32>(0x428D70, self, {a1}); }
inline s32 BitCursor_ReadQword(Word self, Word a1) { return call<s32>(0x428E90, self, {a1}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return call<s32>(0x428FF0, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 BitCursor_WriteQword(Word self, Word a1, Word a2) { return call<s32>(0x429180, self, {a1, a2}); }
}
}
