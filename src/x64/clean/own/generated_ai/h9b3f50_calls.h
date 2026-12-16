#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9b3f50_types.h"

namespace game::h9b3f50 {
constexpr u32 kTable_BotTaskLand = 0xD1FFA0;   // table of functions
constexpr u32 kTable_BotTaskLand_ = 0xD1FF94;   // table of functions
constexpr u32 kTable_BotTaskLand__ = 0xD1FF90;   // table of functions
namespace exe {
inline s32 LandingApproach_Destroy(Word self) { return call<s32>(0x9B2C80, self); }
inline s32 AirOps_RetireLandingSquadronAllBlocks(Word self) { return callVia<s32>(k3_006C8800, 0x6C8800, self); }
inline s32 BotTask_DestructBase(Word self) { return callVia<s32>(k3_007B4030, 0x7B4030, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, 0x7B8AD0, self); }
}
}
