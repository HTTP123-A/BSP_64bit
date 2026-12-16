// xmission910f10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission910f10e_types.h"

namespace game::xmission910f10e {
constexpr u32 kFunction_MissionScoreRecord_ConstructNativeContainers_Provisional = 0x91CE90;
constexpr u32 kFunction_MissionScoreRecord_Destruct = 0x593570;
constexpr u32 kTable_ScoringManager = 0xD18ACC;   // table of functions
namespace exe {
inline s32 spawn_member_adjust_heap_placed(Word self, Word edx_, Word a1, const void* arguments) { return callPlaced<s32>(0x945EE0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {a1}, arguments); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline Object_15* function_582840() { return call<Object_15*>(0x582840, 0); }
inline s32 STL_MissionFloatTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x58AE10, self, {a1, a2, a3, a4, a5}); }
inline Object_13* function_63B110() { return call<Object_13*>(0x63B110, 0); }
inline s32 function_63FB30(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x63FB30, self, {a1, a2, a3, a4, a5}); }
inline s32 IntStringIntRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00660540, 0x660540, self, {a1}); }
inline s32 ScenePropertyBag_Construct(Word self, Word a1) { return callVia<s32>(k3_008F41A0, 0x8F41A0, self, {a1}); }
inline Object_14* function_907CF0() { return call<Object_14*>(0x907CF0, 0); }
inline s32 function_90E290(Word self, Word a1) { return callVia<s32>(k3_0090E290, 0x90E290, self, {a1}); }
inline Object_5* function_910920(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_5*>(k3_00910920, 0x910920, self, {a1, a2, a3, a4}); }
inline s32 function_911470(Word self, Word a1) { return callVia<s32>(k3_00911470, 0x911470, self, {a1}); }
inline s32 function_911B30(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x911B30, self, {a1, a2, a3, a4, a5}); }
inline s32 SpawnMember_SeedPropertyBag(Word self, Word a1) { return call<s32>(0x9420A0, self, {a1}); }
}
}
