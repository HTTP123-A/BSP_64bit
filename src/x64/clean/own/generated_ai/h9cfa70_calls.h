#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9cfa70_types.h"

namespace game::h9cfa70 {

namespace exe {
inline s32 BotTaskTakeoff_DestructBody(Word self) { return callVia<s32>(k3_009CFEE0, 0x9CFEE0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
}
}
