// weapon_angles.h - angles of guns and turrets, radians in (-pi, pi] (stage 11 lane D). No game memory.
#pragma once
#include "weapon_numbers.h"

namespace weapon64 {

// any angle -> (-pi, pi]                                                            exe 0x605070 (also inline in 0x85ABA0, 0x85A8B0)
inline float wrap_angle(float angle) {
    float a = angle;
    if (!(a < kTwoPi && a > -kTwoPi)) a = static_cast<float>(std::fmod(static_cast<double>(a), static_cast<double>(kTwoPi)));   // inside one turn fmod changes nothing
    if (-kPi >= a) return a + kTwoPi;
    if (a > kPi) return a - kTwoPi;
    return a;
}

namespace detail {
inline float turn_into_range(float a) {
    if (-kPi >= a) { do a = a + kTwoPi; while (-kPi >= a); }
    else while (a > kPi) a = a - kTwoPi;
    return a;
}
}
inline float angle_difference(float to, float from) { return detail::turn_into_range(to - from); }   // exe 0x438B10
inline float angle_sum(float a, float b) { return detail::turn_into_range(a + b); }                   // exe 0x438AA0

// straight line through (x0, y0) and (x1, y1), held between y0 and y1                exe 0x419010
template <class Reg> inline float ramp(float x0, float y0, float x1, float y1, float x) {
    if (x1 == x0) return y0;
    const Reg part = (load<Reg>(x) - load<Reg>(x0)) / (load<Reg>(x1) - load<Reg>(x0));
    const float y = store((load<Reg>(y1) - load<Reg>(y0)) * part + load<Reg>(y0));
    const float high = y0 > y1 ? y0 : y1, low = y1 > y0 ? y0 : y1;
    return low > y ? low : y > high ? high : y;
}

}  // namespace weapon64
