// kinds.cpp - "are you a ...?": every object and every class of the game answers for its own kind and for all kinds it is built on. Also names and numbers of kinds.
// The game asks this more often than anything else, so each answer is one look into a set of bits.
#include "../../shared/game.h"
#include "../object_kinds.h"
#include "../missile_kind.h"

namespace weapons::kinds {
using namespace game;
namespace {
constexpr u64 setOf(std::initializer_list<s32> kinds) { u64 bits = 0; for (s32 kind : kinds) bits |= u64(1) << kind; return bits; }
constexpr bool holds(u64 kinds, s32 kind) { return static_cast<u32>(kind) < 64 && (kinds >> kind & 1) != 0; }

// what all guns, planes, ... are besides their own kind
constexpr u64 kGunClass = setOf({kGun, kGunBase, kDevice}), kPlaneClass = setOf({kPlane, kUnit, kDevice}), kOrdnanceClass = setOf({kBomb, kShot});
constexpr u64 kInWorld = setOf({kInWorld2, kInWorld1, kInWorld0}), kOrdnanceThing = setOf({kBomb}) | kInWorld, kPlaneThing = kPlaneClass | kInWorld;

struct Thing { u8 unknown00[0xC4]; s32 kind; };
template <u64 KINDS> s32 classIs(s32 kind) { return holds(KINDS, kind); }
template <u64 KINDS> s32 thingIs(const Thing* thing, s32 kind) { return holds(KINDS, kind) || kind == thing->kind; }

// a rocket whose class is of the shot kind Missile is also a kMissile: the class answers by its kind (ShotClass+8), the rocket by its class
// (Bomb+310h Flight, +4 its class). Both are the game's Rocket objects otherwise (the Missile row of racks/launch.cpp makes a RocketClass).
struct ShotClassHead { u32 table, unknown04; s32 kind; };
struct RocketThing { u8 unknown000[0xC4]; s32 kind; u8 unknown0C8[0x314 - 0xC8]; Ref<ShotClassHead> cls; };
static_assert(offsetof(RocketThing, cls) == 0x314);
constexpr u64 kRocketClass = kOrdnanceClass | setOf({kRocket}), kRocketThing = kOrdnanceThing | setOf({kRocket});
static_assert(kMissile > 255, "kMissile must stay outside the exe's kind numbers (all below 0x100; 56 was the exe's ClassId38)");
bool isMissileClass(const ShotClassHead* cls) { return cls != nullptr && cls->kind == missile::kMissileShot; }
s32 rocketClassIs(const ShotClassHead* cls, s32 kind) { return holds(kRocketClass, kind) || (kind == kMissile && isMissileClass(cls)); }
s32 rocketIs(const RocketThing* rocket, s32 kind) {
    return holds(kRocketThing, kind) || kind == rocket->kind || (kind == kMissile && isMissileClass(rocket->cls.get()));
}

template <u32 VALUE> u32 always() { return VALUE; }                       // the name of a class, the number of a kind
float one() { return 1.0f; }
void* noShot(u32, u32, u32, u32, u32, u32, u32) { return nullptr; }       // a class of shots that cannot be fired

#define CLASS(ADDRESS, NAME, ...) {ADDRESS, "weapon_kinds", NAME, entryOf<x32::CC_STDCALL, &classIs<__VA_ARGS__>>()}
#define THING(ADDRESS, NAME, ...) {ADDRESS, "weapon_kinds", NAME, entryOf<x32::CC_THISCALL, &thingIs<__VA_ARGS__>>()}
#define VALUE(ADDRESS, NAME, RESULT) {ADDRESS, "weapon_kinds", NAME, GAME_STDCALL(always<RESULT>)}
x32::Rep rows[] = {
    CLASS(0x440790, "isDevice", setOf({kDevice})),
    CLASS(0x4407B0, "gunBaseClassIs", setOf({kGunBase, kDevice})),
    CLASS(0x442C70, "bombRackClassIs", kGunClass | setOf({kBombRack})),
    CLASS(0x442DB0, "fixedGunClassIs", kGunClass | setOf({kFixedGun})),
    CLASS(0x442E50, "rapidTurningGunClassIs", kGunClass | setOf({kTurningGun, kRapidTurningGun})),
    CLASS(0x442EE0, "singleTurningGunClassIs", kGunClass | setOf({kTurningGun, kSingleTurningGun})),
    CLASS(0x443010, "catapultClassIs", kGunClass | setOf({kCatapult})),
    {0x6EA370, "weapon_kinds", "rocketClassIs", entryOf<x32::CC_THISCALL, &rocketClassIs>()},
    CLASS(0x6EA3E0, "depthChargeClassIs", kOrdnanceClass | setOf({kDepthCharge})),
    CLASS(0x6EA550, "torpedoClassIs", kOrdnanceClass | setOf({kTorpedo})),
    CLASS(0x6EA830, "dummyKamikazeClassIs", kOrdnanceClass | setOf({kDummy, kDummyKamikaze, kKamikaze})),
    CLASS(0x953470, "levelBomberClassIs", kPlaneClass | setOf({kLevelBomber})),
    CLASS(0x953500, "kamikazeClassIs", kPlaneClass | setOf({kKamikaze})),
    CLASS(0x953590, "diveBomberClassIs", kPlaneClass | setOf({kDiveBomber})),
    CLASS(0x953620, "torpedoBomberClassIs", kPlaneClass | setOf({kTorpedoBomber})),
    CLASS(0x963E90, "torpedoBoatClassIs", setOf({kTorpedoBoat, kShip, kUnit, kDevice})),

    THING(0x6E2790, "bombIs", kOrdnanceThing),
    THING(0x6FCA80, "depthChargeIs", kOrdnanceThing | setOf({kDepthCharge})),
    THING(0x6FE050, "depthChargeRackIs", kGunClass | kInWorld | setOf({kTurningGun, kSingleTurningGun, kDepthChargeRack})),
    THING(0x6FEA30, "dummyKamikazeIs", kOrdnanceThing | setOf({kDummy, kDummyKamikaze})),
    THING(0x70CB80, "flakShellIs", setOf({kFlakShell, kShot, kInWorld0})),
    {0x80ACB0, "weapon_kinds", "rocketIs", entryOf<x32::CC_THISCALL, &rocketIs>()},
    THING(0x856260, "torpedoIs", kOrdnanceThing | setOf({kTorpedo})),
    THING(0x857DC0, "torpedoBoatIs", kInWorld | setOf({kTorpedoBoat, kShip, kUnit, kDevice})),
    THING(0x9534A0, "kamikazeIs", kPlaneThing | setOf({kKamikaze})),
    THING(0x953530, "diveBomberIs", kPlaneThing | setOf({kDiveBomber})),
    THING(0x9535C0, "torpedoBomberIs", kPlaneThing | setOf({kTorpedoBomber})),

    VALUE(0x442C20, "kindOfGun", kGun), VALUE(0x442CA0, "kindOfBombRack", kBombRack), VALUE(0x442D30, "kindOfMultipleBombRack", kMultipleBombRack),
    VALUE(0x442DE0, "kindOfFixedGun", kFixedGun), VALUE(0x442E80, "kindOfRapidTurningGun", kRapidTurningGun), VALUE(0x442F10, "kindOfSingleTurningGun", kSingleTurningGun),
    VALUE(0x442F70, "kindOfDepthChargeRack", kDepthChargeRack), VALUE(0x951DB0, "kindOfKamikaze", kKamikaze),
    VALUE(0x7B6CE0, "taskOfRockets", 9), VALUE(0x7D7790, "roleOfLevelBomber", 7),

    // names: addresses of texts in the game
    VALUE(0x442CB0, "MBombPlatform", 0xCE458C), VALUE(0x442D40, "MMultipleBombPlatform", 0xCE45C8), VALUE(0x442DF0, "MRFSGun", 0xCE460C), VALUE(0x442E90, "MRTGun", 0xCE4640),
    VALUE(0x442F20, "MSTGun", 0xCE4674), VALUE(0x442F80, "MDepthChargeLauncher", 0xCE46A8), VALUE(0x6E8410, "MBullet", 0xCFA15C), VALUE(0x6EA1E0, "MArtilleryBullet", 0xCFA464),
    VALUE(0x6EA220, "MKamikazePlane", 0xCFA4A0), VALUE(0x6EA290, "MBomb", 0xCFA4D4), VALUE(0x6EA360, "MRocket", 0xCFA500), VALUE(0x6EA3D0, "MDepthCharge", 0xCFA52C),
    VALUE(0x6EA4A0, "MFlakBullet", 0xCFA560), VALUE(0x6EA520, "MTorpedo", 0xCFA590), VALUE(0x6EA820, "MDummyKamikazePlane", 0xCFA664), VALUE(0x8561D0, "Torpedo", 0xCE544C),
    VALUE(0x951C10, "MPlaneDiveBomber", 0xD19F34), VALUE(0x951CF0, "MPlaneTorpedoBomber", 0xD1A20C), VALUE(0x951DD0, "MPlaneKamikaze", 0xD1A4E4), VALUE(0x951E20, "MPlaneBomber", 0xD1A524),
    VALUE(0x963E80, "MTorpedoBoat", 0xD1AEA8),
    VALUE(0x6F81F0, "artillery", 0xCFB3F4), VALUE(0x6F8290, "torpedo", 0xCFB414), VALUE(0x6F8330, "divebomb", 0xCFB430), VALUE(0x6F83D0, "levelbomb", 0xCFB450),
    VALUE(0x6F8470, "dropkamikaze", 0xCFB470), VALUE(0x6F8510, "depthcharge", 0xCFB494), VALUE(0x6F85B0, "rocket", 0xCFB4B4), VALUE(0x6F86F0, "kamikaze", 0xCFB4EC),
    {0x6E8420, "weapon_kinds", "one", GAME_STDCALL(one)},
    {0x6EA230, "weapon_kinds", "noShot", GAME_STDCALL(noShot)},
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace weapons::kinds
