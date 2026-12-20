#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "water_tracer_resource_build_skinned_mesh_types.h"

namespace game::ocean_water_tracer_resource_build_skinned_mesh {
inline Ref<Device>& g_device = owners::renderer<Ref<Device>>();
namespace exe {
inline Geometry* MeshObject_AllocationContextEntry() { return callVia<Geometry*>(k3_00B73B60, game::exe::fn::menu::allocateMesh, 0); }
inline void Geometry_SetIndexStream(Word self, Word a1) { callVia<u32>(k3_00B73B70, game::exe::fn::menu::setNumbers, self, {a1}); }
inline void Geometry_SetVertexStream(Word self, Word a1, Word a2) { callVia<u32>(k3_00B73BB0, game::exe::fn::menu::setCorners, self, {a1, a2}); }
inline Geometry* MeshObject_Construct(Word self) { return callVia<Geometry*>(k3_00B73D70, game::exe::fn::menu::constructMesh, self); }
inline void SkinedWaterTracer_BuildWidthProfile(Word self, Word vertex, float across, float level, float width, float side) { callVia<u32>(k3_00BAA0F0, game::exe::fn::models::BSP_SkinedWaterTracer_BuildWidthProfile, self, {vertex, across, level, width, side}); }
}
}
