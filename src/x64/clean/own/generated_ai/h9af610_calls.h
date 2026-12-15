#pragma once
#include "h9af610_types.h"

namespace game::h9af610 {

namespace exe {
inline s32 BotTaskKamikaze_DestructApproachBlock(Word self) { return call<s32>(0x9ACE50, self); }
inline s32 BotTask_DestructBase(Word self) { return call<s32>(0x7B4030, self); }
}
}
