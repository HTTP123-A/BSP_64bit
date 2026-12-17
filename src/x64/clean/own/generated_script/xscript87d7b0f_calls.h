// xscript87d7b0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript87d7b0f_types.h"

namespace game::xscript87d7b0f {
constexpr u32 kText_BlackoutDefaultTime = game::exe::var::text::BlackoutDefaultTime;   // "BlackoutDefaultTime"
constexpr u32 kText_CameraShake = game::exe::var::text::CameraShake;   // "CameraShake"
constexpr u32 kText_ChatColors = game::exe::var::text::ChatColors;   // "ChatColors"
constexpr u32 kText_Damage = game::exe::var::text::Damage;   // "Damage"
constexpr u32 kText_Decay = game::exe::var::text::Decay;   // "Decay"
constexpr u32 kText_Difficulty = game::exe::var::text::Difficulty;   // "Difficulty"
constexpr u32 kText_ExtraEffects = game::exe::var::text::ExtraEffects;   // "ExtraEffects"
constexpr u32 kText_FOVs = game::exe::var::text::FOVs;   // "FOVs"
constexpr u32 kText_GlobalMultiplier = game::exe::var::text::GlobalMultiplier;   // "GlobalMultiplier"
constexpr u32 kText_Globals = game::exe::var::text::Globals;   // "Globals"
constexpr u32 kText_HPMultipliers = game::exe::var::text::HPMultipliers;   // "HPMultipliers"
constexpr u32 kText_InvisibleTimeOut = game::exe::var::text::InvisibleTimeOut;   // "InvisibleTimeOut"
constexpr u32 kText_KillReasonMessages = game::exe::var::text::KillReasonMessages;   // "KillReasonMessages"
constexpr u32 kText_LimboMinTime = game::exe::var::text::LimboMinTime;   // "LimboMinTime"
constexpr u32 kText_LineOfSight = game::exe::var::text::LineOfSight;   // "LineOfSight"
constexpr u32 kText_LockRadiusMultipliers = game::exe::var::text::LockRadiusMultipliers;   // "LockRadiusMultipliers"
constexpr u32 kText_LockRadiusZoomModifier = game::exe::var::text::LockRadiusZoomModifier;   // "LockRadiusZoomModifier"
constexpr u32 kText_MalfunctionRepairTreshold = game::exe::var::text::MalfunctionRepairTreshold;   // "MalfunctionRepairTreshold"
constexpr u32 kText_MapGlobalScale = game::exe::var::text::MapGlobalScale;   // "MapGlobalScale"
constexpr u32 kText_MapMarkerColors = game::exe::var::text::MapMarkerColors;   // "MapMarkerColors"
constexpr u32 kText_MapUnitColors = game::exe::var::text::MapUnitColors;   // "MapUnitColors"
constexpr u32 kText_MapZoomTime = game::exe::var::text::MapZoomTime;   // "MapZoomTime"
constexpr u32 kText_MarkTargetsRadius = game::exe::var::text::MarkTargetsRadius;   // "MarkTargetsRadius"
constexpr u32 kText_MaxIconZoom = game::exe::var::text::MaxIconZoom;   // "MaxIconZoom"
constexpr u32 kText_MinIconZoom = game::exe::var::text::MinIconZoom;   // "MinIconZoom"
constexpr u32 kText_Minimap = game::exe::var::text::Minimap;   // "Minimap"
constexpr u32 kText_MinimapRange = game::exe::var::text::MinimapRange;   // "MinimapRange"
constexpr u32 kText_NormalSizeDist = game::exe::var::text::NormalSizeDist;   // "NormalSizeDist"
constexpr u32 kText_ObjectiveSounds = game::exe::var::text::ObjectiveSounds;   // "ObjectiveSounds"
constexpr u32 kText_Plane = game::exe::var::text::Plane;   // "Plane"
constexpr u32 kText_PlayerCheatMultipliers = game::exe::var::text::PlayerCheatMultipliers;   // "PlayerCheatMultipliers"
constexpr u32 kText_Red = game::exe::var::text::Red;   // "Red"
constexpr u32 kText_SafeToFireCacheTimeOut = game::exe::var::text::SafeToFireCacheTimeOut;   // "SafeToFireCacheTimeOut"
constexpr u32 kText_ScoreMultipliers = game::exe::var::text::ScoreMultipliers;   // "ScoreMultipliers"
constexpr u32 kText_Scripts_datatables_Globals_lua = game::exe::var::text::Scripts_datatables_Globals_lua_D0E564;   // "Scripts/datatables/Globals.lua"
constexpr u32 kText_Ship = game::exe::var::text::Ship;   // "Ship"
constexpr u32 kText_SpawnAttemptDelay = game::exe::var::text::SpawnAttemptDelay;   // "SpawnAttemptDelay"
constexpr u32 kText_SpawnPlaneDelayDistance = game::exe::var::text::SpawnPlaneDelayDistance;   // "SpawnPlaneDelayDistance"
constexpr u32 kText_SpawnPlaneDelayRange = game::exe::var::text::SpawnPlaneDelayRange;   // "SpawnPlaneDelayRange"
constexpr u32 kText_StrengthMax = game::exe::var::text::StrengthMax;   // "StrengthMax"
constexpr u32 kText_TargetHeightAdd = game::exe::var::text::TargetHeightAdd;   // "TargetHeightAdd"
constexpr u32 kText_TargetHeightMul = game::exe::var::text::TargetHeightMul;   // "TargetHeightMul"
constexpr u32 kText_TargetMarkers = game::exe::var::text::TargetMarkers;   // "TargetMarkers"
constexpr u32 kText_UnitCameraSpeedMul = game::exe::var::text::UnitCameraSpeedMul;   // "UnitCameraSpeedMul"
constexpr u32 kText_UnitSellTime = game::exe::var::text::UnitSellTime;   // "UnitSellTime"
constexpr u32 kText_UnitSellTimeSingle = game::exe::var::text::UnitSellTimeSingle;   // "UnitSellTimeSingle"
constexpr u32 kText_ViewerHeightAdd = game::exe::var::text::ViewerHeightAdd;   // "ViewerHeightAdd"
constexpr u32 kText_ViewerHeightMul = game::exe::var::text::ViewerHeightMul;   // "ViewerHeightMul"
constexpr u32 kText_VisibilityRange = game::exe::var::text::VisibilityRange;   // "VisibilityRange"
constexpr u32 kText_VisibleTimeOut = game::exe::var::text::VisibleTimeOut;   // "VisibleTimeOut"
constexpr u32 kText_WarningScrollSpeeds = game::exe::var::text::WarningScrollSpeeds;   // "WarningScrollSpeeds"
constexpr u32 kText_WeaponDirectorThinkTime = game::exe::var::text::WeaponDirectorThinkTime;   // "WeaponDirectorThinkTime"
constexpr u32 kText_WeaponSystems = game::exe::var::text::WeaponSystems;   // "WeaponSystems"
constexpr u32 kText_Yellow = game::exe::var::text::Yellow;   // "Yellow"
constexpr u32 kText_actual = game::exe::var::text::actual;   // "actual"
constexpr u32 kText_captured = game::exe::var::text::captured;   // "captured"
constexpr u32 kText_dead = game::exe::var::text::dead;   // "dead"
constexpr u32 kText_exited = game::exe::var::text::exited;   // "exited"
constexpr u32 kText_harm = game::exe::var::text::harm;   // "harm"
constexpr u32 kText_history = game::exe::var::text::history;   // "history"
constexpr u32 kText_jap = game::exe::var::text::jap;   // "jap"
constexpr u32 kText_japAI = game::exe::var::text::japAI;   // "japAI"
constexpr u32 kText_japTarget = game::exe::var::text::japTarget;   // "japTarget"
constexpr u32 kText_landed = game::exe::var::text::landed;   // "landed"
constexpr u32 kText_neutral = game::exe::var::text::neutral;   // "neutral"
constexpr u32 kText_other = game::exe::var::text::other;   // "other"
constexpr u32 kText_selected = game::exe::var::text::selected;   // "selected"
constexpr u32 kText_soft = game::exe::var::text::soft;   // "soft"
constexpr u32 kText_sold = game::exe::var::text::sold;   // "sold"
constexpr u32 kText_target = game::exe::var::text::target;   // "target"
constexpr u32 kText_us = game::exe::var::text::us;   // "us"
constexpr u32 kText_usAI = game::exe::var::text::usAI;   // "usAI"
constexpr u32 kText_usTarget = game::exe::var::text::usTarget;   // "usTarget"
inline float& g_F889B4 = global<float>(game::exe::var::settings::debugCameraValue);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, game::exe::fn::luaReference::getFloatOrDefault, self, {a1}); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return callVia<s32>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline char* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<char*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline Object_10* LuaObject_ReadPackedBgra(Word self, Word a1) { return callVia<Object_10*>(k3_00B67F10, game::exe::fn::script::BSP_LuaObject_ReadPackedBgra, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return callVia<s32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline s32 SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {a1}); }
inline s32 STL_CheckedFloatVector_InsertOne(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0045A120, game::exe::fn::other::STL_CheckedFloatVector_InsertOne_0045A120, self, {a1, a2, a3, a4}); }
inline bool GlobalConfig_AssignObjectiveSound(Word self, Word a1, Word a2) { return callVia<bool>(k3_008DBE90, game::exe::fn::script::BSP_GlobalConfig_AssignObjectiveSound, self, {a1, a2}); }
}
}
