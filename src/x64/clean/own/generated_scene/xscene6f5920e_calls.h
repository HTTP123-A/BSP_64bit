// xscene6f5920e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene6f5920e_types.h"

namespace game::xscene6f5920e {
constexpr u32 kTable_CommandBuilding = game::exe::var::rdata::rdata_CFB028;   // table of functions
constexpr u32 kTable_CommandBuilding_ = game::exe::var::rdata::rdata_CFB004;   // table of functions
constexpr u32 kTable_CommandBuilding__ = game::exe::var::rdata::rdata_CFAFF8;   // table of functions
constexpr u32 kTable_CommandBuilding___ = game::exe::var::rdata::rdata_CFAFE0;   // table of functions
constexpr u32 kTable_CommandBuilding____ = game::exe::var::rdata::rdata_CFAFDC;   // table of functions
constexpr u32 kTable_CommandBuilding_____ = game::exe::var::rdata::rdata_CFAFD4;   // table of functions
constexpr u32 kTable_CommandBuilding______ = game::exe::vtable::CommandBuilding;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kText_P2o = game::exe::var::text::P2o;   // "P2o"
constexpr u32 kText_PXo = game::exe::var::text::PXo;   // "PXo"
constexpr u32 kText_Scripts_datatables_messagemaps = game::exe::var::text::Scripts_datatables_messagemaps;   // "Scripts/datatables/messagemaps/"
constexpr u32 kText__0Xo = game::exe::var::text::n0Xo;   // "0Xo"
constexpr u32 kText_lua = game::exe::var::text::lua;   // ".lua"
constexpr u32 kText_pXo = game::exe::var::text::pXo;   // "pXo"
inline u8& g_E0C978 = global<u8>(game::exe::var::modifiersOn);
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(game::exe::var::theGame);
inline Ref<GameplayModifiers>& g_F88C30 = global<Ref<GameplayModifiers>>(game::exe::var::modifiers);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(game::exe::var::missionEvents);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline CommandBuilding* operator_new(Word a1) { return call<CommandBuilding*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline Object_9* Matrix_Copy4x4X87(Word self, Word a1) { return callVia<Object_9*>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Matrix*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline Object_45* UnitList_EraseNode(Word self, Word a1) { return callVia<Object_45*>(k3_004837D0, game::exe::fn::list::erase, self, {a1}); }
inline Object_33* MultiLobbyOptionRegistry_GetSingleton(Word self) { return callVia<Object_33*>(k3_00576B10, game::exe::fn::network::BSP_MultiLobbyOptionRegistry_GetSingleton, self); }
inline s32 function_5A0B80(Word self) { return callVia<s32>(k3_005A0B80, game::exe::fn::other::fn_5A0B80, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline CommandBuilding* function_6AC220(Word self) { return callVia<CommandBuilding*>(k3_006AC220, game::exe::fn::ai::buildingPadOccupant, self); }
inline s32 BombFamily_DetachFromWorldLists(Word self) { return callVia<s32>(k3_006E29C0, game::exe::fn::ordnance::leaves, self); }
inline s32 PointerVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006F33A0, game::exe::fn::other::BSP_PointerVector_Resize_006f33a0, self, {a1}); }
inline s32 GarrisonVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006F4BA0, game::exe::fn::garrisonVector::resize, self, {a1}); }
inline Unit* CommandBuilding_Construct(Word self, Word a1) { return callVia<Unit*>(k3_006F5610, game::exe::fn::other::BSP_CommandBuilding_Construct, self, {a1}); }
inline s32 CommandBuilding_AdoptNearbyGarrison(Word self) { return callVia<s32>(k3_006F5CC0, game::exe::fn::other::BSP_CommandBuilding_AdoptNearbyGarrison, self); }
inline s32 ElevatorPlatform_CarryPlane(Word self) { return callVia<s32>(k3_006FC0D0, game::exe::fn::ship::carryPlane, self); }
inline Object_47* DummyTarget_Construct(Word self, Word a1) { return callVia<Object_47*>(k3_00700A20, game::exe::fn::ai::BSP_DummyTarget_Construct, self, {a1}); }
inline s32 LandFort_Destruct(Word self) { return callVia<s32>(k3_00745AA0, game::exe::fn::other::BSP_LandFort_Destruct, self); }
inline s32 LandFort_LoadSavedState(Word self) { return callVia<s32>(k3_00748CC0, game::exe::fn::other::BSP_LandFort_LoadSavedState, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline s32 FixedStepCallback_Unregister(Word self) { return callVia<s32>(k3_00875AE0, game::exe::fn::other::BSP_FixedStepCallback_Unregister, self); }
inline float GameplayModifiers_ProductForUnit(Word self, Word a1, Word a2) { return callFloatVia(k3_008E6430, game::exe::fn::sea::modifierProduct, self, {a1, a2}); }
inline s32 CommandBuildingPowerupBinding_Destruct(Word self) { return callVia<s32>(k3_008E9A70, game::exe::fn::camera::BSP_CommandBuildingPowerupBinding_Destruct, self); }
inline s32 MissionScoring_CaptureAwards(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0090F860, game::exe::fn::script::BSP_MissionScoring_CaptureAwards, self, {a1, a2, a3}); }
inline s32 Unit_SetVehicleClass(Word self, Word a1) { return callVia<s32>(k3_009553D0, game::exe::fn::unit::setVehicleClass, self, {a1}); }
inline s32 WarningManager_ReportCaptureShip(Word self, Word a1, Word a2) { return callVia<s32>(k3_00977DA0, game::exe::fn::warningManager::reportCaptureShip, self, {a1, a2}); }
}
}
