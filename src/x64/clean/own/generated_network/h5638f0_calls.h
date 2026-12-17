#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5638f0_types.h"

namespace game::h5638f0 {
constexpr u32 kText_ColumnName = game::exe::var::text::ColumnName;   // "ColumnName"
constexpr u32 kText_Columns = game::exe::var::text::Columns;   // "Columns"
constexpr u32 kText_ID = game::exe::var::text::ID;   // "ID"
constexpr u32 kText_LB_UniqueID = game::exe::var::text::LB_UniqueID;   // "LB_UniqueID"
constexpr u32 kText_LBoards = game::exe::var::text::LBoards;   // "LBoards"
constexpr u32 kText_Leaderboards = game::exe::var::text::Leaderboards;   // "Leaderboards"
constexpr u32 kText_Name = game::exe::var::text::Name;   // "Name"
constexpr u32 kText_Scripts_datatables_Leaderboards_lua = game::exe::var::text::Scripts_datatables_Leaderboards_lua;   // "Scripts/datatables/Leaderboards.lua"
constexpr u32 kText_TableDesc = game::exe::var::text::TableDesc;   // "TableDesc"
inline auto& g_E19434 = global<IntegerVector[3]>(game::exe::var::data::data_E19434);
inline RowVector& g_E19464 = global<RowVector>(game::exe::var::data::data_E19464);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline const char* LuaObject_GetString(Word self) { return callVia<const char*>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline s32 LuaObject_Assign(Word self, Word a1) { return callVia<s32>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return callVia<s32>(k3_00B67700, game::exe::fn::lua::end, self); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return callVia<s32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline s32 function_441F30(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00441F30, game::exe::fn::other::fn_441F30, self, {a1, a2, a3, a4}); }
inline s32 LeaderboardRow_Destroy(Word self) { return callVia<s32>(k3_005617C0, game::exe::fn::other::BSP_LeaderboardRow_Destroy, self); }
inline s32 STL_LeaderboardRowVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::STL_LeaderboardRowVector_EraseRange_00562f80, self, {a1, a2, a3, a4, a5}); }
inline s32 function_5636D0(Word self, Word a1) { return callVia<s32>(k3_005636D0, game::exe::fn::other::fn_5636D0, self, {a1}); }
}
}
