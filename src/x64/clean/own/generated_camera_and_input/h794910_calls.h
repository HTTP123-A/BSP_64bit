#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h794910_types.h"

namespace game::h794910 {

namespace exe {
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline s32 Camera_DirectionAngleDelta(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00794750, 0x794750, self, {a1, a2, a3, a4, a5, a6}); }
}
}
