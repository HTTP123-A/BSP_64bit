#pragma once
#include "native_vertex_format_destroy_usage_tokens_types.h"

namespace game::render_native_vertex_format_destroy_usage_tokens {
namespace exe {
inline void destroyArray(Word first, Word size, Word count, Word destructor) { call(game::exe::fn::other::fn_BF7C6E, 0, {first, size, count, destructor}); }
}
}
