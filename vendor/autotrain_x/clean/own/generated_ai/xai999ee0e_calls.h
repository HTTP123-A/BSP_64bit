// xai999ee0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xai999ee0e_types.h"

namespace game::xai999ee0e {
constexpr u32 kFunction_thunk_BSP_ObserverLink_DestroyBase = 0x99A010;
constexpr u32 kTable_ObserverHandleDerived = 0xCE75CC;   // table of functions
constexpr u32 kTable_PilotBot = 0xD1F348;   // table of functions
constexpr u32 kTable_PilotBot_ = 0xD1F32C;   // table of functions
namespace exe {
inline s32 PilotBot_PrependActiveTask(Word self, Word a1) { return call<s32>(0x999F50, self, {a1}); }
inline s32 PilotBot_AppendActiveTask(Word self, Word a1) { return call<s32>(0x99A020, self, {a1}); }
inline s32 PilotBot_RetireLeadingTasks(Word self) { return call<s32>(0x99A0A0, self); }
inline s32 Bot_InstallCommandTask(Word self) { return call<s32>(0x99A170, self); }
inline s32 PilotBot_RetireFinishedTasks(Word self) { return call<s32>(0x99A4C0, self); }
inline s32 PilotBot_DestroyOwnedTaskStorage(Word self) { return call<s32>(0x99A720, self); }
inline Object_4* BotTask_MakeCloseToShip(Word self, Word edx_) { return callRegisters<Object_4*>(0x9A2F40, self, edx_); }
inline Object_4* BotTask_MakeDepthCharge(Word self, Word edx_) { return callRegisters<Object_4*>(0x9A6970, self, edx_); }
inline Object_4* BotTask_MakeDogfight(Word self, Word edx_) { return callRegisters<Object_4*>(0x9AB570, self, edx_); }
inline Object_4* BotTask_MakeDropKamikaze(Word self, Word edx_) { return callRegisters<Object_4*>(0x9AEBE0, self, edx_); }
inline Object_4* BotTask_MakeKamikaze(Word self, Word edx_) { return callRegisters<Object_4*>(0x9AF720, self, edx_); }
inline Object_4* BotTask_MakeLand(Word self, Word edx_) { return callRegisters<Object_4*>(0x9B41C0, self, edx_); }
inline Object_4* BotTask_MakeLevelBomb(Word self, Word edx_) { return callRegisters<Object_4*>(0x9B9030, self, edx_); }
inline Object_4* BotTask_MakeStop(Word self) { return call<Object_4*>(0x9BADB0, self); }
inline Object_4* BotTaskMoveOnPath_Create(Word self) { return call<Object_4*>(0x9BDBB0, self); }
inline Object_4* BotTask_MakeMoveTo(Word self, Word edx_) { return callRegisters<Object_4*>(0x9C3BE0, self, edx_); }
inline Object_4* BotTask_MakeMoveToForAttackMove(Word self, Word edx_) { return callRegisters<Object_4*>(0x9C3C40, self, edx_); }
inline Object_4* BotTask_MakeDiveBomb(Word self, Word edx_) { return callRegisters<Object_4*>(0x9C8C70, self, edx_); }
inline Object_4* BotTask_MakeRetreat(Word self) { return call<Object_4*>(0x9CA2B0, self); }
inline Object_4* BotTask_MakeStrafe(Word self, Word edx_) { return callRegisters<Object_4*>(0x9CD300, self, edx_); }
inline s32 PilotBot_CreateTakeoffTask(Word self, Word edx_) { return callRegisters<s32>(0x9CFF40, self, edx_); }
inline Object_4* BotTask_MakeTorpedo(Word self, Word edx_) { return callRegisters<Object_4*>(0x9D4E30, self, edx_); }
inline Object_6* operator_new(Word a1) { return call<Object_6*>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline Entity* CommandTarget_ResolveObject(Word self) { return call<Entity*>(0x521EA0, self); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline AirOps* AirOps_GetBlock(Word self, Word edx_) { return callRegisters<AirOps*>(0x6BCD20, self, edx_); }
inline bool AirOps_SquadronNotExcluded(Word self, Word a1) { return call<bool>(0x6C4790, self, {a1}); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return call<s32>(0x71BE40, self); }
inline CommandTarget* EntityCommand_ActiveTargetDescriptor(Word self) { return call<CommandTarget*>(0x71EB60, self); }
inline Object_4* BotTask_MakeRocket(Word self, Word edx_) { return callRegisters<Object_4*>(0x7B7FD0, self, edx_); }
inline s32 Unit_ChooseAttackCommand(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x7EEC50, self, {a1, a2, a3}); }
inline s32 Plane_ResolveReturnToBase(Word self, Word a1) { return call<s32>(0x7F16D0, self, {a1}); }
inline s32 TickSubnode_BaseCleanup(Word self) { return call<s32>(0x875B30, self); }
inline bool Entity_KindOrFakedKind(Word self, Word edx_) { return callRegisters<bool>(0x9229F0, self, edx_); }
}
}
