#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7b2780_types.h"

namespace game::h7b2780 {

namespace exe {
inline s32 STL_CheckedVector12_Resize(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004D1510, game::exe::fn::other::STL_CheckedVector12_Resize_004D1510, self, {a1, a2, a3, a4}); }
}
}
