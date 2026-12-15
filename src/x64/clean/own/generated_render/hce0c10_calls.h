#pragma once
#include "hce0c10_types.h"

namespace game::hce0c10 {
constexpr u32 kFunction_PooledString_ReleaseStorage = 0xB2ABB0;
namespace exe {
inline void destroyArray(Word first, Word size, Word count, Word destructor) { call(0xBF7C6E, 0, {first, size, count, destructor}); }
}
}
