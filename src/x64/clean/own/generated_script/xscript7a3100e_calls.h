// xscript7a3100e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript7a3100e_types.h"

namespace game::xscript7a3100e {
constexpr u32 kText_patterntime = game::exe::var::text::patterntime;   // "patterntime"
constexpr u32 kText_radius = game::exe::var::text::radius;   // "radius"
constexpr u32 kText_radiuslinearblend = game::exe::var::text::radiuslinearblend;   // "radiuslinearblend"
constexpr u32 kText_rho = game::exe::var::text::rho;   // "rho"
constexpr u32 kText_rholinearblend = game::exe::var::text::rholinearblend;   // "rholinearblend"
constexpr u32 kText_theta = game::exe::var::text::theta;   // "theta"
constexpr u32 kText_thetalinearblend = game::exe::var::text::thetalinearblend;   // "thetalinearblend"
constexpr u32 kText_zoom = game::exe::var::text::zoom;   // "zoom"
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline u8 LuaObject_IsNil(Word self) { return callVia<u8>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline u8 LuaObject_IsNumber(Word self) { return callVia<u8>(k3_00B66050, game::exe::fn::script::BSP_LuaObject_IsNumber, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_Assign(Word self, Word a1) { return callVia<s32>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 ModifierCurve_PushBack(Word self, Word a1) { return callVia<s32>(k3_007A0A30, game::exe::fn::other::BSP_ModifierCurve_PushBack, self, {a1}); }
}
}
