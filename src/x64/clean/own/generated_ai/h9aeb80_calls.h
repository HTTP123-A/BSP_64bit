#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9aeb80_types.h"

namespace game::h9aeb80 {

namespace exe {
inline s32 BotTaskDropKamikaze_DestructApproachBlock(Word self) { return call<s32>(0x9ADAE0, self); }
inline s32 BotTask_DestructBase(Word self) { return callVia<s32>(k3_007B4030, 0x7B4030, self); }
}
}
