#pragma once
#include "hb05420_types.h"

namespace game::hb05420 {

namespace exe {
inline void ParticleRows_SortDescending(Word first, Word last, Word rows) { callRegisters(game::exe::fn::effects::BSP_ParticleRows_SortDescending, first, last, {rows}); }
}
}
