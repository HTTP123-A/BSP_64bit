#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "entity_layers_reset_all_types.h"

namespace game::scene_entity_layers_reset_all {

namespace exe {
inline s32 SceneEntityLayer_ResetChild(Word self, Word a1, Word a2) { return callVia<s32>(k3_00481430, game::exe::fn::other::BSP_SceneEntityLayer_ResetChild, self, {a1, a2}); }
}
}
