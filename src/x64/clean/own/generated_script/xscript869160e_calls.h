// xscript869160e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript869160e_types.h"

namespace game::xscript869160e {
constexpr u32 kText_Amplitude = game::exe::var::text::Amplitude;   // "Amplitude"
constexpr u32 kText_MaxMagnitude = game::exe::var::text::MaxMagnitude;   // "MaxMagnitude"
constexpr u32 kText_MaxStart = game::exe::var::text::MaxStart;   // "MaxStart"
constexpr u32 kText_MaxTime = game::exe::var::text::MaxTime;   // "MaxTime"
constexpr u32 kText_MinMagnitude = game::exe::var::text::MinMagnitude;   // "MinMagnitude"
constexpr u32 kText_MinTime = game::exe::var::text::MinTime;   // "MinTime"
constexpr u32 kText_Radius = game::exe::var::text::Radius;   // "Radius"
constexpr u32 kText_Speed = game::exe::var::text::Speed;   // "Speed"
namespace exe {
inline bool LuaObject_GetBoolean(Word self) { return callVia<bool>(k3_00B66250, game::exe::fn::mission::yesNo, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, game::exe::fn::luaReference::getFloatOrDefault, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 EffectComponent_ReadLuaBase(Word self, Word a1) { return callVia<s32>(k3_00868BF0, game::exe::fn::script::BSP_EffectComponent_ReadLuaBase, self, {a1}); }
inline s32 EffectRumble_ReadLuaBase(Word self, Word a1) { return callVia<s32>(k3_00868EC0, game::exe::fn::script::BSP_EffectRumble_ReadLuaBase, self, {a1}); }
}
}
