// xsave7e0d20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave7e0d20e_types.h"

namespace game::xsave7e0d20e {
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_EQper = game::exe::var::text::EQper;   // "EQper"
constexpr u32 kText_EnableLAutDrop = game::exe::var::text::EnableLAutDrop;   // "EnableLAutDrop"
constexpr u32 kText_PilotBotSettings = game::exe::var::text::PilotBotSettings;   // "PilotBotSettings"
constexpr u32 kText_RPM = game::exe::var::text::RPM;   // "RPM"
constexpr u32 kText_VehicleClass = game::exe::var::text::VehicleClass;   // "VehicleClass"
constexpr u32 kText_attackRun = game::exe::var::text::attackRun;   // "attackRun"
constexpr u32 kText_avoidGridTanClimbAngle = game::exe::var::text::avoidGridTanClimbAngle;   // "avoidGridTanClimbAngle"
constexpr u32 kText_classIndex = game::exe::var::text::classIndex;   // "classIndex"
constexpr u32 kText_climbAngleTangent = game::exe::var::text::climbAngleTangent;   // "climbAngleTangent"
constexpr u32 kText_collectedDamage = game::exe::var::text::collectedDamage;   // "collectedDamage"
constexpr u32 kText_deadmeatSound = game::exe::var::text::deadmeatSound;   // "deadmeatSound"
constexpr u32 kText_enablealtrnd = game::exe::var::text::enablealtrnd;   // "enablealtrnd"
constexpr u32 kText_engines = game::exe::var::text::engines;   // "engines"
constexpr u32 kText_fallSound = game::exe::var::text::fallSound;   // "fallSound"
constexpr u32 kText_flying = game::exe::var::text::flying;   // "flying"
constexpr u32 kText_forcedLevel = game::exe::var::text::forcedLevel;   // "forcedLevel"
constexpr u32 kText_gameUnit = game::exe::var::text::gameUnit;   // "gameUnit"
constexpr u32 kText_homeBase = game::exe::var::text::homeBase;   // "homeBase"
constexpr u32 kText_initialSize = game::exe::var::text::initialSize;   // "initialSize"
constexpr u32 kText_isInsideHomeBase = game::exe::var::text::isInsideHomeBase;   // "isInsideHomeBase"
constexpr u32 kText_maxattackalt = game::exe::var::text::maxattackalt;   // "maxattackalt"
constexpr u32 kText_maxreleasealt = game::exe::var::text::maxreleasealt;   // "maxreleasealt"
constexpr u32 kText_maxtravelalt = game::exe::var::text::maxtravelalt;   // "maxtravelalt"
constexpr u32 kText_newattackalt = game::exe::var::text::newattackalt;   // "newattackalt"
constexpr u32 kText_newreleasealt = game::exe::var::text::newreleasealt;   // "newreleasealt"
constexpr u32 kText_newtravelalt = game::exe::var::text::newtravelalt;   // "newtravelalt"
constexpr u32 kText_newtravelspd = game::exe::var::text::newtravelspd;   // "newtravelspd"
constexpr u32 kText_numFollowers = game::exe::var::text::numFollowers;   // "numFollowers"
constexpr u32 kText_pCollectedDamage = game::exe::var::text::pCollectedDamage;   // "pCollectedDamage"
constexpr u32 kText_planeSquadron = game::exe::var::text::planeSquadron;   // "_planeSquadron"
constexpr u32 kText_planes = game::exe::var::text::planes;   // "planes"
constexpr u32 kText_psFormation = game::exe::var::text::psFormation;   // "psFormation"
constexpr u32 kText_retreatInProgress = game::exe::var::text::retreatInProgress;   // "retreatInProgress"
constexpr u32 kText_running = game::exe::var::text::running;   // "running"
constexpr u32 kText_runningSound = game::exe::var::text::runningSound;   // "runningSound"
constexpr u32 kText_startStopTimer = game::exe::var::text::startStopTimer;   // "startStopTimer"
constexpr u32 kText_travelspeed = game::exe::var::text::travelspeed;   // "travelspeed"
constexpr u32 kText_value = game::exe::var::text::value;   // "value"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
constexpr u32 kText_windSound = game::exe::var::text::windSound;   // "windSound"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
namespace exe {
inline bool LuaObject_IsTable(Word self) { return callVia<bool>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 ArchiveWriterRef_Open(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD5010, game::exe::fn::files::BSP_ArchiveWriterRef_Open, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 ArchiveWriterRef_Destroy(Word self) { return callVia<s32>(k3_004107B0, game::exe::fn::files::BSP_ArchiveWriterRef_Destroy, self); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 ProfileBonusRecord_DestroyStrings(Word self) { return callVia<s32>(k3_0061F630, game::exe::fn::other::BSP_ProfileBonusRecord_DestroyStrings, self); }
inline s32 function_71BDD0(Word a1) { return callVia<s32>(k3_0071BDD0, game::exe::fn::save::fn_71BDD0, 0, {a1}); }
inline s32 NetEntity_WriteReplicationState(Word self, Word a1) { return callVia<s32>(k3_0077C160, game::exe::fn::other::BSP_NetEntity_WriteReplicationState, self, {a1}); }
inline s32 PlaneLerpPair_SaveToArchive(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007E0960, game::exe::fn::planes::BSP_PlaneLerpPair_SaveToArchive, self, {a1, a2, a3}); }
inline s32 PlaneTimedFlag_SaveToArchive(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007E0AB0, game::exe::fn::planes::BSP_PlaneTimedFlag_SaveToArchive, self, {a1, a2, a3}); }
inline s32 PilotBotSettings_SaveToArchive(Word self, Word a1) { return callVia<s32>(k3_007F0BF0, game::exe::fn::planes::BSP_PilotBotSettings_SaveToArchive, self, {a1}); }
inline s32 STL_Tree_LowerBound(Word self, Word a1) { return callVia<s32>(k3_007F8400, game::exe::fn::other::STL_Tree_LowerBound_007f8400, self, {a1}); }
inline Object_14* function_7F8980(Word self, Word a1, Word a2) { return callVia<Object_14*>(k3_007F8980, game::exe::fn::save::fn_7F8980, self, {a1, a2}); }
inline s32 STL_ProfileBonusRange_UninitFillN(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_007FA590, game::exe::fn::app::STL_ProfileBonusRange_UninitFillN_007fa590, self, edx_, {a1, a2, a3, a4}); }
inline Object_23* ProfileCheckpointMap_FindOrInsert(Word self, Word a1) { return callVia<Object_23*>(k3_007FBED0, game::exe::fn::other::BSP_ProfileCheckpointMap_FindOrInsert, self, {a1}); }
inline s32 STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007FBFB0, game::exe::fn::other::STL_Vector_InsertN_007fbfb0, self, {a1, a2, a3, a4}); }
inline Object_24* function_7FC880(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_24*>(k3_007FC880, game::exe::fn::save::fn_7FC880, self, {a1, a2, a3, a4}); }
inline s32 VehicleClass_GetRegistryId(Word self) { return callVia<s32>(k3_0095B9C0, game::exe::fn::other::BSP_VehicleClass_GetRegistryId, self); }
}
}
