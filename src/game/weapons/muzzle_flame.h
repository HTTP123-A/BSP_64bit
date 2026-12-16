// muzzle_flame.h - where the flame of a shot stands in the muzzle node of its gun.
#pragma once
#include "vector_math.h"

namespace weapon_cpp {
// The game makes the flames of a shot (the fire effect and the steady fire of a held trigger) in the gun's muzzle node, turned a quarter
// about x: the flame's up (y) axis lies along the barrel (z) and its forward points down. The streak particles of a flame stretch along
// that up axis (machinegun_shot_*.pes: VerticalSpeed 2 against Speed 0.1). The game keeps this turn in a static matrix made at start-up
// (the rotation about x by a quarter turn) and Gun_SpawnShotAndEffects copies it, then puts the barrel's place into it.
// With the upright axes instead, every flame stood straight up out of the gun (owner, B10.26: AA guns of a small US ship in harbour).
inline Axes flameAxes() { return turnAroundX(kHalfPi); }
inline Matrix flameInMuzzle(const Vec3& inGun) { return matrixOf(flameAxes(), inGun); }
}  // namespace weapon_cpp
