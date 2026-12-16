#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h4aed50_types.h"

namespace game::h4aed50 {
constexpr u32 kTable_PtrVectorOwner00CE6F68 = 0xCE6F68;   // table of functions
constexpr u32 kTable_ShipExplosion = 0xCE6DD4;   // table of functions
constexpr u32 kText_Class = 0xCE44C8;   // "Class"
constexpr u32 kText_Part_d = 0xCE6F80;   // "Part%d"
constexpr u32 kText_PartsNum = 0xCE6F88;   // "PartsNum"
constexpr u32 kText_ShipExplosion = 0xCE6F94;   // "ShipExplosion"
constexpr u32 kText_Weight = 0xCE65B4;   // "Weight"
constexpr u32 kText_d = 0xCE3A34;   // "%d"
inline PointerVector<ShipPartsTable>& g_tables = global<PointerVector<ShipPartsTable>>(0xE187D8);
inline s32& g_E188A8 = global<s32>(0xE188A8);
namespace exe {
inline void LuaObject_Construct(Word self) { callVia<u32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline bool LuaObject_IsTable(Word self) { return call<bool>(0xB661B0, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline void LuaObject_Assign(Word self, Word a1) { call(0xB67690, self, {a1}); }
inline void LuaObject_Destruct(Word self) { call(0xB67700, self); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline void LuaStateOwner_GetGlobals(Word self, Word a1) { call(0xB67980, self, {a1}); }
template <class... A> s32 sprintf(A... a) { return call<s32>(0xBF7A6A, 0, {Word(a)...}); }
// the two kinds of pointers have an own copy each
inline void PointerVector_Insert(PointerVector<ShipPart>& list, Word result, Word value) { call(0x4AE230, &list, {result, &list, list.end, value}); }
inline void PointerVector_Insert(PointerVector<ShipPartsTable>& list, Word result, Word value) { call(0x4AE1A0, &list, {result, &list, list.end, value}); }
inline s32 ShipPartClass_LoadFromGlobals(Word self) { return callVia<s32>(k3_004AEC00, 0x4AEC00, self); }
}
}
