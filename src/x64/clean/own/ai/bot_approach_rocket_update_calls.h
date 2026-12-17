#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "bot_approach_rocket_update_types.h"

namespace game::ai_bot_approach_rocket_update {

namespace exe {
inline s32 BotApproachTargetRef_Update(Word self, Word a1) { return callVia<s32>(k3_009FADA0, game::exe::fn::ai::BSP_BotApproachTargetRef_Update, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline GameTuning* GameTuning_GetSingleton(Word self) { return callVia<GameTuning*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline bool PilotControl_AltLoadoutActive(Word self) { return callVia<bool>(k3_007B58D0, game::exe::fn::pilotControl::altLoadoutActive, self); }
inline s32 Unit_FindAimRocket(Word self, Word a1, Word a2) { return callVia<s32>(k3_007C1EB0, game::exe::fn::weapons::BSP_Unit_FindAimRocket, self, {a1, a2}); }
}
}
