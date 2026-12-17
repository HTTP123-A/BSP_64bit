// xnetwork786be0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork786be0e_types.h"

namespace game::xnetwork786be0e {
constexpr u32 kTable_NetPath = game::exe::var::rdata::rdata_D054B4;   // table of functions
constexpr u32 kTable_NetPath_ = game::exe::var::rdata::rdata_D054AC;   // table of functions
constexpr u32 kTable_NetPath__ = game::exe::var::rdata::rdata_D054A8;   // table of functions
constexpr u32 kTable_NetPath___ = game::exe::var::rdata::rdata_D054A0;   // table of functions
constexpr u32 kTable_NetPath____ = game::exe::var::rdata::rdata_D0546C;   // table of functions
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D0377C;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kTable_out_of_range_std = game::exe::var::rdata::logicErrorVtable;   // table of functions
constexpr u32 kText_P4 = game::exe::var::rdata::rdata_D054D0;   // "P4{"
constexpr u32 kText_invalid_map_set_T_iterator = game::exe::var::text::invalid_map_set_T_iterator;   // "invalid map/set<T> iterator"
constexpr u32 kText_s_d_d = game::exe::var::text::s_d_d_D0431C;   // ";%s;%d;%d"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
constexpr u32 kText_x = game::exe::var::scene::textX;   // " "{"
inline s32* const table_E0AB68 = &global<s32>(game::exe::var::data::data_E0AB68);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline Object_8* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_8*>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 BitCursor_WriteNumericFloatArray(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00429790, game::exe::fn::other::BSP_BitCursor_WriteNumericFloatArray, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 STL_CheckedVector12_Resize(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004D1510, game::exe::fn::other::STL_CheckedVector12_Resize_004D1510, self, {a1, a2, a3, a4}); }
inline Object_5* NativeString_FromUnsigned(Word self, Word a1) { return callVia<Object_5*>(k3_005F1750, game::exe::fn::other::BSP_NativeString_FromUnsigned_005f1750, self, {a1}); }
inline s32 NetEntityCreateMessage_Write(Word self, Word a1) { return callVia<s32>(k3_00765000, game::exe::fn::other::BSP_NetEntityCreateMessage_Write, self, {a1}); }
inline s32 NetEntityCreateMessage_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00766FC0, game::exe::fn::other::BSP_NetEntityCreateMessage_Construct, self, {a1, a2, a3, a4}); }
inline s32 UnitOwnerEntity_Construct(Word self, Word a1) { return callVia<s32>(k3_0077EED0, game::exe::fn::ordnance::construct, self, {a1}); }
inline s32 GamePeerRows_Reset(Word self, Word a1) { return callVia<s32>(k3_007868C0, game::exe::fn::network::BSP_GamePeerRows_Reset_007868C0, self, {a1}); }
inline s32 function_786EB0(Word self, Word a1) { return callVia<s32>(k3_00786EB0, game::exe::fn::other::fn_786EB0, self, {a1}); }
inline Object_8* function_786FE0(Word self) { return callVia<Object_8*>(k3_00786FE0, game::exe::fn::other::fn_786FE0, self); }
inline Object_8* function_787000(Word self) { return callVia<Object_8*>(k3_00787000, game::exe::fn::other::fn_787000, self); }
inline s32 function_7870D0(Word self) { return callVia<s32>(k3_007870D0, game::exe::fn::other::fn_7870D0, self); }
inline s32 function_787210(Word self) { return callVia<s32>(k3_00787210, game::exe::fn::other::fn_787210, self); }
inline s32 function_7875C0(Word self, Word a1) { return callVia<s32>(k3_007875C0, game::exe::fn::other::fn_7875C0, self, {a1}); }
inline s32 function_787790(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00787790, game::exe::fn::network::fn_787790, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_787810(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00787810, game::exe::fn::network::fn_787810, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_787E70(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00787E70, game::exe::fn::other::fn_787E70, 0, {a1, a2, a3}); }
inline s32 function_7880A0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007880A0, game::exe::fn::network::fn_7880A0, 0, {a1, a2, a3}); }
inline s32 function_788190(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00788190, game::exe::fn::other::fn_788190, self, {a1, a2, a3}); }
inline s32 function_788340(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00788340, game::exe::fn::other::fn_788340, self, {a1, a2, a3}); }
inline s32 function_78A360() { return callVia<s32>(k3_0078A360, game::exe::fn::network::fn_78A360, 0); }
inline Object_13* function_78B400(Word self, Word a1) { return callVia<Object_13*>(k3_0078B400, game::exe::fn::network::fn_78B400, self, {a1}); }
inline Object_24* function_78BEA0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_24*>(k3_0078BEA0, game::exe::fn::other::fn_78BEA0, self, {a1, a2, a3, a4}); }
}
}
