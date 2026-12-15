// game_objects.h - the game's objects that only the AI touches: the pilot of a plane, its tasks, coast lines, avoid zones. Units: ../lua_cpp/game_types.h.
// "?" = guessed from its use.
#pragma once
#include "../../script/lua_cpp/game_types.h"
#include "clean/avoid.h"
#include "clean/formation.h"

namespace ai::objects {
using namespace lua_cpp;                                                     // Unit, Plane, Squadron, Ptr32, AT
// the same memory as the library's type
inline const ai::Vec3& of(const gui::Vec3& v) { return reinterpret_cast<const ai::Vec3&>(v); }
inline const ai::Vec2& of(const gui::Vec2& v) { return reinterpret_cast<const ai::Vec2&>(v); }

// ---- land
struct CoastNode {                                                           // a tree of segments, walked child first
    ai::Segment segment;
    Ptr32<CoastNode> child;
    uint32_t unknown14;
    Ptr32<CoastNode> sibling;
    uint8_t isLeaf;
    CoastNode* next() const { return isLeaf == 0 && child != nullptr ? child : sibling; }
};
static_assert(sizeof(CoastNode) == 0x20);
struct CoastList { Ptr32<CoastNode> first; };
struct AvoidZone {
    Ptr32<Ptr32<ai::Corner>> corners;
    int32_t count;
    uint32_t unknown08[3];
    ai::Vec2 low, high;
};
static_assert(sizeof(AvoidZone) == 0x24);
struct AvoidLayer {
    uint32_t vtable;
    float origin;
    int32_t size;
    float cell, heightScale;
    uint8_t unknown14[8];
    Ptr32<uint8_t> cells, cellsEnd;
};
AT(AvoidLayer, cells, 0x1C);

// ---- the pilot of a plane
struct Performance { uint8_t unknown000[0x188]; float cruiseSpeed, unknown18C, climbSpeed; };     // ?
AT(Performance, cruiseSpeed, 0x188); AT(Performance, climbSpeed, 0x190);
struct StickOrder { float value; uint8_t isSet, unknown05[7]; };
enum OrderMode : uint32_t { kByStick = 0, kToValue = 1, kToAngle = 2 };      // ? how the order is meant
struct Controls {                                                            // what the pilot wants from the plane
    uint8_t unknown000[0x268], flags, unknown269[3];
    uint32_t mode;
    Ptr32<Plane> copiedLeader;
    uint32_t unknown274;
    StickOrder gas, yaw, bank, pitch, brake;                                 // brake ends with the byte speedMode
    float speed;
    uint32_t unknown2B8;
    float climbAngle;
    uint32_t unknown2C0;
    float bankAngle;
    uint32_t unknown2C8, bankMode, pitchMode, yawMode, gasMode;
    uint8_t unknown2DC[9], isFollowing, unknown2E6[2];
    float turnHardness;                                                      // ?
    uint8_t& speedMode() { return brake.unknown05[3]; }
};
AT(Controls, flags, 0x268); AT(Controls, gas, 0x278); AT(Controls, pitch, 0x29C); AT(Controls, speed, 0x2B4); AT(Controls, climbAngle, 0x2BC); AT(Controls, bankAngle, 0x2C4);
AT(Controls, bankMode, 0x2CC); AT(Controls, isFollowing, 0x2E5); AT(Controls, turnHardness, 0x2E8);
struct Pilot {
    uint8_t unknown00[0x34];
    float gunRange, gunCone, unknown3C, stickSpeed, unknown44[2], waits;     // ? the last three
};
AT(Pilot, gunRange, 0x34); AT(Pilot, stickSpeed, 0x40); AT(Pilot, waits, 0x4C);
struct PilotLinks {
    uint32_t unknown00;
    Ptr32<Plane> plane;
    Ptr32<Performance> performance;
    Ptr32<Squadron> squadron;
    uint32_t unknown10[2];
    Ptr32<Controls> controls;
    Ptr32<Pilot> pilot;
    Plane* leader() const { return squadron != nullptr ? squadron->planes[0] : nullptr; }
};
static_assert(sizeof(PilotLinks) == 0x20);

struct FollowTuning {                                                        // ai::FollowGains as the game keeps it
    float closest;
    float unknown04[4], leastCosine;
    float nearDistance, unknown1C[2];
    float offCourse, onCourse, unknown2C[3], turnHardness, unknown3C[4];
    float chaseSpeed, unknown50[7];
    float stick[14];                                                         // yawHeading .. gasSpeed
};
AT(FollowTuning, leastCosine, 0x14); AT(FollowTuning, nearDistance, 0x18); AT(FollowTuning, offCourse, 0x24); AT(FollowTuning, turnHardness, 0x38); AT(FollowTuning, chaseSpeed, 0x4C);
AT(FollowTuning, stick, 0x6C);
struct PlaneWatch { uint8_t unknown00[0x14]; Ptr32<Plane> plane; };          // a reference that is told when the plane goes
struct FollowState {                                                         // the pilot follows the leader of its squadron
    uint32_t vtable;
    Ptr32<PilotLinks> links;
    uint8_t unknown08[0x10];
    PlaneWatch leader;
    ai::Vec3 station;                                                        // its place in the squadron
    uint8_t unknown3C[8];
    ai::Vec3 aim;                                                            // a point ahead of it
    uint8_t unknown50[0x1C];
    Ptr32<FollowTuning> tuning;
    float lookPeriod, lookLeft;                                              // seconds: is a friend in front?
    ai::Vec3 obstacle;                                                       // in the leader's axes
    uint8_t isBlocked, holdsStation;
    uint8_t unknown86[6];
    float value8C;
    float fromSpeed, fromDistance;                                           // the two parts of the throttle
};
AT(FollowState, leader, 0x18); AT(FollowState, station, 0x30); AT(FollowState, aim, 0x44); AT(FollowState, tuning, 0x6C); AT(FollowState, obstacle, 0x78); AT(FollowState, isBlocked, 0x84);
AT(FollowState, value8C, 0x8C);

// ---- attack runs and dogfight. A task holds its phases as parts of itself and a pointer to the phase now
struct Orders { uint8_t unknown000[0x370]; uint32_t weapons; };              // weapons = ai::FireOrder
AT(Orders, weapons, 0x370);
struct StrafeAim {
    uint32_t vtable;
    Ptr32<Plane> plane;
    Ptr32<Performance> performance;
    uint8_t unknown0C[0x24];
    float diveSlope, unknown34, gunRange, unknown3C[2], time;
    uint8_t unknown48[8], isInRange, unknown51[3];
    Ptr32<Unit> target;
    uint8_t leadPoint[0x18];                                                 // ? moves with the target
    Ptr32<Unit> found;
    uint8_t unknown74[0x58];
    float lookPeriod, lookLeft;
};
AT(StrafeAim, diveSlope, 0x30); AT(StrafeAim, gunRange, 0x38); AT(StrafeAim, time, 0x44); AT(StrafeAim, isInRange, 0x50); AT(StrafeAim, target, 0x54); AT(StrafeAim, found, 0x70);
AT(StrafeAim, lookPeriod, 0xCC);
struct ApproachPhase { uint32_t vtable; Ptr32<StrafeAim> aim; uint8_t unknown08[0x10]; float distance; uint32_t unknown1C; uint8_t isArmed, unknown21[3]; };
struct AimPhase { uint8_t unknown00[0x1C], hasShot, chanceGone, unknown1E[2]; };
struct BreakAwayPhase { uint8_t unknown00[0x24], isDone, unknown25[0x23]; };
struct PilotTask {
    uint8_t unknown000[0x310];
    Ptr32<void> phase;
    uint8_t unknown314[0xE8];
    Ptr32<Plane> plane;
    uint32_t unknown400;
    Ptr32<Orders> orders;
};
AT(PilotTask, phase, 0x310); AT(PilotTask, plane, 0x3FC); AT(PilotTask, orders, 0x404);
struct StrafeTask : PilotTask {
    uint8_t unknown408[0x40], commanded, unknown449[3];
    uint32_t orderedTarget;
    uint8_t unknown450[0x18];
    uint32_t foundTarget;
    uint8_t unknown46C[0x74];
    uint8_t travel[0x3C], follow[0x98], prepare[0x98];
    ApproachPhase approach; AimPhase aim; BreakAwayPhase breakAway; uint8_t run[4];
};
AT(StrafeTask, commanded, 0x448); AT(StrafeTask, foundTarget, 0x468); AT(StrafeTask, travel, 0x4E0); AT(StrafeTask, approach, 0x64C); AT(StrafeTask, aim, 0x670); AT(StrafeTask, breakAway, 0x690);
AT(StrafeTask, run, 0x6D8);
struct RocketTask : PilotTask {
    uint8_t unknown408[0x3C], commanded, unknown445[0x23];
    uint32_t foundTarget;
    uint8_t unknown46C[0x78];
    uint8_t travel[0x3C], follow[0x98], prepare[0x98];
    ApproachPhase approach; AimPhase aim; BreakAwayPhase breakAway; uint8_t unknown6DC[8], run[4];
};
AT(RocketTask, commanded, 0x444); AT(RocketTask, foundTarget, 0x468); AT(RocketTask, travel, 0x4E4); AT(RocketTask, approach, 0x650); AT(RocketTask, aim, 0x674); AT(RocketTask, breakAway, 0x694);
AT(RocketTask, run, 0x6E4);
struct DogfightAim { uint8_t unknown00[0xF4]; float closeness, errorX, errorY; };
AT(DogfightAim, closeness, 0xF4);
struct Maneuver { uint32_t vtable; Ptr32<DogfightAim> aim; uint8_t unknown08[0x10]; uint32_t chosen; uint8_t unknown1C[0x18]; float timer; uint8_t unknown38[8]; };
static_assert(sizeof(Maneuver) == 0x40);
struct DogfightTask : PilotTask {
    uint8_t unknown408[0xBC];
    uint32_t foundTarget;
    uint8_t commanded, unknown4C9[0x47];
    uint8_t travel[0x3C], follow[0x98], prepare[0x98];
    struct { uint8_t unknown00[0x18]; float time, duration; uint8_t unknown20[4], isThreatened, unknown25[3]; } avoidTurn;
    Maneuver maneuver;
    uint8_t chase[0x24];
    struct { uint8_t unknown00[0x18]; float left; uint8_t unknown1C[0xC]; } evasionA, evasionB;
};
AT(DogfightTask, foundTarget, 0x4C4); AT(DogfightTask, travel, 0x510); AT(DogfightTask, avoidTurn, 0x67C); AT(DogfightTask, maneuver, 0x6A4); AT(DogfightTask, chase, 0x6E4);
AT(DogfightTask, evasionA, 0x708); AT(DogfightTask, evasionB, 0x730);

struct PathRunner { uint8_t unknown000[0x18]; float lastSeen; uint8_t unknown01C[0x68]; float time; uint8_t unknown088[0xA8]; float pace; };
AT(PathRunner, time, 0x84); AT(PathRunner, pace, 0x130);

// ---- automatic guns
struct SideNode { uint32_t unknown00; Ptr32<SideNode> next; Ptr32<Ptr32<Unit>> record; Unit* unit() const { return record[1]; } };
struct Side { uint8_t unknown000[0xDE8]; Ptr32<SideNode> knownEnemies; };    // what one side knows
AT(Side, knownEnemies, 0xDE8);
struct Wish { uint8_t flag, unknown01[3]; int32_t kind; };                    // a class of ships the gun likes; best first
struct TargetChoice {                                                        // of one gun
    uint32_t unknown00;
    Ptr32<Wish> wishes, wishesEnd;
    uint32_t unknown0C;
    float range;
    Ptr32<Unit> owner, chosen;
    float score;                                                             // of the chosen one
    uint8_t flag, unknown21[7];
    float timer;                                                             // seconds to the next choice
    float keptScore;                                                         // of the target before, FLT_MAX = none
    WeaponDirector* director() const { return reinterpret_cast<const Ptr32<WeaponDirector>*>(this)[-1]; }
};
AT(TargetChoice, range, 0x10); AT(TargetChoice, flag, 0x20); AT(TargetChoice, keptScore, 0x2C);
struct MapBounds { uint8_t unknown0000[0x711C]; float minX; uint8_t unknown7120[4]; float maxZ, maxX, unknown712C, minZ; };      // ? part of Game
AT(MapBounds, minX, 0x711C); AT(MapBounds, maxZ, 0x7124); AT(MapBounds, minZ, 0x7130);
struct AiTuning {                                                            // ? one table for all planes
    uint8_t unknown000[0x5CC];
    float blendNear, blendFar;
    uint8_t unknown5D4[0x84];
    float strafeLeastRange;
    uint8_t unknown65C[0x10];
    float stickSpeedClose, stickSpeedFar;
};
AT(AiTuning, blendNear, 0x5CC); AT(AiTuning, strafeLeastRange, 0x658); AT(AiTuning, stickSpeedClose, 0x66C);
}  // namespace ai::objects
