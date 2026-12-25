// depth_speed.h - the speed a ship can reach where it is now: a submerged submarine is slower than on the surface. One home for that question (24.12.2026).
// The exe slows the boat in its engine (825F20: throttle x ShipGlobals.SubmarineDepthSpeedMul below 3 m), but its captain, its formation and its attack plan
// divide by the speed on the surface: a submerged boat that is told to run 4 m/s asks for 4 / 10 of its throttle and makes 1.8. That is the exe's own fault,
// and [realism] sub_speed makes it larger (a Type B has 0.34 of its surface speed), so the cure belongs to that key:
//   sub_speed=0   shareAtDepth is 1 everywhere: the computer steers as in the exe
//   sub_speed=1   the computer reckons with ShipGlobals.RealismSubmergedKnots[Class.ID], or with the game's own factor for a class without a row
// The engine (motion.cpp) takes submergedShareOf in both cases. Test: tests/ship_step/run.py depth captain ceiling probes --plant.
#pragma once

namespace ships {
float submergedShareOf(const void* ship);                                    // of its speed on the surface, when submerged
bool isSubmerged(const void* ship);                                          // a submarine lower than 3 m: where the engine slows down
float shareAtDepth(const void* ship);                                        // what the computer reckons with, at the present depth; null: 1
inline float speedAtDepth(const void* ship, float surfaced) { return surfaced * shareAtDepth(ship); }
// the throttle for a speed. `surfaced`: what the ship makes at full throttle on the surface. Submerged, never more than full speed (or than was asked for on the surface)
float throttleForSpeed(const void* ship, float speed, float surfaced);
}  // namespace ships
