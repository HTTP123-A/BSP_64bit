// xai418170e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai418170e_types.h"

namespace game::xai418170e {
constexpr u32 kFunction_A32FF0 = game::exe::fn::other::fn_A32FF0;
constexpr u32 kFunction_A33470 = game::exe::fn::AI::fn_A33470;
constexpr u32 kTable_CameraMover = game::exe::var::rdata::rdata_CE3B28;   // table of functions
constexpr u32 kTable_CameraMover_ = game::exe::var::rdata::rdata_CE3B0C;   // table of functions
constexpr u32 kTable_CameraMover__ = game::exe::var::rdata::rdata_CE3B04;   // table of functions
constexpr u32 kTable_CameraMover___ = game::exe::var::rdata::rdata_CE3AEC;   // table of functions
constexpr u32 kTable_Unknown = game::exe::var::rdata::rdata_D232C4;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32& g_F8AAFC = global<s32>(game::exe::var::data::data_F8AAFC);
inline s32& g_F8AB0C = global<s32>(game::exe::var::data::data_F8AB0C);
inline s32& g_F8AB18 = global<s32>(game::exe::var::data::data_F8AB18);
inline s32& g_F8AB24 = global<s32>(game::exe::var::data::data_F8AB24);
inline s32& g_F8AB30 = global<s32>(game::exe::var::data::data_F8AB30);
inline s32& g_F8AB3C = global<s32>(game::exe::var::data::data_F8AB3C);
inline s32& g_F8AB48 = global<s32>(game::exe::var::data::data_F8AB48);
inline s32& g_F8AB54 = global<s32>(game::exe::var::data::data_F8AB54);
inline s32& g_F8AB60 = global<s32>(game::exe::var::data::data_F8AB60);
namespace exe {
inline s32 function_9FE800(Word self) { return callVia<s32>(k3_009FE800, game::exe::fn::other::fn_9FE800, self); }
inline s32 Ai_EffectiveGameModeIndex() { return callVia<s32>(k3_009FFC80, game::exe::fn::ai::BSP_Ai_EffectiveGameModeIndex, 0); }
inline s32 function_A319D0(Word self) { return callVia<s32>(k3_00A319D0, game::exe::fn::other::fn_A319D0, self); }
inline s32 function_A32310(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00A32310, game::exe::fn::AI::fn_A32310, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_A32900(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A32900, game::exe::fn::AI::fn_A32900, 0, {a1, a2, a3}); }
inline s32 function_A32CF0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A32CF0, game::exe::fn::other::fn_A32CF0, 0, {a1, a2, a3}); }
inline s32 function_A32D70(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A32D70, game::exe::fn::AI::fn_A32D70, self, {a1, a2, a3}); }
inline s32 function_A32FC0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A32FC0, game::exe::fn::other::fn_A32FC0, self, {a1, a2, a3}); }
inline s32 function_A330F0() { return callVia<s32>(k3_00A330F0, game::exe::fn::AI::fn_A330F0, 0); }
inline s32 Ai_LoadHighLevelGlobals(Word self) { return callVia<s32>(k3_00A335D0, game::exe::fn::ai::BSP_Ai_LoadHighLevelGlobals, self); }
inline RandomState* RandomThreads_GetState(Word self) { return callVia<RandomState*>(k3_00BD2ED0, game::exe::fn::other::BSP_RandomThreads_GetState, self); }
inline float RandomState_NormalFloat(Word self, Word a1, Word a2) { return callFloatVia(k3_00BF0DF0, game::exe::fn::other::BSP_RandomState_NormalFloat_00bf0df0, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline Ai* GameSingleton_00f8aafc_GetOrCreate(Word self) { return callVia<Ai*>(k3_004C1C50, game::exe::fn::gameSingleton::classPairsGetOrCreate, self); }
inline s32 UnitTickElement_Destruct(Word self) { return callVia<s32>(k3_00875490, game::exe::fn::other::BSP_UnitTickElement_Destruct, self); }
inline s32 Entity_DestructBase(Word self) { return callVia<s32>(k3_00925780, game::exe::fn::ship::destructProp, self); }
}
}
