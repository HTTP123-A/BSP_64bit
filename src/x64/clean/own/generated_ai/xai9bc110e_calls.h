// xai9bc110e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9bc110e_types.h"

namespace game::xai9bc110e {
constexpr u32 kTable_BotApproachMoveOnPath = game::exe::var::rdata::rdata_D20838;   // table of functions
constexpr u32 kText_altOffset = game::exe::var::text::altOffset;   // "altOffset"
constexpr u32 kText_leavealone = game::exe::var::text::leavealone;   // "leavealone"
constexpr u32 kText_travelAltOffset = game::exe::var::text::travelAltOffset;   // "travelAltOffset"
namespace exe {
inline s32 BotTask_Retire(Word self) { return callVia<s32>(k3_0099B690, game::exe::fn::ai::BSP_BotTask_Retire, self); }
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, game::exe::fn::ai::BSP_BotTask_DescribeAvoidFlags, self, {a1}); }
inline s32 BotTaskTightTurn_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009BB2F0, game::exe::fn::ai::BSP_BotTaskTightTurn_ConstructFromStream, self, {a1, a2}); }
inline s32 BotTaskLeaveAlone_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009BB710, game::exe::fn::ai::BSP_BotTaskLeaveAlone_ConstructFromStream, self, {a1, a2}); }
inline s32 BotTaskBarrelRoll_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009BB850, game::exe::fn::ai::BSP_BotTaskBarrelRoll_ConstructFromStream, self, {a1, a2}); }
inline s32 BotTaskFlikFlak_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009BBA10, game::exe::fn::weapons::BSP_BotTaskFlikFlak_ConstructFromStream, self, {a1, a2}); }
inline s32 BotTaskSplitS_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009BBC00, game::exe::fn::ai::BSP_BotTaskSplitS_ConstructFromStream, self, {a1, a2}); }
inline s32 BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9CE0, game::exe::fn::other::BSP_BotApproach_ConstructSpeedReference, self, {a1, a2}); }
inline s32 PilotBot_CommandHeadingToPoint(Word self, Word a1) { return callVia<s32>(k3_009F9E40, game::exe::fn::planes::BSP_PilotBot_CommandHeadingToPoint, self, {a1}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FB800, game::exe::fn::planes::BSP_PilotBot_CommandPitchFromAltitude, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline Object_8* GameTuning_GetSingleton(Word self) { return callVia<Object_8*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline s32 std__operator(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004D0860, game::exe::fn::shared::std_operator, 0, {a1, a2, a3}); }
}
}
