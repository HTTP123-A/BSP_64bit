#pragma once
#include "hbacbd0_types.h"

namespace game::hbacbd0 {
constexpr u32 kText_watertracerskinedstatic_mvfm = game::exe::var::text::watertracerskinedstatic_mvfm;   // "watertracerskinedstatic.mvfm"
inline Ref<Device>& g_device = global<Ref<Device>>(game::exe::var::mission::renderer);
namespace exe {
inline Geometry* MeshObject_AllocationContextEntry() { return call<Geometry*>(game::exe::fn::menu::allocateMesh, 0); }
inline void Geometry_SetIndexStream(Word self, Word a1) { call(game::exe::fn::menu::setNumbers, self, {a1}); }
inline void Geometry_SetVertexStream(Word self, Word a1, Word a2) { call(game::exe::fn::menu::setCorners, self, {a1, a2}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(game::exe::fn::menu::constructMesh, self); }
}
}
