// shots_types.h - everything that flies after it was fired, and the planes that drop it.
#pragma once
#include "../guns/guns_types.h"
#include "shots_calls.h"
#include "../../shared/limits.h"
#include "../missile_kind.h"

namespace weapons::shots {
using namespace weapons::guns;
constexpr float kGravity = 9.81f;

struct ShotClass {                                                        // as guns::Shot, with the fields that the flight needs
    u32 table, unknown04;
    s32 kind;
    u8 unknown0C[8];
    Ref<const char> name;
    u8 unknown18[8];
    u8 fliesStraight, unknown21[3];                                       // no gravity
    // where it ends: the effect for the surface (impact.cpp showImpact); on a unit also by how the shot moves (Flight::kMoves)
    Counted<Effect> waterImpact, unitImpactInAir, airBurst, unitImpactUnderWater, unitImpactOther, platformImpactInAir, planeImpact;   // airBurst: ExplAirEfx
    Counted<Effect> airTrail;                                             // Lua TravelEfx; of a missile: while its booster burns
    Counted<Effect> cruiseTrail;                                          // TravelEfx2: of a missile after its booster (missiles/missile_look.cpp); of a bullet: fired near the player's ship (6E7250)
    Counted<Effect> waterTrail;
    u32 unknown4C;
    float speed, seconds;
    u32 unknown58;
    float timeScale, range;                                               // timeScale: high shells fly their long way in less time
    u8 rangeIsKnown, unknown65[3];
    float givenRange;
    u8 bursts, unknown6D[3];                                              // explodes where it ends (impact.cpp explode)
    struct Burst { u32 unknown70; u8 staysInWater, unknown75[0xAC - 0x75]; } burst;   // what the game's burstDamage reads; staysInWater: ?
    float damageMin, damageMax, armourMin, armourMax, splash;
    float secondSplash, thirdSplash;
    u8 unknownC8[0xD8 - 0xC8];
    float topSpeed, acceleration;                                         // of rockets
    float valueE0;                                                        // rockets: seconds until the motor starts ?, torpedoes: greatest height to fall from ?
    float swimSpeed;                                                      // torpedoes; rockets: the first byte says that it follows its target
    u32 unknownE8;
    float entrySpeed;                                                     // torpedoes
    bool isHoming() const { return *reinterpret_cast<const u8*>(&swimSpeed) != 0; }
};
FIELD_AT(ShotClass, name, 0x14); FIELD_AT(ShotClass, fliesStraight, 0x20); FIELD_AT(ShotClass, waterImpact, 0x24); FIELD_AT(ShotClass, planeImpact, 0x3C);
FIELD_AT(ShotClass, bursts, 0x6C); FIELD_AT(ShotClass, burst, 0x70); FIELD_AT(ShotClass, armourMin, 0xB4); FIELD_AT(ShotClass, airTrail, 0x40); FIELD_AT(ShotClass, cruiseTrail, 0x44); FIELD_AT(ShotClass, speed, 0x50);
FIELD_AT(ShotClass, givenRange, 0x68); FIELD_AT(ShotClass, damageMin, 0xAC); FIELD_AT(ShotClass, topSpeed, 0xD8); FIELD_AT(ShotClass, entrySpeed, 0xEC);
// ShotClass::kind: what kind of shot (the same numbers as ShotKind in ../game_types.h)
enum ShotKindNumber : s32 {
    kMachineGunShot = 1,                                                  // as loaded; deriveRange makes it 2 or 3
    kMachineGunShotAgainstShips = 2, kMachineGunShotAgainstPlanes = 3,   // 3: the class name has "AA"
    kArtilleryShell = 4,                                                  // as loaded (Lua Type "Artillery"); deriveRange makes it 5, 6 or 7
    kLightShell = 5, kMediumShell = 6, kHeavyShell = 7,
    kTorpedoShot = 10,
    kDepthChargeShot = 11,                                                // range 240 m; meets the belt below the water like a torpedo
    kFlakShot = 16,                                                     // range from seconds x speed like the machine guns
    kCrashingPlaneShot = 17,                                            // does not hit planes of its own squadron
    kRocketShot = 18,
    kMissileShot = missile::kMissileShot,                                 // ours: a rocket that knows its missile (missile_kind.h)
};

inline void endWatcher(void* watcher) { call(exe::fn::director::destructTargetWatcher, watcher); }
struct Watcher {
    u32 table, links[3];
    u8 active, unknown11[3];
    Ref<Entity> target;
    void begin(u32 type) { table = type; links[0] = links[1] = links[2] = 0; active = 1; target.address = 0; }
};                 // hears of the end of its target
inline void watch(Watcher* watcher, Entity* target) {
    if (watcher->target.get() == target) return;
    if (watcher->target) callRegisters(exe::fn::entity::watchEnds, watcher->target.get(), watcher);
    setRef(watcher->target, target);
    if (target) callRegisters(exe::fn::entity::watch, target, watcher);
}
struct Flight {                                                           // the part that bullets, bombs and torpedoes have in common
    u32 table;
    Ref<ShotClass> cls;
    Vec3 velocity;
    s32 shooterKind, side, player;
    u8 hitAnything, oldFlag21, unknown22[2];
    Counted<Effect> waterTrail, airTrail;
    Vec3 trailPlace;                                                      // inside the shot
    Vec3 push;                                                            // of a motor: speed won per second
    u8 isInWater, showsImpact, unknown46[0x5C - 0x46], hasTrail, unknown5D[3];                    // showsImpact: 1 from its birth
    Vec3 settledPlace, placeBefore;                                       // at the end of the last two fixed steps
    u32 oldAim[6];
    u8 oldAimSet, unknown91[3];
    float ownerIsSafe;                                                    // seconds in which it does not hit who fired it
    Watcher launcher;
    game::u16 launcherId, unknownB2;
    Watcher owner;
    Ref<Entity> entity;                                                   // the shot around this part
    float damageFactor;
    // functions of its class table
    enum Slot { kComesOut = 9, kDivesIn = 10, kMoves = 11, kEndsAtWater = 12 };
    enum Moves : s32 { kInAir = 0, kUnderWater = 1, kOther = 2 };          // kMoves: how it moves now (other: ?)
    s32 moves() const { return callVirtual<s32>(this, kMoves); }
    bool swims() const { return moves() != kInAir; }
};
FIELD_AT(Flight, waterTrail, 0x24); FIELD_AT(Flight, push, 0x38); FIELD_AT(Flight, isInWater, 0x44); FIELD_AT(Flight, settledPlace, 0x60); FIELD_AT(Flight, ownerIsSafe, 0x94);
FIELD_AT(Flight, owner, 0xB4); FIELD_AT(Flight, entity, 0xCC);
FIELD_AT(Flight, launcher, 0x98); FIELD_AT(Flight, launcherId, 0xB0); FIELD_AT(Flight, damageFactor, 0xD0);
FIELD_AT(ShotClass, secondSplash, 0xC0); FIELD_AT(ShotClass, thirdSplash, 0xC4);
static_assert(sizeof(Flight) == 0xD4);

inline Matrix& localOf(Entity* e) { return *reinterpret_cast<Matrix*>(reinterpret_cast<u8*>(e) + 0x74); }
inline const Matrix& worldOf(Entity* e) {
    if (!e->worldIsFresh) call(exe::fn::entity::refreshWorld, e);
    return e->world;
}
inline void forgetWorld(Entity* e) {                                      // after its place inside the parent has changed
    e->worldIsFresh = e->inverseIsFresh = 0;
    for (Entity* part = e->firstChild.get(); part; part = part->next.get()) call(exe::fn::entity::forgetWorld, part);
}
inline float lengthOf(const Vec3& v) { const float n = std::sqrt(dot(v, v)); return n > kNoLength ? n : 0.0f; }
// straight line through (x0, y0) and (x1, y1), held between y0 and y1
inline float ramp(float x0, float y0, float x1, float y1, float x) {
    return x0 == x1 ? y0 : std::clamp(y0 + (x - x0) / (x1 - x0) * (y1 - y0), std::min(y0, y1), std::max(y0, y1));
}

// ---- planes and their squadrons
struct PlaneOrder { u8 unknown00[0x7C]; Ref<Entity> target; };
struct PlaneTask { u32 table; Ref<PlaneOrder> order; };
struct Plane : Entity {
    u8 unknown150[0x538 - 0x150];
    Ref<UnitClass> cls;
    u8 unknown53C[0x974 - 0x53C];
    Ref<Gun> racks[game::limits::kRacksPerPlane];                         // what hangs below the wings
    s32 rackCount;
    u8 unknown998[0x9D4 - 0x998];
    Ref<Entity> squadron;
    u8 unknown9D8[0x9EC - 0x9D8];
    float shake;                                                          // ?
    u8 unknown9F0[0xA];
    u8 isFiring, unknown9FB[0xBF4 - 0x9FB];                               // ?
    Ref<PlaneTask> task;
    u8 unknownBF8[0xC24 - 0xBF8];
    u8 isCommitted, unknownC25[0xC40 - 0xC25];                            // ? a kamikaze on its last way
    u8 isListedAsFiring, unknownC41[0xC5C - 0xC41];
    float impactSeconds, impactHeight;                                    // of the last forecast for the bomb sight
    float pitch, roll;
    u8 unknownC6C[0xDEC - 0xC6C];
    Ref<u8> controls;                                                     // ?
    Vec3 velocity() const { Vec3 room; return *callVirtual<const Vec3*>(this, 13, {&room}); }
};
FIELD_AT(Plane, squadron, 0x9D4); FIELD_AT(Plane, task, 0xBF4);
FIELD_AT(Plane, racks, 0x974); FIELD_AT(Plane, rackCount, 0x994); FIELD_AT(Plane, shake, 0x9EC); FIELD_AT(Plane, isFiring, 0x9FA); FIELD_AT(Plane, isCommitted, 0xC24);
FIELD_AT(Plane, isListedAsFiring, 0xC40); FIELD_AT(Plane, impactSeconds, 0xC5C); FIELD_AT(Plane, pitch, 0xC64); FIELD_AT(Plane, controls, 0xDEC);
struct PlaneSquadron : Entity {
    u8 unknown150[0x3CC - 0x150];
    s32 planeCount;
    Ref<Plane> planes[game::limits::kPlanesPerSquadron];                  // the first one leads
    u8 racksAreFull;
};
FIELD_AT(PlaneSquadron, planes, 0x3D0); FIELD_AT(PlaneSquadron, racksAreFull, 0x3EC);
}  // namespace weapons::shots
