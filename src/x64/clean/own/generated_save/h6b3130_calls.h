#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h6b3130_types.h"

namespace game::h6b3130 {
constexpr u32 kText_name = 0xCF82F0;         // "__": the field that gets the path
constexpr u32 kText_separator = 0xCF100C;    // "|"
constexpr u32 kText_number = 0xCF828C;       // "#"
constexpr u32 kText_empty = 0xCE3A0C;        // ""
constexpr u32 kText_tableMark = 0xCF8298;    // "T:"
constexpr u32 kEntityByString = 0x6AEBF0, kEntityByInt = 0x6AEDC0, kEntityByNumber = 0x6AEF70;         // MissionSave_EncodeEntityRefBy..Key
constexpr u32 kFunctionByString = 0x6B2D30, kFunctionByInt = 0x6B2E90, kFunctionByNumber = 0x6B2FC0;   // MissionSave_EncodeFunctionRefBy..Key

namespace exe {
inline void EncodeTableByStringKey(Word path, u32 keyIsString, const StringCall* call) { callPlaced(0x6B3FD0, {{&Cpu::ecx, path}, {&Cpu::edx, keyIsString}}, {}, call); }
inline void EncodeTableByIntKey(Word path, s32 key, const IntCall* call) { callPlaced(0x6B3130, {{&Cpu::ecx, path}, {&Cpu::edx, key}}, {}, call); }
inline void EncodeTableByNumberKey(Word path, u32 keyIsString, const NumberCall* call) { callPlaced(0x6B4CB0, {{&Cpu::ecx, path}, {&Cpu::edx, keyIsString}}, {}, call); }
inline void EncodeReference(u32 function, const StringReference* call) { callPlaced(function, {}, {}, call); }
inline void EncodeReference(u32 function, const NumberReference* call) { callPlaced(function, {}, {}, call); }
inline void EncodeReference(u32 function, s32 key, const LuaObject* table) { callPlaced(function, {{&Cpu::ecx, key}}, {}, table); }
inline void LuaObject_Construct(Word self) { callVia<u32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline bool LuaObject_IsNumber(Word self) { return call<bool>(0xB66050, self); }
inline bool LuaObject_IsString(Word self) { return call<bool>(0xB660A0, self); }
inline bool LuaObject_IsLightUserdata(Word self) { return call<bool>(0xB66160, self); }
inline bool LuaObject_IsTable(Word self) { return call<bool>(0xB661B0, self); }
inline bool LuaObject_IsFunction(Word self) { return call<bool>(0xB66200, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline u32 LuaObject_GetString(Word self) { return call<u32>(0xB662B0, self); }
inline bool LuaObject_IsUnbound(Word self, Word key) { return callVia<bool>(k3_00B66420, 0xB66420, self, {key}); }
inline bool LuaObject_IsInteger(Word self) { return call<bool>(0xB66A60, self); }
inline void LuaObject_CopyConstruct(Word self, Word other) { call(0xB66FA0, self, {other}); }
inline void LuaObject_IterateFirst(Word self, Word key, Word value) { callVia<u32>(k3_00B67080, 0xB67080, self, {key, value}); }
inline void LuaObject_IterateNext(Word self, Word key, Word value) { call(0xB67190, self, {key, value}); }
inline void LuaObject_SetLStringAtIndex(Word self, Word index, Word value) { callVia<u32>(k3_00B672F0, 0xB672F0, self, {index, value}); }
inline void LuaObject_SetStringField(Word self, Word key, Word value) { callVia<u32>(k3_00B674C0, 0xB674C0, self, {key, value}); }
inline void LuaObject_SetString(Word self, Word name, Word value) { call(0xB67630, self, {name, value}); }
inline void LuaObject_Destruct(Word self) { call(0xB67700, self); }
inline void LuaObject_GetByIndex(Word self, Word result, Word index) { call(0xB67720, self, {result, index}); }
inline LuaObject* LuaObject_GetByName(Word self, Word result, Word name) { return call<LuaObject*>(0xB67800, self, {result, name}); }
inline void LuaObject_GetByNativeString(Word self, Word result, Word key) { call(0xB68100, self, {result, key}); }
inline void free(Word block) { call(0xBF65AC, 0, {block}); }
inline String* NativeString_Assign(Word self, Word text) { return callVia<String*>(k3_0041E870, 0x41E870, self, {text}); }
inline String* NativeString_Concat(Word self, Word result, Word other) { return call<String*>(0x4261A0, self, {result, other}); }
inline void NativeString_ConcatInt(Word self, Word result, Word number) { call<u32>(0x4263B0, self, {result, number}); }
inline void VectorInt_PushBack(Word self, Word element) { call(0x442190, self, {element}); }
inline void VectorFloat_PushBack(Word self, Word element) { callVia<u32>(k3_0045AFD0, 0x45AFD0, self, {element}); }
inline void VectorString_PushBack(Word self, Word element) { call(0x450540, self, {element}); }
}
}
