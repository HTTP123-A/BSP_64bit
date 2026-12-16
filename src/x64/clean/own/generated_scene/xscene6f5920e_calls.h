// xscene6f5920e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene6f5920e_types.h"

namespace game::xscene6f5920e {
constexpr u32 kTable_CommandBuilding = 0xCFB028;   // table of functions
constexpr u32 kTable_CommandBuilding_ = 0xCFB004;   // table of functions
constexpr u32 kTable_CommandBuilding__ = 0xCFAFF8;   // table of functions
constexpr u32 kTable_CommandBuilding___ = 0xCFAFE0;   // table of functions
constexpr u32 kTable_CommandBuilding____ = 0xCFAFDC;   // table of functions
constexpr u32 kTable_CommandBuilding_____ = 0xCFAFD4;   // table of functions
constexpr u32 kTable_CommandBuilding______ = 0xCFADBC;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kText_P2o = 0xCFADE4;   // "P2o"
constexpr u32 kText_PXo = 0xCFB00C;   // "PXo"
constexpr u32 kText_Scripts_datatables_messagemaps = 0xCFD2A8;   // "Scripts/datatables/messagemaps/"
constexpr u32 kText__0Xo = 0xCFB000;   // "0Xo"
constexpr u32 kText_lua = 0xCFD2C8;   // ".lua"
constexpr u32 kText_pXo = 0xCFAFD8;   // "pXo"
inline u8& g_E0C978 = global<u8>(0xE0C978);
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(0xE188A8);
inline Ref<GameplayModifiers>& g_F88C30 = global<Ref<GameplayModifiers>>(0xF88C30);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(0xF8A0C4);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline CommandBuilding* operator_new(Word a1) { return call<CommandBuilding*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline Object_9* Matrix_Copy4x4X87(Word self, Word a1) { return call<Object_9*>(0x4134F0, self, {a1}); }
inline Matrix* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Matrix*>(0x413920, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, 0x41CC80, self); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline Object_45* UnitList_EraseNode(Word self, Word a1) { return callVia<Object_45*>(k3_004837D0, 0x4837D0, self, {a1}); }
inline Object_33* MultiLobbyOptionRegistry_GetSingleton(Word self) { return call<Object_33*>(0x576B10, self); }
inline s32 function_5A0B80(Word self) { return call<s32>(0x5A0B80, self); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline CommandBuilding* function_6AC220(Word self) { return callVia<CommandBuilding*>(k3_006AC220, 0x6AC220, self); }
inline s32 BombFamily_DetachFromWorldLists(Word self) { return callVia<s32>(k3_006E29C0, 0x6E29C0, self); }
inline s32 PointerVector_Resize(Word self, Word a1) { return call<s32>(0x6F33A0, self, {a1}); }
inline s32 GarrisonVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006F4BA0, 0x6F4BA0, self, {a1}); }
inline Unit* CommandBuilding_Construct(Word self, Word a1) { return callVia<Unit*>(k3_006F5610, 0x6F5610, self, {a1}); }
inline s32 CommandBuilding_AdoptNearbyGarrison(Word self) { return call<s32>(0x6F5CC0, self); }
inline s32 ElevatorPlatform_CarryPlane(Word self) { return callVia<s32>(k3_006FC0D0, 0x6FC0D0, self); }
inline Object_47* DummyTarget_Construct(Word self, Word a1) { return callVia<Object_47*>(k3_00700A20, 0x700A20, self, {a1}); }
inline s32 LandFort_Destruct(Word self) { return callVia<s32>(k3_00745AA0, 0x745AA0, self); }
inline s32 LandFort_LoadSavedState(Word self) { return callVia<s32>(k3_00748CC0, 0x748CC0, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline s32 FixedStepCallback_Unregister(Word self) { return callVia<s32>(k3_00875AE0, 0x875AE0, self); }
inline float GameplayModifiers_ProductForUnit(Word self, Word a1, Word a2) { return callFloatVia(k3_008E6430, 0x8E6430, self, {a1, a2}); }
inline s32 CommandBuildingPowerupBinding_Destruct(Word self) { return callVia<s32>(k3_008E9A70, 0x8E9A70, self); }
inline s32 MissionScoring_CaptureAwards(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0090F860, 0x90F860, self, {a1, a2, a3}); }
inline s32 Unit_SetVehicleClass(Word self, Word a1) { return callVia<s32>(k3_009553D0, 0x9553D0, self, {a1}); }
inline s32 WarningManager_ReportCaptureShip(Word self, Word a1, Word a2) { return call<s32>(0x977DA0, self, {a1, a2}); }
}
}
