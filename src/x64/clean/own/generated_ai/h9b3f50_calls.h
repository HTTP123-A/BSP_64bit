#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9b3f50_types.h"

namespace game::h9b3f50 {
constexpr u32 kTable_BotTaskLand = game::exe::var::rdata::rdata_D1FFA0;   // table of functions
constexpr u32 kTable_BotTaskLand_ = game::exe::var::rdata::rdata_D1FF94;   // table of functions
constexpr u32 kTable_BotTaskLand__ = game::exe::var::rdata::rdata_D1FF90;   // table of functions
namespace exe {
inline s32 LandingApproach_Destroy(Word self) { return callVia<s32>(k3_009B2C80, game::exe::fn::planes::BSP_LandingApproach_Destroy, self); }
inline s32 AirOps_RetireLandingSquadronAllBlocks(Word self) { return callVia<s32>(k3_006C8800, game::exe::fn::planes::BSP_AirOps_RetireLandingSquadronAllBlocks, self); }
inline s32 BotTask_DestructBase(Word self) { return callVia<s32>(k3_007B4030, game::exe::fn::ai::BSP_BotTask_DestructBase_007b4030, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
}
}
