#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h96beb0_types.h"

namespace game::h96beb0 {

namespace exe {
inline s32 TreeIterator_Next(Word self) { return callVia<s32>(k3_009669E0, game::exe::fn::other::fn_9669E0, self); }
}
}
