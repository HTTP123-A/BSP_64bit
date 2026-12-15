#pragma once
#include "h9aeb80_types.h"

namespace game::h9aeb80 {

namespace exe {
inline s32 BotTaskDropKamikaze_DestructApproachBlock(Word self) { return call<s32>(0x9ADAE0, self); }
inline s32 BotTask_DestructBase(Word self) { return call<s32>(0x7B4030, self); }
}
}
