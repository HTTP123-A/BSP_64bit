#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb580c0_types.h"

namespace game::hb580c0 {

namespace exe {
inline void ShaderConstantRows_Reserve(Word self, Word a1) { callVia<u32>(k3_00B576F0, game::exe::fn::render::BSP_ShaderConstantRows_Reserve, self, {a1}); }
}
}
