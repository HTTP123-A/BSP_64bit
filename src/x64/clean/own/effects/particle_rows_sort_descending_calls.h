#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "particle_rows_sort_descending_types.h"

namespace game::effects_particle_rows_sort_descending {

namespace exe {
inline void ParticleRows_SortDescending(Word first, Word last, Word rows) { callRegistersVia<u32>(k3_00B05420, game::exe::fn::effects::BSP_ParticleRows_SortDescending, first, last, {rows}); }
}
}
