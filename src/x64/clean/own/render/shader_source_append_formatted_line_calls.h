#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "shader_source_append_formatted_line_types.h"

namespace game::render_shader_source_append_formatted_line {
namespace exe {
inline s32 vsprintf(Word a1, Word a2, Word list) { return call<s32>(game::exe::fn::other::fn_C03CEE, 0, {a1, a2, list}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
}
}
