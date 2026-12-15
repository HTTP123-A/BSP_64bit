#pragma once
#include "hbad150_types.h"

namespace game::hbad150 {
constexpr u32 kText_watertracerskined_mvfm = 0xD5EA38;   // "watertracerskined.mvfm"
inline Ref<Device>& g_device = global<Ref<Device>>(0xF8D394);
namespace exe {
inline Geometry* MeshObject_AllocationContextEntry() { return call<Geometry*>(0xB73B60, 0); }
inline void Geometry_SetIndexStream(Word self, Word a1) { call(0xB73B70, self, {a1}); }
inline void Geometry_SetVertexStream(Word self, Word a1, Word a2) { call(0xB73BB0, self, {a1, a2}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(0xB73D70, self); }
inline void SkinedWaterTracer_BuildWidthProfile(Word self, Word vertex, float across, float level, float width, float side) { call(0xBAA0F0, self, {vertex, across, level, width, side}); }
}
}
