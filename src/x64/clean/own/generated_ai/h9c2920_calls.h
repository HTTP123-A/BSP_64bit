#pragma once
#include "h9c2920_types.h"

namespace game::h9c2920 {

namespace exe {
inline s32 BotTaskMoveTo_DestructApproachBlock(Word self) { return call<s32>(0x9C2880, self); }
inline s32 BotTask_DestructBase(Word self) { return call<s32>(0x7B4030, self); }
}
}
