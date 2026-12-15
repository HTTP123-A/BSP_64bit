#pragma once
#include "h9cf850_types.h"

namespace game::h9cf850 {
constexpr u32 kTable_Vt00D21148 = 0xD21148;   // table of functions
namespace exe {
inline s32 BotStateRegistry_Destroy(Word self) { return call<s32>(0x4116D0, self); }
inline void LandSharedState_Destroy(Word self) { call<void>(0x7B45F0, self, {}); }
}
}
