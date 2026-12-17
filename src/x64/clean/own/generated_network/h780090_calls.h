#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h780090_types.h"

namespace game::h780090 {

namespace exe {
inline bool Session_DispatchEntityKindMessage(Word self, Word a1, Word a2) { return callVia<bool>(k3_0077FE80, game::exe::fn::network::BSP_Session_DispatchEntityKindMessage, self, {a1, a2}); }
}
}
