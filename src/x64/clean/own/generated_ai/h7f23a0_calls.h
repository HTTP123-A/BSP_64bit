#pragma once
#include "h7f23a0_types.h"

namespace game::h7f23a0 {

namespace exe {
inline Matrix* Matrix_BuildRotationY(Word self, Word edx_) { return callRegisters<Matrix*>(game::exe::fn::matrix::buildRotationY, self, edx_); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(game::exe::fn::entity::refreshWorld, self); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegisters(game::exe::fn::other::BSP_Math_MinFloatByRef, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegisters(game::exe::fn::other::BSP_Math_MaxFloatByRef, self, edx_); }
inline GameTuning* GameTuning_GetSingleton(Word self) { return call<GameTuning*>(game::exe::fn::settings::tuning, self); }
}
}
