#pragma once
#include <array>
#include <cstdint>
#include "units.h"

namespace game::ai {
struct WarningClock { float interval, left; };
struct Crowding { float level, rises, falls; };
struct ThrottleCosts {
    std::array<std::uint8_t, 65> price;
    std::uint8_t isEmpty;
};
// what the captain wants of the helm now
enum SteerMode : s32 { kHoldHeading = 1, kGoToPoint = 2, kGoToPointDirectly = 3 };                                     // ? the last one
struct Steering {
    s32 mode, throttleMode, requestedGear;                                   // throttleMode 0 = the throttle below, 1 = chosen on the way ?; gear: 1 ahead, 2 astern, 0 free
    float throttle, rudder, heading;                                         // -1 .. 1, -1 .. 1; radians
    Point goal;
    u8 stopsThere, unknown21[3];                                             // ?
    Point plannedGoal;                                                       // the goal when the way was planned, and how far it was
    float plannedLength;
};
static_assert(sizeof(Steering) == 0x30);
// where it should stand in a formation
struct Station {
    Point ahead;                                                             // where the formation goes
    float heading, speed;
    float throttle, behind;                                                  // what it needs to keep the place; metres
    u8 goesAhead, isKept, isFar, unknown1B;
};
static_assert(sizeof(Station) == 0x1C);

Steering& steeringOf(const void* navigation);
Station& stationOf(const void* navigation);
void startSteering(void* steering);                                          // the two in the constructor: the shell's other words stay as they are
void startStation(void* steering);
WarningClock& startWarnings(void* brain, float interval);
WarningClock& warningsOf(const void* brain);
void endWarnings(void* brain);
void startCrowding(void* navigation);
Crowding& crowdingOf(const void* navigation);
void startCosts(void* shell);
void clearCosts(void* shell);
ThrottleCosts& costsOf(const void* shell);
void seedBackup(void* steering);
void seedBackupStation(void* steering);
void endNavigation(void* navigation);
}
