#pragma once
#include "hb05420_types.h"

namespace game::hb05420 {

namespace exe {
inline void ParticleRows_SortDescending(Word first, Word last, Word rows) { callRegisters(0xB05420, first, last, {rows}); }
}
}
