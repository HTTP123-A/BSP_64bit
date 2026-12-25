// shown_altitude.h - the one way from a height in the machine to an altitude the player reads: the scale of the distances
// ([scale_fire] shown_metres_per_km=500: 1 km shown = 500 m in the machine, so 1000 m in the machine read 2000). Climb rates too.
// A submarine's depth is no altitude: its boats, levers and damage depth are real metres, shown as they are.
// tools/checks/shown_altitude.py: no display code shows a height that did not pass through here.
#pragma once
#include "../weapons/scale_fire.h"

namespace shown {
constexpr float kMostDigits = 9999.0f;                                      // the counter of the plane's HUD has four digits
inline float altitude(float metres, float metresPerKm) { return metres * (1000.0f / metresPerKm); }
inline float altitude(float metres) { return altitude(metres, ::scale_fire::settings().shownMetresPerKm); }
inline float digits(float shownMetres) { return shownMetres > kMostDigits ? kMostDigits : shownMetres; }
}  // namespace shown
