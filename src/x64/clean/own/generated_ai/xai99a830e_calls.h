// xai99a830e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai99a830e_types.h"

namespace game::xai99a830e {
constexpr u32 kFunction_PilotBot_InitObserverNode = game::exe::fn::planes::BSP_PilotBot_InitObserverNode;
constexpr u32 kFunction_thunk_BSP_ObserverLink_DestroyBase = game::exe::fn::other::thunk_BSP_ObserverLink_DestroyBase_0099a010;
constexpr u32 kTable_PilotBot = game::exe::var::rdata::rdata_D1F32C;   // table of functions
constexpr u32 kTable_PilotBot_ = game::exe::var::rdata::rdata_D1F31C;   // table of functions
inline u16& g_E0B6CC = global<u16>(game::exe::var::planes::nextStep);
inline float& g_E0E2EC = global<float>(game::exe::var::data::data_E0E2EC);
inline u16& g_F876B8 = global<u16>(game::exe::var::pictureParity);
inline s32& g_F8A30C = global<s32>(game::exe::var::data::data_F8A30C);
namespace exe {
inline s32 PilotBot_Update(Word self, Word a1) { return callVia<s32>(k3_009998A0, game::exe::fn::planes::BSP_PilotBot_Update, self, {a1}); }
inline s32 PilotBot_RetireAllActiveTasks(Word self) { return callVia<s32>(k3_00999E40, game::exe::fn::planes::BSP_PilotBot_RetireAllActiveTasks, self); }
inline s32 PilotBot_DrainRetiredTasks(Word self) { return callVia<s32>(k3_00999EE0, game::exe::fn::planes::BSP_PilotBot_DrainRetiredTasks, self); }
inline s32 PilotBot_PrependActiveTask(Word self, Word a1) { return callVia<s32>(k3_00999F50, game::exe::fn::planes::BSP_PilotBot_PrependActiveTask, self, {a1}); }
inline s32 PilotBot_RetireLeadingTasks(Word self) { return callVia<s32>(k3_0099A0A0, game::exe::fn::planes::BSP_PilotBot_RetireLeadingTasks, self); }
inline s32 Bot_InstallCommandTask(Word self) { return callVia<s32>(k3_0099A170, game::exe::fn::planes::BSP_Bot_InstallCommandTask, self); }
inline s32 PilotBot_RetireFinishedTasks(Word self) { return callVia<s32>(k3_0099A4C0, game::exe::fn::planes::BSP_PilotBot_RetireFinishedTasks, self); }
inline s32 PilotBot_RetireTask(Word self, Word a1) { return callVia<s32>(k3_0099A660, game::exe::fn::planes::BSP_PilotBot_RetireTask, self, {a1}); }
inline s32 PilotBot_RetireTaskThunk(Word self, Word a1) { return callVia<s32>(k3_0099A870, game::exe::fn::planes::BSP_PilotBot_RetireTaskThunk, self, {a1}); }
inline s32 PilotPlan_SetObservedEndpoint(Word self, Word a1) { return callVia<s32>(k3_0099A9B0, game::exe::fn::planes::BSP_PilotPlan_SetObservedEndpoint, self, {a1}); }
inline s32 PilotPlan_CopyEndpoint(Word self, Word a1) { return callVia<s32>(k3_0099A9E0, game::exe::fn::planes::BSP_PilotPlan_CopyEndpoint, self, {a1}); }
inline s32 PilotBot_EvaluatePlanSlots(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0099BEE0, game::exe::fn::planes::BSP_PilotBot_EvaluatePlanSlots, self, {a1, a2, a3}); }
inline s32 PilotBot_RepairCommandBands(Word self, Word a1) { return callVia<s32>(k3_0099BF30, game::exe::fn::planes::BSP_PilotBot_RepairCommandBands, self, {a1}); }
inline s32 BotTaskLeaveAlone_Create(Word self, Word edx_) { return callRegistersVia<s32>(k3_009BBFC0, game::exe::fn::ai::BSP_BotTaskLeaveAlone_Create, self, edx_); }
inline s32 PilotBot_CreateTakeoffTask(Word self, Word edx_) { return callRegistersVia<s32>(k3_009CFF40, game::exe::fn::planes::BSP_PilotBot_CreateTakeoffTask, self, edx_); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline bool Plane_IsOnGround(Word self) { return callVia<bool>(k3_0042A7E0, game::exe::fn::planes::isOnGround, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline bool PilotBot_PartySlotAiControlled(Word self, Word a1) { return callVia<bool>(k3_006DEEC0, game::exe::fn::planes::BSP_PilotBot_PartySlotAiControlled, self, {a1}); }
inline s32 GunBot_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0072BBD0, game::exe::fn::weapons::BSP_GunBot_ConstructBase, self, {a1}); }
inline bool Plane_StateAdmitsAi(Word self) { return callVia<bool>(k3_0074E230, game::exe::fn::planes::BSP_Plane_StateAdmitsAi, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
inline s32 Plane_SetPilotCommandBlock(Word self, Word a1) { return callVia<s32>(k3_007B8C90, game::exe::fn::planes::BSP_Plane_SetPilotCommandBlock, self, {a1}); }
inline s32 Plane_ActuatorCExtend(Word self) { return callVia<s32>(k3_007B8DC0, game::exe::fn::models::BSP_Plane_ActuatorCExtend, self); }
inline bool Unit_CanDropOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9140, game::exe::fn::planes::canDrop, self, {a1}); }
inline s32 Plane_PublishSlotByteDF0(Word self, Word a1) { return callVia<s32>(k3_007BB150, game::exe::fn::planes::BSP_Plane_PublishSlotByteDF0, self, {a1}); }
inline s32 Unit_RequestOrdnanceRelease(Word self) { return callVia<s32>(k3_007BBBA0, game::exe::fn::planes::releaseOrdnance, self); }
inline PilotBot* PlaneNeighbours_InsertCollisionBands(Word self, Word a1) { return callVia<PilotBot*>(k3_007DF4F0, game::exe::fn::planes::BSP_PlaneNeighbours_InsertCollisionBands, self, {a1}); }
inline s32 PilotControl_SetAttackMode(Word self, Word a1) { return callVia<s32>(k3_007ED3F0, game::exe::fn::planes::BSP_PilotControl_SetAttackMode, self, {a1}); }
inline s32 PlaneSquadron_RefreshTravelSpeed(Word self) { return callVia<s32>(k3_007ED5D0, game::exe::fn::planes::BSP_PlaneSquadron_RefreshTravelSpeed, self); }
}
}
