// x87_copy.h - a float copied the way the exe copies it through the x87 (fld dword / fstp dword): the same bits, except
// that a signalling NaN comes out quiet.
#pragma once
#include "game.h"

namespace game {
inline float x87Copy(float v) {
    constexpr u32 kExponent = 0xFFu << 23, kFraction = (1u << 23) - 1, kQuiet = 1u << 22;
    u32 bits = std::bit_cast<u32>(v);
    if ((bits & kExponent) == kExponent && (bits & kFraction) != 0) bits |= kQuiet;
    return std::bit_cast<float>(bits);
}
}  // namespace game
