// cam_world.h - the questions a camera asks the world. A camera step is pure apart from them: height of the sea, height of the ground, first thing hit by a
// segment, a random number. Every step is a template over a World with the members Water, Ground, Sweep, Segment, Random; the caller decides who answers.
#pragma once
#include "cam_math.h"

namespace cam64 {
struct Hit { uint32_t hit = 0; Vec3 at{}; };
struct Obstacle { uint32_t hit = 0; float boxTop = 0, height = 0; };         // an object with a box: top of the box over the object, the object's own height
}  // namespace cam64
