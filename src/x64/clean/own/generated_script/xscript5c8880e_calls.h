// xscript5c8880e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript5c8880e_types.h"

namespace game::xscript5c8880e {
constexpr u32 kText_gratDate = game::exe::var::text::gratDate;   // "gratDate"
constexpr u32 kText_gratMsg = game::exe::var::text::gratMsg;   // "gratMsg"
constexpr u32 kText_groupName = game::exe::var::text::groupName;   // "groupName"
constexpr u32 kText_helpLine = game::exe::var::text::helpLine;   // "helpLine"
constexpr u32 kText_missions = game::exe::var::text::missions;   // "missions"
namespace exe {
inline s32 MissionTree_ReadMissionFromLua(Word self, Word a1) { return callVia<s32>(k3_005C6A70, game::exe::fn::script::BSP_MissionTree_ReadMissionFromLua, self, {a1}); }
inline s32 function_5C8170(Word a1, Word a2, Word a3) { return callVia<s32>(k3_005C8170, game::exe::fn::script::fn_5C8170, 0, {a1, a2, a3}); }
inline MissionRecord* function_5C8880(Word a1, Word a2, Word a3) { return callVia<MissionRecord*>(k3_005C8880, game::exe::fn::script::fn_5C8880, 0, {a1, a2, a3}); }
inline s32 MissionRecord_Construct_Provisional(Word self) { return callVia<s32>(k3_005C89B0, game::exe::fn::script::BSP_MissionRecord_Construct_Provisional, self); }
inline s32 MissionRecord_Destroy_Provisional(Word self) { return callVia<s32>(k3_005C8AE0, game::exe::fn::script::BSP_MissionRecord_Destroy_Provisional, self); }
inline Object_3* function_5C92F0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_3*>(k3_005C92F0, game::exe::fn::script::fn_5C92F0, self, {a1, a2, a3, a4, a5}); }
inline s32 MissionTree_PushBackMission(Word self, Word a1) { return callVia<s32>(k3_005C9E30, game::exe::fn::script::BSP_MissionTree_PushBackMission, self, {a1}); }
}
}
