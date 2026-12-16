#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ha4c800_types.h"

namespace game::ha4c800 {

namespace exe {
inline bool MovieDecoder_Open(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_00A4CA40, game::exe::fn::other::BSP_MovieDecoder_Open, self, {a1, a2, a3}); }
}
}
