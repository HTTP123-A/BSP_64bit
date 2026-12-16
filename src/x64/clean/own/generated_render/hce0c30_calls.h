#pragma once
#include "hce0c30_types.h"

namespace game::hce0c30 {
constexpr u32 kFunction_PooledString_ReleaseStorage = game::exe::fn::other::BSP_PooledString_ReleaseStorage_00b2abb0;
namespace exe {
inline void destroyArray(Word first, Word size, Word count, Word destructor) { call(game::exe::fn::other::fn_BF7C6E, 0, {first, size, count, destructor}); }
}
}
