#pragma once
#include "hardware_vertex_layout_destroy_four_declaration_types.h"

namespace game::render_hardware_vertex_layout_destroy_four_declaration {
namespace exe {
inline void destroyArray(Word first, Word size, Word count, Word destructor) { call(game::exe::fn::other::fn_BF7C6E, 0, {first, size, count, destructor}); }
}
}
