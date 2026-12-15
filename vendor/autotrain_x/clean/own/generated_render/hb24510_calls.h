#pragma once
#include "hb24510_types.h"

namespace game::hb24510 {
inline u8& g_108D6DC = global<u8>(0x108D6DC);
namespace exe {
inline u8 Renderer_EnterOptionalGuard(Word self) { return call<u8>(0xB33AD0, self); }
inline s32 Renderer_LeaveOptionalGuard(Word self, Word a1) { return call<s32>(0xB33B00, self, {a1}); }
}
}
