#pragma once
#include "h9a80e0_types.h"

namespace game::h9a80e0 {

namespace exe {
inline s32 BotStateDogfightAvoid_CommonTick(Word self, Word a1) { return call<s32>(0x9A7A50, self, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
}
}
