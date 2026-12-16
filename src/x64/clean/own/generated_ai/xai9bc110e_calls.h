// xai9bc110e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9bc110e_types.h"

namespace game::xai9bc110e {
constexpr u32 kTable_BotApproachMoveOnPath = 0xD20838;   // table of functions
constexpr u32 kText_altOffset = 0xD20894;   // "altOffset"
constexpr u32 kText_leavealone = 0xD206C0;   // "leavealone"
constexpr u32 kText_travelAltOffset = 0xD20884;   // "travelAltOffset"
namespace exe {
inline s32 BotTask_Retire(Word self) { return callVia<s32>(k3_0099B690, 0x99B690, self); }
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, 0x9A1A90, self, {a1}); }
inline s32 BotTaskTightTurn_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009BB2F0, 0x9BB2F0, self, {a1, a2}); }
inline s32 BotTaskLeaveAlone_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009BB710, 0x9BB710, self, {a1, a2}); }
inline s32 BotTaskBarrelRoll_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009BB850, 0x9BB850, self, {a1, a2}); }
inline s32 BotTaskFlikFlak_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009BBA10, 0x9BBA10, self, {a1, a2}); }
inline s32 BotTaskSplitS_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009BBC00, 0x9BBC00, self, {a1, a2}); }
inline s32 BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9CE0, 0x9F9CE0, self, {a1, a2}); }
inline s32 PilotBot_CommandHeadingToPoint(Word self, Word a1) { return callVia<s32>(k3_009F9E40, 0x9F9E40, self, {a1}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FB800, 0x9FB800, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline Object_8* GameTuning_GetSingleton(Word self) { return call<Object_8*>(0x42E740, self); }
inline s32 std__operator(Word a1, Word a2, Word a3) { return call<s32>(0x4D0860, 0, {a1, a2, a3}); }
}
}
