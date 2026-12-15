#pragma once
#include "h7f23a0_types.h"

namespace game::h7f23a0 {

namespace exe {
inline Matrix* Matrix_BuildRotationY(Word self, Word edx_) { return callRegisters<Matrix*>(0xB646E0, self, edx_); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415510, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415550, self, edx_); }
inline GameTuning* GameTuning_GetSingleton(Word self) { return call<GameTuning*>(0x42E740, self); }
}
}
