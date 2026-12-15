#pragma once
#include "hb1e7f0_types.h"

namespace game::hb1e7f0 {

namespace exe {
inline void RenderQueueRows_Reserve(Word self, Word a1) { call(0xB1DB30, self, {a1}); }
}
}
