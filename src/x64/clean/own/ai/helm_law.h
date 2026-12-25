// helm_law.h - the helm of a ship that the computer steers (orders of the player on the map and the computer's own ones), B20.12 branch helm.
//   1. the rudder is hard over until it must come back to end the turn on the heading: its real rudder needs 1 - 15 seconds for that (helm_math.h).
//      The game's rudderFor band is 1.2 x ShipClass.turnAngle radians: 7 - 10 degrees with the stock data, 220 - 540 degrees since the realism
//      turn data (22.12), so it never put the rudder over (helm2, train 3: 0.16 - 0.39 at 90 degrees);
//   2. a goal behind the ship: the side that reaches it sooner with the turning circle (a goal inside the circle of one side: the other side);
//   2b. no ship of either side backs and fills for a big turn that has room between land, while its goal lies beyond two turning radii (the
//      game's own weight, which it gives to the player's ships only, refreshTurnClearance);
//   2c. a follower whose place in a moving formation lies behind it waits for it slow ahead, turned to the formation's heading (the game: astern);
//   2d. a follower keeps clear of its leader and of the followers before it, by where they will be in 45 s as they turn now;
//   3. the ships of the human side keep their throttle in turns (the computer's rules slow its own ships to 0.5 - 0.75 at large errors);
//   4. land: the arcs the ship can sail in the next seconds are looked at against the ground under them; land on the arc it takes
//      turns it onto the freest arc, and slows or stops it when no arc is free within the way it needs to stop;
//   5. a watch: groundings, land contacts and bows under water are counted (HELM STAT lines), the turns of ordered ships traced (HELM T lines).
// bsp_ultra.ini [helm]: law=1 (2-3), look=1 (4), trace=0 (1 turns, 2 all), stat=1, test= (none | turns | island: tools/helm; either one makes the harness's ships count as the player's), plant= (tests: see helm_law.cpp).
#pragma once
#include "ship_navigation.h"

namespace game::ai::helm {
struct Settings {
    int law = 1, look = 1, trace = 0, stat = 1;
    int test = 0;                                                            // 1 = island
    int harness = 0;                                                         // test= set (turns | island): ships taken by the Lua harness (untouchable) count as the player's
    int plant = 0;                                                           // 1 = weak rudder (0.25), 2 = no look ahead even with look=1, 3 = classic turn side always, 4 = astern in open water as before, 5 = no keepClear
};
const Settings& settings();
// the rudder for this heading error (radians, wanted - heading, as drive() measures it); classic = what the game's own law gives
float rudder(Navigation* navigation, float error, float classic);
// the same law for the way round a blocked sector (no side memory)
float sectorRudder(Navigation* navigation, float error, float classic);
// before drive() looks at blockReason: kTurnLarge is dropped where the turn has room (2b)
void keepWayInTurn(Navigation* navigation);
// after it: the heading and throttle of a follower that the game would send astern (2c); may be called for every ship
void keepStation(Navigation* navigation);
// with the rudder and throttle it is about to use: others of its formation in the way change them (2d)
void keepClear(Navigation* navigation, float& rudder, float& throttle);
// test=turns only: a harness ship whose helm the gun fight took (mode 3) gets its last move order again (HELM KEEP), at most every 2 s
void keepOrder(Navigation* navigation);
// the throttle the rules would take at this error; the human side keeps the one it would have without the turn
bool keepsThrottle(const Navigation* navigation);
// land on the arc: may turn the rudder and lower the throttle
void lookAhead(Navigation* navigation, float& rudder, float& throttle, float seconds, bool isAsternBlocked);
// counts and traces; before = at the start of drive() (every ship that has a brain), after = with the levers it chose
void watchBefore(Navigation* navigation, float seconds);
void watchAfter(Navigation* navigation, float error, float classic, float rudder, float throttle, float rudderLever, float throttleLever, int blocked);
// the ground under a point of the map (metres, the sea level is 0); -1000 = no ground anywhere there
float groundAt(float x, float z);
}  // namespace game::ai::helm
