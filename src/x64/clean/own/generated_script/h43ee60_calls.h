#pragma once
#include "h43ee60_types.h"

namespace game::h43ee60 {
namespace exe {
inline void vsnprintf(Word to, Word size, Word format, Word values) { call(game::exe::fn::other::fn_BF7289, 0, {to, size, format, values}); }
}
}
