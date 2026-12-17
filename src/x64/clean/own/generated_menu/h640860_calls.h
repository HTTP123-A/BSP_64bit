#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h640860_types.h"

namespace game::h640860 {

namespace exe {
inline HudColourIconSet* HudColourIconSet_Construct(Word self, Word a1) { return callVia<HudColourIconSet*>(k3_0063DEC0, game::exe::fn::hud::BSP_HudColourIconSet_Construct, self, {a1}); }
inline s32 function_640250(Word self, Word a1) { return callVia<s32>(k3_00640250, game::exe::fn::other::fn_640250, self, {a1}); }
}
}
