// xships81f980_lc1g_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships81f980_lc1g_types.h"

namespace game::xships81f980_lc1g {
constexpr u32 kText_StartThrust = 0xD098B8;   // "StartThrust"
constexpr u32 kText_actpoint = 0xD094D4;   // "actpoint"
constexpr u32 kText_camoColor = 0xD0956C;   // "camoColor"
constexpr u32 kText_camoColorGun = 0xD0955C;   // "camoColorGun"
constexpr u32 kText_dir = 0xD094E0;   // "dir"
constexpr u32 kText_dist = 0xCFD71C;   // "dist"
constexpr u32 kText_engineJam = 0xD09594;   // "engineJam"
constexpr u32 kText_formaciosGenya = 0xD094F8;   // "formaciosGenya"
constexpr u32 kText_gameUnit = 0xCF8E4C;   // "gameUnit"
constexpr u32 kText_gun = 0xCEB6BC;   // "gun"
constexpr u32 kText_helmsmanControl = 0xD09508;   // "helmsmanControl"
constexpr u32 kText_leakManager = 0xD094B8;   // "leakManager"
constexpr u32 kText_maxSpeed = 0xCFD74C;   // "maxSpeed"
constexpr u32 kText_navigatorParams = 0xD094C4;   // "navigatorParams"
constexpr u32 kText_pathstuff = 0xD094EC;   // "pathstuff"
constexpr u32 kText_point = 0xD094E4;   // "point"
constexpr u32 kText_repairPreferences = 0xD09524;   // "repairPreferences"
constexpr u32 kText_repairTimer = 0xD09518;   // "repairTimer"
constexpr u32 kText_ship = 0xD095B8;   // "_ship"
constexpr u32 kText_shipYardLaunch = 0xD09538;   // "shipYardLaunch"
constexpr u32 kText_sinkTime = 0xD095AC;   // "sinkTime"
constexpr u32 kText_spd = 0xD09548;   // "spd"
constexpr u32 kText_steeringJam = 0xD095A0;   // "steeringJam"
constexpr u32 kText_thrust = 0xD09478;   // "thrust"
constexpr u32 kText_thrustMod = 0xD09578;   // "thrustMod"
constexpr u32 kText_toTurn = 0xD09470;   // "toTurn"
constexpr u32 kText_torpedoStock = 0xD0954C;   // "torpedoStock"
constexpr u32 kText_turnEfficiency = 0xD09584;   // "turnEfficiency"
namespace exe {
inline s32 function_9D5DF0(Word a1) { return call<s32>(0x9D5DF0, 0, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 Model_GetDiffuseColorByEffect_Provisional(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xB85200, self, edx_, {a1}); }
inline bool LuaReader_HasKey(Word self, Word a1, Word a2) { return call<bool>(0xBD5EB0, self, {a1, a2}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBD6830, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_ReadFieldOrDefault(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xBD68D0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return call<s32>(0xBD7A20, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return call<s32>(0xBD8E20, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaReader_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4425C0, self, {a1, a2, a3, a4, a5}); }
inline Vec3* GeomMeshElement_RootBoxCentre(Word self, Word a1) { return callVia<Vec3*>(k3_00723030, 0x723030, self, {a1}); }
inline s32 LeakManager_ReadZones(Word self, Word a1) { return callVia<s32>(k3_0074EDC0, 0x74EDC0, self, {a1}); }
inline s32 UnitRepairZoneSlot_Load(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00809BC0, 0x809BC0, self, {a1, a2, a3}); }
inline s32 UnitOrderRing_SetThrottleImmediate(Word self, Word a1) { return callVia<s32>(k3_0080D9B0, 0x80D9B0, self, {a1}); }
inline s32 UnitOrderRing_SetRudderImmediate(Word self, Word a1) { return callVia<s32>(k3_0080DA00, 0x80DA00, self, {a1}); }
inline s32 UnitPoseHistoryRing_Fill(Word self, Word a1, Word a2) { return call<s32>(0x810020, self, {a1, a2}); }
inline float Unit_TotalArtilleryBarrels(Word self) { return callFloatVia(k3_00812310, 0x812310, self); }
inline float Unit_TotalAaBarrels(Word self) { return callFloatVia(k3_008123A0, 0x8123A0, self); }
inline float Unit_TotalTorpedoBarrels(Word self) { return callFloatVia(k3_00812430, 0x812430, self); }
inline float Unit_TotalDepthChargeBarrels(Word self) { return callFloatVia(k3_008124C0, 0x8124C0, self); }
inline s32 Unit_RefreshFirepowerRatios(Word self) { return call<s32>(0x8127E0, self); }
inline s32 HelmCommand_WriteThrustAndTurn(Word self, Word a1) { return call<s32>(0x815520, self, {a1}); }
inline s32 UnitInstance_ApplyCamo(Word self, Word a1) { return callVia<s32>(k3_0081B7C0, 0x81B7C0, self, {a1}); }
inline s32 UnitInstance_SetTorpedoStock(Word self, Word a1) { return callVia<s32>(k3_0081F8B0, 0x81F8B0, self, {a1}); }
inline s32 WeaponDirector_VisitState(Word self, Word a1) { return callVia<s32>(k3_008367F0, 0x8367F0, self, {a1}); }
inline s32 SubmarineUnit_SetDepthLevel(Word self, Word a1) { return callVia<s32>(k3_008528B0, 0x8528B0, self, {a1}); }
inline Object_16* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_16*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, 0x9238A0, self, {a1}); }
inline s32 UnitController_SetAxialSpeed(Word self, Word a1) { return call<s32>(0x92D770, self, {a1}); }
inline s32 Unit_ReadCommonLuaProperties(Word self) { return call<s32>(0x95E5B0, self); }
}
}
