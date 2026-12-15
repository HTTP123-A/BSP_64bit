#pragma once
#include "h52d1e0_types.h"

namespace game::h52d1e0 {
namespace exe {
inline void vswprintf(Word to, Word format, Word values) { call(0xBF96F6, 0, {to, format, values}); }
}
}
