#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9f9d90_types.h"

namespace game::h9f9d90 {

namespace exe {
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
}
}
