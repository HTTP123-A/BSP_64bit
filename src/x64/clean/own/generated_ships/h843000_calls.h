#pragma once
#include "h843000_types.h"

namespace game::h843000 {
namespace exe {
inline void vsnprintf(Word to, Word size, Word format, Word values) { call(game::exe::fn::other::fn_BF7289, 0, {to, size, format, values}); }
}
}
