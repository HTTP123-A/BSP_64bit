#pragma once
#include "h8750a0_types.h"

namespace game::h8750a0 {

namespace exe {
inline void Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { callRegisters(game::exe::fn::math::invertAffine, self, edx_); }
inline void EntityPose_RefreshWorld(Word self) { call(game::exe::fn::entity::refreshWorld, self); }
}
}
