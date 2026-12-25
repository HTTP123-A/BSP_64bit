// game_types.h - the game's objects that guns, their crews and everything they fire work with.
// The memory is the game's, so places are fixed: unknownXXX fills the gap that starts at XXX, AT() checks a place when compiling.
// Found a new field? Name it here and split the gap. "?" behind a name = guessed from its use.
#pragma once
#include <initializer_list>
#include "gui_types.h"
#include "vector_math.h"

#define AT(TYPE, FIELD, OFFSET) static_assert(offsetof(TYPE, FIELD) == OFFSET)

namespace weapon_cpp {
using namespace gui;                                                         // Ptr32 (a 32-bit pointer in every build), Vec2, Vec3, NativeString, Vector
using Edx = int;                                                             // second register of the game's member functions, never used

template <class T> struct PtrArray { Ptr32<Ptr32<T>> data; int32_t count, capacity; };
struct Shared { uint32_t vtable; int32_t users; };                           // deleted when the last user lets go of it
struct EffectDescription : Shared {};
struct Effect : Shared { uint8_t unknown08, startedHere; };                  // ?

// ---- objects with a place in the world
enum ObjectKind : int32_t {                                                  // asked with isKind(); one object can be several kinds. ? words from use
    kUnit = 5, kShip = 6, kSubmarine = 8, kFlyingC = 12, kFlyingE = 14, kPlane = 15, kSquadron = 24, kPlaneGun = 33, kRemoteGun = 35,
    kSharedGun = 36, kTorpedo = 42, kPlatform = 68, kPlatformPart = 70, kRepaired = 105,
};
constexpr int32_t kNobody = 8;                                               // controllingPlayer: the computer

struct UnitClass;
struct Squadron;
struct Entity {
    uint32_t vtable;
    uint8_t unknown004[0x38];
    Ptr32<Entity> parent;
    uint8_t unknown040[0x14];
    int32_t side;
    uint32_t id;
    uint8_t inWorld;
    uint8_t dead;
    uint8_t unknown05E[0x2];
    uint8_t dying;
    uint8_t unknown061[0x13];
    Matrix local;                                                             // place and axes inside the parent
    uint8_t unknown0B4[0x14];
    uint8_t worldIsFresh;
    uint8_t unknown0C9[0x3];
    Matrix world;                                                             // use positionOf()
    uint8_t inverseIsFresh;
    uint8_t unknown10D[0x3];
    Matrix inverse;                                                           // turns directions of the world into its own axes
};
AT(Entity, vtable, 0x0); AT(Entity, parent, 0x3C); AT(Entity, side, 0x54); AT(Entity, id, 0x58); AT(Entity, inWorld, 0x5C); AT(Entity, dead, 0x5D);
AT(Entity, dying, 0x60); AT(Entity, local, 0x74); AT(Entity, worldIsFresh, 0xC8); AT(Entity, world, 0xCC); AT(Entity, inverseIsFresh, 0x10C);
AT(Entity, inverse, 0x110);
struct Actor : Entity {
    // units, guns, torpedoes
    uint8_t unknown150[0x20];
    uint32_t identityPart;                                                    // ? a base class with its own vtable
    uint16_t networkId;
    uint8_t unknown176[0xA];
    uint32_t value180;                                                        // ? copied into what a unit fires
    uint8_t cannotLaunch;                                                     // ?
    uint8_t unknown185[0x27];
    int32_t controllingPlayer;                                                // 0 .. 7, kNobody = the computer
    int32_t gunPlayer;                                                        // ? who fires the guns of a plane
};
AT(Actor, identityPart, 0x170); AT(Actor, networkId, 0x174); AT(Actor, value180, 0x180); AT(Actor, cannotLaunch, 0x184); AT(Actor, controllingPlayer, 0x1AC);
AT(Actor, gunPlayer, 0x1B0);
enum LockedWeapons : uint32_t { kLockGuns = 1, kLockArtillery = 2, kLockTorpedoes = 4, kLockDepthCharges = 8 };
struct Unit : Actor {
    uint8_t unknown1B4[0x298];
    float torpedoRange;                                                       // ships
    uint8_t unknown450[0xE8];
    Ptr32<UnitClass> cls;
    uint8_t unknown53C[0xF8];
    uint32_t lockedWeaponsMoved;                                              // (units::UnitState::lockedWeapons)
    uint8_t unknown638[0x4];
    float shellScatter;                                                       // factor for naval guns
    uint8_t unknown640[0x74];
    uint8_t silentGuns;                                                       // ?
    uint8_t unknown6B5[0x1F];
    float torpedoAhead;                                                       // ships: torpedoes are aimed this far ahead of the target's middle
    uint8_t unknown6D8[0x20];
    float pauses[2];                                                          // (units::Fire)
    uint8_t unknown700[0x20];
    uint8_t outOfAction;                                                      // ?
    uint8_t unknown721[0x3];
};
AT(Unit, torpedoRange, 0x44C); AT(Unit, cls, 0x538); AT(Unit, shellScatter, 0x63C); AT(Unit, silentGuns, 0x6B4);
AT(Unit, torpedoAhead, 0x6D4); AT(Unit, outOfAction, 0x720);
struct Ship : Unit {
    uint8_t unknown724[0x14];
    Ptr32<void> director;                                                     // chooses the targets of the weapons
};
AT(Ship, director, 0x738);
struct Submarine : Unit {
    uint8_t unknown724[0xAE0];
    float periscopeDepth;                                                     // ? torpedoes leave only near this height
};
AT(Submarine, periscopeDepth, 0x1204);
struct Runway {
    uint8_t unknown000[0x7C];
    Ptr32<Entity> carrier;
};
AT(Runway, carrier, 0x7C);
struct FlightDeck { uint32_t unknown00; Ptr32<Runway> runway; };             // ?
struct Plane : Unit {
    uint8_t unknown724[0x8];
    uint32_t wheels;                                                          // ? an object of its own, starts with its vtable
    uint8_t unknown730[0x1D8];
    float flightTime;                                                         // ? seconds since it left its base
    uint8_t unknown90C[0x8];
    float ledByPlayer;                                                        // ? above 0: its shots count for the squadron's first plane
    uint8_t unknown918[0xBC];
    Ptr32<Squadron> squadron;
    uint8_t unknown9D8[0x120];
    Vec3 turning;                                                             // radians per second around its axes
    uint8_t unknownB04[0xF0];
    Ptr32<FlightDeck> base;                                                   // ? where it started
    uint8_t unknownBF8[0x20];
    int32_t launchSteps;                                                      // ? above 0: it has just started
    uint8_t unknownC1C[0x1D8];
    Ptr32<void> pilot;                                                        // ? has a factor for the scatter of the guns
};
AT(Plane, wheels, 0x72C); AT(Plane, flightTime, 0x908); AT(Plane, ledByPlayer, 0x914); AT(Plane, squadron, 0x9D4); AT(Plane, turning, 0xAF8);
AT(Plane, base, 0xBF4); AT(Plane, launchSteps, 0xC18); AT(Plane, pilot, 0xDF4);
struct Squadron : Actor {
    uint8_t unknown1B4[0x218];
    int32_t planeCount;                                                       // (ai/units.h)
    Ptr32<Plane> leader, others[4];
};
AT(Squadron, planeCount, 0x3CC); AT(Squadron, leader, 0x3D0);

// ---- where a turret may turn and fire
enum SectorUse : uint32_t { kMayTurn = 1, kMayFire = 2 };
struct Sector { uint32_t allows; float yawMin, yawMax, pitchMin, pitchMax; };        // the sectors of a mount follow each other around the circle
struct Mount {
    uint8_t unknown000[0x3C];
    Ptr32<const Sector> sectors;
    int32_t sectorCount;
    uint8_t unknown044[0x8];
    Matrix frame;                                                             // where the gun stands on its unit
};
AT(Mount, sectors, 0x3C); AT(Mount, sectorCount, 0x40); AT(Mount, frame, 0x4C);
struct UnitClass {
    uint8_t unknown000[0x70];
    int32_t id;                                                               // its number in VehicleClass[]
    uint8_t unknown074[0x20];
    PtrArray<Mount> mounts;
};
AT(UnitClass, id, 0x70); AT(UnitClass, mounts, 0x94);

// ---- what is fired
enum ShotKind : int32_t {                                                    // ? words from the crews that fire them
    kBulletFirst = 1, kBulletLast = 3, kShellFirst = 4, kShellLast = 7, kTorpedoShot = 10, kDepthCharge = 11, kFlakShot = 16, kCrashingPlane = 17,
};
struct ShotClass {
    uint32_t vtable;
    uint8_t unknown004[0x4];
    int32_t kind;
    uint8_t unknown00C[0x14];
    uint8_t weightless;                                                       // does not fall
    uint8_t unknown021[0xB];
    Ptr32<EffectDescription> burstEffect;
    uint8_t unknown030[0x20];
    float speed;
    float lifeTime;                                                           // seconds
    float minRange;
    float timeFactor;                                                         // time runs faster for some shots
    float range;
    uint8_t unknown064[0xC];
    float burstRadius;                                                        // ? start of the damage data
    uint8_t ignoresSeaFloor;                                                  // ?
    uint8_t unknown075[0x37];
    float widthMin;
    float widthMax;                                                           // the line of flight is made this much wider for the hit test
    float burstDamageMin;
    float burstDamageMax;
    uint8_t unknown0BC[0x18];
    Ptr32<void> endEffect;
    float armingTime;                                                         // flak: it looks for planes after this
    float sinkSpeed;
    uint8_t unknown0E0[0x4];
    float swimSpeed;
    float turnRate;                                                           // torpedo: degrees per second
    uint8_t unknown0EC[0x4];
    float homingYawRate;                                                      // radians per second, 0 = it does not home
    float homingPitchRate;
};
AT(ShotClass, vtable, 0x0); AT(ShotClass, kind, 0x8); AT(ShotClass, weightless, 0x20); AT(ShotClass, burstEffect, 0x2C); AT(ShotClass, speed, 0x50);
AT(ShotClass, lifeTime, 0x54); AT(ShotClass, minRange, 0x58); AT(ShotClass, timeFactor, 0x5C); AT(ShotClass, range, 0x60); AT(ShotClass, burstRadius, 0x70);
AT(ShotClass, ignoresSeaFloor, 0x74); AT(ShotClass, widthMin, 0xAC); AT(ShotClass, widthMax, 0xB0); AT(ShotClass, burstDamageMin, 0xB4);
AT(ShotClass, burstDamageMax, 0xB8); AT(ShotClass, endEffect, 0xD4); AT(ShotClass, armingTime, 0xD8); AT(ShotClass, sinkSpeed, 0xDC);
AT(ShotClass, swimSpeed, 0xE4); AT(ShotClass, turnRate, 0xE8); AT(ShotClass, homingYawRate, 0xF0); AT(ShotClass, homingPitchRate, 0xF4);
struct Ammunition {                                                          // one kind of ammunition of a gun
    uint32_t unknown00;
    float scatter;                                                           // radians
    uint32_t unknown08;
    Ptr32<EffectDescription> fireEffect, steadyFireEffect, playerFireEffect; // ? the last only for the local player's gun
    uint32_t steadyFeel;                                                     // ? vibration of the pad
    float cameraShake;
    uint8_t unknown20[8];
    float reloadMin, reloadMax, barrelPause;
    Ptr32<ShotClass> shot;
    uint8_t unknown38[0x10];
};
static_assert(sizeof(Ammunition) == 0x48);
AT(Ammunition, fireEffect, 0xC); AT(Ammunition, cameraShake, 0x1C); AT(Ammunition, reloadMin, 0x28); AT(Ammunition, shot, 0x34);
enum GunKind : int32_t {
    kPlaneBarrels = 0, kMachineGun = 1, kLightArtillery = 2, kMediumArtillery = 3, kHeavyArtillery = 4, kFlak = 5, kDualPurpose = 6, kTorpedoTube = 7, kDepthChargeThrower = 9,
};
struct GunClass {
    uint8_t unknown000[0x74];
    Ptr32<Ammunition> ammunition;
    uint8_t unknown078[0x8];
    int32_t kind;
    uint8_t unknown084[0x4];
    float yawSpeed;
    float pitchSpeed;                                                         // radians per second; 0 or less = jumps
    uint8_t unknown090[0x5];
    uint8_t addsOwnVelocity;                                                  // the shot keeps the speed of the unit
    uint8_t unknown096[0x2];
    Vector<Vec3> muzzles;
    float recoilSpeed;
    float recoilBrake;
    float recoilDistance;                                                     // negative; 0 = no recoil
    float returnSpeed;
    Vector<Vec3> barrelPlaces;
    Ptr32<void> reloadedEffect;
    int32_t shotsPerTrigger;
    float shotCone;
};
AT(GunClass, ammunition, 0x74); AT(GunClass, kind, 0x80); AT(GunClass, yawSpeed, 0x88); AT(GunClass, pitchSpeed, 0x8C); AT(GunClass, addsOwnVelocity, 0x95);
AT(GunClass, muzzles, 0x98); AT(GunClass, recoilSpeed, 0xA8); AT(GunClass, recoilBrake, 0xAC); AT(GunClass, recoilDistance, 0xB0);
AT(GunClass, returnSpeed, 0xB4); AT(GunClass, barrelPlaces, 0xB8); AT(GunClass, reloadedEffect, 0xC8); AT(GunClass, shotsPerTrigger, 0xCC);
AT(GunClass, shotCone, 0xD0);

// ---- guns
struct Node;
struct Barrel { Ptr32<Node> node; float recoil, speed, waiting; uint8_t moving, unknown11[3]; };
static_assert(sizeof(Barrel) == 0x14);
struct Magazine { uint32_t unknown00; uint16_t number; int32_t shotsPerBarrel; Ptr32<int32_t> left; Ptr32<uint32_t> pattern; };     // pattern: bit 1 = tracer ?
AT(Magazine, shotsPerBarrel, 8);
struct PendingTimer { uint32_t value0, value4; float left; };
struct PendingTimers { uint8_t unknown00[0xC]; Ptr32<PendingTimer> first; int32_t count; };
struct ObserverLink { uint8_t unknown00[0x14]; Ptr32<Actor> object; };       // the object knows who points at it
struct ShotOrder { uint32_t vtable; float value; };                          // extra data for one shot: the fuse of flak, the course of a torpedo
struct Crew;
struct Loaded;
struct Gun : Actor {
    uint8_t unknown1B4[0x15C];
    uint32_t tickPart;                                                        // a base class with its own vtable: the fixed step is called with this address
    uint8_t unknown314[0x30];
    Vector<uint32_t> firing;                                                  // ?
    uint8_t unknown354[0x4];
    int32_t failure;                                                          // above 0: cannot fire, shown as a wreck
    uint8_t unknown35C[0x14];
    float value370;
    uint8_t unknown374[0x18];
    int32_t mountIndex;
    Ptr32<Crew> bulletCrew;
    Ptr32<Crew> flakCrew;
    Ptr32<Crew> shellCrew;
    Ptr32<Crew> torpedoCrew;
    Ptr32<Crew> depthChargeCrewA;                                             // ? this one when the gun is no thrower
    Ptr32<Crew> depthChargeCrewB;
    uint8_t unknown3A8[0xC];
    Ptr32<Magazine> magazine;
    uint8_t destroyed;
    uint8_t unknown3B9[0x3];
    Ptr32<Node> yawNode;
    Ptr32<Node> mesh;
    uint8_t unknown3C4[0x4];
    Ptr32<Node> pitchNode;
    Ptr32<Node> muzzleNode;
    Vector<Barrel> barrels;                                                   // only with recoil
    Vector<Ptr32<Loaded>> loadedEffects;                                      // one per barrel
    Ptr32<Unit> unit;
    Ptr32<GunClass> cls;
    Ptr32<Ammunition> ammunition;
    int32_t ammunitionIndex;
    float scatterTurn;                                                        // angle around the barrel
    float scatterOut;                                                         // distance from its axis
    Vec3 shotPlace;                                                           // ?
    Ptr32<float> reloadLeft;                                                  // seconds, one per barrel
    Ptr32<float> reloadTime;
    Ptr32<ShotOrder> shotOrder;
    uint8_t unknown420[4];
    PendingTimers pending;
    uint8_t unknown438[0x4];
    int32_t shotsInOne;                                                       // ? one shot that counts for so many
    int32_t tracerPattern;                                                    // -1 = none
    int32_t patternPlace;
    int32_t barrelCount;
    int32_t barrel;                                                           // the one that fires next
    float barrelPause;                                                        // seconds until the next barrel may fire
    uint8_t triggerHeld;
    uint8_t unknown455[0x3];
    ObserverLink target;
    uint8_t steadyFeelOn;
    uint8_t unknown471[0x3];
    float lastShotTime;
    uint8_t unknown478[4];
    Ptr32<Effect> steadyFire;
    Angles now;
    Angles settled;                                                           // at the end of the last fixed step
    uint8_t blocked;                                                          // ?
    uint8_t unknown491[0x3];
    Angles wanted;
    uint32_t value49C;
    float value4A0;                                                           // ? -1 with every order
    uint8_t unknown4A4[0x18];
    uint32_t snapshotPart;
    uint8_t unknown4C0[0x10];
    int32_t barrelFromHost;
    uint8_t salvo;                                                            // a shot is ordered (launch): it leaves as soon as the gun is loaded and on its mark
    uint8_t unknown4D5[0x3];
    uint8_t betweenBarrels;                                                   // ?
};
AT(Gun, tickPart, 0x310); AT(Gun, firing, 0x344); AT(Gun, failure, 0x358); AT(Gun, value370, 0x370); AT(Gun, mountIndex, 0x38C); AT(Gun, bulletCrew, 0x390);
AT(Gun, flakCrew, 0x394); AT(Gun, shellCrew, 0x398); AT(Gun, torpedoCrew, 0x39C); AT(Gun, depthChargeCrewA, 0x3A0); AT(Gun, depthChargeCrewB, 0x3A4);
AT(Gun, magazine, 0x3B4); AT(Gun, destroyed, 0x3B8); AT(Gun, yawNode, 0x3BC); AT(Gun, mesh, 0x3C0); AT(Gun, pitchNode, 0x3C8); AT(Gun, muzzleNode, 0x3CC);
AT(Gun, barrels, 0x3D0); AT(Gun, loadedEffects, 0x3E0); AT(Gun, unit, 0x3F0); AT(Gun, cls, 0x3F4); AT(Gun, ammunition, 0x3F8);
AT(Gun, ammunitionIndex, 0x3FC); AT(Gun, scatterTurn, 0x400); AT(Gun, scatterOut, 0x404); AT(Gun, shotPlace, 0x408); AT(Gun, reloadLeft, 0x414);
AT(Gun, reloadTime, 0x418); AT(Gun, shotOrder, 0x41C); AT(Gun, pending, 0x424); AT(Gun, shotsInOne, 0x43C);
AT(Gun, tracerPattern, 0x440); AT(Gun, patternPlace, 0x444); AT(Gun, barrelCount, 0x448); AT(Gun, barrel, 0x44C); AT(Gun, barrelPause, 0x450);
AT(Gun, triggerHeld, 0x454); AT(Gun, target, 0x458); AT(Gun, steadyFeelOn, 0x470); AT(Gun, lastShotTime, 0x474);
AT(Gun, steadyFire, 0x47C); AT(Gun, now, 0x480); AT(Gun, settled, 0x488); AT(Gun, blocked, 0x490); AT(Gun, wanted, 0x494); AT(Gun, value49C, 0x49C);
AT(Gun, value4A0, 0x4A0); AT(Gun, snapshotPart, 0x4BC); AT(Gun, barrelFromHost, 0x4D0); AT(Gun, salvo, 0x4D4); AT(Gun, betweenBarrels, 0x4D8);

struct Loaded { uint32_t vtable; uint8_t unknown04[8]; Ptr32<Node> node; };       // the effect that shows a loaded barrel
AT(Loaded, node, 0xC);
enum NodeFlags : uint32_t { kWorldIsFresh = 2 };
struct Node {
    // a part of a model
    uint32_t vtable;
    int32_t users;
    uint8_t unknown008[0x28];
    Ptr32<Node> parent;
    Ptr32<Node> firstChild;
    uint8_t unknown038[0x4];
    Ptr32<Node> next;
    uint8_t unknown040[0x1C];
    uint32_t flags;
    uint8_t unknown060[0x50];
    Matrix local;
    Matrix world;
};
AT(Node, vtable, 0x0); AT(Node, users, 0x4); AT(Node, parent, 0x30); AT(Node, firstChild, 0x34); AT(Node, next, 0x3C); AT(Node, flags, 0x5C);
AT(Node, local, 0xB0); AT(Node, world, 0xF0);

struct WaterTrace;
// ---- shots. The flying part is the same in all of them, at different places of the object
struct Shot {
    uint32_t vtable;
    Ptr32<ShotClass> cls;
    Vec3 velocity;
    uint32_t shooterId;
    int32_t shooterSide;
    uint32_t shooterPlayer;
    uint8_t unknown020[0x8];
    Ptr32<WaterTrace> trace;
    uint8_t unknown02C[0xC];
    Vec3 push;                                                                // acceleration since it was dropped
    uint8_t unknown044[0x4];
    Vec3 carrierVelocity;                                                     // ?
    float age;                                                                // seconds
    Vec3 value58;
    uint8_t unknown064[0x8];
    Vec3 lastPlace;                                                           // at the end of the last step
    uint8_t unknown078[0x1C];
    float spareOwner;                                                         // seconds during which it does not hit who fired it
    uint8_t unknown098[0x14];
    Ptr32<Actor> launcher;
    uint8_t unknown0B0[0x4];
    ObserverLink owner;
    Ptr32<Entity> body;                                                       // the object in the world
};
AT(Shot, vtable, 0x0); AT(Shot, cls, 0x4); AT(Shot, velocity, 0x8); AT(Shot, shooterId, 0x14); AT(Shot, shooterSide, 0x18); AT(Shot, shooterPlayer, 0x1C);
AT(Shot, trace, 0x28); AT(Shot, push, 0x38); AT(Shot, carrierVelocity, 0x48); AT(Shot, age, 0x54); AT(Shot, value58, 0x58); AT(Shot, lastPlace, 0x6C);
AT(Shot, spareOwner, 0x94); AT(Shot, launcher, 0xAC); AT(Shot, owner, 0xB4); AT(Shot, body, 0xCC);
struct WaterTrace { uint8_t unknown000[0x110]; Ptr32<Node> node; };
AT(WaterTrace, node, 0x110);
struct Shell : Entity {
    uint8_t unknown150[0x20];
    Shot shot;
    uint8_t unknown240[0x4];
    uint32_t tickPart;
};
AT(Shell, shot, 0x170); AT(Shell, tickPart, 0x244);
struct FlakShell : Shell {
    uint8_t unknown248[0x3C];
    float nearest2;                                                           // squared distance to the nearest plane so far
    uint8_t armed;
    uint8_t unknown289[0x3];
    float fuse;                                                               // metres it still flies
    float lateBy;                                                             // ? it bursts so many metres later
    Ptr32<Entity> victim;
};
AT(FlakShell, nearest2, 0x284); AT(FlakShell, armed, 0x288); AT(FlakShell, fuse, 0x28C); AT(FlakShell, lateBy, 0x290); AT(FlakShell, victim, 0x294);
struct Bomb : Actor {
    // also rockets, depth charges and torpedoes
    uint8_t unknown1B4[0x15C];
    Shot shot;
    uint8_t unknown3E0[0x4];
    uint32_t tickPart;
    uint8_t unknown3E8[0x28];
    float held;                                                               // below 0: it waits before it is let go
    uint8_t unknown414[0x44];
    uint8_t released;
    uint8_t unknown459[0x3];
    float untilLive;                                                          // seconds until it can hit
};
AT(Bomb, shot, 0x310); AT(Bomb, tickPart, 0x3E4); AT(Bomb, held, 0x410); AT(Bomb, released, 0x458); AT(Bomb, untilLive, 0x45C);
struct Torpedo : Bomb {
    uint8_t unknown460[0xC];
    float heading;
    float thrust;
    float brakeAlong;
    float brakeAcross;                                                        // per second
    float swimDepth;
    float depthGain;
    float waveGain;                                                           // how hard it holds its depth, how much it follows the waves
    float swimTime;
    uint8_t unknown48C[0x70];
    ObserverLink target;
    float searchPause;
    float untilSearch;
};
AT(Torpedo, heading, 0x46C); AT(Torpedo, thrust, 0x470); AT(Torpedo, brakeAlong, 0x474); AT(Torpedo, brakeAcross, 0x478); AT(Torpedo, swimDepth, 0x47C);
AT(Torpedo, depthGain, 0x480); AT(Torpedo, waveGain, 0x484); AT(Torpedo, swimTime, 0x488); AT(Torpedo, target, 0x4FC); AT(Torpedo, searchPause, 0x514);
AT(Torpedo, untilSearch, 0x518);

// ---- gun crews of the computer
struct Crew {
    uint32_t vtable;
    uint8_t unknown004[0x30];
    int32_t level;                                                            // 0 = the worst
    uint8_t unknown038[0x18];                                                 // the target it was told to shoot at: in its owner (orderedTarget)
    Ptr32<Unit> unit;
};
AT(Crew, vtable, 0x0); AT(Crew, level, 0x34); AT(Crew, unit, 0x50);
struct AimError { float left, yaw, pitch, yawRate, pitchRate; };             // seconds until the next one; radians; per second
struct BulletCrew : Crew {
    uint8_t unknown054[0x8];
    Ptr32<Gun> gun;
    AimError error;
};
AT(BulletCrew, gun, 0x5C); AT(BulletCrew, error, 0x60);
struct ShellCrew : Crew {
    uint8_t unknown054[0x4];
    float errorYaw;
    float errorPitch;
    uint8_t unknown060[0x4];
    float errorSince;                                                         // game time of the last error: a new one after the next shot
    Ptr32<Gun> gun;
};
AT(ShellCrew, errorYaw, 0x58); AT(ShellCrew, errorPitch, 0x5C); AT(ShellCrew, errorSince, 0x64); AT(ShellCrew, gun, 0x68);
struct DepthChargeCrew : Crew {
    uint8_t unknown054[0x4];
    Ptr32<Gun> gun;
    float untilLook;
    float pause;
};
AT(DepthChargeCrew, gun, 0x58); AT(DepthChargeCrew, untilLook, 0x5C); AT(DepthChargeCrew, pause, 0x60);
struct SpotCrew : Crew {
    // aims at one spot of a ship
    uint8_t unknown054[0x4];
    uint8_t firing;
    uint8_t wishesToFire;
    uint8_t unknown05A[0x2];
    float wishLeft;
    uint8_t unknown060[0x8];
    Ptr32<Gun> gun;
    float untilNextSpot;
    Angles wanted;
    Vec3 spot;                                                                // in the target's own axes
    float errorDegrees;
    float spotTimeMin;
    float spotTimeMax;
    float range;
};
AT(SpotCrew, firing, 0x58); AT(SpotCrew, wishesToFire, 0x59); AT(SpotCrew, wishLeft, 0x5C); AT(SpotCrew, gun, 0x68); AT(SpotCrew, untilNextSpot, 0x6C);
AT(SpotCrew, wanted, 0x70); AT(SpotCrew, spot, 0x78); AT(SpotCrew, errorDegrees, 0x84); AT(SpotCrew, spotTimeMin, 0x88); AT(SpotCrew, spotTimeMax, 0x8C);
AT(SpotCrew, range, 0x90);
struct ArtilleryCrew : Crew {
    // the big guns' own crew: shells in an arc, one shot after the other. Here the crew sits in its gun: unit (+50) is the gun, too
    uint8_t unknown054[0x4];
    Ptr32<Gun> gun;
    Angles error;                                                             // now: on its way from errorFrom to errorTo
    Angles errorFrom;
    Angles errorTo;
    float errorLeft;                                                          // seconds until it is there, of errorTime
    float errorTime;
    uint8_t mayFireSoon;                                                      // aimed: the shot follows after fireDelay
    uint8_t unknown07D[0x3];
    float fireDelay;
    Vec3 correction;                                                          // metres beside the spot it aims at (the exe's "ErrorOffset")
    Vec3 corrected;                                                           // so far: it follows at correctionSpeed
    uint8_t unknown09C[0xC];
    Vec3 spot;                                                                // on the target, in its own axes
    float untilNextSpot;
};
AT(ArtilleryCrew, gun, 0x58); AT(ArtilleryCrew, error, 0x5C); AT(ArtilleryCrew, errorFrom, 0x64); AT(ArtilleryCrew, errorTo, 0x6C);
AT(ArtilleryCrew, errorLeft, 0x74); AT(ArtilleryCrew, errorTime, 0x78); AT(ArtilleryCrew, mayFireSoon, 0x7C); AT(ArtilleryCrew, fireDelay, 0x80);
AT(ArtilleryCrew, correction, 0x84); AT(ArtilleryCrew, corrected, 0x90); AT(ArtilleryCrew, spot, 0xA8); AT(ArtilleryCrew, untilNextSpot, 0xB4);
struct TorpedoCrew : Crew {
    uint8_t unknown054[0x4];
    Ptr32<Gun> tube;
    float untilLook;
    float yaw;
    Ptr32<Submarine> submarine;                                               // its own
    float extraRange;
};
AT(TorpedoCrew, tube, 0x58); AT(TorpedoCrew, untilLook, 0x5C); AT(TorpedoCrew, yaw, 0x60); AT(TorpedoCrew, submarine, 0x64);
AT(TorpedoCrew, extraRange, 0x68);
// how good a crew is, by level
template <class Row> struct SkillTable { uint32_t unknown00[3]; Row rows[1]; const Row& operator[](int32_t level) const { return rows[level]; } };
struct BulletSkill { float ofTargetSize, unknown04, degrees, unknown0C; };
struct DepthChargeSkill { float radius, unknown04, pauseIfBelow, pauseMin, pauseMax; };
struct TorpedoSkill { float degreesMin, degreesMax, unknown08[3]; };
struct SpotSkill { float unknown00[5], from[4]; };
struct ArtillerySkill { float errorMost, errorPower, spotTime, from[4]; };
static_assert(sizeof(BulletSkill) == 16 && sizeof(DepthChargeSkill) == 20 && sizeof(TorpedoSkill) == 20 && sizeof(SpotSkill) == 36 && sizeof(ArtillerySkill) == 28);

// ---- the game
struct SeenUnit { uint32_t unknown00; Ptr32<Actor> unit; };
struct SeenNode { uint32_t unknown00; Ptr32<SeenNode> next; Ptr32<SeenUnit> seen; };
struct SideKnowledge {
    // what one side knows of the others
    uint8_t unknown000[0xDDC];
    Ptr32<SeenNode> all;
    uint8_t unknownDE0[0x8];
    Ptr32<SeenNode> flying;                                                   // ? planes and submarines
};
AT(SideKnowledge, all, 0xDDC); AT(SideKnowledge, flying, 0xDE8);
enum SessionMode : int32_t { kSinglePlayer = 0, kHost = 1, kGuest = 2 };
struct Game {
    uint8_t unknown000[0x18EC];
    int32_t localPlayer;
    uint8_t unknown18F0[0xFC];
    Ptr32<void> effects;
    Ptr32<void> sea;
    uint8_t unknown19F4[0x4E0];
    Ptr32<Entity> camera;
    uint8_t unknown1ED8[0x10C];
    int32_t sessionMode;
};
AT(Game, localPlayer, 0x18EC); AT(Game, effects, 0x19EC); AT(Game, sea, 0x19F0); AT(Game, camera, 0x1ED4); AT(Game, sessionMode, 0x1FE4);
struct Settings {
    uint8_t unknown000[0x750];
    float errorAgainstComputer;
    float errorAgainstPlayer;                                                 // ? ships hit a player's ship better or worse
    float leadExtraTime;
    float leadExtraTimePerKm;
    uint8_t exactGuns;
};
AT(Settings, errorAgainstComputer, 0x750); AT(Settings, errorAgainstPlayer, 0x754); AT(Settings, leadExtraTime, 0x758);
AT(Settings, leadExtraTimePerKm, 0x75C); AT(Settings, exactGuns, 0x760);
enum Modifier : int32_t { kScatterModifier = 7, kReloadModifier = 8, kTorpedoSpeedModifier = 14, kTorpedoTurnModifier = 15 };
struct Modifiers {
    // power-ups and difficulty
    uint8_t unknown000[0xE8];
    Ptr32<void> reload;
    uint8_t unknown0EC[0x44];
    Ptr32<void> torpedoSpeed;
    uint8_t unknown134[0x8];
    Ptr32<void> torpedoTurn;
};
AT(Modifiers, reload, 0xE8); AT(Modifiers, torpedoSpeed, 0x130); AT(Modifiers, torpedoTurn, 0x13C);
struct InputState { uint8_t unknown000[0x564]; float menuTime; uint8_t menuOpen; };      // ?
struct Input { uint32_t unknown00; Ptr32<InputState> state; };
}  // namespace weapon_cpp
