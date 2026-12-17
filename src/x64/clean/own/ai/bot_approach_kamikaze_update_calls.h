#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "bot_approach_kamikaze_update_types.h"

namespace game::ai_bot_approach_kamikaze_update {

namespace exe {
inline s32 BotApproachTargetRef_Update(Word self, Word a1) { return callVia<s32>(k3_009FADA0, game::exe::fn::ai::BSP_BotApproachTargetRef_Update, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloatVia(k3_0042B2F0, game::exe::fn::math::length, self); }
}
}
