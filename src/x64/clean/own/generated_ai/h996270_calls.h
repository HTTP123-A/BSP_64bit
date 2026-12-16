#pragma once
#include "h996270_types.h"

namespace game::h996270 {

namespace exe {
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(game::exe::fn::entity::refreshWorld, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(game::exe::fn::math::turnBetween, 0, {a1, a2}); }
}
}
