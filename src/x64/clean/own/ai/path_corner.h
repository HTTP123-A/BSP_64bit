// path_corner.h - ours: when a ship on a path goes on to the next point because her turning circle can never bring her to this one. Plain numbers,
// no game; captain_moves.cpp (passMissedCorner) gives them, tests/formation_corner sails with them.
//
// The game counts a point as reached within min(2.5 lengths, 1.2 turning radii) (weapons/director/director_run.cpp walksPath, 0x7ADD70), but the leader
// of a formation gets only 0.75 .. 1 of the rudder (throttle_ceiling.cpp limitLeader): her circle has up to 1.33 radii. A point near the middle of
// that circle stays farther than the reach all the way round, and nothing else ends the leg: hard over for ever. The same for a ship alone whose class
// turns wider than 2.5 lengths. It is the game's own fault and a rare one: the middle is small. The circles of 2 - 3 km in the Okinawa flights P1, P2,
// R3 (25.12.2026) had another cause: the rudder band of 605 degrees that the realism turn data gave the game's helm; helm_math.h cured that one.
// The rule touches nothing that the ship can reach, and never the last point of a path.
// A second fault of the game, the same picture: on a path there and back (PATH_FM_PINGPONG) 0x7ADD70 looks at as many points as the index says, so on
// the way back it never looks at point 0: the ship is there and goes round it for ever (isHome below; patrols of jm08, jm11, chg_2, usn_06).
#pragma once
#include <algorithm>
#include <cmath>

namespace game::ai::corner {
constexpr float kSlowest = 1.0f;                                             // metres per second: below it there is no circle to speak of
constexpr float kSure = 0.95f;                                               // share of the reach that the circle must come to, to count on it
// the director's own rule for "reached" (walksPath). length: the whole ship (Ship +9C8h, which units.h calls halfLength)
inline float reachOf(float length, float classRadius) { return std::min(length * 2.5f, classRadius * 1.2f); }
// metres; 0 = she does not turn. yawRate: radians per second with all the rudder that she may use now
inline float circleOf(float speed, float yawRate) { return speed > kSlowest && std::fabs(yawRate) > 1e-5f ? speed / std::fabs(yawRate) : 0.0f; }
// east, north: from the ship to the point, metres; heading: 0 = north, clockwise, radians
inline bool isMissed(float east, float north, float heading, float circle, float reach) {
    const float ahead = east * std::sin(heading) + north * std::cos(heading);
    const float aside = std::fabs(east * std::cos(heading) - north * std::sin(heading));                     // she turns to that side
    return circle - std::hypot(ahead, aside - circle) > reach * kSure;       // the point lies inside the circle, and this far from it at the nearest
}
// the cursor of a path (0x7ADCC0): mode 1 once, 2 there and back, 3 round
constexpr int kThereAndBack = 2;
inline bool isHome(int mode, int index, bool goesOnward) { return mode == kThereAndBack && index == 0 && !goesOnward; }
// the game's test of a point (0x7ADD70): the whole reach for a point abeam, half of it for one ahead or astern
inline bool isReached(float east, float north, float heading, float reach) {
    return std::hypot(east, north) < (0.5f + 0.5f * std::fabs(std::sin(heading - std::atan2(east, north)))) * reach;
}
// go on to the next point now?
inline bool goesOn(float east, float north, float heading, float circle, float reach, bool home) {
    return isMissed(east, north, heading, circle, reach) || (home && isReached(east, north, heading, reach));
}
}  // namespace game::ai::corner
