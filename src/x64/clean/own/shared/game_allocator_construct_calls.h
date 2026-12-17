#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "game_allocator_construct_types.h"

namespace game::shared_game_allocator_construct {
namespace exe {
inline s32 GameAllocator_InitBins(Word self) { return callVia<s32>(k3_00BD1000, game::exe::fn::app::BSP_GameAllocator_InitBins, self); }
}
}
