#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "water_surface_normal_types.h"

namespace game::render_water_surface_normal {

namespace exe {
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline Vec3* Vector3f_Cross(Word result, Word a, Word b) { return callRegistersVia<Vec3*>(k3_004F9B30, game::exe::fn::other::BSP_Vector3f_Cross, result, a, {b}); }
inline float GameWorld_SampleWaterHeight(Word self, float x, float z) { return callFloatVia(k3_0078CF20, game::exe::fn::sea::waveHeight, self, {x, z}); }
}
}
