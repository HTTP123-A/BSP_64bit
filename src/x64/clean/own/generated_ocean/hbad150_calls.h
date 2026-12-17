#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hbad150_types.h"

namespace game::hbad150 {
constexpr u32 kText_watertracerskined_mvfm = game::exe::var::text::watertracerskined_mvfm;   // "watertracerskined.mvfm"
inline Ref<Device>& g_device = global<Ref<Device>>(game::exe::var::mission::renderer);
namespace exe {
inline Geometry* MeshObject_AllocationContextEntry() { return callVia<Geometry*>(k3_00B73B60, game::exe::fn::menu::allocateMesh, 0); }
inline void Geometry_SetIndexStream(Word self, Word a1) { callVia<u32>(k3_00B73B70, game::exe::fn::menu::setNumbers, self, {a1}); }
inline void Geometry_SetVertexStream(Word self, Word a1, Word a2) { callVia<u32>(k3_00B73BB0, game::exe::fn::menu::setCorners, self, {a1, a2}); }
inline Geometry* MeshObject_Construct(Word self) { return callVia<Geometry*>(k3_00B73D70, game::exe::fn::menu::constructMesh, self); }
inline void SkinedWaterTracer_BuildWidthProfile(Word self, Word vertex, float across, float level, float width, float side) { callVia<u32>(k3_00BAA0F0, game::exe::fn::models::BSP_SkinedWaterTracer_BuildWidthProfile, self, {vertex, across, level, width, side}); }
}
}
