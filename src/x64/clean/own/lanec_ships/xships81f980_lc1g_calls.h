// xships81f980_lc1g_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships81f980_lc1g_types.h"

namespace game::xships81f980_lc1g {
constexpr u32 kText_StartThrust = game::exe::var::text::StartThrust;   // "StartThrust"
constexpr u32 kText_actpoint = game::exe::var::text::actpoint;   // "actpoint"
constexpr u32 kText_camoColor = game::exe::var::text::camoColor;   // "camoColor"
constexpr u32 kText_camoColorGun = game::exe::var::text::camoColorGun;   // "camoColorGun"
constexpr u32 kText_dir = game::exe::var::text::dir;   // "dir"
constexpr u32 kText_dist = game::exe::var::text::dist;   // "dist"
constexpr u32 kText_engineJam = game::exe::var::text::engineJam;   // "engineJam"
constexpr u32 kText_formaciosGenya = game::exe::var::text::formaciosGenya;   // "formaciosGenya"
constexpr u32 kText_gameUnit = game::exe::var::text::gameUnit;   // "gameUnit"
constexpr u32 kText_gun = game::exe::var::text::gun;   // "gun"
constexpr u32 kText_helmsmanControl = game::exe::var::text::helmsmanControl;   // "helmsmanControl"
constexpr u32 kText_leakManager = game::exe::var::text::leakManager;   // "leakManager"
constexpr u32 kText_maxSpeed = game::exe::var::text::maxSpeed;   // "maxSpeed"
constexpr u32 kText_navigatorParams = game::exe::var::text::navigatorParams;   // "navigatorParams"
constexpr u32 kText_pathstuff = game::exe::var::text::pathstuff;   // "pathstuff"
constexpr u32 kText_point = game::exe::var::text::point;   // "point"
constexpr u32 kText_repairPreferences = game::exe::var::text::repairPreferences;   // "repairPreferences"
constexpr u32 kText_repairTimer = game::exe::var::text::repairTimer;   // "repairTimer"
constexpr u32 kText_ship = game::exe::var::text::ship;   // "_ship"
constexpr u32 kText_shipYardLaunch = game::exe::var::text::shipYardLaunch;   // "shipYardLaunch"
constexpr u32 kText_sinkTime = game::exe::var::text::sinkTime;   // "sinkTime"
constexpr u32 kText_spd = game::exe::var::text::spd;   // "spd"
constexpr u32 kText_steeringJam = game::exe::var::text::steeringJam;   // "steeringJam"
constexpr u32 kText_thrust = game::exe::var::text::thrust;   // "thrust"
constexpr u32 kText_thrustMod = game::exe::var::text::thrustMod;   // "thrustMod"
constexpr u32 kText_toTurn = game::exe::var::text::toTurn;   // "toTurn"
constexpr u32 kText_torpedoStock = game::exe::var::text::torpedoStock;   // "torpedoStock"
constexpr u32 kText_turnEfficiency = game::exe::var::text::turnEfficiency;   // "turnEfficiency"
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 function_9D5DF0(Word a1) { return callVia<s32>(k3_009D5DF0, game::exe::fn::ships::fn_9D5DF0, 0, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 Model_GetDiffuseColorByEffect_Provisional(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00B85200, game::exe::fn::models::BSP_Model_GetDiffuseColorByEffect_Provisional, self, edx_, {a1}); }
inline bool LuaReader_HasKey(Word self, Word a1, Word a2) { return callVia<bool>(k3_00BD5EB0, game::exe::fn::script::BSP_LuaReader_HasKey, self, {a1, a2}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BD6830, game::exe::fn::saved::readField, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_ReadFieldOrDefault(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00BD68D0, game::exe::fn::script::BSP_LuaReader_ReadFieldOrDefault, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return callVia<s32>(k3_00BD7A20, game::exe::fn::saved::leaveKey, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD8E20, game::exe::fn::saved::enterKey, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaReader_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004425C0, game::exe::fn::script::BSP_LuaReader_Construct, self, {a1, a2, a3, a4, a5}); }
inline Vec3* GeomMeshElement_RootBoxCentre(Word self, Word a1) { return callVia<Vec3*>(k3_00723030, game::exe::fn::models::BSP_GeomMeshElement_RootBoxCentre, self, {a1}); }
inline s32 LeakManager_ReadZones(Word self, Word a1) { return callVia<s32>(k3_0074EDC0, game::exe::fn::other::BSP_LeakManager_ReadZones, self, {a1}); }
inline s32 UnitRepairZoneSlot_Load(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00809BC0, game::exe::fn::other::BSP_UnitRepairZoneSlot_Load, self, {a1, a2, a3}); }
inline s32 UnitOrderRing_SetThrottleImmediate(Word self, Word a1) { return callVia<s32>(k3_0080D9B0, game::exe::fn::planes::BSP_UnitOrderRing_SetThrottleImmediate, self, {a1}); }
inline s32 UnitOrderRing_SetRudderImmediate(Word self, Word a1) { return callVia<s32>(k3_0080DA00, game::exe::fn::ships::BSP_UnitOrderRing_SetRudderImmediate, self, {a1}); }
inline s32 UnitPoseHistoryRing_Fill(Word self, Word a1, Word a2) { return callVia<s32>(k3_00810020, game::exe::fn::other::BSP_UnitPoseHistoryRing_Fill, self, {a1, a2}); }
inline float Unit_TotalArtilleryBarrels(Word self) { return callFloatVia(k3_00812310, game::exe::fn::other::BSP_Unit_TotalArtilleryBarrels, self); }
inline float Unit_TotalAaBarrels(Word self) { return callFloatVia(k3_008123A0, game::exe::fn::other::BSP_Unit_TotalAaBarrels, self); }
inline float Unit_TotalTorpedoBarrels(Word self) { return callFloatVia(k3_00812430, game::exe::fn::weapons::BSP_Unit_TotalTorpedoBarrels, self); }
inline float Unit_TotalDepthChargeBarrels(Word self) { return callFloatVia(k3_008124C0, game::exe::fn::other::BSP_Unit_TotalDepthChargeBarrels, self); }
inline s32 Unit_RefreshFirepowerRatios(Word self) { return callVia<s32>(k3_008127E0, game::exe::fn::unit::refreshFirepowerRatios, self); }
inline s32 HelmCommand_WriteThrustAndTurn(Word self, Word a1) { return callVia<s32>(k3_00815520, game::exe::fn::ships::BSP_HelmCommand_WriteThrustAndTurn, self, {a1}); }
inline s32 UnitInstance_ApplyCamo(Word self, Word a1) { return callVia<s32>(k3_0081B7C0, game::exe::fn::other::BSP_UnitInstance_ApplyCamo, self, {a1}); }
inline s32 UnitInstance_SetTorpedoStock(Word self, Word a1) { return callVia<s32>(k3_0081F8B0, game::exe::fn::unitInstance::setTorpedoStock, self, {a1}); }
inline s32 WeaponDirector_VisitState(Word self, Word a1) { return callVia<s32>(k3_008367F0, game::exe::fn::weapons::BSP_WeaponDirector_VisitState, self, {a1}); }
inline s32 SubmarineUnit_SetDepthLevel(Word self, Word a1) { return callVia<s32>(k3_008528B0, game::exe::fn::shipAi::setDepthLevel, self, {a1}); }
inline Object_16* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_16*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, game::exe::fn::saved::data, self, {a1}); }
inline s32 UnitController_SetAxialSpeed(Word self, Word a1) { return callVia<s32>(k3_0092D770, game::exe::fn::other::BSP_UnitController_SetAxialSpeed, self, {a1}); }
inline s32 Unit_ReadCommonLuaProperties(Word self) { return callVia<s32>(k3_0095E5B0, game::exe::fn::planes::readUnitProperties, self); }
}
}
