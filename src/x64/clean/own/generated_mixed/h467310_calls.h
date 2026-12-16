#pragma once
#include "h467310_types.h"

namespace game::h467310 {
namespace exe {
inline void vsnprintf(Word to, Word size, Word format, Word values) { call(game::exe::fn::other::fn_BF7289, 0, {to, size, format, values}); }
}
}
