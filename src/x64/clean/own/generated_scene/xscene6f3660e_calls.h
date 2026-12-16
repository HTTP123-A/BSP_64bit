// xscene6f3660e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene6f3660e_types.h"

namespace game::xscene6f3660e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_CommandBuilding = 0xCFB028;   // table of functions
constexpr u32 kTable_CommandBuilding_ = 0xCFB004;   // table of functions
constexpr u32 kTable_CommandBuilding__ = 0xCFAFF8;   // table of functions
constexpr u32 kTable_CommandBuilding___ = 0xCFAFE0;   // table of functions
constexpr u32 kTable_CommandBuilding____ = 0xCFAFDC;   // table of functions
constexpr u32 kTable_CommandBuilding_____ = 0xCFAFD4;   // table of functions
constexpr u32 kTable_GarrisonVector = 0xCEDD88;   // table of functions
constexpr u32 kTable_HudWeaponGroupArray = 0xCEDDA0;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kText_InferiorFailure = 0xCF0B74;   // "InferiorFailure"
constexpr u32 kText_PXo = 0xCFB00C;   // "PXo"
constexpr u32 kText_Party = 0xCE5804;   // "Party"
constexpr u32 kText_Skill = 0xCF8838;   // "Skill"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
constexpr u32 kText__02o = 0xCFADD0;   // "02o"
constexpr u32 kText__0Xo = 0xCFB000;   // "0Xo"
constexpr u32 kText_globals_cbcaptured_we = 0xCFAF60;   // "globals.cbcaptured_we"
constexpr u32 kText_globals_cbcaptured_you = 0xCFAF78;   // "globals.cbcaptured_you"
constexpr u32 kText_globals_cblost_we = 0xCFAFAC;   // "globals.cblost_we"
constexpr u32 kText_globals_cblost_you = 0xCFAFC0;   // "globals.cblost_you"
constexpr u32 kText_globals_cbneutralized_we = 0xCFAF90;   // "globals.cbneutralized_we"
constexpr u32 kText_pXo = 0xCFAFD8;   // "pXo"
inline Ref<Object_13>& g_E188A8 = global<Ref<Object_13>>(0xE188A8);
inline Ref<FrontEndManager>& g_E198C4 = global<Ref<FrontEndManager>>(0xE198C4);
inline float& g_F874B8 = global<float>(0xF874B8);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(0xF8A0C4);
namespace exe {
inline Object_18* CriticalSection_Create() { return callVia<Object_18*>(k3_00BD1860, 0xBD1860, 0); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_27* AvoidZoneManager_PushOutForLayer(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_27*>(k3_00417E60, 0x417E60, self, {a1, a2, a3, a4}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline AvoidZoneManager* AvoidZoneManager_GetSingleton(Word self) { return call<AvoidZoneManager*>(0x4218E0, self); }
inline bool Manager21D0_IsEntryActiveAndSet(Word self, Word a1) { return callVia<bool>(k3_0048CBB0, 0x48CBB0, self, {a1}); }
inline Object_17* GameSingleton_00e19a64_GetOrCreate(Word self) { return call<Object_17*>(0x4C1D10, self); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, 0x4CC460, self, {a1, a2}); }
inline Object_13* DebugFeatureOwner_GetSingleton(Word self) { return call<Object_13*>(0x51F460, self); }
inline s32 EntityHandleTable_Resolve(Word self) { return call<s32>(0x521E30, self); }
inline s32 HudWeaponGroupScreen_RebindFirstUnit(Word self) { return call<s32>(0x549430, self); }
inline s32 LimboScreen_ShowConfigMessage(Word self) { return call<s32>(0x566050, self); }
inline s32 function_59FD60() { return call<s32>(0x59FD60, 0); }
inline s32 WarningManager_PostLossChatLine(Word self, Word a1, Word a2) { return call<s32>(0x5CF3D0, self, {a1, a2}); }
inline CommandBuilding* InGameHudRootScreen_GetSelectedListUnit(Word self) { return callVia<CommandBuilding*>(k3_00644A60, 0x644A60, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 CommandBuilding_HandleMessageD5(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006F29D0, 0x6F29D0, self, {a1, a2, a3}); }
inline s32 PointerVector_Reserve(Word self, Word a1) { return call<s32>(0x6F30D0, self, {a1}); }
inline s32 ObserverMember_SetTarget(Word self, Word a1) { return call<s32>(0x6F34F0, self, {a1}); }
inline s32 GarrisonEntry_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_006F35E0, 0x6F35E0, self, {a1}); }
inline s32 CommandBuilding_RespawnGarrison(Word self) { return call<s32>(0x6F3660, self); }
inline s32 CommandBuilding_RescaleGarrisonArmour(Word self, Word a1, Word a2) { return callVia<s32>(k3_006F38E0, 0x6F38E0, self, {a1, a2}); }
inline s32 GarrisonVector_Reserve(Word self, Word a1) { return call<s32>(0x6F3FE0, self, {a1}); }
inline s32 CommandBuilding_Repair(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x6F47F0, self, {a1, a2, a3}); }
inline s32 CommandBuilding_HandleMessageD3(Word self, Word a1, Word a2) { return call<s32>(0x6F4D10, self, {a1, a2}); }
inline s32 NarrativeList_Append(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00734870, 0x734870, self, {a1, a2, a3}); }
inline u8 LandFort_HandleMessage(Word self, Word a1) { return callVia<u8>(k3_00744BE0, 0x744BE0, self, {a1}); }
inline s32 LandFort_Construct(Word self, Word a1) { return callVia<s32>(k3_00745940, 0x745940, self, {a1}); }
inline s32 LandFort_FrameUpdate(Word self, Word a1) { return call<s32>(0x745BE0, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline s32 Recon_EnsureSlot(Word self) { return call<s32>(0x8053C0, self); }
inline s32 FixedStepCallback_Register(Word self, Word a1) { return callVia<s32>(k3_00875A80, 0x875A80, self, {a1}); }
inline s32 CommandBuildingPowerupBinding_Construct(Word self, Word a1) { return callVia<s32>(k3_008E35D0, 0x8E35D0, self, {a1}); }
inline s32 SpawnSpec_SetField0C_Provisional(Word self, Word a1) { return callVia<s32>(k3_008EF7C0, 0x8EF7C0, self, {a1}); }
inline SpawnSpec* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SpawnSpec*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 ScenePropertyBag_Clone(Word self) { return call<s32>(0x8F41F0, self); }
inline s32 ScenePropertyBagRef_Construct(Word self, Word a1) { return callVia<s32>(k3_00922E20, 0x922E20, self, {a1}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
inline s32 unit_clear_vector660(Word self) { return callVia<s32>(k3_0095D3C0, 0x95D3C0, self); }
inline s32 Unit_AttachFlagNode(Word self) { return call<s32>(0x95DE00, self); }
inline Object_11* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Object_11*>(0x964790, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 WarningManager_ReportCapturePoint(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x9781E0, self, {a1, a2, a3}); }
}
}
