#pragma once
#include "h9cfa70_types.h"

namespace game::h9cfa70 {

namespace exe {
inline s32 BotTaskTakeoff_DestructBody(Word self) { return call<s32>(0x9CFEE0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
}
}
