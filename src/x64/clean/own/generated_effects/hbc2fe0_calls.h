#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hbc2fe0_types.h"

namespace game::hbc2fe0 {

namespace exe {
inline float CloudPuff_GetSortKey(Word self) { return callFloatVia(k3_00BC7AA0, game::exe::fn::ocean::BSP_CloudPuff_GetSortKey, self); }
}
}
