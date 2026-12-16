// xscript5c8880e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript5c8880e_types.h"

namespace game::xscript5c8880e {
constexpr u32 kText_gratDate = 0xCF16CC;   // "gratDate"
constexpr u32 kText_gratMsg = 0xCF16D8;   // "gratMsg"
constexpr u32 kText_groupName = 0xCF16EC;   // "groupName"
constexpr u32 kText_helpLine = 0xCF16E0;   // "helpLine"
constexpr u32 kText_missions = 0xCF16C0;   // "missions"
namespace exe {
inline s32 MissionTree_ReadMissionFromLua(Word self, Word a1) { return call<s32>(0x5C6A70, self, {a1}); }
inline s32 function_5C8170(Word a1, Word a2, Word a3) { return callVia<s32>(k3_005C8170, 0x5C8170, 0, {a1, a2, a3}); }
inline MissionRecord* function_5C8880(Word a1, Word a2, Word a3) { return callVia<MissionRecord*>(k3_005C8880, 0x5C8880, 0, {a1, a2, a3}); }
inline s32 MissionRecord_Construct_Provisional(Word self) { return callVia<s32>(k3_005C89B0, 0x5C89B0, self); }
inline s32 MissionRecord_Destroy_Provisional(Word self) { return call<s32>(0x5C8AE0, self); }
inline Object_3* function_5C92F0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_3*>(k3_005C92F0, 0x5C92F0, self, {a1, a2, a3, a4, a5}); }
inline s32 MissionTree_PushBackMission(Word self, Word a1) { return call<s32>(0x5C9E30, self, {a1}); }
}
}
