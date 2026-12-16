#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5638f0_types.h"

namespace game::h5638f0 {
constexpr u32 kText_ColumnName = 0xCEEA08;   // "ColumnName"
constexpr u32 kText_Columns = 0xCEE9F4;   // "Columns"
constexpr u32 kText_ID = 0xCE59B4;   // "ID"
constexpr u32 kText_LB_UniqueID = 0xCEEA1C;   // "LB_UniqueID"
constexpr u32 kText_LBoards = 0xCEEA14;   // "LBoards"
constexpr u32 kText_Leaderboards = 0xCEEA28;   // "Leaderboards"
constexpr u32 kText_Name = 0xCE8ED0;   // "Name"
constexpr u32 kText_Scripts_datatables_Leaderboards_lua = 0xCEEA38;   // "Scripts/datatables/Leaderboards.lua"
constexpr u32 kText_TableDesc = 0xCEE9FC;   // "TableDesc"
inline auto& g_E19434 = global<IntegerVector[3]>(0xE19434);
inline RowVector& g_E19464 = global<RowVector>(0xE19464);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline const char* LuaObject_GetString(Word self) { return call<const char*>(0xB662B0, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline s32 LuaObject_Assign(Word self, Word a1) { return call<s32>(0xB67690, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return call<s32>(0xB67700, self); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return call<s32>(0xB6A020, self, {a1}); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x441F30, self, {a1, a2, a3, a4}); }
inline s32 LeaderboardRow_Destroy(Word self) { return callVia<s32>(k3_005617C0, 0x5617C0, self); }
inline s32 STL_LeaderboardRowVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x562F80, self, {a1, a2, a3, a4, a5}); }
inline s32 function_5636D0(Word self, Word a1) { return call<s32>(0x5636D0, self, {a1}); }
}
}
