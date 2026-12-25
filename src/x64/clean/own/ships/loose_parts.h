// loose_parts.h - the collision parts of a building or ship that belong to no damage group: their node keeps ten pointers (+0D0h) and behind them the count (+0F8h). A model file
// with more wrote the eleventh over the count. Two of the three places that fill the list (712440, 747170); the third is ue_l3_c.h (851850).
#pragma once
#include "own/hot.h"

namespace ships {
constexpr x32::u32 kMostParts = 10;
inline void tooManyParts() { x32::glog("model: more than 10 collision parts outside of its damage groups, the rest is left out"); }
}  // namespace ships
