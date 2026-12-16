#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9c8c70_types.h"

namespace game::h9c8c70 {

namespace exe {
inline s32 BotTaskTorpedo_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009C7710, game::exe::fn::weapons::BSP_BotTaskDiveBomb_Construct, self, {a1, a2}); }
}
}
