#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb57930_types.h"

namespace game::hb57930 {

namespace exe {
inline void ShaderStateDefinitionArray_Reserve(Word self, Word a1) { callVia<u32>(k3_00B57800, game::exe::fn::render::BSP_ShaderStateDefinitionArray_Reserve, self, {a1}); }
}
}
