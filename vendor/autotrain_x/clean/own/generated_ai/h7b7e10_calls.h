#pragma once
#include "h7b7e10_types.h"

namespace game::h7b7e10 {

namespace exe {
inline s32 BotTask_DestructBase(Word self) { return call<s32>(0x7B4030, self); }
inline s32 BotTaskRocket_DestroyStates(Word self) { return call<s32>(0x7B6680, self); }
}
}
