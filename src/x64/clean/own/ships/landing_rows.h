// landing_rows.h - the soldiers of a landing walk ashore in rows of MininRow..MaxinRow men (landingtroopclasses.lua).
#pragma once
#include "own/hot.h"
#include <algorithm>

namespace ships {
// places the table of a row needs: a row is chosen between the two numbers, and the shipped classes have groups with MininRow 3 and MaxinRow 1
inline x32::s32 placesOfRow(x32::s32 mininRow, x32::s32 maxinRow) { return std::max({mininRow, maxinRow, 0}); }
}  // namespace ships
