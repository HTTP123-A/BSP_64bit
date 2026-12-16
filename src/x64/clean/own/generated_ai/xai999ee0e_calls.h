// xai999ee0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai999ee0e_types.h"

namespace game::xai999ee0e {
constexpr u32 kFunction_thunk_BSP_ObserverLink_DestroyBase = 0x99A010;
constexpr u32 kTable_ObserverHandleDerived = 0xCE75CC;   // table of functions
constexpr u32 kTable_PilotBot = 0xD1F348;   // table of functions
constexpr u32 kTable_PilotBot_ = 0xD1F32C;   // table of functions
namespace exe {
inline s32 PilotBot_PrependActiveTask(Word self, Word a1) { return call<s32>(0x999F50, self, {a1}); }
inline s32 PilotBot_AppendActiveTask(Word self, Word a1) { return callVia<s32>(k3_0099A020, 0x99A020, self, {a1}); }
inline s32 PilotBot_RetireLeadingTasks(Word self) { return callVia<s32>(k3_0099A0A0, 0x99A0A0, self); }
inline s32 Bot_InstallCommandTask(Word self) { return callVia<s32>(k3_0099A170, 0x99A170, self); }
inline s32 PilotBot_RetireFinishedTasks(Word self) { return callVia<s32>(k3_0099A4C0, 0x99A4C0, self); }
inline s32 PilotBot_DestroyOwnedTaskStorage(Word self) { return callVia<s32>(k3_0099A720, 0x99A720, self); }
inline Object_4* BotTask_MakeCloseToShip(Word self, Word edx_) { return callRegistersVia<Object_4*>(k3_009A2F40, 0x9A2F40, self, edx_); }
inline Object_4* BotTask_MakeDepthCharge(Word self, Word edx_) { return callRegistersVia<Object_4*>(k3_009A6970, 0x9A6970, self, edx_); }
inline Object_4* BotTask_MakeDogfight(Word self, Word edx_) { return callRegistersVia<Object_4*>(k3_009AB570, 0x9AB570, self, edx_); }
inline Object_4* BotTask_MakeDropKamikaze(Word self, Word edx_) { return callRegistersVia<Object_4*>(k3_009AEBE0, 0x9AEBE0, self, edx_); }
inline Object_4* BotTask_MakeKamikaze(Word self, Word edx_) { return callRegistersVia<Object_4*>(k3_009AF720, 0x9AF720, self, edx_); }
inline Object_4* BotTask_MakeLand(Word self, Word edx_) { return callRegistersVia<Object_4*>(k3_009B41C0, 0x9B41C0, self, edx_); }
inline Object_4* BotTask_MakeLevelBomb(Word self, Word edx_) { return callRegistersVia<Object_4*>(k3_009B9030, 0x9B9030, self, edx_); }
inline Object_4* BotTask_MakeStop(Word self) { return callVia<Object_4*>(k3_009BADB0, 0x9BADB0, self); }
inline Object_4* BotTaskMoveOnPath_Create(Word self) { return callVia<Object_4*>(k3_009BDBB0, 0x9BDBB0, self); }
inline Object_4* BotTask_MakeMoveTo(Word self, Word edx_) { return callRegisters<Object_4*>(0x9C3BE0, self, edx_); }
inline Object_4* BotTask_MakeMoveToForAttackMove(Word self, Word edx_) { return callRegistersVia<Object_4*>(k3_009C3C40, 0x9C3C40, self, edx_); }
inline Object_4* BotTask_MakeDiveBomb(Word self, Word edx_) { return callRegistersVia<Object_4*>(k3_009C8C70, 0x9C8C70, self, edx_); }
inline Object_4* BotTask_MakeRetreat(Word self) { return callVia<Object_4*>(k3_009CA2B0, 0x9CA2B0, self); }
inline Object_4* BotTask_MakeStrafe(Word self, Word edx_) { return callRegistersVia<Object_4*>(k3_009CD300, 0x9CD300, self, edx_); }
inline s32 PilotBot_CreateTakeoffTask(Word self, Word edx_) { return callRegisters<s32>(0x9CFF40, self, edx_); }
inline Object_4* BotTask_MakeTorpedo(Word self, Word edx_) { return callRegistersVia<Object_4*>(k3_009D4E30, 0x9D4E30, self, edx_); }
inline Object_6* operator_new(Word a1) { return call<Object_6*>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline Entity* CommandTarget_ResolveObject(Word self) { return callVia<Entity*>(k3_00521EA0, 0x521EA0, self); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline AirOps* AirOps_GetBlock(Word self, Word edx_) { return callRegistersVia<AirOps*>(k3_006BCD20, 0x6BCD20, self, edx_); }
inline bool AirOps_SquadronNotExcluded(Word self, Word a1) { return callVia<bool>(k3_006C4790, 0x6C4790, self, {a1}); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, 0x71BE40, self); }
inline CommandTarget* EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<CommandTarget*>(k3_0071EB60, 0x71EB60, self); }
inline Object_4* BotTask_MakeRocket(Word self, Word edx_) { return callRegisters<Object_4*>(0x7B7FD0, self, edx_); }
inline s32 Unit_ChooseAttackCommand(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x7EEC50, self, {a1, a2, a3}); }
inline s32 Plane_ResolveReturnToBase(Word self, Word a1) { return callVia<s32>(k3_007F16D0, 0x7F16D0, self, {a1}); }
inline s32 TickSubnode_BaseCleanup(Word self) { return callVia<s32>(k3_00875B30, 0x875B30, self); }
inline bool Entity_KindOrFakedKind(Word self, Word edx_) { return callRegistersVia<bool>(k3_009229F0, 0x9229F0, self, edx_); }
}
}
