#pragma once
#include "h884240_types.h"

namespace game::h884240 {
namespace exe {
inline void vsnprintf(Word to, Word size, Word format, Word values) { call(0xBF7289, 0, {to, size, format, values}); }
}
}
