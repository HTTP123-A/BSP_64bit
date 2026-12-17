// xnetwork42ed80_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork42ed80_types.h"

namespace game::xnetwork42ed80 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_CommandControllerBase = game::exe::var::rdata::rdata_CFD99C;   // table of functions
constexpr u32 kTable_HudPlaneSpawnScreen = game::exe::var::rdata::rdata_CF4914;   // table of functions
constexpr u32 kTable_HudPlaneSpawnScreen_ = game::exe::var::rdata::rdata_CF490C;   // table of functions
constexpr u32 kTable_HudPlaneSpawnScreen__ = game::exe::var::rdata::rdata_CF48F4;   // table of functions
constexpr u32 kTable_MotherShipSite = game::exe::vtable::Watcher;   // table of functions
constexpr u32 kTable_PlaneNeighbours = game::exe::var::rdata::rdata_D06B88;   // table of functions
constexpr u32 kTable_PlaneNeighbours_ = game::exe::var::rdata::rdata_D06C58;   // table of functions
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline float& g_109048C = global<float>(game::exe::var::data::data_109048C);
namespace exe {
inline s32 STL_TreeIter_Dec(Word self) { return callVia<s32>(k3_00AD4040, game::exe::fn::other::STL_TreeIter_Dec_00ad4040, self); }
inline Object_47* STL_Tree_InsertAndRebalance(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_47*>(k3_00AD4600, game::exe::fn::other::STL_Tree_InsertAndRebalance_00ad4600, self, {a1, a2, a3, a4}); }
inline float OceanSpectrum_PhillipsTerm(Word self, Word a1, Word a2) { return callFloatVia(k3_00B94CA0, game::exe::fn::ocean::BSP_OceanSpectrum_PhillipsTerm, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 RandomState_Seed(Word self, Word a1) { return callVia<s32>(k3_00BF0CF0, game::exe::fn::other::BSP_RandomState_Seed, self, {a1}); }
inline float RandomState_NormalFloat(Word self, Word a1, Word a2) { return callFloatVia(k3_00BF0DF0, game::exe::fn::other::BSP_RandomState_NormalFloat_00bf0df0, self, {a1, a2}); }
inline CameraMover* operator_new(Word a1) { return call<CameraMover*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline float Math_TangentX87Float(Word a1) { return callFloatVia(k3_00412E20, game::exe::fn::other::BSP_Math_TangentX87Float, 0, {a1}); }
inline s32 STL_allocate_20B(Word self) { return callVia<s32>(k3_00413270, game::exe::fn::other::STL_allocate_20B_00413270, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 function_420250() { return callVia<s32>(k3_00420250, game::exe::fn::script::fn_420250, 0); }
inline s32 function_421470(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00421470, game::exe::fn::mission::fn_421470, self, edx_, {a1, a2}); }
inline s32 CameraMover_ConstructBase(Word self) { return callVia<s32>(k3_00432750, game::exe::fn::camera::BSP_CameraMover_ConstructBase, self); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 Game_SetCameraMover(Word self, Word a1) { return callVia<s32>(k3_004BC410, game::exe::fn::camera::BSP_Game_SetCameraMover, self, {a1}); }
inline s32 GameInputContexts_PushLevel(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_004D8A50, game::exe::fn::camera::BSP_GameInputContexts_PushLevel_004d8a50, 0, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline Object_33* STL_IntScalarTree_AllocateHead_N18() { return callVia<Object_33*>(k3_00554EC0, game::exe::fn::other::STL_IntScalarTree_AllocateHead_N18_00554EC0, 0); }
inline s32 STL_IntScalarTree_EraseRange_N18(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_005572F0, game::exe::fn::other::STL_IntScalarTree_EraseRange_N18_005572F0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_5578C0(Word self, Word a1) { return callVia<s32>(k3_005578C0, game::exe::fn::script::fn_5578C0, self, {a1}); }
inline s32 STL_IntScalarTree_CopyConstruct_N18(Word self, Word a1) { return callVia<s32>(k3_00558570, game::exe::fn::other::STL_IntScalarTree_CopyConstruct_N18_00558570, self, {a1}); }
inline s32 PlaneSpawnCamera_SetTargets(Word self, Word a1, Word a2) { return callVia<s32>(k3_0060CD50, game::exe::fn::planes::BSP_PlaneSpawnCamera_SetTargets, self, {a1, a2}); }
inline s32 function_64A5B0(Word self) { return callVia<s32>(k3_0064A5B0, game::exe::fn::other::fn_64A5B0, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 STL_Tree_Lbound_StrKeyCI_N28(Word self, Word a1) { return callVia<s32>(k3_0069CCF0, game::exe::fn::other::STL_Tree_Lbound_StrKeyCI_N28_0069ccf0, self, {a1}); }
inline Object_24* STL_Tree_InsertHint_IntKey_N18A(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_24*>(k3_006A0E90, game::exe::fn::other::STL_Tree_InsertHint_IntKey_N18A_006a0e90, self, {a1, a2, a3, a4}); }
inline s32 STL_StringDescriptorVectorPair_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_006A19A0, game::exe::fn::script::STL_StringDescriptorVectorPair_Construct_006A19A, self, {a1, a2}); }
inline Object_28* STL_DescriptorVectorMap_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_28*>(k3_006A3AB0, game::exe::fn::script::STL_DescriptorVectorMap_InsertHint_006A3AB0, self, {a1, a2, a3, a4}); }
inline Object_34* STL_IntScalarTreeMap_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_34*>(k3_006A4DC0, game::exe::fn::other::STL_IntScalarTreeMap_InsertHint_006A4DC0, self, {a1, a2, a3, a4}); }
inline Object_13* function_6AC2F0(Word a1, Word a2, Word a3) { return callVia<Object_13*>(k3_006AC2F0, game::exe::fn::ships::fn_6AC2F0, 0, {a1, a2, a3}); }
inline s32 function_6ACCA0(Word self, Word a1) { return callVia<s32>(k3_006ACCA0, game::exe::fn::other::fn_6ACCA0, self, {a1}); }
inline Object_18* AirOps_GetBlock(Word self, Word edx_) { return callRegistersVia<Object_18*>(k3_006BCD20, game::exe::fn::planes::airBaseOf, self, edx_); }
inline s32 SettingsKeyedString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_008397A0, game::exe::fn::other::BSP_SettingsKeyedString_CopyConstruct, self, {a1}); }
inline s32 STL_FillSettingsKeyedStrings(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008399B0, game::exe::fn::other::STL_FillSettingsKeyedStrings_008399B0, 0, {a1, a2, a3}); }
inline s32 STL_UninitializedCopySettingsKeyedStrings(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00839DF0, game::exe::fn::app::STL_UninitializedCopySettingsKeyedStrings_00839D, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_839F70(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00839F70, game::exe::fn::other::fn_839F70, 0, {a1, a2, a3}); }
inline s32 function_83A7A0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0083A7A0, game::exe::fn::script::fn_83A7A0, self, {a1, a2, a3}); }
inline s32 function_83AA60(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0083AA60, game::exe::fn::other::fn_83AA60, self, {a1, a2, a3}); }
inline Object_35* function_84FC50(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_35*>(k3_0084FC50, game::exe::fn::scene::fn_84FC50, self, {a1, a2, a3, a4, a5}); }
inline s32 TickSubnode_Reparent(Word self, Word a1) { return callVia<s32>(k3_00876020, game::exe::fn::step::move, self, {a1}); }
inline s32 EntityPlaceAndCommit(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00923870, game::exe::fn::entity::enterScene, self, {a1, a2, a3}); }
}
}
