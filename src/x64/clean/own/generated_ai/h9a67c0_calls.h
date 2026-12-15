#pragma once
#include "h9a67c0_types.h"

namespace game::h9a67c0 {

namespace exe {
inline s32 BotTaskDepthCharge_DestructApproachBlock(Word self) { return call<s32>(0x9A4680, self); }
inline s32 BotTask_DestructBase(Word self) { return call<s32>(0x7B4030, self); }
}
}
