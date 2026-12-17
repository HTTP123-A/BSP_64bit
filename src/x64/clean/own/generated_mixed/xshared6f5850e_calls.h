// xshared6f5850e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared6f5850e_types.h"

namespace game::xshared6f5850e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_CG = game::exe::vtable::NoOwner;   // table of functions
constexpr u32 kTable_TypeId = game::exe::var::rdata::rdata_CFB6C4;   // table of functions
constexpr u32 kTable_UnitDebugInspector = game::exe::var::rdata::rdata_CFB9AC;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline s32& g_E19AA4 = global<s32>(game::exe::var::physics::kindsEnd);
inline s32& g_E19AAC = global<s32>(game::exe::var::data::data_E19AAC);
inline Ref<Object_2>& g_109DB7C = global<Ref<Object_2>>(game::exe::var::data::data_109DB7C);
namespace exe {
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, game::exe::fn::scene::endSingleton, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, game::exe::fn::ai::BSP_TargetObserver_Destruct, self); }
inline Object_7* Singleton00E19AAC_GetOrCreate(Word self) { return callVia<Object_7*>(k3_0051F5E0, game::exe::fn::app::BSP_Singleton00E19AAC_GetOrCreate, self); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 ObserverMember9348_Destruct(Word self) { return callVia<s32>(k3_006E0860, game::exe::fn::director::destructTargetWatcher, self); }
inline s32 BombProjectile_Destruct(Word self) { return callVia<s32>(k3_006E2A20, game::exe::fn::weapons::BSP_BombProjectile_Destruct, self); }
inline s32 CommandBuilding_Destruct(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_CommandBuilding_Destruct, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 UnitDebugInspector_PrintUnitPanel(Word self, Word a1) { return callVia<s32>(k3_006FBAD0, game::exe::fn::other::BSP_UnitDebugInspector_PrintUnitPanel, self, {a1}); }
}
}
