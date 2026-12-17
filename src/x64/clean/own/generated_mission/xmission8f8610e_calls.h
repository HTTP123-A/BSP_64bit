// xmission8f8610e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission8f8610e_types.h"

namespace game::xmission8f8610e {
constexpr u32 kTable_RobotConfig = game::exe::var::rdata::rdata_D17DC0;   // table of functions
constexpr u32 kTable_RobotConfig_ = game::exe::var::rdata::rdata_D17DEC;   // table of functions
constexpr u32 kTable_RobotConfig__ = game::exe::var::rdata::rdata_D17E50;   // table of functions
constexpr u32 kTable_RobotConfig___ = game::exe::var::rdata::rdata_D17EDC;   // table of functions
constexpr u32 kTable_RobotConfig____ = game::exe::var::rdata::rdata_D17DE0;   // table of functions
constexpr u32 kTable_RobotConfig_____ = game::exe::var::rdata::rdata_D17F20;   // table of functions
constexpr u32 kTable_RobotConfig______ = game::exe::var::rdata::rdata_D17FC4;   // table of functions
constexpr u32 kTable_RobotConfig_______ = game::exe::var::rdata::rdata_D17FF8;   // table of functions
constexpr u32 kTable_RobotConfig________ = game::exe::var::rdata::rdata_D18038;   // table of functions
constexpr u32 kTable_SpawnRefFrame = game::exe::var::rdata::rdata_D16AA4;   // table of functions
constexpr u32 kText_AAFlakBot = game::exe::var::text::AAFlakBot;   // "AAFlakBot"
constexpr u32 kText_AAGunnerBot = game::exe::var::text::AAGunnerBot;   // "AAGunnerBot"
constexpr u32 kText_ArtilleryGunnerBot = game::exe::var::text::ArtilleryGunnerBot;   // "ArtilleryGunnerBot"
constexpr u32 kText_ArtillerySubDirectorBot = game::exe::var::text::ArtillerySubDirectorBot;   // "ArtillerySubDirectorBot"
constexpr u32 kText_DepthChargeBot = game::exe::var::text::DepthChargeBot;   // "DepthChargeBot"
constexpr u32 kText_Elite = game::exe::var::text::Elite;   // "Elite"
constexpr u32 kText_MPNormal = game::exe::var::text::MPNormal;   // "MPNormal"
constexpr u32 kText_MPVeteran = game::exe::var::text::MPVeteran;   // "MPVeteran"
constexpr u32 kText_NoTargetTimeUntilRest = game::exe::var::text::NoTargetTimeUntilRest;   // "NoTargetTimeUntilRest"
constexpr u32 kText_PilotBot = game::exe::var::text::PilotBot;   // "PilotBot"
constexpr u32 kText_Robots = game::exe::var::text::Robots;   // "Robots"
constexpr u32 kText_SPNormal = game::exe::var::text::SPNormal;   // "SPNormal"
constexpr u32 kText_SPVeteran = game::exe::var::text::SPVeteran;   // "SPVeteran"
constexpr u32 kText_Scripts_datatables_Robots_lua = game::exe::var::text::Scripts_datatables_Robots_lua;   // "Scripts\datatables\Robots.lua"
constexpr u32 kText_Scripts_global_luaMW_init_lua = game::exe::var::text::Scripts_global_luaMW_init_lua;   // "Scripts\global\luaMW_init.lua"
constexpr u32 kText_Stun = game::exe::var::text::Stun;   // "Stun"
constexpr u32 kText_TailGunnerBot = game::exe::var::text::TailGunnerBot;   // "TailGunnerBot"
constexpr u32 kText_TorpedoBot = game::exe::var::text::TorpedoBot;   // "TorpedoBot"
constexpr u32 kText_unnamed_MBotClass = game::exe::var::text::unnamed_MBotClass;   // "unnamed MBotClass"
inline s32& g_E19988 = global<s32>(game::exe::var::skills::depthCharge);
inline s32& g_E1998C = global<s32>(game::exe::var::skills::torpedo);
inline s32& g_E19990 = global<s32>(game::exe::var::data::data_E19990);
inline s32& g_E19994 = global<s32>(game::exe::var::skills::aimErrors);
inline s32& g_E19998 = global<s32>(game::exe::var::skills::bullet);
inline s32& g_E1999C = global<s32>(game::exe::var::data::data_E1999C);
inline s32& g_E199A0 = global<s32>(game::exe::var::skills::spot);
inline s32& g_F8A30C = global<s32>(game::exe::var::data::data_F8A30C);
namespace exe {
inline Object_5* create_navigator_robot_config() { return callVia<Object_5*>(k3_009DBFE0, game::exe::fn::ai::create_navigator_robot_config_009dbfe0, 0); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<s32>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return callVia<s32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 NativeString_Duplicate(Word self) { return callVia<s32>(k3_00438E40, game::exe::fn::other::BSP_NativeString_Duplicate, self); }
inline s32 construct_borrowed_cstring_key(Word self, Word a1) { return callVia<s32>(k3_00438F80, game::exe::fn::other::construct_borrowed_cstring_key_00438f80, self, {a1}); }
inline s32 transfer_cstring_key(Word self, Word a1) { return callVia<s32>(k3_00438FE0, game::exe::fn::other::transfer_cstring_key_00438fe0, self, {a1}); }
inline s32 destroy_cstring_key(Word self) { return callVia<s32>(k3_00439000, game::exe::fn::other::destroy_cstring_key_00439000, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 find_robot_config(Word self) { return callVia<s32>(k3_00900AF0, game::exe::fn::ai::find_robot_config_00900af0, self); }
inline s32 STL_robot_registry_insert_unique(Word self, Word a1, Word a2) { return callVia<s32>(k3_00901210, game::exe::fn::ai::STL_robot_registry_insert_unique_00901210, self, {a1, a2}); }
inline s32 register_robot_config(Word self, Word edx_) { return callRegistersVia<s32>(k3_009013D0, game::exe::fn::ai::register_robot_config_009013d0, self, edx_); }
inline s32 function_9063C0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_009063C0, game::exe::fn::mission::fn_9063C0, self, edx_, {a1, a2}); }
inline s32 function_9076B0(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_009076B0, game::exe::fn::mission::fn_9076B0, self, edx_, {a1}); }
inline s32 function_907750(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00907750, game::exe::fn::mission::fn_907750, self, edx_, {a1, a2}); }
}
}
