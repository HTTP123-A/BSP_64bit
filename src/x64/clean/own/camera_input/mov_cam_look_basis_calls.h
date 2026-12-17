#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "mov_cam_look_basis_types.h"

namespace game::camera_input_mov_cam_look_basis {
inline Vec3& g_worldUp = global<Vec3>(game::exe::var::data::data_F8758C);
namespace exe {
inline void EntityPose_RefreshWorld(Word self) { callVia<u32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline void Matrix_OrthonormalizeBasisRows(Word self) { callVia<u32>(k3_0085DC80, game::exe::fn::math::makeSquare, self); }
}
}
