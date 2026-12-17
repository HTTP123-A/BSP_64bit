#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "function_9c3190_types.h"

namespace game::ai_function_9c3190 {

namespace exe {
inline s32 BotTaskMoveTo_DestructBody(Word self) { return callVia<s32>(k3_009C2920, game::exe::fn::ai::BSP_BotTaskMoveTo_DestructBody, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
