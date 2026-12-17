// xscript839640_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript839640_types.h"

namespace game::xscript839640 {
constexpr u32 kText_finished = game::exe::var::text::finished;   // "finished"
inline Entity& g_E08F68 = global<Entity>(game::exe::var::ai::moveOrder);
inline Entity& g_E08F80 = global<Entity>(game::exe::var::ai::followPath);
inline u8& g_E17BF2 = global<u8>(game::exe::var::ai::squadronsStayValue);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
inline Ref<MissionEvents>& g_F8A0C4 = global<Ref<MissionEvents>>(game::exe::var::missionEvents);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, self, {a1, a2, a3}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415550, game::exe::fn::other::BSP_Math_MaxFloatByRef, self, edx_); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Vec3* EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<Vec3*>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline Object_28* GameTuning_GetSingleton(Word self) { return callVia<Object_28*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline s32* CommandTarget_FromEntity(Word self, Word a1, Word a2) { return callVia<s32*>(k3_00465080, game::exe::fn::planes::targetOfUnit, self, {a1, a2}); }
inline EntityPose* CommandTarget_ResolveObject(Word self) { return callVia<EntityPose*>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline Vec3* OptionalVector3_GetOrDefault(Word self, Word a1) { return callVia<Vec3*>(k3_0059BD20, game::exe::fn::other::BSP_OptionalVector3_GetOrDefault, self, {a1}); }
inline s32 STL_Vector_Assign(Word self, Word a1) { return callVia<s32>(k3_00669CF0, game::exe::fn::other::STL_Vector_Assign_00669CF0, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline bool Entity_VKindIs1Or2(Word self) { return callVia<bool>(k3_006BC030, game::exe::fn::planes::isAttackOrder, self); }
inline EntityPose* WeaponDirector_FilledSlotCount(Word self) { return callVia<EntityPose*>(k3_0071BE60, game::exe::fn::planes::countOrders, self); }
inline EntityCommand* WeaponDirector_CommandPathCursor(Word self, Word a1) { return callVia<EntityCommand*>(k3_0071BFF0, game::exe::fn::planes::pathOfOrder, self, {a1}); }
inline s32 WeaponDirector_RaiseCommandStage(Word self, Word a1) { return callVia<s32>(k3_0071D810, game::exe::fn::weapons::BSP_WeaponDirector_RaiseCommandStage, self, {a1}); }
inline s32 WeaponDirector_SendClearCommands(Word self) { return callVia<s32>(k3_0071D880, game::exe::fn::planes::clearOrders, self); }
inline s32 WeaponDirector_RaiseOverrideStage(Word self, Word a1) { return callVia<s32>(k3_0071D9E0, game::exe::fn::planes::raiseStage, self, {a1}); }
inline EntityPose* WeaponDirector_IssueCommand(Word self, Word a1, Word a2) { return callVia<EntityPose*>(k3_0071ECF0, game::exe::fn::planes::issueOrder, self, {a1, a2}); }
inline bool Gun_FireIfReady(Word self) { return callVia<bool>(k3_00727E30, game::exe::fn::gun::fires, self); }
inline bool EntityCommand_PathCursorFollowStep(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<bool>(k3_007ADD70, game::exe::fn::path::follow, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 PlaneUnitInstance_Destruct(Word self) { return callVia<s32>(k3_007D03A0, game::exe::fn::planes::BSP_PlaneUnitInstance_Destruct, self); }
inline s32 Plane_ResolveReturnToBase(Word self, Word a1) { return callVia<s32>(k3_007F16D0, game::exe::fn::planes::findWayHome, self, {a1}); }
inline s32 SettingsRecord30_Assign(Word self, Word a1) { return callVia<s32>(k3_00839490, game::exe::fn::other::BSP_SettingsRecord30_Assign, self, {a1}); }
inline s32 STL_CopyShipyardSlots(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008473F0, game::exe::fn::ships::STL_CopyShipyardSlots_008473F0, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackwardShipyardSlots(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00847480, game::exe::fn::ships::STL_CopyBackwardShipyardSlots_00847480, 0, {a1, a2, a3}); }
inline u8 PartySlot_IsAiHeld(Word a1) { return call<u8>(game::exe::fn::entity::isComputerPlayer, 0, {a1}); }
inline s32 MissionEvents_ReportCommand(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00984300, game::exe::fn::missionScript::reportOrder, self, {a1, a2, a3, a4}); }
}
}
