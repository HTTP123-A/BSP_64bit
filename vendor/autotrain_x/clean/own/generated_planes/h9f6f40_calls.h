#pragma once
#include "h9f6f40_types.h"

namespace game::h9f6f40 {
namespace exe {
inline void vsnprintf(Word to, Word size, Word format, Word values) { call(0xBF7289, 0, {to, size, format, values}); }
}
}
