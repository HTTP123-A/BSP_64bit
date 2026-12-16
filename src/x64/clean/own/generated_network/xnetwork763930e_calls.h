// xnetwork763930e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork763930e_types.h"

namespace game::xnetwork763930e {
constexpr u32 kTable_SessionMessage = 0xD02C68;   // table of functions
constexpr u32 kTable_SessionMessageA8 = 0xCF64EC;   // table of functions
constexpr u32 kTable_SessionMessageA9 = 0xCF6500;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kTable_SessionMessage_ = 0xD03590;   // table of functions
constexpr u32 kTable_SessionMessage__ = 0xD035A4;   // table of functions
constexpr u32 kText_pge = 0xCF64D8;   // "pge"
constexpr u32 kText_v = 0xD0357C;   // " ;v"
inline Ref<Object_2>& g_E188A8 = global<Ref<Object_2>>(0xE188A8);
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_6>& g_F89A54 = global<Ref<Object_6>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_5>& g_F89AA8 = global<Ref<Object_5>>(0xF89AA8);
namespace exe {
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, 0x428FF0, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429070, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return call<s32>(0x429120, self, {a1, a2}); }
}
}
