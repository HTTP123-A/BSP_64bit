#pragma once
#include "h9cb780_types.h"

namespace game::h9cb780 {

namespace exe {
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(game::exe::fn::random::between, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(game::exe::fn::entity::refreshWorld, self); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(game::exe::fn::math::turnBetween, 0, {a1, a2}); }
}
}
