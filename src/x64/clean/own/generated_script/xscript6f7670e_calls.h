// xscript6f7670e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript6f7670e_types.h"

namespace game::xscript6f7670e {
constexpr u32 kText_ArmorAdvanced = 0xCFB2DC;   // "ArmorAdvanced"
constexpr u32 kText_ArmorBasic = 0xCFB2F8;   // "ArmorBasic"
constexpr u32 kText_ArmorExpert = 0xCFB2D0;   // "ArmorExpert"
constexpr u32 kText_ArmorMedium = 0xCFB2EC;   // "ArmorMedium"
constexpr u32 kText_CommandBuildingGlobals = 0xCFB330;   // "CommandBuildingGlobals"
constexpr u32 kText_GunRepairTime = 0xCFB258;   // "GunRepairTime"
constexpr u32 kText_HPAdvanced = 0xCFB310;   // "HPAdvanced"
constexpr u32 kText_HPBasic = 0xCFB328;   // "HPBasic"
constexpr u32 kText_HPExpert = 0xCFB304;   // "HPExpert"
constexpr u32 kText_HPMedium = 0xCFB31C;   // "HPMedium"
constexpr u32 kText_MultiInvincibleTime = 0xCFB280;   // "MultiInvincibleTime"
constexpr u32 kText_RepairAdvanced = 0xCFB2A4;   // "RepairAdvanced"
constexpr u32 kText_RepairBasic = 0xCFB2C4;   // "RepairBasic"
constexpr u32 kText_RepairExpert = 0xCFB294;   // "RepairExpert"
constexpr u32 kText_RepairMedium = 0xCFB2B4;   // "RepairMedium"
constexpr u32 kText_Scripts_datatables_CommandBuildingGlobal = 0xCFB348;   // "Scripts\datatables\CommandBuildingGlobals.lua"
constexpr u32 kText_Scripts_global_luaMW_init_lua = 0xCE7CBC;   // "Scripts\global\luaMW_init.lua"
constexpr u32 kText_SingleInvincibleTime = 0xCFB268;   // "SingleInvincibleTime"
namespace exe {
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return call<s32>(0xB6A020, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
}
}
