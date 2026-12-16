// xweapons4407a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons4407a0e_types.h"

namespace game::xweapons4407a0e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_DeviceClass = 0xCE4480;   // table of functions
constexpr u32 kTable_DeviceClassRegistry = 0xCE44DC;   // table of functions
constexpr u32 kTable_out_of_range_std = 0xD6926C;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_D = 0xCE4530;   // " (D"
inline Ref<Object_4>& g_E17BF4 = global<Ref<Object_4>>(0xE17BF4);
namespace exe {
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, 0xBD0C30, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 NativeLegacyLogicError_Copy(Word self, Word a1) { return callVia<s32>(k3_004118D0, 0x4118D0, self, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
inline s32 DeviceClassRegistry_ResizeSlots(Word self, Word a1) { return call<s32>(0x440180, self, {a1}); }
inline Object_11* function_440380() { return call<Object_11*>(0x440380, 0); }
inline Object_4* DeviceClassRegistry_GetSingleton(Word self) { return callVia<Object_4*>(k3_00441780, 0x441780, self); }
inline s32 DamageableClass_Destruct(Word self) { return call<s32>(0x87C700, self); }
}
}
