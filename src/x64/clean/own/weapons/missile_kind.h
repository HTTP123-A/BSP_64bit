// missile_kind.h - the shot kind Missile (MISSILE_GROUPS_5_6.md section 8): a rocket (Lua Type "Rocket", homing in Rocket_AirStep) that
// knows which missile it is, so it is no longer a fake kamikaze plane (DummyKamikazePlane). Lua Type "Missile" in the table Bullets.
// Everything here is data: the number, the name, where the class keeps its vehicle, and which crew of the launcher fires it.
// No game calls in this file: the offline test (clean/tests/weapon_groups) includes it as it is.
//
// Users: racks/launch.cpp (the class row), parts/shot_values.cpp (the name), parts/kinds.cpp (isKindOf kinds::kMissile), shots/flight.cpp (range),
//        gun.h (crewFor), parts/weapon_groups.h (groups 6 / 7 read the vehicle).
#pragma once
#include <cstddef>
#include <cstdint>
#include "../shared/limits.h"

namespace weapons::missile {
// ShotClass+8. The game's kinds end at 0x13 (WATERMINE, the last name of its table 0xE08E58); 0x14 is the first of ours.
// The exe was read at every place that compares or indexes a kind (MISSILE_GROUPS_5_6.md 8.6, list in 8.7): none of them is a shot class,
// so a 0x14 meets only our C++ (crewFor, deriveRange, shotKindNamed, weapon_groups).
inline constexpr int32_t kMissileShot = 20;
inline constexpr const char* kOwnShotKindNames[] = {"MISSILE"};        // names of the kinds kShotKindsOfGame .. kShotKindCount-1, as the game writes its own
static_assert(kMissileShot >= ::game::limits::kShotKindsOfGame && kMissileShot < ::game::limits::kShotKindCount);
static_assert(sizeof(kOwnShotKindNames) / sizeof(*kOwnShotKindNames) == ::game::limits::kShotKindCount - ::game::limits::kShotKindsOfGame);

// The class: the game's RocketClass (0xE8 bytes, made by shotClass::makeRocket, loaded by its own table) and one field of ours behind it.
inline constexpr uint32_t kRocketClassSize = 232;
inline constexpr uint32_t kVehicleAt = kRocketClassSize;                // Ref<VehicleClass>: the missile's vehicle (Lua KamikazePlaneClass)
inline constexpr uint32_t kMissileClassSize = kVehicleAt + 4;
inline constexpr uint32_t kVehicleIdAt = 0x70;                            // VehicleClass+70h: its number in Lua (Class.ID, the SmartMissile key)
inline constexpr const char* kVehicleKey = "KamikazePlaneClass";       // the same key as the DummyKamikazePlane class (6FF170), so a bullet
                                                                        // changes only its Type when it moves over (step M5)
// The DummyKamikazePlane class keeps the same vehicle at +0xDC (6FF1EE); weapon_groups reads either by this table.
struct VehicleField { int32_t shotKind; uint32_t at; };
inline constexpr int32_t kDummyKamikazePlaneShot = 13;                 // set by its constructor 6EA7F0
inline constexpr VehicleField kVehicleFields[] = {{kDummyKamikazePlaneShot, 0xDC}, {kMissileShot, kVehicleAt}};
constexpr int64_t vehicleFieldOf(int32_t shotKind) {                    // -1: this kind of shot has no vehicle
    for (const VehicleField& f : kVehicleFields) if (f.shotKind == shotKind) return f.at;
    return -1;
}

// Missiles switched from DummyKamikazePlane to shot kind Missile (M5):
// - Ship anti-ship / land-attack (Single_Turning_Gun -> gun_fire.h createShot, guided via SmartMissile / msl::MissileTick):
//     970 Harpoon, 972 Tomahawk, 980 P-1000, 981 YJ-18, 983 P-700
// - Ship SAMs (Single_Turning_Gun FLAK -> gun_fire.h createShot, guided via SmartSamProfiles / msl::SamStepBody):
//     973 Standard, 997 5V55R, 998 9M83 (reserved)
// - Air-launched cruise missiles (BombPlatform -> racks.cpp fireIfReady, guided via SmartMissile [air=true] / msl::MissileTick):
//     1000 AGM-109, 1001 Kh-55, 1013 AGM-109 (low85), 1014 AGM-109 (low58), 1015 Kh-55 (low61)
// - Air-launched AAMs (BombPlatform -> racks.cpp fireIfReady, guided via SmartAamFlights / msl::AamStepBody):
//     1010 AIM-9, 1011 R-33, 1029 AIM-120C
//     the AAM row of each (lock of the player's jet, reticle colours, lock tone): missiles/aam_lock.h kAirToAir
// Left as DummyKamikazePlane / SpawnNew:
// - Stock piloted bombs: 156 Ohka, 370 Funryu
// - AIM-54 Phoenix (1026, Bullet 1008): no SmartAamFlights guidance profile yet (user control code; bullet has V0=5, no VMax/Acceleration)
// - Submarine SpawnNew launches (994 Kalibr, 995 Granat, Typhoon 983): spawned as PLANESQUADRON without a bullet class
inline constexpr int32_t kSwitchedShipMissiles[] = {970, 972, 980, 981, 983, 973, 997, 998};
inline constexpr int32_t kSwitchedAirMissiles[] = {1000, 1001, 1013, 1014, 1015, 1010, 1011, 1029};
constexpr bool isSwitchedAirMissile(int32_t vehicleId) {
    for (int32_t id : kSwitchedAirMissiles) if (id == vehicleId) return true;
    return false;
}
constexpr bool isSwitchedMissile(int32_t vehicleId) {
    for (int32_t id : kSwitchedShipMissiles) if (id == vehicleId) return true;
    return isSwitchedAirMissile(vehicleId);
}

// ---- the jet weapon selection of the asm (bsp_ultra's block at exe.tsv ultra::ultra_1255000): the plane it last met (its first HUD frame
// sets it), the rack class chosen, its first automatic choice (1 = still to come), "EMPTY" said, the asm category of the choice.
// parts/weapon_groups.cpp planeMissileKeys writes it (keys 5 / 6 / G), missiles/aam_lock.cpp reads the choice of the player's jet.
struct JetSelection {
    uint32_t plane;
    uint8_t unknown04[8];
    uint32_t rackClass;
    uint8_t unknown10[8];
    uint32_t firstAutoChoice;
    uint8_t unknown1C[0x20];
    uint32_t emptySaid;
    uint8_t unknown40[0x74];
    uint32_t category;
};
static_assert(offsetof(JetSelection, rackClass) == 0x0C && offsetof(JetSelection, firstAutoChoice) == 0x18 &&
              offsetof(JetSelection, emptySaid) == 0x3C && offsetof(JetSelection, category) == 0xB4);

// ---- who fires it. A launcher (Gun) has the crews the game made for its Function (DeviceClass Function, GunClass+80h), 72C6A0:
//   1 AAMACHINEGUN -> bullet crew +390h; 5 FLAK, 6 LIGHTARTILLERYFLAK -> flak crew +394h; 2, 3, 4 (artillery), 6 -> shell crew +398h;
//   7 TORPEDO -> torpedo crew +39Ch; 8 DEPTHCHARGE +3A0h; 9 DEPTHCHARGELAUNCHER +3A4h; 10 BOMBPLATFORM (planes), 11 CATAPULT: none.
// A missile has no crew of its own: it is fired by the one crew its launcher has. That makes the launcher answer the gunnery AI
// (UnitGunneryAi_Tick 864FE0 -> Gun_BotSlotAcceptsTarget 729BC0 -> Gun_SetBotFireTarget 727F10) like any gun of that Function.
// 6 (two crews) and the depth charge throwers are left out on purpose: no missile uses them, and two crews would be a guess.
enum class Crew : uint8_t { None, Bullet, Flak, Shell, Torpedo };
enum Function : int32_t {                                               // DeviceClass Function -> number, 7327B0
    kAaMachineGun = 1, kLightArtillery = 2, kMediumArtillery = 3, kHeavyArtillery = 4, kFlak = 5, kLightArtilleryFlak = 6, kTorpedo = 7,
    kDepthCharge = 8, kDepthChargeLauncher = 9, kBombPlatform = 10, kCatapult = 11,
};
struct FunctionCrew { int32_t function; Crew crew; };
inline constexpr FunctionCrew kMissileCrewByFunction[] = {
    {kAaMachineGun, Crew::Bullet}, {kLightArtillery, Crew::Shell}, {kMediumArtillery, Crew::Shell}, {kHeavyArtillery, Crew::Shell},
    {kFlak, Crew::Flak}, {kTorpedo, Crew::Torpedo},
};
constexpr Crew missileCrewOf(int32_t function) {
    for (const FunctionCrew& f : kMissileCrewByFunction) if (f.function == function) return f.crew;
    return Crew::None;
}
}  // namespace weapons::missile
