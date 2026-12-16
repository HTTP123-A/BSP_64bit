#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h6addc0_types.h"

namespace game::h6addc0 {
constexpr u32 kText_number = 0xCF828C;       // "#"
constexpr u32 kText_separator = 0xCF100C;    // "|"
constexpr u32 kText_empty = 0xE198FC;        // ""
inline u32& g_game = global<u32>(0xE188A8);

namespace exe {
inline u32 LuaObject_GetString(Word self) { return call<u32>(0xB662B0, self); }
inline void LuaObject_SetObject(Word self, Word key, Word value) { call(0xB675D0, self, {key, value}); }
inline void LuaObject_Assign(Word self, Word other) { call(0xB67690, self, {other}); }
inline void LuaObject_Destruct(Word self) { call(0xB67700, self); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word result, Word index) { return call<LuaObject*>(0xB67720, self, {result, index}); }
inline void LuaStateOwner_GetGlobals(Word self, Word result) { call(0xB67980, self, {result}); }
inline LuaObject* LuaObject_GetByNativeString(Word self, Word result, Word key) { return call<LuaObject*>(0xB68100, self, {result, key}); }
inline s32 stricmp(Word a, Word b) { return call<s32>(0xBF7FBF, 0, {a, b}); }
inline s32 strcspn(Word text, Word characters) { return call<s32>(0xBF9A50, 0, {text, characters}); }
inline float atof(Word text) { return callFloat(0xBFA66C, 0, {text}); }
inline String* NativeString_Assign(Word self, Word text) { return callVia<String*>(k3_0041E870, 0x41E870, self, {text}); }
inline String* NativeString_Substring(Word self, Word result, Word first, Word count) { return call<String*>(0x469840, self, {result, first, count}); }
}
}
