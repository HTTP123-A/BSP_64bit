// xships815600e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships815600e_types.h"

namespace game::xships815600e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D09410;   // table of functions
constexpr u32 kTable_SessionMessage_ = game::exe::var::rdata::rdata_CFF354;   // table of functions
constexpr u32 kTable_UnitInstance = game::exe::var::rdata::rdata_D09430;   // table of functions
constexpr u32 kTable_UnitPoseHistoryRing = game::exe::var::rdata::rdata_D09480;   // table of functions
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
inline s32& g_CE221C = global<s32>(game::exe::var::imports::interlockedIncrement);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
inline Ref<Object_19>& g_F8D394 = global<Ref<Object_19>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 function_9D5E00(Word a1) { return callVia<s32>(k3_009D5E00, game::exe::fn::ships::fn_9D5E00, 0, {a1}); }
inline s32 Model_SetTextureSlotAll_Provisional(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00B850F0, game::exe::fn::render::BSP_Model_SetTextureSlotAll_Provisional, self, edx_, {a1}); }
inline s32 Model_GetDiffuseColorByEffect_Provisional(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00B85200, game::exe::fn::models::BSP_Model_GetDiffuseColorByEffect_Provisional, self, edx_, {a1}); }
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, game::exe::fn::taggedValue::equals, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Object_22* Entity_GetVisualClassField160(Word self) { return callVia<Object_22*>(k3_00476B90, game::exe::fn::entity::getVisualClassField160, self); }
inline s32 LeakManager_WriteZones(Word self, Word a1) { return callVia<s32>(k3_0074EF20, game::exe::fn::other::BSP_LeakManager_WriteZones, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, game::exe::fn::other::BSP_NetEntityCreateMessage_Destruct, self); }
inline bool UnitInstance_IsOccupantOwner(Word self) { return callVia<bool>(k3_00778890, game::exe::fn::entity::isOccupantOwner, self); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, game::exe::fn::network::BSP_Entity_SendMessageToPeer, self, {a1, a2}); }
inline s32 UnitPoseHistoryRing_Fill(Word self, Word a1, Word a2) { return callVia<s32>(k3_00810020, game::exe::fn::other::BSP_UnitPoseHistoryRing_Fill, self, {a1, a2}); }
inline s32 SessionMessage_SHIP_CREATE_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00813A20, game::exe::fn::ships::BSP_SessionMessage_SHIP_CREATE_Construct, self, {a1, a2, a3}); }
inline s32 WeaponDirector_DumpProperties(Word self, Word a1) { return callVia<s32>(k3_008362A0, game::exe::fn::weapons::BSP_WeaponDirector_DumpProperties, self, {a1}); }
inline float UnitController_GetBodyAxisSpeed(Word self) { return callFloatVia(k3_0092D730, game::exe::fn::body::axisSpeed, self); }
inline s32 VehicleUnit_LoadArchiveCommon(Word self, Word a1) { return callVia<s32>(k3_0095BB10, game::exe::fn::files::BSP_VehicleUnit_LoadArchiveCommon, self, {a1}); }
}
}
