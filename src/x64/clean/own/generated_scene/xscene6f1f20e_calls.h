// xscene6f1f20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene6f1f20e_types.h"

namespace game::xscene6f1f20e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_CommandBuilding = 0xCFADBC;   // table of functions
constexpr u32 kText_CaptureRange = 0xCFAE50;   // "CaptureRange"
constexpr u32 kText_CaptureValue = 0xCFAE40;   // "CaptureValue"
constexpr u32 kText_InferiorRange = 0xCFAE20;   // "InferiorRange"
constexpr u32 kText_LandingPointRange = 0xCFAE0C;   // "LandingPointRange"
constexpr u32 kText_LandingRange = 0xCFAE30;   // "LandingRange"
constexpr u32 kText_Level = 0xCFAE70;   // "Level"
constexpr u32 kText_LevelUpSeconds = 0xCFAE60;   // "LevelUpSeconds"
constexpr u32 kText_MinShootingRange = 0xCFADF8;   // "MinShootingRange"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(0xF8A0C4);
namespace exe {
inline EntityPose* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<EntityPose*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, 0x4BCA50, self); }
inline s32 HudWeaponGroupEntryB_Destruct(Word self) { return call<s32>(0x545600, self); }
inline EntityPose* function_6AC220(Word self) { return callVia<EntityPose*>(k3_006AC220, 0x6AC220, self); }
inline s32 BuildingPad_SetOccupant(Word self, Word a1) { return callVia<s32>(k3_006AC490, 0x6AC490, self, {a1}); }
inline s32 EntryList_RegisterWithManager21D0(Word self) { return callVia<s32>(k3_006AC4D0, 0x6AC4D0, self); }
inline bool PointerArray_EraseValue(Word self, Word a1) { return callVia<bool>(k3_006F32B0, 0x6F32B0, self, {a1}); }
inline s32 UnitInstance_AddDamageWithCriticalRoll(Word self, Word a1) { return call<s32>(0x7470B0, self, {a1}); }
inline s32 LandFort_InitSceneAndCreateStaticBody(Word self) { return call<s32>(0x7482B0, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline s32 CommandBuildingPowerupBinding_InitFromProperties(Word self, Word ebx_, Word a1) { return callWith<s32>(0x8ED720, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline Object_5* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_5*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 WarningManager_ReportCaptureShip(Word self, Word a1, Word a2) { return call<s32>(0x977DA0, self, {a1, a2}); }
}
}
