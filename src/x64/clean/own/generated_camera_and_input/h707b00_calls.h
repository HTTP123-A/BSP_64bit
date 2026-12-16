#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h707b00_types.h"

namespace game::h707b00 {
inline Ref<Game>& g_game = global<Ref<Game>>(game::exe::var::theGame);
namespace exe {
inline void SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { call(game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline void Transform_RefreshWorldMatrix(Word self) { call(game::exe::fn::node::refreshWorld, self); }
inline void Vector3f_TransformAffinePointViaScratch(Word result, Word point, Word world) { callRegistersVia<u32>(k3_00414D10, game::exe::fn::other::BSP_Vector3f_TransformAffinePointViaScratch, result, point, {world}); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegisters(game::exe::fn::other::BSP_Math_MinFloatByRef, self, edx_); }
inline float Vector3f_Length(Word self) { return callFloat(game::exe::fn::other::BSP_Vector3f_Length, self); }
inline Vec3* Vector3f_SubtractTo(Word self, Word a1, Word a2) { return call<Vec3*>(game::exe::fn::other::BSP_Vector3f_SubtractTo, self, {a1, a2}); }
inline void Vector3f_AddInPlace(Word self, Word a1) { call(game::exe::fn::other::BSP_Vector3f_AddInPlace, self, {a1}); }
inline void Geometry_NormalizeVectorWithFloor(Word self) { call(game::exe::fn::math::normalize, self); }
inline Vec3* Vector3f_Cross(Word self, Word edx_, Word a1) { return callRegisters<Vec3*>(game::exe::fn::other::BSP_Vector3f_Cross, self, edx_, {a1}); }
inline void FishSchoolModel_RespawnFish(Word self) { call(game::exe::fn::models::BSP_FishSchoolModel_RespawnFish, self); }
}
}
