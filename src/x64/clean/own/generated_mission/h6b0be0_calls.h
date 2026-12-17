#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h6b0be0_types.h"

namespace game::h6b0be0 {
constexpr u32 kText_done = game::exe::var::rdata::rdata_CF82EC;         // "_R_": the mark of a table that was decoded
namespace exe {
inline void DecodeTableByStringKey(const StringCall* call) { callPlaced(game::exe::fn::script::BSP_MissionLoad_DecodeTableByStringKey, {}, {}, call); }
inline void DecodeTableByNumberKey(const NumberCall* call) { callPlaced(game::exe::fn::script::BSP_MissionLoad_DecodeTableByNumberKey, {}, {}, call); }
inline void DecodeSlotByStringKey(const StringCall* call) { callPlaced(game::exe::fn::script::BSP_MissionLoad_DecodeSlotByStringKey, {}, {}, call); }
inline void DecodeSlotByNumberKey(const NumberCall* call) { callPlaced(game::exe::fn::script::BSP_MissionLoad_DecodeSlotByNumberKey, {}, {}, call); }
inline void LuaObject_Construct(Word self) { callVia<u32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline bool LuaObject_IsNumber(Word self) { return callVia<bool>(k3_00B66050, game::exe::fn::script::BSP_LuaObject_IsNumber, self); }
inline bool LuaObject_IsString(Word self) { return callVia<bool>(k3_00B660A0, game::exe::fn::script::BSP_LuaObject_IsString, self); }
inline bool LuaObject_IsTable(Word self) { return callVia<bool>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline u32 LuaObject_GetString(Word self) { return callVia<u32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline bool LuaObject_IsUnbound(Word self, Word key) { return callVia<bool>(k3_00B66420, game::exe::fn::mission::pairsOver, self, {key}); }
inline void LuaObject_CopyConstruct(Word self, Word other) { callVia<u32>(k3_00B66FA0, game::exe::fn::luaObject::copyConstruct, self, {other}); }
inline void LuaObject_IterateFirst(Word self, Word key, Word value) { callVia<u32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {key, value}); }
inline void LuaObject_IterateNext(Word self, Word key, Word value) { callVia<u32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {key, value}); }
inline void LuaObject_SetBoolean(Word self, Word name, Word value) { callVia<u32>(k3_00B673A0, game::exe::fn::lua::setBool, self, {name, value}); }
inline void LuaObject_Destruct(Word self) { callVia<u32>(k3_00B67700, game::exe::fn::lua::end, self); }
inline void LuaObject_GetByIndex(Word self, Word result, Word index) { callVia<u32>(k3_00B67720, game::exe::fn::lua::byIndex, self, {result, index}); }
inline LuaObject* LuaObject_GetByName(Word self, Word result, Word name) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {result, name}); }
inline void free(Word block) { call(game::exe::fn::ship::deleteSlot, 0, {block}); }
inline void NativeString_Assign(Word self, Word text) { callVia<u32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {text}); }
inline void VectorFloat_PushBack(Word self, Word element) { callVia<u32>(k3_0045AFD0, game::exe::fn::shared::fn_45AFD0, self, {element}); }
inline void VectorString_PushBack(Word self, Word element) { callVia<u32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {element}); }
}
}
