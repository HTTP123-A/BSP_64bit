#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7b7e10_types.h"

namespace game::h7b7e10 {

namespace exe {
inline s32 BotTask_DestructBase(Word self) { return callVia<s32>(k3_007B4030, 0x7B4030, self); }
inline s32 BotTaskRocket_DestroyStates(Word self) { return callVia<s32>(k3_007B6680, 0x7B6680, self); }
}
}
