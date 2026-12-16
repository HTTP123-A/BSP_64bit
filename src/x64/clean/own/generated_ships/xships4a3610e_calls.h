// xships4a3610e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships4a3610e_types.h"

namespace game::xships4a3610e {
constexpr u32 kText_LandVehicleclasses = 0xCE6710;   // "LandVehicleclasses"
constexpr u32 kText_PkJ = 0xCE69D4;   // "PkJ"
constexpr u32 kText_SoldierTypes = 0xCE6700;   // "SoldierTypes"
inline Ref<EnumTable>& g_E1867C = global<Ref<EnumTable>>(0xE1867C);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x441F30, self, {a1, a2, a3, a4}); }
inline s32 increment_native_soldier_loop_iterator(Word self) { return call<s32>(0x443880, self); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return call<s32>(0x450540, self, {a1}); }
inline s32 STL_CheckedFloatVector_InsertOne(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x45A120, self, {a1, a2, a3, a4}); }
inline u32 VehicleVisualClass_GetOrCreate(Word self) { return callVia<u32>(k3_0047B3C0, 0x47B3C0, self); }
inline s32 function_47D090(Word self) { return call<s32>(0x47D090, self); }
inline s32 TrafficWeights_Normalize(Word self) { return callVia<s32>(k3_004809F0, 0x4809F0, self); }
inline u32 WeightedIndex_PickBySeed(Word self, Word edx_) { return callRegisters<u32>(0x480A90, self, edx_); }
inline WeightedIndex* function_484660(Word self) { return callVia<WeightedIndex*>(k3_00484660, 0x484660, self); }
inline s32 STL_BitIterator_Advance(Word self, Word a1) { return call<s32>(0x48D3B0, self, {a1}); }
inline SceneEnumDecl* EnumTable_ReadWord(Word self, Word ebx_, Word a1) { return callWith<SceneEnumDecl*>(0x48E960, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 function_495770(Word self, Word a1, Word a2) { return call<s32>(0x495770, self, {a1, a2}); }
inline s32 function_495830(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x495830, self, {a1, a2, a3, a4}); }
inline s32 function_4958C0(Word self, Word a1, Word a2) { return call<s32>(0x4958C0, self, {a1, a2}); }
inline s32 function_495980(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x495980, self, {a1, a2, a3, a4}); }
inline s32 function_495A20(Word self, Word a1, Word a2) { return call<s32>(0x495A20, self, {a1, a2}); }
inline s32 ListChildNode_Construct(Word self, Word a1) { return callVia<s32>(k3_00496920, 0x496920, self, {a1}); }
inline s32 STL_CheckedBitVector_Resize(Word self, Word a1, Word a2) { return call<s32>(0x49DF50, self, {a1, a2}); }
inline s32 STL_CheckedNativeStringVector_Resize(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x49E050, self, {a1, a2, a3}); }
inline s32 function_49E150(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0049E150, 0x49E150, self, {a1, a2, a3, a4, a5}); }
inline u32 SoldierClass_GetOrLoad(Word self) { return callVia<u32>(k3_004B1400, 0x4B1400, self); }
inline s32 SceneEnumDecl_FindNameByValue(Word self, Word a1) { return callVia<s32>(k3_008F0D80, 0x8F0D80, self, {a1}); }
inline VehicleVisualClass* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<VehicleVisualClass*>(0x964790, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
