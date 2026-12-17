// xweapons4407a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons4407a0e_types.h"

namespace game::xweapons4407a0e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_DeviceClass = game::exe::var::rdata::rdata_CE4480;   // table of functions
constexpr u32 kTable_DeviceClassRegistry = game::exe::var::rdata::rdata_CE44DC;   // table of functions
constexpr u32 kTable_out_of_range_std = game::exe::var::rdata::logicErrorVtable;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_D = game::exe::var::rdata::rdata_CE4530;   // " (D"
inline Ref<Object_4>& g_E17BF4 = global<Ref<Object_4>>(game::exe::var::data::data_E17BF4);
namespace exe {
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, game::exe::fn::scene::endSingleton, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 NativeLegacyLogicError_Copy(Word self, Word a1) { return callVia<s32>(k3_004118D0, game::exe::fn::other::BSP_NativeLegacyLogicError_Copy, self, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return callVia<SingletonLifetime*>(k3_00415350, game::exe::fn::shared::getSingletons, 0); }
inline s32 DeviceClassRegistry_ResizeSlots(Word self, Word a1) { return callVia<s32>(k3_00440180, game::exe::fn::weapons::BSP_DeviceClassRegistry_ResizeSlots, self, {a1}); }
inline Object_11* function_440380() { return callVia<Object_11*>(k3_00440380, game::exe::fn::other::fn_440380, 0); }
inline Object_4* DeviceClassRegistry_GetSingleton(Word self) { return callVia<Object_4*>(k3_00441780, game::exe::fn::weapons::BSP_DeviceClassRegistry_GetSingleton, self); }
inline s32 DamageableClass_Destruct(Word self) { return callVia<s32>(k3_0087C700, game::exe::fn::other::BSP_DamageableClass_Destruct, self); }
}
}
