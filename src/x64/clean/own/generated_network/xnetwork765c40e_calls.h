// xnetwork765c40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork765c40e_types.h"

namespace game::xnetwork765c40e {
constexpr u32 kTable_SessionMessage = 0xD02C68;   // table of functions
constexpr u32 kTable_SessionMessage24 = 0xD036E4;   // table of functions
constexpr u32 kTable_SessionMessage33 = 0xD036A8;   // table of functions
constexpr u32 kTable_SessionMessage34 = 0xD036BC;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kText_v = 0xD036D0;   // "@`v"
inline Ref<Object_4>& g_E188A8 = global<Ref<Object_4>>(0xE188A8);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, 0x428C70, self, {a1, a2}); }
inline s32 BitCursor_ReadSignedDword(Word self, Word a1, Word a2) { return call<s32>(0x428D30, self, {a1, a2}); }
inline s32 BitCursor_AllocateByteLengthString(Word self, Word a1) { return callVia<s32>(k3_00428DA0, 0x428DA0, self, {a1}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, 0x428FF0, self, {a1, a2}); }
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429090, self, {a1, a2}); }
inline s32 BitCursor_WriteByteLengthString(Word self, Word a1) { return callVia<s32>(k3_004290D0, 0x4290D0, self, {a1}); }
}
}
