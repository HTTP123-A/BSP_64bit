#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h8750a0_types.h"

namespace game::h8750a0 {

namespace exe {
inline void Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { callRegistersVia<u32>(k3_00B63D50, game::exe::fn::math::invertAffine, self, edx_); }
inline void EntityPose_RefreshWorld(Word self) { callVia<u32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
}
}
