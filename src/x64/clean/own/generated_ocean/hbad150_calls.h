#pragma once
#include "hbad150_types.h"

namespace game::hbad150 {
constexpr u32 kText_watertracerskined_mvfm = game::exe::var::text::watertracerskined_mvfm;   // "watertracerskined.mvfm"
inline Ref<Device>& g_device = global<Ref<Device>>(game::exe::var::mission::renderer);
namespace exe {
inline Geometry* MeshObject_AllocationContextEntry() { return call<Geometry*>(game::exe::fn::menu::allocateMesh, 0); }
inline void Geometry_SetIndexStream(Word self, Word a1) { call(game::exe::fn::menu::setNumbers, self, {a1}); }
inline void Geometry_SetVertexStream(Word self, Word a1, Word a2) { call(game::exe::fn::menu::setCorners, self, {a1, a2}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(game::exe::fn::menu::constructMesh, self); }
inline void SkinedWaterTracer_BuildWidthProfile(Word self, Word vertex, float across, float level, float width, float side) { call(game::exe::fn::models::BSP_SkinedWaterTracer_BuildWidthProfile, self, {vertex, across, level, width, side}); }
}
}
