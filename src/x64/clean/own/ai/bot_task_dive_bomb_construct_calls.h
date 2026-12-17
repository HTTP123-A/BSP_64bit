#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "bot_task_dive_bomb_construct_types.h"

namespace game::ai_bot_task_dive_bomb_construct {
namespace exe {
inline s32 BotTask_ConstructBase(Word self, Word a1, Word a2) { return callVia<s32>(k3_0099C6F0, game::exe::fn::ai::BSP_BotTask_ConstructBase, self, {a1, a2}); }
inline void BotTaskDiveBomb_ConstructApproachBlock(Word self, Word a1, Word a2) { callVia<void>(k3_009C73A0, game::exe::fn::weapons::BSP_BotTaskDiveBomb_ConstructApproachBlock, self, {a1, a2}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, game::exe::fn::ai::BSP_BotApproach_BindToTask, self, {a1}); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
}
}
