// xai9c31b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9c31b0e_types.h"

namespace game::xai9c31b0e {
constexpr u32 kTable_BotTaskMoveTo = game::exe::var::rdata::rdata_D20B68;   // table of functions
constexpr u32 kTable_BotTaskMoveToForAttackMove = game::exe::var::rdata::rdata_D20BE0;   // table of functions
constexpr u32 kTable_BotTaskMoveToForAttackMove_ = game::exe::var::rdata::rdata_D20BD4;   // table of functions
constexpr u32 kTable_BotTaskMoveToForAttackMove__ = game::exe::var::rdata::rdata_D20BD0;   // table of functions
constexpr u32 kTable_BotTaskMoveTo_ = game::exe::var::rdata::rdata_D20B58;   // table of functions
constexpr u32 kTable_BotTaskMoveTo__ = game::exe::var::rdata::rdata_D20B54;   // table of functions
constexpr u32 kText_altOffset = game::exe::var::text::altOffset;   // "altOffset"
constexpr u32 kText_closingComplete = game::exe::var::text::closingComplete;   // "closingComplete"
constexpr u32 kText_closingTime = game::exe::var::text::closingTime;   // "closingTime"
constexpr u32 kText_targetentity = game::exe::var::text::targetentity;   // "targetentity"
constexpr u32 kText_targetpos = game::exe::var::text::targetpos;   // "targetpos"
constexpr u32 kText_updateTrgPosTimer = game::exe::var::text::updateTrgPosTimer;   // "_updateTrgPosTimer"
namespace exe {
inline s32 BotTask_ConstructBaseFromStream(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0099C8B0, game::exe::fn::ai::BSP_BotTask_ConstructBaseFromStream, self, {a1, a2, a3}); }
inline s32 BotTask_SaveBase(Word self, Word a1) { return callVia<s32>(k3_0099D060, game::exe::fn::ai::BSP_BotTask_SaveBase, self, {a1}); }
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, game::exe::fn::ai::BSP_BotTask_DescribeAvoidFlags, self, {a1}); }
inline s32 MoveToTarget_CreateFromCommand(Word self) { return callVia<s32>(k3_009BE310, game::exe::fn::ai::BSP_MoveToTarget_CreateFromCommand, self); }
inline float BotStateFollow_WaitValue(Word self) { return callFloatVia(k3_009BE3E0, game::exe::fn::shot::flightWait, self); }
inline s32 BotTaskMoveTo_ConstructApproachBlockFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2EF0, game::exe::fn::ai::BSP_BotTaskMoveTo_ConstructApproachBlockFromStre, self, {a1, a2}); }
inline s32 BotTaskMoveTo_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C3000, game::exe::fn::ai::BSP_BotTaskMoveTo_Construct, self, {a1, a2}); }
inline s32 BotApproachMoveTo_Save(Word self, Word a1) { return callVia<s32>(k3_009C33D0, game::exe::fn::other::BSP_BotApproachMoveTo_Save, self, {a1}); }
inline BotTaskMoveToForAttackMove* BotTaskMoveToForAttackMove_Construct(Word self, Word a1, Word a2) { return callVia<BotTaskMoveToForAttackMove*>(k3_009C3B10, game::exe::fn::ai::BSP_BotTaskMoveToForAttackMove_Construct, self, {a1, a2}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, game::exe::fn::ai::BSP_BotApproach_BindToTask, self, {a1}); }
inline s32 BotApproachTargetRef_SetAimError(Word self, Word a1) { return callVia<s32>(k3_009FA380, game::exe::fn::ai::BSP_BotApproachTargetRef_SetAimError, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 ArchiveWriterRef_Open(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD5010, game::exe::fn::files::BSP_ArchiveWriterRef_Open, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 TimeFreqPair_Write(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00410E00, game::exe::fn::other::BSP_TimeFreqPair_Write, self, {a1, a2, a3}); }
inline s32 BotStateRegistry_ReadCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411170, game::exe::fn::other::BSP_BotStateRegistry_ReadCurrent, self, {a1, a2}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, game::exe::fn::other::BSP_BotStateRegistry_NameOrUndefined, self, {a1}); }
inline s32 BotStateRegistry_WriteCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411450, game::exe::fn::other::BSP_BotStateRegistry_WriteCurrent, self, {a1, a2}); }
inline s32 CommandTarget_ResolveObject(Word self) { return callVia<s32>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 TargetDescriptor_ResolvePosition(Word self, Word a1) { return callVia<s32>(k3_006F7DD0, game::exe::fn::orderTarget::position, self, {a1}); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, game::exe::fn::director::currentOrder, self); }
inline CommandTarget* EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<CommandTarget*>(k3_0071EB60, game::exe::fn::planes::orderedTarget, self); }
inline s32 BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007B7E70, game::exe::fn::ai::BSP_BotTask_BuildDebugString, 0, {a1, a2, a3}); }
}
}
