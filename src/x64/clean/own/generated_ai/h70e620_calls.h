#pragma once
#include "h70e620_types.h"

namespace game::h70e620 {
constexpr u32 kText_dist = 0xCFD71C;   // "dist"
constexpr u32 kText_leader = 0xCFD760;   // "leader"
constexpr u32 kText_maxSpeed = 0xCFD74C;   // "maxSpeed"
constexpr u32 kText_relativePosition = 0xCFD724;   // "relativePosition"
constexpr u32 kText_shape = 0xCFD758;   // "shape"
constexpr u32 kText_type = 0xCE4AD0;   // "type"
constexpr u32 kText_unitID = 0xCFD738;   // "unitID"
constexpr u32 kText_unitList = 0xCFD740;   // "unitList"
constexpr u32 kText_x = 0xCEB488;   // "x"
constexpr u32 kText_z = 0xCFD718;   // "z"
namespace exe {
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
}
}
