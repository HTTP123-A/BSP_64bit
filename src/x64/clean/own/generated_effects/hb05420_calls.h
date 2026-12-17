#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb05420_types.h"

namespace game::hb05420 {

namespace exe {
inline void ParticleRows_SortDescending(Word first, Word last, Word rows) { callRegistersVia<u32>(k3_00B05420, game::exe::fn::effects::BSP_ParticleRows_SortDescending, first, last, {rows}); }
}
}
