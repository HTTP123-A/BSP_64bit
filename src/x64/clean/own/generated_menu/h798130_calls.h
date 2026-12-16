#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h798130_types.h"

namespace game::h798130 {

namespace exe {
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, 0x414C60, self); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline bool MovieCameraKeyframe_Step(Word self, Word a1) { return call<bool>(0x7911E0, self, {a1}); }
inline float MovieCameraKeyframe_Weight(Word self, Word a1, Word a2) { return callFloat(0x795C10, self, {a1, a2}); }
}
}
