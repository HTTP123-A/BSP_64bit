// xscene48a650e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene48a650e_types.h"

namespace game::xscene48a650e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_SceneProxy = game::exe::var::rdata::rdata_CE6660;   // table of functions
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline CString* NativeString_DataOrEmpty(Word self) { return callVia<CString*>(k3_00419CA0, game::exe::fn::other::BSP_NativeString_DataOrEmpty, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, game::exe::fn::cString::compareInsensitive, self, edx_); }
inline s32 PropertyMap_FindBorrowedKeyNode(Word self, Word a1, Word a2) { return callVia<s32>(k3_0043B8B0, game::exe::fn::other::BSP_PropertyMap_FindBorrowedKeyNode, self, {a1, a2}); }
inline s32 SceneTrafficRuntime_RemapSideTemplates(Word self) { return callVia<s32>(k3_00487470, game::exe::fn::other::BSP_SceneTrafficRuntime_RemapSideTemplates, self); }
inline s32 TrafficBounds_IsInView(Word self, Word a1, Word a2) { return callVia<s32>(k3_004879B0, game::exe::fn::scene::trafficCell, self, {a1, a2}); }
inline s32 STL_Tree_Find(Word self, Word a1, Word a2) { return callVia<s32>(k3_00488630, game::exe::fn::other::STL_Tree_Find_00488630, self, {a1, a2}); }
inline s32 EnumSymbol_Bucket(Word a1) { return callVia<s32>(k3_004895B0, game::exe::fn::other::BSP_EnumSymbol_Bucket, 0, {a1}); }
inline s32 ListNode_Destruct(Word self) { return callVia<s32>(k3_00489DD0, game::exe::fn::other::BSP_ListNode_Destruct, self); }
inline Object_17* EnumSymbol_FindNode(Word self, Word a1, Word a2) { return callVia<Object_17*>(k3_0048D480, game::exe::fn::other::BSP_EnumSymbol_FindNode, self, {a1, a2}); }
inline bool Game_IsAabbInView(Word self, Word a1) { return callVia<bool>(k3_004B48E0, game::exe::fn::scene::gameSees, self, {a1}); }
inline s32 Entity_InheritRaceAndActivate(Word self) { return callVia<s32>(k3_00923840, game::exe::fn::physics::wakeThing, self); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
}
}
