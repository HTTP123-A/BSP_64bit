#pragma once
#include "hb57930_types.h"

namespace game::hb57930 {

namespace exe {
inline void ShaderStateDefinitionArray_Reserve(Word self, Word a1) { call(0xB57800, self, {a1}); }
}
}
