#pragma once
#include "h78d3d0_types.h"

namespace game::h78d3d0 {

namespace exe {
inline float Vector3f_Length(Word self) { return callFloat(game::exe::fn::other::BSP_Vector3f_Length, self); }
inline Vec3* Vector3f_Cross(Word result, Word a, Word b) { return callRegisters<Vec3*>(game::exe::fn::other::BSP_Vector3f_Cross, result, a, {b}); }
inline float GameWorld_SampleWaterHeight(Word self, float x, float z) { return callFloat(game::exe::fn::sea::waveHeight, self, {x, z}); }
}
}
