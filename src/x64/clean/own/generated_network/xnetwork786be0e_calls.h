// xnetwork786be0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork786be0e_types.h"

namespace game::xnetwork786be0e {
constexpr u32 kTable_NetPath = 0xD054B4;   // table of functions
constexpr u32 kTable_NetPath_ = 0xD054AC;   // table of functions
constexpr u32 kTable_NetPath__ = 0xD054A8;   // table of functions
constexpr u32 kTable_NetPath___ = 0xD054A0;   // table of functions
constexpr u32 kTable_NetPath____ = 0xD0546C;   // table of functions
constexpr u32 kTable_SessionMessage = 0xD0377C;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kTable_out_of_range_std = 0xD6926C;   // table of functions
constexpr u32 kText_P4 = 0xD054D0;   // "P4{"
constexpr u32 kText_invalid_map_set_T_iterator = 0xCE44E0;   // "invalid map/set<T> iterator"
constexpr u32 kText_s_d_d = 0xD0431C;   // ";%s;%d;%d"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
constexpr u32 kText_x = 0xD053D8;   // " "{"
inline s32* const table_E0AB68 = &global<s32>(0xE0AB68);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
template <class... A> s32 sprintf(A... a) { return call<s32>(0xBF7A6A, 0, {Word(a)...}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline Object_8* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_8*>(k3_00411700, 0x411700, self, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 BitCursor_WriteNumericFloatArray(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00429790, 0x429790, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 STL_CheckedVector12_Resize(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x4D1510, self, {a1, a2, a3, a4}); }
inline Object_5* NativeString_FromUnsigned(Word self, Word a1) { return callVia<Object_5*>(k3_005F1750, 0x5F1750, self, {a1}); }
inline s32 NetEntityCreateMessage_Write(Word self, Word a1) { return call<s32>(0x765000, self, {a1}); }
inline s32 NetEntityCreateMessage_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x766FC0, self, {a1, a2, a3, a4}); }
inline s32 UnitOwnerEntity_Construct(Word self, Word a1) { return call<s32>(0x77EED0, self, {a1}); }
inline s32 GamePeerRows_Reset(Word self, Word a1) { return callVia<s32>(k3_007868C0, 0x7868C0, self, {a1}); }
inline s32 function_786EB0(Word self, Word a1) { return call<s32>(0x786EB0, self, {a1}); }
inline Object_8* function_786FE0(Word self) { return call<Object_8*>(0x786FE0, self); }
inline Object_8* function_787000(Word self) { return call<Object_8*>(0x787000, self); }
inline s32 function_7870D0(Word self) { return call<s32>(0x7870D0, self); }
inline s32 function_787210(Word self) { return call<s32>(0x787210, self); }
inline s32 function_7875C0(Word self, Word a1) { return call<s32>(0x7875C0, self, {a1}); }
inline s32 function_787790(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x787790, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_787810(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x787810, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_787E70(Word a1, Word a2, Word a3) { return call<s32>(0x787E70, 0, {a1, a2, a3}); }
inline s32 function_7880A0(Word a1, Word a2, Word a3) { return call<s32>(0x7880A0, 0, {a1, a2, a3}); }
inline s32 function_788190(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x788190, self, {a1, a2, a3}); }
inline s32 function_788340(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x788340, self, {a1, a2, a3}); }
inline s32 function_78A360() { return callVia<s32>(k3_0078A360, 0x78A360, 0); }
inline Object_13* function_78B400(Word self, Word a1) { return callVia<Object_13*>(k3_0078B400, 0x78B400, self, {a1}); }
inline Object_24* function_78BEA0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_24*>(0x78BEA0, self, {a1, a2, a3, a4}); }
}
}
