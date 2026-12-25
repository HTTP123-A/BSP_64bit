// ship_navigation.h - what the computer's captain steers with: the goal, the planned way, the neighbours and the throttle. "?" = guessed from use.
#pragma once
#include "../shared/owners.h"
#include "../exe/addresses.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "director.h"
#include "driver_state.h"
#include "exact_math.h"
#include "path_plan.h"
#include "own/ai/ship_neighbours.h"

namespace game::ai {
// ---- points on the map
inline Point operator+(const Point& a, const Point& b) { return {a.x + b.x, a.y + b.y}; }
inline Point operator-(const Point& a, const Point& b) { return {a.x - b.x, a.y - b.y}; }
inline Point operator*(const Point& a, float k) { return {a.x * k, a.y * k}; }
inline float dot(const Point& a, const Point& b) { return a.x * b.x + a.y * b.y; }
inline float lengthOf(const Point& way) {                                    // below a hundredth of a millimetre: 0
    const float square = dot(way, way);
    return square > 1e-10f ? std::sqrt(square) : 0.0f;
}
inline float squareOf(const Point& a, const Point& b) { return dot(a - b, a - b); }
inline Point mapPoint(const Vec3& place) { return {place.x, place.z}; }
inline float angleBetween(float a, float b) {                                // a - b in (-pi, pi]
    float way = a - b;
    // 438B3A / 438B6B round each revolution to float. Stop if a turn is below the spacing of the input.
    const bool negative = way <= -kPi;
    while (negative ? way <= -kPi : way > kPi) {
        const float next = negative ? way + 2.0f * kPi : way - 2.0f * kPi;
        if (next == way) break;
        way = next;
    }
    return way;
}
struct Circle { Point centre; float radius; };
bool tangentPoints(const Circle* circle, const Point* from, Point* first, Point* second);                                  // false = the point lies inside: both stay
struct Box { Point least, most; };                                           // a point on the upper edges is outside

inline float exactDot(const Point& a, const Point& b) {                       // dot as the machine code has it, also when the x87 keeps 53 bits
    const Arithmetic p;
    return static_cast<float>(p(p(double(a.y) * b.y) + p(double(a.x) * b.x)));
}

// ---- the throttle: a price for every sixteenth from -2 to 2. Each thing on the way makes some of them dear; the nearest cheap one is taken
constexpr s32 kPrices = 65, kMiddle = 32, kPerUnit = 16;
struct ThrottlePrices { u8 price[kPrices]; u8 isEmpty; };
AT(ThrottlePrices, isEmpty, 0x41);

// ---- how it steers now: Steering and Station are in driver_state.h
enum AvoidSide : s32 { kAvoidNobody = -1, kAvoidAll = 3 };                    // ?
enum Gear : s32 { kAhead = 1, kAstern = 2 };
enum DriveSide : s32 { kSideAhead = 0, kSideAstern = 1 };
struct Navigation {                                                          // 8 bytes into the ShipBrain
    u32 unknown000;
    ThrottlePrices prices;                                                   // filled anew by the neighbours each step
    u8 unknown046[0x102];
    float untilDepthLook;                                                    // seconds to the next look at the water ahead (ship_layers.cpp)
    float shoreDistance;                                                     // ? to the deeper water that it should keep
    Point shoreDirection;
    Point depthLookedAt;                                                     // the place of the last look
    u8 isNearShore, unknown161[3];
    s32 layerHere, zoneDepth;                                                // the highest layer that is free here (see layer); the depth for which the zones count
    s32 classLayer;                                                          // that a ship of its class needs
    float untilLayerChoice;                                                  // seconds
    Point placeAhead, placeAstern;                                           // ? the two ends of the way that it runs on
    Point place;                                                             // of the ship
    Point turnCentres[2];                                                    // ? of the full circles to both sides
    Point right, left, ahead;                                                // directions of the ship; ? which side is which
    float unknown1B4, circleRadius;                                          // the second one: metres, of the circles round turnCentres
    float mostHeight, leastHeight;                                           // of its own body in the world, metres
    Steering shellSteering, shellSavedSteering;                              // live in their owners: steeringOf, and the backup of ship_steering.cpp
    PathPlanShell shellPlans[2];                                             // live in their owners: planOfTwo, planChoiceOf
    Ref<PathPlanShell> shellPlan, shellWorked;
    u8 isReplanning, isAtGoal, isAtNode, unknown2FF;                         // isReplanning: a new way is worked out on the other plan
    float unknown300;                                                        // ? 1 while the goal is only a point on the way
    s32 turnSide;                                                            // 1 or 2: the way ahead turns to this side
    s32 groupLayer;                                                          // for the whole formation
    s32 layer;                                                               // of the forbidden zones: the depth that it needs. The higher the layer, the deeper the water
    s32 goalLayer;                                                           // the highest that is free at the goal
    float untilGoalLook;                                                     // seconds to the next look at the water there
    float turnWidth;                                                         // ? metres, of its full circle
    Point goalLookedAt;
    float wantedHeading;                                                     // radians
    u8 unknown328[4];
    float distanceToPoint, distanceLeft;                                     // metres: to the next point and to the goal
    u8 unknown334[8];
    float unknown33C;                                                        // ? below 0: the rudder is held within rudderLimit
    float unknown340;
    float throttleLimit, rudderLimit;                                        // ? 0 .. 1
    Point escape;                                                            // the way out of a torpedo's path
    float alertSeconds;                                                      // ? the neighbours are watched closely so long
    u8 unknown358[4];
    s32 gear;                                                                // 0 = free, or a Gear
    float unknown360;
    u8 goesAhead, unknown365[3];                                             // the way it means to move now; the gear may say otherwise
    float reversePause;                                                      // seconds; below 0 it may change between ahead and astern
    u8 plannedAhead, unknown36D[3];                                          // ?
    s32 blockReason;                                                         // ? 1 and 3: it must get free
    float untilLook;                                                         // seconds to the next look at the turn ahead
    s32 lastReverse;                                                         // 1 = it went astern last, 2 = ahead
    float nearestGap;                                                        // ? metres to the nearest neighbour
    float blockedSeconds;                                                    // below 0 = not blocked
    float blockage;                                                          // grows while it is blocked; above 10 it changes the way
    u8 unknown388[4];
    Station shellStation, shellSavedStation;                                 // live in their owners: stationOf, and the backup
    float topSpeed;                                                          // metres per second
    float fullTurnRadius, slowTurnRadius;                                    // metres
    float slowTurnAngle;                                                     // radians: smaller turns are taken whole
    u8 unknown3D4[0x10];
    float keepsAway;                                                         // ? metres
    u8 unknown3E8[4];
    u8 avoidsTorpedoes, unknown3ED[3];
    s32 avoids;                                                              // ? whose ships: an AvoidSide or the number of a side
    u8 avoidsShips, isSteeredByPlayer, unknown3F6[6];
    Ref<Ship> ship;
};
AT(Navigation, untilDepthLook, 0x148); AT(Navigation, layerHere, 0x164); AT(Navigation, untilLayerChoice, 0x170); AT(Navigation, zoneDepth, 0x168); AT(Navigation, place, 0x184); AT(Navigation, turnCentres, 0x18C); AT(Navigation, ahead, 0x1AC); AT(Navigation, mostHeight, 0x1BC); AT(Navigation, slowTurnRadius, 0x3CC); AT(Navigation, keepsAway, 0x3E4); AT(Navigation, shellSteering, 0x1C4); AT(Navigation, isNearShore, 0x160); AT(Navigation, placeAhead, 0x174); AT(Navigation, turnSide, 0x304); AT(Navigation, layer, 0x30C); AT(Navigation, turnWidth, 0x318); AT(Navigation, distanceToPoint, 0x32C); AT(Navigation, escape, 0x34C); AT(Navigation, slowTurnAngle, 0x3D0); AT(Navigation, shellPlans, 0x224); AT(Navigation, shellPlan, 0x2F4); AT(Navigation, isAtGoal, 0x2FD); AT(Navigation, gear, 0x35C);
AT(Navigation, prices, 4); AT(Navigation, wantedHeading, 0x324); AT(Navigation, unknown33C, 0x33C); AT(Navigation, alertSeconds, 0x354); AT(Navigation, goesAhead, 0x364); AT(Navigation, plannedAhead, 0x36C);
AT(Navigation, blockage, 0x384); AT(Navigation, shellStation, 0x38C); AT(Navigation, topSpeed, 0x3C4); AT(Navigation, isSteeredByPlayer, 0x3F5); AT(Navigation, avoidsTorpedoes, 0x3EC); AT(Navigation, ship, 0x3FC);

struct DriveSectorShell {                                                    // the live one: DriveSector (ship_neighbours.h)
    u8 isAhead, unknown01[3];
    float turnRadius, lookAhead, nearest, along;
    u8 isBlocked, unknown15[3];
    float aim[2], heading;
    Ref<struct Neighbour> neighbour;
    s32 passSide;
};
static_assert(sizeof(DriveSectorShell) == 0x2C);
struct CaptainSkill { float unknown00; u8 unknown04[0x1C]; u8 divesDeep; };                                          // ?
struct ShipBrain {
    u8 unknown000[8];
    Navigation navigation;                                                   // its last fields overlap with nothing that is named below
    u8 unknown408[0x408];
    DriveSectorShell shellSectors[2][kRudderSectors];                        // by DriveSide
    u8 unknownA20[0xC];
    u8 shellZones[3][0x20];                                                  // zone_search.h
    float crowding;                                                          // 0 .. 1, follows the nearness of others slowly
    float crowdingRises, crowdingFalls;                                      // seconds that it has risen or fallen
    u8 unknownA98[0x10];
    Ref<Ship> ship;
    Ref<ShipClass> type;
    Ref<struct CaptainSkill> skill;
    Ref<Submarine> submarine;                                                // null for other ships ?
    Ref<Director> director;
    u8 unknownABC[0xC];
    u8 shellKnowsTubes, unknownAC9[0x27];                                    // the tubes: tube_cache.h
    float mostThrottle;                                                      // ? 0 .. 1
    u8 unknownAF4[0x2C];
    Ref<Unit> target;
    u8 unknownB24[4], knowsGoal, unknownB29[3];                              // ? knowsGoal: the target was seen
    Vec3 goal;
    u8 unknownB38, unknownB39[3];
    float warningInterval, warningLeft;                                      // seconds
};
AT(ShipBrain, navigation, 8); AT(ShipBrain, shellSectors, 0x810); AT(ShipBrain, shellZones, 0xA2C); AT(ShipBrain, crowding, 0xA8C); AT(ShipBrain, ship, 0xAA8); AT(ShipBrain, submarine, 0xAB4); AT(ShipBrain, shellKnowsTubes, 0xAC8); AT(ShipBrain, mostThrottle, 0xAF0); AT(ShipBrain, target, 0xB20); AT(ShipBrain, goal, 0xB2C); AT(ShipBrain, warningInterval, 0xB3C);
struct ShipTask { Ref<ShipBrain> brain; };
struct CaptainState { u32 table; ShipTask task; };                           // every state of a captain begins with this

// ---- shared helpers of the captain
template <class T> T* memoryFor() { return static_cast<T*>(allocate(sizeof(T))); }                                          // of the game, for a shell that the game deletes
float exactLength(const Point& way);                                         // lengthOf as 0x414C60 has it, also when the x87 keeps 53 bits
bool mayAvoidTorpedoes(const Navigation* navigation);
float rudderFor(const Navigation* navigation, float headingError);          // -1 .. 1
void chooseThrottle(const ThrottlePrices* prices, float* throttle, float lowest, float highest);
void setGoal(Navigation* navigation, const Point* goal, bool keepsPlan, u8 stopsThere);
Steering& ordersOf(const ShipBrain* brain);                                  // how it steers now
void setThrottle(ShipTask* task, float throttle);                            // -1 .. 1
void holdHeadingAndStop(ShipTask* task);
float headingOf(const Point& way);                                           // 0 = north, clockwise, 0 .. 2 pi
inline float ramp(float x, float fromX, float from, float toX, float to) {   // 0x419010: from at fromX, to at toX, never beyond them
    if (fromX == toX) return from;
    const Arithmetic p;
    const double part = p(p(double{x} - fromX) / p(double{toX} - fromX));
    const float y = static_cast<float>(p(p(part * p(double{to} - from)) + from));
    return std::clamp(y, std::min(from, to), std::max(from, to));
}

// ---- calls into the game
inline float groupExtentAhead(const Navigation* navigation) { return callFloatVia(k3_0070D400, ::game::exe::fn::ships::BSP_ShipGroup_StationExtent_0070d400, formationOf(navigation->ship.get())); }
inline float groupExtentAstern(const Navigation* navigation) { return callFloatVia(k3_0070D5D0, ::game::exe::fn::ships::BSP_ShipGroup_StationExtent_0070d5d0, formationOf(navigation->ship.get())); }
inline bool isLedByPlayer(const Unit* ship) { return callVia<bool>(k3_00778890, ::game::exe::fn::entity::isOccupantOwner, ship); }                                     // ? it leads a formation
inline float headingOf(const Unit* unit) { return callVirtualFloat(unit, 20); }
inline Vec3 velocityOf(const Unit* unit) { Vec3 out; return *callVirtual<const Vec3*>(unit, 13, {&out}); }
void holdHeading(ShipTask* task, float heading);                             // the throttle stays
void holdHeadingNow(ShipBrain* brain, float heading);                        // the same
void setRudder(ShipTask* task, float rudder);                                // -1 .. 1, no heading any more
inline float turnRadius(const ShipClass* type) { return callFloatVia(k3_0082E850, ::game::exe::fn::ship::turnRadius, type); }
inline const ForbiddenZones* deepZonesOf(const ShipClass* type) { return call<const ForbiddenZones*>(::game::exe::fn::shipClass::navigationGroup570, type); }                  // ?
inline const void* zoneAt(const ForbiddenZones* zones, const Point& place) { return callVia<const void*>(k3_004178F0, ::game::exe::fn::avoidZoneGroup::zoneContainingPoint, zones, {&place}); }    // null = free water
Point* passingPoint(Point* out, const Circle* circle, const Point* from, float least, bool takesFirst);               // a point from which the way past the circle is free
bool isStillAtGoal(Navigation* navigation, const Point* goal);
void setStation(Navigation* navigation, const Station* station);
void keepInWorld(Point* place, float margin);
float turnSpeedShare(float turnRate, float speed, float aside);
float distanceToGoal(const void* task);
inline Point directionTo(float heading) {
    float angle = kPi * 0.5f - heading;
    if (angle < 0.0f) angle += 2.0f * kPi;
    return {static_cast<float>(std::cos(double{angle})), static_cast<float>(std::sin(double{angle}))};
}
inline void setDepthLevel(Submarine* submarine, s32 level) { callVia<u32>(k3_008528B0, ::game::exe::fn::shipAi::setDepthLevel, submarine, {level}); }
inline float speedAhead(const Ship* ship) { return callFloat(::game::exe::fn::body::axisSpeed, ship->controller); }                            // metres per second, below 0 = astern
inline void playWarning(u32 function, const Ship* ship) { call(function, owners::missionEvents<Ref<void>>(), {ship}); }
}  // namespace game::ai
