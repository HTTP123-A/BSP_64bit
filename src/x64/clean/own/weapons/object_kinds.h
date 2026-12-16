// object_kinds.h - the numbers the game's isKindOf(kind) answers to: every object answers for its own kind and for all kinds it is built on.
// Checked against the exe (16/12): each class's isKindOf compares with these numbers, e.g. torpedoClassIs 0x6EA550 = 43, 42, 41,
// bombClassIs 0x6EA2A0 = 42, 41, dummyIs 0x6FE9F0 = 45, 42, 2, 1 and its own kind at +0xC4. "?" = name only from its use.
#pragma once
#include <cstdint>

namespace weapons::kinds {
enum Kind : int32_t {
    kInWorld0 = 0, kInWorld1 = 1, kInWorld2 = 2,                          // ? every thing in the world answers these three (also bombs)
    kDevice = 4, kUnit = 5, kShip = 6, kTorpedoBoat = 14,
    kPlane = 15, kLevelBomber = 16, kTorpedoBomber = 17, kDiveBomber = 18, kKamikaze = 23,
    kSquadron = 24,                                                       // ? parts/movie.cpp
    kGunBase = 30,                                                        // every weapon on a unit (guns, racks, catapults)
    kGun = 32, kFixedGun, kTurningGun, kRapidTurningGun, kSingleTurningGun, kBombRack, kMultipleBombRack, kDepthChargeRack, kCatapult,
    kShot = 41,
    kBomb = 42,                                                           // the basic ordnance: torpedoes, depth charges, dummies, rockets ... are built on it
    kTorpedo = 43, kDepthCharge = 44,
    kDummy = 45,                                                          // stands for another thing: DummyTarget, DummySubmarine, the piloted bomb
    kDummyKamikaze = 47,                                                  // the piloted bomb a plane carries (Lua DummyKamikazePlane)
    kParatrooper = 49, kFlakShell = 50, kRocket = 51,
    kMissile = 56,                                                        // ours: a rocket of the shot kind Missile (missile_kind.h); nobody in the exe asks 56
    kSoldier = 58, kPlatform = 68,                                    // ? shots/impact.cpp
};
}  // namespace weapons::kinds
