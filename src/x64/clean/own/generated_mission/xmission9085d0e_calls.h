// xmission9085d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission9085d0e_types.h"

namespace game::xmission9085d0e {
constexpr u32 kTable_out_of_range_std = 0xD6926C;   // table of functions
constexpr u32 kText_invalid_map_set_T_iterator = 0xCE44E0;   // "invalid map/set<T> iterator"
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline Object_13* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_13*>(k3_00411700, 0x411700, self, {a1}); }
inline s32 STL_FloatVector_Allocate(Word self) { return call<s32>(0x412FD0, self); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline s32 function_41FCF0() { return callVia<s32>(k3_0041FCF0, 0x41FCF0, 0); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return call<s32>(0x450540, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_Clear(Word self) { return call<s32>(0x498FF0, self); }
inline u32 function_49F2D0(Word self, Word a1) { return callVia<u32>(k3_0049F2D0, 0x49F2D0, self, {a1}); }
inline s32 function_582460(Word self, Word a1) { return call<s32>(0x582460, self, {a1}); }
inline s32 STL_BitVector_Clear(Word self) { return call<s32>(0x5F6190, self); }
inline s32 function_622F50(Word self) { return call<s32>(0x622F50, self); }
inline s32 function_6257D0(Word self, Word a1) { return call<s32>(0x6257D0, self, {a1}); }
inline s32 LuaOptionTables_ApplyDefaultStrings() { return call<s32>(0x626C50, 0); }
inline bool function_905510(Word self, Word a1) { return call<bool>(0x905510, self, {a1}); }
inline Object_13* function_9058F0(Word self) { return call<Object_13*>(0x9058F0, self); }
inline s32 function_905920(Word self, Word a1) { return call<s32>(0x905920, self, {a1}); }
inline Object_13* function_905DB0(Word self) { return call<Object_13*>(0x905DB0, self); }
inline s32 function_905EB0(Word self) { return call<s32>(0x905EB0, self); }
inline s32 function_907240(Word self) { return call<s32>(0x907240, self); }
inline s32 function_907410(Word self, Word a1) { return call<s32>(0x907410, self, {a1}); }
inline s32 function_907750(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00907750, 0x907750, self, edx_, {a1, a2}); }
inline s32 function_907EB0(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00907EB0, 0x907EB0, self, edx_, {a1}); }
inline s32 function_907F40(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00907F40, 0x907F40, self, edx_, {a1, a2}); }
inline s32 function_907F80(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00907F80, 0x907F80, self, edx_, {a1}); }
inline s32 function_9085D0(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_009085D0, 0x9085D0, self, edx_, {a1}); }
inline s32 function_90C430(Word self, Word edx_) { return callRegistersVia<s32>(k3_0090C430, 0x90C430, self, edx_); }
inline s32 function_90D220(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_0090D220, 0x90D220, self, edx_, {a1}); }
inline Object_14* function_90D590(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_14*>(0x90D590, self, {a1, a2, a3, a4}); }
inline Object_15* function_90E290(Word self, Word a1) { return callVia<Object_15*>(k3_0090E290, 0x90E290, self, {a1}); }
inline Object_26* function_90FF50(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_26*>(0x90FF50, self, {a1, a2, a3, a4}); }
inline Object_25* function_910210(Word self, Word a1, Word a2) { return callVia<Object_25*>(k3_00910210, 0x910210, self, {a1, a2}); }
}
}
