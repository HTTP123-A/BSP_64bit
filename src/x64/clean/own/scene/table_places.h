// table_places.h - a number of a table that chooses a place of a list, for the long readers: -1 = there is no such place (said in the log), the entry is left out.
#pragma once
#include "own/hot.h"

namespace scene {
// Positions of a VehicleClass: the key counts from 1, and the list grows to it
constexpr x32::s32 kMostCameraPlaces = 256;
inline x32::s32 cameraPlace(x32::s32 key) {
    if (key >= 1 && key <= kMostCameraPlaces) return key - 1;
    x32::glog("vehicle classes: Positions has no place %d (1 to %d)", key, kMostCameraPlaces);
    return -1;
}
// navalacademy of a mission: index = what the search for the page answered. The exe ends the game for -1 (512C42)
inline bool isAcademyPage(x32::s32 index, x32::s32 number) {
    if (index >= 0) return true;
    x32::glog("missiontree: navalacademy names page %d, tutoriallib has none", number);
    return false;
}
}  // namespace scene
