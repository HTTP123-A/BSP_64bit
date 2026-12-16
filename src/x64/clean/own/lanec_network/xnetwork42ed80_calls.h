// xnetwork42ed80_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork42ed80_types.h"

namespace game::xnetwork42ed80 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_CommandControllerBase = 0xCFD99C;   // table of functions
constexpr u32 kTable_HudPlaneSpawnScreen = 0xCF4914;   // table of functions
constexpr u32 kTable_HudPlaneSpawnScreen_ = 0xCF490C;   // table of functions
constexpr u32 kTable_HudPlaneSpawnScreen__ = 0xCF48F4;   // table of functions
constexpr u32 kTable_MotherShipSite = 0xCF89B4;   // table of functions
constexpr u32 kTable_PlaneNeighbours = 0xD06B88;   // table of functions
constexpr u32 kTable_PlaneNeighbours_ = 0xD06C58;   // table of functions
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline float& g_109048C = global<float>(0x109048C);
namespace exe {
inline s32 STL_TreeIter_Dec(Word self) { return call<s32>(0xAD4040, self); }
inline Object_47* STL_Tree_InsertAndRebalance(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_47*>(0xAD4600, self, {a1, a2, a3, a4}); }
inline float OceanSpectrum_PhillipsTerm(Word self, Word a1, Word a2) { return callFloat(0xB94CA0, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 RandomState_Seed(Word self, Word a1) { return call<s32>(0xBF0CF0, self, {a1}); }
inline float RandomState_NormalFloat(Word self, Word a1, Word a2) { return callFloat(0xBF0DF0, self, {a1, a2}); }
inline CameraMover* operator_new(Word a1) { return call<CameraMover*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline float Math_TangentX87Float(Word a1) { return callFloat(0x412E20, 0, {a1}); }
inline s32 STL_allocate_20B(Word self) { return call<s32>(0x413270, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 function_420250() { return callVia<s32>(k3_00420250, 0x420250, 0); }
inline s32 function_421470(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00421470, 0x421470, self, edx_, {a1, a2}); }
inline s32 CameraMover_ConstructBase(Word self) { return call<s32>(0x432750, self); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline s32 Game_SetCameraMover(Word self, Word a1) { return call<s32>(0x4BC410, self, {a1}); }
inline s32 GameInputContexts_PushLevel(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return call<s32>(0x4D8A50, 0, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline Object_33* STL_IntScalarTree_AllocateHead_N18() { return call<Object_33*>(0x554EC0, 0); }
inline s32 STL_IntScalarTree_EraseRange_N18(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x5572F0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_5578C0(Word self, Word a1) { return callVia<s32>(k3_005578C0, 0x5578C0, self, {a1}); }
inline s32 STL_IntScalarTree_CopyConstruct_N18(Word self, Word a1) { return call<s32>(0x558570, self, {a1}); }
inline s32 PlaneSpawnCamera_SetTargets(Word self, Word a1, Word a2) { return callVia<s32>(k3_0060CD50, 0x60CD50, self, {a1, a2}); }
inline s32 function_64A5B0(Word self) { return call<s32>(0x64A5B0, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 STL_Tree_Lbound_StrKeyCI_N28(Word self, Word a1) { return call<s32>(0x69CCF0, self, {a1}); }
inline Object_24* STL_Tree_InsertHint_IntKey_N18A(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_24*>(0x6A0E90, self, {a1, a2, a3, a4}); }
inline s32 STL_StringDescriptorVectorPair_Construct(Word self, Word a1, Word a2) { return call<s32>(0x6A19A0, self, {a1, a2}); }
inline Object_28* STL_DescriptorVectorMap_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_28*>(0x6A3AB0, self, {a1, a2, a3, a4}); }
inline Object_34* STL_IntScalarTreeMap_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_34*>(0x6A4DC0, self, {a1, a2, a3, a4}); }
inline Object_13* function_6AC2F0(Word a1, Word a2, Word a3) { return call<Object_13*>(0x6AC2F0, 0, {a1, a2, a3}); }
inline s32 function_6ACCA0(Word self, Word a1) { return call<s32>(0x6ACCA0, self, {a1}); }
inline Object_18* AirOps_GetBlock(Word self, Word edx_) { return callRegistersVia<Object_18*>(k3_006BCD20, 0x6BCD20, self, edx_); }
inline s32 SettingsKeyedString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_008397A0, 0x8397A0, self, {a1}); }
inline s32 STL_FillSettingsKeyedStrings(Word a1, Word a2, Word a3) { return call<s32>(0x8399B0, 0, {a1, a2, a3}); }
inline s32 STL_UninitializedCopySettingsKeyedStrings(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x839DF0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_839F70(Word a1, Word a2, Word a3) { return call<s32>(0x839F70, 0, {a1, a2, a3}); }
inline s32 function_83A7A0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0083A7A0, 0x83A7A0, self, {a1, a2, a3}); }
inline s32 function_83AA60(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x83AA60, self, {a1, a2, a3}); }
inline Object_35* function_84FC50(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<Object_35*>(0x84FC50, self, {a1, a2, a3, a4, a5}); }
inline s32 TickSubnode_Reparent(Word self, Word a1) { return call<s32>(0x876020, self, {a1}); }
inline s32 EntityPlaceAndCommit(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x923870, self, {a1, a2, a3}); }
}
}
