#pragma once
#include "h605630_types.h"

namespace game::h605630 {

namespace exe {
inline s32 isFinite(double value) { const u64 bits = std::bit_cast<u64>(value); return call<s32>(game::exe::fn::other::LIBCRT_unmatched_00bfa4ec, 0, {u32(bits), u32(bits >> 32)}); }
inline float Vector3f_Length(Word self) { return callFloat(game::exe::fn::other::BSP_Vector3f_Length, self); }
inline float Geometry_AsinClamped(Word a1) { return callFloat(game::exe::fn::other::BSP_Geometry_AsinClamped, 0, {a1}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(game::exe::fn::math::turnBetween, 0, {a1, a2}); }
}
}
