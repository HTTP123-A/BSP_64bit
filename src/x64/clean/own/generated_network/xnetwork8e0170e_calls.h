// xnetwork8e0170e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork8e0170e_types.h"

namespace game::xnetwork8e0170e {
constexpr u32 kTable_SessionMessage55 = 0xD16124;   // table of functions
constexpr u32 kTable_SessionMessage55Entry = 0xD16038;   // table of functions
inline Ref<Object_4>& g_E188A8 = global<Ref<Object_4>>(0xE188A8);
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_6>& g_F89A54 = global<Ref<Object_6>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_6>& g_F89AA8 = global<Ref<Object_6>>(0xF89AA8);
namespace exe {
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, 0x428FF0, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429070, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return call<s32>(0x429120, self, {a1, a2}); }
inline s32 BitCursor_WriteNumericFloatArray(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00429790, 0x429790, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 BitCursor_WriteOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429AC0, 0x429AC0, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 STL_PointerList_AllocateSentinel_8DB4F0() { return call<s32>(0x8DB4F0, 0); }
inline Object_3* STL_PointerList_AllocateSentinel() { return call<Object_3*>(0x8DB560, 0); }
inline Object_23* STL_List_BuyNode4(Word a1, Word a2, Word a3) { return call<Object_23*>(0x8DB6A0, 0, {a1, a2, a3}); }
inline s32 STL_List_CheckedSizeAdd(Word self, Word a1) { return call<s32>(0x8DE2A0, self, {a1}); }
inline String* function_8E07D0(Word a1, Word a2, Word a3) { return callVia<String*>(k3_008E07D0, 0x8E07D0, 0, {a1, a2, a3}); }
inline String* function_8E0860(Word a1, Word a2, Word a3) { return callVia<String*>(k3_008E0860, 0x8E0860, 0, {a1, a2, a3}); }
}
}
