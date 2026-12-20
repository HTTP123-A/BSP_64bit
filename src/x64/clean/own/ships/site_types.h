// site_types.h - things with places for others: aircraft carriers with their lift, forts, shipyards, landing craft. The addresses that only they need are here too.
#pragma once
#include "../shared/owners.h"
#include "ship_calls.h"

namespace ships {
inline bool isSameWord(const char* a, const char* b) { return fastcall<s32, ::game::exe::fn::cString::compareInsensitive>(a, game::addressOf(b)) == 0; }       // capitals do not matter

// ---- the lift of a carrier
enum LiftState : s32 { kLiftEmpty = 0, kLiftUp = 1, kLiftDown = 2 };         // ? where it goes
struct Lift {
    u32 vtable, ownerVtable;
    Ref<void> owner;                                                         // what hears of its movement, a small object of its own or &ownerVtable
    Vec3 place;                                                              // on the ship
    float height, margin;                                                    // metres; margin = how far it goes over each end
    Watcher plane;                                                           // the plane on it. Its table is in the first word
    u32 unknown38[3];
    float seconds, depth, share;                                             // for one way; metres; ? of the time that is gone at the start
    s32 state;
    Counted<CountedObject> sound;
};
static_assert(sizeof(Lift) == 0x58);
inline void carryPlane(Lift* lift) { thiscall<void, ::game::exe::fn::ship::carryPlane>(lift); }
inline void setOnLift(Unit* plane, void* lift) { thiscall<void, ::game::exe::fn::plane::setElevatorAttachment>(plane, lift); }
inline void setVolume(CountedObject* sound, float share) { vcall<void, exe::slot::sound::setVolume>(sound, share); }       // ?
inline void endWatcher(void* watcher) { thiscall<void, ::game::exe::fn::followObserverMember::destroy>(watcher); }

// ---- the planes of a carrier
struct Runway { union { FIELD(0xB4, float, length); }; };
struct CarrierClass { union { FIELD(0x158, float, noseOfPlane); FIELD(0x808, Vec3, liftPlace); FIELD(0x830, u8, planes); }; };
struct Carrier : Ship {
    using Base = Ship;
    union {
        MORE(0x1188, u8, airBase);                                           // a base class: hangar and flight plan
        MORE(0x11A4, u8, runwayIsBroken);
        MORE(0x11A5, u8, hangarIsBroken);
        MORE(0x11A8, s32, isReady);                                          // ?
        MORE(0x11C0, s32, planesInAir);                                      // ?
        MORE(0x11C4, Ref<void>, deck);                                       // the DeckTraffic
        MORE(0x1208, Ref<Runway>, runway);
        MORE(0x1284, Ref<void>, liftNode);
        MORE(0x1288, Matrix, liftPose);                                      // up
    };
};
struct DeckTraffic {                                                         // which plane moves where on the deck
    union {
        FIELD(0x34, Ref<Ref<Unit>>, planes);
        FIELD(0x38, s32, planeCount);
        FIELD(0x44, Lift, lift);
        FIELD(0xA0, u32, lastLifted);                                        // a watcher
        FIELD(0xB8, Ref<Carrier>, ship);
        FIELD(0xBC, Counted<CountedObject>, liftSound);
    };
};
inline void stepAirBase(Carrier* ship, float seconds) { thiscall<void, ::game::exe::fn::ship::stepAirBase>(&ship->airBase, seconds); }
inline Vec3 onRunway(const Runway* runway, const Vec3& place) { Vec3 out; thiscall<void, ::game::exe::fn::airOpsHolder::takeoffLocalPoint>(runway, &out, &place); return out; }

// ---- landing craft
struct LandingPlace;
struct Ramp { Ref<void> node; Matrix pose; float angle, lowAngle; };
static_assert(sizeof(Ramp) == 0x4C);
struct LandingShip : Ship {
    using Base = Ship;
    union {
        MORE(0x1188, u8, rampIsDown);
        MORE(0x1189, u8, standsStill);                                       // at standPose
        MORE(0x118A, u8, mayMoveRamp);                                       // ? it is not finished yet
        MORE(0x118B, u8, hasLanded);
        MORE(0x1190, float, rampSeconds);                                    // for the whole way
        MORE(0x11A4, float, rampShare);                                      // 0 = up, 1 = down
        MORE(0x11A8, float, touchTime);                                      // when it last had contact with the beach
        MORE(0x11AC, float, rampPause);
        MORE(0x11B0, float, rampDelay);
        MORE(0x118C, u8, isFinished);                                        // the soldiers are on the beach
        MORE(0x1198, Ref<Ramp>, ramps);
        MORE(0x119C, Ref<Ramp>, rampsEnd);
        MORE(0x11B4, Vec3, rampPlace);
        MORE(0x11C0, Matrix, standPose);
        MORE(0x1200, Ref<LandingPlace>, landingPlace);
        MORE(0x1204, Ref<Unit>, landingBase);
        MORE(0x1208, s32, number);                                           // of the craft in its group
        MORE(0x1210, float, landingDelay);                                   // seconds
    };
};

// ---- forts
struct Fort : Living {
    using Base = Living;
    union {
        MORE(0x4A4, Ref<void>, modelNode);
        MORE(0x538, Ref<BuildingClass>, fortClass);
        MORE(0x71C, s32, staysAsRuin);                                       // ? it only fails instead of dying
        MORE(0x72C, u32, repairZone);
        MORE(0x738, Ref<Fort>, master);                                      // the building it belongs to: one health for all
        MORE(0x73C, s32, numberInMaster);
        MORE(0x740, Counted<CountedObject>, fire);
        MORE(0x744, Counted<CountedObject>, deathFire);
        MORE(0x748, float, fireSeconds);                                     // left
        MORE(0x750, float, firePause);                                       // above 0: seconds since the last one; below: until the next
        MORE(0x754, Ref<void>, physicsBody);
    };
};
inline void releasePhysics(Ref<void> body) {
    const auto* const simulation = owners::game<Ref<const u8>>().get();
    if (body) thiscall<void, ::game::exe::fn::ship::releaseBody>(reinterpret_cast<const Ref<void>*>(simulation + 0x18)->get(), body);
}
inline bool hasParts(const Unit* unit) { return reinterpret_cast<const u32*>(unit)[0x50 / 4] != 0; }       // ?
inline s32 lastDamageLook(const Living* unit) { return thiscall<s32, ::game::exe::fn::ship::lastDamageLook>(unit); }
inline void showDamageLook(Unit* unit, s32 look) { vcall<void, exe::slot::unit::showDamageLook>(unit, look); }

// ---- who is whose enemy
enum Relation : s32 { kFriend = 0, kEnemy = 1, kNeutral = 2, kUnknown = 3 };
inline Relation relationOf(s32 side, s32 other) {
    constexpr s32 kNeutralSide = 2;
    return side == other ? kFriend : side == kNeutralSide || other == kNeutralSide ? kNeutral : kEnemy;
}
}  // namespace ships
