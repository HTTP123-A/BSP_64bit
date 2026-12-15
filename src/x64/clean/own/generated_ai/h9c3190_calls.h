#pragma once
#include "h9c3190_types.h"

namespace game::h9c3190 {

namespace exe {
inline s32 BotTaskMoveTo_DestructBody(Word self) { return call<s32>(0x9C2920, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
}
}
