#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9c7710_types.h"

namespace game::h9c7710 {
constexpr u32 kTable_BotTaskDiveBomb = 0xD20E18;   // table of functions
constexpr u32 kTable_BotTaskDiveBomb_ = 0xD20E10;   // table of functions
constexpr u32 kTable_BotTaskDiveBomb__ = 0xD20E0C;   // table of functions
namespace exe {
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, 0x99C6F0, self, {a1, a2}); }
inline void BotTaskDiveBomb_ConstructApproachBlock(Word self, Word a1, Word a2) { call<void>(0x9C73A0, self, {a1, a2}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, 0x9F9980, self, {a1}); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, 0x7B8AD0, self); }
}
}
