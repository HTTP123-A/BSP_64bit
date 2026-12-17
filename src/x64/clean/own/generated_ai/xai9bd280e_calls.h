// xai9bd280e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9bd280e_types.h"

namespace game::xai9bd280e {
constexpr u32 kTable_BotTaskMoveOnPath = game::exe::var::rdata::rdata_D20904;   // table of functions
constexpr u32 kTable_BotTaskMoveOnPath_ = game::exe::var::rdata::rdata_D20900;   // table of functions
constexpr u32 kText_altOffset = game::exe::var::text::altOffset;   // "altOffset"
constexpr u32 kText_travelAltOffset = game::exe::var::text::travelAltOffset;   // "travelAltOffset"
namespace exe {
inline s32 BotTask_ConstructBaseFromStream(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0099C8B0, game::exe::fn::ai::BSP_BotTask_ConstructBaseFromStream, self, {a1, a2, a3}); }
inline s32 BotTask_SaveBase(Word self, Word a1) { return callVia<s32>(k3_0099D060, game::exe::fn::ai::BSP_BotTask_SaveBase, self, {a1}); }
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, game::exe::fn::ai::BSP_BotTask_DescribeAvoidFlags, self, {a1}); }
inline s32 BotApproachMoveOnPath_ConstructWithStatesFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009BCD50, game::exe::fn::files::BSP_BotApproachMoveOnPath_ConstructWithStatesFro, self, {a1, a2}); }
inline s32 BotTaskMoveOnPath_Construct(Word self, Word a1) { return callVia<s32>(k3_009BCE50, game::exe::fn::ai::BSP_BotTaskMoveOnPath_Construct, self, {a1}); }
inline s32 BotApproachMoveOnPath_PathEntity(Word self) { return callVia<s32>(k3_009BD0B0, game::exe::fn::other::BSP_BotApproachMoveOnPath_PathEntity, self); }
inline s32 BotTaskMoveOnPath_StateRule(Word self, Word a1) { return callVia<s32>(k3_009BD150, game::exe::fn::ai::BSP_BotTaskMoveOnPath_StateRule, self, {a1}); }
inline s32 BotApproachMoveOnPath_SaveOffsets(Word self, Word a1) { return callVia<s32>(k3_009BD300, game::exe::fn::other::BSP_BotApproachMoveOnPath_SaveOffsets, self, {a1}); }
inline BotPathLegManager* BotPathLegManager_Get(Word self) { return callVia<BotPathLegManager*>(k3_009BD400, game::exe::fn::other::BSP_BotPathLegManager_Get, self); }
inline s32 BotApproachMoveOnPath_Update(Word self, Word a1) { return callVia<s32>(k3_009BD4D0, game::exe::fn::other::BSP_BotApproachMoveOnPath_Update, self, {a1}); }
inline BotTaskMoveOnPath* BotTaskMoveOnPath_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<BotTaskMoveOnPath*>(k3_009BDA30, game::exe::fn::ai::BSP_BotTaskMoveOnPath_ConstructFromStream, self, {a1, a2}); }
inline float BotStateFollow_WaitValue(Word self) { return callFloatVia(k3_009BE3E0, game::exe::fn::shot::flightWait, self); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, game::exe::fn::ai::BSP_BotApproach_BindToTask, self, {a1}); }
inline float BotPathLegManager_Altitude(Word self, Word a1, Word a2, Word a3) { return callFloatVia(k3_009FC260, game::exe::fn::other::BSP_BotPathLegManager_Altitude, self, {a1, a2, a3}); }
inline s32 BotApproach_RefreshPathLeg(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FD050, game::exe::fn::other::BSP_BotApproach_RefreshPathLeg, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 BotStateRegistry_ReadCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411170, game::exe::fn::other::BSP_BotStateRegistry_ReadCurrent, self, {a1, a2}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, game::exe::fn::other::BSP_BotStateRegistry_NameOrUndefined, self, {a1}); }
inline s32 BotStateRegistry_WriteCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411450, game::exe::fn::other::BSP_BotStateRegistry_WriteCurrent, self, {a1, a2}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 CommandTarget_ResolveObject(Word self) { return callVia<s32>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, game::exe::fn::director::currentOrder, self); }
inline PathCursor* WeaponDirector_CommandPathCursor(Word self, Word a1) { return callVia<PathCursor*>(k3_0071BFF0, game::exe::fn::planes::pathOfOrder, self, {a1}); }
inline CommandTarget* EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<CommandTarget*>(k3_0071EB60, game::exe::fn::planes::orderedTarget, self); }
inline PathCursor* PathCursor_FollowModeLastPoint(Word self, Word a1) { return callVia<PathCursor*>(k3_007B1350, game::exe::fn::path::lastPoint, self, {a1}); }
inline s32 BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007B7E70, game::exe::fn::ai::BSP_BotTask_BuildDebugString, 0, {a1, a2, a3}); }
}
}
