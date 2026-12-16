// xscript87d7b0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript87d7b0f_types.h"

namespace game::xscript87d7b0f {
constexpr u32 kText_BlackoutDefaultTime = 0xD0E31C;   // "BlackoutDefaultTime"
constexpr u32 kText_CameraShake = 0xD07C24;   // "CameraShake"
constexpr u32 kText_ChatColors = 0xD0E238;   // "ChatColors"
constexpr u32 kText_Damage = 0xCE66C8;   // "Damage"
constexpr u32 kText_Decay = 0xD0E44C;   // "Decay"
constexpr u32 kText_Difficulty = 0xD08CDC;   // "Difficulty"
constexpr u32 kText_ExtraEffects = 0xD0E530;   // "ExtraEffects"
constexpr u32 kText_FOVs = 0xD0E2C8;   // "FOVs"
constexpr u32 kText_GlobalMultiplier = 0xD0E460;   // "GlobalMultiplier"
constexpr u32 kText_Globals = 0xCE490C;   // "Globals"
constexpr u32 kText_HPMultipliers = 0xD0E520;   // "HPMultipliers"
constexpr u32 kText_InvisibleTimeOut = 0xD0E3B8;   // "InvisibleTimeOut"
constexpr u32 kText_KillReasonMessages = 0xD0E364;   // "KillReasonMessages"
constexpr u32 kText_LimboMinTime = 0xD0E540;   // "LimboMinTime"
constexpr u32 kText_LineOfSight = 0xD0E3DC;   // "LineOfSight"
constexpr u32 kText_LockRadiusMultipliers = 0xD0E4F4;   // "LockRadiusMultipliers"
constexpr u32 kText_LockRadiusZoomModifier = 0xD0E4C4;   // "LockRadiusZoomModifier"
constexpr u32 kText_MalfunctionRepairTreshold = 0xD0E49C;   // "MalfunctionRepairTreshold"
constexpr u32 kText_MapGlobalScale = 0xD0E20C;   // "MapGlobalScale"
constexpr u32 kText_MapMarkerColors = 0xD0E244;   // "MapMarkerColors"
constexpr u32 kText_MapUnitColors = 0xD0E294;   // "MapUnitColors"
constexpr u32 kText_MapZoomTime = 0xD0E21C;   // "MapZoomTime"
constexpr u32 kText_MarkTargetsRadius = 0xD0E2F8;   // "MarkTargetsRadius"
constexpr u32 kText_MaxIconZoom = 0xD0E2D0;   // "MaxIconZoom"
constexpr u32 kText_MinIconZoom = 0xD0E2DC;   // "MinIconZoom"
constexpr u32 kText_Minimap = 0xD0E494;   // "Minimap"
constexpr u32 kText_MinimapRange = 0xD0E484;   // "MinimapRange"
constexpr u32 kText_NormalSizeDist = 0xD0E2E8;   // "NormalSizeDist"
constexpr u32 kText_ObjectiveSounds = 0xD0E228;   // "ObjectiveSounds"
constexpr u32 kText_Plane = 0xD0A638;   // "Plane"
constexpr u32 kText_PlayerCheatMultipliers = 0xD0E4DC;   // "PlayerCheatMultipliers"
constexpr u32 kText_Red = 0xD0E4B8;   // "Red"
constexpr u32 kText_SafeToFireCacheTimeOut = 0xD0E3E8;   // "SafeToFireCacheTimeOut"
constexpr u32 kText_ScoreMultipliers = 0xD0E50C;   // "ScoreMultipliers"
constexpr u32 kText_Scripts_datatables_Globals_lua = 0xD0E564;   // "Scripts/datatables/Globals.lua"
constexpr u32 kText_Ship = 0xCEB79C;   // "Ship"
constexpr u32 kText_SpawnAttemptDelay = 0xD0E1F8;   // "SpawnAttemptDelay"
constexpr u32 kText_SpawnPlaneDelayDistance = 0xD0E1C8;   // "SpawnPlaneDelayDistance"
constexpr u32 kText_SpawnPlaneDelayRange = 0xD0E1E0;   // "SpawnPlaneDelayRange"
constexpr u32 kText_StrengthMax = 0xD0E454;   // "StrengthMax"
constexpr u32 kText_TargetHeightAdd = 0xD0E3A8;   // "TargetHeightAdd"
constexpr u32 kText_TargetHeightMul = 0xD0E388;   // "TargetHeightMul"
constexpr u32 kText_TargetMarkers = 0xD0E30C;   // "TargetMarkers"
constexpr u32 kText_UnitCameraSpeedMul = 0xD0E550;   // "UnitCameraSpeedMul"
constexpr u32 kText_UnitSellTime = 0xD0E2B8;   // "UnitSellTime"
constexpr u32 kText_UnitSellTimeSingle = 0xD0E2A4;   // "UnitSellTimeSingle"
constexpr u32 kText_ViewerHeightAdd = 0xD0E398;   // "ViewerHeightAdd"
constexpr u32 kText_ViewerHeightMul = 0xD0E378;   // "ViewerHeightMul"
constexpr u32 kText_VisibilityRange = 0xD0E474;   // "VisibilityRange"
constexpr u32 kText_VisibleTimeOut = 0xD0E3CC;   // "VisibleTimeOut"
constexpr u32 kText_WarningScrollSpeeds = 0xD0E438;   // "WarningScrollSpeeds"
constexpr u32 kText_WeaponDirectorThinkTime = 0xD0E400;   // "WeaponDirectorThinkTime"
constexpr u32 kText_WeaponSystems = 0xD0E418;   // "WeaponSystems"
constexpr u32 kText_Yellow = 0xD0E4BC;   // "Yellow"
constexpr u32 kText_actual = 0xD0E430;   // "actual"
constexpr u32 kText_captured = 0xD0E338;   // "captured"
constexpr u32 kText_dead = 0xD0E254;   // "dead"
constexpr u32 kText_exited = 0xD0E344;   // "exited"
constexpr u32 kText_harm = 0xD0E35C;   // "harm"
constexpr u32 kText_history = 0xD0E428;   // "history"
constexpr u32 kText_jap = 0xD0E288;   // "jap"
constexpr u32 kText_japAI = 0xD0E280;   // "japAI"
constexpr u32 kText_japTarget = 0xD0E25C;   // "japTarget"
constexpr u32 kText_landed = 0xD0E34C;   // "landed"
constexpr u32 kText_neutral = 0xCE5604;   // "neutral"
constexpr u32 kText_other = 0xD0CFA4;   // "other"
constexpr u32 kText_selected = 0xD0E274;   // "selected"
constexpr u32 kText_soft = 0xD0E354;   // "soft"
constexpr u32 kText_sold = 0xD0E330;   // "sold"
constexpr u32 kText_target = 0xCFD964;   // "target"
constexpr u32 kText_us = 0xCE39DC;   // "us"
constexpr u32 kText_usAI = 0xD0E28C;   // "usAI"
constexpr u32 kText_usTarget = 0xD0E268;   // "usTarget"
inline float& g_F889B4 = global<float>(0xF889B4);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, 0xB66330, self, {a1}); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return call<s32>(0xB67690, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<s32>(0xB67720, self, {a1, a2}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline char* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<char*>(0xB67980, self, {a1}); }
inline Object_10* LuaObject_ReadPackedBgra(Word self, Word a1) { return call<Object_10*>(0xB67F10, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return call<s32>(0xB6A020, self, {a1}); }
inline s32 SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<s32>(0xBD1120, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return call<s32>(0x450540, self, {a1}); }
inline s32 STL_CheckedFloatVector_InsertOne(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x45A120, self, {a1, a2, a3, a4}); }
inline bool GlobalConfig_AssignObjectiveSound(Word self, Word a1, Word a2) { return callVia<bool>(k3_008DBE90, 0x8DBE90, self, {a1, a2}); }
}
}
