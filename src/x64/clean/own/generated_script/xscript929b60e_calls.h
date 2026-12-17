// xscript929b60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript929b60e_types.h"

namespace game::xscript929b60e {
constexpr u32 kText_EngineJam = game::exe::var::text::EngineJam;   // "EngineJam"
namespace exe {
inline bool LuaObject_IsNumber(Word self) { return callVia<bool>(k3_00B66050, game::exe::fn::script::BSP_LuaObject_IsNumber, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 NativeTaggedB6_ReadDword0C(Word self) { return callVia<s32>(k3_00B663F0, game::exe::fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 MissionScoring_NotifyEntity(Word self) { return callVia<s32>(k3_00927F60, game::exe::fn::mission::notifyUnit, self); }
inline s32 SEntity_MirrorIdentityToThisTable(Word self) { return callVia<s32>(k3_00928100, game::exe::fn::other::SEntity_MirrorIdentityToThisTable, self); }
inline s32 MissionEntity_PublishLuaDead(Word self) { return callVia<s32>(k3_00929800, game::exe::fn::script::BSP_MissionEntity_PublishLuaDead, self); }
inline s32 function_93BC30(Word self, Word a1) { return callVia<s32>(k3_0093BC30, game::exe::fn::other::fn_93BC30, self, {a1}); }
}
}
