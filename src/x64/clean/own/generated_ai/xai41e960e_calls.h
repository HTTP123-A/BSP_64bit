// xai41e960e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai41e960e_types.h"

namespace game::xai41e960e {
constexpr u32 kTable_AvoidZoneManager = game::exe::var::rdata::rdata_CE38F4;   // table of functions
constexpr u32 kTable_AvoidZoneRegistry = game::exe::var::rdata::rdata_CE38E4;   // table of functions
constexpr u32 kTable_TerrainGridLayer = game::exe::var::rdata::rdata_CE38CC;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32& g_E17620 = global<s32>(game::exe::var::deleteSingleton::at);
inline s32& g_E17624 = global<s32>(game::exe::var::data::data_E17624);
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(game::exe::var::theGame);
namespace exe {
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 DYN_QueueBodyRelease_Provisional(Word self, Word a1) { return callVia<s32>(k3_00C34F70, game::exe::fn::ship::releaseBody, self, {a1}); }
inline s32 DYN_ConvexHull_Destroy(Word self) { return callVia<s32>(k3_00C37450, game::exe::fn::physics::endHull, self); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 STL_vector12_size(Word self) { return callVia<s32>(k3_00412350, game::exe::fn::other::STL_vector12_size_00412350, self); }
inline s32 STL_allocate_12B(Word self) { return callVia<s32>(k3_004133F0, game::exe::fn::other::STL_allocate_12B_004133F0, self); }
inline s32 function_4195D0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004195D0, game::exe::fn::AI::fn_4195D0, 0, {a1, a2, a3}); }
inline s32 STL_Pod12Range_UninitializedCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00419990, game::exe::fn::app::STL_Pod12Range_UninitializedCopy_00419990, self, edx_, {a1, a2, a3, a4}); }
inline Object_7* STL_List_BuyHeadNode() { return callVia<Object_7*>(k3_0041BF50, game::exe::fn::other::STL_List_BuyHeadNode_0041bf50, 0); }
inline s32 STL_Pod12Range_Fill(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0041C6E0, game::exe::fn::other::STL_Pod12Range_Fill_0041C6E0, 0, {a1, a2, a3}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
inline s32 STL_List_Tidy(Word self) { return callVia<s32>(k3_0041D710, game::exe::fn::other::STL_List_Tidy_0041d710, self); }
inline s32 function_41DB10(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0041DB10, game::exe::fn::other::fn_41DB10, 0, {a1, a2, a3}); }
inline s32 AvoidZoneRegistry_ClearLayers(Word self) { return callVia<s32>(k3_0041DED0, game::exe::fn::ai::BSP_AvoidZoneRegistry_ClearLayers, self); }
inline s32 STL_List_Clear(Word self) { return callVia<s32>(k3_0041E200, game::exe::fn::other::STL_List_Clear_0041E200, self); }
inline s32 function_41E590(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0041E590, game::exe::fn::AI::fn_41E590, self, {a1, a2, a3}); }
inline s32 AvoidZoneManager_ClearBodyAndHullCaches(Word self) { return callVia<s32>(k3_0041E960, game::exe::fn::ships::BSP_AvoidZoneManager_ClearBodyAndHullCaches_0041, self); }
inline Object_11* function_41F3F0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_11*>(k3_0041F3F0, game::exe::fn::AI::fn_41F3F0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_41F510(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0041F510, game::exe::fn::other::fn_41F510, self, {a1, a2, a3}); }
inline s32 AvoidZoneManager_ClearGroups(Word self) { return callVia<s32>(k3_0041F600, game::exe::fn::ai::BSP_AvoidZoneManager_ClearGroups, self); }
inline s32 function_420410() { return callVia<s32>(k3_00420410, game::exe::fn::AI::fn_420410, 0); }
inline s32 function_4211D0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004211D0, game::exe::fn::AI::fn_4211D0, self, {a1, a2, a3, a4}); }
}
}
