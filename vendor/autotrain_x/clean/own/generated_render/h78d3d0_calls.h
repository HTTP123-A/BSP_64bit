#pragma once
#include "h78d3d0_types.h"

namespace game::h78d3d0 {

namespace exe {
inline float Vector3f_Length(Word self) { return callFloat(0x419440, self); }
inline Vec3* Vector3f_Cross(Word result, Word a, Word b) { return callRegisters<Vec3*>(0x4F9B30, result, a, {b}); }
inline float GameWorld_SampleWaterHeight(Word self, float x, float z) { return callFloat(0x78CF20, self, {x, z}); }
}
}
