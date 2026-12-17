// xscript6e02c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript6e02c0e_types.h"

namespace game::xscript6e02c0e {
constexpr u32 kText_Platforms = game::exe::var::text::Platforms;   // "Platforms"
constexpr u32 kText_TimeOutEfx = game::exe::var::text::TimeOutEfx;   // "TimeOutEfx"
constexpr u32 kText_platform = game::exe::var::text::platform_CE4460;   // "platform"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(game::exe::var::theGame);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline LuaObject* LuaObject_GetInteger(Word self) { return callVia<LuaObject*>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<s32>(k3_00B66380, game::exe::fn::luaReference::getIntegerOrDefault, self, {a1}); }
inline LuaObject* LuaObject_Assign(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 BombPlatformClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_006E01C0, game::exe::fn::weapons::BSP_BombPlatformClass_ReadLuaFields, self, {a1}); }
inline s32 BulletClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_006E8770, game::exe::fn::weapons::BSP_BulletClass_ReadLuaFields, self, {a1}); }
inline Ref<Object_5>* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_5>*>(k3_00870CD0, game::exe::fn::units::effectByName, self, edx_, {a1}); }
}
}
