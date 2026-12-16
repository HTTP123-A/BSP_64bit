// xnetwork75d660e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork75d660e_types.h"

namespace game::xnetwork75d660e {
constexpr u32 kTable_Session = 0xD03070;   // table of functions
constexpr u32 kTable_SessionMessage = 0xD02C68;   // table of functions
constexpr u32 kTable_SessionMessage06 = 0xD0305C;   // table of functions
constexpr u32 kTable_SessionMessage26 = 0xD03084;   // table of functions
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
namespace exe {
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, 0x428C70, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, 0x428D10, self, {a1, a2}); }
inline s32 BitCursor_ReadSignedDword(Word self, Word a1, Word a2) { return call<s32>(0x428D30, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, 0x428D70, self, {a1}); }
inline s32 BitCursor_ReadByteLengthString(Word self, Word a1) { return callVia<s32>(k3_00428DF0, 0x428DF0, self, {a1}); }
inline s32 BitCursor_ReadQword(Word self, Word a1) { return callVia<s32>(k3_00428E90, 0x428E90, self, {a1}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, 0x428FF0, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429070, self, {a1, a2}); }
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429090, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 BitCursor_WriteByteLengthString(Word self, Word a1) { return callVia<s32>(k3_004290D0, 0x4290D0, self, {a1}); }
inline s32 BitCursor_WriteQword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429180, 0x429180, self, {a1, a2}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
}
}
