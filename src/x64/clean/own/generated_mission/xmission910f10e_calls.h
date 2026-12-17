// xmission910f10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission910f10e_types.h"

namespace game::xmission910f10e {
constexpr u32 kFunction_MissionScoreRecord_ConstructNativeContainers_Provisional = game::exe::fn::script::BSP_MissionScoreRecord_ConstructNativeContainers;
constexpr u32 kFunction_MissionScoreRecord_Destruct = game::exe::fn::script::BSP_MissionScoreRecord_Destruct;
constexpr u32 kTable_ScoringManager = game::exe::var::rdata::rdata_D18ACC;   // table of functions
namespace exe {
inline s32 spawn_member_adjust_heap_placed(Word self, Word edx_, Word a1, const void* arguments) { return callPlaced<s32>(game::exe::fn::other::spawn_member_adjust_heap_00945ee0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {a1}, arguments); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline Object_15* function_582840() { return callVia<Object_15*>(k3_00582840, game::exe::fn::other::fn_582840, 0); }
inline s32 STL_MissionFloatTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0058AE10, game::exe::fn::script::STL_MissionFloatTree_EraseRange_0058ae10, self, {a1, a2, a3, a4, a5}); }
inline Object_13* function_63B110() { return callVia<Object_13*>(k3_0063B110, game::exe::fn::other::fn_63B110, 0); }
inline s32 function_63FB30(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0063FB30, game::exe::fn::other::fn_63FB30, self, {a1, a2, a3, a4, a5}); }
inline s32 IntStringIntRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00660540, game::exe::fn::other::BSP_IntStringIntRecord_CopyConstruct_00660540, self, {a1}); }
inline s32 ScenePropertyBag_Construct(Word self, Word a1) { return callVia<s32>(k3_008F41A0, game::exe::fn::bag::make, self, {a1}); }
inline Object_14* function_907CF0() { return callVia<Object_14*>(k3_00907CF0, game::exe::fn::other::fn_907CF0, 0); }
inline s32 function_90E290(Word self, Word a1) { return callVia<s32>(k3_0090E290, game::exe::fn::mission::fn_90E290, self, {a1}); }
inline Object_5* function_910920(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_5*>(k3_00910920, game::exe::fn::mission::fn_910920, self, {a1, a2, a3, a4}); }
inline s32 function_911470(Word self, Word a1) { return callVia<s32>(k3_00911470, game::exe::fn::mission::fn_911470, self, {a1}); }
inline s32 function_911B30(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00911B30, game::exe::fn::other::fn_911B30, self, {a1, a2, a3, a4, a5}); }
inline s32 SpawnMember_SeedPropertyBag(Word self, Word a1) { return callVia<s32>(k3_009420A0, game::exe::fn::other::BSP_SpawnMember_SeedPropertyBag, self, {a1}); }
}
}
