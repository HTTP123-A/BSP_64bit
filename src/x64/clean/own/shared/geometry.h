// geometry.h - sums with matrices, lines and angles that many subjects share.
#pragma once
#include "vectors.h"

namespace game {
Matrix inverseOf(const Matrix& m);                                        // rows at right angles, each may be scaled; the fourth column stays (0xB63B30)
Matrix rigidInverseOf(const Matrix& m);                                   // rows of length 1: the turn transposed (0x85DEA0)
Matrix turnAboutFront(float angle);
Turn turnFromAngles(float pitch, float heading, float roll);              // roll first, then pitch, then heading
struct Angles { float pitch, heading, roll; };
Angles anglesOf(const Turn& t);                                           // nose straight up or down: all of the turn is in heading, roll is 0
Turn squareToUp(const Turn& t);                                           // right angles and length 1 again: up keeps its direction
Turn squareToFront(const Turn& t);
Matrix viewFrom(Vec3 eye, Vec3 target, Vec3 up);                          // world to eye (0xB63F10)

struct OnLine { Vec3 point; float distance; };
OnLine nearestOnLine(Vec3 point, Vec3 start, Vec3 direction);             // direction has length 1
bool isBeside(Vec3 point, Vec3 start, Vec3 end);                          // the foot of the point lies between the two ends
struct Way { Vec3 start, end; };
bool enterBox(const Box& box, const Way& way, Vec3& place, int* side = nullptr);                                                                                // from within: the start; side = axis of the side it comes through
float interpolateClamped(float x0, float y0, float x1, float y1, float x);                                                                                      // never outside y0 ... y1
float stepTowards(float from, float to, float step);
float wrapAngle(float angle);                                             // to -pi ... pi
}  // namespace game
