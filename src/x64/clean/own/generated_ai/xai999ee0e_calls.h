// xai999ee0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai999ee0e_types.h"

namespace game::xai999ee0e {
constexpr u32 kFunction_thunk_BSP_ObserverLink_DestroyBase = game::exe::fn::other::thunk_BSP_ObserverLink_DestroyBase_0099a010;
constexpr u32 kTable_ObserverHandleDerived = game::exe::vtable::EntityWatcherB;   // table of functions
constexpr u32 kTable_PilotBot = game::exe::var::rdata::rdata_D1F348;   // table of functions
constexpr u32 kTable_PilotBot_ = game::exe::var::rdata::rdata_D1F32C;   // table of functions
namespace exe {
inline s32 PilotBot_PrependActiveTask(Word self, Word a1) { return callVia<s32>(k3_00999F50, game::exe::fn::planes::BSP_PilotBot_PrependActiveTask, self, {a1}); }
inline s32 PilotBot_AppendActiveTask(Word self, Word a1) { return callVia<s32>(k3_0099A020, game::exe::fn::planes::BSP_PilotBot_AppendActiveTask, self, {a1}); }
inline s32 PilotBot_RetireLeadingTasks(Word self) { return callVia<s32>(k3_0099A0A0, game::exe::fn::planes::BSP_PilotBot_RetireLeadingTasks, self); }
inline s32 Bot_InstallCommandTask(Word self) { return callVia<s32>(k3_0099A170, game::exe::fn::planes::BSP_Bot_InstallCommandTask, self); }
inline s32 PilotBot_RetireFinishedTasks(Word self) { return callVia<s32>(k3_0099A4C0, game::exe::fn::planes::BSP_PilotBot_RetireFinishedTasks, self); }
inline s32 PilotBot_DestroyOwnedTaskStorage(Word self) { return callVia<s32>(k3_0099A720, game::exe::fn::planes::BSP_PilotBot_DestroyOwnedTaskStorage, self); }
inline Object_4* BotTask_MakeCloseToShip(Word self, Word edx_) { return callRegistersVia<Object_4*>(k3_009A2F40, game::exe::fn::ships::BSP_BotTask_MakeCloseToShip, self, edx_); }
inline Object_4* BotTask_MakeDepthCharge(Word self, Word edx_) { return callRegistersVia<Object_4*>(k3_009A6970, game::exe::fn::ai::BSP_BotTask_MakeDepthCharge, self, edx_); }
inline Object_4* BotTask_MakeDogfight(Word self, Word edx_) { return callRegistersVia<Object_4*>(k3_009AB570, game::exe::fn::ai::BSP_BotTask_MakeDogfight, self, edx_); }
inline Object_4* BotTask_MakeDropKamikaze(Word self, Word edx_) { return callRegistersVia<Object_4*>(k3_009AEBE0, game::exe::fn::ai::BSP_BotTask_MakeDropKamikaze, self, edx_); }
inline Object_4* BotTask_MakeKamikaze(Word self, Word edx_) { return callRegistersVia<Object_4*>(k3_009AF720, game::exe::fn::ai::BSP_BotTask_MakeKamikaze, self, edx_); }
inline Object_4* BotTask_MakeLand(Word self, Word edx_) { return callRegistersVia<Object_4*>(k3_009B41C0, game::exe::fn::ai::BSP_BotTask_MakeLand, self, edx_); }
inline Object_4* BotTask_MakeLevelBomb(Word self, Word edx_) { return callRegistersVia<Object_4*>(k3_009B9030, game::exe::fn::weapons::BSP_BotTask_MakeLevelBomb, self, edx_); }
inline Object_4* BotTask_MakeStop(Word self) { return callVia<Object_4*>(k3_009BADB0, game::exe::fn::ai::BSP_BotTask_MakeStop, self); }
inline Object_4* BotTaskMoveOnPath_Create(Word self) { return callVia<Object_4*>(k3_009BDBB0, game::exe::fn::ai::BSP_BotTaskMoveOnPath_Create, self); }
inline Object_4* BotTask_MakeMoveTo(Word self, Word edx_) { return callRegistersVia<Object_4*>(k3_009C3BE0, game::exe::fn::ai::BSP_BotTask_MakeMoveTo, self, edx_); }
inline Object_4* BotTask_MakeMoveToForAttackMove(Word self, Word edx_) { return callRegistersVia<Object_4*>(k3_009C3C40, game::exe::fn::ai::BSP_BotTask_MakeMoveToForAttackMove, self, edx_); }
inline Object_4* BotTask_MakeDiveBomb(Word self, Word edx_) { return callRegistersVia<Object_4*>(k3_009C8C70, game::exe::fn::weapons::BSP_BotTask_MakeDiveBomb, self, edx_); }
inline Object_4* BotTask_MakeRetreat(Word self) { return callVia<Object_4*>(k3_009CA2B0, game::exe::fn::ai::BSP_BotTask_MakeRetreat, self); }
inline Object_4* BotTask_MakeStrafe(Word self, Word edx_) { return callRegistersVia<Object_4*>(k3_009CD300, game::exe::fn::ai::BSP_BotTask_MakeStrafe, self, edx_); }
inline s32 PilotBot_CreateTakeoffTask(Word self, Word edx_) { return callRegistersVia<s32>(k3_009CFF40, game::exe::fn::planes::BSP_PilotBot_CreateTakeoffTask, self, edx_); }
inline Object_4* BotTask_MakeTorpedo(Word self, Word edx_) { return callRegistersVia<Object_4*>(k3_009D4E30, game::exe::fn::weapons::BSP_BotTask_MakeTorpedo, self, edx_); }
inline Object_6* operator_new(Word a1) { return call<Object_6*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline Entity* CommandTarget_ResolveObject(Word self) { return callVia<Entity*>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline AirOps* AirOps_GetBlock(Word self, Word edx_) { return callRegistersVia<AirOps*>(k3_006BCD20, game::exe::fn::planes::airBaseOf, self, edx_); }
inline bool AirOps_SquadronNotExcluded(Word self, Word a1) { return callVia<bool>(k3_006C4790, game::exe::fn::planes::notRefused, self, {a1}); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, game::exe::fn::director::currentOrder, self); }
inline CommandTarget* EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<CommandTarget*>(k3_0071EB60, game::exe::fn::planes::orderedTarget, self); }
inline Object_4* BotTask_MakeRocket(Word self, Word edx_) { return callRegistersVia<Object_4*>(k3_007B7FD0, game::exe::fn::weapons::BSP_BotTask_MakeRocket, self, edx_); }
inline s32 Unit_ChooseAttackCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007EEC50, game::exe::fn::planes::chooseAttack, self, {a1, a2, a3}); }
inline s32 Plane_ResolveReturnToBase(Word self, Word a1) { return callVia<s32>(k3_007F16D0, game::exe::fn::planes::findWayHome, self, {a1}); }
inline s32 TickSubnode_BaseCleanup(Word self) { return callVia<s32>(k3_00875B30, game::exe::fn::other::BSP_TickSubnode_BaseCleanup, self); }
inline bool Entity_KindOrFakedKind(Word self, Word edx_) { return callRegistersVia<bool>(k3_009229F0, game::exe::fn::entity::kindOrFakedKind, self, edx_); }
}
}
