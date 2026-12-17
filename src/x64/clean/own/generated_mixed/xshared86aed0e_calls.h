// xshared86aed0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared86aed0e_types.h"

namespace game::xshared86aed0e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_FixedStepCallbackRegistry = game::exe::var::rdata::rdata_D0DEA4;   // table of functions
constexpr u32 kTable_PendingRegistry = game::exe::var::rdata::rdata_D0DEA0;   // table of functions
constexpr u32 kTable_UnitTickElement = game::exe::var::rdata::rdata_D0DEC8;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline Ref<TickRegistration>& g_E0B708 = global<Ref<TickRegistration>>(game::exe::var::data::data_E0B708);
inline s32& g_F878C8 = global<s32>(game::exe::var::singleton::keptAt2);
inline s32& g_F878CC = global<s32>(game::exe::var::singleton::keptAt);
inline s32& g_F878D0 = global<s32>(game::exe::var::data::data_F878D0);
namespace exe {
inline s32 GamepadForce_RemoveCurrentRequest(Word self) { return callVia<s32>(k3_00A957F0, game::exe::fn::camera::BSP_GamepadForce_RemoveCurrentRequest, self); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
inline s32 NativeQwordVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_0086A350, game::exe::fn::other::BSP_NativeQwordVector_Reserve_0086A350, self, {a1}); }
inline s32 UnitTickElement_ClearSubList(Word self) { return callVia<s32>(k3_00874F00, game::exe::fn::other::BSP_UnitTickElement_ClearSubList, self); }
inline Object_13* PendingRegistry_Get(Word self) { return callVia<Object_13*>(k3_00875280, game::exe::fn::shared::lockOfTree, self); }
}
}
