#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "cloud_puff_compare_sort_key_descending_types.h"

namespace game::effects_cloud_puff_compare_sort_key_descending {

namespace exe {
inline float CloudPuff_GetSortKey(Word self) { return callFloatVia(k3_00BC7AA0, game::exe::fn::ocean::BSP_CloudPuff_GetSortKey, self); }
}
}
