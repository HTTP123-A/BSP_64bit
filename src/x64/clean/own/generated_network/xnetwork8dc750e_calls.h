// xnetwork8dc750e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork8dc750e_types.h"

namespace game::xnetwork8dc750e {
constexpr u32 kTable_SessionMessage56 = 0xD16050;   // table of functions
constexpr u32 kTable_SessionMessage57 = 0xD16064;   // table of functions
constexpr u32 kTable_SessionMessage58 = 0xD16078;   // table of functions
constexpr u32 kTable_SessionMessage59 = 0xD1608C;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_7>& g_F89A54 = global<Ref<Object_7>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_6>& g_F89AA8 = global<Ref<Object_6>>(0xF89AA8);
namespace exe {
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, 0x428C70, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, 0x428D10, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, 0x428D70, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return call<s32>(0x428E30, self, {a1, a2}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, 0x428FF0, self, {a1, a2}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return call<s32>(0x429120, self, {a1, a2}); }
inline s32 BitCursor_WriteOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429AC0, 0x429AC0, self, {a1}); }
inline s32 BitCursor_ReadOwnedString(Word self, Word a1) { return call<s32>(0x429F20, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
}
}
