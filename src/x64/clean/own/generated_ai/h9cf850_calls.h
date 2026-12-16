#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9cf850_types.h"

namespace game::h9cf850 {
constexpr u32 kTable_Vt00D21148 = 0xD21148;   // table of functions
namespace exe {
inline s32 BotStateRegistry_Destroy(Word self) { return callVia<s32>(k3_004116D0, 0x4116D0, self); }
inline void LandSharedState_Destroy(Word self) { callVia<void>(k3_007B45F0, 0x7B45F0, self, {}); }
}
}
