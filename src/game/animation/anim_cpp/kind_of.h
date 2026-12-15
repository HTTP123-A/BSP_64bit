// kind_of.h - "is this object of that kind?" of 28 classes (called millions of times in a battle).
// Every class answers yes for its own number and for the numbers of everything it is derived from; objects on the map also for the number kept at +C4h.
#pragma once
#include "anim_types.h"

namespace anim::kind_of {

// Class numbers of the game. The names follow the classes that answer to them; kPlaced, kMapObject, kDevice, kBarrelGun and the kKindNN are guesses or unnamed.
enum Kind : uint32_t {
    kEntity = 0x00,
    kPlaced = 0x01,
    kMapObject = 0x02,
    kKind03 = 0x03,
    kUnit = 0x04,
    kVehicle = 0x05,
    kShip = 0x06,
    kDestroyer = 0x07,
    kCruiser = 0x0A,
    kCargo = 0x0B,
    kLandingShip = 0x0C,
    kPlane = 0x0F,
    kPlaneBomber = 0x10,
    kPlaneFighter = 0x13,
    kPlaneSquadron = 0x18,
    kLandVehicle = 0x19,
    kLandFort = 0x1B,
    kDevice = 0x1E,
    kGun = 0x20,
    kRapidFireGun = 0x21,
    kBarrelGun = 0x22,
    kRotatingGun = 0x23,
    kStaticGun = 0x24,
    kBombPlatform = 0x25,
    kMultipleBombPlatform = 0x26,
    kDepthChargeLauncher = 0x27,
    kCatapult = 0x28,
    kBullet = 0x29,
    kBomb = 0x2A,
    kStationary = 0x36,
    kKind37 = 0x37,
    kKind3A = 0x3A,
    kKind3E = 0x3E,
    kMovieCameraPosition = 0x42,
    kAirfield = 0x45,
    kKind48 = 0x48,
};

struct Entity {
    uint8_t unknown00[0xC4];
    uint32_t scriptKind;   // one more number this very object answers to (name guessed)
};
static_assert(offsetof(Entity, scriptKind) == 0xC4);

// is `kind` one of the numbers?
template <uint32_t... kinds> constexpr bool isOneOf(uint32_t kind) { return ((kind == kinds) || ...); }
template <uint32_t... kinds> inline uint32_t answers(const Entity* self, uint32_t kind) { return isOneOf<kinds...>(kind) || kind == self->scriptKind; }

inline uint32_t __fastcall isAirfieldKind(const Entity* self, int, uint32_t kind) { return answers<kVehicle, kUnit, kMapObject, kPlaced, kEntity, kAirfield>(self, kind); }
inline uint32_t __fastcall isBombPlatformKind(const Entity* self, int, uint32_t kind) { return answers<kBombPlatform, kGun, kDevice, kUnit, kMapObject, kPlaced, kEntity>(self, kind); }
inline uint32_t __fastcall isCargoKind(const Entity* self, int, uint32_t kind) { return answers<kCargo, kShip, kVehicle, kUnit, kMapObject, kPlaced, kEntity>(self, kind); }
inline uint32_t __fastcall isCatapultKind(const Entity* self, int, uint32_t kind) { return answers<kCatapult, kGun, kDevice, kUnit, kMapObject, kPlaced, kEntity>(self, kind); }
inline uint32_t __fastcall isLandFortKind(const Entity* self, int, uint32_t kind) { return answers<kLandFort, kVehicle, kUnit, kMapObject, kPlaced, kEntity>(self, kind); }
inline uint32_t __fastcall isCruiserKind(const Entity* self, int, uint32_t kind) { return answers<kCruiser, kShip, kVehicle, kUnit, kMapObject, kPlaced, kEntity>(self, kind); }
inline uint32_t __fastcall isSTGunKind(const Entity* self, int, uint32_t kind) { return answers<kStaticGun, kBarrelGun, kGun, kDevice, kUnit, kMapObject, kPlaced, kEntity>(self, kind); }
inline uint32_t __fastcall isDestroyerKind(const Entity* self, int, uint32_t kind) { return answers<kDestroyer, kShip, kVehicle, kUnit, kMapObject, kPlaced, kEntity>(self, kind); }
inline uint32_t __fastcall isRFSGunKind(const Entity* self, int, uint32_t kind) { return answers<kRapidFireGun, kGun, kDevice, kUnit, kMapObject, kPlaced, kEntity>(self, kind); }
inline uint32_t __fastcall isRTGunKind(const Entity* self, int, uint32_t kind) { return answers<kRotatingGun, kBarrelGun, kGun, kDevice, kUnit, kMapObject, kPlaced, kEntity>(self, kind); }
inline uint32_t __fastcall isLandingShipKind(const Entity* self, int, uint32_t kind) { return answers<kLandingShip, kShip, kVehicle, kUnit, kMapObject, kPlaced, kEntity>(self, kind); }
inline uint32_t __fastcall isPlaneBomberKind(const Entity* self, int, uint32_t kind) { return answers<kPlaneBomber, kPlane, kVehicle, kUnit, kMapObject, kPlaced, kEntity>(self, kind); }
inline uint32_t __fastcall isPlaneFighterKind(const Entity* self, int, uint32_t kind) { return answers<kPlaneFighter, kPlane, kVehicle, kUnit, kMapObject, kPlaced, kEntity>(self, kind); }
inline uint32_t __fastcall isPlaneSquadronGenKind(const Entity* self, int, uint32_t kind) { return answers<kPlaneSquadron, kMapObject, kPlaced, kEntity>(self, kind); }
inline uint32_t __fastcall isClassId1EKind(const Entity* self, int, uint32_t kind) { return answers<kDevice, kUnit, kMapObject, kPlaced, kEntity>(self, kind); }
inline uint32_t __fastcall isStationaryKind(const Entity* self, int, uint32_t kind) { return answers<kStationary, kEntity>(self, kind); }
inline uint32_t __fastcall isClassId48Kind(const Entity* self, int, uint32_t kind) { return answers<kKind48, kEntity>(self, kind); }
inline uint32_t __fastcall isClassId03Kind(const Entity* self, int, uint32_t kind) { return answers<kKind03, kPlaced, kEntity>(self, kind); }
inline uint32_t __fastcall isClassId3AKind(const Entity* self, int, uint32_t kind) { return answers<kKind3A, kKind37, kEntity>(self, kind); }
inline uint32_t __fastcall isClassId3EKind(const Entity* self, int, uint32_t kind) { return answers<kKind3E, kKind37, kEntity>(self, kind); }
inline uint32_t __fastcall isMovieCamPosKind(const Entity* self, int, uint32_t kind) { return answers<kMovieCameraPosition, kPlaced, kEntity>(self, kind); }

// asked of the class record, not of the object on the map
inline uint32_t __stdcall isGunClassBase20Kind(uint32_t kind) { return isOneOf<kGun, kDevice, kUnit>(kind); }
inline uint32_t __stdcall isMultipleBombPlatformClassKind(uint32_t kind) { return isOneOf<kMultipleBombPlatform, kBombPlatform, kGun, kDevice, kUnit>(kind); }
inline uint32_t __stdcall isDepthChargeLauncherClassKind(uint32_t kind) { return isOneOf<kDepthChargeLauncher, kStaticGun, kBarrelGun, kGun, kDevice, kUnit>(kind); }
inline uint32_t __stdcall isBombClassKind(uint32_t kind) { return isOneOf<kBomb, kBullet>(kind); }
inline uint32_t __stdcall isPlaneFighterClassKind(uint32_t kind) { return isOneOf<kPlaneFighter, kPlane, kVehicle, kUnit>(kind); }
inline uint32_t __stdcall isLandVehicleClassKind(uint32_t kind) { return isOneOf<kLandVehicle, kVehicle, kUnit>(kind); }
inline uint32_t __stdcall isDestroyerClassKind(uint32_t kind) { return isOneOf<kDestroyer, kShip, kVehicle, kUnit>(kind); }

}  // namespace anim::kind_of
