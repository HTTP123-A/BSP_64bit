#pragma once
#include "hbacbd0_types.h"

namespace game::hbacbd0 {
constexpr u32 kText_watertracerskinedstatic_mvfm = 0xD5E9FC;   // "watertracerskinedstatic.mvfm"
inline Ref<Device>& g_device = global<Ref<Device>>(0xF8D394);
namespace exe {
inline Geometry* MeshObject_AllocationContextEntry() { return call<Geometry*>(0xB73B60, 0); }
inline void Geometry_SetIndexStream(Word self, Word a1) { call(0xB73B70, self, {a1}); }
inline void Geometry_SetVertexStream(Word self, Word a1, Word a2) { call(0xB73BB0, self, {a1, a2}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(0xB73D70, self); }
}
}
