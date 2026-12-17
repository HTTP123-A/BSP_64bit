#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "shader_constant_rows_resize_types.h"

namespace game::render_shader_constant_rows_resize {

namespace exe {
inline void ShaderConstantRows_Reserve(Word self, Word a1) { callVia<u32>(k3_00B576F0, game::exe::fn::render::BSP_ShaderConstantRows_Reserve, self, {a1}); }
}
}
