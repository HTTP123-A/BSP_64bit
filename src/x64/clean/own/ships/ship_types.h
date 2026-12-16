// ship_types.h - ships, submarines and what belongs to them: helm, leaks, repair, failures. On top of the types of the script functions (script/types.h):
//   MORE(0x9C0, float, topSpeed);    one line per field, any order. Names come from what the functions do with the field; "?" = guessed.
#pragma once
#include "../shared/limits.h"
#include "../exe/addresses.h"
#include "../script/calls.h"
#include "../shared/containers.h"
#include <algorithm>
#include <cmath>
#include <numbers>

namespace ships {
namespace exe = ::game::exe;                                                  // the names of src/game/exe/exe.tsv
using namespace script;
using game::s32; using game::u32; using game::u8; using u16 = std::uint16_t; using game::Counted; using game::CountedObject; using game::Vector; using game::Array; using game::setRef;
struct Ship; struct Submarine;
using NavigationLayers = u32[4]; using Depths = float[4]; using Distances = float[7];                // arrays as fields need a name
constexpr float kPi = std::numbers::pi_v<float>;

inline float dot(const Vec3& a, const Vec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline Vec3 plus(const Vec3& a, const Vec3& b, float times = 1.0f) { return {a.x + b.x * times, a.y + b.y * times, a.z + b.z * times}; }
inline Vec3 transformed(const Vec3& p, const Matrix& m) { return plus(plus(plus(m.place, axis(m.right), p.x), axis(m.up), p.y), axis(m.forward), p.z); }
inline float headingOf(float x, float z) {                                   // of a direction on the map: 0 = along z, 0 .. 2 pi
    const float heading = 0.5f * kPi - std::atan2(z, x);
    return heading < 0.0f ? heading + 2.0f * kPi : heading;
}

// ---- flags of every object that the script types do not name
inline u8& flagAt(Unit* unit, u32 offset) { return reinterpret_cast<u8*>(unit)[offset]; }
template <class T> T& valueAt(Unit* unit, u32 offset) { return *reinterpret_cast<T*>(reinterpret_cast<u8*>(unit) + offset); }
inline u8& isInWorld(Unit* unit) { return flagAt(unit, 0x5C); }
inline u8& isLeaving(Unit* unit) { return flagAt(unit, 0x60); }            // ?
inline u8& isGuided(Unit* unit) { return flagAt(unit, 0x61); }            // ? another machine moves it
inline u8& isSteeredByHand(Unit* unit) { return flagAt(unit, 0x184); }    // ?
inline bool isAlive(Unit* unit) { return isInWorld(unit) && !unit->isDead && !isLeaving(unit) && !unit->isRemoved; }

// ---- the helm: what the captain wants, one entry per step, so that a guest in a network game can fill in late orders
struct HelmOrder {
    float throttle, rudder;                                                  // -1 .. 1
    u8 isFilledIn, unknown09[3];                                             // nobody gave it: copied from the step before
    float throttleMax, throttleMin, rudderMax, rudderMin;
    u8 isEmergency, unknown1D[3];                                            // ? third word of an order
};
static_assert(sizeof(HelmOrder) == 0x20);
struct Helm {
    static constexpr int kOrders = game::limits::kHelmOrders;
    HelmOrder orders[kOrders];
    s32 current, newest;                                                     // the ship follows orders[current], orders[newest] is written
    float throttle, rudder;                                                  // where the levers are: they need time
    u8 isEmergency, unknown151[3];
    float throttleSpeed, rudderSpeed;                                        // per second
    float lastThrottle, lastRudder;                                          // of the last order that was really given
    u8 lastIsEmergency, unknown165[3];
};
static_assert(sizeof(Helm) == 0x168);
struct SmoothedValue { float value; u32 unknown04[5]; };                    // ? moves towards a target with a limited rate
struct HelmEstimate {                                                        // the levers of a ship on another machine, judged by how it moves
    float heading;
    Vec3 place;
    u8 isFirst, unknown11[3];
    float speed;
    SmoothedValue throttle, rudder;
    float time;                                                              // below 0: nothing seen yet
    Ref<struct Ship> ship;
};
static_assert(sizeof(HelmEstimate) == 0x50);

// ---- water in the hull
struct Leaks {
    u32 vtable, unknown04;
    float mostPerSecond;                                                     // through one leak
    float displacement;                                                      // ? times a setting = the water that sinks the ship
    Ref<struct Ship> ship;
    s32 count;
    Ref<float> leak, water;                                                  // count each: litres per second / 15 ?, the water that came in
    Ref<Vec3> places;                                                        // count, on the ship
    u8 hasWater, unknown25[3];
    float waterSum, leakSum;
};
static_assert(sizeof(Leaks) == 0x30);

// ---- repair
enum RepairChoice : s32 { kRepairHull = 0, kRepairFailures = 1, kRepairWeapons = 2, kRepairFire = 3, kRepairWater = 4 };        // what the crew does first
struct Failure {                                                             // something is broken until the seconds are over
    s32 kind;
    String name;
    float secondsLeft;
};
static_assert(sizeof(Failure) == 0x10);
enum HullPart : s32 { kRudder = 5, kEngine = 6, kMagazine = 8 };             // ? kinds of failures with a place on the hull
struct HullSpot { Vec3 place; u8 isKnown, unknown0D[3]; };
struct Repair {
    Ref<struct Ship> ship;
    u32 unknown04;
    Ref<Counted<CountedObject>> fires, firesEnd, firesLimit;                 // effects, kFireEffects of them
    Vector<Failure> failures;
    s32 first;                                                               // RepairChoice
    float hullRate, waterRate, fireRate;                                     // ? health lost per second of the two dangers
    float water, fire;                                                       // how long they go on, seconds
    float fireSum, waterSum;                                                 // ? since they began
    u8 isReported, hullIsRepaired, failuresAreRepaired, unknown47;
    HullSpot magazine, engine, rudder;                                       // ? which is which
};
static_assert(sizeof(Repair) == 0x78);
constexpr int kFireEffects = game::limits::kFireEffects, kRepairKinds = game::limits::kRepairKinds;
using RepairLevels = s32[kRepairKinds];

// ---- classes
struct DamageSection { u32 unknown00; s32 part, section; Vec3 place; u32 unknown18[6]; };
static_assert(sizeof(DamageSection) == 0x30);
struct HullModel { union { FIELD(0x28, Box, box); }; };
struct BuildingClass {                                                       // the class of every unit with health
    union {
        FIELD(0x01C, Ref<DamageSection>, sections);
        FIELD(0x020, Ref<DamageSection>, sectionsEnd);
        FIELD(0x048, float, health);
        FIELD(0x04C, float, armour);
        FIELD(0x050, Ref<HullModel>, model);
        FIELD(0x070, u32, createMessage);
        FIELD(0x0A0, float, length);
        FIELD(0x0A4, float, width);
        FIELD(0x0A8, float, height);
        FIELD(0x0B0, float, mass);                                           // ?
        FIELD(0x0D0, u8, canRepair);
        FIELD(0x500, float, topSpeed);
        FIELD(0x4F8, float, turnRate);
        FIELD(0x504, float, speedingUp);                                     // metres per second per second, when the engine gives more
        FIELD(0x508, float, acceleration);                                   // the same when the ship has to lose speed (accelerationOf: with the crew's help)
        FIELD(0x510, float, shallowLimitA);                                  // ? one of them above 0: a wreck that keeps standing, a submarine that stays up
        FIELD(0x514, float, shallowLimitB);
        FIELD(0x520, float, turnRadius);
        FIELD(0x560, NavigationLayers, navigationLayers);                              // one per depth level
        FIELD(0x6E0, u32, piecesA);                                          // the two lists of what the hull breaks into
        FIELD(0x6E4, u32, piecesAEnd);
        FIELD(0x700, u32, piecesB);
        FIELD(0x704, u32, piecesBEnd);
        FIELD(0x7A0, s32, torpedoStock);
        FIELD(0x824, float, diveAcceleration);                               // submarines, metres and seconds
        FIELD(0x82C, float, diveSettleSeconds);                              // ? the vertical speed eases off within this time of the depth wanted
        FIELD(0x830, float, riseSpeed);
        FIELD(0x834, float, diveSpeed);
    };
};

// ---- ships
struct Watcher { u32 unknown00[5]; Ref<Unit> target; };                     // hears of the end of its target
static_assert(sizeof(Watcher) == 0x18);
constexpr int kLaunchSlots = game::limits::kLaunchSlots;
using LaunchSlots = Watcher[kLaunchSlots];
struct Avoidance { float value[7]; u32 unknown1C; u8 isDefault; };          // ? first part of the driver: distances to others
enum BorderState : s32 { kInside = 1, kWarned = 2, kMustLeave = 3 };
struct Look { u32 unknown00[4]; };
struct Contact { u8 isActive, unknown01[3]; float secondsLeft; u32 unknown08[4]; };
constexpr int kContacts = game::limits::kShipContacts, kOrderSlots = 2;
using Contacts = Contact[kContacts];
struct OrderSlot { u32 unknown00[19]; u8 isNew, unknown4D[3]; u32 unknown50; };
static_assert(sizeof(OrderSlot) == 0x54);
using OrderSlots = OrderSlot[kOrderSlots];
struct SceneNode { union { FIELD(0x5C, u8, flags); FIELD(0xF0, Matrix, world); }; };         // flags 2: world is up to date
struct HullLooks { union { FIELD(0x16C, Ref<Look>, looks); FIELD(0x170, Ref<Look>, looksEnd); }; };        // intact, damaged .., destroyed
struct Living : Unit {                                                       // everything with health: ships, planes, buildings, guns
    using Base = Unit;
    union {
        MORE(0x2E8, s32, lastAttacker);                                      // ? -1: nobody, it is whole again
        MORE(0x308, float, endTime);                                         // it leaves the game then
        MORE(0x310, u8, vehiclePart);                                        // the second base class starts here
        MORE(0x340, float, cheatSpeed);                                      // above 0: its time runs that much faster
        MORE(0x348, Ref<Ref<void>>, parts);
        MORE(0x34C, Ref<Ref<void>>, partsEnd);
        MORE(0x354, Ref<BuildingClass>, vehicleClass);
        MORE(0x35C, s32, numbering);                                         // the number painted on the hull
        MORE(0x360, Ref<HullLooks>, wholeBody);                              // the model as one thing that can be hit
        MORE(0x368, float, armour);
        MORE(0x36C, float, fullHealth);
        MORE(0x370, float, health);
        MORE(0x374, s32, healthSent);                                        // 0 .. 255, what the other machines know
        MORE(0x378, u8, repairs);
    };
};
struct Ship : Living {
    using Base = Living;
    union {
        MORE(0x4A4, Ref<void>, modelNode);
        MORE(0x52C, float, shadowFactor);
        MORE(0x724, Ref<void>, sceneValues);                                 // ? a copy, kept when the scene gives a lowest level of the crew
        MORE(0x520, u8, isHeldByPlayer);                                     // ?
        MORE(0x538, Ref<BuildingClass>, shipClass);
        MORE(0x53C, LaunchSlots, launched);                        // planes that it has sent
        MORE(0x62C, u8, isLaunching);
        MORE(0x630, s32, lastLaunched);
        MORE(0x634, u32, lockedWeapons);
        MORE(0x638, s32, catapultStock);
        MORE(0x6A4, Vec3, placeBefore);                                      // ?
        MORE(0x6EC, s32, borderState);
        MORE(0x6F0, float, borderSeconds);                                   // until it has left
        MORE(0x6F8, float, artilleryPause);                                  // seconds until the next gun may fire
        MORE(0x6FC, float, torpedoPause);
        MORE(0x72C, u8, dockPart);                                           // what carries a repair zone
        MORE(0x738, Ref<void>, director);
        MORE(0x73C, Ref<Avoidance>, driver);
        MORE(0x740, Ref<void>, pilot);
        MORE(0x768, Contacts, contacts);                                     // ?
        MORE(0x824, u8, hasContacts);
        MORE(0x828, float, sinkingSeconds);
        MORE(0x82C, float, underWaterSeconds);                               // bow and stern
        MORE(0x838, Helm, helm);
        MORE(0x9C0, float, topSpeed);
        MORE(0x9D4, float, mass);
        MORE(0x9D8, float, enginePower);                                     // 1 = whole
        MORE(0x9DC, float, steeringPower);
        MORE(0x9E4, u8, steeringIsJammed);
        MORE(0x9E5, u8, engineIsJammed);
        MORE(0xA98, OrderSlots, orderSlots);                                 // ?
        MORE(0xB40, s32, orderSlot);
        MORE(0xA14, Ref<Ref<CountedObject>>, smokes);
        MORE(0xA18, s32, smokeCount);
        MORE(0xA20, Repair, repair);
        MORE(0xBCC, float, wakePause);                                       // ?
        MORE(0xBD0, u8, wake);
        MORE(0xFAC, HelmEstimate, estimate);
        MORE(0x100C, float, warningSeconds);                                 // until the next warning
        MORE(0x1018, Ref<void>, body);                                       // of the physics
        MORE(0x1011, u8, touchesLand);                                       // ?
        MORE(0x102C, float, turnAssistSeconds);
        MORE(0x1034, float, accelerationAssistSeconds);
        MORE(0x1050, float, heading);
        MORE(0x1030, float, turnAssist);                                     // share of the crew's skills, 0 = none
        MORE(0x1038, float, accelerationAssist);
        MORE(0x104C, s32, spareTorpedoes);
        MORE(0x10D0, float, sinceHit);
        MORE(0x10D4, Leaks, leaks);
        MORE(0x1124, float, landingPause);                                   // ?
        MORE(0x1128, float, unknownPause);
        MORE(0x1130, s32, stepsToLaunch);                                    // ? a new ship of a shipyard gets its first order then
        MORE(0x1158, float, formationPause);                                 // until the places in the formation are given anew
        MORE(0x112C, Ref<void>, repairZone);                                 // the dock it lies in
        MORE(0x1134, RepairLevels, repairLevels);                       // 0: crew without a task
        MORE(0x1150, float, dockFactor);                                     // ?
        MORE(0x1154, float, rearmSeconds);
    };
};
enum DepthLevel : s32 { kSurface = 0, kPeriscopeDepth = 1, kDeep = 2, kDeepest = 3 };
enum PeriscopeState : s32 { kPeriscopeBroken = 2 };
struct Submarine : Ship {
    using Base = Ship;
    union {
        MORE(0x1200, Depths, depths);                                      // heights (below 0) for the levels
        MORE(0x1214, Ref<void>, periscopeNode);
        MORE(0x1228, Counted<CountedObject>, periscopeWake);                 // ?
        MORE(0x122C, s32, periscopeState);
        MORE(0x1230, float, periscopeHeight);
        MORE(0x1234, u8, periscopeIsOut);
        MORE(0x1235, u8, periscopeIsForced);
        MORE(0x1188, Ref<void>, risingFoam);                                 // ? two nodes of the water that runs off
        MORE(0x118C, Ref<void>, deckFoam);
        MORE(0x1190, Ref<SceneNode>, foamParent);
        MORE(0x1194, Matrix, foamPose);
        MORE(0x11D4, Vec3, lastPlace);
        MORE(0x11E0, Vec3, lastCamera);
        MORE(0x11EC, u8, foamFades);
        MORE(0x11ED, u8, isRising);
        MORE(0x11F0, float, foamSeconds);                                    // left
        MORE(0x11F4, float, foamTime);                                       // in all
        MORE(0x11F8, float, foamHeight);
        MORE(0x11FC, float, foamShare);                                      // ? 0 .. 1
        MORE(0x1210, Ref<void>, periscopeJoint);                             // of the physics
        MORE(0x1218, Vec3, periscopeTop);                                    // on its node
        MORE(0x1224, Ref<void>, periscopeDebris);
        MORE(0x1238, s32, soundingStep);                                     // of kSoundings
        MORE(0x123C, float, lowestHeight);                                   // the ground around it, or what the hull stands
        MORE(0x1240, float, riseAhead);                                      // ? how fast the ground comes up, metres per second
        MORE(0x1244, float, riseBehind);
        MORE(0x1248, float, nextLowestHeight);                               // the same three of the round that is not over yet
        MORE(0x124C, float, nextRiseAhead);
        MORE(0x1250, float, nextRiseBehind);
        MORE(0x1254, float, periscopeMendTime);                              // 0: at once
        MORE(0x1258, float, periscopeSeconds);                               // of the game, faster when the crew mends failures first
        MORE(0x125C, float, periscopeBrokenSeconds);
        MORE(0x1268, s32, depthLevel);
        MORE(0x126C, u8, diveRestarts);                                      // ? once: the sinking speed starts again from the present one (hydro.cpp)
        MORE(0x1270, float, diveForce);                                      // ? "sullyesztoEro"
        MORE(0x1278, u8, headsForSurface);                                   // ? set while its level is the surface (hydro.cpp)
        MORE(0x1274, float, unknown1274);
        MORE(0x1279, u8, hasCatapult);                                       // ?
        MORE(0x127C, float, air);                                            // 1 = full
        MORE(0x1280, u8, airIsUnlimited);
        MORE(0x1281, u8, needsAir);
    };
};

// ---- the hull as the physics sees it
struct HullBody {                                                            // UnitParts of the scripts
    union {
        FIELD(0x1C, Ref<Submarine>, ship);                                   // of any kind
        FIELD(0x14, u8, isHeld);                                             // no water forces: speed and spin are kept at 0 (hydro.cpp)
        FIELD(0x2C, Ref<void>, physics);
        FIELD(0x64, u8, isSolid);
        FIELD(0x68, Vec3, floodForce);                                       // weight of the water in the hull, of the last step (hydro.cpp)
        FIELD(0x74, Vec3, floodTorque);                                      // and its turn about the middle of the ship
        FIELD(0x80, float, rudder);                                          // where the rudder stands, -1 .. 1; follows the helm at 0.5 per second
        FIELD(0x378, Vec3, pendingForce);                                    // what the water gives in this step, before it goes to the body
        FIELD(0x384, Vec3, pendingTorque);
        FIELD(0x398, float, divePitch);                                      // of a submarine: nose up or down while it changes depth
        FIELD(0x310, Ref<float>, partStrength);                              // below 0: it is off
        FIELD(0x314, Ref<float>, partStrengthEnd);
        FIELD(0x354, Ref<void>, wreck);                                      // only of a piece that sinks on its own ?
        FIELD(0x390, float, periscopeBase);                                  // ?
        FIELD(0x394, Ref<void>, periscopeJoint);
    };
};
struct Shape { union { FIELD(0x030, u8, groups); FIELD(0x208, Ref<Shape>, next); }; };        // one convex piece; groups = what it collides with

// ---- a hit
struct SplashPart { s32 part, section; u32 unknown08; float distance; };    // one part of the target near the burst
struct Hit {
    union {
        FIELD(0x04, Ref<Unit>, shooter);
        FIELD(0x08, Vec3, place);
        FIELD(0x14, float, hullDamage);
        FIELD(0x30, s32, part);
        FIELD(0x34, s32, section);                                           // below 0: it only burst nearby
        FIELD(0x4C, float, valueA);                                          // ? seconds or strength of fire and leak
        FIELD(0x50, float, valueB);
        FIELD(0x24, float, radius);
        FIELD(0x28, float, splashDamage);
        FIELD(0x2C, u8, isFullDamage);                                       // everything within the radius gets all of it
        FIELD(0x3C, Ref<SplashPart>, parts);
        FIELD(0x40, s32, partCount);
    };
};

// how the water brakes a hull that moves through it: per element, linear and square in its speed. One for each HullKind
struct WaterDrag {
    float downLinear, downSquare, upLinear, upSquare;                        // moving down, moving up
    float sideLinear, sideSquare, aheadLinear;                               // sideways, along the hull
    float unknown1C[4];
    float depthPower;                                                        // the drag grows with (depth / height of the element) to this power: 0.5, 1 or 2
    float unknown30[2];
};
static_assert(sizeof(WaterDrag) == 0x38);
enum HullKind : s32 { kShipHull = 0, kBoatHull = 1, kSubmarineHull = 2, kHullKinds = 3 };        // a boat weighs less than 100 (tonnes)
using WaterDrags = WaterDrag[kHullKinds];
struct Settings {                                                            // the game's table of rules, filled from scripts\datatables
    union {
        FIELD(0x160, Distances, avoidance);
        FIELD(0x220, float, turnAssistBelow);                                // rudder, 0 .. 1
        FIELD(0x224, float, turnAssistFactor);
        FIELD(0x228, float, accelerationAssist);
        FIELD(0x22C, float, borderMargin);                                   // metres behind the border: the ship leaves at once
        FIELD(0x230, float, borderSeconds);
        FIELD(0x234, float, borderWarningPause);
        FIELD(0x3AC, float, fireDamage);
        FIELD(0x3B0, float, waterDamage);
        FIELD(0x3F4, float, sunkHeight);                                     // bow and stern below it: the wreck is gone
        FIELD(0x430, float, formationPause);
        FIELD(0x4B4, float, submergedSpeed);                                 // factor
        FIELD(0x4C4, float, periscopeMendSeconds);
        FIELD(0x72C, Ref<CountedObject>, wreckBubbles);                      // ? effects
        FIELD(0x730, Ref<CountedObject>, wreckFoam);
        FIELD(0x3B4, float, hullRepair);                                     // share of the full health per second
        FIELD(0x3B8, float, weaponRepair);
        FIELD(0x3C8, float, waterFirst);                                     // ? factors when the crew does one thing first
        FIELD(0x3CC, float, fireFirst);
        FIELD(0x3D0, float, failuresFirst);
        FIELD(0x3D4, float, hullFirst);
        FIELD(0x3D8, float, weaponsFirst);
        FIELD(0x404, float, floodedShare);                                   // of the displacement: so much water and the ship is gone
        FIELD(0x4E0, WaterDrags, waterDrag);                                 // by HullKind
        FIELD(0x588, float, boatTurnHeel);                                   // a torpedo boat leans into its turn this much
        FIELD(0x438, float, turnFastFactor);                                // of all ships; the end of the next curve
        FIELD(0x43C, float, turnFastSpeed);                                  // the radius grows with the speed: three points of a curve
        FIELD(0x440, float, turnSlowFactor);
        FIELD(0x444, float, turnSlowSpeed);
        FIELD(0x448, float, turnMiddleFactor);
        FIELD(0x44C, float, turnMiddleSpeed);
        FIELD(0x46C, float, mostRepairPoints);
        FIELD(0x494, float, dockFactor);
        FIELD(0x498, float, dockRearmSeconds);
        FIELD(0x590, float, torpedoRoll);
        FIELD(0x594, float, torpedoRollPower);                               // ? the larger, the less the mass counts
        FIELD(0x65C, float, breakUpChance);
    };
};
}  // namespace ships
