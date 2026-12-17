#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "function_9cfa70_types.h"

namespace game::ai_function_9cfa70 {

namespace exe {
inline s32 BotTaskTakeoff_DestructBody(Word self) { return callVia<s32>(k3_009CFEE0, game::exe::fn::planes::BSP_BotTaskTakeoff_DestructBody, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
