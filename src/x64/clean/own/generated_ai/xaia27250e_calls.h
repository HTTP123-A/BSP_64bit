// xaia27250e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xaia27250e_types.h"

namespace game::xaia27250e {
constexpr u32 kTable_AiController = game::exe::var::rdata::rdata_D23188;   // table of functions
constexpr u32 kTable_AiController_ = game::exe::var::rdata::rdata_D23180;   // table of functions
constexpr u32 kTable_AiController__ = game::exe::var::rdata::rdata_D23168;   // table of functions
inline u8& g_E0E34C = global<u8>(game::exe::var::data::data_E0E34C);
inline Ref<AiController>& g_F8AB04 = global<Ref<AiController>>(game::exe::var::data::data_F8AB04);
inline Ref<Object_27>* const table_F8AB08 = &global<Ref<Object_27>>(game::exe::var::data::data_F8AB08);
inline s32* const table_F8AB0C = &global<s32>(game::exe::var::data::data_F8AB0C);
inline s32* const table_F8AB10 = &global<s32>(game::exe::var::data::data_F8AB10);
inline Ref<Object_28>& g_F8AB5C = global<Ref<Object_28>>(game::exe::var::data::data_F8AB5C);
inline u32& g_F8AB60 = global<u32>(game::exe::var::data::data_F8AB60);
inline u32& g_F8AB64 = global<u32>(game::exe::var::data::data_F8AB64);
namespace exe {
inline s32 Ai_EffectiveGameModeIndex() { return callVia<s32>(k3_009FFC80, game::exe::fn::ai::BSP_Ai_EffectiveGameModeIndex, 0); }
inline s32 Ai_ForcedTargetWeightClear() { return callVia<s32>(k3_00A038C0, game::exe::fn::ai::BSP_Ai_ForcedTargetWeightClear, 0); }
inline s32 Ai_InitPartyThinkSchedule() { return callVia<s32>(k3_00A163D0, game::exe::fn::ai::BSP_Ai_InitPartyThinkSchedule, 0); }
inline s32 function_A168A0() { return callVia<s32>(k3_00A168A0, game::exe::fn::other::fn_A168A0, 0); }
inline s32 Ai_DestroyPartyBrains() { return callVia<s32>(k3_00A16B20, game::exe::fn::ai::BSP_Ai_DestroyPartyBrains, 0); }
inline s32 function_A16B60(Word self) { return callVia<s32>(k3_00A16B60, game::exe::fn::other::fn_A16B60, self); }
inline s32 STL_list_copy_construct(Word self, Word a1) { return callVia<s32>(k3_00A17960, game::exe::fn::other::STL_list_copy_construct_00a17960, self, {a1}); }
inline s32 AiParties_Think() { return callVia<s32>(k3_00A182C0, game::exe::fn::other::BSP_AiParties_Think, 0); }
inline s32 function_A186F0(Word self) { return callVia<s32>(k3_00A186F0, game::exe::fn::other::fn_A186F0, self); }
inline s32 function_A19DC0(Word self) { return callVia<s32>(k3_00A19DC0, game::exe::fn::AI::fn_A19DC0, self); }
inline Object_19* function_A1C310() { return callVia<Object_19*>(k3_00A1C310, game::exe::fn::other::fn_A1C310, 0); }
inline s32 function_A20200() { return callVia<s32>(k3_00A20200, game::exe::fn::AI::fn_A20200, 0); }
inline s32 function_A214F0(Word self, Word a1) { return callVia<s32>(k3_00A214F0, game::exe::fn::AI::fn_A214F0, self, {a1}); }
inline s32 function_A215D0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A215D0, game::exe::fn::other::fn_A215D0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_A23060(Word self, Word a1) { return callVia<s32>(k3_00A23060, game::exe::fn::other::fn_A23060, self, {a1}); }
inline s32 function_A23320(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00A23320, game::exe::fn::AI::fn_A23320, self, edx_, {a1, a2}); }
inline s32 function_A24B10(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A24B10, game::exe::fn::AI::fn_A24B10, 0, {a1, a2, a3}); }
inline s32 function_A24EC0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00A24EC0, game::exe::fn::AI::fn_A24EC0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_A24F90(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return callRegistersVia<s32>(k3_00A24F90, game::exe::fn::AI::fn_A24F90, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 function_A26BC0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A26BC0, game::exe::fn::shared::fn_A26BC0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_A26C50(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A26C50, game::exe::fn::other::fn_A26C50, 0, {a1, a2, a3}); }
inline s32 function_A27090(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A27090, game::exe::fn::AI::fn_A27090, self, {a1, a2, a3}); }
inline Object_6* function_A27410(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_6*>(k3_00A27410, game::exe::fn::other::fn_A27410, self, {a1, a2, a3, a4}); }
inline Object_10* function_A275D0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_10*>(k3_00A275D0, game::exe::fn::other::fn_A275D0, self, {a1, a2, a3, a4}); }
inline s32 function_A279C0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A279C0, game::exe::fn::other::fn_A279C0, self, {a1, a2, a3}); }
inline s32 function_A27BC0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A27BC0, game::exe::fn::AI::fn_A27BC0, self, {a1, a2, a3, a4}); }
inline s32 function_A28290(Word self, Word a1) { return callVia<s32>(k3_00A28290, game::exe::fn::AI::fn_A28290, self, {a1}); }
inline Object_23* function_A284E0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_23*>(k3_00A284E0, game::exe::fn::other::fn_A284E0, self, {a1, a2, a3, a4}); }
inline s32 AiGroups_ComposePass() { return callVia<s32>(k3_00A2E720, game::exe::fn::aiGroups::composePass, 0); }
inline Object_27* operator_new(Word a1) { return call<Object_27*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 UnitTickElement_Destruct(Word self) { return callVia<s32>(k3_00875490, game::exe::fn::other::BSP_UnitTickElement_Destruct, self); }
inline s32 TickRegistration_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00875890, game::exe::fn::step::construct, self, {a1, a2}); }
inline s32 Entity_DestructBase(Word self) { return callVia<s32>(k3_00925780, game::exe::fn::ship::destructProp, self); }
inline s32 SceneNode_Construct(Word self) { return callVia<s32>(k3_00925CE0, game::exe::fn::other::BSP_SceneNode_Construct, self); }
}
}
