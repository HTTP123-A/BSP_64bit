#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb1e7f0_types.h"

namespace game::hb1e7f0 {

namespace exe {
inline void RenderQueueRows_Reserve(Word self, Word a1) { callVia<u32>(k3_00B1DB30, 0xB1DB30, self, {a1}); }
}
}
