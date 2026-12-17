// xscene6f3660e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene6f3660e_types.h"

namespace game::xscene6f3660e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_CommandBuilding = game::exe::var::rdata::rdata_CFB028;   // table of functions
constexpr u32 kTable_CommandBuilding_ = game::exe::var::rdata::rdata_CFB004;   // table of functions
constexpr u32 kTable_CommandBuilding__ = game::exe::var::rdata::rdata_CFAFF8;   // table of functions
constexpr u32 kTable_CommandBuilding___ = game::exe::var::rdata::rdata_CFAFE0;   // table of functions
constexpr u32 kTable_CommandBuilding____ = game::exe::var::rdata::rdata_CFAFDC;   // table of functions
constexpr u32 kTable_CommandBuilding_____ = game::exe::var::rdata::rdata_CFAFD4;   // table of functions
constexpr u32 kTable_GarrisonVector = game::exe::vtable::WeaponGroupWatcher;   // table of functions
constexpr u32 kTable_HudWeaponGroupArray = game::exe::vtable::WeaponGroupUnitWatcher;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kText_InferiorFailure = game::exe::var::text::InferiorFailure;   // "InferiorFailure"
constexpr u32 kText_PXo = game::exe::var::text::PXo;   // "PXo"
constexpr u32 kText_Party = game::exe::var::planes::nameParty;   // "Party"
constexpr u32 kText_Skill = game::exe::var::planes::nameSkill;   // "Skill"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
constexpr u32 kText__02o = game::exe::var::script::text02o;   // "02o"
constexpr u32 kText__0Xo = game::exe::var::text::n0Xo;   // "0Xo"
constexpr u32 kText_globals_cbcaptured_we = game::exe::var::text::globals_cbcaptured_we;   // "globals.cbcaptured_we"
constexpr u32 kText_globals_cbcaptured_you = game::exe::var::text::globals_cbcaptured_you;   // "globals.cbcaptured_you"
constexpr u32 kText_globals_cblost_we = game::exe::var::text::globals_cblost_we;   // "globals.cblost_we"
constexpr u32 kText_globals_cblost_you = game::exe::var::text::globals_cblost_you;   // "globals.cblost_you"
constexpr u32 kText_globals_cbneutralized_we = game::exe::var::text::globals_cbneutralized_we;   // "globals.cbneutralized_we"
constexpr u32 kText_pXo = game::exe::var::text::pXo;   // "pXo"
inline Ref<Object_13>& g_E188A8 = global<Ref<Object_13>>(game::exe::var::theGame);
inline Ref<FrontEndManager>& g_E198C4 = global<Ref<FrontEndManager>>(game::exe::var::view);
inline float& g_F874B8 = global<float>(game::exe::var::ship::lookNow);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(game::exe::var::missionEvents);
namespace exe {
inline Object_18* CriticalSection_Create() { return callVia<Object_18*>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_27* AvoidZoneManager_PushOutForLayer(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_27*>(k3_00417E60, game::exe::fn::ai::BSP_AvoidZoneManager_PushOutForLayer, self, {a1, a2, a3, a4}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline AvoidZoneManager* AvoidZoneManager_GetSingleton(Word self) { return callVia<AvoidZoneManager*>(k3_004218E0, game::exe::fn::zones::all, self); }
inline bool Manager21D0_IsEntryActiveAndSet(Word self, Word a1) { return callVia<bool>(k3_0048CBB0, game::exe::fn::other::BSP_Manager21D0_IsEntryActiveAndSet, self, {a1}); }
inline Object_17* GameSingleton_00e19a64_GetOrCreate(Word self) { return callVia<Object_17*>(k3_004C1D10, game::exe::fn::app::BSP_GameSingleton_00e19a64_GetOrCreate, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, game::exe::fn::screen::open, self, {a1, a2}); }
inline Object_13* DebugFeatureOwner_GetSingleton(Word self) { return callVia<Object_13*>(k3_0051F460, game::exe::fn::app::BSP_DebugFeatureOwner_GetSingleton, self); }
inline s32 EntityHandleTable_Resolve(Word self) { return callVia<s32>(k3_00521E30, game::exe::fn::entity::ofHandle, self); }
inline s32 HudWeaponGroupScreen_RebindFirstUnit(Word self) { return callVia<s32>(k3_00549430, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_RebindFirstUnit, self); }
inline s32 LimboScreen_ShowConfigMessage(Word self) { return callVia<s32>(k3_00566050, game::exe::fn::other::BSP_LimboScreen_ShowConfigMessage, self); }
inline s32 function_59FD60() { return callVia<s32>(k3_0059FD60, game::exe::fn::other::fn_59FD60, 0); }
inline s32 WarningManager_PostLossChatLine(Word self, Word a1, Word a2) { return callVia<s32>(k3_005CF3D0, game::exe::fn::other::BSP_WarningManager_PostLossChatLine, self, {a1, a2}); }
inline CommandBuilding* InGameHudRootScreen_GetSelectedListUnit(Word self) { return callVia<CommandBuilding*>(k3_00644A60, game::exe::fn::hud::BSP_InGameHudRootScreen_GetSelectedListUnit, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 CommandBuilding_HandleMessageD5(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006F29D0, game::exe::fn::other::BSP_CommandBuilding_HandleMessageD5, self, {a1, a2, a3}); }
inline s32 PointerVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_006F30D0, game::exe::fn::other::BSP_PointerVector_Reserve_006f30d0, self, {a1}); }
inline s32 ObserverMember_SetTarget(Word self, Word a1) { return callVia<s32>(k3_006F34F0, game::exe::fn::ai::BSP_ObserverMember_SetTarget_006f34f0, self, {a1}); }
inline s32 GarrisonEntry_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_006F35E0, game::exe::fn::other::BSP_GarrisonEntry_CopyConstruct, self, {a1}); }
inline s32 CommandBuilding_RespawnGarrison(Word self) { return callVia<s32>(k3_006F3660, game::exe::fn::other::BSP_CommandBuilding_RespawnGarrison, self); }
inline s32 CommandBuilding_RescaleGarrisonArmour(Word self, Word a1, Word a2) { return callVia<s32>(k3_006F38E0, game::exe::fn::other::BSP_CommandBuilding_RescaleGarrisonArmour, self, {a1, a2}); }
inline s32 GarrisonVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_006F3FE0, game::exe::fn::other::BSP_GarrisonVector_Reserve, self, {a1}); }
inline s32 CommandBuilding_Repair(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006F47F0, game::exe::fn::other::BSP_CommandBuilding_Repair, self, {a1, a2, a3}); }
inline s32 CommandBuilding_HandleMessageD3(Word self, Word a1, Word a2) { return callVia<s32>(k3_006F4D10, game::exe::fn::other::BSP_CommandBuilding_HandleMessageD3, self, {a1, a2}); }
inline s32 NarrativeList_Append(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00734870, game::exe::fn::mission::appendNarrative, self, {a1, a2, a3}); }
inline u8 LandFort_HandleMessage(Word self, Word a1) { return callVia<u8>(k3_00744BE0, game::exe::fn::other::BSP_LandFort_HandleMessage, self, {a1}); }
inline s32 LandFort_Construct(Word self, Word a1) { return callVia<s32>(k3_00745940, game::exe::fn::other::BSP_LandFort_Construct, self, {a1}); }
inline s32 LandFort_FrameUpdate(Word self, Word a1) { return callVia<s32>(k3_00745BE0, game::exe::fn::app::BSP_LandFort_FrameUpdate, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline s32 Recon_EnsureSlot(Word self) { return callVia<s32>(k3_008053C0, game::exe::fn::entity::knowledgeOf, self); }
inline s32 FixedStepCallback_Register(Word self, Word a1) { return callVia<s32>(k3_00875A80, game::exe::fn::other::BSP_FixedStepCallback_Register, self, {a1}); }
inline s32 CommandBuildingPowerupBinding_Construct(Word self, Word a1) { return callVia<s32>(k3_008E35D0, game::exe::fn::camera::BSP_CommandBuildingPowerupBinding_Construct, self, {a1}); }
inline s32 SpawnSpec_SetField0C_Provisional(Word self, Word a1) { return callVia<s32>(k3_008EF7C0, game::exe::fn::other::BSP_SpawnSpec_SetField0C_Provisional, self, {a1}); }
inline SpawnSpec* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SpawnSpec*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 ScenePropertyBag_Clone(Word self) { return callVia<s32>(k3_008F41F0, game::exe::fn::scenePropertyBag::clone, self); }
inline s32 ScenePropertyBagRef_Construct(Word self, Word a1) { return callVia<s32>(k3_00922E20, game::exe::fn::bag::keep, self, {a1}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
inline s32 unit_clear_vector660(Word self) { return callVia<s32>(k3_0095D3C0, game::exe::fn::other::unit_clear_vector660_0095d3c0, self); }
inline s32 Unit_AttachFlagNode(Word self) { return callVia<s32>(k3_0095DE00, game::exe::fn::other::BSP_Unit_AttachFlagNode, self); }
inline Object_11* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Object_11*>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 WarningManager_ReportCapturePoint(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009781E0, game::exe::fn::other::BSP_WarningManager_ReportCapturePoint, self, {a1, a2, a3}); }
}
}
