// xscript7a3100e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript7a3100e_types.h"

namespace game::xscript7a3100e {
constexpr u32 kText_patterntime = 0xD04F10;   // "patterntime"
constexpr u32 kText_radius = 0xD04F28;   // "radius"
constexpr u32 kText_radiuslinearblend = 0xD04EFC;   // "radiuslinearblend"
constexpr u32 kText_rho = 0xD04F1C;   // "rho"
constexpr u32 kText_rholinearblend = 0xD04ED8;   // "rholinearblend"
constexpr u32 kText_theta = 0xD04F20;   // "theta"
constexpr u32 kText_thetalinearblend = 0xD04EE8;   // "thetalinearblend"
constexpr u32 kText_zoom = 0xD045FC;   // "zoom"
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline u8 LuaObject_IsNil(Word self) { return call<u8>(0xB65FB0, self); }
inline u8 LuaObject_IsNumber(Word self) { return call<u8>(0xB66050, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_Assign(Word self, Word a1) { return call<s32>(0xB67690, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline s32 ModifierCurve_PushBack(Word self, Word a1) { return call<s32>(0x7A0A30, self, {a1}); }
}
}
