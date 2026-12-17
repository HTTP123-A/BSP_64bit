#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "bot_task_drop_kamikaze_update_cruise_profile_types.h"

namespace game::ai_bot_task_drop_kamikaze_update_cruise_profile {

namespace exe {
inline s32 BotTask_UpdateCruiseProfileBase(Word self) { return callVia<s32>(k3_0099B660, game::exe::fn::ai::BSP_BotTask_UpdateCruiseProfileBase, self); }
inline s32 BotTask_AbandonIfStale(Word self) { return callVia<s32>(k3_0099B740, game::exe::fn::ai::BSP_BotTask_AbandonIfStale, self); }
inline s32 BotApproachDropKamikaze_Update(Word self, Word a1) { return callVia<s32>(k3_009ADE00, game::exe::fn::other::BSP_BotApproachDropKamikaze_Update, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline Object_4* GameTuning_GetSingleton(Word self) { return callVia<Object_4*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline bool Unit_IsSquadronFlightLeader(Word self) { return callVia<bool>(k3_007B8AD0, game::exe::fn::plane::isLeader, self); }
}
}
