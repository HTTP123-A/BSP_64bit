// target.h - what a gun crew was told to shoot at: native state, found by the shell of the crew.
// Every crew of the game shares one base part (the six crews of the guns, the gunnery of a unit, the pilot of a plane and the gun part of a ship's AI);
// its target, in the layout of an order's target, lives here and no longer in the shell.
#pragma once
#include "own/weapons/director/state/orders.h"

namespace weapons {
OrderTarget& crewTargetOf(u32 crew);                                      // crew = the address of the crew (its base part comes first)
OrderTarget& crewTargetOf(const void* crew);
void beginCrewTarget(const void* crew);                                   // the base constructor: what it wrote into the shell becomes the owner
void endCrewTarget(const void* crew);                                     // the base destructor
}  // namespace weapons
