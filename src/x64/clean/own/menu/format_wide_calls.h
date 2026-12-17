#pragma once
#include "format_wide_types.h"

namespace game::menu_format_wide {
namespace exe {
inline void vswprintf(Word to, Word format, Word values) { call(game::exe::fn::other::fn_BF96F6, 0, {to, format, values}); }
}
}
