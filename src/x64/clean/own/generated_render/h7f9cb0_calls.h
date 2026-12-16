#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7f9cb0_types.h"

namespace game::h7f9cb0 {
constexpr u32 kText_NoseArt = 0xD08D00;   // "NoseArt."
constexpr u32 kText_Texture = 0xD08D0C;   // ".Texture"
constexpr u32 kText_models_Textures_noseart = 0xCEBB1C;   // "models/Textures/noseart/"
inline s32& g_E188A8 = global<s32>(0xE188A8);
namespace exe {
inline bool LuaObject_IsString(Word self) { return call<bool>(0xB660A0, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline void LuaObject_Destruct(Word self) { call(0xB67700, self); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 LuaObject_ResolveDotPath(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB68D70, self, {a1, a2, a3}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<String*>(0x4263B0, self, {a1, a2}); }
}
}
