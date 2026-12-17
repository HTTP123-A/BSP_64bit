#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h42d0d0_types.h"

namespace game::h42d0d0 {

namespace exe {
inline s32 Vector3f_Normalize(Word self, Word edx_) { return callRegistersVia<s32>(k3_00419510, game::exe::fn::other::BSP_Vector3f_Normalize, self, edx_); }
}
}
