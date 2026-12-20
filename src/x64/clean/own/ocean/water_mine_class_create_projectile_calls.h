#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "water_mine_class_create_projectile_types.h"

namespace game::ocean_water_mine_class_create_projectile {
inline Ref<Game>& g_E188A8 = owners::game<Ref<Game>>();
namespace exe {
inline WaterMine* operator_new(Word a1) { return call<WaterMine*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline void SceneNode_InvalidateSubtreePose(Word self) { callVia<u32>(k3_0042ED50, game::exe::fn::entity::forgetWorld, self); }
inline void Matrix_OrthonormalizeBasisRows(Word self) { callVia<u32>(k3_0085DC80, game::exe::fn::math::makeSquare, self); }
inline WaterMine* WaterMine_Construct(Word self, Word a1) { return callVia<WaterMine*>(k3_0085E9C0, game::exe::fn::ocean::BSP_WaterMine_Construct, self, {a1}); }
}
}
