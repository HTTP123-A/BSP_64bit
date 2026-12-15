#pragma once
#include "h9b3f50_types.h"

namespace game::h9b3f50 {
constexpr u32 kTable_BotTaskLand = 0xD1FFA0;   // table of functions
constexpr u32 kTable_BotTaskLand_ = 0xD1FF94;   // table of functions
constexpr u32 kTable_BotTaskLand__ = 0xD1FF90;   // table of functions
namespace exe {
inline s32 LandingApproach_Destroy(Word self) { return call<s32>(0x9B2C80, self); }
inline s32 AirOps_RetireLandingSquadronAllBlocks(Word self) { return call<s32>(0x6C8800, self); }
inline s32 BotTask_DestructBase(Word self) { return call<s32>(0x7B4030, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return call<bool>(0x7B8AD0, self); }
}
}
