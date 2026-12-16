// xscene48a650e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene48a650e_types.h"

namespace game::xscene48a650e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_SceneProxy = 0xCE6660;   // table of functions
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline CString* NativeString_DataOrEmpty(Word self) { return call<CString*>(0x419CA0, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, 0x438E10, self, edx_); }
inline s32 PropertyMap_FindBorrowedKeyNode(Word self, Word a1, Word a2) { return callVia<s32>(k3_0043B8B0, 0x43B8B0, self, {a1, a2}); }
inline s32 SceneTrafficRuntime_RemapSideTemplates(Word self) { return callVia<s32>(k3_00487470, 0x487470, self); }
inline s32 TrafficBounds_IsInView(Word self, Word a1, Word a2) { return callVia<s32>(k3_004879B0, 0x4879B0, self, {a1, a2}); }
inline s32 STL_Tree_Find(Word self, Word a1, Word a2) { return call<s32>(0x488630, self, {a1, a2}); }
inline s32 EnumSymbol_Bucket(Word a1) { return call<s32>(0x4895B0, 0, {a1}); }
inline s32 ListNode_Destruct(Word self) { return callVia<s32>(k3_00489DD0, 0x489DD0, self); }
inline Object_17* EnumSymbol_FindNode(Word self, Word a1, Word a2) { return callVia<Object_17*>(k3_0048D480, 0x48D480, self, {a1, a2}); }
inline bool Game_IsAabbInView(Word self, Word a1) { return call<bool>(0x4B48E0, self, {a1}); }
inline s32 Entity_InheritRaceAndActivate(Word self) { return callVia<s32>(k3_00923840, 0x923840, self); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
}
}
