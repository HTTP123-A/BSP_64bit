#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h49d690_types.h"

namespace game::h49d690 {
constexpr u32 kTable_ListNode = 0xCE6600;   // table of functions
constexpr u32 kText_PartyPairs = 0xCE6878;   // "PartyPairs"
constexpr u32 kText_Scripts_datatables_TrafficGlobals_lua = 0xCE6884;   // "Scripts\datatables\TrafficGlobals.lua"
constexpr u32 kText_Soldiers = 0xCE686C;   // "Soldiers"
constexpr u32 kText_Vehicles = 0xCE562C;   // "Vehicles"
namespace exe {
inline void LuaObject_Construct(Word self) { callVia<u32>(k3_00B65F50, 0xB65F50, self); }
inline const char* LuaObject_GetString(Word self) { return call<const char*>(0xB662B0, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, 0xB66420, 0, {a1}); }
inline void LuaStateOwner_Close(Word self) { call(0xB669A0, self); }
inline void LuaStateOwner_Construct(Word self) { call(0xB66BD0, self); }
inline void LuaObject_IterateFirst(Word self, Word a1, Word a2) { callVia<u32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline void LuaObject_IterateNext(Word self, Word a1, Word a2) { call(0xB67190, self, {a1, a2}); }
inline void LuaObject_Assign(Word self, Word a1) { call(0xB67690, self, {a1}); }
inline void LuaObject_Destruct(Word self) { call(0xB67700, self); }
inline LuaObject* LuaObject_GetByName(Word self, Word result, Word name) { return call<LuaObject*>(0xB67800, self, {result, name}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline void LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { call(0xB69D40, self, {a1, a2}); }
inline void LuaStateOwner_Open(Word self, Word a1) { call(0xB6A020, self, {a1}); }
inline s32 STL_TrafficGroupList_AllocateSentinel() { return call<s32>(0x485270, 0); }
inline String* TrafficPairMap_LookupOrInsert(Word self, Word name) { return call<String*>(0x49C9C0, self, {name}); }
}
}
