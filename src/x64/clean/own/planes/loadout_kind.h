// loadout_kind.h - the kind of a weapon in a plane's weapon set (Equipments): what the line of the set (loadout_text.h) and the icons of the sets
// tell apart. The kind comes from the class of the shot the platform drops, never from a name:
//   shotKind = ShotClass+8 (Lua Type of the row in Bullets; numbers of the game's makers, own/weapons/parts/births.cpp, and kMissileShot of ours)
//   vehicle  = Class.ID of the missile's vehicle (Lua KamikazePlaneClass; own/weapons/missile_kind.h vehicleFieldOf says where a class keeps it), 0 = none
// Python twin of the numbers and check over the data: tools/loadout/loadout_lines.py. No game calls: the offline test includes it as it is.
#pragma once
#include <cstdint>
#include "../weapons/missile_kind.h"
#include "../weapons/missiles/aam_lock.h"

namespace planes_loadout {

enum class Kind : uint8_t { Gun, Bomb, Torpedo, DepthCharge, Rocket, MissileAir, MissileShip, MissileLand, Mine, Other };
inline constexpr int kKinds = 10;

// a missile against planes / against ships / a cruise missile (land targets; it can be given a ship, too: SmartMissile .land in smartweapons.lua)
struct MissileRow { int32_t vehicle; Kind kind; };
inline constexpr MissileRow kMissiles[] = {                                 // the air-to-air ones with a lock are rows of aam_lock.h kAirToAir
    {1026, Kind::MissileAir},                                                // AIM-54 Phoenix: no row there yet (missile_kind.h)
    {156, Kind::MissileShip}, {370, Kind::MissileShip},                      // MXY7 Ohka, Funryu: the game's piloted ones
    {970, Kind::MissileShip}, {980, Kind::MissileShip}, {981, Kind::MissileShip}, {983, Kind::MissileShip}, {994, Kind::MissileShip},   // Harpoon, P-1000, YJ-18, P-700, Kalibr
    {972, Kind::MissileLand}, {995, Kind::MissileLand}, {1000, Kind::MissileLand}, {1001, Kind::MissileLand},                            // Tomahawk, Granat, AGM-109, Kh-55
    {1013, Kind::MissileLand}, {1014, Kind::MissileLand}, {1015, Kind::MissileLand},                                                     // the small copies of the last two
};
constexpr Kind missileKindOf(int32_t vehicle) {
    if (weapons::missile::aam::isAirToAir(vehicle)) return Kind::MissileAir;
    for (const MissileRow& m : kMissiles) if (m.vehicle == vehicle) return m.kind;
    return Kind::Other;                                                      // a missile nobody has sorted: the data check refuses it
}

inline constexpr int32_t kBombShot = 9, kTorpedoShot = 10, kDepthChargeShot = 11, kPilotedShot = weapons::missile::kDummyKamikazePlaneShot,
                         kFlakShot = 16, kRocketShot = 18, kMineShot = 19,
                         kTargetShot = 12, kParatrooperShot = 15;             // both Kind::Other. 1..3 machine guns, 4..7 artillery, 17 a crashing plane

constexpr Kind kindOf(int32_t shotKind, int32_t vehicle) {
    if ((shotKind >= 1 && shotKind <= 7) || shotKind == kFlakShot) return Kind::Gun;
    switch (shotKind) {
        case kBombShot: return Kind::Bomb;
        case kTorpedoShot: return Kind::Torpedo;
        case kDepthChargeShot: return Kind::DepthCharge;
        case kRocketShot: return Kind::Rocket;
        case kMineShot: return Kind::Mine;
        case kPilotedShot: case weapons::missile::kMissileShot: return missileKindOf(vehicle);
        default: return Kind::Other;
    }
}
// a missile against planes is not asked here: g++ with the package's -fno-delete-null-pointer-checks takes isAirToAir (a pointer != nullptr) for no constant
static_assert(kindOf(kBombShot, 0) == Kind::Bomb && kindOf(weapons::missile::kMissileShot, 1000) == Kind::MissileLand);
static_assert(static_cast<int>(Kind::Other) + 1 == kKinds);

}  // namespace planes_loadout
