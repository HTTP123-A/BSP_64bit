#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h811180_types.h"

namespace game::h811180 {

namespace exe {
inline void Geometry_NormalizeVectorWithFloor(Word self) { callVia<u32>(k3_0042B260, game::exe::fn::math::normalize, self); }
}
}
