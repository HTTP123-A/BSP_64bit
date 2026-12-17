// xmission9085d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission9085d0e_types.h"

namespace game::xmission9085d0e {
constexpr u32 kTable_out_of_range_std = game::exe::var::rdata::logicErrorVtable;   // table of functions
constexpr u32 kText_invalid_map_set_T_iterator = game::exe::var::text::invalid_map_set_T_iterator;   // "invalid map/set<T> iterator"
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline Object_13* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_13*>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 STL_FloatVector_Allocate(Word self) { return callVia<s32>(k3_00412FD0, game::exe::fn::other::STL_FloatVector_Allocate_00412FD0, self); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 function_41FCF0() { return callVia<s32>(k3_0041FCF0, game::exe::fn::ocean::fn_41FCF0, 0); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_Clear(Word self) { return callVia<s32>(k3_00498FF0, game::exe::fn::other::STL_CheckedNativeStringVector_Clear_00498ff0, self); }
inline u32 function_49F2D0(Word self, Word a1) { return callVia<u32>(k3_0049F2D0, game::exe::fn::mission::appendBit, self, {a1}); }
inline s32 function_582460(Word self, Word a1) { return callVia<s32>(k3_00582460, game::exe::fn::other::fn_582460, self, {a1}); }
inline s32 STL_BitVector_Clear(Word self) { return callVia<s32>(k3_005F6190, game::exe::fn::mission::clearBits, self); }
inline s32 function_622F50(Word self) { return callVia<s32>(k3_00622F50, game::exe::fn::mission::fn_622F50, self); }
inline s32 function_6257D0(Word self, Word a1) { return callVia<s32>(k3_006257D0, game::exe::fn::other::fn_6257D0, self, {a1}); }
inline s32 LuaOptionTables_ApplyDefaultStrings() { return callVia<s32>(k3_00626C50, game::exe::fn::luaOptionTables::applyDefaultStrings, 0); }
inline bool function_905510(Word self, Word a1) { return callVia<bool>(k3_00905510, game::exe::fn::other::fn_905510, self, {a1}); }
inline Object_13* function_9058F0(Word self) { return callVia<Object_13*>(k3_009058F0, game::exe::fn::other::fn_9058F0, self); }
inline s32 function_905920(Word self, Word a1) { return callVia<s32>(k3_00905920, game::exe::fn::other::fn_905920, self, {a1}); }
inline Object_13* function_905DB0(Word self) { return callVia<Object_13*>(k3_00905DB0, game::exe::fn::other::fn_905DB0, self); }
inline s32 function_905EB0(Word self) { return callVia<s32>(k3_00905EB0, game::exe::fn::other::fn_905EB0, self); }
inline s32 function_907240(Word self) { return callVia<s32>(k3_00907240, game::exe::fn::other::fn_907240, self); }
inline s32 function_907410(Word self, Word a1) { return callVia<s32>(k3_00907410, game::exe::fn::other::fn_907410, self, {a1}); }
inline s32 function_907750(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00907750, game::exe::fn::mission::fn_907750, self, edx_, {a1, a2}); }
inline s32 function_907EB0(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00907EB0, game::exe::fn::mission::fn_907EB0, self, edx_, {a1}); }
inline s32 function_907F40(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00907F40, game::exe::fn::mission::fn_907F40, self, edx_, {a1, a2}); }
inline s32 function_907F80(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00907F80, game::exe::fn::mission::fn_907F80, self, edx_, {a1}); }
inline s32 function_9085D0(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_009085D0, game::exe::fn::mission::fn_9085D0, self, edx_, {a1}); }
inline s32 function_90C430(Word self, Word edx_) { return callRegistersVia<s32>(k3_0090C430, game::exe::fn::mission::fn_90C430, self, edx_); }
inline s32 function_90D220(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_0090D220, game::exe::fn::mission::fn_90D220, self, edx_, {a1}); }
inline Object_14* function_90D590(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_14*>(k3_0090D590, game::exe::fn::other::fn_90D590, self, {a1, a2, a3, a4}); }
inline Object_15* function_90E290(Word self, Word a1) { return callVia<Object_15*>(k3_0090E290, game::exe::fn::mission::fn_90E290, self, {a1}); }
inline Object_26* function_90FF50(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_26*>(k3_0090FF50, game::exe::fn::other::fn_90FF50, self, {a1, a2, a3, a4}); }
inline Object_25* function_910210(Word self, Word a1, Word a2) { return callVia<Object_25*>(k3_00910210, game::exe::fn::mission::fn_910210, self, {a1, a2}); }
}
}
