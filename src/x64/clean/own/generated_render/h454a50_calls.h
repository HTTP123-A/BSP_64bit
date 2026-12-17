#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h454a50_types.h"

namespace game::h454a50 {

namespace exe {
inline float Random_UniformFloatRange(Word self, float low, float high) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {low, high}); }
}
}
