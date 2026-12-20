#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "fish_school_model_update_camera_fade_types.h"

namespace game::camera_input_fish_school_model_update_camera_fade {
inline Ref<Game>& g_game = owners::game<Ref<Game>>();
namespace exe {
inline void SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { callVia<u32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline void Transform_RefreshWorldMatrix(Word self) { callVia<u32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline void Vector3f_TransformAffinePointViaScratch(Word result, Word point, Word world) { callRegistersVia<u32>(k3_00414D10, game::exe::fn::other::BSP_Vector3f_TransformAffinePointViaScratch, result, point, {world}); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415510, game::exe::fn::other::BSP_Math_MinFloatByRef, self, edx_); }
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline Vec3* Vector3f_SubtractTo(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_00427C90, game::exe::fn::other::BSP_Vector3f_SubtractTo, self, {a1, a2}); }
inline void Vector3f_AddInPlace(Word self, Word a1) { callVia<u32>(k3_0042AEB0, game::exe::fn::other::BSP_Vector3f_AddInPlace, self, {a1}); }
inline void Geometry_NormalizeVectorWithFloor(Word self) { callVia<u32>(k3_0042B260, game::exe::fn::math::normalize, self); }
inline Vec3* Vector3f_Cross(Word self, Word edx_, Word a1) { return callRegistersVia<Vec3*>(k3_004F9B30, game::exe::fn::other::BSP_Vector3f_Cross, self, edx_, {a1}); }
inline void FishSchoolModel_RespawnFish(Word self) { callVia<u32>(k3_007077B0, game::exe::fn::models::BSP_FishSchoolModel_RespawnFish, self); }
}
}
