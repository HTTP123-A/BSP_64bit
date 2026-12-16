#pragma once
#include "h9af0a0_types.h"

namespace game::h9af0a0 {

namespace exe {
inline s32 BotApproachTargetRef_Update(Word self, Word a1) { return call<s32>(game::exe::fn::ai::BSP_BotApproachTargetRef_Update, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(game::exe::fn::entity::refreshWorld, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(game::exe::fn::math::length, self); }
}
}
