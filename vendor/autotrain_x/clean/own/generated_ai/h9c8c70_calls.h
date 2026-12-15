#pragma once
#include "h9c8c70_types.h"

namespace game::h9c8c70 {

namespace exe {
inline s32 BotTaskTorpedo_Construct(Word self, Word a1, Word a2) { return call<s32>(0x9C7710, self, {a1, a2}); }
}
}
