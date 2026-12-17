// xscene874bc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene874bc0e_types.h"

namespace game::xscene874bc0e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_FixedStepCallbackRegistry = game::exe::var::rdata::rdata_D0DEA4;   // table of functions
constexpr u32 kTable_PendingRegistry = game::exe::var::rdata::rdata_D0DEA0;   // table of functions
constexpr u32 kTable_SessionMessage86 = game::exe::var::rdata::rdata_D02D6C;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_damage = game::exe::var::text::damage;   // "damage"
constexpr u32 kText_damagedGFXLevel = game::exe::var::text::damagedGFXLevel;   // "damagedGFXLevel"
constexpr u32 kText_fragile = game::exe::var::text::fragile;   // "_fragile"
inline s32& g_0 = global<s32>(0x0);
inline Ref<FixedStepCallback>& g_E0B778 = global<Ref<FixedStepCallback>>(game::exe::var::data::data_E0B778);
inline Ref<Object_21>& g_E188A8 = global<Ref<Object_21>>(game::exe::var::theGame);
inline s32& g_F878D8 = global<s32>(game::exe::var::data::data_F878D8);
inline s32& g_F878DC = global<s32>(game::exe::var::data::data_F878DC);
namespace exe {
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, game::exe::fn::taggedValue::equals, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 NetEntity_WriteReplicationState(Word self, Word a1) { return callVia<s32>(k3_0077C160, game::exe::fn::other::BSP_NetEntity_WriteReplicationState, self, {a1}); }
inline s32 SessionOwner_BroadcastMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C7B0, game::exe::fn::unit::sendToOthers, self, {a1, a2}); }
inline Object_12* FixedStepCallbackRegistry_GetSingleton(Word self) { return callVia<Object_12*>(k3_00875340, game::exe::fn::app::BSP_FixedStepCallbackRegistry_GetSingleton, self); }
inline s32 UnitInstance_SetModelGroupState(Word self, Word a1) { return callVia<s32>(k3_00876EC0, game::exe::fn::unit::setLook, self, {a1}); }
inline s32 UnitInstance_SetHealthFromScale255(Word self, Word a1) { return callVia<s32>(k3_00877CD0, game::exe::fn::other::BSP_UnitInstance_SetHealthFromScale255, self, {a1}); }
}
}
