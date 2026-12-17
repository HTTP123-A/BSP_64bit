#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "name_map_contains_types.h"

namespace game::shared_name_map_contains {

namespace exe {
inline void Walker_Destroy(Word self) { callVia<u32>(k3_0094D050, game::exe::fn::shared::fn_94D050, self); }
}
}
