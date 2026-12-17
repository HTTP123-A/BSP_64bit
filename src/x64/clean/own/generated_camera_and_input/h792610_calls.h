#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h792610_types.h"

namespace game::h792610 {

namespace exe {
inline void Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { callVia<u32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline void EntityPose_RefreshWorld(Word self) { callVia<u32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline s32 EntityPose_GetDerivedAffineInverse(Word self) { return callVia<s32>(k3_00414E10, game::exe::fn::entity::inverseOf, self); }
inline CameraTarget* TargetVector_At(Word self, Word index) { return callVia<CameraTarget*>(k3_0078E9E0, game::exe::fn::camera_and_input::fn_78E9E0, self, {index}); }
}
}
