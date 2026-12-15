#pragma once
#include "h65a740_types.h"

namespace game::h65a740 {

namespace exe {
inline s32 Hud_PayloadIconFrame(Word a1) { return call<s32>(0x653200, 0, {a1}); }
}
}
