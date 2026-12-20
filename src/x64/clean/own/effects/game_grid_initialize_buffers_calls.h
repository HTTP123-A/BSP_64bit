#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "game_grid_initialize_buffers_types.h"

namespace game::effects_game_grid_initialize_buffers {
inline Ref<Object_7>& g_F8D394 = owners::renderer<Ref<Object_7>>();
namespace exe {
inline Object_4* operator_new(Word a1) { return call<Object_4*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 GameGrid_CopyDescriptor(Word self, Word a1) { return callVia<s32>(k3_00709C90, game::exe::fn::script::BSP_GameGrid_CopyDescriptor, self, {a1}); }
inline s32 GameGrid_CalculateNormals(Word self) { return callVia<s32>(k3_00709CF0, game::exe::fn::other::BSP_GameGrid_CalculateNormals, self); }
}
}
