#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "circle_2f_intersections_by_centers_types.h"

namespace game::ai_circle_2f_intersections_by_centers {
inline float& g_E0830C = global<float>(game::exe::var::data::data_E0830C);
namespace exe {
inline float Vector2f_ReciprocalLength(Word self) { return callFloatVia(k3_00419260, game::exe::fn::other::BSP_Vector2f_ReciprocalLength, self); }
inline bool Math_RelativeEqualFloat(Word a1, Word a2) { return callVia<bool>(k3_004F3560, game::exe::fn::other::BSP_Math_RelativeEqualFloat, 0, {a1, a2}); }
}
}
