#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h65a740_types.h"

namespace game::h65a740 {

namespace exe {
inline s32 Hud_PayloadIconFrame(Word a1) { return callVia<s32>(k3_00653200, game::exe::fn::weapons::BSP_Hud_PayloadIconFrame, 0, {a1}); }
}
}
