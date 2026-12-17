// xscript626c50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript626c50e_types.h"

namespace game::xscript626c50e {
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_scoring = game::exe::var::text::scoring;   // "scoring"
constexpr u32 kText_thisTable = game::exe::var::text::thisTable;   // "thisTable"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<MissionScoring>& g_E188A8 = global<Ref<MissionScoring>>(game::exe::var::theGame);
inline s32& g_E196D0 = global<s32>(game::exe::var::data::data_E196D0);
inline s32& g_E196D4 = global<s32>(game::exe::var::data::data_E196D4);
inline s32& g_E196E0 = global<s32>(game::exe::var::data::data_E196E0);
inline s32& g_E196E4 = global<s32>(game::exe::var::data::data_E196E4);
inline s32& g_E196F0 = global<s32>(game::exe::var::data::data_E196F0);
inline s32& g_E196F4 = global<s32>(game::exe::var::data::data_E196F4);
inline Ref<u32>& g_E19718 = global<Ref<u32>>(game::exe::var::data::data_E19718);
inline Ref<u32>& g_E1972C = global<Ref<u32>>(game::exe::var::data::data_E1972C);
inline Ref<s32>& g_E1973C = global<Ref<s32>>(game::exe::var::data::data_E1973C);
inline s32& g_E19740 = global<s32>(game::exe::var::data::data_E19740);
inline Ref<s32>& g_E1974C = global<Ref<s32>>(game::exe::var::data::data_E1974C);
inline s32& g_E19750 = global<s32>(game::exe::var::data::data_E19750);
inline Ref<s32>& g_E1975C = global<Ref<s32>>(game::exe::var::data::data_E1975C);
inline s32& g_E19760 = global<s32>(game::exe::var::data::data_E19760);
inline s32& g_E1976C = global<s32>(game::exe::var::data::data_E1976C);
inline s32& g_E19770 = global<s32>(game::exe::var::data::data_E19770);
inline s32& g_E1977C = global<s32>(game::exe::var::data::data_E1977C);
inline s32& g_E19780 = global<s32>(game::exe::var::data::data_E19780);
inline s32& g_E1978C = global<s32>(game::exe::var::data::data_E1978C);
inline s32& g_E19790 = global<s32>(game::exe::var::data::data_E19790);
namespace exe {
inline Object_13* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Object_13*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline s32 LuaObject_SetNil(Word self, Word a1) { return callVia<s32>(k3_00B67350, game::exe::fn::mission::setNilAtName, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 STL_BitIterator_Advance(Word self, Word a1) { return callVia<s32>(k3_0048D3B0, game::exe::fn::other::STL_BitIterator_Advance_0048D3B0, self, {a1}); }
inline bool function_48F230(Word self) { return callVia<bool>(k3_0048F230, game::exe::fn::other::fn_48F230, self); }
inline s32 function_48F930(Word self, Word a1, Word a2) { return callVia<s32>(k3_0048F930, game::exe::fn::shared::fn_48F930, self, {a1, a2}); }
inline Object_2* MissionScoring_GetCommitRecord(Word self) { return callVia<Object_2*>(k3_004B4750, game::exe::fn::missionScoring::getCommitRecord, self); }
inline String* STL_StringIntMap_Subscript(Word self, Word a1) { return callVia<String*>(k3_00625F50, game::exe::fn::script::STL_StringIntMap_Subscript_00625f50, self, {a1}); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return callVia<s32>(k3_00690FD0, game::exe::fn::awardTracker::triggerHint, self, {a1, a2}); }
}
}
