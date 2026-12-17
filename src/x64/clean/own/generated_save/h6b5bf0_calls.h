#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h6b5bf0_types.h"

namespace game::h6b5bf0 {
constexpr u32 kText_name = game::exe::var::rdata::rdata_CF82F0;         // "__": the field that gets the path
constexpr u32 kText_separator = game::exe::var::rdata::rdata_CF100C;    // "|"
constexpr u32 kText_number = game::exe::var::rdata::rdata_CF828C;       // "#"
constexpr u32 kText_empty = game::exe::var::strings::empty;        // ""
constexpr u32 kText_tableMark = game::exe::var::rdata::rdata_CF8298;    // "T:"
constexpr u32 kEntityByString = game::exe::fn::script::BSP_MissionSave_EncodeEntityRefByStringKey, kEntityByInt = game::exe::fn::script::BSP_MissionSave_EncodeEntityRefByIntKey, kEntityByNumber = game::exe::fn::script::BSP_MissionSave_EncodeEntityRefByNumberKey;         // MissionSave_EncodeEntityRefBy..Key
constexpr u32 kFunctionByString = game::exe::fn::script::BSP_MissionSave_EncodeFunctionRefByStringKey, kFunctionByInt = game::exe::fn::script::BSP_MissionSave_EncodeFunctionRefByIntKey, kFunctionByNumber = game::exe::fn::script::BSP_MissionSave_EncodeFunctionRefByNumberKey;   // MissionSave_EncodeFunctionRefBy..Key

namespace exe {
inline void EncodeTableByStringKey(Word path, u32 keyIsString, const StringCall* call) { callPlaced(game::exe::fn::script::BSP_MissionSave_EncodeTableByStringKey, {{&Cpu::ecx, path}, {&Cpu::edx, keyIsString}}, {}, call); }
inline void EncodeTableByIntKey(Word path, s32 key, const IntCall* call) { callPlaced(game::exe::fn::script::BSP_MissionSave_EncodeTableByIntKey, {{&Cpu::ecx, path}, {&Cpu::edx, key}}, {}, call); }
inline void EncodeTableByNumberKey(Word path, u32 keyIsString, const NumberCall* call) { callPlaced(game::exe::fn::script::BSP_MissionSave_EncodeTableByNumberKey, {{&Cpu::ecx, path}, {&Cpu::edx, keyIsString}}, {}, call); }
inline void EncodeReference(u32 function, const StringReference* call) { callPlaced(function, {}, {}, call); }
inline void EncodeReference(u32 function, const NumberReference* call) { callPlaced(function, {}, {}, call); }
inline void EncodeReference(u32 function, s32 key, const LuaObject* table) { callPlaced(function, {{&Cpu::ecx, key}}, {}, table); }
inline void LuaObject_Construct(Word self) { callVia<u32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline bool LuaObject_IsNumber(Word self) { return callVia<bool>(k3_00B66050, game::exe::fn::script::BSP_LuaObject_IsNumber, self); }
inline bool LuaObject_IsString(Word self) { return callVia<bool>(k3_00B660A0, game::exe::fn::script::BSP_LuaObject_IsString, self); }
inline bool LuaObject_IsLightUserdata(Word self) { return callVia<bool>(k3_00B66160, game::exe::fn::render::BSP_LuaObject_IsLightUserdata, self); }
inline bool LuaObject_IsTable(Word self) { return callVia<bool>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline bool LuaObject_IsFunction(Word self) { return callVia<bool>(k3_00B66200, game::exe::fn::script::BSP_LuaObject_IsFunction, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline u32 LuaObject_GetString(Word self) { return callVia<u32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline bool LuaObject_IsUnbound(Word self, Word key) { return callVia<bool>(k3_00B66420, game::exe::fn::mission::pairsOver, self, {key}); }
inline bool LuaObject_IsInteger(Word self) { return callVia<bool>(k3_00B66A60, game::exe::fn::mission::isWhole, self); }
inline void LuaObject_CopyConstruct(Word self, Word other) { callVia<u32>(k3_00B66FA0, game::exe::fn::luaObject::copyConstruct, self, {other}); }
inline void LuaObject_IterateFirst(Word self, Word key, Word value) { callVia<u32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {key, value}); }
inline void LuaObject_IterateNext(Word self, Word key, Word value) { callVia<u32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {key, value}); }
inline void LuaObject_SetLStringAtIndex(Word self, Word index, Word value) { callVia<u32>(k3_00B672F0, game::exe::fn::luaObject::setLStringAtIndex, self, {index, value}); }
inline void LuaObject_SetStringField(Word self, Word key, Word value) { callVia<u32>(k3_00B674C0, game::exe::fn::script::BSP_LuaObject_SetStringField, self, {key, value}); }
inline void LuaObject_SetString(Word self, Word name, Word value) { callVia<u32>(k3_00B67630, game::exe::fn::luaObject::setString, self, {name, value}); }
inline void LuaObject_Destruct(Word self) { callVia<u32>(k3_00B67700, game::exe::fn::lua::end, self); }
inline void LuaObject_GetByIndex(Word self, Word result, Word index) { callVia<u32>(k3_00B67720, game::exe::fn::lua::byIndex, self, {result, index}); }
inline LuaObject* LuaObject_GetByName(Word self, Word result, Word name) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {result, name}); }
inline void LuaObject_GetByNativeString(Word self, Word result, Word key) { callVia<u32>(k3_00B68100, game::exe::fn::units::valueAtString, self, {result, key}); }
inline void free(Word block) { call(game::exe::fn::ship::deleteSlot, 0, {block}); }
inline String* NativeString_Assign(Word self, Word text) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {text}); }
inline String* NativeString_Concat(Word self, Word result, Word other) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {result, other}); }
inline void NativeString_ConcatInt(Word self, Word result, Word number) { callVia<u32>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {result, number}); }
inline void VectorInt_PushBack(Word self, Word element) { callVia<u32>(k3_00442190, game::exe::fn::other::fn_442190, self, {element}); }
inline void VectorFloat_PushBack(Word self, Word element) { callVia<u32>(k3_0045AFD0, game::exe::fn::shared::fn_45AFD0, self, {element}); }
inline void VectorString_PushBack(Word self, Word element) { callVia<u32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {element}); }
}
}
