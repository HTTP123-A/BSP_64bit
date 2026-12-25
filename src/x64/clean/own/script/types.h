// types.h - the game's objects as the script functions see them. The memory is the game's, so every field has a fixed place:
//   FIELD(0x54, int32_t, side);    one line per field, any order; a newly found field is just one more line. An array needs a name for its type (see Planes).
// Names come from the script functions that read or write the field; "?" = guessed from its use.
#pragma once
#undef BSP_X86                                                               // the sources of lua_cpp have their own x64 branch
#include "../shared/containers.h"
#include "../shared/strings.h"
#include "lua_types.h"
#include "../exe/addresses.h"
#include "../shared/views.h"
#include "own/ships/role_state.h"

namespace script {
using lua_cpp::CommandTarget; using lua_cpp::LuaObject; using lua_cpp::LuaState; using lua_cpp::LuaValue; using game::Ref; using game::String; using game::Vec3;
using lua_cpp::field; using lua_cpp::global; using lua_cpp::ptr;

// Calls into the game with a checked result type:  thiscall<float, 0x923BE0>(unit)  vcall<void, 0x1AC>(unit, damage)
template <class R, class... A> R callAt(uint32_t function, const void* self, uint32_t second, A... a) {
    if constexpr (std::is_same_v<R, float>) return game::callFloat(function, self, {game::Word(a)...});
    else return game::callRegisters<R>(function, self, second, {game::Word(a)...});
}
template <class R, uint32_t ADDRESS, class... A> R thiscall(const void* self, A... a) { return callAt<R>(ADDRESS, self, 0, a...); }
template <class R, uint32_t ADDRESS, class... A> R stdcall_(A... a) { return callAt<R>(ADDRESS, nullptr, 0, a...); }
template <class R, uint32_t ADDRESS, class... A> R cdecl_(A... a) { return callAt<R>(ADDRESS, nullptr, 0, a...); }
template <class R, uint32_t ADDRESS, class... A> R fastcall(const void* self, uint32_t second, A... a) { return callAt<R>(ADDRESS, self, second, a...); }
template <class R, uint32_t OFFSET, class... A> R vcall(const void* self, A... a) { return callAt<R>(*ptr<uint32_t>(*static_cast<const uint32_t*>(self) + OFFSET), self, 0, a...); }

// All fields of an object share one union. FIELD: in an object of its own; MORE: in a class that adds fields behind those of Base.
#define MORE(offset, type, name) struct { uint8_t before_##name[(offset) - sizeof(Base)]; type name; }

struct Matrix { float right[4], up[4], forward[4]; Vec3 place; float one; };  // metres, y = height
static_assert(sizeof(Matrix) == 64);
inline const Vec3& axis(const float (&row)[4]) { return *reinterpret_cast<const Vec3*>(row); }
constexpr Matrix kNoTurn = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0}, 1};
struct Box { Vec3 low, high; };

enum class Kind : int32_t {                                                  // what Unit::is() can be asked; a thing is of several kinds at once. ? most words
    Anything = 1, Networked = 2, Damageable = 4, WithHealth = 5, Ship = 6, Submarine = 8, AirfieldShip = 9, Plane = 0xF, LevelBomber = 0x10, GunPlane = 0x17, Squadron = 0x18, Group = 0x1A,
    CommandBuilding = 0x1C, Device = 0x1E, Gun = 0x20, DepthChargeRack = 0x24, Bullet = 0x29, Bomb = 0x2A, Torpedo = 0x2B, Stationary = 0x36, Cloud = 0x3D, Airfield = 0x45 };

// ---- parts of a ship
struct WeaponClass { union { FIELD(0x80, int32_t, type); }; };
enum WeaponType : int32_t { kTorpedoTube = 7, kDepthCharges = 8 };
struct ShipDriver {                                                          // steers a ship along its orders
    union {
        FIELD(0x20, uint8_t, mayDiveDeep);
        FIELD(0x21, uint8_t, keepsItsDistance);
        FIELD(0x24, float, speedLimit);                                      // metres per second, 0 or more
        FIELD(0x28, float, speedLimitSetAt);                                 // game time
    };
};
struct ShipOrders { union { FIELD(0x11, uint8_t, enabled); }; };
struct HullPoint { union { FIELD(0x14, float, draught); uint8_t size[0x24]; }; };
static_assert(sizeof(HullPoint) == 0x24);
struct ShipClass {
    union {
        FIELD(0x0A0, float, length);
        FIELD(0x0A4, float, width);
        FIELD(0x500, float, cruiseSpeed);
        FIELD(0x52C, Ref<HullPoint>, hullPoints);
        FIELD(0x530, Ref<HullPoint>, hullPointsEnd);
    };
};
struct UnitParts {                                                           // hull, hit zones and the body of the physics
    union {
        FIELD(0x014, uint8_t, physicsOff);
        FIELD(0x02C, Ref<void>, collisionShape);
        FIELD(0x084, float, waterWhenSunk);                                  // ?
        FIELD(0x370, int32_t, breakPointA);                                  // ? both set: the hull can break in two
        FIELD(0x374, int32_t, breakPointB);
    };
};
struct Command { uint32_t vtable; };                                         // kind of an order
struct WeaponDirector;                                                       // fires the weapons of a unit and keeps its orders (weapons/director/state)
struct TargetInfo { union { FIELD(0x1D4, uint8_t, untouchable); }; };
struct Formation {
    union {
        FIELD(0x14, Ref<struct Unit>, leader);
        FIELD(0x4F8, int32_t, memberCount);
        FIELD(0x500, int32_t, shape);
    };
};

// ---- units
struct Unit {                                                                // everything a script can hold
    union {
        FIELD(0x038, Ref<Unit>, nextInWorld);
        FIELD(0x03C, Ref<Unit>, parent);                                   // it moves with this one
        FIELD(0x044, Ref<Unit>, nextPart);                                 // parts of one unit
        FIELD(0x048, Ref<Unit>, firstPart);                                // guns and other things on it
        FIELD(0x054, int32_t, side);
        FIELD(0x058, int32_t, nation);
        FIELD(0x05D, uint8_t, isDead);
        FIELD(0x05E, uint8_t, isRemoved);
        FIELD(0x074, Matrix, placeInParent);
        FIELD(0x0C8, uint8_t, worldIsFresh);
        FIELD(0x0CC, Matrix, world);                                         // read it through place() or matrix()
        FIELD(0x10C, uint8_t, inverseIsFresh);
        FIELD(0x110, Matrix, inverse);
        FIELD(0x188, int32_t, roleAvailable[1]);                             // ? one per role, kRoles in all: for whom it is open
        FIELD(0x1AC, int32_t, roleOwner[1]);
        FIELD(0x0C4, int32_t, kind);                                         // Kind of its own class
        FIELD(0x150, float, invincible);                                     // share of the health that cannot be lost
        FIELD(0x174, int16_t, number);                                       // the same on every machine; tostring(number) is its key in thisTable
        FIELD(0x178, String, scriptName);
        FIELD(0x1D8, Ref<char>, thinkFunction);                            // script function called again and again
        FIELD(0x1DC, uint8_t, thinkWaits);
        FIELD(0x1E0, float, thinkDelay);                                     // seconds
        FIELD(0x284, uint32_t, movedGroup);                                    // lives in units::RoleState::group (ships/role_state.h): formationOf()
    };
    bool is(Kind kind) const { return vcall<bool, 0x5C>(this, kind); }
    const Matrix& matrix() {
        if (worldIsFresh == 0) thiscall<void, ::game::exe::fn::entity::refreshWorld>(this);
        return world;
    }
    const Vec3& place() { return matrix().place; }
};
static_assert(sizeof(Unit) == 0x288);
inline Formation* formationOf(const Unit* unit) { return x32::gp<Formation>(::units::roleOf(unit).group); }   // its unit group, 0 = none

struct Fire { uint32_t vtable; int32_t zone, kind; };                        // ? words 1 and 2
struct Vehicle : Unit {                                                      // with health: ships, planes, buildings
    using Base = Unit;
    union {
        MORE(0x340, float, cheatSpeed);
        MORE(0x348, Ref<Ref<Fire>>, fires);
        MORE(0x34C, Ref<Ref<Fire>>, firesEnd);
        MORE(0x36C, float, fullHealth);
        MORE(0x378, uint8_t, repairs);
        MORE(0x358, int32_t, damageLook);                                    // which damaged model is shown
        MORE(0x360, Ref<struct VehicleClass>, vehicleClass);
        MORE(0x720, uint8_t, isDisabled);                                    // ? "inferior": a part of a bigger unit
    };
};
struct Ship : Unit {
    using Base = Unit;
    union {
        MORE(0x358, int32_t, damageLook);
        MORE(0x538, Ref<ShipClass>, shipClass);
        MORE(0x738, Ref<WeaponDirector>, director);
        MORE(0x73C, Ref<ShipDriver>, driver);
        MORE(0x740, Ref<ShipOrders>, orders);
        MORE(0x114C, float, repairDelay);                                    // seconds until the repair goes on
        MORE(0xA20, uint8_t, failures);                                      // the failures begin here
        MORE(0x1014, float, manoeuvrability);
        MORE(0x101C, float, artilleryPower);                                 // shares of the fire power that are left
        MORE(0x1020, float, flakPower);
        MORE(0x1024, float, torpedoPower);
        MORE(0x1028, float, depthChargePower);
        MORE(0x10D4, uint8_t, leaks);                                        // the leaks begin here
    };
};
struct Submarine : Unit {
    using Base = Unit;
    union {
        MORE(0x1214, int32_t, cannotSurface);                                // ?
        MORE(0x122C, int32_t, diveState);                                    // ? 2 = free to go up
        MORE(0x1235, uint8_t, periscopeForced);
        MORE(0x127C, float, airSupply);
        MORE(0x1280, uint8_t, unlimitedAir);
    };
};
struct Torpedo : Unit { using Base = Unit; union { MORE(0x3BC, Ref<Unit>, launcher); }; };
struct Device : Unit {                                                       // a part of a unit: gun, tube, rack, catapult
    using Base = Unit;
    union {
        MORE(0x310, uint32_t, entityVtable);                                 // its second base class starts here
        MORE(0x38C, int32_t, index);                                         // number in the data of the unit
        MORE(0x3F4, Ref<WeaponClass>, weapon);
    };
};
struct Gun : Device {
    using Base = Device;
    union {
        MORE(0x400, float, turn);                                            // ? radians
        MORE(0x404, float, elevation);
        MORE(0x448, int32_t, barrels);
    };
};
struct Animated : Unit {                                                     // a unit with a running animation
    using Base = Unit;
    union {
        MORE(0x70C, uint8_t, isRunning);
        MORE(0x710, float, startedAt);
        MORE(0x714, String, name);
    };
};
struct CommandBuilding : Unit {
    using Base = Unit;
    union {
        MORE(0x770, int32_t, level);
        MORE(0x7A4, int32_t, captureValue);
    };
};
struct SpawnPoint : Unit { using Base = Unit; union { MORE(0x340, uint8_t, isActive); }; };
struct LandConvoy : Unit {
    using Base = Unit;
    union {
        MORE(0x344, uint32_t, path);
        MORE(0x368, float, speed);
        MORE(0x3A8, uint8_t, isStopped);
    };
};
struct GameCamera : Unit {};

// ---- planes
enum LandingState : int32_t { kRollingOut = 1, kStanding = 2, kGoingAround = 4 };      // ?
struct BombBay { uint8_t isReady, unknown1[7]; };
struct Plane : Unit {
    using Base = Unit;
    union {
        MORE(0x340, float, cheatSpeed);
        MORE(0x72C, uint32_t, pilotVtable);                                  // the part that flies it starts here
        MORE(0x840, float, wander);                                          // how much it strays from its place
        MORE(0x844, uint8_t, wanders);
        MORE(0x900, int32_t, landingState);
        MORE(0x904, uint8_t, isLanding);
        MORE(0x6B8, int32_t, kamikazeDummy);                                 // ? number of the dummy it stands for
        MORE(0xC54, int32_t, equipment);
        MORE(0x96C, int32_t, ordnance);
        MORE(0x998, float, yawControl);                                      // -1 .. 1
        MORE(0x99C, float, pitchControl);
        MORE(0x9A0, float, rollControl);
        MORE(0x9A4, float, powerControl);
        MORE(0x9A8, float, targetRoll);
        MORE(0x9AC, float, targetPitch);
        MORE(0x9B0, int8_t, gunFire);                                        // 1 = fires, -1 = does not, 0 = decides itself
        MORE(0x9C0, BombBay, bombBays[1]);                                   // one per simulation step, see currentStep()
        MORE(0x9D4, Ref<struct Squadron>, squadron);
        MORE(0x538, Ref<struct VehicleClass>, planeClass);                  // its class (script/orders.cpp bombsLevel)
    };
};
enum Avoidance : uint32_t { kAvoidsTerrain = 1, kAvoidsVehicles = 2, kAvoidsGunfire = 4 };
struct Squadron : Unit {
    using Base = Unit;
    static constexpr int32_t kMostPlanes = 5;
    using Planes = Ref<Plane>[kMostPlanes];
    union {
        MORE(0x360, uint8_t, playerMayLaunch);
        MORE(0x368, uint8_t, neverRetreats);
        MORE(0x379, uint8_t, playerSitsInGun);
        MORE(0x37C, float, attackHeightRoom);                                // ? 0.5 when a script sets the height
        MORE(0x384, float, releaseHeightRoom);
        MORE(0x388, float, travelSpeedRoom);
        MORE(0x38C, uint8_t, attackHeightFlag);                              // ? third argument of the script
        MORE(0x38E, uint8_t, releaseHeightFlag);
        MORE(0x38F, uint8_t, travelSpeedFlag);
        MORE(0x390, float, dropAllBelow);                                    // share of the health
        MORE(0x398, float, attackHeight);
        MORE(0x39C, float, releaseHeight);
        MORE(0x3A0, float, travelSpeed);
        MORE(0x3A4, uint32_t, avoids);                                       // Avoidance
        MORE(0x3A8, uint8_t, bombsInOldStyle);
        MORE(0x3AA, uint8_t, hasAttackHeight);
        MORE(0x3AB, uint8_t, hasReleaseHeight);
        MORE(0x3AC, uint8_t, hasTravelSpeed);
        MORE(0x3AD, uint8_t, heightReached);                                 // ?
        MORE(0x3AE, uint8_t, forcedRelease);
        MORE(0x3B0, uint8_t, hasLanded);
        MORE(0x3B4, Ref<Unit>, landedOn);
        MORE(0x3CC, int32_t, planeCount);
        MORE(0x3D0, Planes, planes);                                   // the first one leads
    };
    Plane* plane(int32_t i) const { return i >= 0 && i < planeCount && i < kMostPlanes ? planes[i].get() : nullptr; }
    const Ref<Plane>* begin() const { return planes; }
    const Ref<Plane>* end() const { return planes + std::clamp(planeCount, 0, kMostPlanes); }
};

struct Group : Unit { using Base = Unit; union { MORE(0x394, game::Vector<Ref<Unit>>, members); }; };

// ---- airfields and carriers: the part that keeps the planes
struct VehicleClass {
    union {
        FIELD(0x070, int32_t, number);
        FIELD(0x134, int32_t, squadronSize);
        FIELD(0x160, Ref<struct ModelInfo>, model);
    };
};
enum SlotState : int32_t { kSlotInAir = 2, kSlotPreparing = 5, kSlotReady = 6 };       // ?
struct HangarSlot {
    union {
        FIELD(0x10, int32_t, ordnance);                                      // ?
        FIELD(0x28, Ref<Squadron>, squadron);
        FIELD(0x2C, int32_t, state);
        FIELD(0x34, uint8_t, launchesNow);
        uint8_t size[0x58];
    };
};
static_assert(sizeof(HangarSlot) == 0x58);
struct AirBase {
    union {
        FIELD(0x20, int32_t, planeSize);                                     // ? 1 = small planes, 2 = any
        FIELD(0x4C, Ref<HangarSlot>, slots);
        FIELD(0x50, int32_t, slotCount);
        FIELD(0x58, int32_t, planeLimit);
        FIELD(0x7C, Ref<Unit>, owner);
        FIELD(0xE0, uint8_t, orderA);                                        // ? the two switches and the number of SetAirbaseOrders
        FIELD(0xE1, uint8_t, orderB);
        FIELD(0xE4, int32_t, orderNumber);
    };
};

struct ModelInfo { union { FIELD(0x0C, Ref<void>, shape); }; };

// ---- the game
struct UnitNode { Ref<UnitNode> next, previous; Ref<Unit> unit; };
struct UnitList { int32_t count; Ref<UnitNode> last, first; };
constexpr int32_t kWreckList = 88, kTorpedoList = 43, kKamikazeList = 23;
struct UnitChain { Ref<Unit> first; };
struct Waters { union { FIELD(0x08, Ref<void>, shallow); }; };
struct World {
    union {
        FIELD(0x04, Ref<UnitChain>, everything);                             // linked by nextInWorld
        FIELD(0x34C, Ref<Waters>, waters);
        FIELD(0x08, Ref<UnitChain>, projectiles);                          // linked by nextPart
        FIELD(0x18, UnitList, lists[1]);                                     // one per class of objects, 97 in all
    };
};
struct Player {                                                              // one of the 8 places of a game
    union {
        FIELD(0x08, uint8_t, isUsed);
        FIELD(0x09, uint8_t, isComputer);
        FIELD(0x0A, uint8_t, isComputerShown);                               // ?
        FIELD(0x0B, uint8_t, isElsewhere);                                   // plays on another machine
        FIELD(0x1C, int32_t, index);
        FIELD(0x28, int32_t, side);
        FIELD(0x2C, int32_t, computerLevel);
        FIELD(0x50, int32_t, connection);                                    // ? 0 = none
        FIELD(0x58, char, name[1]);
    };
};
constexpr int32_t kPlayers = 8, kRoles = 9;
struct SceneCamera { union { FIELD(0x5C, uint32_t, flags); FIELD(0xF0, Matrix, world); FIELD(0x1C4, float, viewAngle); }; };      // flags: 2 = world is up to date. ? viewAngle
struct ScoreRecord { union { int32_t isCompleted; FIELD(0x008, int32_t, kept008); FIELD(0x1E0, int32_t, missionScore); FIELD(0x250, int32_t, kept250); uint8_t size[0x284]; }; };
static_assert(sizeof(ScoreRecord) == 0x284);
struct Scoring {
    union {
        FIELD(0x1484, uint8_t, ignoresOwnLosses);
        FIELD(0x0004, ScoreRecord, players[1]);
        FIELD(0x1424, int32_t, player);                                      // ? whose mission it is
        FIELD(0x14A0, float, playTime);                                      // seconds
        FIELD(0x14A4, uint8_t, playTimeRuns);
        FIELD(0x14B0, uint8_t, isChanged[1]);                                // one per player
    };
};
struct CountdownAndTexts { union { FIELD(0x44, float, countdownSeconds); FIELD(0x48, float, countdownStart); }; };
struct ObjectiveSet;                                                         // the objectives of one player
struct MovieList { union { FIELD(0x19C, String, skipTo); }; };               // ? SetSkipMovie
struct Cloud { union { FIELD(0x1C4, float, visibility); }; };
struct CloudNode {                                                           // a node of the scene
    uint32_t vtable;
    union { FIELD(0x30, Ref<CloudNode>, firstChild); FIELD(0x38, Ref<CloudNode>, next); };
    bool isOf(uint32_t kind) const { return vcall<bool, 0xC>(this, kind); }
};
struct Clouds { union { FIELD(0x0C, Ref<CloudNode>, first); }; };
struct Colour { float red, green, blue, alpha; };                            // 0 .. 1
struct SceneLight { union { FIELD(0xF48, Colour, ambient); FIELD(0xFC8, Colour, diffuse); FIELD(0x1004, float, horizontal); FIELD(0x1008, float, vertical); }; };      // angles in radians
struct Warnings { union { FIELD(0xD0, uint8_t, isOff); FIELD(0xD4, uint8_t, offFor); FIELD(0x1A4, uint8_t, sensitiveUnits); }; };      // the spoken messages. Two sets of units start in it
struct Game {
    union {
        FIELD(0x0650, uint8_t, profile);                                     // the profile of the player starts here
        FIELD(0x06AC, int32_t, difficulty);
        FIELD(0x18CC, Ref<Player>, players[1]);
        FIELD(0x18EC, int32_t, localPlayer);
        FIELD(0x19FC, Ref<SceneCamera>, sceneCamera);
        FIELD(0x1FE4, int32_t, sessionMode);                                 // 0 = single player
        FIELD(0x2198, String, sceneName);                                    // ?
        FIELD(0x21A0, Ref<Scoring>, scoring);
        FIELD(0x0624, int32_t, hintsOff);                                    // ?
        FIELD(0x218C, uint8_t, objectivesFixed);                             // ?
        FIELD(0x19D0, uint8_t, noBoatFormations);
        FIELD(0x19D1, uint8_t, columnsNearIslands);
        FIELD(0x21A4, Ref<ObjectiveSet>, objectives[1]);                     // one per player
        FIELD(0x21C4, Ref<void>, weather);                                   // and the time of the day
        FIELD(0x21E0, Ref<MovieList>, movies);
        FIELD(0x21E4, Ref<void>, dialogs);
        FIELD(0x21E8, Ref<CountdownAndTexts>, texts);
        FIELD(0x05B0, uint8_t, allowedInputs);                               // ? a set of numbers starts here
        FIELD(0x05FC, Ref<struct SceneLight>, light);
        FIELD(0x0644, int32_t, isLoaded);                                    // ? above 0: the mission runs
        FIELD(0x06B4, Ref<struct ScoreSet>, missionScores);                  // ? the scores of all missions
        FIELD(0x06CC, uint8_t, unlocks);                                     // a set of names starts here
        FIELD(0x19E8, Ref<void>, atmosphere);
        FIELD(0x19EC, Ref<Clouds>, clouds);
        FIELD(0x19F0, Ref<struct Sea>, sea);
        FIELD(0x1A0C, uint8_t, missionLua);                                  // the Lua machine of the mission starts here
        FIELD(0x21D0, Ref<void>, traffic);
        FIELD(0x21D4, Ref<void>, markers);
        FIELD(0x21DC, Ref<void>, messageMaps);
        FIELD(0x19CC, Ref<World>, world);
        FIELD(0x1ED4, Ref<GameCamera>, camera);
        FIELD(0x1EF0, uint8_t, session);                                     // the network game
    };
};
struct FreeCamera { union { FIELD(0x74, Matrix, pose); }; };
struct FreeCameraScreen { union { FIELD(0x24, Ref<FreeCamera>, camera); }; };
struct SupportScreen { union { FIELD(0x04, uint8_t, isVisible); FIELD(0x2B4, int32_t, sodaSquadHack); }; };
struct SellScreen { union { FIELD(0x8C, uint8_t, sellableForced); }; };
struct MapScreen { union { FIELD(0x0C, Ref<void>, scene); FIELD(0x2C, int32_t, zoom); FIELD(0x78, uint8_t, arrows); }; };
struct ObjectivesScreen { union { FIELD(0x0C, uint8_t, toggleOff); }; };
struct TargetScreen { union { FIELD(0x08, Ref<Unit>, unit); }; };
struct LimboScreen { union { FIELD(0x04, uint8_t, isActive); }; };
struct Hud {                                                                 // the screens over the running mission
    union {
        FIELD(0x40, Ref<void>, selection);
        FIELD(0x98, Ref<void>, movieCamera);
        FIELD(0x9C, Ref<void>, movieCameraNew);
        FIELD(0x54, Ref<MapScreen>, map);
        FIELD(0x60, Ref<ObjectivesScreen>, objectives);
        FIELD(0xA0, Ref<void>, movieBars);
        FIELD(0xA4, Ref<void>, narrative);
        FIELD(0xB4, Ref<TargetScreen>, target);
        FIELD(0xC8, Ref<void>, counters);
        FIELD(0xE8, Ref<LimboScreen>, limbo);
        FIELD(0x64, Ref<SellScreen>, sell);
        FIELD(0x90, Ref<FreeCameraScreen>, freeCamera);
        FIELD(0xA8, Ref<void>, hints);
        FIELD(0xBC, Ref<SupportScreen>, support);
    };
};
}  // namespace script
