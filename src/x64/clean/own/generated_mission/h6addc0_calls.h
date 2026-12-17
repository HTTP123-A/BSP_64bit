#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h6addc0_types.h"

namespace game::h6addc0 {
constexpr u32 kText_number = game::exe::var::rdata::rdata_CF828C;       // "#"
constexpr u32 kText_separator = game::exe::var::rdata::rdata_CF100C;    // "|"
constexpr u32 kText_empty = game::exe::var::data::data_E198FC;        // ""
inline u32& g_game = global<u32>(game::exe::var::theGame);

namespace exe {
inline u32 LuaObject_GetString(Word self) { return callVia<u32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline void LuaObject_SetObject(Word self, Word key, Word value) { callVia<u32>(k3_00B675D0, game::exe::fn::mission::setValueAtName, self, {key, value}); }
inline void LuaObject_Assign(Word self, Word other) { callVia<u32>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {other}); }
inline void LuaObject_Destruct(Word self) { callVia<u32>(k3_00B67700, game::exe::fn::lua::end, self); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word result, Word index) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {result, index}); }
inline void LuaStateOwner_GetGlobals(Word self, Word result) { callVia<u32>(k3_00B67980, game::exe::fn::lua::globals, self, {result}); }
inline LuaObject* LuaObject_GetByNativeString(Word self, Word result, Word key) { return callVia<LuaObject*>(k3_00B68100, game::exe::fn::units::valueAtString, self, {result, key}); }
inline s32 stricmp(Word a, Word b) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a, b}); }
inline s32 strcspn(Word text, Word characters) { return callVia<s32>(k3_00BF9A50, game::exe::fn::other::strcspn, 0, {text, characters}); }
inline float atof(Word text) { return callFloatVia(k3_00BFA66C, game::exe::fn::other::fn_BFA66C, 0, {text}); }
inline String* NativeString_Assign(Word self, Word text) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {text}); }
inline String* NativeString_Substring(Word self, Word result, Word first, Word count) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {result, first, count}); }
}
}
