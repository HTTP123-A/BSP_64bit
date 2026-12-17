// xscript868ec0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript868ec0e_types.h"

namespace game::xscript868ec0e {
constexpr u32 kText_PowerType = game::exe::var::text::PowerType;   // "PowerType"
constexpr u32 kText_Radius = game::exe::var::text::Radius;   // "Radius"
constexpr u32 kText_StartMagnitude = game::exe::var::text::StartMagnitude;   // "StartMagnitude"
constexpr u32 kText_TimeTotal = game::exe::var::text::TimeTotal;   // "TimeTotal"
namespace exe {
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 EffectComponent_ReadLuaBase(Word self, Word a1) { return callVia<s32>(k3_00868BF0, game::exe::fn::script::BSP_EffectComponent_ReadLuaBase, self, {a1}); }
inline s32 EffectRumble_ReadLuaBase(Word self, Word a1) { return callVia<s32>(k3_00868EC0, game::exe::fn::script::BSP_EffectRumble_ReadLuaBase, self, {a1}); }
inline s32 ConstantForceEvent_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00873450, game::exe::fn::other::BSP_ConstantForceEvent_Construct, self, {a1, a2}); }
}
}
