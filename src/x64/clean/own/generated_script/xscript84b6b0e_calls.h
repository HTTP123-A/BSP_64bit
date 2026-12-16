// xscript84b6b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript84b6b0e_types.h"

namespace game::xscript84b6b0e {
constexpr u32 kText_ClipDistance = 0xD0BCDC;   // "ClipDistance"
constexpr u32 kText_FireEfxClipDistance = 0xD0BCEC;   // "FireEfxClipDistance"
constexpr u32 kText_MaxParatrooperGradient = 0xD0BCC4;   // "MaxParatrooperGradient"
constexpr u32 kText_ParachuteOpenAltitudeMax = 0xD0BC8C;   // "ParachuteOpenAltitudeMax"
constexpr u32 kText_ParachuteOpenAltitudeMin = 0xD0BCA8;   // "ParachuteOpenAltitudeMin"
constexpr u32 kText_Scripts_datatables_SoldierGlobals_lua = 0xD0BD24;   // "Scripts\datatables\SoldierGlobals.lua"
constexpr u32 kText_Scripts_global_luaMW_init_lua = 0xCE7CBC;   // "Scripts\global\luaMW_init.lua"
constexpr u32 kText_ShadowClipDistance = 0xD0BD00;   // "ShadowClipDistance"
constexpr u32 kText_SoldierGlobals = 0xD0BD14;   // "SoldierGlobals"
namespace exe {
inline u8 SpatialIndex_SweepSegments(Word self, Word a1, Word a2, Word a3) { return call<u8>(0x98B370, self, {a1, a2, a3}); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return call<s32>(0xB6A020, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline SpatialIndex* SpatialIndex_GetSingleton(Word self) { return call<SpatialIndex*>(0x42E630, self); }
}
}
