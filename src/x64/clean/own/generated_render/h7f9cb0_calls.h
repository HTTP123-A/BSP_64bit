#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7f9cb0_types.h"

namespace game::h7f9cb0 {
constexpr u32 kText_NoseArt = game::exe::var::text::NoseArt;   // "NoseArt."
constexpr u32 kText_Texture = game::exe::var::text::Texture_D08D0C;   // ".Texture"
constexpr u32 kText_models_Textures_noseart = game::exe::var::text::models_Textures_noseart;   // "models/Textures/noseart/"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
namespace exe {
inline bool LuaObject_IsString(Word self) { return callVia<bool>(k3_00B660A0, game::exe::fn::script::BSP_LuaObject_IsString, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline void LuaObject_Destruct(Word self) { callVia<u32>(k3_00B67700, game::exe::fn::lua::end, self); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaObject_ResolveDotPath(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B68D70, game::exe::fn::script::BSP_LuaObject_ResolveDotPath, self, {a1, a2, a3}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<String*>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
}
}
