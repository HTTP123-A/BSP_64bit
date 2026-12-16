#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h848fb0_types.h"

namespace game::h848fb0 {

namespace exe {
inline s32 STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00848A10, game::exe::fn::other::STL_Vector_InsertN_00848A10, self, {a1, a2, a3, a4}); }
}
}
