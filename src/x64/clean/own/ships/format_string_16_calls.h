#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "format_string_16_types.h"

namespace game::ships_format_string_16 {
namespace exe {
inline void vsnprintf(Word to, Word size, Word format, Word values) { callVia<u32>(k3_00BF7289, game::exe::fn::other::fn_BF7289, 0, {to, size, format, values}); }
}
}
