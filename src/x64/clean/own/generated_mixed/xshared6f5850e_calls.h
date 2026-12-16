// xshared6f5850e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared6f5850e_types.h"

namespace game::xshared6f5850e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_CG = 0xCF88F8;   // table of functions
constexpr u32 kTable_TypeId = 0xCFB6C4;   // table of functions
constexpr u32 kTable_UnitDebugInspector = 0xCFB9AC;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline s32& g_E19AA4 = global<s32>(0xE19AA4);
inline s32& g_E19AAC = global<s32>(0xE19AAC);
inline Ref<Object_2>& g_109DB7C = global<Ref<Object_2>>(0x109DB7C);
namespace exe {
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, 0xBD0C30, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, 0x42BCA0, self); }
inline Object_7* Singleton00E19AAC_GetOrCreate(Word self) { return call<Object_7*>(0x51F5E0, self); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 ObserverMember9348_Destruct(Word self) { return call<s32>(0x6E0860, self); }
inline s32 BombProjectile_Destruct(Word self) { return callVia<s32>(k3_006E2A20, 0x6E2A20, self); }
inline s32 CommandBuilding_Destruct(Word self, Word ebx_) { return callWith<s32>(0x6F5AE0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 UnitDebugInspector_PrintUnitPanel(Word self, Word a1) { return callVia<s32>(k3_006FBAD0, 0x6FBAD0, self, {a1}); }
}
}
