#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h864fd0_types.h"

namespace game::h864fd0 {

namespace exe {
inline u8 UnitGunneryVisibility_Test(Word self, Word a1) { return callVia<u8>(k3_00864D90, game::exe::fn::weapons::BSP_UnitGunneryVisibility_Test, self, {a1}); }
}
}
