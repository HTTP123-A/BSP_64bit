#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h94db80_types.h"

namespace game::h94db80 {

namespace exe {
inline void Walker_Destroy(Word self) { callVia<u32>(k3_0094D050, game::exe::fn::shared::fn_94D050, self); }
}
}
