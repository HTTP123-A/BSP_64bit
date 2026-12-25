// loadout_number.h - the number of a loadout (0 = none, else its place in Equipments of the class) as a mission, a script or a hangar slot gives it. A class without
// Equipments (the Kamikaze classes, some fighters) has no record for any number, and the AI and the support screen read the record of every number that is not 0.
#pragma once
#include "own/hot.h"
#include "../exe/addresses.h"

namespace planes_loadout {
inline x32::u32 held(const void* cls, x32::u32 number) {                  // 9552E0 answers the usual one of the class for a number that is not in its list
    if (number == 0 || !cls || ::game::call<x32::u32>(::game::exe::fn::rack::loadoutOf, cls, {number}) != 0) return number;
    static int said = 0;
    if (said < 50) { ++said; x32::glog("planes: loadout %d is not in the Equipments of its class, the plane gets none", static_cast<int>(number)); }
    return 0;
}
}  // namespace planes_loadout
