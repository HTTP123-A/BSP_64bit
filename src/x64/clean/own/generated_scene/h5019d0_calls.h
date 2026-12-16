#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5019d0_types.h"

namespace game::h5019d0 {

namespace exe {
inline s32 ReserveNativeLoadingWorkItems(Word self, Word a1) { return callVia<s32>(k3_005018A0, game::exe::fn::other::BSP_ReserveNativeLoadingWorkItems, self, {a1}); }
}
}
