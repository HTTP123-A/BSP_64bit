#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "function_a079b0_types.h"

namespace game::ai_function_a079b0 {

namespace exe {
inline Object_4* function_A00370(Word self, Word a1) { return callVia<Object_4*>(k3_00A00370, game::exe::fn::AI::fn_A00370, self, {a1}); }
inline Object_5* function_A063A0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_5*>(k3_00A063A0, game::exe::fn::AI::fn_A063A0, self, {a1, a2, a3, a4}); }
}
}
