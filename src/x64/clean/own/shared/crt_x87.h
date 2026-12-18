// crt_x87.h - the game's x87 math helpers that take their arguments on the FPU stack (the C runtime's _CIatan2, _CIsqrt).
//   crtAtan2(y, x)    the angle of the point (x, y), -pi .. pi
//   crtSqrt(v)        the square root
#pragma once
#include "game.h"

namespace game {
inline void pushFpu(double value) {
    Cpu& c = cpu();
    c.top = (c.top - 1) & 7;
    c.st[c.top & 7] = value;
}
inline float crtAtan2(float y, float x) {
    pushFpu(y);
    pushFpu(x);
    return callFloat(::game::exe::fn::libcrt::atan2, 0);
}
inline float crtSqrt(double value) {
    pushFpu(value);
    return callFloat(::game::exe::fn::libcrt::sqrt, 0);
}
}  // namespace game
