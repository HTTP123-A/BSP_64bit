#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "mov_cam_steer_angles_types.h"

namespace game::camera_input_mov_cam_steer_angles {

namespace exe {
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline Vec2* Vector2f_ScaleToLength(Word result, Word vector, float length) { return callRegistersVia<Vec2*>(k3_00793800, game::exe::fn::other::BSP_Vector2f_ScaleToLength, result, vector, {length}); }
}
}
