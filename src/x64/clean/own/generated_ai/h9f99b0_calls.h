#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9f99b0_types.h"

namespace game::h9f99b0 {

namespace exe {
inline bool Unit_UsesSmallTurnRollLimit(Word self) { return callVia<bool>(k3_0047B880, game::exe::fn::planes::turnsWell, self); }
}
}
