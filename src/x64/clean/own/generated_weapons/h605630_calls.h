#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h605630_types.h"

namespace game::h605630 {

namespace exe {
inline s32 isFinite(double value) { const u64 bits = std::bit_cast<u64>(value); return callVia<s32>(k3_00BFA4EC, game::exe::fn::other::LIBCRT_unmatched_00bfa4ec, 0, {u32(bits), u32(bits >> 32)}); }
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline float Geometry_AsinClamped(Word a1) { return callFloatVia(k3_0042CF10, game::exe::fn::other::BSP_Geometry_AsinClamped, 0, {a1}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
}
}
