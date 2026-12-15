#pragma once
#include "h792610_types.h"

namespace game::h792610 {

namespace exe {
inline void Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { call(0x4142E0, self, {a1, a2}); }
inline void EntityPose_RefreshWorld(Word self) { call(0x414DB0, self); }
inline s32 EntityPose_GetDerivedAffineInverse(Word self) { return call<s32>(0x414E10, self); }
inline CameraTarget* TargetVector_At(Word self, Word index) { return call<CameraTarget*>(0x78E9E0, self, {index}); }
}
}
