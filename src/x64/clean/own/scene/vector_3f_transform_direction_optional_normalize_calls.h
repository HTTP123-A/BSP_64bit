#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "vector_3f_transform_direction_optional_normalize_types.h"

namespace game::scene_vector_3f_transform_direction_optional_normalize {

namespace exe {
inline s32 Vector3f_Normalize(Word self, Word edx_) { return callRegistersVia<s32>(k3_00419510, game::exe::fn::other::BSP_Vector3f_Normalize, self, edx_); }
}
}
