// xships815600e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships815600e_types.h"

namespace game::xships815600e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_SessionMessage = 0xD09410;   // table of functions
constexpr u32 kTable_SessionMessage_ = 0xCFF354;   // table of functions
constexpr u32 kTable_UnitInstance = 0xD09430;   // table of functions
constexpr u32 kTable_UnitPoseHistoryRing = 0xD09480;   // table of functions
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
inline s32& g_CE221C = global<s32>(0xCE221C);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
inline Ref<Object_19>& g_F8D394 = global<Ref<Object_19>>(0xF8D394);
namespace exe {
inline s32 function_9D5E00(Word a1) { return call<s32>(0x9D5E00, 0, {a1}); }
inline s32 Model_SetTextureSlotAll_Provisional(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00B850F0, 0xB850F0, self, edx_, {a1}); }
inline s32 Model_GetDiffuseColorByEffect_Provisional(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xB85200, self, edx_, {a1}); }
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, 0xBD1860, 0); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, 0xBD5680, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Object_22* Entity_GetVisualClassField160(Word self) { return callVia<Object_22*>(k3_00476B90, 0x476B90, self); }
inline s32 LeakManager_WriteZones(Word self, Word a1) { return call<s32>(0x74EF20, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, 0x7668E0, self); }
inline bool UnitInstance_IsOccupantOwner(Word self) { return callVia<bool>(k3_00778890, 0x778890, self); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, 0x779FC0, self, {a1, a2}); }
inline s32 UnitPoseHistoryRing_Fill(Word self, Word a1, Word a2) { return call<s32>(0x810020, self, {a1, a2}); }
inline s32 SessionMessage_SHIP_CREATE_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00813A20, 0x813A20, self, {a1, a2, a3}); }
inline s32 WeaponDirector_DumpProperties(Word self, Word a1) { return callVia<s32>(k3_008362A0, 0x8362A0, self, {a1}); }
inline float UnitController_GetBodyAxisSpeed(Word self) { return callFloat(0x92D730, self); }
inline s32 VehicleUnit_LoadArchiveCommon(Word self, Word a1) { return call<s32>(0x95BB10, self, {a1}); }
}
}
