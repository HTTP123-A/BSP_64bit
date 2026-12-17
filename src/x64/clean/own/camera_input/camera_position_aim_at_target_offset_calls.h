#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "camera_position_aim_at_target_offset_types.h"

namespace game::camera_input_camera_position_aim_at_target_offset {

namespace exe {
inline void EntityPose_RefreshWorld(Word self) { callVia<u32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline float Geometry_AsinClamped(float a1) { return callFloatVia(k3_0042CF10, game::exe::fn::other::BSP_Geometry_AsinClamped, 0, {a1}); }
}
}
