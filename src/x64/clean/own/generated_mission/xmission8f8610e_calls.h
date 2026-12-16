// xmission8f8610e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission8f8610e_types.h"

namespace game::xmission8f8610e {
constexpr u32 kTable_RobotConfig = 0xD17DC0;   // table of functions
constexpr u32 kTable_RobotConfig_ = 0xD17DEC;   // table of functions
constexpr u32 kTable_RobotConfig__ = 0xD17E50;   // table of functions
constexpr u32 kTable_RobotConfig___ = 0xD17EDC;   // table of functions
constexpr u32 kTable_RobotConfig____ = 0xD17DE0;   // table of functions
constexpr u32 kTable_RobotConfig_____ = 0xD17F20;   // table of functions
constexpr u32 kTable_RobotConfig______ = 0xD17FC4;   // table of functions
constexpr u32 kTable_RobotConfig_______ = 0xD17FF8;   // table of functions
constexpr u32 kTable_RobotConfig________ = 0xD18038;   // table of functions
constexpr u32 kTable_SpawnRefFrame = 0xD16AA4;   // table of functions
constexpr u32 kText_AAFlakBot = 0xD17D50;   // "AAFlakBot"
constexpr u32 kText_AAGunnerBot = 0xD17D6C;   // "AAGunnerBot"
constexpr u32 kText_ArtilleryGunnerBot = 0xD17D90;   // "ArtilleryGunnerBot"
constexpr u32 kText_ArtillerySubDirectorBot = 0xD17D78;   // "ArtillerySubDirectorBot"
constexpr u32 kText_DepthChargeBot = 0xD17DB0;   // "DepthChargeBot"
constexpr u32 kText_Elite = 0xD183A0;   // "Elite"
constexpr u32 kText_MPNormal = 0xD183C0;   // "MPNormal"
constexpr u32 kText_MPVeteran = 0xD183A8;   // "MPVeteran"
constexpr u32 kText_NoTargetTimeUntilRest = 0xD183D8;   // "NoTargetTimeUntilRest"
constexpr u32 kText_PilotBot = 0xD17D44;   // "PilotBot"
constexpr u32 kText_Robots = 0xD183F0;   // "Robots"
constexpr u32 kText_SPNormal = 0xD183CC;   // "SPNormal"
constexpr u32 kText_SPVeteran = 0xD183B4;   // "SPVeteran"
constexpr u32 kText_Scripts_datatables_Robots_lua = 0xD183F8;   // "Scripts\datatables\Robots.lua"
constexpr u32 kText_Scripts_global_luaMW_init_lua = 0xCE7CBC;   // "Scripts\global\luaMW_init.lua"
constexpr u32 kText_Stun = 0xD18398;   // "Stun"
constexpr u32 kText_TailGunnerBot = 0xD17D5C;   // "TailGunnerBot"
constexpr u32 kText_TorpedoBot = 0xD17DA4;   // "TorpedoBot"
constexpr u32 kText_unnamed_MBotClass = 0xD17DCC;   // "unnamed MBotClass"
inline s32& g_E19988 = global<s32>(0xE19988);
inline s32& g_E1998C = global<s32>(0xE1998C);
inline s32& g_E19990 = global<s32>(0xE19990);
inline s32& g_E19994 = global<s32>(0xE19994);
inline s32& g_E19998 = global<s32>(0xE19998);
inline s32& g_E1999C = global<s32>(0xE1999C);
inline s32& g_E199A0 = global<s32>(0xE199A0);
inline s32& g_F8A30C = global<s32>(0xF8A30C);
namespace exe {
inline Object_5* create_navigator_robot_config() { return call<Object_5*>(0x9DBFE0, 0); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return call<s32>(0xB67980, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return call<s32>(0xB6A020, self, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 NativeString_Duplicate(Word self) { return callVia<s32>(k3_00438E40, 0x438E40, self); }
inline s32 construct_borrowed_cstring_key(Word self, Word a1) { return callVia<s32>(k3_00438F80, 0x438F80, self, {a1}); }
inline s32 transfer_cstring_key(Word self, Word a1) { return callVia<s32>(k3_00438FE0, 0x438FE0, self, {a1}); }
inline s32 destroy_cstring_key(Word self) { return callVia<s32>(k3_00439000, 0x439000, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 find_robot_config(Word self) { return callVia<s32>(k3_00900AF0, 0x900AF0, self); }
inline s32 STL_robot_registry_insert_unique(Word self, Word a1, Word a2) { return call<s32>(0x901210, self, {a1, a2}); }
inline s32 register_robot_config(Word self, Word edx_) { return callRegisters<s32>(0x9013D0, self, edx_); }
inline s32 function_9063C0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_009063C0, 0x9063C0, self, edx_, {a1, a2}); }
inline s32 function_9076B0(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_009076B0, 0x9076B0, self, edx_, {a1}); }
inline s32 function_907750(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00907750, 0x907750, self, edx_, {a1, a2}); }
}
}
