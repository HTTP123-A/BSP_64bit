// xships4a3610e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships4a3610e_types.h"

namespace game::xships4a3610e {
constexpr u32 kText_LandVehicleclasses = game::exe::var::text::LandVehicleclasses;   // "LandVehicleclasses"
constexpr u32 kText_PkJ = game::exe::var::text::PkJ;   // "PkJ"
constexpr u32 kText_SoldierTypes = game::exe::var::text::SoldierTypes;   // "SoldierTypes"
inline Ref<EnumTable>& g_E1867C = global<Ref<EnumTable>>(game::exe::var::data::data_E1867C);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00441F30, game::exe::fn::other::fn_441F30, self, {a1, a2, a3, a4}); }
inline s32 increment_native_soldier_loop_iterator(Word self) { return callVia<s32>(k3_00443880, game::exe::fn::other::BSP_increment_native_soldier_loop_iterator_00443, self); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {a1}); }
inline s32 STL_CheckedFloatVector_InsertOne(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0045A120, game::exe::fn::other::STL_CheckedFloatVector_InsertOne_0045A120, self, {a1, a2, a3, a4}); }
inline u32 VehicleVisualClass_GetOrCreate(Word self) { return callVia<u32>(k3_0047B3C0, game::exe::fn::other::BSP_VehicleVisualClass_GetOrCreate, self); }
inline s32 function_47D090(Word self) { return callVia<s32>(k3_0047D090, game::exe::fn::other::fn_47D090, self); }
inline s32 TrafficWeights_Normalize(Word self) { return callVia<s32>(k3_004809F0, game::exe::fn::other::BSP_TrafficWeights_Normalize_004809f0, self); }
inline u32 WeightedIndex_PickBySeed(Word self, Word edx_) { return callRegistersVia<u32>(k3_00480A90, game::exe::fn::other::BSP_WeightedIndex_PickBySeed, self, edx_); }
inline WeightedIndex* function_484660(Word self) { return callVia<WeightedIndex*>(k3_00484660, game::exe::fn::scene::fn_484660, self); }
inline s32 STL_BitIterator_Advance(Word self, Word a1) { return callVia<s32>(k3_0048D3B0, game::exe::fn::other::STL_BitIterator_Advance_0048D3B0, self, {a1}); }
inline SceneEnumDecl* EnumTable_ReadWord(Word self, Word ebx_, Word a1) { return callWith<SceneEnumDecl*>(game::exe::fn::other::BSP_EnumTable_ReadWord, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 function_495770(Word self, Word a1, Word a2) { return callVia<s32>(k3_00495770, game::exe::fn::other::fn_495770, self, {a1, a2}); }
inline s32 function_495830(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00495830, game::exe::fn::other::fn_495830, self, {a1, a2, a3, a4}); }
inline s32 function_4958C0(Word self, Word a1, Word a2) { return callVia<s32>(k3_004958C0, game::exe::fn::other::fn_4958C0, self, {a1, a2}); }
inline s32 function_495980(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00495980, game::exe::fn::other::fn_495980, self, {a1, a2, a3, a4}); }
inline s32 function_495A20(Word self, Word a1, Word a2) { return callVia<s32>(k3_00495A20, game::exe::fn::other::fn_495A20, self, {a1, a2}); }
inline s32 ListChildNode_Construct(Word self, Word a1) { return callVia<s32>(k3_00496920, game::exe::fn::other::BSP_ListChildNode_Construct, self, {a1}); }
inline s32 STL_CheckedBitVector_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0049DF50, game::exe::fn::other::STL_CheckedBitVector_Resize_0049DF50, self, {a1, a2}); }
inline s32 STL_CheckedNativeStringVector_Resize(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0049E050, game::exe::fn::other::STL_CheckedNativeStringVector_Resize_0049E050, self, {a1, a2, a3}); }
inline s32 function_49E150(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0049E150, game::exe::fn::shared::fn_49E150, self, {a1, a2, a3, a4, a5}); }
inline u32 SoldierClass_GetOrLoad(Word self) { return callVia<u32>(k3_004B1400, game::exe::fn::other::SoldierClass_GetOrLoad_004B1400, self); }
inline s32 SceneEnumDecl_FindNameByValue(Word self, Word a1) { return callVia<s32>(k3_008F0D80, game::exe::fn::other::BSP_SceneEnumDecl_FindNameByValue, self, {a1}); }
inline VehicleVisualClass* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<VehicleVisualClass*>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
