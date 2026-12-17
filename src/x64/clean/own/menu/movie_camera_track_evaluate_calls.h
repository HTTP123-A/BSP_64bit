#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "movie_camera_track_evaluate_types.h"

namespace game::menu_movie_camera_track_evaluate {

namespace exe {
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline bool MovieCameraKeyframe_Step(Word self, Word a1) { return callVia<bool>(k3_007911E0, game::exe::fn::camera::MovieCameraKeyframe_Step, self, {a1}); }
inline float MovieCameraKeyframe_Weight(Word self, Word a1, Word a2) { return callFloatVia(k3_00795C10, game::exe::fn::camera::MovieCameraKeyframe_Weight, self, {a1, a2}); }
}
}
