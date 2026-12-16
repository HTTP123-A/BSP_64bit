#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h880000_types.h"

namespace game::h880000 {
inline Ref<Object_4>& g_E188A8 = global<Ref<Object_4>>(0xE188A8);
namespace exe {
inline void Landscape_TickTerrainNoOp(Word terrain, Word a1) { call(0xADA0C0, terrain, {a1}); }
inline void Coastline_SetTime(Word self, Word a1) { callVia<u32>(k3_00BAEC50, 0xBAEC50, self, {a1}); }
inline void CoastMesh_SetTime(Word self, Word a1) { callVia<u32>(k3_00BB0A90, 0xBB0A90, self, {a1}); }
}
}
