// xsave7e0d20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave7e0d20e_types.h"

namespace game::xsave7e0d20e {
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_EQper = 0xD08A08;   // "EQper"
constexpr u32 kText_EnableLAutDrop = 0xD089F8;   // "EnableLAutDrop"
constexpr u32 kText_PilotBotSettings = 0xD089E4;   // "PilotBotSettings"
constexpr u32 kText_RPM = 0xD06C4C;   // "RPM"
constexpr u32 kText_VehicleClass = 0xCE5880;   // "VehicleClass"
constexpr u32 kText_attackRun = 0xD08AC8;   // "attackRun"
constexpr u32 kText_avoidGridTanClimbAngle = 0xD08A44;   // "avoidGridTanClimbAngle"
constexpr u32 kText_classIndex = 0xD08A24;   // "classIndex"
constexpr u32 kText_climbAngleTangent = 0xD08A10;   // "climbAngleTangent"
constexpr u32 kText_collectedDamage = 0xD08A84;   // "collectedDamage"
constexpr u32 kText_deadmeatSound = 0xD06C1C;   // "deadmeatSound"
constexpr u32 kText_enablealtrnd = 0xD08958;   // "enablealtrnd"
constexpr u32 kText_engines = 0xD06BFC;   // "engines"
constexpr u32 kText_fallSound = 0xD06C04;   // "fallSound"
constexpr u32 kText_flying = 0xCF9364;   // "flying"
constexpr u32 kText_forcedLevel = 0xD08E7C;   // "forcedLevel"
constexpr u32 kText_gameUnit = 0xCF8E4C;   // "gameUnit"
constexpr u32 kText_homeBase = 0xD08A94;   // "homeBase"
constexpr u32 kText_initialSize = 0xD08AAC;   // "initialSize"
constexpr u32 kText_isInsideHomeBase = 0xD08A30;   // "isInsideHomeBase"
constexpr u32 kText_maxattackalt = 0xD089D4;   // "maxattackalt"
constexpr u32 kText_maxreleasealt = 0xD089B4;   // "maxreleasealt"
constexpr u32 kText_maxtravelalt = 0xD089C4;   // "maxtravelalt"
constexpr u32 kText_newattackalt = 0xD08988;   // "newattackalt"
constexpr u32 kText_newreleasealt = 0xD08978;   // "newreleasealt"
constexpr u32 kText_newtravelalt = 0xD08998;   // "newtravelalt"
constexpr u32 kText_newtravelspd = 0xD08968;   // "newtravelspd"
constexpr u32 kText_numFollowers = 0xD08AB8;   // "numFollowers"
constexpr u32 kText_pCollectedDamage = 0xD08A70;   // "pCollectedDamage"
constexpr u32 kText_planeSquadron = 0xD08AD4;   // "_planeSquadron"
constexpr u32 kText_planes = 0xCF8880;   // "planes"
constexpr u32 kText_psFormation = 0xD08AA0;   // "psFormation"
constexpr u32 kText_retreatInProgress = 0xD08A5C;   // "retreatInProgress"
constexpr u32 kText_running = 0xD06C50;   // "running"
constexpr u32 kText_runningSound = 0xD06C2C;   // "runningSound"
constexpr u32 kText_startStopTimer = 0xD06C3C;   // "startStopTimer"
constexpr u32 kText_travelspeed = 0xD089A8;   // "travelspeed"
constexpr u32 kText_value = 0xD06BF4;   // "value"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
constexpr u32 kText_windSound = 0xD06C10;   // "windSound"
inline s32& g_E188A8 = global<s32>(0xE188A8);
namespace exe {
inline bool LuaObject_IsTable(Word self) { return call<bool>(0xB661B0, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<s32>(0xB67720, self, {a1, a2}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 ArchiveWriterRef_Open(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD5010, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 ArchiveWriterRef_Destroy(Word self) { return callVia<s32>(k3_004107B0, 0x4107B0, self); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline s32 ProfileBonusRecord_DestroyStrings(Word self) { return callVia<s32>(k3_0061F630, 0x61F630, self); }
inline s32 function_71BDD0(Word a1) { return call<s32>(0x71BDD0, 0, {a1}); }
inline s32 NetEntity_WriteReplicationState(Word self, Word a1) { return callVia<s32>(k3_0077C160, 0x77C160, self, {a1}); }
inline s32 PlaneLerpPair_SaveToArchive(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007E0960, 0x7E0960, self, {a1, a2, a3}); }
inline s32 PlaneTimedFlag_SaveToArchive(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007E0AB0, 0x7E0AB0, self, {a1, a2, a3}); }
inline s32 PilotBotSettings_SaveToArchive(Word self, Word a1) { return call<s32>(0x7F0BF0, self, {a1}); }
inline s32 STL_Tree_LowerBound(Word self, Word a1) { return call<s32>(0x7F8400, self, {a1}); }
inline Object_14* function_7F8980(Word self, Word a1, Word a2) { return callVia<Object_14*>(k3_007F8980, 0x7F8980, self, {a1, a2}); }
inline s32 STL_ProfileBonusRange_UninitFillN(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x7FA590, self, edx_, {a1, a2, a3, a4}); }
inline Object_23* ProfileCheckpointMap_FindOrInsert(Word self, Word a1) { return callVia<Object_23*>(k3_007FBED0, 0x7FBED0, self, {a1}); }
inline s32 STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x7FBFB0, self, {a1, a2, a3, a4}); }
inline Object_24* function_7FC880(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_24*>(k3_007FC880, 0x7FC880, self, {a1, a2, a3, a4}); }
inline s32 VehicleClass_GetRegistryId(Word self) { return call<s32>(0x95B9C0, self); }
}
}
