// shots_types.h - everything that flies after it was fired, and the planes that drop it.
#pragma once
#include "../guns/guns_types.h"
#include "shots_calls.h"

namespace weapons::shots {
using namespace weapons::guns;
constexpr float kGravity = 9.81f;

struct ShotClass {                                                        // as guns::Shot, with the fields that the flight needs
    u32 table, unknown04;
    s32 kind;
    u8 unknown0C[8];
    Ref<const char> name;
    u8 unknown18[8];
    u8 fliesStraight, unknown21[0x40 - 0x21];                             // no gravity
    Counted<Effect> airTrail;
    u32 unknown44;
    Counted<Effect> waterTrail;
    u32 unknown4C;
    float speed, seconds;
    u32 unknown58;
    float timeScale, range;                                               // timeScale: high shells fly their long way in less time
    u8 rangeIsKnown, unknown65[3];
    float givenRange;
    u8 unknown6C[0xAC - 0x6C];
    float damageMin, damageMax, armourMin, armourMax, splash;
    u8 unknownC0[0xD8 - 0xC0];
    float topSpeed, acceleration;                                         // of rockets
    float valueE0;                                                        // rockets: seconds until the motor starts ?, torpedoes: greatest height to fall from ?
    float swimSpeed;                                                      // torpedoes; rockets: the first byte says that it follows its target
    u32 unknownE8;
    float entrySpeed;                                                     // torpedoes
    bool isHoming() const { return *reinterpret_cast<const u8*>(&swimSpeed) != 0; }
};
FIELD_AT(ShotClass, name, 0x14); FIELD_AT(ShotClass, fliesStraight, 0x20); FIELD_AT(ShotClass, airTrail, 0x40); FIELD_AT(ShotClass, speed, 0x50);
FIELD_AT(ShotClass, givenRange, 0x68); FIELD_AT(ShotClass, damageMin, 0xAC); FIELD_AT(ShotClass, topSpeed, 0xD8); FIELD_AT(ShotClass, entrySpeed, 0xEC);
constexpr s32 kTorpedoShot = 10, kRocketShot = 0x12;

struct Watcher { u32 unknown00[5]; Ref<Entity> target; };                 // hears of the end of its target
inline void watch(Watcher* watcher, Entity* target) {
    if (watcher->target.get() == target) return;
    if (watcher->target) callRegisters(calls::kStopWatching, watcher->target.get(), watcher);
    setRef(watcher->target, target);
    if (target) callRegisters(calls::kWatch, target, watcher);
}
struct Flight {                                                           // the part that bullets, bombs and torpedoes have in common
    u32 table;
    Ref<ShotClass> cls;
    Vec3 velocity;
    u32 unknown14[4];
    Counted<Effect> waterTrail, airTrail;
    Vec3 trailPlace;                                                      // inside the shot
    Vec3 push;                                                            // of a motor: speed won per second
    u8 isInWater, unknown45[0x60 - 0x45];
    Vec3 settledPlace, placeBefore;                                       // at the end of the last two fixed steps
    u8 unknown78[0x94 - 0x78];
    float ownerIsSafe;                                                    // seconds in which it does not hit who fired it
    u8 unknown98[0xB4 - 0x98];
    Watcher owner;
    Ref<Entity> entity;                                                   // the shot around this part
    u32 unknownD0;
    bool swims() const { return callVirtual(this, 11) != 0; }
};
FIELD_AT(Flight, waterTrail, 0x24); FIELD_AT(Flight, push, 0x38); FIELD_AT(Flight, isInWater, 0x44); FIELD_AT(Flight, settledPlace, 0x60); FIELD_AT(Flight, ownerIsSafe, 0x94);
FIELD_AT(Flight, owner, 0xB4); FIELD_AT(Flight, entity, 0xCC);
static_assert(sizeof(Flight) == 0xD4);

inline Matrix& localOf(Entity* e) { return *reinterpret_cast<Matrix*>(reinterpret_cast<u8*>(e) + 0x74); }
inline const Matrix& worldOf(Entity* e) {
    if (!e->worldIsFresh) call(guns::calls::kRefreshWorld, e);
    return e->world;
}
inline void forgetWorld(Entity* e) {                                      // after its place inside the parent has changed
    e->worldIsFresh = e->inverseIsFresh = 0;
    for (Entity* part = e->firstChild.get(); part; part = part->next.get()) call(calls::kForgetWorld, part);
}
inline float lengthOf(const Vec3& v) { const float n = std::sqrt(dot(v, v)); return n > kNoLength ? n : 0.0f; }
// straight line through (x0, y0) and (x1, y1), held between y0 and y1
inline float ramp(float x0, float y0, float x1, float y1, float x) {
    return x0 == x1 ? y0 : std::clamp(y0 + (x - x0) / (x1 - x0) * (y1 - y0), std::min(y0, y1), std::max(y0, y1));
}

// ---- planes and their squadrons
struct Plane : Entity {
    u8 unknown150[0x538 - 0x150];
    Ref<UnitClass> cls;
    u8 unknown53C[0x974 - 0x53C];
    Ref<Gun> racks[8];                                                    // what hangs below the wings
    s32 rackCount;
    u8 unknown998[0x9EC - 0x998];
    float shake;                                                          // ?
    u8 unknown9F0[0xA];
    u8 isFiring, unknown9FB[0xC24 - 0x9FB];                               // ?
    u8 isCommitted, unknownC25[0xC40 - 0xC25];                            // ? a kamikaze on its last way
    u8 isListedAsFiring, unknownC41[0xC5C - 0xC41];
    float impactSeconds, impactHeight;                                    // of the last forecast for the bomb sight
    float pitch, roll;
    u8 unknownC6C[0xDEC - 0xC6C];
    Ref<u8> controls;                                                     // ?
    Vec3 velocity() const { Vec3 room; return *callVirtual<const Vec3*>(this, 13, {&room}); }
};
FIELD_AT(Plane, racks, 0x974); FIELD_AT(Plane, rackCount, 0x994); FIELD_AT(Plane, shake, 0x9EC); FIELD_AT(Plane, isFiring, 0x9FA); FIELD_AT(Plane, isCommitted, 0xC24);
FIELD_AT(Plane, isListedAsFiring, 0xC40); FIELD_AT(Plane, impactSeconds, 0xC5C); FIELD_AT(Plane, pitch, 0xC64); FIELD_AT(Plane, controls, 0xDEC);
struct PlaneSquadron : Entity {
    u8 unknown150[0x3CC - 0x150];
    s32 planeCount;
    Ref<Plane> planes[7];                                                 // the first one leads
    u8 racksAreFull;
};
FIELD_AT(PlaneSquadron, planes, 0x3D0); FIELD_AT(PlaneSquadron, racksAreFull, 0x3EC);
}  // namespace weapons::shots
