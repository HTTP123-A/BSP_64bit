// xscene874bc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene874bc0e_types.h"

namespace game::xscene874bc0e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_FixedStepCallbackRegistry = 0xD0DEA4;   // table of functions
constexpr u32 kTable_PendingRegistry = 0xD0DEA0;   // table of functions
constexpr u32 kTable_SessionMessage86 = 0xD02D6C;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_damage = 0xCFD7C8;   // "damage"
constexpr u32 kText_damagedGFXLevel = 0xD0DEE8;   // "damagedGFXLevel"
constexpr u32 kText_fragile = 0xD0DEF8;   // "_fragile"
inline s32& g_0 = global<s32>(0x0);
inline Ref<FixedStepCallback>& g_E0B778 = global<Ref<FixedStepCallback>>(0xE0B778);
inline Ref<Object_21>& g_E188A8 = global<Ref<Object_21>>(0xE188A8);
inline s32& g_F878D8 = global<s32>(0xF878D8);
inline s32& g_F878DC = global<s32>(0xF878DC);
namespace exe {
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, 0xBD1860, 0); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, 0xBD5680, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 NetEntity_WriteReplicationState(Word self, Word a1) { return callVia<s32>(k3_0077C160, 0x77C160, self, {a1}); }
inline s32 SessionOwner_BroadcastMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C7B0, 0x77C7B0, self, {a1, a2}); }
inline Object_12* FixedStepCallbackRegistry_GetSingleton(Word self) { return call<Object_12*>(0x875340, self); }
inline s32 UnitInstance_SetModelGroupState(Word self, Word a1) { return call<s32>(0x876EC0, self, {a1}); }
inline s32 UnitInstance_SetHealthFromScale255(Word self, Word a1) { return callVia<s32>(k3_00877CD0, 0x877CD0, self, {a1}); }
}
}
