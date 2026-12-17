#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h90ea00_types.h"

namespace game::h90ea00 {
constexpr u32 kTable_LuaObjectHolder = game::exe::vtable::ScriptHolder;   // table of functions
constexpr u32 kTable_PlayerProfile = game::exe::var::rdata::rdata_CE3784;   // table of functions
constexpr u32 kText_scoring = game::exe::var::text::scoring;   // "scoring"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
namespace exe {
inline s32 LuaObjectHolder_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaObjectHolder_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 LuaObject_SetNil(Word self, Word a1) { return callVia<s32>(k3_00B67350, game::exe::fn::mission::setNilAtName, self, {a1}); }
inline s32 LuaObject_SetNewTable(Word self, Word a1) { return callVia<s32>(k3_00B67580, game::exe::fn::mission::setTableAtName, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return callVia<s32>(k3_00B67700, game::exe::fn::lua::end, self); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<s32>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaObjectVector_Tidy(Word self) { return callVia<s32>(k3_00441210, game::exe::fn::script::BSP_LuaObjectVector_Tidy, self); }
inline s32 MissionScoreRecord_WriteArchive(Word self, Word a1) { return callVia<s32>(k3_00908A30, game::exe::fn::script::BSP_MissionScoreRecord_WriteArchive, self, {a1}); }
}
}
