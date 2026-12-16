// xai9bd280e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9bd280e_types.h"

namespace game::xai9bd280e {
constexpr u32 kTable_BotTaskMoveOnPath = 0xD20904;   // table of functions
constexpr u32 kTable_BotTaskMoveOnPath_ = 0xD20900;   // table of functions
constexpr u32 kText_altOffset = 0xD20894;   // "altOffset"
constexpr u32 kText_travelAltOffset = 0xD20884;   // "travelAltOffset"
namespace exe {
inline s32 BotTask_ConstructBaseFromStream(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0099C8B0, 0x99C8B0, self, {a1, a2, a3}); }
inline s32 BotTask_SaveBase(Word self, Word a1) { return callVia<s32>(k3_0099D060, 0x99D060, self, {a1}); }
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, 0x9A1A90, self, {a1}); }
inline s32 BotApproachMoveOnPath_ConstructWithStatesFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009BCD50, 0x9BCD50, self, {a1, a2}); }
inline s32 BotTaskMoveOnPath_Construct(Word self, Word a1) { return callVia<s32>(k3_009BCE50, 0x9BCE50, self, {a1}); }
inline s32 BotApproachMoveOnPath_PathEntity(Word self) { return callVia<s32>(k3_009BD0B0, 0x9BD0B0, self); }
inline s32 BotTaskMoveOnPath_StateRule(Word self, Word a1) { return callVia<s32>(k3_009BD150, 0x9BD150, self, {a1}); }
inline s32 BotApproachMoveOnPath_SaveOffsets(Word self, Word a1) { return callVia<s32>(k3_009BD300, 0x9BD300, self, {a1}); }
inline BotPathLegManager* BotPathLegManager_Get(Word self) { return call<BotPathLegManager*>(0x9BD400, self); }
inline s32 BotApproachMoveOnPath_Update(Word self, Word a1) { return call<s32>(0x9BD4D0, self, {a1}); }
inline BotTaskMoveOnPath* BotTaskMoveOnPath_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<BotTaskMoveOnPath*>(k3_009BDA30, 0x9BDA30, self, {a1, a2}); }
inline float BotStateFollow_WaitValue(Word self) { return callFloatVia(k3_009BE3E0, 0x9BE3E0, self); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, 0x9F9980, self, {a1}); }
inline float BotPathLegManager_Altitude(Word self, Word a1, Word a2, Word a3) { return callFloatVia(k3_009FC260, 0x9FC260, self, {a1, a2, a3}); }
inline s32 BotApproach_RefreshPathLeg(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FD050, 0x9FD050, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 BotStateRegistry_ReadCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411170, 0x411170, self, {a1, a2}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, 0x411430, self, {a1}); }
inline s32 BotStateRegistry_WriteCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411450, 0x411450, self, {a1, a2}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, 0x414C60, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 CommandTarget_ResolveObject(Word self) { return callVia<s32>(k3_00521EA0, 0x521EA0, self); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, 0x71BE40, self); }
inline PathCursor* WeaponDirector_CommandPathCursor(Word self, Word a1) { return call<PathCursor*>(0x71BFF0, self, {a1}); }
inline CommandTarget* EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<CommandTarget*>(k3_0071EB60, 0x71EB60, self); }
inline PathCursor* PathCursor_FollowModeLastPoint(Word self, Word a1) { return callVia<PathCursor*>(k3_007B1350, 0x7B1350, self, {a1}); }
inline s32 BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return call<s32>(0x7B7E70, 0, {a1, a2, a3}); }
}
}
