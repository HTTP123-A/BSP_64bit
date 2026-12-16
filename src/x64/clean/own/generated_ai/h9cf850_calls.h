#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9cf850_types.h"

namespace game::h9cf850 {
constexpr u32 kTable_Vt00D21148 = game::exe::var::rdata::rdata_D21148;   // table of functions
namespace exe {
inline s32 BotStateRegistry_Destroy(Word self) { return callVia<s32>(k3_004116D0, game::exe::fn::other::BSP_BotStateRegistry_Destroy, self); }
inline void LandSharedState_Destroy(Word self) { callVia<void>(k3_007B45F0, game::exe::fn::other::BSP_LandSharedState_Destroy, self, {}); }
}
}
