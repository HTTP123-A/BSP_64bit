// xscript84b6b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript84b6b0e_types.h"

namespace game::xscript84b6b0e {
constexpr u32 kText_ClipDistance = game::exe::var::text::ClipDistance;   // "ClipDistance"
constexpr u32 kText_FireEfxClipDistance = game::exe::var::text::FireEfxClipDistance;   // "FireEfxClipDistance"
constexpr u32 kText_MaxParatrooperGradient = game::exe::var::text::MaxParatrooperGradient;   // "MaxParatrooperGradient"
constexpr u32 kText_ParachuteOpenAltitudeMax = game::exe::var::text::ParachuteOpenAltitudeMax;   // "ParachuteOpenAltitudeMax"
constexpr u32 kText_ParachuteOpenAltitudeMin = game::exe::var::text::ParachuteOpenAltitudeMin;   // "ParachuteOpenAltitudeMin"
constexpr u32 kText_Scripts_datatables_SoldierGlobals_lua = game::exe::var::text::Scripts_datatables_SoldierGlobals_lua;   // "Scripts\datatables\SoldierGlobals.lua"
constexpr u32 kText_Scripts_global_luaMW_init_lua = game::exe::var::text::Scripts_global_luaMW_init_lua;   // "Scripts\global\luaMW_init.lua"
constexpr u32 kText_ShadowClipDistance = game::exe::var::text::ShadowClipDistance;   // "ShadowClipDistance"
constexpr u32 kText_SoldierGlobals = game::exe::var::text::SoldierGlobals;   // "SoldierGlobals"
namespace exe {
inline u8 SpatialIndex_SweepSegments(Word self, Word a1, Word a2, Word a3) { return callVia<u8>(k3_0098B370, game::exe::fn::hit::meetsObject, self, {a1, a2, a3}); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return callVia<s32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline SpatialIndex* SpatialIndex_GetSingleton(Word self) { return callVia<SpatialIndex*>(k3_0042E630, game::exe::fn::hit::space, self); }
}
}
