// xnetwork8e0170e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork8e0170e_types.h"

namespace game::xnetwork8e0170e {
constexpr u32 kTable_SessionMessage55 = game::exe::var::rdata::rdata_D16124;   // table of functions
constexpr u32 kTable_SessionMessage55Entry = game::exe::var::rdata::objectiveVtable;   // table of functions
inline Ref<Object_4>& g_E188A8 = global<Ref<Object_4>>(game::exe::var::theGame);
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_6>& g_F89A54 = global<Ref<Object_6>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_6>& g_F89AA8 = global<Ref<Object_6>>(game::exe::var::data::secondUnitTable);
namespace exe {
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, game::exe::fn::other::BSP_BitCursor_WriteByteBits, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429120, game::exe::fn::other::BSP_BitCursor_WriteWordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteNumericFloatArray(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00429790, game::exe::fn::other::BSP_BitCursor_WriteNumericFloatArray, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 BitCursor_WriteOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429AC0, game::exe::fn::other::BSP_BitCursor_WriteOwnedString, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 STL_PointerList_AllocateSentinel_8DB4F0() { return callVia<s32>(k3_008DB4F0, game::exe::fn::other::STL_PointerList_AllocateSentinel_008db4f0, 0); }
inline Object_3* STL_PointerList_AllocateSentinel() { return callVia<Object_3*>(k3_008DB560, game::exe::fn::other::STL_PointerList_AllocateSentinel_008db560, 0); }
inline Object_23* STL_List_BuyNode4(Word a1, Word a2, Word a3) { return callVia<Object_23*>(k3_008DB6A0, game::exe::fn::other::STL_List_BuyNode4_008DB6A0, 0, {a1, a2, a3}); }
inline s32 STL_List_CheckedSizeAdd(Word self, Word a1) { return callVia<s32>(k3_008DE2A0, game::exe::fn::other::STL_List_CheckedSizeAdd_008de2a0, self, {a1}); }
inline String* function_8E07D0(Word a1, Word a2, Word a3) { return callVia<String*>(k3_008E07D0, game::exe::fn::network::fn_8E07D0, 0, {a1, a2, a3}); }
inline String* function_8E0860(Word a1, Word a2, Word a3) { return callVia<String*>(k3_008E0860, game::exe::fn::network::fn_8E0860, 0, {a1, a2, a3}); }
}
}
