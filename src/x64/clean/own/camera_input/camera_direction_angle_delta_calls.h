#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "camera_direction_angle_delta_types.h"

namespace game::camera_input_camera_direction_angle_delta {

namespace exe {
inline bool isFinite(double value) {
    u32 words[2];
    std::memcpy(words, &value, sizeof(words));
    return callVia<s32>(k3_00BFA4EC, game::exe::fn::other::LIBCRT_unmatched_00bfa4ec, 0, {words[0], words[1]}) != 0;
}
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline float Geometry_AsinClamped(float a1) { return callFloatVia(k3_0042CF10, game::exe::fn::other::BSP_Geometry_AsinClamped, 0, {a1}); }
inline float Math_SubtractWrappedAngle(float a1, float a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
}
}
