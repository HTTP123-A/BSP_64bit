#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "dyn_lcp_solver_build_constraint_rows_types.h"

namespace game::physics_dyn_lcp_solver_build_constraint_rows {

namespace exe {
inline float Math_AbsFloat(Word a1) { return callFloatVia(k3_00401170, game::exe::fn::other::BSP_Math_AbsFloat, 0, {a1}); }
inline float Math_SqrtFloat(Word a1) { return callFloatVia(k3_004011D0, game::exe::fn::other::BSP_Math_SqrtFloat, 0, {a1}); }
}
}
