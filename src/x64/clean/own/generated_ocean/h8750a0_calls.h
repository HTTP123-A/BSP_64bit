#pragma once
#include "h8750a0_types.h"

namespace game::h8750a0 {

namespace exe {
inline void Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { callRegisters(0xB63D50, self, edx_); }
inline void EntityPose_RefreshWorld(Word self) { call(0x414DB0, self); }
}
}
