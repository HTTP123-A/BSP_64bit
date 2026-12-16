// xscript869160e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript869160e_types.h"

namespace game::xscript869160e {
constexpr u32 kText_Amplitude = 0xD0D498;   // "Amplitude"
constexpr u32 kText_MaxMagnitude = 0xD0D46C;   // "MaxMagnitude"
constexpr u32 kText_MaxStart = 0xD0D48C;   // "MaxStart"
constexpr u32 kText_MaxTime = 0xCE65C4;   // "MaxTime"
constexpr u32 kText_MinMagnitude = 0xD0D47C;   // "MinMagnitude"
constexpr u32 kText_MinTime = 0xCE65BC;   // "MinTime"
constexpr u32 kText_Radius = 0xCE5B54;   // "Radius"
constexpr u32 kText_Speed = 0xCE69A4;   // "Speed"
namespace exe {
inline bool LuaObject_GetBoolean(Word self) { return call<bool>(0xB66250, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, 0xB66330, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline s32 EffectComponent_ReadLuaBase(Word self, Word a1) { return callVia<s32>(k3_00868BF0, 0x868BF0, self, {a1}); }
inline s32 EffectRumble_ReadLuaBase(Word self, Word a1) { return callVia<s32>(k3_00868EC0, 0x868EC0, self, {a1}); }
}
}
