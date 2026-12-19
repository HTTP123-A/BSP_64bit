// ship_navigation.h - what the computer's captain steers with: the goal, the planned way, the neighbours and the throttle. "?" = guessed from use.
#pragma once
#include "director.h"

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
    const float way = std::remainder(a - b, 2.0f * kPi);
    return way <= -kPi ? way + 2.0f * kPi : way;
}
struct Circle { Point centre; float radius; };
struct Box { Point least, most; };                                           // a point on the upper edges is outside

// ---- the planned way: points round the forbidden zones. At each one the way may fork: pass the zone on the one side or on the other
enum PathChoice : s32 { kTakeNext = -1, kNotChosen = 0, kTakeOther = 1 };
struct PathNode {
    u32 table;                                                               // its function 0 deletes it with all behind it
    s32 choice;
    Ref<struct Zone> zone;                                                   // the point is a corner of this zone, null = free point
    s16 corner, unknown0E;
    Ref<void> cornerRecord;
    s8 side;                                                                 // the zone is passed on this side: -1, 1; 0 = no corner
    u8 unknown15[3];
    Point place;
    Ref<PathNode> next, other;                                               // the two ways on
    Ref<PathNode> before, beforeOther;                                       // whose next / other this is
    u8 unknown30, isNextDone, isOtherDone, unknown33;                        // the way there needs no more search
    float nextLength, otherLength, costBehind;                               // metres; costBehind: from here to the goal
    u32 unknown40;
    u8 wasMoved, unknown45, unknown46[2];
    float unknown48, nextPenalty, otherPenalty;
};
AT(PathNode, zone, 8); AT(PathNode, side, 0x14); AT(PathNode, place, 0x18); AT(PathNode, next, 0x20); AT(PathNode, before, 0x28); AT(PathNode, isNextDone, 0x31);
AT(PathNode, nextLength, 0x34); AT(PathNode, unknown40, 0x40); AT(PathNode, nextPenalty, 0x4C);
struct PathPlan {
    u32 unknown00;
    float roomLeft, roomRight;                                               // ? half width of the corridor, metres
    u8 unknown0C[4];
    float unknown10;
    u8 unknown14[8];
    s32 state;                                                               // 0 = nothing to do
    Ref<PathNode> first, current;                                            // ?
    u32 unknown28;
    float slack;                                                             // ? metres
    float best;                                                              // cost of the best way so far
    float unknown34, unknown38;
    u8 unknown3C[4];
    Point lastNode;                                                          // ? the point that it reached last
    u8 unknown48[0x20];
};
AT(PathPlan, state, 0x1C); AT(PathPlan, best, 0x30);
static_assert(sizeof(PathPlan) == 0x68);
void clearPlan(PathPlan* plan);
bool passesOnNegativeSide(const PathPlan* plan);                             // any corner on the chosen way behind the first point
bool passesOnPositiveSide(const PathPlan* plan);

// ---- how it steers now
enum SteerMode : s32 { kHoldHeading = 1, kGoToPoint = 2, kGoToPointDirectly = 3 };                                     // ? the last one
enum AvoidSide : s32 { kAvoidNobody = -1, kAvoidAll = 3 };                    // ?
enum Gear : s32 { kAhead = 1, kAstern = 2 };
struct Steering {
    s32 mode, throttleMode, unknown08;                                       // throttleMode 0 = the throttle below, 1 = chosen on the way ?
    float throttle, unknown10, heading;                                      // -1 .. 1; radians
    Point goal;
    u8 stopsThere, unknown21[3];                                             // ?
    Point plannedGoal;                                                       // the goal when the way was planned, and how far it was
    float plannedLength;
};
static_assert(sizeof(Steering) == 0x30);
struct Station { float values[6]; u8 flags[3], unknown1B; };                 // ? where it should stand in a formation
static_assert(sizeof(Station) == 0x1C);

struct Navigation {                                                          // 8 bytes into the ShipBrain
    u8 unknown000[0x184];
    Point place;                                                             // of the ship
    u8 unknown18C[0x38];
    Steering steering, savedSteering;
    PathPlan plans[2];
    Ref<PathPlan> plan;                                                      // the one of the two that it follows
    u32 unknown2F8;
    u8 unknown2FC, isAtGoal, isAtNode, unknown2FF;
    float unknown300;                                                        // ? 1 while the goal is only a point on the way
    u8 unknown304[0x10];
    float unknown314;
    u8 unknown318[0x44];
    s32 gear;
    float unknown360, unknown364, unknown368;
    u8 unknown36C[0x20];
    Station station, savedStation;
    u8 unknown3C4[0x28];
    u8 avoidsTorpedoes, unknown3ED[3];
    s32 avoids;                                                              // ? whose ships: an AvoidSide or the number of a side
    u8 avoidsShips, unknown3F5, unknown3F6[6];
    Ref<Ship> ship;
};
AT(Navigation, place, 0x184); AT(Navigation, steering, 0x1C4); AT(Navigation, plans, 0x224); AT(Navigation, plan, 0x2F4); AT(Navigation, isAtGoal, 0x2FD); AT(Navigation, gear, 0x35C);
AT(Navigation, station, 0x38C); AT(Navigation, avoidsTorpedoes, 0x3EC); AT(Navigation, ship, 0x3FC);

struct CaptainSkill { float unknown00; u8 unknown04[0x1C]; u8 divesDeep; };                                          // ?
struct ShipBrain {
    u8 unknown000[8];
    Navigation navigation;                                                   // its last fields overlap with nothing that is named below
    u8 unknown408[0x6A0];
    Ref<Ship> ship;
    Ref<ShipClass> type;
    Ref<struct CaptainSkill> skill;
    Ref<Submarine> submarine;                                                // null for other ships ?
    Ref<Director> director;
    u8 unknownABC[0xC];
    u8 knowsTubes, unknownAC9[3];                                            // the next three are filled when they are first needed
    Vector<Ref<struct Gun>> bowTubes, sternTubes;
    float slowestTorpedo;                                                    // metres per second
    float mostThrottle;                                                      // ? 0 .. 1
    u8 unknownAF4[0x2C];
    Ref<Unit> target;
    u8 unknownB24[4], knowsGoal, unknownB29[3];                              // ? knowsGoal: the target was seen
    Vec3 goal;
    u8 unknownB38, unknownB39[3];
    float warningInterval, warningLeft;                                      // seconds
};
AT(ShipBrain, navigation, 8); AT(ShipBrain, ship, 0xAA8); AT(ShipBrain, submarine, 0xAB4); AT(ShipBrain, knowsTubes, 0xAC8); AT(ShipBrain, bowTubes, 0xACC); AT(ShipBrain, slowestTorpedo, 0xAEC); AT(ShipBrain, target, 0xB20); AT(ShipBrain, goal, 0xB2C); AT(ShipBrain, warningInterval, 0xB3C);
struct ShipTask { Ref<ShipBrain> brain; };
struct CaptainState { u32 table; ShipTask task; };                           // every state of a captain begins with this

// ---- ships and obstacles near by, each as a box that is turned with it
struct Neighbour {
    u8 unknown00[0x14];
    Ref<Ship> ship;
    u8 unknown18[0x10];
    Point axisAcross, axisAlong;                                             // ? which is which
    u8 unknown38[0xC];
    Point centre;
    u8 unknown4C[8];
    Point ahead;
    float halfAcross, halfAlong;
    u8 unknown64[4];
    u8 isObstacle, isIgnored, unknown6A[0xB];                                // ? obstacle: land or a thing that does not move
    u8 hasAgreed, unknown76[6];                                              // ? on which side to pass
    float agreementLeft;                                                     // seconds
    u8 unknown80[8];
    s32 passSide;                                                            // 0 = not agreed, 1, 2
};
AT(Neighbour, ship, 0x14); AT(Neighbour, axisAcross, 0x28); AT(Neighbour, centre, 0x44); AT(Neighbour, ahead, 0x54); AT(Neighbour, halfAcross, 0x5C); AT(Neighbour, isObstacle, 0x68);
AT(Neighbour, hasAgreed, 0x75); AT(Neighbour, agreementLeft, 0x7C); AT(Neighbour, passSide, 0x88);

// ---- shared helpers of the captain
void setGoal(Navigation* navigation, const Point* goal, bool keepsPlan, u8 stopsThere);
void setThrottle(ShipTask* task, float throttle);                            // -1 .. 1
void holdHeadingAndStop(ShipTask* task);
float headingOf(const Point& way);                                           // 0 = north, clockwise, 0 .. 2 pi
inline float ramp(float x, float fromX, float from, float toX, float to) {   // from at fromX, to at toX, never beyond them
    if (fromX == toX) return from;
    const float y = (x - toX) / (fromX - toX) * (from - to) + to;
    return std::clamp(y, std::min(from, to), std::max(from, to));
}

// ---- calls into the game
inline float headingOf(const Unit* unit) { return callVirtualFloat(unit, 20); }
inline Vec3 velocityOf(const Unit* unit) { Vec3 out; return *callVirtual<const Vec3*>(unit, 13, {&out}); }
inline void holdHeading(ShipTask* task, float heading) { call(0x9E0040, task, {heading}); }                            // the throttle stays
inline void holdHeadingNow(ShipBrain* brain, float heading) { call(0x9DFF40, brain, {heading}); }                     // the same
inline void setRudder(ShipTask* task, float rudder) { call(0x9DFFB0, task, {rudder}); }                                // -1 .. 1, no heading any more
inline float turnRadius(const ShipClass* type) { return callFloat(0x82E850, type); }
inline const ForbiddenZones* deepZonesOf(const ShipClass* type) { return call<const ForbiddenZones*>(0x82ADC0, type); }                  // ?
inline const void* zoneAt(const ForbiddenZones* zones, const Point& place) { return call<const void*>(0x4178F0, zones, {&place}); }    // null = free water
Point* passingPoint(Point* out, const Circle* circle, const Point* from, float least, bool takesFirst);               // a point from which the way past the circle is free
bool isStillAtGoal(Navigation* navigation, const Point* goal);
void setStation(Navigation* navigation, const Station* station);
void keepInWorld(Point* place, float margin);
float turnSpeedShare(float turnRate, float speed, float aside);
float distanceToGoal(const void* task);
inline Point directionTo(float heading) { return {std::sin(heading), std::cos(heading)}; }
inline void setDepthLevel(Submarine* submarine, s32 level) { call(0x8528B0, submarine, {level}); }
inline float speedAhead(const Ship* ship) { return callFloat(0x92D730, ship->controller); }                            // metres per second, below 0 = astern
inline void playWarning(u32 function, const Ship* ship) { call(function, global<Ref<void>>(0xF8A0C4), {ship}); }
constexpr u32 kTorpedoWarning = 0x977690, kCollisionWarning = 0x977820;
}  // namespace game::ai
