// xscript868ec0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript868ec0e_types.h"

namespace game::xscript868ec0e {
constexpr u32 kText_PowerType = 0xD0D444;   // "PowerType"
constexpr u32 kText_Radius = 0xCE5B54;   // "Radius"
constexpr u32 kText_StartMagnitude = 0xD0D45C;   // "StartMagnitude"
constexpr u32 kText_TimeTotal = 0xD0D438;   // "TimeTotal"
namespace exe {
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline s32 EffectComponent_ReadLuaBase(Word self, Word a1) { return callVia<s32>(k3_00868BF0, 0x868BF0, self, {a1}); }
inline s32 EffectRumble_ReadLuaBase(Word self, Word a1) { return callVia<s32>(k3_00868EC0, 0x868EC0, self, {a1}); }
inline s32 ConstantForceEvent_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00873450, 0x873450, self, {a1, a2}); }
}
}
