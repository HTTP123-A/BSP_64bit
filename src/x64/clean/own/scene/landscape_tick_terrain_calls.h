#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "landscape_tick_terrain_types.h"

namespace game::scene_landscape_tick_terrain {
inline Ref<Object_4>& g_E188A8 = owners::game<Ref<Object_4>>();
namespace exe {
inline void Landscape_TickTerrainNoOp(Word terrain, Word a1) { callVia<u32>(k3_00ADA0C0, game::exe::fn::ocean::BSP_Landscape_TickTerrainNoOp, terrain, {a1}); }
inline void Coastline_SetTime(Word self, Word a1) { callVia<u32>(k3_00BAEC50, game::exe::fn::other::BSP_Coastline_SetTime, self, {a1}); }
inline void CoastMesh_SetTime(Word self, Word a1) { callVia<u32>(k3_00BB0A90, game::exe::fn::models::BSP_CoastMesh_SetTime, self, {a1}); }
}
}
