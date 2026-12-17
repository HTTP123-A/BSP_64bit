#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "bot_task_land_destruct_body_types.h"

namespace game::ai_bot_task_land_destruct_body {
namespace exe {
inline s32 LandingApproach_Destroy(Word self) { return callVia<s32>(k3_009B2C80, game::exe::fn::planes::BSP_LandingApproach_Destroy, self); }
inline s32 AirOps_RetireLandingSquadronAllBlocks(Word self) { return callVia<s32>(k3_006C8800, game::exe::fn::planes::BSP_AirOps_RetireLandingSquadronAllBlocks, self); }
inline s32 BotTask_DestructBase(Word self) { return callVia<s32>(k3_007B4030, game::exe::fn::ai::BSP_BotTask_DestructBase_007b4030, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
}
}
