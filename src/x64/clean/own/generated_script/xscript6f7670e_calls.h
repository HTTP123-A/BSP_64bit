// xscript6f7670e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript6f7670e_types.h"

namespace game::xscript6f7670e {
constexpr u32 kText_ArmorAdvanced = game::exe::var::text::ArmorAdvanced;   // "ArmorAdvanced"
constexpr u32 kText_ArmorBasic = game::exe::var::text::ArmorBasic;   // "ArmorBasic"
constexpr u32 kText_ArmorExpert = game::exe::var::text::ArmorExpert;   // "ArmorExpert"
constexpr u32 kText_ArmorMedium = game::exe::var::text::ArmorMedium;   // "ArmorMedium"
constexpr u32 kText_CommandBuildingGlobals = game::exe::var::text::CommandBuildingGlobals;   // "CommandBuildingGlobals"
constexpr u32 kText_GunRepairTime = game::exe::var::text::GunRepairTime;   // "GunRepairTime"
constexpr u32 kText_HPAdvanced = game::exe::var::text::HPAdvanced;   // "HPAdvanced"
constexpr u32 kText_HPBasic = game::exe::var::text::HPBasic;   // "HPBasic"
constexpr u32 kText_HPExpert = game::exe::var::text::HPExpert;   // "HPExpert"
constexpr u32 kText_HPMedium = game::exe::var::text::HPMedium;   // "HPMedium"
constexpr u32 kText_MultiInvincibleTime = game::exe::var::text::MultiInvincibleTime;   // "MultiInvincibleTime"
constexpr u32 kText_RepairAdvanced = game::exe::var::text::RepairAdvanced;   // "RepairAdvanced"
constexpr u32 kText_RepairBasic = game::exe::var::text::RepairBasic;   // "RepairBasic"
constexpr u32 kText_RepairExpert = game::exe::var::text::RepairExpert;   // "RepairExpert"
constexpr u32 kText_RepairMedium = game::exe::var::text::RepairMedium;   // "RepairMedium"
constexpr u32 kText_Scripts_datatables_CommandBuildingGlobal = game::exe::var::text::Scripts_datatables_CommandBuildingGlobal;   // "Scripts\datatables\CommandBuildingGlobals.lua"
constexpr u32 kText_Scripts_global_luaMW_init_lua = game::exe::var::text::Scripts_global_luaMW_init_lua;   // "Scripts\global\luaMW_init.lua"
constexpr u32 kText_SingleInvincibleTime = game::exe::var::text::SingleInvincibleTime;   // "SingleInvincibleTime"
namespace exe {
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return callVia<s32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
}
}
