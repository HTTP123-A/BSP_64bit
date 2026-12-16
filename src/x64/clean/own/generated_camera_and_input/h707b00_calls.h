#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h707b00_types.h"

namespace game::h707b00 {
inline Ref<Game>& g_game = global<Ref<Game>>(0xE188A8);
namespace exe {
inline void SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { call(0xB6DA70, self, {a1, a2}); }
inline void Transform_RefreshWorldMatrix(Word self) { call(0xB6DB70, self); }
inline void Vector3f_TransformAffinePointViaScratch(Word result, Word point, Word world) { callRegistersVia<u32>(k3_00414D10, 0x414D10, result, point, {world}); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415510, self, edx_); }
inline float Vector3f_Length(Word self) { return callFloat(0x419440, self); }
inline Vec3* Vector3f_SubtractTo(Word self, Word a1, Word a2) { return call<Vec3*>(0x427C90, self, {a1, a2}); }
inline void Vector3f_AddInPlace(Word self, Word a1) { call(0x42AEB0, self, {a1}); }
inline void Geometry_NormalizeVectorWithFloor(Word self) { call(0x42B260, self); }
inline Vec3* Vector3f_Cross(Word self, Word edx_, Word a1) { return callRegisters<Vec3*>(0x4F9B30, self, edx_, {a1}); }
inline void FishSchoolModel_RespawnFish(Word self) { call(0x7077B0, self); }
}
}
