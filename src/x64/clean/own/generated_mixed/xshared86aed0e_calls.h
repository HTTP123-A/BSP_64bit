// xshared86aed0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared86aed0e_types.h"

namespace game::xshared86aed0e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_FixedStepCallbackRegistry = 0xD0DEA4;   // table of functions
constexpr u32 kTable_PendingRegistry = 0xD0DEA0;   // table of functions
constexpr u32 kTable_UnitTickElement = 0xD0DEC8;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
inline Ref<TickRegistration>& g_E0B708 = global<Ref<TickRegistration>>(0xE0B708);
inline s32& g_F878C8 = global<s32>(0xF878C8);
inline s32& g_F878CC = global<s32>(0xF878CC);
inline s32& g_F878D0 = global<s32>(0xF878D0);
namespace exe {
inline s32 GamepadForce_RemoveCurrentRequest(Word self) { return callVia<s32>(k3_00A957F0, 0xA957F0, self); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, 0x41CC80, self); }
inline s32 NativeQwordVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_0086A350, 0x86A350, self, {a1}); }
inline s32 UnitTickElement_ClearSubList(Word self) { return call<s32>(0x874F00, self); }
inline Object_13* PendingRegistry_Get(Word self) { return call<Object_13*>(0x875280, self); }
}
}
