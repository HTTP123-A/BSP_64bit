// xai9009d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9009d0e_types.h"

namespace game::xai9009d0e {
constexpr u32 kTable_LuaBinding = game::exe::vtable::LuaBinding2;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kTable_out_of_range_std = game::exe::var::rdata::logicErrorVtable;   // table of functions
constexpr u32 kText_invalid_map_set_T_iterator = game::exe::var::text::invalid_map_set_T_iterator;   // "invalid map/set<T> iterator"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Object_16>& g_E188A8 = global<Ref<Object_16>>(game::exe::var::theGame);
inline Ref<Object_1>& g_F89998 = global<Ref<Object_1>>(game::exe::var::data::data_F89998);
inline s32& g_F8999C = global<s32>(game::exe::var::data::data_F8999C);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline Object_21* function_C31DC0(Word self) { return callVia<Object_21*>(k3_00C31DC0, game::exe::fn::hullBody::firstShape, self); }
inline s32 function_C48020(Word self, Word edi_, Word a1) { return callWith<s32>(game::exe::fn::ship::clearShape, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline Object_1* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_1*>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 construct_borrowed_cstring_key(Word self, Word a1) { return callVia<s32>(k3_00438F80, game::exe::fn::other::construct_borrowed_cstring_key_00438f80, self, {a1}); }
inline s32 destroy_cstring_key(Word self) { return callVia<s32>(k3_00439000, game::exe::fn::other::destroy_cstring_key_00439000, self); }
inline s32 CommandTarget_ResolveObject(Word self) { return callVia<s32>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 GunBot_SetFireTarget(Word self, Word a1) { return callVia<s32>(k3_006DF170, game::exe::fn::weapons::BSP_GunBot_SetFireTarget, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 function_76A9F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A9F0, game::exe::fn::mission::sendToAll, self, {a1, a2}); }
inline Object_1* function_8FC4D0(Word self) { return callVia<Object_1*>(k3_008FC4D0, game::exe::fn::shared::fn_8FC4D0, self); }
inline Object_1* function_8FC4F0(Word self) { return callVia<Object_1*>(k3_008FC4F0, game::exe::fn::shared::fn_8FC4F0, self); }
inline s32 function_8FDE80(Word self, Word a1) { return callVia<s32>(k3_008FDE80, game::exe::fn::other::fn_8FDE80, self, {a1}); }
inline s32 function_8FDED0(Word self, Word a1) { return callVia<s32>(k3_008FDED0, game::exe::fn::other::fn_8FDED0, self, {a1}); }
inline s32 function_8FE0B0(Word self) { return callVia<s32>(k3_008FE0B0, game::exe::fn::other::fn_8FE0B0, self); }
inline s32 function_9009D0(Word self, Word a1) { return callVia<s32>(k3_009009D0, game::exe::fn::AI::fn_9009D0, self, {a1}); }
inline s32 STL_robot_registry_find(Word self, Word a1, Word a2) { return callVia<s32>(k3_00900A30, game::exe::fn::ai::STL_robot_registry_find_00900a30, self, {a1, a2}); }
inline s32 torpedo_bot_target_size(Word self) { return callVia<s32>(k3_00903420, game::exe::fn::weapons::torpedo_bot_target_size_00903420, self); }
inline s32 MissionScoreRecord_EvaluateBadgeCounters(Word self) { return callVia<s32>(k3_00911E80, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateBadgeCounters, self); }
inline s32 MissionScoreRecord_EvaluateAchievementCounters(Word self) { return callVia<s32>(k3_00912A60, game::exe::fn::script::BSP_MissionScoreRecord_EvaluateAchievementCounte, self); }
inline s32 MissionScoreRecord_RecomputeCategoryTotals(Word self) { return callVia<s32>(k3_00914390, game::exe::fn::script::BSP_MissionScoreRecord_RecomputeCategoryTotals, self); }
}
}
