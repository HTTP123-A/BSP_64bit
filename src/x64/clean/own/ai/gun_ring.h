// gun_ring.h - how a captain chooses its course in a gun fight: 60 headings round the ship, each with points for guns, distance, threats and room. "?" = guessed from use.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ship_navigation.h"

namespace game::ai {
struct FightingShip {                                                        // ? the part of a ship or a base that its guns use
    u8 unknown000[0x490];
    float longRange, range;                                                  // metres; of its guns
    u8 unknown498[0x244];
    Ref<struct Gunnery> gunnery;
    u8 unknown6E0[0xA48];
    float unknown1128;                                                       // ? above 0 while it cannot move on
};
AT(FightingShip, longRange, 0x490); AT(FightingShip, gunnery, 0x6DC); AT(FightingShip, unknown1128, 0x1128);
inline const FightingShip* fighting(const Unit* unit) { return reinterpret_cast<const FightingShip*>(unit); }

struct FireCase {                                                            // a question to the weapon model: what does a ship hit there
    float distance, unknown04, unknown08, unknown0C, unknown10;
    float heading;                                                           // of the target, from the bow or from north as usesHeading says ?
    float unknown18, unknown1C;                                              // ? seconds
    u8 unknown20[8];
    float answers[4];
    float torpedoRange;                                                      // ?
    u8 unknown3C[2], hasTorpedoes, unknown3F, usesHeading, unknown41, unknown42[2];                                    // ?
};
static_assert(sizeof(FireCase) == 0x44);
struct RangeCurve { float values[60]; };                                     // damage over distance ?

struct Threat {                                                              // another ship near by that could be in the way or shoot
    u32 table;
    u8 unknown04[0x10];
    Ref<Unit> unit;
    RangeCurve curve;
    float untilUpdate;                                                       // seconds
    Vec3 way;                                                                // from it to us, length 1
    float heading, distance, strength;
};
AT(Threat, unit, 0x14); AT(Threat, untilUpdate, 0x108); AT(Threat, strength, 0x120);

struct GunRing;
struct RingSlot {                                                            // one heading
    Ref<Ship> ship;
    Ref<GunRing> ring;
    float heading;                                                           // -pi .. pi
    Vec3 direction;
    float damage, answers[4];
    float guns, distance, steadiness, change, safety;                        // the points; the highest sum wins
    u8 isBlocked, unknown41[3];                                              // land ahead
    float room, untilLook;                                                   // metres; seconds
    float points() const { return guns + distance + steadiness + change + safety; }
};
static_assert(sizeof(RingSlot) == 0x4C);

struct RingSkill {                                                           // the captain's skill, weights of the points. ? all
    float guns, distance, safety, safetyLength, steadiness, change, changeWidth;
    float fixedRange;                                                        // 0 and more = always this distance
};
enum FightKind : s32 { kGunFight = 0, kUnknownFight1 = 1, kCapture = 2, kUnknownFight3 = 3, kBombard = 4 };             // ?
enum Manoeuvre : s32 { kClose = 0, kStandOff = 1, kHoldRange = 2 };          // ?
struct GunRing {
    static constexpr s32 kSlots = 60;
    Ref<ShipBrain> brain;
    RingSlot slots[kSlots];
    u8 passesRight, passesLeft, unknown11D6, unknown11D7;                    // the planned way goes round a corner: no turn to the other side
    float unknown11D8, wayHeading, distance, range;                          // to the target and wanted, metres
    s32 slotNow;                                                             // of the ship's heading
    float heading, lookAhead;
    float untilThreats, chosen, dodging;                                     // seconds, radians, seconds
    s32 dodgeHeading;                                                        // ? kSlots = none
    s32 manoeuvre;
    u8 hasLongGuns, unknown1209, unknown120A[2];                             // ?
    float steer, throttle;                                                   // the result
    float wander, unknown1218;
    u8 unknown121C[0xC];
    Vec3 goal;
    s32 kind;
    FireCase enemyFire, ownFire;
    RangeCurve ownCurve, enemyCurve;
    List<Ref<Threat>> threats;
    const RingSkill& skill() const { return *reinterpret_cast<const RingSkill*>(brain->skill.get()); }
    const Ship* ship() const { return brain->ship.get(); }
};
AT(GunRing, passesRight, 0x11D4); AT(GunRing, slotNow, 0x11E8); AT(GunRing, dodging, 0x11FC); AT(GunRing, steer, 0x120C); AT(GunRing, goal, 0x1228); AT(GunRing, kind, 0x1234);
AT(GunRing, ownCurve, 0x12C0); AT(GunRing, threats, 0x14A0);
static_assert(sizeof(GunRing) == 0x14AC);
struct GunFightState : CaptainState { GunRing ring; float untilLanding; };   // seconds
AT(GunFightState, untilLanding, 0x14B4);

const Headquarters* targetBase(const GunRing* ring);                         // null = the target is something else
void scoreDistance(GunRing* ring);                                           // and choose the distance
void scoreGuns(GunRing* ring);
void scoreThreats(GunRing* ring, float seconds);
void scoreCourse(GunRing* ring, float seconds);
inline float damageOf(const Unit* unit, FireCase* fire) { return callFloat(::game::exe::fn::unit::expectedDamage, unit, {fire}); }
inline bool isLedByPlayer(const Ship* ship) { return callVia<bool>(k3_00778890, ::game::exe::fn::entity::isOccupantOwner, ship); }                                     // ?
inline void look(GunRing* ring, float seconds) { call(::game::exe::fn::shipAi::approachFrameState, ring, {seconds}); }                                    // where the target is, what kind of fight
}  // namespace game::ai
