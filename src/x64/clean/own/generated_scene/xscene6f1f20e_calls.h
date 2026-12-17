// xscene6f1f20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene6f1f20e_types.h"

namespace game::xscene6f1f20e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_CommandBuilding = game::exe::vtable::CommandBuilding;   // table of functions
constexpr u32 kText_CaptureRange = game::exe::var::text::CaptureRange;   // "CaptureRange"
constexpr u32 kText_CaptureValue = game::exe::var::text::CaptureValue;   // "CaptureValue"
constexpr u32 kText_InferiorRange = game::exe::var::text::InferiorRange;   // "InferiorRange"
constexpr u32 kText_LandingPointRange = game::exe::var::text::LandingPointRange;   // "LandingPointRange"
constexpr u32 kText_LandingRange = game::exe::var::text::LandingRange;   // "LandingRange"
constexpr u32 kText_Level = game::exe::var::text::Level;   // "Level"
constexpr u32 kText_LevelUpSeconds = game::exe::var::text::LevelUpSeconds;   // "LevelUpSeconds"
constexpr u32 kText_MinShootingRange = game::exe::var::text::MinShootingRange;   // "MinShootingRange"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(game::exe::var::missionEvents);
namespace exe {
inline EntityPose* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<EntityPose*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline s32 HudWeaponGroupEntryB_Destruct(Word self) { return callVia<s32>(k3_00545600, game::exe::fn::weapons::BSP_HudWeaponGroupEntryB_Destruct, self); }
inline EntityPose* function_6AC220(Word self) { return callVia<EntityPose*>(k3_006AC220, game::exe::fn::ai::buildingPadOccupant, self); }
inline s32 BuildingPad_SetOccupant(Word self, Word a1) { return callVia<s32>(k3_006AC490, game::exe::fn::buildingPad::setOccupant, self, {a1}); }
inline s32 EntryList_RegisterWithManager21D0(Word self) { return callVia<s32>(k3_006AC4D0, game::exe::fn::other::BSP_EntryList_RegisterWithManager21D0, self); }
inline bool PointerArray_EraseValue(Word self, Word a1) { return callVia<bool>(k3_006F32B0, game::exe::fn::other::BSP_PointerArray_EraseValue_006f32b0, self, {a1}); }
inline s32 UnitInstance_AddDamageWithCriticalRoll(Word self, Word a1) { return callVia<s32>(k3_007470B0, game::exe::fn::other::BSP_UnitInstance_AddDamageWithCriticalRoll, self, {a1}); }
inline s32 LandFort_InitSceneAndCreateStaticBody(Word self) { return callVia<s32>(k3_007482B0, game::exe::fn::app::BSP_LandFort_InitSceneAndCreateStaticBody, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline s32 CommandBuildingPowerupBinding_InitFromProperties(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::camera::BSP_CommandBuildingPowerupBinding_InitFromProper, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline Object_5* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_5*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 WarningManager_ReportCaptureShip(Word self, Word a1, Word a2) { return callVia<s32>(k3_00977DA0, game::exe::fn::warningManager::reportCaptureShip, self, {a1, a2}); }
}
}
