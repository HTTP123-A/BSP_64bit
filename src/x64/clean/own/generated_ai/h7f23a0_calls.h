#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7f23a0_types.h"

namespace game::h7f23a0 {

namespace exe {
inline Matrix* Matrix_BuildRotationY(Word self, Word edx_) { return callRegistersVia<Matrix*>(k3_00B646E0, game::exe::fn::matrix::buildRotationY, self, edx_); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415510, game::exe::fn::other::BSP_Math_MinFloatByRef, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415550, game::exe::fn::other::BSP_Math_MaxFloatByRef, self, edx_); }
inline GameTuning* GameTuning_GetSingleton(Word self) { return callVia<GameTuning*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
}
}
