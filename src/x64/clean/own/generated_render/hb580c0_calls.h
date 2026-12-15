#pragma once
#include "hb580c0_types.h"

namespace game::hb580c0 {

namespace exe {
inline void ShaderConstantRows_Reserve(Word self, Word a1) { call(0xB576F0, self, {a1}); }
}
}
