#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h4aed50_types.h"

namespace game::h4aed50 {
constexpr u32 kTable_PtrVectorOwner00CE6F68 = game::exe::var::rdata::rdata_CE6F68;   // table of functions
constexpr u32 kTable_ShipExplosion = game::exe::var::rdata::rdata_CE6DD4;   // table of functions
constexpr u32 kText_Class = game::exe::var::text::Class;   // "Class"
constexpr u32 kText_Part_d = game::exe::var::text::Part_d;   // "Part%d"
constexpr u32 kText_PartsNum = game::exe::var::text::PartsNum;   // "PartsNum"
constexpr u32 kText_ShipExplosion = game::exe::var::text::ShipExplosion;   // "ShipExplosion"
constexpr u32 kText_Weight = game::exe::var::text::Weight;   // "Weight"
constexpr u32 kText_d = game::exe::var::text::formatOfInteger;   // "%d"
inline PointerVector<ShipPartsTable>& g_tables = global<PointerVector<ShipPartsTable>>(s32(game::exe::var::data::data_E187D8));
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
namespace exe {
inline void LuaObject_Construct(Word self) { callVia<u32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline bool LuaObject_IsTable(Word self) { return callVia<bool>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline void LuaObject_Assign(Word self, Word a1) { callVia<u32>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline void LuaObject_Destruct(Word self) { callVia<u32>(k3_00B67700, game::exe::fn::lua::end, self); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline void LuaStateOwner_GetGlobals(Word self, Word a1) { callVia<u32>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
// the two kinds of pointers have an own copy each
inline void PointerVector_Insert(PointerVector<ShipPart>& list, Word result, Word value) { callVia<u32>(k3_004AE230, game::exe::fn::other::fn_4AE230, &list, {result, &list, list.end, value}); }
inline void PointerVector_Insert(PointerVector<ShipPartsTable>& list, Word result, Word value) { callVia<u32>(k3_004AE1A0, game::exe::fn::other::fn_4AE1A0, &list, {result, &list, list.end, value}); }
inline s32 ShipPartClass_LoadFromGlobals(Word self) { return callVia<s32>(k3_004AEC00, game::exe::fn::ships::BSP_ShipPartClass_LoadFromGlobals, self); }
}
}
