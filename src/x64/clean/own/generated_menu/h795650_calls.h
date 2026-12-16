#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h795650_types.h"

namespace game::h795650 {
inline Ref<Object_11>& g_E188A8 = global<Ref<Object_11>>(0xE188A8);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
inline float& g_F8758C = global<float>(0xF8758C);
inline float& g_F87590 = global<float>(0xF87590);
inline float& g_F87594 = global<float>(0xF87594);
namespace exe {
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline Vec3* Vector3f_AddTo(Word self, Word a1, Word a2) { return callVia<Vec3*>(k3_004142A0, 0x4142A0, self, {a1, a2}); }
inline Vec3* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<Vec3*>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline Vec3* Vector3f_Normalize(Word self, Word edx_) { return callRegisters<Vec3*>(0x419510, self, edx_); }
inline Vec3* Vector3f_SubtractTo(Word self, Word a1, Word a2) { return call<Vec3*>(0x427C90, self, {a1, a2}); }
inline Object_8* EntityPose_GetWorldPositionRefreshed(Word self) { return call<Object_8*>(0x427EB0, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline Vec3* MovieCameraKeyframe_GetPosition(Word self, Word a1) { return callVia<Vec3*>(k3_0078FCC0, 0x78FCC0, self, {a1}); }
inline s32 Matrix_OrthonormalizeFromRowYThenZ(Word self) { return call<s32>(0x85DAD0, self); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return call<s32>(0x85DC80, self); }
inline bool World_GroundHeightAt(Word self, Word a1, Word a2) { return call<bool>(0x903860, self, {a1, a2}); }
}
}
