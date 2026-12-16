// xscript626c50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript626c50e_types.h"

namespace game::xscript626c50e {
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_scoring = 0xCF8268;   // "scoring"
constexpr u32 kText_thisTable = 0xCE7494;   // "thisTable"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<MissionScoring>& g_E188A8 = global<Ref<MissionScoring>>(0xE188A8);
inline s32& g_E196D0 = global<s32>(0xE196D0);
inline s32& g_E196D4 = global<s32>(0xE196D4);
inline s32& g_E196E0 = global<s32>(0xE196E0);
inline s32& g_E196E4 = global<s32>(0xE196E4);
inline s32& g_E196F0 = global<s32>(0xE196F0);
inline s32& g_E196F4 = global<s32>(0xE196F4);
inline Ref<u32>& g_E19718 = global<Ref<u32>>(0xE19718);
inline Ref<u32>& g_E1972C = global<Ref<u32>>(0xE1972C);
inline Ref<s32>& g_E1973C = global<Ref<s32>>(0xE1973C);
inline s32& g_E19740 = global<s32>(0xE19740);
inline Ref<s32>& g_E1974C = global<Ref<s32>>(0xE1974C);
inline s32& g_E19750 = global<s32>(0xE19750);
inline Ref<s32>& g_E1975C = global<Ref<s32>>(0xE1975C);
inline s32& g_E19760 = global<s32>(0xE19760);
inline s32& g_E1976C = global<s32>(0xE1976C);
inline s32& g_E19770 = global<s32>(0xE19770);
inline s32& g_E1977C = global<s32>(0xE1977C);
inline s32& g_E19780 = global<s32>(0xE19780);
inline s32& g_E1978C = global<s32>(0xE1978C);
inline s32& g_E19790 = global<s32>(0xE19790);
namespace exe {
inline Object_13* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Object_13*>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline s32 LuaObject_SetNil(Word self, Word a1) { return call<s32>(0xB67350, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 STL_BitIterator_Advance(Word self, Word a1) { return call<s32>(0x48D3B0, self, {a1}); }
inline bool function_48F230(Word self) { return call<bool>(0x48F230, self); }
inline s32 function_48F930(Word self, Word a1, Word a2) { return callVia<s32>(k3_0048F930, 0x48F930, self, {a1, a2}); }
inline Object_2* MissionScoring_GetCommitRecord(Word self) { return callVia<Object_2*>(k3_004B4750, 0x4B4750, self); }
inline String* STL_StringIntMap_Subscript(Word self, Word a1) { return call<String*>(0x625F50, self, {a1}); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return call<s32>(0x690FD0, self, {a1, a2}); }
}
}
