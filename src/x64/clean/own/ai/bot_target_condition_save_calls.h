#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "bot_target_condition_save_types.h"

namespace game::ai_bot_target_condition_save {
namespace exe {
inline s32 EntityObserver_CopyConstructBase(Word self, Word a1) { return callVia<s32>(k3_00796BD0, game::exe::fn::other::BSP_EntityObserver_CopyConstructBase, self, {a1}); }
}
}
