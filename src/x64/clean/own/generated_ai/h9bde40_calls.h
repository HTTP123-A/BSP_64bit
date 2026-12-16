#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9bde40_types.h"

namespace game::h9bde40 {

namespace exe {
inline s32 Plane_ClearTurboByte(Word self) { return callVia<s32>(k3_007B8A90, game::exe::fn::planes::BSP_Plane_ClearTurboByte, self); }
}
}
