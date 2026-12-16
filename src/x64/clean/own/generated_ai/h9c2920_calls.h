#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9c2920_types.h"

namespace game::h9c2920 {

namespace exe {
inline s32 BotTaskMoveTo_DestructApproachBlock(Word self) { return callVia<s32>(k3_009C2880, 0x9C2880, self); }
inline s32 BotTask_DestructBase(Word self) { return callVia<s32>(k3_007B4030, 0x7B4030, self); }
}
}
