// xai9c31b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9c31b0e_types.h"

namespace game::xai9c31b0e {
constexpr u32 kTable_BotTaskMoveTo = 0xD20B68;   // table of functions
constexpr u32 kTable_BotTaskMoveToForAttackMove = 0xD20BE0;   // table of functions
constexpr u32 kTable_BotTaskMoveToForAttackMove_ = 0xD20BD4;   // table of functions
constexpr u32 kTable_BotTaskMoveToForAttackMove__ = 0xD20BD0;   // table of functions
constexpr u32 kTable_BotTaskMoveTo_ = 0xD20B58;   // table of functions
constexpr u32 kTable_BotTaskMoveTo__ = 0xD20B54;   // table of functions
constexpr u32 kText_altOffset = 0xD20894;   // "altOffset"
constexpr u32 kText_closingComplete = 0xD20A54;   // "closingComplete"
constexpr u32 kText_closingTime = 0xD20A34;   // "closingTime"
constexpr u32 kText_targetentity = 0xD04F30;   // "targetentity"
constexpr u32 kText_targetpos = 0xD20A28;   // "targetpos"
constexpr u32 kText_updateTrgPosTimer = 0xD20A40;   // "_updateTrgPosTimer"
namespace exe {
inline s32 BotTask_ConstructBaseFromStream(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0099C8B0, 0x99C8B0, self, {a1, a2, a3}); }
inline s32 BotTask_SaveBase(Word self, Word a1) { return callVia<s32>(k3_0099D060, 0x99D060, self, {a1}); }
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, 0x9A1A90, self, {a1}); }
inline s32 MoveToTarget_CreateFromCommand(Word self) { return callVia<s32>(k3_009BE310, 0x9BE310, self); }
inline float BotStateFollow_WaitValue(Word self) { return callFloatVia(k3_009BE3E0, 0x9BE3E0, self); }
inline s32 BotTaskMoveTo_ConstructApproachBlockFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C2EF0, 0x9C2EF0, self, {a1, a2}); }
inline s32 BotTaskMoveTo_Construct(Word self, Word a1, Word a2) { return call<s32>(0x9C3000, self, {a1, a2}); }
inline s32 BotApproachMoveTo_Save(Word self, Word a1) { return callVia<s32>(k3_009C33D0, 0x9C33D0, self, {a1}); }
inline BotTaskMoveToForAttackMove* BotTaskMoveToForAttackMove_Construct(Word self, Word a1, Word a2) { return callVia<BotTaskMoveToForAttackMove*>(k3_009C3B10, 0x9C3B10, self, {a1, a2}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, 0x9F9980, self, {a1}); }
inline s32 BotApproachTargetRef_SetAimError(Word self, Word a1) { return callVia<s32>(k3_009FA380, 0x9FA380, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 ArchiveWriterRef_Open(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD5010, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 TimeFreqPair_Write(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00410E00, 0x410E00, self, {a1, a2, a3}); }
inline s32 BotStateRegistry_ReadCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411170, 0x411170, self, {a1, a2}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, 0x411430, self, {a1}); }
inline s32 BotStateRegistry_WriteCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411450, 0x411450, self, {a1, a2}); }
inline s32 CommandTarget_ResolveObject(Word self) { return callVia<s32>(k3_00521EA0, 0x521EA0, self); }
inline s32 TargetDescriptor_ResolvePosition(Word self, Word a1) { return call<s32>(0x6F7DD0, self, {a1}); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, 0x71BE40, self); }
inline CommandTarget* EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<CommandTarget*>(k3_0071EB60, 0x71EB60, self); }
inline s32 BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return call<s32>(0x7B7E70, 0, {a1, a2, a3}); }
}
}
